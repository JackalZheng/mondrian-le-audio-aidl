#!/usr/bin/env python3
"""
Assemble and package the KernelSU / Magisk module zip for
POCO F5 Pro (mondrian) LE Audio AIDL HAL MVP v0.7.7.

Usage:
  pack_ksu.py [--jni PATCHED_LIBBLUETOOTH_JNI] [--impl-qti PATCHED_IMPL_QTI]
              [--hci-service HCI_SERVICE] [--bt11 BLUETOOTH_1_1_SO]
              [--out OUTPUT.zip]

Inputs (none of the proprietary inputs are stored in this repository):
  build/dist/bin/hw/android.hardware.audio.service_64        <- build_step1.sh + build_all.sh
  build/dist/lib64/libbluetooth_audio_session_aidl.so        <- build_step1.sh + build_all.sh
  build/dist/lib64/android.hardware.bluetooth.audio-impl.so  <- build_step1.sh + build_all.sh
  build/dist/lib64/hw/audio.bluetooth.default.so             <- build_step1.sh + build_all.sh
        (installed as audio.bluetooth_aidl.default.so to avoid the AudioFlinger
         loadHwModule_l strncmp("bluetooth_qti", "bluetooth", 9) == 0 collision)
  --jni          v0.7.6 patched libbluetooth_jni.so           <- patch_bt_jni.py
  --impl-qti     patched android.hardware.bluetooth@1.0-impl-qti.so <- hci_v11/patch_impl_qti.py
  --hci-service  android.hardware.bluetooth@1.0-service-qti   <- hci_v11/build.sh
  --bt11         android.hardware.bluetooth@1.1.so            <- hci_v11/build.sh (AOSP HIDL 1.1 lib)

Defaults: --jni ksu_module/files/libbluetooth_jni.so,
          --impl-qti hci_v11/out/android.hardware.bluetooth@1.0-impl-qti.so,
          --hci-service hci_v11/out/android.hardware.bluetooth@1.0-service-qti,
          --bt11 hci_v11/out/android.hardware.bluetooth@1.1.so,
          --out dist/KSU-POCO-F5-Pro-LE-Audio-AIDL-MVP-v0.7.6.zip

The staged module tree is written to build/ksu_stage/ (git-ignored); the tracked
ksu_module/ directory only holds text/config files and is never modified.
"""

import argparse
import hashlib
import os
import shutil
import sys
import zipfile
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.abspath(__file__))
MOD_SRC = os.path.join(ROOT, "ksu_module")
STAGE = os.path.join(ROOT, "build", "ksu_stage")
DIST = os.path.join(ROOT, "build", "dist")
VERSION = "v0.7.7"

EXPECTED = {
    "jni": "09cd7f199987e9d831c713f3464cc78e1b1c4d2cc7014cccd51eb5e788b7b3bd",
    "impl_qti": "c122f973d171ac06f6f3853d7985a6c8d10cda85f82231ab06e687eea0d92db4",
    "hci_service": "8256247c343affc0c7e0a04132f0ffe4ff238300455b5e253f3a7cd64891ea0e",
    "bt11": "fb9a34b27a73249cb6207e6280545ff63f70baad69d5c2a933f2058bd0878027",
}

EXEC_NAMES = ("android.hardware.audio.service_64",
              "android.hardware.bluetooth@1.0-service-qti",
              "update-binary", "customize.sh", "post-fs-data.sh", "service.sh")


