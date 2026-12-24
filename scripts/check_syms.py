#!/usr/bin/env python3
import os, subprocess, glob, sys

# Repository root (this script lives in scripts/).
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

DEV_DIR = os.environ.get("DEVICE_LIBS", os.path.join(ROOT, "device_libs"))
# Optional directory with reference Bluetooth audio libraries (e.g. extracted from a
# ROM that ships an AIDL Bluetooth audio HAL), laid out as bin/hw and lib64.
REF_DIR = sys.argv[1] if len(sys.argv) > 1 else os.environ.get("REF_DIR", os.path.join(ROOT, "ref_libs"))

def get_defined_syms(path):
    out = subprocess.check_output(["nm", "-D", "--defined-only", path], text=True, stderr=subprocess.DEVNULL)
    syms = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3:
            # strip @VERSION
            syms.add(parts[2].split("@")[0])
    return syms

def get_undef_syms(path):
    out = subprocess.check_output(["nm", "-D", "--undefined-only", path], text=True, stderr=subprocess.DEVNULL)
    syms = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 2:
            # skip weak undefined 'w'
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

# Build symbol map of all phone libs + reference BT libs
defined_by_lib = {}
for p in glob.glob(os.path.join(DEV_DIR, "*.so")):
    defined_by_lib[os.path.basename(p)] = get_defined_syms(p)

ref_own = [
    os.path.join(REF_DIR, "lib64/android.hardware.bluetooth.audio-V5-ndk.so"),
    os.path.join(REF_DIR, "lib64/android.hardware.bluetooth.audio-impl.so"),
    os.path.join(REF_DIR, "lib64/libbluetooth_audio_session_aidl.so"),
    os.path.join(REF_DIR, "lib64/hw/audio.bluetooth.default.so"),
]
for p in ref_own:
    defined_by_lib[os.path.basename(p)] = get_defined_syms(p)

targets = [
    os.path.join(REF_DIR, "bin/hw/android.hardware.audio.service"),
    os.path.join(REF_DIR, "lib64/android.hardware.bluetooth.audio-V5-ndk.so"),
    os.path.join(REF_DIR, "lib64/android.hardware.bluetooth.audio-impl.so"),
    os.path.join(REF_DIR, "lib64/libbluetooth_audio_session_aidl.so"),
    os.path.join(REF_DIR, "lib64/hw/audio.bluetooth.default.so"),
]

# Also check all defined symbols across ALL phone libs combined
all_phone_syms = set()
for k, v in defined_by_lib.items():
    all_phone_syms |= v

for t in targets:
    name = os.path.basename(t)
    needed = get_needed(t)
    missing_libs = [lib for lib in needed if lib not in defined_by_lib]
    undef = get_undef_syms(t)
    missing_syms = [s for s in undef if s not in all_phone_syms]
    print(f"\n=== {name} ===")
    print(f"  NEEDED ({len(needed)}): missing_libs={missing_libs}")
    print(f"  UND symbols: {len(undef)}, MISSING against phone VNDK v31 + LLNDK: {len(missing_syms)}")
    for s in missing_syms[:25]:
        print(f"    MISSING SYM: {s}")
    if len(missing_syms) > 25:
        print(f"    ... and {len(missing_syms) - 25} more")
