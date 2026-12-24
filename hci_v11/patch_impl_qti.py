#!/usr/bin/env python3
"""
Surgical binary patch for POCO F5 Pro (mondrian / taro) QTI Bluetooth HIDL 1.0 impl:
  android.hardware.bluetooth@1.0-impl-qti.so

Enables RX HCI ISO Data Packets (packet type 0x05) for LE Audio microphone / bidirectional CIS:
  1. UartController::OnDataReady (0x503d8):
       mov w9, #0x501e -> mov w9, #0x503e
  2. HciPacketizer::OnDataReady preamble length table (0x2f560):
       uint64_t[4] (type 5): 0 -> 4
  3. HciPacketizer::OnDataReady payload length switch:
       - Jump table byte at 0x2dd52 (type 5): 0x22 -> 0x3b (target 0x416e4).
       - Dead-code slot 0x416e4..0x416f4: bti j; ldrh w27, [x19, #6]; and w27, w27, #0x3fff; mov w8, #4; b 0x416cc
  4. v0.7.3: PacketBuff::AddBuffNode (0x81cec..0x81cf0):
       Keep 0x81ce8 (bti j) intact; skip __android_log_print ALOGE spam ("Received packet with wrong packet type:05")
       and jump straight to stack canary check + clean return:
         0x81cec: ldr x8, [x24, #0x28]
         0x81cf0: b   0x81f6c
       Does not affect 0x01/0x02/0x03/0x04/FM/ANT/IBS or UART TX/RX.
"""
import hashlib
import struct
from pathlib import Path

# Usage: patch_impl_qti.py <stock android.hardware.bluetooth@1.0-impl-qti.so> [output.so]
# The stock library must be pulled from the target device (/vendor/lib64/hw/); it is not
# distributed with this repository.
import sys

if len(sys.argv) < 2:
    sys.exit("Usage: patch_impl_qti.py <stock android.hardware.bluetooth@1.0-impl-qti.so> [output.so]")
HERE = Path(__file__).resolve().parent
SRC = Path(sys.argv[1])
DST = Path(sys.argv[2]) if len(sys.argv) > 2 else HERE / "out" / "android.hardware.bluetooth@1.0-impl-qti.so"
STOCK_SHA256 = "225b1a74dc73352678ac37159258c15ced251744df1085672960ce027fbcf365"

def sha256(p: Path) -> str:
    return hashlib.sha256(p.read_bytes()).hexdigest()

def parse_load_segs(data: bytes):
    assert data[:4] == b"\x7fELF" and data[4] == 2 and data[5] == 1, "Not ELF64 LE"
    phoff = struct.unpack_from("<Q", data, 0x20)[0]
    phentsize, phnum = struct.unpack_from("<HH", data, 0x36)
    segs = []
    for i in range(phnum):
        p_type, p_flags, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_align = struct.unpack_from(
            "<IIQQQQQQ", data, phoff + i * phentsize
        )
        if p_type == 1:
            segs.append((p_vaddr, p_offset, p_filesz))
    return segs

def va2off(segs, va: int) -> int:
    for vaddr, offset, filesz in segs:
        if vaddr <= va < vaddr + filesz:
            return offset + (va - vaddr)
    raise KeyError(f"VA {hex(va)} not in PT_LOAD")

def apply_patch(buf: bytearray, segs, va: int, expected: bytes, replacement: bytes, label: str):
    assert len(expected) == len(replacement), f"{label}: length mismatch"
    off = va2off(segs, va)
    actual = bytes(buf[off:off + len(expected)])
    if actual != expected:
        raise RuntimeError(
            f"{label} @ VA {hex(va)} (file {hex(off)}): expected {expected.hex()}, got {actual.hex()}"
        )
    buf[off:off + len(replacement)] = replacement
    print(f"[OK] {label:44s} VA={hex(va)} file={hex(off)} {expected.hex()} -> {replacement.hex()}")

def main():
    DST.parent.mkdir(parents=True, exist_ok=True)

    raw = SRC.read_bytes()
    got = hashlib.sha256(raw).hexdigest()
    if got != STOCK_SHA256:
        print(f"[WARN] input SHA-256 {got} differs from the verified stock library {STOCK_SHA256}; "
              "       patch offsets are still checked byte-by-byte below.")
    segs = parse_load_segs(raw)
    buf = bytearray(raw)

    # 1. UartController::OnDataReady bitmask: mov w9, #0x501e -> mov w9, #0x503e
    apply_patch(
        buf, segs, 0x503d8,
        expected=struct.pack("<I", 0x528a03c9),
        replacement=struct.pack("<I", 0x528a07c9),
        label="UartController::OnDataReady bitmask"
    )

    # 2. HciPacketizer preamble length table index 4 (type 5 = ISO): 0 -> 4
    apply_patch(
        buf, segs, 0x2f560,
        expected=struct.pack("<Q", 0),
        replacement=struct.pack("<Q", 4),
        label="HciPacketizer preamble_len[ISO=5]"
    )

    # 3a. HciPacketizer::OnDataReady jump table index 4 (type 5 = ISO): 0x22 -> 0x3b (0x416e4)
    apply_patch(
        buf, segs, 0x2dd52,
        expected=bytes([0x22]),
        replacement=bytes([0x3b]),
        label="HciPacketizer jump_table[ISO=5]"
    )

    # 3b. HciPacketizer::OnDataReady ISO payload length handler at unreachable 0x416e4..0x416f4
    expected_dead = struct.pack(
        "<5I",
        0x90ffff40,  # adrp x0, 0x29000
        0x91379800,  # add  x0, x0, #0xde6
        0x940137cd,  # bl   logAlwaysFatal@plt
        0xb9400adc,  # ldr  w28, [x22, #0x8]
        0x14000002,  # b    0x416fc
    )
    iso_handler = struct.pack(
        "<5I",
        0xd503249f,  # bti  j
        0x79400e7b,  # ldrh w27, [x19, #0x6]
        0x1200377b,  # and  w27, w27, #0x3fff
        0x52800088,  # mov  w8, #0x4
        0x17fffff6,  # b    0x416cc
    )
    apply_patch(
        buf, segs, 0x416e4,
        expected=expected_dead,
        replacement=iso_handler,
        label="HciPacketizer ISO length handler"
    )

    # 4. v0.7.3: PacketBuff::AddBuffNode default ALOGE early return (0x81cec..0x81cf0)
    # Keeps 0x81ce8 (bti j) intact; loads stack canary [x24, #0x28] and branches to 0x81f6c.
    apply_patch(
        buf, segs, 0x81cec,
        expected=struct.pack("<2I", 0xb0fffd01, 0x90fffd02),
        replacement=struct.pack("<2I", 0xf9401708, 0x1400009f),
        label="PacketBuff::AddBuffNode skip wrong-type log"
    )

    DST.write_bytes(buf)
    print(f"Orig SHA-256:    {sha256(SRC)} ({SRC.stat().st_size} bytes)")
    print(f"Patched SHA-256: {sha256(DST)} ({DST.stat().st_size} bytes)")

if __name__ == "__main__":
    main()
