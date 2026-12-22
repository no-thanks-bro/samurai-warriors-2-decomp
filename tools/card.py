#!/usr/bin/env python3
"""Everything needed to start on a function, in one call (batch 273).

    tools/dk.sh python3 tools/card.py 0x1F90B0 [func_X ...]          # every part
    tools/dk.sh python3 tools/card.py 0x1F90B0 --skip asm,m2c         # leave parts out
    tools/dk.sh python3 tools/card.py 0x1F90B0 --only callees,twins   # only these parts

Parts, in this order (names for --skip / --only):
  head     address, size, instructions, class, unit (C / staging / asm unit) and file-map row,
           state (C, asm, parked, staging placeholder) - always printed
  parked   the first comment block of its parked file (nonmatching/ or staging/nonmatching/)
  twins    the nearest MATCHED functions by edit distance over the opcode sequence
           (tools/twins.py; -k N, default 3) and unmatched siblings at 0.90 or more
  models   (batch 293) C functions to copy the form from that are no opcode twins:
           "same unit" - matched functions of its own unit that share a caller, three or more
           callees, or all callees of a function that has only two (batch 299);
           "nearest parked in the unit" - parked functions of its unit with the same branches
           and calls in the same order (batch 299; their files are drafts, not matches), and
           those that call most of its callees, whatever their branches (batch 303);
           "same callees" - C functions of other units that call its
           rarest callees (each shared callee with the number of functions that call it)
  callees  each called function: C / asm, where it is declared (include/, src/, staging/) and
           how - one line per distinct prototype; "DISAGREE" when the declarations differ
  callers  who calls it (jal / j in the original), grouped by unit with C / asm; tables
           (.word) and lui / addiu pairs that take its address
  data     the data symbols it uses (section, gp-relative) and who else uses each
           (one function / its unit / other units) - the rodata_range.py question
  asm      the compact asm (tools/funcasm.py, with its address / section notes)
  m2c      the m2c draft with the unit's C file (or its staging file) as context

The data part reads every asm file once per configure (about 8 s) and keeps the index in
build/card_refs.json, keyed on build/configure_stamp.json; later calls take about 2 s.
"""
import argparse
import bisect
import hashlib
import json
import math
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import funcasm  # noqa: E402
import twins  # noqa: E402

PARTS = ["parked", "twins", "models", "callees", "callers", "data", "asm", "m2c"]
TWIN_FLOOR = 0.40   # below this a "twin" is noise: only the best one is named
TEXT = (0x100000, 0x356100)
DATA_SECS = [(0x35D600, 0x370100), (0x374300, 0x39BF00), (0x39BF00, 0x39C380)]
JAL = re.compile(r"^\s*[0-9A-F]+\s+\s?(jal|j)\s+([A-Za-z_][\w.$]*)\s*$", re.M)
SYMREF = re.compile(r"%(hi|lo|gp_rel)\(([\w.$]+)\)")
REFS_CACHE = ROOT / "build" / "card_refs.json"
STAMP = ROOT / "build" / "configure_stamp.json"


# ------------------------------------------------------------------ where things are
def file_map_row(addr):
    for line in (ROOT / "config/file_map.csv").read_text().splitlines()[1:]:
        r = line.split(",")
        if len(r) > 4 and r[2] == ".text" and int(r[0], 16) <= addr < int(r[1], 16):
            return r[4], int(r[0], 16), int(r[1], 16)
    return None


def c_unit_of(addr):
    for unit, s, e in twins.c_units():
        if s <= addr < e:
            return unit, s, e
    return None


_TEXTS = {}


def read(p):
    t = _TEXTS.get(p)
    if t is None:
        try:
            t = p.read_text(encoding="latin-1")
        except FileNotFoundError:
            # batch 283: a file that vanished while src/ was scanned (the commit check's
            # src/tmp*.c of tools/verify.sh / mwcc_try.py) reads as empty
            t = ""
        _TEXTS[p] = t
    return t


def staging_file_of(name):
    """staging/<Unit>.c that tags the function or holds its placeholder, else None."""
    pat = re.compile(r"^(?://@\s*%s\s|/\* %s: asm)" % (name, name), re.M)
    for p in sorted((ROOT / "staging").glob("*.c")):
        if pat.search(read(p)):
            return p
    return None


