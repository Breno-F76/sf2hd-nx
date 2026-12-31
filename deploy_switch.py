#!/usr/bin/env python3
"""Incremental FTP deployer for SF2CE HD Switch (.nro + sf2ce.zip + sf2hd/ v1.0.5 assets)."""
import argparse
import ftplib
import os
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
NRO = ROOT / "build_nx" / "switch" / "sf2hd" / "sf2hd.nro"
ROM = ROOT / "downloads" / "sf2ce.zip"
ASSETS = ROOT / "sf2hd_v1.0.5" / "SF2HD" / "sf2hd"

REMOTE_BASE = "/switch/sf2hd"


def ensure_dir(ftp: ftplib.FTP, remote: str, created: set[str]):
    cur = ""
    for part in remote.strip("/").split("/"):
        cur += "/" + part
        if cur in created:
            continue
        try:
            ftp.mkd(cur)
        except ftplib.error_perm:
            pass
        created.add(cur)


def upload_file(ftp: ftplib.FTP, local: Path, remote: str, skip_same_size: bool = True):
    sz = local.stat().st_size
    if skip_same_size:
        try:
            if ftp.size(remote) == sz:
                return False
        except Exception:
            pass
    with local.open("rb") as f:
        ftp.storbinary(f"STOR {remote}", f, blocksize=262144)
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default="192.168.18.8")
    ap.add_argument("--port", type=int, default=5000)
    ap.add_argument("--with-assets", action="store_true", help="Also sync sf2hd/ assets (v1.0.5, 1.5 GB) and roms/sf2ce.zip")
    ap.add_argument("--get-logs", action="store_true", help="Download sf2hd_switch.log and sf2hd.log from Switch")
    args = ap.parse_args()

    ftp = ftplib.FTP()
    ftp.connect(args.host, args.port, timeout=20)
    ftp.login()

    if args.get_logs:
        for name in ("sf2hd_switch.log", "sf2hd.log"):
            dst = ROOT / name
            try:
                with dst.open("wb") as f:
                    ftp.retrbinary(f"RETR {REMOTE_BASE}/{name}", f.write)
                print(f"Downloaded {name} ({dst.stat().st_size} B)")
            except Exception as e:
                print(f"Skip {name}: {e}")
        ftp.quit()
        return

    if not NRO.exists():
        print(f"ERROR: {NRO} not found — run build_switch.py first!", file=sys.stderr)
        sys.exit(1)

    created: set[str] = set()
    ensure_dir(ftp, f"{REMOTE_BASE}/roms", created)
    ensure_dir(ftp, f"{REMOTE_BASE}/sf2hd/cache", created)

    t0 = time.time()
    print(f"Uploading {NRO.name} ({NRO.stat().st_size / (1024*1024):.1f} MB) ...")
    upload_file(ftp, NRO, f"{REMOTE_BASE}/sf2hd.nro", skip_same_size=False)
    print(f"  OK in {time.time() - t0:.1f}s")

    if ROM.exists():
        if upload_file(ftp, ROM, f"{REMOTE_BASE}/roms/sf2ce.zip", skip_same_size=True):
            print("Uploaded roms/sf2ce.zip")
        else:
            print("Skipped roms/sf2ce.zip (already synced)")

    if args.with_assets:
        all_files = sorted(p for p in ASSETS.rglob("*") if p.is_file())
        total = len(all_files)
        sent = 0
        skipped = 0
        bytes_sent = 0
        t_assets = time.time()
        for idx, p in enumerate(all_files, 1):
            rel = p.relative_to(ASSETS).as_posix()
            # Skip Windows-only launcher exe/dll if any
            if rel.lower().endswith((".exe", ".dll", ".bat", ".vbs")):
                continue
            rpath = f"{REMOTE_BASE}/sf2hd/{rel}"
            rdir = rpath.rsplit("/", 1)[0]
            ensure_dir(ftp, rdir, created)
            if upload_file(ftp, p, rpath, skip_same_size=True):
                sent += 1
                bytes_sent += p.stat().st_size
            else:
                skipped += 1
            if idx % 100 == 0 or idx == total:
                dt = max(time.time() - t_assets, 0.01)
                print(f"  [{idx}/{total}] sent={sent} skipped={skipped} ({bytes_sent/(1024*1024):.1f} MB @ {bytes_sent/(1024*1024)/dt:.1f} MB/s)")

    ftp.quit()
    print("Deploy concluido!")


if __name__ == "__main__":
    main()
