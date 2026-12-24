#!/usr/bin/env python3
import os, subprocess, glob, sys

# Repository root (this script lives in scripts/). Override device libs with DEVICE_LIBS.
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

DEV_DIR = os.environ.get("DEVICE_LIBS", os.path.join(ROOT, "device_libs"))
DIST_DIR = os.environ.get("DIST_DIR", os.path.join(ROOT, "build", "dist"))

def get_defined_syms(path):
    out = subprocess.check_output(["nm", "-D", "--defined-only", path], text=True, stderr=subprocess.DEVNULL)
    syms = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3:
            syms.add(parts[2].split("@")[0])
    return syms

def get_undef_syms(path):
    out = subprocess.check_output(["nm", "-D", "--undefined-only", path], text=True, stderr=subprocess.DEVNULL)
    syms = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 2:
            if parts[0] == "w": continue
            syms.append(parts[1].split("@")[0])
    return syms

def get_needed(path):
    out = subprocess.check_output(["readelf", "-d", path], text=True)
    needed = []
    for line in out.splitlines():
        if "(NEEDED)" in line:
            needed.append(line.split("[")[1].split("]")[0])
    return needed

defined_by_lib = {}
for p in glob.glob(os.path.join(DEV_DIR, "*.so")):
    defined_by_lib[os.path.basename(p)] = get_defined_syms(p)

# Include our own newly built libbluetooth_audio_session_aidl.so
own_session = os.path.join(DIST_DIR, "lib64/libbluetooth_audio_session_aidl.so")
defined_by_lib["libbluetooth_audio_session_aidl.so"] = get_defined_syms(own_session)

targets = [
    os.path.join(DIST_DIR, "bin/hw/android.hardware.audio.service_64"),
    os.path.join(DIST_DIR, "lib64/libbluetooth_audio_session_aidl.so"),
    os.path.join(DIST_DIR, "lib64/android.hardware.bluetooth.audio-impl.so"),
    os.path.join(DIST_DIR, "lib64/hw/audio.bluetooth.default.so"),
]

all_ok = True
for t in targets:
    name = os.path.basename(t)
    needed = get_needed(t)
    missing_libs = [lib for lib in needed if lib not in defined_by_lib]
    # Strict: resolve undefined symbols ONLY against this binary's own NEEDED libs (not unrelated libs)!
    avail_syms = set()
    for lib in needed:
        avail_syms |= defined_by_lib.get(lib, set())
    undef = get_undef_syms(t)
    missing_syms = [s for s in undef if s not in avail_syms]
    sz = os.path.getsize(t)
    print(f"\n=== {name} ({sz:,} bytes) ===")
    print(f"  NEEDED ({len(needed)}): {needed}")
    print(f"  MISSING LIBS: {missing_libs}")
    print(f"  UND symbols: {len(undef)}, MISSING SYMBOLS: {len(missing_syms)}")
    for s in missing_syms[:20]:
        print(f"    MISSING: {s}")
    if missing_libs or missing_syms:
        all_ok = False

# Also verify critical exports!
print("\n=== CRITICAL EXPORTS CHECK ===")
impl_syms = get_defined_syms(os.path.join(DIST_DIR, "lib64/android.hardware.bluetooth.audio-impl.so"))
hw_syms = get_defined_syms(os.path.join(DIST_DIR, "lib64/hw/audio.bluetooth.default.so"))
print("  android.hardware.bluetooth.audio-impl.so exports createIBluetoothAudioProviderFactory:", "createIBluetoothAudioProviderFactory" in impl_syms)
print("  audio.bluetooth.default.so exports HMI:", "HMI" in hw_syms)
if "createIBluetoothAudioProviderFactory" not in impl_syms or "HMI" not in hw_syms:
    all_ok = False

print("\n=== OVERALL VERDICT:", "PASS (0 missing libs, 0 missing symbols)" if all_ok else "FAIL", "===")
sys.exit(0 if all_ok else 1)
