"""Fill the linked DFU header before exporting the binary and hex images."""
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path


def seal(objcopy, elf):
    header = struct.Struct("<III20s")
    with tempfile.TemporaryDirectory() as directory:
        binary = Path(directory) / "image.bin"
        section = Path(directory) / "header.bin"
        subprocess.run([objcopy, "-O", "binary", elf, binary], check=True)
        image = binary.read_bytes()
        magic, _, _, reserved = header.unpack_from(image)
        payload = image[header.size:]
        if magic != 0x5A444655 or len(payload) < 32:
            raise ValueError("Invalid DFU header or missing vector table")
        section.write_bytes(header.pack(magic, len(payload), zlib.crc32(payload), reserved))
        subprocess.run([objcopy, "--update-section", f".dfu_header={section}", elf], check=True)


if __name__ == "__main__":
    seal(*sys.argv[1:])
