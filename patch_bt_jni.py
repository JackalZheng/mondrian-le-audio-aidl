#!/usr/bin/env python3
"""
Reproducible binary patch for HyperOS 3 MiuiBluetooth libbluetooth_jni.so
(POCO F5 Pro / mondrian, com.android.btservices APEX), producing the v0.7.6 library
shipped in the KernelSU module (files/libbluetooth_jni.so).

Usage:
  patch_bt_jni.py <stock libbluetooth_jni.so> <output libbluetooth_jni.so>

The stock library must be pulled from the target device
(/apex/com.android.btservices/lib64/libbluetooth_jni.so). It is proprietary and is
NOT distributed with this repository.

Every patched word is verified against its expected original value before writing,
and the final file must match the known v0.7.6 SHA-256.

Patch history
-------------
v0.6 (4 instructions) - GroupSetActive / LeAudioCodecConfiguration::IsInvalid():
  Xiaomi modified IsInvalid() in GroupSetActive (0x6b5da8) to require
  codec_id.coding_format == 0x06 (LC3) and octets_per_codec_frame != 0
  (or 0xff + QTI vendor IDs), while
  utils::GetAudioSessionCodecConfigFromAudioSetConfiguration (0x6d5020) zeroes the
  24-byte struct and never writes +0x00 (coding_format) or +0x14
  (octets_per_codec_frame). In host-side SW LC3 mode
  (persist.bluetooth.leaudio_offload.disabled=true) both encoder and decoder
  configs were rejected -> frame_duration_us = 0 -> data_interval_us = 0 ->
  "SourceAudioHalAsrc: Bad parameters (interval_us: 0)".
  The 4 patches restore AOSP IsInvalid() semantics; the 4 AOSP validity checks
  (num_channels, sample_rate, bits_per_sample, data_interval_us != 0) and the
  QTI 0xff vendor branch are preserved.

v0.7 (1 instruction):
  5. 0x6cb630 GetBitsPerSample for LC3: mov w0, #0x18 -> mov w0, #0x10
     (report 16-bit PCM to match the software path).

v0.7.4 (1 instruction) - presentation delay:
  6. 0x710564 GetPresentationDelay: csel w8, w24, w25, ls -> csel w8, w24, w26, ls
     When the preferred presentation delay is 0, return pres_delay_max (40 ms on
     Pixel Buds Pro 2) instead of pres_delay_min, giving the software path a
     larger playback buffer.

v0.7.5 (33 instructions) - keep A2DP on the stock QTI HIDL 2.1 offload:
  33 A2DP-only transport comparisons are rewritten so that A2DP/AAC sessions keep
  using the stock HIDL 2.1 provider while LE Audio, HFP and hearing aid use the
  AIDL provider.
    cmp w8, #2 -> cmp w8, #0   (21 sites)
    cmp w8, #3 -> cmp w8, #2   (12 sites)

v0.7.6 (fix v0.7.5 ICF collision):
  In v0.7.5 one of the patched compares, 0x6d8200, was shared by identical-code
  folding (ICF) with a2dp::is_opus_supported(),
  LeAudioHalVerifier::SupportsLeAudioBroadcast() and
  LeAudioHalVerifier::SupportsLeAudioHardwareOffload(). v0.7.6 restores 0x6d8200
  to its stock value and instead makes only the A2dpCodecs::init() call site at
  0x86dbf8 return false:
    0x86dbf8: bl is_opus_supported -> mov w0, #0

Result: 39 instructions differ from the stock library.
"""

import hashlib
import os
import struct
import sys

ORIG_SHA256 = "fa15099c63a3095b5f918c989fd3e1945067a2e608213de1810de7baebf5e894"
V076_SHA256 = "09cd7f199987e9d831c713f3464cc78e1b1c4d2cc7014cccd51eb5e788b7b3bd"

NOP = 0xD503201F

