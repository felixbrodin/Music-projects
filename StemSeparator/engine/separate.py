"""Split songs into stems with BS-Roformer-SW.

usage: separate.py --out DIR FILE_OR_FOLDER...

Each song gets its own folder: DIR/<album folder>/<song>/<song> - Guitar.wav
Lines starting with "@" are read by the plugin.
"""
import argparse
import os
import shutil
import sys
from pathlib import Path

HOME = Path.home() / "Library/Application Support/StemSeparator"
MODEL = "BS-Roformer-SW.ckpt"
STEMS = ["Guitar", "Bass", "Drums", "Vocals", "Piano", "Other"]
AUDIO = {".wav", ".aif", ".aiff", ".flac", ".mp3", ".m4a", ".aac", ".ogg"}


def say(*parts):
    print("@" + " ".join(str(p) for p in parts), flush=True)


def songs(inputs):
    """Yield (file, album name) for every audio file given."""
    for item in map(Path, inputs):
        if item.is_dir():
            for f in sorted(item.rglob("*")):
                if f.suffix.lower() in AUDIO and not f.name.startswith("."):
                    yield f, f.parent.name
        elif item.suffix.lower() in AUDIO:
            yield item, ""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("inputs", nargs="+")
    args = ap.parse_args()

    os.environ["PATH"] = f"{HOME / 'bin'}:{os.environ.get('PATH', '/usr/bin:/bin')}"
    todo = list(songs(args.inputs))
    if not todo:
        say("ERROR no audio files found")
        return 1

    from audio_separator.separator import Separator

    work = HOME / "work" / str(os.getpid())
    work.mkdir(parents=True, exist_ok=True)
    say("STATUS loading model")
    sep = Separator(model_file_dir=str(HOME / "models"), output_dir=str(work), output_format="WAV")
    sep.load_model(MODEL)

    failed = 0
    for n, (song, album) in enumerate(todo, 1):
        dest = Path(args.out) / album / song.stem
        final = {s: dest / f"{song.stem} - {s}.wav" for s in STEMS}
        if all(p.exists() for p in final.values()):
            say(f"STATUS {n}/{len(todo)} already done: {song.stem}")
        else:
            say(f"STATUS {n}/{len(todo)} separating: {song.stem}")
            try:
                for old in work.glob("*.wav"):
                    old.unlink()
                sep.separate(str(song), custom_output_names={s: s for s in STEMS})
                made = {s: work / f"{s}.wav" for s in STEMS}
                missing = [s for s, p in made.items() if not p.exists()]
                if missing:
                    raise RuntimeError("no output for " + ", ".join(missing))
                dest.mkdir(parents=True, exist_ok=True)
                for s in STEMS:
                    shutil.move(made[s], final[s])
            except Exception as e:  # keep going with the rest of the album
                failed += 1
                say(f"ERROR {song.stem}: {e}")
                continue
        for s in STEMS:
            say(f"STEM {final[s]}")

    shutil.rmtree(work, ignore_errors=True)
    say(f"DONE {len(todo) - failed}/{len(todo)}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
