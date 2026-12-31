#!/usr/bin/env python3
"""Package Street Fighter II' CE HD (SF2HD v1.0.6) into a native Nintendo Switch .NSP / .NSZ
using elf2nso + npdmtool + hacbrewpack + nsz (nicoboss/nsz) with native romfs:/!
"""
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD_NX = ROOT / "build_nx"
WORK = ROOT / "build_nsz"
RELEASE = ROOT / "release"

DEVKITPRO = Path("C:/msys64/opt/devkitpro")
ELF2NSO = DEVKITPRO / "tools/bin/elf2nso.exe"
NPDMTOOL = DEVKITPRO / "tools/bin/npdmtool.exe"
HACBREWPACK = Path(os.environ.get(
    "HACBREWPACK",
    "C:/Users/Usuario/Documents/Projetos/The last of us switch/tools_bin/hacbrewpack.exe",
))
NSZ_EXE = Path(os.environ.get(
    "NSZ_EXE",
    "C:/Users/Usuario/AppData/Roaming/Python/Python314/Scripts/nsz.exe",
))
PROD_KEYS = Path(os.environ.get(
    "PROD_KEYS",
    "C:/Users/Usuario/Documents/Projetos/Port MK Remake/tools/prod.keys",
))

TITLE_ID = "055f2ce010600000"
TITLE_NAME = "Street Fighter II' CE HD"
TITLE_PUB = "Breno"
VERSION = "1.0.6"


def link_or_copy(src: Path, dst: Path):
    dst.parent.mkdir(parents=True, exist_ok=True)
    if dst.exists():
        dst.unlink()
    try:
        os.link(src, dst)
    except OSError:
        shutil.copy2(src, dst)


def stage_tree(src_root: Path, dst_root: Path, skip_dirs=()):
    count = 0
    total = 0
    for r, dirs, files in os.walk(src_root):
        dirs[:] = [d for d in dirs if d.lower() not in skip_dirs]
        rel = Path(r).relative_to(src_root)
        for fn in files:
            s = Path(r) / fn
            d = dst_root / rel / fn
            link_or_copy(s, d)
            count += 1
            total += s.stat().st_size
    return count, total


def run(cmd, cwd=None):
    print("[CMD]", " ".join(str(x) for x in cmd))
    r = subprocess.run([str(x) for x in cmd], cwd=cwd)
    if r.returncode != 0:
        sys.exit(r.returncode)


