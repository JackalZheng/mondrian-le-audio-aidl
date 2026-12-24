#!/usr/bin/env bash
# Paths are relative to the repository root (override with ROOT=..., NDK=..., DEVICE_LIBS=...).
set -euo pipefail
ROOT="${ROOT:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}"
NDK="${NDK:-$ROOT/toolchain/android-ndk-r27c}"
CXX="$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android31-clang++"
SRC="$ROOT/src"
GEN="$ROOT/gen"
COMPAT="$ROOT/compat"
DEV="${DEVICE_LIBS:-$ROOT/device_libs}"
OUT="$ROOT/build"
mkdir -p "$OUT/obj/session" "$OUT/obj/impl" "$OUT/obj/hw" "$OUT/obj/svc" "$OUT/dist/bin/hw" "$OUT/dist/lib64/hw"

INCLUDES=(
  -I"$COMPAT"
  -I"$GEN/include"
  -I"$SRC/bt_audio_utils/aidl_session"
  -I"$SRC/bt_audio_default"
  -I"$SRC/audio_bluetooth_hw"
  -I"$SRC/libfmq/include"
  -I"$SRC/libfmq/base"
  -I"$SRC/inc/binder_ndk_cpp"
  -I"$SRC/inc/binder_ndk_platform"
  -I"$SRC/inc/libhardware" -I"$SRC/inc/libhardware_all"
  -I"$SRC/inc/system_media_audio"
  -I"$SRC/inc/audio_utils"
  -I"$SRC/inc/libcutils"
  -I"$SRC/inc/libbase"
  -I"$SRC/inc/libutils"
  -I"$SRC/inc/libutils_binder"
  -I"$SRC/inc/liblog"
  -I"$SRC/inc/libsystem"
)

CFLAGS=(
  -ffile-prefix-map="$ROOT"=. -fmacro-prefix-map="$ROOT"=. -std=c++20 -O2 -fPIC -Wall -Wno-unused-parameter -Wno-sign-compare -Wno-deprecated-declarations -Wno-unused-variable -Wno-inconsistent-missing-override -Wno-deprecated-anon-enum-enum-conversion
  -D__ANDROID_VNDK__
  "${INCLUDES[@]}"
)

echo "=== [1/4] Building libbluetooth_audio_session_aidl.so ==="
"$CXX" "${CFLAGS[@]}" -c "$SRC/bt_audio_utils/aidl_session/BluetoothAudioSession.cpp" -o "$OUT/obj/session/BluetoothAudioSession.o"
"$CXX" "${CFLAGS[@]}" -c "$SRC/bt_audio_utils/aidl_session/BluetoothAudioCodecs.cpp" -o "$OUT/obj/session/BluetoothAudioCodecs.o"
"$CXX" "${CFLAGS[@]}" -c "$COMPAT/stub_offload_codecs.cpp" -o "$OUT/obj/session/stub_offload_codecs.o"
"$CXX" -shared -Wl,-soname,libbluetooth_audio_session_aidl.so \
  -static-libstdc++ -Wl,--exclude-libs,ALL \
  "$OUT/obj/session"/*.o \
  "$OUT/libaidl_v4.a" "$OUT/libfmq_static.a" "$OUT/libbase_compat.a" \
  "$DEV/libbinder_ndk.so" "$DEV/libcutils.so" "$DEV/liblog.so" \
  -o "$OUT/dist/lib64/libbluetooth_audio_session_aidl.so"

echo "=== [2/4] Building android.hardware.bluetooth.audio-impl.so ==="
IMPL_SRCS=(
  "$COMPAT/BluetoothAudioProviderFactory_mvp.cpp"
  "$SRC/bt_audio_default/BluetoothAudioProvider.cpp"
  "$SRC/bt_audio_default/LeAudioSoftwareAudioProvider.cpp"
  "$SRC/bt_audio_default/A2dpSoftwareAudioProvider.cpp"
  "$SRC/bt_audio_default/HearingAidAudioProvider.cpp"
  "$SRC/bt_audio_default/HfpSoftwareAudioProvider.cpp"
  "$SRC/bt_audio_default/service.cpp"
)
for f in "${IMPL_SRCS[@]}"; do
  b=$(basename "$f" .cpp)
  "$CXX" "${CFLAGS[@]}" -fvisibility=hidden -c "$f" -o "$OUT/obj/impl/$b.o"
done
"$CXX" -shared -Wl,-soname,android.hardware.bluetooth.audio-impl.so \
  -static-libstdc++ -Wl,--exclude-libs,ALL \
  "$OUT/obj/impl"/*.o \
  "$OUT/dist/lib64/libbluetooth_audio_session_aidl.so" \
  "$OUT/libaidl_v4.a" "$OUT/libfmq_static.a" "$OUT/libbase_compat.a" \
  "$DEV/libbinder_ndk.so" "$DEV/libcutils.so" "$DEV/liblog.so" \
  -o "$OUT/dist/lib64/android.hardware.bluetooth.audio-impl.so"

echo "=== [3/4] Building audio.bluetooth.default.so ==="
HW_SRCS=(
  "$SRC/audio_bluetooth_hw/audio_bluetooth_hw.cc"
  "$SRC/audio_bluetooth_hw/device_port_proxy.cc"
  "$SRC/audio_bluetooth_hw/stream_apis.cc"
  "$SRC/audio_bluetooth_hw/utils.cc"
)
for f in "${HW_SRCS[@]}"; do
  b=$(basename "$f" .cc)
  "$CXX" "${CFLAGS[@]}" -c "$f" -o "$OUT/obj/hw/$b.o"
done
"$CXX" -shared -Wl,-soname,audio.bluetooth.default.so \
  -static-libstdc++ -Wl,--exclude-libs,ALL \
  "$OUT/obj/hw"/*.o \
  "$OUT/dist/lib64/libbluetooth_audio_session_aidl.so" \
  "$OUT/libaidl_v4.a" "$OUT/libfmq_static.a" "$OUT/libbase_compat.a" \
  "$DEV/libbinder_ndk.so" "$DEV/libcutils.so" "$DEV/liblog.so" \
  -o "$OUT/dist/lib64/hw/audio.bluetooth.default.so"

echo "=== [4/4] Building android.hardware.audio.service_64 ==="
"$CXX" "${CFLAGS[@]}" -c "$COMPAT/service_v31.cpp" -o "$OUT/obj/svc/service_v31.o"
"$CXX" -pie -static-libstdc++ -Wl,--exclude-libs,ALL \
  "$OUT/obj/svc/service_v31.o" \
  "$DEV/libbinder.so" "$DEV/libhidlbase.so" "$DEV/libbinder_ndk.so" \
  "$DEV/libcutils.so" "$DEV/liblog.so" "$DEV/libutils.so" \
  -ldl -o "$OUT/dist/bin/hw/android.hardware.audio.service_64"

echo "=== ALL 4 ELFS BUILT SUCCESSFULLY ==="
ls -lh "$OUT/dist/bin/hw/android.hardware.audio.service_64" "$OUT/dist/lib64/libbluetooth_audio_session_aidl.so" "$OUT/dist/lib64/android.hardware.bluetooth.audio-impl.so" "$OUT/dist/lib64/hw/audio.bluetooth.default.so"
