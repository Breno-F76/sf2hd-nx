#!/usr/bin/env python3
"""Parallel Nintendo Switch (.nro) builder for Street Fighter II' CE HD (SF2HD v1.0.5) using devkitA64."""
import argparse
import concurrent.futures
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
FB = ROOT / "third_party" / "fightcade-fbneo" / "src"
GEN = ROOT / "generated"
SW = ROOT / "src" / "switch"
IMGUI = ROOT / "third_party" / "imgui"
MINIZ = ROOT / "third_party" / "miniz"
DRMP3 = ROOT / "third_party" / "dr_mp3"
BUILD_DIR = ROOT / "build_nx"

DEVKITPRO = Path("C:/msys64/opt/devkitpro")
CXX = DEVKITPRO / "devkitA64/bin/aarch64-none-elf-g++.exe"
CC = DEVKITPRO / "devkitA64/bin/aarch64-none-elf-gcc.exe"
NACPTOOL = DEVKITPRO / "tools/bin/nacptool.exe"
ELF2NRO = DEVKITPRO / "tools/bin/elf2nro.exe"

LIBNX = DEVKITPRO / "libnx"
PORTLIBS = DEVKITPRO / "portlibs/switch"

INCLUDES = [
    f"-I{SW}",
    f"-I{GEN}",
    f"-I{FB / 'burn'}",
    f"-I{FB / 'burn/drv/capcom'}",
    f"-I{FB / 'burn/snd'}",
    f"-I{FB / 'burn/devices'}",
    f"-I{FB / 'cpu'}",
    f"-I{FB / 'cpu/m68k'}",
    f"-I{FB / 'cpu/z80'}",
    f"-I{FB / 'burner/sdl'}",
    f"-I{FB / 'intf'}",
    f"-I{FB / 'intf/video/win32'}",
    f"-I{FB / 'sf2hd'}",
    f"-I{FB / 'sf2hd/core'}",
    f"-I{FB / 'dep/libs/zlib'}",
    f"-I{FB / 'dep/libs/lua'}",
    f"-I{IMGUI}",
    f"-I{MINIZ}",
    f"-I{DRMP3}",
    f"-I{LIBNX / 'include'}",
    f"-I{PORTLIBS / 'include'}",
]

COMMON_FLAGS = [
    "-march=armv8-a+crc+crypto",
    "-mtune=cortex-a57",
    "-mtp=soft",
    "-fPIE",
    "-D__SWITCH__",
    "-DLSB_FIRST",
    "-DBUILD_SDL2",
    "-DINCLUDE_7Z_SUPPORT=0",
    "-DUSE_SPEEDHACKS=1",
    "-DMINIZ_NO_ARCHIVE_WRITING_APIS",
    "-DIMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS",
    "-DCURL_STATICLIB",
] + INCLUDES

CXXFLAGS = COMMON_FLAGS + [
    "-std=gnu++17",
    "-O3",
    "-fno-math-errno",
    "-fomit-frame-pointer",
    "-ffunction-sections",
    "-fdata-sections",
    "-Wno-unused-parameter",
    "-Wno-unused-variable",
    "-Wno-unused-function",
    "-Wno-sign-compare",
    "-Wno-missing-field-initializers",
    "-Wno-switch",
    "-Wno-write-strings",
    "-Wno-narrowing",
    "-Wno-format-security",
    "-Wno-misleading-indentation",
]

CFLAGS = COMMON_FLAGS + [
    "-O3",
    "-fomit-frame-pointer",
    "-ffunction-sections",
    "-fdata-sections",
    "-Wno-unused-parameter",
    "-Wno-unused-variable",
    "-Wno-sign-compare",
    "-Wno-misleading-indentation",
]

LDFLAGS = [
    f"-specs={LIBNX / 'switch.specs'}",
    "-march=armv8-a+crc+crypto",
    "-mtune=cortex-a57",
    "-mtp=soft",
    "-fPIE",
    "-Wl,--gc-sections",
    f"-L{LIBNX / 'lib'}",
    f"-L{PORTLIBS / 'lib'}",
]