def main():
    t0 = time.time()
    for p, lbl in [(ELF2NSO, "elf2nso"), (NPDMTOOL, "npdmtool"), (HACBREWPACK, "hacbrewpack"),
                   (NSZ_EXE, "nsz"), (PROD_KEYS, "prod.keys")]:
        if not p.exists():
            print(f"[ERROR] Missing {lbl}: {p}", file=sys.stderr)
            sys.exit(1)

    elf = BUILD_NX / "sf2hd.elf"
    nacp = BUILD_NX / "sf2hd.nacp"
    nro = BUILD_NX / "switch/sf2hd/sf2hd.nro"
    icon = ROOT / "assets/sf2hd_icon_256.jpg"
    sf2hd_assets = ROOT / "sf2hd_v1.0.6/SF2HD/sf2hd"
    overrides_dir = ROOT / "assets/overrides"
    rom_zip = ROOT / "downloads/sf2ce.zip"
    npdm_json = ROOT / "scripts/sf2hd_npdm.json"

    for p in (elf, nacp, icon, sf2hd_assets, rom_zip, npdm_json):
        if not p.exists():
            print(f"[ERROR] Missing input: {p}", file=sys.stderr)
            sys.exit(1)

    if WORK.exists():
        shutil.rmtree(WORK)
    exefs = WORK / "exefs"
    control = WORK / "control"
    romfs = WORK / "romfs"
    nca_dir = WORK / "nca"
    nsp_dir = WORK / "nsp"
    tmp_dir = WORK / "temp"
    bak_dir = WORK / "backup"
    for d in (exefs, control, romfs, nca_dir, nsp_dir, tmp_dir, bak_dir, RELEASE):
        d.mkdir(parents=True, exist_ok=True)

    # 1) ExeFS: main (NSO0) + main.npdm
    print("[1/5] Generating ExeFS (main + main.npdm)...")
    run([ELF2NSO, elf, exefs / "main"])
    run([NPDMTOOL, npdm_json, exefs / "main.npdm"])

    # 2) Control: control.nacp (video capture enabled) + icon_AmericanEnglish.dat
    print("[2/5] Preparing Control (control.nacp + 256x256 icon)...")
    shutil.copy2(nacp, control / "control.nacp")
    shutil.copy2(icon, control / "icon_AmericanEnglish.dat")

    # 3) RomFS: native read-only sf2hd/ + overrides/ + roms/sf2ce.zip (zero SD extraction!)
    print("[3/5] Staging native RomFS (hardlinks)...")
    c1, b1 = stage_tree(sf2hd_assets, romfs / "sf2hd", skip_dirs=("cache",))
    c2, b2 = (0, 0)
    if overrides_dir.exists():
        c2, b2 = stage_tree(overrides_dir, romfs / "sf2hd/overrides")
    link_or_copy(rom_zip, romfs / "roms/sf2ce.zip")
    print(f"      Staged {c1 + c2 + 1} files ({(b1 + b2 + rom_zip.stat().st_size) / 1048576:.1f} MB) into romfs:/")

    # 4) hacbrewpack -> official native .NSP
    print("[4/5] Building official native .NSP with hacBrewPack...")
    run([
        HACBREWPACK,
        "-k", PROD_KEYS,
        "--titleid", TITLE_ID,
        "--titlename", TITLE_NAME,
        "--titlepublisher", TITLE_PUB,
        "--exefsdir", exefs,
        "--romfsdir", romfs,
        "--controldir", control,
        "--ncadir", nca_dir,
        "--nspdir", nsp_dir,
        "--tempdir", tmp_dir,
        "--backupdir", bak_dir,
        "--nologo",
    ])

    raw_nsp = nsp_dir / f"{TITLE_ID}.nsp"
    if not raw_nsp.exists():
        nsps = list(nsp_dir.glob("*.nsp"))
        if not nsps:
            print("[ERROR] hacbrewpack did not produce a .nsp!", file=sys.stderr)
            sys.exit(1)
        raw_nsp = nsps[0]
    print(f"      Built native NSP: {raw_nsp} ({raw_nsp.stat().st_size / 1048576:.1f} MB)")

    # 5) nsz (nicoboss/nsz) -> compressed & verified .NSZ (fast multi-threaded Zstd level 12 + verify!)
    print("[5/5] Compressing & verifying .NSZ with nicoboss/nsz...")
    run([
        NSZ_EXE,
        "-C", "-l", "12", "-t", "8", "-w", "-V",
        "--keys", PROD_KEYS,
        "-o", RELEASE,
        raw_nsp,
    ])

    src_nsz = RELEASE / f"{raw_nsp.stem}.nsz"
    final_nsz = RELEASE / f"Street Fighter II CE HD [{TITLE_ID.upper()}][v{VERSION}].nsz"
    if src_nsz.exists():
        if final_nsz.exists():
            final_nsz.unlink()
        src_nsz.rename(final_nsz)

    if nro.exists():
        shutil.copy2(nro, RELEASE / "sf2hd.nro")

    # Clean intermediate hacbrewpack build dir to save disk space
    shutil.rmtree(WORK, ignore_errors=True)

    print(f"[DONE] Release artifacts ready in {RELEASE} ({time.time() - t0:.1f}s):")
    for f in sorted(RELEASE.iterdir()):
        print(f"  - {f.name} ({f.stat().st_size / 1048576:.1f} MB)")


if __name__ == "__main__":
    main()