def parked_file_of(name):
    hits = sorted(list((ROOT / "nonmatching").glob(f"*/{name}.c")) +
                  list((ROOT / "staging/nonmatching").glob(f"*/{name}.c")))
    return hits[0] if hits else None


def state_of(ix, row):
    """(state, file) of a function: C / asm in src, tagged / placeholder in staging, asm unit."""
    name, addr = row["name"], int(row["addr"], 16)
    cu = c_unit_of(addr)
    if cu:
        p = ROOT / "src" / f"{cu[0]}.c"
        if p.exists():
            asm = re.search(r'^INCLUDE_ASM\("[^"]+",\s*%s\);' % name, read(p), re.M)
            return ("asm" if asm else "C"), f"src/{cu[0]}.c"
    st = staging_file_of(name)
    if st:
        tagged = re.search(r"^//@\s*%s\s" % name, read(st), re.M)
        return ("staging C" if tagged else "staging asm"), str(st.relative_to(ROOT)).replace("\\", "/")
    return "asm unit", None


# ------------------------------------------------------------------ the original image
class Xref:
    """Calls and address references from the original image (one pass, for all cards)."""

    def __init__(self, ix):
        self.ix = ix
        self.calls = {}      # target -> set of caller names
        self.callees = {}    # function name -> set of targets (filled by models())
        self.addr_code = {}  # target -> set of function names with a lui / addiu pair
        d, va0, off0, fsz = ix.d, ix.va0, ix.off0, ix.fsz
        n = (min(TEXT[1], va0 + fsz) - va0) // 4
        import struct
        W = struct.unpack_from("<%dI" % n, d, off0)
        starts = ix.starts
        names = [ix.by_addr[a]["name"] for a in starts]

        def owner(pc):
            k = bisect.bisect_right(starts, pc) - 1
            return names[k] if k >= 0 else "?"
        self.owner = owner
        lui = {}
        for i, w in enumerate(W):
            op = w >> 26
            pc = va0 + 4 * i
            if op == 3 or op == 2:
                t = ((w & 0x3FFFFFF) << 2) | (pc & 0xF0000000)
                if t in ix.by_addr:
                    c = owner(pc)
                    if op == 3 or c != ix.by_addr[t]["name"]:
                        self.calls.setdefault(t, set()).add(c)
            elif op == 0x0F:
                lui[(w >> 16) & 31] = (w & 0xFFFF, pc)
            elif op in (0x09, 0x0D):   # addiu / ori after a lui of the same register
                rs = (w >> 21) & 31
                h = lui.get(rs)
                if h and pc - h[1] < 64:
                    lo = w & 0xFFFF
                    t = (h[0] << 16) + (lo - 0x10000 if (op == 0x09 and lo & 0x8000) else lo)
                    if t in ix.by_addr:
                        self.addr_code.setdefault(t, set()).add(owner(pc))
        self.words = {}
        for s, e in DATA_SECS:
            if s - va0 + 0 > fsz:
                continue
            o = off0 + s - va0
            m = (min(e, va0 + fsz) - s) // 4
            for k, w in enumerate(struct.unpack_from("<%dI" % m, d, o)):
                if w in ix.by_addr:
                    self.words.setdefault(w, []).append(s + 4 * k)


# ------------------------------------------------------------------ declarations
DECL_FILES = None


def decl_files():
    global DECL_FILES
    if DECL_FILES is None:
        # batch 283: the temporary src/tmp*.c of a running check are not declarations
        DECL_FILES = (sorted((ROOT / "include").glob("*.h")) + sorted((ROOT / "src").glob("*.h")) +
                      sorted(p for p in (ROOT / "src").glob("*.c") if not p.name.startswith("tmp")) +
                      sorted((ROOT / "staging").glob("*.c")))
    return DECL_FILES


