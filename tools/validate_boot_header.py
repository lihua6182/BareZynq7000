#!/usr/bin/env python3
"""Check Zynq-7000 BootROM header magic words and checksum."""

import struct
import sys

WIDTH_DETECT = 0xAA995566
SIGNATURE = 0x584C4E58  # 'XLNX'
HEADER_OFFSET = 0x20
HEADER_WORDS = 11  # 0x20..0x48: 10 header words + checksum


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: validate_boot_header.py <image.bin>", file=sys.stderr)
        return 1

    try:
        with open(sys.argv[1], "rb") as f:
            f.seek(HEADER_OFFSET)
            data = f.read(HEADER_WORDS * 4)
    except OSError as exc:
        print(f"open failed: {exc}", file=sys.stderr)
        return 1

    if len(data) < HEADER_WORDS * 4:
        print("image too small", file=sys.stderr)
        return 1

    words = struct.unpack("<11I", data)
    width, sig, checksum = words[0], words[1], words[10]
    expected = ~sum(words[:10]) & 0xFFFFFFFF

    ok = True
    if width != WIDTH_DETECT:
        print(f"bad width detect: 0x{width:08X} (expected 0x{WIDTH_DETECT:08X})", file=sys.stderr)
        ok = False
    if sig != SIGNATURE:
        print(f"bad signature: 0x{sig:08X} (expected 0x{SIGNATURE:08X})", file=sys.stderr)
        ok = False
    if checksum != expected:
        print(f"bad checksum: 0x{checksum:08X} (expected 0x{expected:08X})", file=sys.stderr)
        ok = False

    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
