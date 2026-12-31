import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';

const FOLDER_ID = 'f0UEkDoD';
const FOLDER_KEY_B64 = '3kJDFucRik8XZKWH4Uv7lQ';
const OUT_DIR = path.resolve('downloads/v1.0.6');
fs.mkdirSync(OUT_DIR, { recursive: true });

function b64uDecode(s) {
  s = s.replace(/-/g, '+').replace(/_/g, '/');
  while (s.length % 4) s += '=';
  return Buffer.from(s, 'base64');
}

function decryptEcb(buf, key) {
  const d = crypto.createDecipheriv('aes-128-ecb', key, null);
  d.setAutoPadding(false);
  return Buffer.concat([d.update(buf), d.final()]);
}

function decryptCbcZero(buf, key) {
  const d = crypto.createDecipheriv('aes-128-cbc', key, Buffer.alloc(16, 0));
  d.setAutoPadding(false);
  return Buffer.concat([d.update(buf), d.final()]);
}

function xorKey32(k32) {
  const out = Buffer.alloc(16);
  for (let i = 0; i < 16; i++) out[i] = k32[i] ^ k32[i + 16];
  return out;
}

async function megaApi(body, params = '') {
  const url = `https://g.api.mega.co.nz/cs?id=${Math.floor(Math.random() * 1e9)}${params}`;
  const res = await fetch(url, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(body),
  });
  return res.json();
}

const folderKey = b64uDecode(FOLDER_KEY_B64);
const [resp] = await megaApi([{ a: 'f', c: 1, r: 1, ca: 1 }], `&n=${FOLDER_ID}`);
if (!resp || !resp.f) {
  console.error('Mega API error:', resp);
  process.exit(1);
}

let target = null;
for (const node of resp.f) {
  if (node.t !== 0) continue; // files only
  const kPart = node.k.split(':')[1];
  const encKey = b64uDecode(kPart);
  const rawKey = decryptEcb(encKey, folderKey);
  const fileKey = rawKey.length === 32 ? xorKey32(rawKey) : rawKey;
  const encAttr = b64uDecode(node.a);
  const attrBuf = decryptCbcZero(encAttr, fileKey);
  const attrStr = attrBuf.toString('utf8').replace(/\0+$/, '');
  const m = attrStr.match(/^MEGA(\{.*\})/);
  const name = m ? JSON.parse(m[1]).n : '(unknown)';
  console.log(`FILE: ${name} (${(node.s / 1048576).toFixed(1)} MB) h=${node.h}`);
  if (name.includes('1.0.6') && name.endsWith('.zip')) {
    target = { node, rawKey, fileKey, name };
  }
}

if (!target) {
  console.error('SF2HD-v1.0.6.zip not found in Mega folder!');
  process.exit(1);
}

const outPath = path.join(OUT_DIR, target.name);
console.log(`Downloading ${target.name} -> ${outPath} ...`);
const [dlInfo] = await megaApi([{ a: 'g', g: 1, n: target.node.h }], `&n=${FOLDER_ID}`);
if (!dlInfo || !dlInfo.g) {
  console.error('Mega download link error:', dlInfo);
  process.exit(1);
}

// AES-128-CTR IV = rawKey[16..24] + 8 zero bytes (big-endian counter)
const iv = Buffer.alloc(16, 0);
target.rawKey.copy(iv, 0, 16, 24);
const decipher = crypto.createDecipheriv('aes-128-ctr', target.fileKey, iv);

const res = await fetch(dlInfo.g);
if (!res.ok) throw new Error(`HTTP ${res.status}`);
const total = Number(res.headers.get('content-length') || target.node.s);
const ws = fs.createWriteStream(outPath);
let received = 0;
let lastPct = -1;

for await (const chunk of res.body) {
  const dec = decipher.update(chunk);
  if (!ws.write(dec)) await new Promise((r) => ws.once('drain', r));
  received += chunk.length;
  const pct = Math.floor((received * 100) / total);
  if (pct >= lastPct + 10) {
    lastPct = pct;
    console.log(`  ${pct}% (${(received / 1048576).toFixed(1)} / ${(total / 1048576).toFixed(1)} MB)`);
  }
}
ws.write(decipher.final());
ws.end();
await new Promise((r) => ws.once('finish', r));
console.log(`DONE! Saved ${outPath} (${received} bytes)`);
