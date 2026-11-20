#!/usr/bin/env python3
"""Extract a PS2 DVD ISO (ISO9660) into a directory and write a file listing.

Usage:
    python tools/extract_iso.py <image.iso> <out_dir> [--list docs/disc_files.txt] [--list-only]

Requires pycdlib (pip install pycdlib in the project venv).
The listing has one line per file: LBA, size in bytes, ISO path.
Nothing from the disc is executed; files are only copied.
"""
import argparse
import os
import sys

import pycdlib


def walk(iso):
    """Yield (iso_path, size, lba, is_dir) for every entry, using ISO9660 names."""
    for dirname, dirlist, filelist in iso.walk(iso_path="/"):
        for f in filelist:
            p = (dirname.rstrip("/") + "/" + f)
            rec = iso.get_record(iso_path=p)
            yield p, rec.get_data_length(), rec.extent_location(), False
        for d in dirlist:
            p = (dirname.rstrip("/") + "/" + d)
            yield p, 0, iso.get_record(iso_path=p).extent_location(), True


def clean(p):
    # strip ";1" version suffix
    if ";" in p:
        p = p.split(";", 1)[0]
    return p


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("iso")
    ap.add_argument("out_dir")
    ap.add_argument("--list", dest="listing", default=None)
    ap.add_argument("--list-only", action="store_true")
    args = ap.parse_args()

    iso = pycdlib.PyCdlib()
    iso.open(args.iso)
    pvd = iso.pvd
    print("Volume ID:", pvd.volume_identifier.decode(errors="replace").strip())
    print("System ID:", pvd.system_identifier.decode(errors="replace").strip())
    print("Volume space (blocks):", pvd.space_size, "block size:", pvd.log_block_size)

    entries = sorted(walk(iso), key=lambda e: e[0])
    files = [e for e in entries if not e[3]]
    total = sum(e[1] for e in files)

    if args.listing:
        os.makedirs(os.path.dirname(os.path.abspath(args.listing)), exist_ok=True)
        with open(args.listing, "w", newline="\n") as fh:
            fh.write("# Samurai Warriors 2 (USA) disc file listing (ISO9660 names)\n")
            fh.write("# columns: LBA  size_bytes  path\n")
            fh.write("# %d files, %d bytes total\n" % (len(files), total))
            for p, size, lba, is_dir in sorted(entries, key=lambda e: e[2]):
                if is_dir:
                    fh.write("%8d  %12s  %s/\n" % (lba, "<dir>", clean(p)))
                else:
                    fh.write("%8d  %12d  %s\n" % (lba, size, clean(p)))
        print("wrote listing:", args.listing)

    print("%d files, %d bytes" % (len(files), total))
    if args.list_only:
        return

    for p, size, lba, is_dir in entries:
        dst = os.path.join(args.out_dir, *clean(p).lstrip("/").split("/"))
        if is_dir:
            os.makedirs(dst, exist_ok=True)
            continue
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        if os.path.exists(dst) and os.path.getsize(dst) == size:
            print("skip (exists)", clean(p))
            continue
        print("extract %12d %s" % (size, clean(p)))
        with open(dst, "wb") as fh:
            iso.get_file_from_iso_fp(fh, iso_path=p)
    iso.close()


if __name__ == "__main__":
    sys.exit(main())
