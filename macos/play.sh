#!/bin/bash
# Build SF2HD for macOS if needed, then start it.
# Usage: bash macos/play.sh [data folder]   (the folder that holds sf2hd/ and roms/sf2ce.zip)
set -euo pipefail
DATA="${1:-$HOME/Downloads/SF2HD}"
HERE="$(cd "$(dirname "$0")" && pwd)"
[ "$(uname -s)" = Darwin ] || { echo "This script is for macOS."; exit 1; }
xcode-select -p >/dev/null 2>&1 || { echo "Run 'xcode-select --install' first, then retry."; exit 1; }
if ! command -v sdl2-config >/dev/null 2>&1; then
  command -v brew >/dev/null 2>&1 || { echo "Homebrew is needed to install SDL2: https://brew.sh"; exit 1; }
  echo "Installing SDL2 with Homebrew..."
  brew install sdl2
fi
python3 "$HERE/build.py"
exec "$HERE/build/sf2hd" "$DATA"
