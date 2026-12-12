"""Create a reproducible manifest of the local music library.

Read-only: walks a directory of audio files and prints JSON with relative
paths, byte sizes and SHA-256 hashes. Useful for checking that the music
on a spare disk has not changed or gone missing.
"""
import argparse
import hashlib
import json
import sys
from pathlib import Path

AUDIO = {".mp3", ".flac", ".ogg", ".opus", ".m4a", ".wav", ".aac"}


def digest(path, chunk=1024 * 1024):
    h = hashlib.sha256()
    with path.open("rb") as f:
        while True:
            block = f.read(chunk)
            if not block:
                break
            h.update(block)
    return h.hexdigest()


def scan(root):
    root = Path(root)
    if not root.is_dir():
        raise SystemExit(f"not a directory: {root}")
    items = []
    for path in sorted(root.rglob("*")):
        if path.is_file() and path.suffix.lower() in AUDIO:
            items.append({
                "path": path.relative_to(root).as_posix(),
                "size": path.stat().st_size,
                "sha256": digest(path),
            })
    return {"root": str(root), "count": len(items), "files": items}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, nargs="?", default=Path("audio_source"))
    parser.add_argument("--output", type=Path, help="write JSON here instead of stdout")
    args = parser.parse_args(argv)
    result = scan(args.directory)
    text = json.dumps(result, indent=2, ensure_ascii=False) + "\n"
    if args.output:
        args.output.write_text(text, encoding="utf-8")
        print(f"wrote {args.output} ({result['count']} files)", file=sys.stderr)
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
