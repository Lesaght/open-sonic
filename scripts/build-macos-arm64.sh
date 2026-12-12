#!/usr/bin/env bash
# Cross-build SoniCPort for macOS arm64 (Apple Silicon, M1+) from Linux.
#
# Uses zig as the C compiler and a macOS SDK. Everything is cached under
# $WORK (default /tmp/opencode/macos) and re-downloaded when missing, so the
# build survives tmp cleanup.
#
#   ./scripts/build-macos-arm64.sh [WORK_DIR]
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="${1:-/tmp/opencode/macos}"
SDK="$WORK/MacOSX11.3.sdk"
SDK_URL="https://github.com/phracker/MacOSX-SDKs/releases/download/11.3/MacOSX11.3.sdk.tar.xz"
VENV="$WORK/venv"

mkdir -p "$WORK"

# --- zig (via pip) -----------------------------------------------------------
if ! "$VENV/bin/python" -c "import ziglang" 2>/dev/null; then
    echo "==> Installing zig (python ziglang package)"
    [ -x "$VENV/bin/python" ] || python3 -m venv "$VENV"
    "$VENV/bin/pip" -q install ziglang
fi
ZIG="$("$VENV/bin/python" -c 'import ziglang, os; print(os.path.join(os.path.dirname(ziglang.__file__), "zig"))')"
chmod +x "$ZIG"

# --- macOS SDK ----------------------------------------------------------------
if [ ! -d "$SDK" ]; then
    echo "==> Downloading macOS SDK"
    curl -L "$SDK_URL" -o "$WORK/sdk.tar.xz"
    tar xf "$WORK/sdk.tar.xz" -C "$WORK"
fi

# --- helper wrappers ----------------------------------------------------------
cat > "$WORK/zig-cc" <<EOF
#!/bin/sh
exec "$ZIG" cc "\$@"
EOF
cat > "$WORK/zig-cxx" <<EOF
#!/bin/sh
exec "$ZIG" c++ "\$@"
EOF
cat > "$WORK/zig-ar" <<EOF
#!/bin/sh
exec "$ZIG" ar "\$@"
EOF
cat > "$WORK/zig-ranlib" <<EOF
#!/bin/sh
exec "$ZIG" ranlib "\$@"
EOF
printf '#!/bin/sh\nexit 0\n' > "$WORK/install_name_tool"
chmod +x "$WORK"/zig-cc "$WORK"/zig-cxx "$WORK"/zig-ar "$WORK"/zig-ranlib "$WORK"/install_name_tool

# --- toolchain file -----------------------------------------------------------
cat > "$WORK/toolchain.cmake" <<EOF
set(CMAKE_SYSTEM_NAME Darwin)
set(CMAKE_SYSTEM_PROCESSOR arm64)
set(CMAKE_OSX_ARCHITECTURES arm64)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0")
set(CMAKE_OSX_SYSROOT "$SDK")

set(CMAKE_C_COMPILER   "$WORK/zig-cc" CACHE STRING "" FORCE)
set(CMAKE_CXX_COMPILER "$WORK/zig-cxx" CACHE STRING "" FORCE)
set(CMAKE_OBJC_COMPILER "$WORK/zig-cc" CACHE STRING "" FORCE)
set(CMAKE_C_COMPILER_TARGET   "aarch64-macos.11.0")
set(CMAKE_CXX_COMPILER_TARGET "aarch64-macos.11.0")
set(CMAKE_OBJC_COMPILER_TARGET "aarch64-macos.11.0")

set(CMAKE_AR "$WORK/zig-ar" CACHE FILEPATH "" FORCE)
set(CMAKE_RANLIB "$WORK/zig-ranlib" CACHE FILEPATH "" FORCE)
set(CMAKE_C_COMPILER_AR "$WORK/zig-ar" CACHE FILEPATH "" FORCE)
set(CMAKE_C_COMPILER_RANLIB "$WORK/zig-ranlib" CACHE FILEPATH "" FORCE)
set(CMAKE_INSTALL_NAME_TOOL "$WORK/install_name_tool" CACHE FILEPATH "" FORCE)

set(ZIG_FLAGS "-isysroot $SDK -iframework $SDK/System/Library/Frameworks -F $SDK/System/Library/Frameworks -isystem $SDK/usr/include")
set(CMAKE_C_FLAGS_INIT   "\${ZIG_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "\${ZIG_FLAGS}")
set(CMAKE_OBJC_FLAGS_INIT "\${ZIG_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS_INIT "\${ZIG_FLAGS} -L$SDK/usr/lib -L$SDK/usr/lib/system")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "\${ZIG_FLAGS} -L$SDK/usr/lib -L$SDK/usr/lib/system")

set(CMAKE_FIND_ROOT_PATH "$SDK")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
EOF

# --- vendored mpg123 for macOS arm64 -----------------------------------------
MPG="$ROOT/android/app/jni/mpg123"
MPGB="$WORK/mpg123"
mkdir -p "$MPGB/obj"
echo "==> Building vendored mpg123"
CFLAGS="--target=aarch64-macos.11.0 -O2 -DNDEBUG -DHAVE_CONFIG_H -DOPT_GENERIC -DREAL_IS_FLOAT -DNO_FEATURE_REPORT -Doff64_t=off_t -Dlseek64=lseek -isysroot $SDK -I$MPG/include -I$MPG -I$MPG/libmpg123 -I$MPG/common -I$MPG/compat -I$MPG/include_src"
rm -f "$MPGB/obj"/*.o
for f in "$MPG"/libmpg123/*.c "$MPG"/compat/compat.c "$MPG"/compat/compat_str.c; do
    n="$(basename "$f")"
    case "$n" in
        dct64_altivec.c|dct64_avx*.c|dct64_i386.c|dct64_i486.c|dct64_x86_64*.c|\
        dct64_neon*.c|dct64_sse.c|calctables.c|testcpu.c|feature.c|system.c|\
        getcpuflags*.c|synth_*.c) continue ;;
    esac
    "$WORK/zig-cc" $CFLAGS -w -c "$f" -o "$MPGB/obj/$n.o"
done
"$WORK/zig-ar" rcs "$MPGB/libmpg123.a" "$MPGB"/obj/*.o
"$WORK/zig-ranlib" "$MPGB/libmpg123.a"

cat > "$MPGB/pkg-config-shim" <<EOF
#!/bin/sh
case "\$1" in
  --modversion) echo 1.33.7 ;;
  --cflags) echo "-I$MPG/include" ;;
  --libs) echo "-L$MPGB -lmpg123" ;;
  *) exit 0 ;;
esac
EOF
chmod +x "$MPGB/pkg-config-shim"

# --- configure + build -------------------------------------------------------
echo "==> Configuring SoniCPort for macOS arm64"
rm -rf "$WORK/build"
cmake -S "$ROOT" -B "$WORK/build" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$WORK/toolchain.cmake" \
    -DCMAKE_BUILD_TYPE=Release \
    -DSDL_PIPEWIRE=OFF \
    -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
    -DBUILD_DIRECTORY="$WORK/bin" \
    -DPKG_CONFIG_EXECUTABLE="$MPGB/pkg-config-shim"

echo "==> Building"
cmake --build "$WORK/build" --parallel

OUT="$ROOT/bin/SoniCPort-macos-arm64"
cp "$WORK/bin/SoniCPort" "$OUT"
echo "Built: $OUT ($(file -b "$OUT" | cut -d, -f1-2))"
