#!/usr/bin/env python3
"""Build SF2HD as a native macOS program from the Nintendo Switch port.

The upstream sources are not modified. Two files get small changes in copies
written to macos/build/gen. Everything Switch-specific is replaced by the
headers in macos/compat and by sdl_platform.cpp.
"""
import argparse, concurrent.futures, os, platform, re, shlex, subprocess, sys
from pathlib import Path

from english import changes as english

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SW = ROOT / "src/switch"
BUILD = Path(os.environ.get("SF2_BUILD_DIR", HERE / "build"))
GEN, OBJ = BUILD / "gen", BUILD / "obj"


def patched(name, changes, folder=SW):
    text = (folder / name).read_text(encoding="utf-8", errors="surrogateescape")
    for old, new in changes:
        if old not in text:
            sys.exit(f"{name} changed upstream; update macos/build.py (not found: {old[:60]!r})")
        text = text.replace(old, new)
    out = GEN / name
    if not out.exists() or out.read_text(encoding="utf-8", errors="surrogateescape") != text:
        out.write_text(text, encoding="utf-8", errors="surrogateescape")
    return out


def upstream_sources():
    """Take the file list from build_switch.py, so the two builds stay in step."""
    code = (ROOT / "build_switch.py").read_text(encoding="utf-8")
    ns = {"__name__": "upstream", "__file__": str(ROOT / "build_switch.py")}
    exec(compile(code, "build_switch.py", "exec"), ns)
    drop = ("-I" + str(ns["LIBNX"]), "-I" + str(ns["PORTLIBS"]))
    return ns["SOURCES"], [i for i in ns["INCLUDES"] if not i.startswith(drop)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    args = ap.parse_args()
    GEN.mkdir(parents=True, exist_ok=True)
    OBJ.mkdir(parents=True, exist_ok=True)

    main_cpp = patched("main_nx.cpp", [
        ("int main(int argc, char** argv) {", "int Sf2hdMain(int argc, char** argv) {"),
        # Follow the 16:9 canvas instead of the two Switch modes.
        ("		const int wantW = docked ? 1920 : 1280;\n		const int wantH = docked ? 1080 : 720;\n",
         "		(void)docked;\n		int wantW = 1280, wantH = 720;\n		PlatformDrawableSize(&wantW, &wantH);\n"),
        ("		SwitchInputState inp = input.poll(menu.isOpen());\n",
         "		SwitchInputState inp = input.poll(menu.isOpen());\n		PlatformKeyboardToCps(menu.isOpen());\n"),
        ('putenv((char*)"SF2HD_DEBUG_LOG=0");', 'putenv((char*)(getenv("SF2HD_MAC_DEBUG") ? "SF2HD_DEBUG_LOG=1" : "SF2HD_DEBUG_LOG=0"));'),
        ('putenv((char*)"SF2HD_GPU_STORE=1");', 'putenv((char*)"SF2HD_STAGE3D=0");\n	putenv((char*)"SF2HD_GPU_STORE=1");'),
        ("·  NINTENDO SWITCH", "·  MACOS"),
        ("sf2hd_switch.log", "sf2hd_mac.log"),
        ("sdmc:/switch/sf2hd/roms/sf2ce.zip", "roms/sf2ce.zip"),
    ] + english("main_nx.cpp"))
    fps = '		if (ImGui::Checkbox("Mostrar Contador de FPS na Tela", &cfg.showFps)) { act.configChanged = true; }\n'
    full = ('		ImGui::SameLine(0.0f, 24.0f);\n		bool full = PlatformIsFullscreen();\n'
            '		if (ImGui::Checkbox("Full Screen", &full)) PlatformSetFullscreen(full);\n')
    menu_cpp = patched("switch_menu.cpp", [(fps, fps + full)] + english("switch_menu.cpp"))
    modes_cpp = patched("switch_modes.cpp", english("switch_modes.cpp"))
    # The copies must include each other, not the originals, so bring every other header along.
    for h in SW.glob("*.h"):
        if h.name not in ("switch_ota.h", "switch_compat.h"):
            patched(h.name, [])
    patched("switch_ota.h", english("switch_ota.h"))
    # SF2HD 1.0.7 only lights a stage when its 3D mesh is on screen. Neither this port nor the
    # Switch one draws the meshes, so skip them (SF2HD_STAGE3D=0) and light the painted stages.
    fb = ROOT / "third_party/fightcade-fbneo/src/sf2hd"
    fbneo_cpp = patched("sf2hd_fbneo.cpp", [
        ("bLightUser && bHdStage && nStage3dWant >= 0;", "bLightUser && bHdStage && (nStage3dWant >= 0 || Stage3ds.empty());"),
    ], fb)
    # In-game texts that exist in nine languages: use English instead of Portuguese.
    patched("switch_compat.h", [("return LANG_PORTUGUESE; }", "return 0x09; }")])
    # sf2hd_fbneo.cpp asks for a zlib header that upstream keeps out of the repository.
    (GEN / "shim/x").mkdir(parents=True, exist_ok=True)
    (GEN / "shim/dep/libs/zlib").mkdir(parents=True, exist_ok=True)
    (GEN / "shim/dep/libs/zlib/zlib.h").write_text("#include <zlib.h>\n")

    cc = shlex.split(os.environ.get("CC", "clang"))
    cxx = shlex.split(os.environ.get("CXX", "clang++"))
    extra = shlex.split(os.environ.get("SF2_CFLAGS", ""))
    link = shlex.split(os.environ.get("SF2_LDFLAGS", ""))
    if "SF2_CFLAGS" not in os.environ:
        try:
            prefix = subprocess.check_output(["sdl2-config", "--prefix"], text=True).strip()
            extra = shlex.split(subprocess.check_output(["sdl2-config", "--cflags"], text=True)) + [f"-I{prefix}/include"]
            link = shlex.split(subprocess.check_output(["sdl2-config", "--libs"], text=True)) + ["-lz"]
        except (OSError, subprocess.CalledProcessError):
            sys.exit("SDL2 was not found. Install it with: brew install sdl2")

    sources, includes = upstream_sources()
    swap = {"main_nx.cpp": main_cpp, "switch_menu.cpp": menu_cpp, "switch_modes.cpp": modes_cpp, "sf2hd_fbneo.cpp": fbneo_cpp}
    sources = [swap.get(s.name, s) for s in sources] + [HERE / "sdl_platform.cpp", HERE / "unused_chips.cpp"]
    common = [f"-I{GEN}", f"-I{GEN / 'shim/x'}", f"-I{HERE / 'compat'}"] + includes + extra + [
        "-D__SWITCH__", "-DSDL_MAIN_HANDLED", "-DLSB_FIRST", "-DBUILD_SDL2", "-DINCLUDE_7Z_SUPPORT=0", "-DUSE_SPEEDHACKS=1",
        "-DMINIZ_NO_ARCHIVE_WRITING_APIS", "-DIMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS", "-D__fastcall=",
        "-O2", "-fno-math-errno", "-fno-strict-aliasing", "-w"]

    def compile_one(src):
        obj = OBJ / (re.sub(r"\W", "_", str(src.relative_to(ROOT) if ROOT in src.parents else src.name)) + ".o")
        dep = obj.with_suffix(".d")
        if obj.exists() and dep.exists():
            files = [f for f in dep.read_text().replace("\\\n", " ").split(":", 1)[1].split()]
            if all(os.path.exists(f) and os.path.getmtime(f) <= obj.stat().st_mtime for f in files):
                return src, obj, 0, ""
        flags = list(common)
        if src.suffix != ".c":
            flags += ["-std=gnu++17", "-Wno-c++11-narrowing"]
        if src.name == "sf2hd_fbneo.cpp":
            flags += [f"-I{ROOT / 'third_party/fightcade-fbneo/src/sf2hd'}", "-include", str(GEN / "switch_compat.h")]
        if src.name == "sf2hd_core.cpp":
            flags += ["-D__declspec(x)=__attribute__((x))"]
        cmd = (cc if src.suffix == ".c" else cxx) + flags + ["-MMD", "-MF", str(dep), "-c", str(src), "-o", str(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        return src, obj, r.returncode, r.stderr

    objs, failed = [], []
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as ex:
        for n, (src, obj, rc, err) in enumerate(ex.map(compile_one, sources), 1):
            print(f"\r[{n}/{len(sources)}] {src.name:<32}", end="", flush=True)
            objs.append(str(obj))
            if rc:
                failed.append((src, err))
    print()
    for src, err in failed:
        print(f"FAILED {src}\n{err[:6000]}", file=sys.stderr)
    if failed:
        sys.exit(f"{len(failed)} files failed")

    exe = BUILD / "sf2hd"
    r = subprocess.run(cxx + objs + link + ["-o", str(exe)], capture_output=True, text=True)
    if r.returncode:
        sys.exit("LINK FAILED\n" + r.stderr[:60000])
    print(f"Built {exe}")


if __name__ == "__main__":
    main()
