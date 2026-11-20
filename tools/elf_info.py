#!/usr/bin/env python3
"""Print triage information about a 32-bit little-endian MIPS (PS2 EE) ELF.

Usage:
    python tools/elf_info.py <file.elf> [--sections] [--symbols N]

Stdlib only. Prints ELF header, program headers, section headers, symbol
table summary, .comment / .mdebug presence and a few size totals.
"""
import argparse
import struct
import sys

SHT = {0: "NULL", 1: "PROGBITS", 2: "SYMTAB", 3: "STRTAB", 4: "RELA", 5: "HASH",
       6: "DYNAMIC", 7: "NOTE", 8: "NOBITS", 9: "REL", 11: "DYNSYM",
       0x70000000: "MIPS_LIBLIST", 0x70000005: "MIPS_DEBUG", 0x70000006: "MIPS_REGINFO",
       0x7000000d: "MIPS_OPTIONS", 0x70000080: "MIPS_IOPMOD"}
PT = {0: "NULL", 1: "LOAD", 2: "DYNAMIC", 3: "INTERP", 4: "NOTE", 6: "PHDR",
      0x70000000: "MIPS_REGINFO", 0x70000080: "MIPS_IOPMOD"}


def parse(data):
    if data[:4] != b"\x7fELF":
        raise SystemExit("not an ELF")
    (e_type, e_machine, e_version, e_entry, e_phoff, e_shoff, e_flags, e_ehsize,
     e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx) = struct.unpack_from(
        "<HHIIIIIHHHHHH", data, 16)
    hdr = dict(type=e_type, machine=e_machine, entry=e_entry, phoff=e_phoff, shoff=e_shoff,
               flags=e_flags, phnum=e_phnum, shnum=e_shnum, shstrndx=e_shstrndx,
               ei_class=data[4], ei_data=data[5], ei_osabi=data[7])
    phdrs = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = \
            struct.unpack_from("<8I", data, off)
        phdrs.append(dict(type=p_type, offset=p_offset, vaddr=p_vaddr, paddr=p_paddr,
                          filesz=p_filesz, memsz=p_memsz, flags=p_flags, align=p_align))
    shdrs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        if off + 40 > len(data):
            break
        (sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info,
         sh_addralign, sh_entsize) = struct.unpack_from("<10I", data, off)
        shdrs.append(dict(name_off=sh_name, type=sh_type, flags=sh_flags, addr=sh_addr,
                          offset=sh_offset, size=sh_size, link=sh_link, info=sh_info,
                          align=sh_addralign, entsize=sh_entsize))
    if shdrs and e_shstrndx < len(shdrs):
        strtab = shdrs[e_shstrndx]
        base = strtab["offset"]
        for s in shdrs:
            end = data.index(b"\0", base + s["name_off"])
            s["name"] = data[base + s["name_off"]:end].decode(errors="replace")
    else:
        for s in shdrs:
            s["name"] = "?"
    return hdr, phdrs, shdrs


def symbols(data, shdrs):
    out = []
    for s in shdrs:
        if s["type"] not in (2, 11):
            continue
        strsec = shdrs[s["link"]]
        n = s["size"] // 16
        for i in range(n):
            st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(
                "<IIIBBH", data, s["offset"] + i * 16)
            o = strsec["offset"] + st_name
            name = data[o:data.index(b"\0", o)].decode(errors="replace")
            out.append(dict(name=name, value=st_value, size=st_size, bind=st_info >> 4,
                            type=st_info & 15, shndx=st_shndx))
    return out


def flagstr(f):
    """Section flags: SHF_WRITE=1, SHF_ALLOC=2, SHF_EXECINSTR=4."""
    return ("W" if f & 1 else "") + ("A" if f & 2 else "") + ("X" if f & 4 else "")


def pflagstr(f):
    """Program header flags: PF_X=1, PF_W=2, PF_R=4."""
    return ("R" if f & 4 else "") + ("W" if f & 2 else "") + ("X" if f & 1 else "")


