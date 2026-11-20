#!/usr/bin/env python3
"""List IOP modules inside a PS2 IOPRP image (ROMDIR) or a blob of concatenated IRX files.

Usage:
    python tools/irx_scan.py <file> [<file> ...]

ROMDIR images (start with "RESET"): prints each entry with size and EXTINFO
(version, date, comment). Other files: finds every ELF header (\x7fELF), and
for IRX files (e_type 0xFF80) reads the .iopmod record (module name/version)
and the import tables (library names imported). Read-only; executes nothing.
"""
import re
import struct
import sys


def parse_extinfo(blob):
    out = {}
    p = 0
    while p + 4 <= len(blob):
        val, ln, typ = struct.unpack_from("<HBB", blob, p)
        p += 4
        data = blob[p:p + ln]
        p += ln
        if typ == 1:  # date
            if ln == 4:
                d = struct.unpack_from("<I", data)[0]
                out["date"] = "%04x-%02x-%02x" % (d >> 16, (d >> 8) & 0xFF, d & 0xFF)
            else:
                out["date"] = "%04x" % val
        elif typ == 2:
            out["version"] = "0x%04x" % val
        elif typ == 3:
            out["comment"] = data.split(b"\0")[0].decode(errors="replace")
        elif typ == 0x7F:
            out["fixed"] = True
    return out


def romdir(data):
    entries = []
    p = 0
    while p + 16 <= len(data):
        name = data[p:p + 10].split(b"\0")[0].decode(errors="replace")
        ext, size = struct.unpack_from("<HI", data, p + 10)
        if not name:
            break
        entries.append((name, ext, size))
        p += 16
    ext_off = None
    off = 0
    rows = []
    for name, ext, size in entries:
        if name == "EXTINFO":
            ext_off = off
        rows.append((name, ext, size, off))
        off += (size + 15) & ~15
    ext_blob = b""
    if ext_off is not None:
        ext_size = [e[2] for e in entries if e[0] == "EXTINFO"][0]
        ext_blob = data[ext_off:ext_off + ext_size]
    ep = 0
    print("%-10s %8s %8s  %s" % ("name", "offset", "size", "extinfo"))
    for name, ext, size, off in rows:
        info = parse_extinfo(ext_blob[ep:ep + ext]) if ext else {}
        ep += ext
        ver = ""
        body = data[off:off + size]
        if body[:4] == b"\x7fELF":
            ver = irx_name(body) or ""
        print("%-10s %08x %8d  %s %s" % (name, off, size, info, ver))


def irx_name(elf):
    try:
        e_type, = struct.unpack_from("<H", elf, 16)
        phoff, = struct.unpack_from("<I", elf, 0x1C)
        phnum, = struct.unpack_from("<H", elf, 0x2C)
        for i in range(phnum):
            t, off = struct.unpack_from("<II", elf, phoff + 32 * i)
            if t == 0x70000080:
                # iopmod: module_info ptr, entry, gp, text, data, bss sizes, version(16), name
                ver, = struct.unpack_from("<H", elf, off + 24)
                name = elf[off + 26:off + 26 + 64].split(b"\0")[0].decode(errors="replace")
                return "iopmod name=%s ver=0x%04x type=0x%x" % (name, ver, e_type)
        return "type=0x%x (no iopmod)" % e_type
    except struct.error:
        return None


def imports(elf):
    # import tables start with magic 0x41e00000, then 0, version, 0, 8-byte library name
    libs = []
    for m in re.finditer(re.escape(struct.pack("<I", 0x41E00000)), elf):
        p = m.start()
        name = elf[p + 12:p + 20].split(b"\0")[0]
        if name and all(32 < c < 127 for c in name):
            libs.append(name.decode())
    return sorted(set(libs))


def exports(elf):
    out = []
    for m in re.finditer(re.escape(struct.pack("<I", 0x41C00000)), elf):
        p = m.start()
        name = elf[p + 12:p + 20].split(b"\0")[0]
        if name and all(32 < c < 127 for c in name):
            out.append(name.decode())
    return sorted(set(out))


def blob(data):
    offs = [m.start() for m in re.finditer(re.escape(b"\x7fELF"), data)]
    offs = [o for o in offs if data[o + 4:o + 7] == b"\x01\x01\x01"]
    offs.append(len(data))
    for a, b in zip(offs, offs[1:]):
        elf = data[a:b]
        print("@%08x len %7d  %s" % (a, b - a, irx_name(elf)))
        print("     imports: %s" % ", ".join(imports(elf)))
        ex = exports(elf)
        if ex:
            print("     exports: %s" % ", ".join(ex))


def main():
    for path in sys.argv[1:]:
        data = open(path, "rb").read()
        print("=== %s (%d bytes)" % (path, len(data)))
        if data[:5] == b"RESET":
            romdir(data)
        else:
            blob(data)


if __name__ == "__main__":
    main()
