#!/bin/sh
# Install the separation engine and JUCE (Apple silicon Mac).
# Needs Apple's command line tools: xcode-select --install
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
BASE="$HOME/Library/Application Support/StemSeparator"
export UV_PYTHON_INSTALL_DIR="$BASE/python" UV_CACHE_DIR="$BASE/cache"
mkdir -p "$BASE/bin" "$BASE/models" "$BASE/engine"

if [ ! -x "$BASE/bin/uv" ]; then
    tmp=$(mktemp -d)
    url=https://github.com/astral-sh/uv/releases/latest/download/uv-aarch64-apple-darwin.tar.gz
    (cd "$tmp" && curl -fsSLO "$url" && curl -fsSLO "$url.sha256" &&
        shasum -a 256 -c uv-aarch64-apple-darwin.tar.gz.sha256 && tar xzf uv-aarch64-apple-darwin.tar.gz)
    cp "$tmp/uv-aarch64-apple-darwin/uv" "$BASE/bin/"
    rm -rf "$tmp"
fi

[ -d "$BASE/venv" ] || "$BASE/bin/uv" venv --python 3.12 --managed-python "$BASE/venv"
"$BASE/bin/uv" pip install --python "$BASE/venv/bin/python" -r "$HERE/requirements.txt"
ln -sf "$("$BASE/venv/bin/python" -I -c 'import imageio_ffmpeg as i; print(i.get_ffmpeg_exe())')" "$BASE/bin/ffmpeg"

[ -d "$BASE/JUCE" ] || git clone --depth 1 --branch 9.0.7 https://github.com/juce-framework/JUCE.git "$BASE/JUCE"

cp "$HERE/engine/separate.py" "$BASE/engine/"
echo "Done. Now run: sh build.sh. The model (667 MB) downloads on first use."