# (file_offset, expected_orig_word, patched_word, description)
PATCHES = [
    # v0.6: restore AOSP IsInvalid() semantics
    (0x6B68CC, 0x54000681, NOP, "v0.6 encoder: b.ne -> nop (bypass coding_format==6 check)"),
    (0x6B68F4, 0x35000968, 0x1400004B, "v0.6 encoder: cbnz -> b (bypass octets!=0 check)"),
    (0x6B69AC, 0x54000381, NOP, "v0.6 decoder: b.ne -> nop (bypass coding_format==6 check)"),
    (0x6B69C0, 0x7100011F, 0x7100013F, "v0.6 decoder: cmp w8,#0 -> cmp w9,#0 (test data_interval_us)"),
    # v0.7
    (0x6CB630, 0x52800300, 0x52800200, "v0.7 GetBitsPerSample LC3: mov w0,#0x18 -> mov w0,#0x10"),
    # v0.7.4
    (0x710564, 0x1A999308, 0x1A9A9308, "v0.7.4 GetPresentationDelay: csel w8,w24,w25,ls -> csel w8,w24,w26,ls"),
    # v0.7.6
    (0x86DBF8, 0x97F9A97B, 0x52800000, "v0.7.6 A2dpCodecs::init(): bl is_opus_supported -> mov w0,#0"),
]

# v0.7.5: A2DP-only transport comparisons (0x6d8200 intentionally NOT patched since v0.7.6)
A2DP_CMP_2_TO_0 = [
    0xA2322C, 0xA232EC, 0xA23430, 0xA23574, 0xA236C0, 0xA2380C, 0xA23944,
    0xA23A88, 0xA23BC0, 0xA23D00, 0xA23E48, 0xA23F9C, 0xA240F8, 0xA24228,
    0xA2428C, 0xA242E8, 0xA24344, 0xA24398, 0xA24404, 0xA24484,
]
A2DP_CMP_3_TO_2 = [
    0xA23304, 0xA23448, 0xA2358C, 0xA236DC, 0xA23824, 0xA2395C,
    0xA23AA0, 0xA23BD8, 0xA23D1C, 0xA23E64, 0xA23FBC, 0xA24118,
]
for a in A2DP_CMP_2_TO_0:
    PATCHES.append((a, 0x7100091F, 0x7100011F, "v0.7.5 A2DP transport: cmp w8,#2 -> cmp w8,#0"))
for a in A2DP_CMP_3_TO_2:
    PATCHES.append((a, 0x71000D1F, 0x7100091F, "v0.7.5 A2DP transport: cmp w8,#3 -> cmp w8,#2"))


def sha256_bytes(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__.strip().split("Usage:")[1].split("\n\n")[0].strip(), file=sys.stderr)
        return 2
    in_path, out_path = sys.argv[1], sys.argv[2]

    with open(in_path, "rb") as f:
        orig = f.read()

    got_sha = sha256_bytes(orig)
    if got_sha != ORIG_SHA256:
        print(f"ERROR: input SHA-256 mismatch!\n  expected: {ORIG_SHA256}\n  got:      {got_sha}", file=sys.stderr)
        return 1

    buf = bytearray(orig)
    for offset, expected, patched, desc in PATCHES:
        actual = struct.unpack_from("<I", buf, offset)[0]
        if actual != expected:
            print(f"ERROR: unexpected word at 0x{offset:x}: got 0x{actual:08x}, expected 0x{expected:08x}", file=sys.stderr)
            return 1
        struct.pack_into("<I", buf, offset, patched)
        print(f"PATCH 0x{offset:06x}: 0x{expected:08x} -> 0x{patched:08x}  ({desc})")

    # 0x6d8200 must stay stock (v0.7.6 ICF fix)
    assert struct.unpack_from("<I", buf, 0x6D8200)[0] == struct.unpack_from("<I", orig, 0x6D8200)[0]

    out_bytes = bytes(buf)
    assert len(out_bytes) == len(orig), "File size changed!"

    diff_offsets = [i for i in range(len(orig)) if orig[i] != out_bytes[i]]
    allowed = {o + k for o, _, _, _ in PATCHES for k in range(4)}
    unexpected = [o for o in diff_offsets if o not in allowed]
    assert not unexpected, f"Unexpected modified bytes: {unexpected}"

    patched_sha = sha256_bytes(out_bytes)
    if patched_sha != V076_SHA256:
        print(f"ERROR: output SHA-256 mismatch!\n  expected: {V076_SHA256}\n  got:      {patched_sha}", file=sys.stderr)
        return 1

    out_dir = os.path.dirname(os.path.abspath(out_path))
    os.makedirs(out_dir, exist_ok=True)
    with open(out_path, "wb") as f:
        f.write(out_bytes)

    print(f"\nOK: wrote {out_path}")
    print(f"  size:          {len(out_bytes):,} bytes (identical to original)")
    print(f"  changed bytes: {len(diff_offsets)} bytes across {len(PATCHES)} instructions")
    print(f"  orig SHA-256:  {got_sha}")
    print(f"  v0.7.6 SHA-256: {patched_sha}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
