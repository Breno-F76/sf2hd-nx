# SF2HD for macOS (Apple Silicon)

Native build of the Switch port by Breno, based on SF2HD by Alex Cruz and FinalBurn Neo.
Non-commercial use only. Not affiliated with Capcom. No ROM or artwork is included.

    bash macos/play.sh                     # data in ~/Downloads/SF2HD
    bash macos/play.sh /path/to/SF2HD      # another data folder

| Keys | Player 1 | Player 2 |
|---|---|---|
| Move | Arrow keys | Keypad 8 5 4 6 |
| Punches | Q W E | U I O |
| Kicks | A S D | J K L |
| Start / coin | 1 / 5 | 2 / 6 |

ESC: pause menu. Cmd+F (or F11, or the Graphics page): full screen, remembered for the next start. Cmd+Q: quit. Enter confirms in menus.
Controllers are detected automatically; the right-hand face button confirms.

## How it works

- `compat/` and `sdl_platform.cpp` replace the Switch system libraries with SDL2 and OpenGL 4.1.
- The game draws on a 16:9 canvas (at most 1920x1080), scaled and centred in the window with black bars.
- `build.py` takes the source list from `build_switch.py`. Upstream files stay unmodified: a few get small
  changes in copies under `macos/build/gen`.
- `english.py` holds the English text of the launcher and menus (Portuguese upstream).
- The online updater is disabled, because upstream turns off TLS certificate checks.
- The 3D stage meshes of SF2HD 1.0.7 are not drawn. The painted HD stages with dynamic lighting are used instead.
- Log: `sf2hd_mac.log` in the data folder. Set `SF2HD_MAC_DEBUG=1` for more detail in `sf2hd/sf2hd.log`.
