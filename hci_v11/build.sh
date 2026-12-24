#!/usr/bin/env bash
set -euo pipefail

ROOT="${ROOT:-$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)}"
DIR=$ROOT/hci_v11
NDK="${NDK:-$ROOT/toolchain/android-ndk-r27c}/toolchains/llvm/prebuilt/linux-x86_64"
CXX=$NDK/bin/aarch64-linux-android31-clang++
DEVLIBS="${DEVICE_LIBS:-$ROOT/device_libs}"
VLIBS="${VLIBS:-$DIR/vendor_libs}"
OUT=$DIR/out

mkdir -p "$OUT"

CFLAGS=(
  -std=c++17
  -ffile-prefix-map="$ROOT"=. -fmacro-prefix-map="$ROOT"=.
  -O2
  -fPIE
  -Wall -Wextra -Wno-unused-parameter
  -fno-exceptions
  -fno-rtti
  -isystem "$DIR/inc"
  -I "$DIR/inc"
  -I "$ROOT/src/inc/libutils_binder" -I "$ROOT/src/inc/libutils"
  -I "$ROOT/src/inc/libcutils"
  -I "$ROOT/src/inc/liblog"
  -I "$ROOT/src/inc/libsystem"
)

LDFLAGS=(
  -pie
  -Wl,-z,relro,-z,now
  -Wl,--as-needed
  -nodefaultlibs
  -L"$VLIBS"
  -L"$DEVLIBS"
  -Wl,-rpath-link,"$VLIBS"
  -Wl,-rpath-link,"$DEVLIBS"
)

LIBS=(
  "$VLIBS/android.hardware.bluetooth@1.1.so"
  "$VLIBS/android.hardware.bluetooth@1.0.so"
  "$DEVLIBS/libhidlbase.so"
  "$DEVLIBS/libutils.so"
  "$DEVLIBS/libcutils.so"
  -llog
  "$VLIBS/libqti_vndfwk_detect_vendor.so"
  "$DEVLIBS/libc++.so"
  -lc -lm -ldl
)

echo "[1/2] Compiling BluetoothHciV11.cpp & service_main.cpp..."
"$CXX" "${CFLAGS[@]}" -c "$DIR/src/BluetoothHciV11.cpp" -o "$OUT/BluetoothHciV11.o"
"$CXX" "${CFLAGS[@]}" -c "$DIR/src/service_main.cpp"    -o "$OUT/service_main.o"

echo "[2/2] Linking android.hardware.bluetooth@1.0-service-qti..."
"$CXX" "${LDFLAGS[@]}" "$OUT/BluetoothHciV11.o" "$OUT/service_main.o" "${LIBS[@]}"   -o "$OUT/android.hardware.bluetooth@1.0-service-qti"

# Copy verified AOSP android.hardware.bluetooth@1.1.so to out/
cp -f "$VLIBS/android.hardware.bluetooth@1.1.so" "$OUT/android.hardware.bluetooth@1.1.so"

echo "[OK] Build succeeded!"
ls -lh "$OUT"
