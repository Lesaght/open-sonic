#!/usr/bin/env bash
# Build a self-contained x86-64 AppImage from a staged Linux bundle.
#
# Usage: build-appimage.sh <staging-dir> <output.AppImage>
#
# <staging-dir> must contain SoniCPort, audio_source/ and run-linux.sh (the
# linux job in .github/workflows/build-matrix.yml produces exactly that).
# Set LINUXDEPLOY / APPIMAGETOOL to reuse local copies of the tools.
set -euo pipefail

STAGING="${1:?usage: build-appimage.sh <staging-dir> <output.AppImage>}"
OUTPUT="${2:?usage: build-appimage.sh <staging-dir> <output.AppImage>}"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
[ -x "$STAGING/SoniCPort" ] || { echo "no executable in $STAGING" >&2; exit 1; }
[ -d "$STAGING/audio_source" ] || { echo "no audio_source in $STAGING" >&2; exit 1; }

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT
APPDIR="$WORK/SoniCPort.AppDir"
mkdir -p "$APPDIR/usr/bin" "$APPDIR/usr/share/SoniCPort" \
         "$APPDIR/usr/share/applications" "$APPDIR/usr/share/icons/hicolor/256x256/apps"

cp "$STAGING/SoniCPort" "$APPDIR/usr/bin/"
cp -R "$STAGING/audio_source" "$APPDIR/usr/share/SoniCPort/"
cp "$ROOT/packaging/appimage/SoniCPort.desktop" "$APPDIR/usr/share/applications/"
cp "$ROOT/ios/resources/AppIcon.png" "$APPDIR/usr/share/icons/hicolor/256x256/apps/SoniCPort.png"
cp "$ROOT/packaging/appimage/AppRun" "$APPDIR/AppRun"
chmod +x "$APPDIR/usr/bin/SoniCPort" "$APPDIR/AppRun"

fetch() {
	local dest="$1" url="$2"
	if [ ! -x "$dest" ]; then
		echo "==> Downloading $(basename "$dest")"
		curl -fL --retry 3 -o "$dest" "$url"
		chmod +x "$dest"
	fi
}

LINUXDEPLOY="${LINUXDEPLOY:-$WORK/linuxdeploy-x86_64.AppImage}"
APPIMAGETOOL="${APPIMAGETOOL:-$WORK/appimagetool-x86_64.AppImage}"
fetch "$LINUXDEPLOY" \
  "https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage"
fetch "$APPIMAGETOOL" \
  "https://github.com/AppImage/AppImageKit/releases/download/continuous/appimagetool-x86_64.AppImage"

echo "==> Bundling dependencies"
"$LINUXDEPLOY" --appdir "$APPDIR" \
  --desktop-file "$APPDIR/usr/share/applications/SoniCPort.desktop" \
  --icon-file "$APPDIR/usr/share/icons/hicolor/256x256/apps/SoniCPort.png" \
  --custom-apprun "$APPDIR/AppRun"

echo "==> Creating AppImage"
mkdir -p "$(dirname "$OUTPUT")"
ARCH=x86_64 "$APPIMAGETOOL" "$APPDIR" "$OUTPUT"
echo "Built: $OUTPUT"