def sha256(path):
    with open(path, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()


def need(path, what):
    if not os.path.isfile(path):
        sys.exit(f"ERROR: missing {what}: {path}")
    return path


def place(src, rel, key=None):
    dst = os.path.join(STAGE, rel)
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.copy2(src, dst)
    got = sha256(dst)
    if key and got != EXPECTED[key]:
        sys.exit(f"ERROR: {rel} SHA-256 mismatch\n  expected {EXPECTED[key]}\n  got      {got}")
    print(f"  {rel:70s} {got}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--jni", default=os.path.join(MOD_SRC, "files", "libbluetooth_jni.so"))
    ap.add_argument("--impl-qti", default=os.path.join(ROOT, "hci_v11", "out", "android.hardware.bluetooth@1.0-impl-qti.so"))
    ap.add_argument("--hci-service", default=os.path.join(ROOT, "hci_v11", "out", "android.hardware.bluetooth@1.0-service-qti"))
    ap.add_argument("--bt11", default=os.path.join(ROOT, "hci_v11", "out", "android.hardware.bluetooth@1.1.so"))
    ap.add_argument("--out", default=os.path.join(ROOT, "dist", f"KSU-POCO-F5-Pro-LE-Audio-AIDL-MVP-{VERSION}.zip"))
    a = ap.parse_args()

    if os.path.exists(STAGE):
        shutil.rmtree(STAGE)
    shutil.copytree(MOD_SRC, STAGE, symlinks=False)

    print("Staging module files:")
    place(need(os.path.join(DIST, "bin/hw/android.hardware.audio.service_64"), "built audio service"),
          "system/vendor/bin/hw/android.hardware.audio.service_64")
    place(need(os.path.join(DIST, "lib64/libbluetooth_audio_session_aidl.so"), "built session lib"),
          "system/vendor/lib64/libbluetooth_audio_session_aidl.so")
    place(need(os.path.join(DIST, "lib64/android.hardware.bluetooth.audio-impl.so"), "built BT audio impl"),
          "system/vendor/lib64/android.hardware.bluetooth.audio-impl.so")
    place(need(os.path.join(DIST, "lib64/hw/audio.bluetooth.default.so"), "built BT audio HAL"),
          "system/vendor/lib64/hw/audio.bluetooth_aidl.default.so")
    place(need(a.jni, "v0.7.6 patched libbluetooth_jni.so (run patch_bt_jni.py)"),
          "files/libbluetooth_jni.so", "jni")
    place(need(a.impl_qti, "patched impl-qti (run hci_v11/patch_impl_qti.py)"),
          "system/vendor/lib64/hw/android.hardware.bluetooth@1.0-impl-qti.so", "impl_qti")
    place(need(a.hci_service, "HCI 1.1 wrapper service (run hci_v11/build.sh)"),
          "system/vendor/bin/hw/android.hardware.bluetooth@1.0-service-qti", "hci_service")
    place(need(a.bt11, "android.hardware.bluetooth@1.1.so (run hci_v11/build.sh)"),
          "system/vendor/lib64/android.hardware.bluetooth@1.1.so", "bt11")

    # Validate XML well-formedness
    for rel in ("system/vendor/etc/audio/sku_cape_qssi/audio_policy_configuration.xml",
                "system/vendor/etc/vintf/manifest/bluetooth_audio.xml",
                "system/vendor/etc/vintf/manifest/bluetooth_hci_1_1.xml"):
        ET.parse(os.path.join(STAGE, rel))
    print("XML validation: PASSED")

    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    with zipfile.ZipFile(a.out, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        for root_dir, dirs, files in os.walk(STAGE):
            dirs.sort()
            files.sort()
            for fn in files:
                full = os.path.join(root_dir, fn)
                rel = os.path.relpath(full, STAGE)
                zi = zipfile.ZipInfo(rel)
                zi.compress_type = zipfile.ZIP_DEFLATED
                mode = 0o755 if fn in EXEC_NAMES else 0o644
                zi.external_attr = (0o100000 | mode) << 16
                with open(full, "rb") as f:
                    zf.writestr(zi, f.read())

    with zipfile.ZipFile(a.out, "r") as zf:
        bad = zf.testzip()
        if bad is not None:
            sys.exit(f"ERROR: corrupt zip entry: {bad}")
        print(f"ZIP integrity: PASS ({len(zf.infolist())} entries)")
        for info in zf.infolist():
            print(f"  {oct((info.external_attr >> 16) & 0o777):6s} {info.filename:70s} {info.file_size:10,d} bytes")

    print(f"\nZIP PATH: {a.out}")
    print(f"ZIP SIZE: {os.path.getsize(a.out):,} bytes")
    print(f"SHA-256:  {sha256(a.out)}")


if __name__ == "__main__":
    main()
