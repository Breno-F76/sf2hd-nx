#!/usr/bin/env python3
"""Uploads sf2hd.nro (v1.0.6) + ONLY the 87 changed/added v1.0.6 assets & PC launcher UI assets to Switch via FTP."""
import ftplib
import sys
import time
from pathlib import Path

HOST = sys.argv[1] if len(sys.argv) > 1 else "192.168.18.8"
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 5000

s5 = Path("sf2hd_v1.0.5/SF2HD/sf2hd")
s6 = Path("sf2hd_v1.0.6/SF2HD/sf2hd")

delta = []
for p6 in sorted(s6.rglob("*")):
    if not p6.is_file():
        continue
    rel = p6.relative_to(s6)
    if "sombreador-" in rel.as_posix():
        continue
    p5 = s5 / rel
    if not p5.exists() or p5.stat().st_size != p6.stat().st_size or p5.read_bytes() != p6.read_bytes():
        delta.append(rel)

for rel in [
    Path("lanzador/poster-menu-1.jpg"),
    Path("lanzador/fondo-carga.jpg"),
    Path("lanzador/logo.png"),
    Path("lanzador/fuentes/BarlowCondensed-SemiBold.ttf"),
    Path("lanzador/fuentes/BarlowCondensed-ExtraBoldItalic.ttf"),
    Path("lanzador/fuentes/BarlowCondensed-Medium.ttf"),
]:
    if (s6 / rel).exists() and rel not in delta:
        delta.append(rel)

t0 = time.time()
ftp = ftplib.FTP()
ftp.connect(HOST, PORT, timeout=15)
ftp.login()

nro = Path("build_nx/switch/sf2hd/sf2hd.nro")
with open(nro, "rb") as f:
    ftp.storbinary("STOR /switch/sf2hd/sf2hd.nro", f)
print(f"[OK] /switch/sf2hd/sf2hd.nro ({nro.stat().st_size / 1048576:.1f} MB)")

made_dirs = set()


def ensure_dir(d):
    if d in made_dirs or d in ("", "/"):
        return
    ensure_dir(d.rsplit("/", 1)[0])
    try:
        ftp.mkd(d)
    except Exception:
        pass
    made_dirs.add(d)


sent = 0
for idx, rel in enumerate(delta, 1):
    remote = "/switch/sf2hd/sf2hd/" + rel.as_posix()
    ensure_dir(remote.rsplit("/", 1)[0])
    sz = (s6 / rel).stat().st_size
    with open(s6 / rel, "rb") as f:
        ftp.storbinary("STOR " + remote, f)
    sent += sz
    if idx % 15 == 0 or idx == len(delta) or sz > 10_000_000:
        print(f"  [{idx}/{len(delta)}] {rel.as_posix()} ({sz / 1048576:.1f} MB)")

ftp.quit()
print(f"[DONE] Uploaded sf2hd.nro + {len(delta)} v1.0.6 files ({sent / 1048576:.1f} MB) in {time.time() - t0:.1f}s!")