# Lean CPS1-only FBNeo + SF2HD v1.0.5 + Switch native sources
SOURCES = [
    # Third-party helpers
    MINIZ / "miniz.c",

    # FBNeo core
    FB / "burn/burn.cpp",
    FB / "burn/burn_memory.cpp",
    FB / "burn/burn_sound.cpp",
    FB / "burn/burn_sound_c.cpp",
    FB / "burn/load.cpp",
    FB / "burn/timer.cpp",
    FB / "burn/devices/eeprom.cpp",

    # FBNeo CPUs: Musashi M68000 + Z80
    FB / "cpu/m68k/m68kcpu.c",
    GEN / "m68kops.c",
    FB / "cpu/m68000_intf.cpp",
    FB / "cpu/z80/z80.cpp",
    FB / "cpu/z80/z80daisy.cpp",
    FB / "cpu/z80/z80ctc.cpp",
    FB / "cpu/z80_intf.cpp",

    # FBNeo Sound chips for CPS1 (YM2151 + OKI MSM6295)
    FB / "burn/snd/ym2151.c",
    FB / "burn/snd/burn_ym2151.cpp",
    FB / "burn/snd/msm6295.cpp",

    # FBNeo CPS1 hardware + SF2CE-only driver
    FB / "burn/drv/capcom/cps.cpp",
    FB / "burn/drv/capcom/cps_config.cpp",
    FB / "burn/drv/capcom/cps_draw.cpp",
    FB / "burn/drv/capcom/cps_mem.cpp",
    FB / "burn/drv/capcom/cps_obj.cpp",
    FB / "burn/drv/capcom/cps_pal.cpp",
    FB / "burn/drv/capcom/cps_run.cpp",
    FB / "burn/drv/capcom/cps_rw.cpp",
    FB / "burn/drv/capcom/cps_scr.cpp",
    FB / "burn/drv/capcom/cpsr.cpp",
    FB / "burn/drv/capcom/cpsrd.cpp",
    FB / "burn/drv/capcom/cpst.cpp",
    FB / "burn/drv/capcom/ctv.cpp",
    FB / "burn/drv/capcom/ps.cpp",
    FB / "burn/drv/capcom/ps_m.cpp",
    FB / "burn/drv/capcom/ps_z.cpp",
    SW / "d_sf2ce_only.cpp",

    # SF2HD v1.0.5 Core + FBNeo adapter + Switch MP3 music engine
    FB / "sf2hd/core/sf2hd_core.cpp",
    FB / "sf2hd/sf2hd_fbneo.cpp",
    SW / "sf2hd_music_switch.cpp",

    # Dear ImGui
    IMGUI / "imgui.cpp",
    IMGUI / "imgui_draw.cpp",
    IMGUI / "imgui_tables.cpp",
    IMGUI / "imgui_widgets.cpp",
    IMGUI / "imgui_impl_opengl3.cpp",

    # Embedded Lua 5.1 (for Ulgrot Training Mode)
    FB / "dep/libs/lua/lapi.c",
    FB / "dep/libs/lua/lauxlib.c",
    FB / "dep/libs/lua/lbaselib.c",
    FB / "dep/libs/lua/lcode.c",
    FB / "dep/libs/lua/ldblib.c",
    FB / "dep/libs/lua/ldebug.c",
    FB / "dep/libs/lua/ldo.c",
    FB / "dep/libs/lua/ldump.c",
    FB / "dep/libs/lua/lfunc.c",
    FB / "dep/libs/lua/lgc.c",
    FB / "dep/libs/lua/linit.c",
    FB / "dep/libs/lua/liolib.c",
    FB / "dep/libs/lua/llex.c",
    FB / "dep/libs/lua/lmathlib.c",
    FB / "dep/libs/lua/lmem.c",
    FB / "dep/libs/lua/loadlib.c",
    FB / "dep/libs/lua/lobject.c",
    FB / "dep/libs/lua/lopcodes.c",
    FB / "dep/libs/lua/loslib.c",
    FB / "dep/libs/lua/lparser.c",
    FB / "dep/libs/lua/lstate.c",
    FB / "dep/libs/lua/lstring.c",
    FB / "dep/libs/lua/lstrlib.c",
    FB / "dep/libs/lua/ltable.c",
    FB / "dep/libs/lua/ltablib.c",
    FB / "dep/libs/lua/ltm.c",
    FB / "dep/libs/lua/lundump.c",
    FB / "dep/libs/lua/lvm.c",
    FB / "dep/libs/lua/lzio.c",

    # Nintendo Switch native platform layer
    SW / "fbneo_switch_host.cpp",
    SW / "switch_audio.cpp",
    SW / "switch_input.cpp",
    SW / "switch_gl.cpp",
    SW / "switch_sf2hd_gpu.cpp",
    SW / "switch_sf2hd_light.cpp",
    SW / "switch_globo.cpp",
    SW / "switch_hud_v107.cpp",
    SW / "switch_cine_v107.cpp",
    SW / "switch_stage3d.cpp",
    SW / "switch_config.cpp",
    SW / "switch_modes.cpp",
    SW / "switch_menu.cpp",
    SW / "main_nx.cpp",
]


