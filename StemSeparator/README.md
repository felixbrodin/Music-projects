# Stem Separator

A VST3 plugin for Cubase that splits a song into guitar, bass, drums, vocals, piano and other.
The first use: isolating guitar tracks as tone references for an Axe-Fx Mark V style preset.

## Use it in Cubase

1. Restart Cubase after installing.
2. Add **Stem Separator** as an insert on any audio track (it passes audio through unchanged).
3. Drop songs or an album folder on the window, or press **Choose songs**.
4. Drag a finished stem from the list onto a track.

Results go to `Desktop/Separated tracks/<album>/<song>/`. Finished songs are skipped on a rerun.

Separation is not real time: it runs in the background on whole files.

## Without Cubase

```sh
S="$HOME/Library/Application Support/StemSeparator"
"$S/venv/bin/python" -I "$S/engine/separate.py" --out ~/Desktop/"Separated tracks" ~/Desktop/"Stem source"
```

## Install from source (Apple silicon)

```sh
xcode-select --install
sh setup.sh
sh build.sh
```

## Parts

- `plugin/` - JUCE VST3 plugin (universal binary). It starts the engine as a separate process.
- `engine/separate.py` - runs the BS-Roformer-SW model through
  [audio-separator](https://github.com/nomadkaraoke/python-audio-separator).

## Status (2026-12-31)

- Built, installed and loaded in a test host. Not yet tried inside Cubase.
- Tested on one of our own guitar takes mixed with simple synthetic drums. Real metal mixes are harder.
- The guitar stem holds all guitars together; left, right and lead are not split apart.
- Next: separate the reference albums, then build the Axe-Fx preset.

## Licences

JUCE is used under its own licence (AGPLv3 or a JUCE licence); check it before sharing a built plugin.
The model is a community model by jarredou. No model files or music belong in this repo.