def split_params(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
            continue
        depth += ch in "(["
        depth -= ch in ")]"
        cur += ch
    out.append(cur)
    return [p.strip() for p in out]


TYPEWORDS = {"int", "char", "short", "long", "float", "double", "void", "signed", "unsigned", "const",
             "volatile", "struct", "union", "enum", "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64",
             "f32", "f64", "u128", "s128"}


def norm_param(p):
    p = re.sub(r"\s+", " ", p).strip()
    if "(" in p or p in ("void", "...", ""):
        return p
    m = re.match(r"^(.*?[\s*])([A-Za-z_]\w*)(\s*\[[^\]]*\])*$", p)
    if m and m.group(2) not in TYPEWORDS and m.group(1).strip():
        arr = "[]" if m.group(3) else ""
        return re.sub(r"\s+\*", " *", m.group(1).strip()).replace("* ", "*") + arr
    return p


def declarations(names):
    """name -> [(normalized prototype, file, is_definition, flags)]"""
    if not names:
        return {}
    alt = "|".join(sorted(map(re.escape, names)))
    rx = re.compile(r"^(?![ \t#/])([^\n;{}()=#]*?[\s*])(%s)\s*\(([^;{}]*?)\)\s*([;{])" % alt, re.M)
    out = {n: [] for n in names}
    for p in decl_files():
        t = read(p)
        if not any(n in t for n in names):
            continue
        rel = str(p.relative_to(ROOT)).replace("\\", "/")
        for m in rx.finditer(t):
            pre = re.sub(r"\s+", " ", m.group(1)).strip()
            if re.search(r"\b(return|if|else|while|case|goto)\b", pre) or not pre:
                continue
            flags = [w for w in ("static", "inline") if re.search(r"\b%s\b" % w, pre)]
            ret = re.sub(r"\b(extern|static|inline)\b", "", pre)
            ret = re.sub(r"\s+", " ", ret).strip()
            ret = re.sub(r"\s*\*\s*", " *", ret).strip()
            params = ", ".join(norm_param(x) for x in split_params(m.group(3)))
            out[m.group(2)].append(("%s %s(%s)" % (ret, m.group(2), params), rel, m.group(4) == "{", flags))
    return out


# ------------------------------------------------------------------ data users (cached)
def refs_index():
    """function -> [symbols] from every asm file; cached per configure stamp."""
    key = hashlib.sha1(STAMP.read_bytes()).hexdigest() if STAMP.exists() else None
    if key and REFS_CACHE.exists():
        try:
            c = json.loads(REFS_CACHE.read_text())
            if c.get("key") == key:
                return c["refs"]
        except ValueError:
            pass
    import rodata_range
    refs = {f: sorted(s) for f, s in rodata_range.refs_by_function().items()}
    if key:
        tmp = REFS_CACHE.with_suffix(".tmp%d" % os.getpid())
        tmp.write_text(json.dumps({"key": key, "refs": refs}))
        os.replace(tmp, REFS_CACHE)
    return refs


# ------------------------------------------------------------------ models (batch 293)
SAME_UNIT_CALLEES = 3   # shared callees that make a function of the own unit a model
RARE = 40               # a callee with more callers than this says nothing about the form


def models(ix, xr, name, addr, unit):
    """(same unit, same callees): [(score, name, shared callers, shared callees)], best first.

    The score adds log(all functions / callers) over the shared callees, so one callee with
    three callers counts more than several that everything calls; at equal scores the
    function nearest in size comes first."""
    if not xr.callees:
        for t, cs in xr.calls.items():
            for c in cs:
                xr.callees.setdefault(c, set()).add(t)
    mine = xr.callees.get(name, set()) - {addr}
    callers = xr.calls.get(addr, set()) - {name}

    def size_of(f):
        return max(int(ix.by_name[f]["size"], 16), 4)
    weight = {t: math.log(len(ix.starts) / len(xr.calls[t])) for t in mine}
    same, other = [], []
    for o in ix.matched():
        if o == name:
            continue
        oa = int(ix.by_name[o]["addr"], 16)
        sc = sorted(mine & xr.callees.get(o, set()), key=lambda t: (len(xr.calls[t]), t))
        score = sum(weight[t] for t in sc)
        if unit and unit[1] <= oa < unit[2]:
            who = sorted(c for c in callers if oa in xr.callees.get(c, ()))
            if who or len(sc) >= SAME_UNIT_CALLEES or len(sc) == len(mine) == 2:
                same.append((score, o, who, sc))
        else:
            rare = [t for t in sc if len(xr.calls[t]) <= RARE]
            if rare:
                other.append((sum(weight[t] for t in rare), o, [], rare))

    def key(x):
        return -round(x[0], 6), abs(math.log(size_of(x[1]) / size_of(name))), x[1]
    return sorted(same, key=key), sorted(other, key=key)


PARKED_FLOOR = 0.50     # below this the branches have nothing in common
PARKED_SHARE = 0.60     # a parked sibling with this part of the callees (three or more) is a draft too


def flow_seq(ix, name):
    """The branches (by operation), calls (by target) and returns of a function, in order."""
    r = ix.by_name[name]
    out = []
    for w in ix.words(int(r["addr"], 16), int(r["size"], 16)):
        op = w >> 26
        if op == 3:
            out.append(w)
        elif op in (1, 2, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 0x11 and (w >> 21) & 31 == 8) \
                or (op == 0 and w & 0x3F in (8, 9)):
            out.append(twins.opclass(w))
    return out


def parked_in_unit(ix, xr, name, unit):
    """[(flow similarity, opcode similarity, name, shared callees)] of the parked functions of
    the unit, best first (xr.callees as models() fills it)."""
    calls = xr.callees.get(name, set())
    m, mine, out = ix.matched(), flow_seq(ix, name), []
    for a in ix.starts[bisect.bisect_left(ix.starts, unit[1]):bisect.bisect_left(ix.starts, unit[2])]:
        o = ix.by_addr[a]["name"]
        if o != name and o not in m and parked_file_of(o):
            out.append((twins.similarity(mine, flow_seq(ix, o)), twins.similarity(ix.seq(name), ix.seq(o)), o,
                        len(calls & xr.callees.get(o, set()))))
    return sorted(out, reverse=True)


def print_models(ix, xr, name, addr, unit, n=5):
    same, other = models(ix, xr, name, addr, unit)
    m = ix.matched()

    def line(o, bits):
        r = ix.by_name[o]
        print(f"      {o:24} 0x{int(r['addr'], 16):06X} {int(r['size'], 16):#6x}  {m[o]}  {'; '.join(bits)}")

    def called(ts):
        return short_list((f"{ix.by_addr[t]['name']} ({len(xr.calls[t])})" for t in ts), 4)
    print("-- models (C functions; a callee's number = how many functions call it)")
    if unit:
        print(f"   same unit ({len(same)})" + ("" if same else ": none"))
        for _, o, who, sc in same[:n]:
            line(o, ([f"shares {len(sc)}: " + called(sc)] if sc else []) +
                 (["same caller: " + short_list(who, 2)] if who else []))
        pk = parked_in_unit(ix, xr, name, unit)
        nc = len(xr.callees.get(name, ()))
        good = [p for p in pk if p[0] >= PARKED_FLOOR][:2]
        # most callees shared: named whatever the branches say (batch 303)
        good += sorted((p for p in pk if p not in good and p[3] >= 3 and p[3] >= PARKED_SHARE * nc),
                       key=lambda p: (-p[3], -p[0]))[:2]
        print("   nearest parked in the unit: " + (
            "; ".join(f"{o} (branches and calls {f:.2f}, opcodes {s:.2f}, shares {c} of {nc} callees) "
                      f"{str(parked_file_of(o).relative_to(ROOT)).replace(os.sep, '/')}" for f, s, o, c in good)
            if good else f"none at {PARKED_FLOOR:.2f} or more" + (f" (best {pk[0][2]} {pk[0][0]:.2f})" if pk else "")))
    print(f"   same callees, other units ({len(other)})" + ("" if other else ": none"))
    for _, o, _, sc in other[:n]:
        line(o, [called(sc)])


# ------------------------------------------------------------------ the card
def short_list(items, n=8):
    items = list(items)
    return ", ".join(items[:n]) + (" ... (+%d)" % (len(items) - n) if len(items) > n else "")


def card(ix, xr, key, parts, k, cache):
    row = twins.resolve(ix, key)
    if row is None:
        print(f"== {key}: no such function in config/functions.csv")
        return
    name, addr, size = row["name"], int(row["addr"], 16), int(row["size"], 16)
    st, fpath = state_of(ix, row)
    fm = file_map_row(addr)
    cu = c_unit_of(addr)
    pk = parked_file_of(name)
    n_ins = len(ix.seq(name))
    print(f"== {name} 0x{addr:06X} size {size:#x} ({n_ins} insns), class {row['class']}"
          f"{', ' + row['class_rule'] if row['class'] != 'mwcc' else ''}")
    unit = (f"C unit {cu[0]}" if cu else "no C unit") + \
        (f"; file-map row {fm[0]} 0x{fm[1]:06X}-0x{fm[2]:06X}" if fm else "")
    print(f"   {unit}; state: {st}" + (f" in {fpath}" if fpath else "") +
          (f"; parked: {str(pk.relative_to(ROOT)).replace(os.sep, '/')}" if pk else ""))

    path, text = funcasm.find(name, addr)

    if "parked" in parts and pk:
        t = read(pk)
        m = re.match(r"\s*/\*.*?\*/", t, re.S)
        ls = (m.group(0) if m else "").strip().splitlines()
        print("-- parked header" + (f" (first 14 of {len(ls)} lines)" if len(ls) > 14 else ""))
        for l in ls[:14]:
            print("   " + l.rstrip())

    if "twins" in parts:
        best = ix.nearest(name, k, 0.0)
        good = [b for b in best if b[0] >= TWIN_FLOOR]
        print("-- twins (matched; similarity of the opcode sequences)")
        for s, o, p in good:
            ro = ix.by_name[o]
            print(f"   {s:.2f}  {o:24} 0x{int(ro['addr'], 16):06X} {int(ro['size'], 16):#6x}  {p}")
        if not good:
            print(f"   none at {TWIN_FLOOR:.2f} or more" +
                  (f" (best {best[0][0]:.2f} {best[0][1]}, {best[0][2]})" if best else ""))
        sib = siblings(ix, name, cache)
        if sib:
            print("   unmatched siblings: " + ", ".join(f"{o} {s:.2f}" + (" (parked)" if parked_file_of(o) else "")
                                                  for s, o in sib))

    if "models" in parts:
        print_models(ix, xr, name, addr, cu)

    if "callees" in parts:
        callees = []
        for kind, t in JAL.findall(funcasm.compact(text or "")):
            if t.startswith(".L") or t == name or t in callees:
                continue
            callees.append(t)
        print(f"-- callees ({len(callees)})")
        decl = declarations(callees)
        for c in callees:
            r = ix.by_name.get(c)
            cs = state_of(ix, r)[0] if r else "?"
            ds = decl.get(c, [])
            forms = {}
            for proto, rel, isdef, flags in ds:
                forms.setdefault(proto, []).append(rel + (" (def)" if isdef else "") +
                                                    (" static" if "static" in flags else ""))
            if not forms:
                print(f"   {c} ({cs}): no declaration in include/, src/, staging/")
                continue
            dis = f" DISAGREE ({len(forms)} forms)" if len(forms) > 1 else ""
            print(f"   {c} ({cs}){dis}")
            for proto, where in sorted(forms.items(), key=lambda kv: -len(kv[1])):
                print(f"      {proto}  <- {short_list(where, 4)}")

    if "callers" in parts:
        cl = sorted(xr.calls.get(addr, ()))
        by = {}
        for c in cl:
            r = ix.by_name.get(c)
            u = (c_unit_of(int(r["addr"], 16)) or (r["tu_name"],))[0] if r else "?"
            s = state_of(ix, r)[0] if r else "?"
            by.setdefault(u, []).append(c + ("" if s == "C" else f" ({s})"))
        print(f"-- callers ({len(cl)})")
        for u, fs in sorted(by.items()):
            print(f"   {u}: {short_list(fs, 10)}")
        tw = xr.words.get(addr, [])
        ac = sorted(xr.addr_code.get(addr, ()))
        if tw:
            print("   address in data at " + short_list(("0x%06X" % a for a in tw), 6))
        if ac:
            print("   address built in code (lui / addiu) by " + short_list(ac, 6))

    if "data" in parts:
        syms = []
        for kind, s in SYMREF.findall(text or ""):
            if s not in [x[0] for x in syms] and not s.startswith(".L"):
                syms.append((s, kind))
        gp = {s for kind, s in SYMREF.findall(text or "") if kind == "gp_rel"}
        funcs = set(ix.by_name)
        syms = [(s, kd) for s, kd in syms if s not in funcs]
        print(f"-- data ({len(syms)})")
        if syms:
            if "refs" not in cache:
                cache["refs"] = refs_index()
                users = {}
                for f, ss in cache["refs"].items():
                    for s in ss:
                        users.setdefault(s, []).append(f)
                cache["users"] = users
            for s, kd in syms:
                m = re.search(r"_([0-9A-F]{8})$", s)
                a = int(m.group(1), 16) if m else funcasm.map_addresses().get(s)
                sec = funcasm.section_of(a) if a is not None else "?"
                us = [u for u in cache["users"].get(s, []) if u != name]
                units = {}
                for u in us:
                    r = ix.by_name.get(u)
                    un = (c_unit_of(int(r["addr"], 16)) or (r["tu_name"],))[0] if r else "?"
                    units.setdefault(un, []).append(u)
                own = (cu[0] if cu else (fm[0][:-2] if fm and fm[0].endswith(".c") else fm[0] if fm else "?"))
                if not us:
                    who = "only this function"
                elif set(units) == {own}:
                    who = f"this unit: {short_list(us, 4)}"
                else:
                    who = f"{len(units)} units: " + short_list(
                        (f"{un} ({len(fs)})" for un, fs in sorted(units.items())), 5)
                print(f"   {s:22} {sec:8}{' gp' if s in gp else '   '}  {who}")

    if "asm" in parts:
        print("-- asm" + (f" ({str(path.relative_to(ROOT)).replace(os.sep, '/')})" if path else ""))
        if text:
            sys.stdout.write(funcasm.annotate(funcasm.compact(text), 44))
        else:
            print("   not found under asm/ (run configure.py)")

    if "m2c" in parts:
        print("-- m2c")
        ctx = []
        if fpath:
            ctx = ["--ctx-file", fpath]
        r = subprocess.run([sys.executable, str(ROOT / "tools/m2c.py"), name] + ctx,
                           capture_output=True, text=True, cwd=ROOT)
        sys.stdout.write(r.stdout)
        if r.returncode:
            sys.stdout.write("   m2c: " + (r.stderr.strip().splitlines() or ["failed"])[-1] + "\n")


def siblings(ix, name, cache, floor=0.90, k=3):
    """Unmatched functions (in any unit) with the same operation sequence or nearly."""
    if "unmatched" not in cache:
        m = ix.matched()
        cache["unmatched"] = [r["name"] for r in ix.rows if r["class"] == "mwcc" and r["name"] not in m]
    a = ix.seq(name)
    out = []
    for o in cache["unmatched"]:
        if o == name:
            continue
        b = ix.seq(o)
        if not b or min(len(a), len(b)) / max(len(a), len(b)) < floor:
            continue
        s = twins.similarity(a, b)
        if s >= floor:
            out.append((s, o))
    out.sort(reverse=True)
    return out[:k]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="+", help="address or name; several allowed")
    ap.add_argument("--skip", default="", help="comma list of parts to leave out")
    ap.add_argument("--only", default="", help="comma list of the only parts to print")
    ap.add_argument("-k", type=int, default=3, help="number of matched twins (default 3)")
    a = ap.parse_args()
    parts = set(a.only.split(",")) if a.only else set(PARTS)
    parts -= set(a.skip.split(","))
    bad = parts - set(PARTS)
    if bad:
        ap.error("unknown part(s) %s; parts: %s" % (",".join(sorted(bad)), ",".join(PARTS)))
    ix = twins.Index()
    xr = Xref(ix) if parts & {"callers", "models"} else None
    cache = {}
    for key in a.func:
        card(ix, xr, key, parts, a.k, cache)
    return 0


if __name__ == "__main__":
    sys.exit(main())
