#!/usr/bin/env bash
# Cross-build SoniCPort for Windows x86-64 from Linux.
#
# The project's root CMakeLists uses pkg-config for libmpg123. A Linux host
# pkg-config returns /usr/include, which breaks the MinGW headers. This
# script builds the vendored mpg123 with the MinGW compiler and provides a
# tiny pkg-config shim pointing at that build, so no host headers leak in.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="${1:-$ROOT/build-win-mingw}"
MPG_SRC="$ROOT/android/app/jni/mpg123"
CC=x86_64-w64-mingw32-gcc
AR=x86_64-w64-mingw32-ar
TOOLCHAIN="$ROOT/toolchain-mingw64.cmake"

mkdir -p "$BUILD/mpg123/obj" "$BUILD/bin"
cd "$BUILD/mpg123/obj"

CXXFLAGS=(-O2 -DNDEBUG -DHAVE_CONFIG_H -DOPT_GENERIC -DREAL_IS_FLOAT -DNO_FEATURE_REPORT
  -I"$MPG_SRC/include" -I"$MPG_SRC" -I"$MPG_SRC/libmpg123"
  -I"$MPG_SRC/common" -I"$MPG_SRC/compat")

echo "==> Building vendored mpg123 for Windows"
for f in "$MPG_SRC"/libmpg123/*.c "$MPG_SRC"/compat/compat.c "$MPG_SRC"/compat/compat_str.c; do
  n="$(basename "$f")"
  case "$n" in
    dct64_altivec.c|dct64_avx.c|dct64_avx_float.c|dct64_i386.c|dct64_i486.c|\
    dct64_neon.c|dct64_neon64.c|dct64_sse.c|dct64_x86_64.c|dct64_x86_64_float.c|\
    dct64_2.c|dct64_vector.c|\
    calctables.c|testcpu.c|feature.c|system.c|getcpuflags*.c|synth_*.c) continue ;;
  esac
  "$CC" "${CXXFLAGS[@]}" -w -c "$f" -o "$(basename "$f" .c).o"
done
"$AR" rcs "$BUILD/mpg123/libmpg123.a" ./*.o

cat > "$BUILD/mpg123/pkg-config-shim" <<EOF
#!/bin/sh
case "\$1" in
  --modversion) echo 1.33.7 ;;
  --cflags) echo "-I$MPG_SRC/include" ;;
  --libs) echo "-L$BUILD/mpg123 -lmpg123" ;;
  --exists|--atleast-version|--exact-version|--max-version) exit 0 ;;
  *) exit 0 ;;
esac
EOF
chmod +x "$BUILD/mpg123/pkg-config-shim"

echo "==> Configuring SoniCPort"
# pkg_check_modules caches its results; drop the old cache so the shim is
# re-queried after any change to the mpg123 paths.
rm -rf "$BUILD/cmake"
cmake -S "$ROOT" -B "$BUILD/cmake" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN" \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
  -DSDL_PIPEWIRE=OFF \
  -DPKG_CONFIG_EXECUTABLE="$BUILD/mpg123/pkg-config-shim"

echo "==> Building"
cmake --build "$BUILD/cmake" --parallel

# The project's CMakeLists forces the output into the repository's bin/.
EXE="$(find "$BUILD/cmake" "$ROOT/bin" -maxdepth 2 -name 'SoniCPort.exe' -type f | head -n 1)"
[ -n "$EXE" ] || { echo "SoniCPort.exe not found" >&2; exit 1; }
cp "$EXE" "$BUILD/bin/SoniCPort.exe"
echo "Built: $BUILD/bin/SoniCPort.exe"
