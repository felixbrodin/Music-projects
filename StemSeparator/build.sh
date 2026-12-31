#!/bin/sh
# Build the plugin and install it where Cubase looks for it.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
BASE="$HOME/Library/Application Support/StemSeparator"
PATH="$BASE/venv/bin:$PATH"

cmake -S "$HERE/plugin" -B "$BASE/build" -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build "$BASE/build"

mkdir -p "$HOME/Library/Audio/Plug-Ins/VST3" "$BASE/engine"
rm -rf "$HOME/Library/Audio/Plug-Ins/VST3/Stem Separator.vst3"
cp -R "$BASE/build/StemSeparator_artefacts/Release/VST3/Stem Separator.vst3" "$HOME/Library/Audio/Plug-Ins/VST3/"
cp "$HERE/engine/separate.py" "$BASE/engine/"
echo "Installed. Restart Cubase."