def compile_one(src_path: Path, obj: Path, force: bool) -> tuple[str, Path, int, str]:
    dep = obj.with_suffix(".d")
    disp = str(src_path.relative_to(ROOT))
    if not force and obj.exists() and obj.stat().st_mtime >= src_path.stat().st_mtime:
        stale = False
        if dep.exists():
            try:
                txt = dep.read_text(encoding="utf-8", errors="ignore").replace("\\\n", " ")
                parts = txt.split(":", 1)
                if len(parts) == 2:
                    for tok in parts[1].split():
                        p = Path(tok)
                        if p.exists() and p.stat().st_mtime > obj.stat().st_mtime:
                            stale = True
                            break
            except Exception:
                stale = True
        if not stale:
            return (disp, obj, 0, "cached")

    is_c = src_path.suffix == ".c"
    compiler = str(CC if is_c else CXX)
    flags = list(CFLAGS if is_c else CXXFLAGS)
    if src_path.name == "sf2hd_fbneo.cpp":
        flags.append("-include")
        flags.append(str(SW / "switch_compat.h"))
    elif src_path.name == "sf2hd_core.cpp":
        flags.append("-D__declspec(x)=__attribute__((x))")
    tmp_obj = obj.with_suffix(".o.tmp")
    cmd = [compiler] + flags + ["-MMD", "-MF", str(dep), "-c", str(src_path), "-o", str(tmp_obj)]
    env = os.environ.copy()
    env["PATH"] = f"{DEVKITPRO / 'devkitA64/bin'};C:/msys64/usr/bin;" + env.get("PATH", "")
    r = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace", env=env)
    if r.returncode == 0 and tmp_obj.exists():
        tmp_obj.replace(obj)
    elif tmp_obj.exists():
        try:
            tmp_obj.unlink()
        except OSError:
            pass
    return (disp, obj, r.returncode, (r.stdout + r.stderr).strip())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--clean", action="store_true")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    args = ap.parse_args()

    obj_dir = BUILD_DIR / "obj"
    out_dir = BUILD_DIR / "switch" / "sf2hd"
    obj_dir.mkdir(parents=True, exist_ok=True)
    out_dir.mkdir(parents=True, exist_ok=True)

    t0 = time.time()
    tasks = []
    for sp in SOURCES:
        rel = str(sp.relative_to(ROOT)).replace("/", "_").replace("\\", "_")
        tasks.append((sp, obj_dir / (rel + ".o")))

    objs = []
    failed = False
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        futs = [ex.submit(compile_one, sp, ob, args.clean) for (sp, ob) in tasks]
        for fut in concurrent.futures.as_completed(futs):
            disp, ob, rc, out = fut.result()
            if rc != 0:
                print(f"[FAIL] {disp}\n{out}", file=sys.stderr)
                failed = True
            else:
                tag = "CACHE" if out == "cached" else "OK"
                print(f"[{tag}] {disp}")
                objs.append(ob)

    if failed:
        sys.exit(1)

    objs.sort(key=lambda p: str(p))
    elf = BUILD_DIR / "sf2hd.elf"
    nacp = BUILD_DIR / "sf2hd.nacp"
    nro = out_dir / "sf2hd.nro"

    env = os.environ.copy()
    env["DEVKITPRO"] = "C:/msys64/opt/devkitpro"
    env["PATH"] = f"{DEVKITPRO / 'devkitA64/bin'};{DEVKITPRO / 'tools/bin'};C:/msys64/usr/bin;" + env.get("PATH", "")

    libs = ["-lSDL2", "-lEGL", "-lglapi", "-ldrm_nouveau", "-lcurl", "-lz", "-lm", "-lnx"]
    print(f"[LINK] {elf.name} ...")
    r = subprocess.run([str(CXX)] + LDFLAGS + [str(o) for o in objs] + libs + ["-o", str(elf)],
                       capture_output=True, text=True, env=env)
    if r.returncode != 0:
        print(f"[LINK FAIL]\n{r.stdout}\n{r.stderr}", file=sys.stderr)
        sys.exit(1)

    print(f"[NACP] {nacp.name} ...")
    r = subprocess.run([str(NACPTOOL), "--create", "Street Fighter II' CE HD", "Breno", "1.0.7", str(nacp)],
                       capture_output=True, text=True, env=env)
    if r.returncode != 0:
        print(f"[NACP FAIL]\n{r.stdout}\n{r.stderr}", file=sys.stderr)
        sys.exit(1)

    # Enable 30s Switch Video Capture (Manual=1) & Screenshot (Allow=0) in NACP.
    # NOTE: VideoCapture=2 (Automatic) makes Horizon AM call BoostSystemMemoryResourceSize()
    # which crashes AM (2128-0007) when npdm system_resource_size is 0. Manual=1 is safe and
    # activated at runtime via appletInitializeGamePlayRecording() in main_nx.cpp.
    nb = bytearray(nacp.read_bytes())
    if len(nb) >= 0x4000:
        nb[0x3034] = 0  # Screenshot: Allow
        nb[0x3035] = 1  # VideoCapture: Manual (Enabled via appletInitializeGamePlayRecording)
        nacp.write_bytes(nb)

    print(f"[NRO] {nro.name} ...")
    nro_cmd = [str(ELF2NRO), str(elf), str(nro), f"--nacp={nacp}"]
    icon_jpg = ROOT / "assets" / "sf2hd_icon_256.jpg"
    if icon_jpg.exists():
        nro_cmd.append(f"--icon={icon_jpg}")
    r = subprocess.run(nro_cmd, capture_output=True, text=True, env=env)
    if r.returncode != 0:
        print(f"[NRO FAIL]\n{r.stdout}\n{r.stderr}", file=sys.stderr)
        sys.exit(1)

    print(f"[DONE] {nro} ({nro.stat().st_size / 1024:.1f} KB) in {time.time() - t0:.1f}s")


if __name__ == "__main__":
    main()
