#!/usr/bin/env bash
# Paths are relative to the repository root (override with ROOT=..., NDK=..., DEVICE_LIBS=...).
set -euo pipefail
ROOT="${ROOT:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}"
NDK="${NDK:-$ROOT/toolchain/android-ndk-r27c}"
CXX="$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android31-clang++"
AR="$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/llvm-ar"
SRC="$ROOT/src"
GEN="$ROOT/gen"
COMPAT="$ROOT/compat"
OUT="$ROOT/build"
mkdir -p "$OUT/obj/aidl" "$OUT/obj/fmq" "$OUT/obj/base" "$OUT/obj/session" "$OUT/lib64"

INCLUDES=(
  -I"$COMPAT"
  -I"$GEN/include"
  -I"$SRC/bt_audio_utils/aidl_session"
  -I"$SRC/libfmq/include"
  -I"$SRC/libfmq/base"
  -I"$SRC/inc/binder_ndk_cpp"
  -I"$SRC/inc/binder_ndk_platform"
  -I"$SRC/inc/libhardware"
  -I"$SRC/inc/system_media_audio"
  -I"$SRC/inc/audio_utils"
  -I"$SRC/inc/libcutils"
  -I"$SRC/inc/libbase"
  -I"$SRC/inc/libutils"
  -I"$SRC/inc/liblog"
  -I"$SRC/inc/libsystem"
)

COMMON_FLAGS=(
  -ffile-prefix-map="$ROOT"=. -fmacro-prefix-map="$ROOT"=. -std=c++20 -O2 -fPIC -Wall -Wno-unused-parameter -Wno-sign-compare -Wno-deprecated-declarations
  -D__ANDROID_VNDK__
  "${INCLUDES[@]}"
)

echo "=== [1/3] Compiling AIDL V4 NDK C++ sources (139 files) in parallel ==="
find "$GEN/src" -name "*.cpp" | sort | xargs -P 8 -I{} bash -c 'f="$1"; obj="$2/$(echo "$f" | sed "s|.*/gen/src/||; s|/|_|g").o"; "$3" "${@:4}" -fvisibility=hidden -c "$f" -o "$obj"' _ {} "$OUT/obj/aidl" "$CXX" "${COMMON_FLAGS[@]}"
"$AR" rcs "$OUT/libaidl_v4.a" "$OUT/obj/aidl"/*.o
echo "Built libaidl_v4.a ($(du -h "$OUT/libaidl_v4.a" | cut -f1))"

echo "=== [2/3] Compiling libfmq + libbase_compat ==="
"$CXX" "${COMMON_FLAGS[@]}" -fvisibility=hidden -c "$SRC/libfmq/EventFlag.cpp" -o "$OUT/obj/fmq/EventFlag.o"
"$CXX" "${COMMON_FLAGS[@]}" -fvisibility=hidden -c "$SRC/libfmq/FmqInternal.cpp" -o "$OUT/obj/fmq/FmqInternal.o"
"$AR" rcs "$OUT/libfmq_static.a" "$OUT/obj/fmq"/*.o

"$CXX" "${COMMON_FLAGS[@]}" -fvisibility=hidden -c "$COMPAT/libbase_compat.cpp" -o "$OUT/obj/base/libbase_compat.o"
"$CXX" "${COMMON_FLAGS[@]}" -fvisibility=hidden -c "$SRC/libbase_src/stringprintf.cpp" -o "$OUT/obj/base/stringprintf.o"
"$CXX" "${COMMON_FLAGS[@]}" -fvisibility=hidden -c "$SRC/libbase_src/strings.cpp" -o "$OUT/obj/base/strings.o"
"$AR" rcs "$OUT/libbase_compat.a" "$OUT/obj/base"/*.o
echo "Built libfmq_static.a + libbase_compat.a"
