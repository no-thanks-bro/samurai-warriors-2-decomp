#!/usr/bin/env python3
"""Compile one C unit for the build: mwccgap (MWCC + INCLUDE_ASM), then fix/check the object.

    python3 tools/cc.py src/foo.c build/src/foo.c.o --mwcc /tmp/sw2_mwcc/mwccps2.exe \
        [--data rodata,data] -- <mwcc flags>

Run by build.ninja (configure.py). Steps:

1. mwccgap: compiles the file with MWCC, compiles it again with each INCLUDE_ASM
   replaced by a nop stub of the same size (and each migrated/INCLUDE_RODATA data
   item by a zero array), assembles the .s files with GNU as and copies their bytes,
   relocations and symbols into the MWCC object.
2. Alignment of transplanted .rodata: mwccgap forces those sections to 4-byte
   alignment (right for the PSP games it was written for). This game's MWCC
   aligns jump tables to 16 and strings to 4/8, so a migrated item after a C
   function's data would land too early. Every .rodata section that holds a symbol
   named after its original address (D_/jtbl_..._XXXXXXXX) gets the alignment that
   address has (lowest set bit, at most 16); padding comes out exactly as before.
3. Check: a non-empty .data/.rodata/.sdata/.sbss/.bss is only allowed for the
   sections listed in --data (the unit's ranges in config/units.csv). Otherwise
   the data would be linked at a wrong place; fail early with a clear message.
"""
import argparse
import os
import re
import struct
import subprocess
import sys

DATA_SECTIONS = (".data", ".rodata", ".sdata", ".sbss", ".bss")
ADDR_SYM = re.compile(r"^(?:D|jtbl|L|STR|flt|dbl)_([0-9A-F]{8})$")


def sections(buf):
    shoff, = struct.unpack_from("<I", buf, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", buf, 0x2E)
    hdrs = []
    for i in range(shnum):
        off = shoff + i * shentsize
        name, typ, flags, addr, offset, size, link, info, align, entsize = struct.unpack_from("<10I", buf, off)
        hdrs.append(dict(i=i, off=off, name_off=name, type=typ, offset=offset, size=size, link=link, align=align))
    strtab = hdrs[shstrndx]
    for h in hdrs:
        s = strtab["offset"] + h["name_off"]
        h["name"] = buf[s:buf.index(b"\0", s)].decode()
    return hdrs


def symbols(buf, hdrs):
    out = []
    for h in hdrs:
        if h["type"] != 2:  # SHT_SYMTAB
            continue
        strs = hdrs[h["link"]]["offset"]
        for k in range(h["size"] // 16):
            name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", buf, h["offset"] + 16 * k)
            nm = buf[strs + name:buf.index(b"\0", strs + name)].decode() if name else ""
            out.append((nm, value, shndx, h["offset"] + 16 * k, info & 0xF))
    return out


_INC_RE = re.compile(r'^INCLUDE_ASM\("([^"]+)",\s*(\w+)\);', re.M)
_LABEL_RE = re.compile(r"^\s*(?:glabel|alabel|jlabel|ehlabel)\s+(\S+)", re.M)


def asm_labels(src):
    """label -> function name, for the labels defined in the INCLUDE_ASM files of src."""
    out = {}
    for d, fn in _INC_RE.findall(open(src).read()):
        try:
            text = open(os.path.join(d, fn + ".s")).read()
        except OSError:
            continue
        for lab in _LABEL_RE.findall(text):
            out.setdefault(lab, fn)
    return out


def fix_and_check(path, allowed, src):
    buf = bytearray(open(path, "rb").read())
    hdrs = sections(buf)
    syms = symbols(buf, hdrs)
    fixed, bad = 0, {}
    # Labels of an INCLUDE_ASM function that its own branches use (global jlabels:
    # jump-table targets) reach mwccgap as relocation symbols, and it copies them
    # with the section index they had in the assembled object, which in the MWCC
    # object is some other section (mwccgap 147598b only re-points .rodata ones).
    # Put each one back into its function's .text section (the value is already
    # the offset inside the function: one function per .s file).
    labels = None
    func_sec = {nm: shndx for nm, value, shndx, off, typ in syms if typ == 2}  # STT_FUNC
    for nm, value, shndx, off, typ in syms:
        if not nm or shndx == 0 or shndx >= len(hdrs) or hdrs[shndx]["name"] == ".text":
            continue
        if labels is None:
            labels = asm_labels(src)
        fn = labels.get(nm)
        if fn in func_sec and hdrs[func_sec[fn]]["name"] == ".text":
            struct.pack_into("<H", buf, off + 14, func_sec[fn])  # st_shndx
            fixed += 1
    for h in hdrs:
        if h["name"] == ".rodata":
            for nm, value, shndx, off, typ in syms:
                m = ADDR_SYM.match(nm)
                if shndx == h["i"] and value == 0 and m:
                    addr = int(m.group(1), 16)
                    align = min(16, addr & -addr)
                    if h["align"] != align:
                        struct.pack_into("<I", buf, h["off"] + 0x20, align)  # sh_addralign
                        fixed += 1
                    break
        if h["name"] in DATA_SECTIONS and h["size"] and h["name"][1:] not in allowed:
            bad[h["name"]] = bad.get(h["name"], 0) + h["size"]
    if fixed:
        open(path, "wb").write(buf)
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("out")
    ap.add_argument("--mwcc", required=True)
    ap.add_argument("--data", default="", help="sections the unit provides, e.g. rodata,data")
    argv = sys.argv[1:]
    cflags = argv[argv.index("--") + 1:] if "--" in argv else []
    a = ap.parse_args(argv[:argv.index("--")] if "--" in argv else argv)
    cross = os.environ.get("CROSS", "mips-linux-gnu-")
    # mwccgap: c flags go before --as-flags (which takes every word up to the next --option)
    cmd = ["mwccgap", a.src, a.out, *cflags,
           "--mwcc-path", a.mwcc, "--use-wibo", "--as-path", cross + "as",
           "--as-march", "r5900", "--as-mabi", "eabi",
           "--macro-inc-path", "include/include_asm.inc",
           "--as-flags", "-G0", "-no-pad-sections"]
    r = subprocess.run(cmd, stdin=subprocess.DEVNULL)
    if r.returncode != 0:
        return r.returncode
    allowed = {x.strip().lstrip(".") for x in a.data.split(",") if x.strip()}
    bad = fix_and_check(a.out, allowed, a.src)
    if bad:
        what = ", ".join(f"{k} ({v:#x} bytes)" for k, v in sorted(bad.items()))
        sys.stderr.write(
            f"{a.src}: the compiled C emits data in {what}, but config/units.csv gives this unit no\n"
            f"  range for it, so it would be linked at the wrong address. String literals and switch\n"
            f"  jump tables go to .rodata: add the unit's rodata range (tools/rodata_range.py), or\n"
            f"  for a variable use an extern to the asm-defined symbol. See docs/decomp_guide.md.\n")
        os.unlink(a.out)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