def eflags(f):
    arch = {0x00000000: "MIPS I", 0x10000000: "MIPS II", 0x20000000: "MIPS III",
            0x30000000: "MIPS IV"}.get(f & 0xF0000000, hex(f & 0xF0000000))
    mach = {0x00920000: "R5900"}.get(f & 0x00FF0000, hex(f & 0x00FF0000))
    abi = {0x0000: "none", 0x1000: "O32", 0x2000: "O64", 0x3000: "EABI32",
           0x4000: "EABI64"}.get(f & 0x0000F000, hex(f & 0xF000))
    return "arch=%s mach=%s abi=%s other=0x%x" % (arch, mach, abi, f & 0x0F000FFF)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("--symbols", type=int, default=0, help="print first N symbols")
    a = ap.parse_args()
    data = open(a.elf, "rb").read()
    hdr, phdrs, shdrs = parse(data)
    print("File size: %d bytes" % len(data))
    print("Class %d Data %d OSABI %d Type %d Machine %d Entry 0x%08x Flags 0x%08x" % (
        hdr["ei_class"], hdr["ei_data"], hdr["ei_osabi"], hdr["type"], hdr["machine"],
        hdr["entry"], hdr["flags"]))
    print("e_flags decoded:", eflags(hdr["flags"]))
    print("phoff 0x%x (%d entries)  shoff 0x%x (%d entries)  shstrndx %d" % (
        hdr["phoff"], hdr["phnum"], hdr["shoff"], hdr["shnum"], hdr["shstrndx"]))
    print("\nProgram headers:")
    print("  %-14s %-8s %-10s %-10s %-9s %-9s %-4s %s" % (
        "type", "offset", "vaddr", "paddr", "filesz", "memsz", "flg", "align"))
    for p in phdrs:
        print("  %-14s %08x %010x %010x %09x %09x %-4s %x" % (
            PT.get(p["type"], hex(p["type"])), p["offset"], p["vaddr"], p["paddr"],
            p["filesz"], p["memsz"], pflagstr(p["flags"]), p["align"]))
    print("\nSection headers:")
    print("  %-3s %-22s %-13s %-10s %-8s %-9s %-4s %-5s %s" % (
        "#", "name", "type", "addr", "offset", "size", "flg", "align", "entsz"))
    for i, s in enumerate(shdrs):
        print("  %-3d %-22s %-13s %010x %08x %09x %-4s %-5x %x" % (
            i, s["name"], SHT.get(s["type"], hex(s["type"])), s["addr"], s["offset"],
            s["size"], flagstr(s["flags"]), s["align"], s["entsize"]))
    syms = symbols(data, shdrs)
    print("\nSymbols: %d" % len(syms))
    if syms:
        funcs = [x for x in syms if x["type"] == 2]
        objs = [x for x in syms if x["type"] == 1]
        print("  FUNC %d  OBJECT %d  other %d" % (len(funcs), len(objs),
                                                   len(syms) - len(funcs) - len(objs)))
        for x in syms[:a.symbols]:
            print("  %08x %6d t%d b%d sh%d %s" % (x["value"], x["size"], x["type"],
                                                 x["bind"], x["shndx"], x["name"]))
    for s in shdrs:
        if s["name"] == ".comment":
            raw = data[s["offset"]:s["offset"] + s["size"]]
            print("\n.comment:", [t.decode(errors="replace") for t in raw.split(b"\0") if t])
        if s["type"] == 0x70000006 and s["size"] >= 24:
            ri = struct.unpack_from("<6I", data, s["offset"])
            print(".reginfo: gprmask 0x%08x cprmask %s gp 0x%08x" % (
                ri[0], " ".join("0x%08x" % x for x in ri[1:5]), ri[5]))
    names = {s["name"] for s in shdrs}
    print("\nDebug sections present:",
          sorted(n for n in names if n.startswith((".mdebug", ".debug", ".stab", ".line"))) or "none")
    tot = {}
    for s in shdrs:
        if s["flags"] & 2:
            k = "code" if s["flags"] & 4 else ("bss" if s["type"] == 8 else "data")
            tot[k] = tot.get(k, 0) + s["size"]
    print("Allocated totals:", {k: "0x%x (%d)" % (v, v) for k, v in tot.items()})


if __name__ == "__main__":
    main()
