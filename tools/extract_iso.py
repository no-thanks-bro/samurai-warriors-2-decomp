#!/usr/bin/env python3
"""Copy the game's boot ELF (SLUS_214.62) out of a disc image and check its sha1.

    python3 tools/extract_iso.py "Samurai Warriors 2 (USA).iso" [out_dir]      # default: disc/

It is the only file of the disc the build needs. Plain ISO9660, no Python packages needed.
"""
import hashlib
import os
import struct
import sys

NAME = "SLUS_214.62"
SHA1 = "fbf675a6e7b35440f08999acb01f9b34c5cb0eb4"
SECTOR = 2048


def root_files(f):
    """Yield (name, first sector, size) for the entries of the root directory."""
    f.seek(16 * SECTOR)
    pvd = f.read(SECTOR)
    if pvd[1:6] != b"CD001":
        sys.exit("extract_iso.py: not an ISO9660 image")
    lba, = struct.unpack_from("<I", pvd, 156 + 2)
    size, = struct.unpack_from("<I", pvd, 156 + 10)
    f.seek(lba * SECTOR)
    data = f.read(size)
    pos = 0
    while pos < size:
        length = data[pos]
        if length == 0:                    # records do not cross sectors
            pos = (pos // SECTOR + 1) * SECTOR
            continue
        lba, = struct.unpack_from("<I", data, pos + 2)
        n, = struct.unpack_from("<I", data, pos + 10)
        name = data[pos + 33:pos + 33 + data[pos + 32]].decode("latin-1")
        yield name.split(";")[0], lba, n
        pos += length


def main():
    if len(sys.argv) not in (2, 3) or sys.argv[1].startswith("-"):
        sys.exit(__doc__.strip())
    out = os.path.join(sys.argv[2] if len(sys.argv) == 3 else "disc", NAME)
    with open(sys.argv[1], "rb") as f:
        hit = next((e for e in root_files(f) if e[0] == NAME), None)
        if hit is None:
            sys.exit(f"extract_iso.py: no {NAME} on this disc (the USA version is needed)")
        f.seek(hit[1] * SECTOR)
        data = f.read(hit[2])
    sha1 = hashlib.sha1(data).hexdigest()
    if sha1 != SHA1:
        sys.exit(f"extract_iso.py: {NAME} has sha1 {sha1}, expected {SHA1}")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "wb") as f:
        f.write(data)
    print(f"{out}: {len(data)} bytes, sha1 OK")


if __name__ == "__main__":
    main()
