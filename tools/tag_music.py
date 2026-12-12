"""Write minimal ID3v2.3 tags to MP3 files (no external dependencies).

Used to make locally stored music readable by Navidrome / Subsonic clients.
The tool only touches files given on the command line; it never reads the
game sources or changes build configuration.
"""
import argparse
import os
import sys
from pathlib import Path


def synchsafe(size):
    return bytes([(size >> 21) & 0x7f, (size >> 14) & 0x7f,
                  (size >> 7) & 0x7f, size & 0x7f])


def unsynchsafe(data):
    return (data[0] << 21) | (data[1] << 14) | (data[2] << 7) | data[3]


def text_frame(frame_id, text):
    raw = text.encode("latin-1", "replace")[:255]
    # ID3v2.3 frame size counts the whole data block, including the
    # one-byte text encoding that follows the frame header.
    size = len(raw) + 1
    frame = frame_id.encode("ascii") + size.to_bytes(4, "big") + b"\x00\x00"
    return frame + b"\x00" + raw


def build_id3v2(title, artist, album):
    frames = b"".join([
        text_frame("TIT2", title),
        text_frame("TPE1", artist),
        text_frame("TALB", album),
    ])
    return b"ID3\x03\x00\x00" + synchsafe(len(frames)) + frames


def strip_existing_tags(data):
    if data[:3] == b"ID3" and len(data) >= 10:
        data = data[10 + unsynchsafe(data[6:10]):]
    if len(data) >= 128 and data[-128:-125] == b"TAG":
        data = data[:-128]
    return data


def tag_file(path, title, artist, album, dry_run=False):
    data = path.read_bytes()
    audio = strip_existing_tags(data)
    tag = build_id3v2(title, artist, album)
    if dry_run:
        print(f"[dry-run] {path}: title={title!r} artist={artist!r} album={album!r}")
        return
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_bytes(tag + audio)
    os.replace(tmp, path)
    print(f"tagged {path}: title={title!r} artist={artist!r} album={album!r}")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="+", type=Path, help="MP3 files to tag")
    parser.add_argument("--title", help="track title (default: filename stem)")
    parser.add_argument("--artist", default="Unknown Artist")
    parser.add_argument("--album", default="Unknown Album")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)

    files = []
    for item in args.files:
        if item.is_dir():
            files.extend(sorted(item.rglob("*.mp3")))
        else:
            files.append(item)

    if not files:
        parser.error("no MP3 files found")

    for path in files:
        if not path.is_file():
            print(f"skip (not a file): {path}", file=sys.stderr)
            continue
        tag_file(path, args.title or path.stem, args.artist, args.album, args.dry_run)
    return 0


if __name__ == "__main__":
    sys.exit(main())
