#!/usr/bin/env python3
"""Segment map for a flat PS2 EE ELF (built for SLUS_214.62, Samurai Warriors 2).

Usage (from the repo root):
    .venv/Scripts/python -I tools/segmap.py disc/SLUS_214.62 \
        --functions config/functions.csv --file-map config/file_map.csv \
        --doc docs/segments.md [--report scratch_segmap/segmap_report.txt]

What it does (details and the reasoning are in docs/segments.md):
  1. Splits .text into functions with a control-flow linear sweep (jr ra, tail j,
     jump tables, jal targets as hard starts) and cross-checks the starts against
     jal targets, data pointers, prologues and nop padding.
  2. Classifies each function: asm (crt0, syscall stubs, cop0/VU0-macro routines
     without a frame), gcc (Sony SDK libraries) or mwcc (game code), and builds
     compiler zones.
  3. Collects data references (lui/lo pairs, gp-relative) per function and checks
     that data/rodata/sdata/sbss/bss follow text order.
  4. Finds translation units: GCC zones by 16-byte object padding and library
     identity; MWCC zones by "bonding" (local static calls, shared data items,
     function-pointer tables, __FILE__ anchors) — a cut is never placed inside a
     bonded range.
  5. Assigns data items to units (unit-private items, longest monotone chain) and
     writes per-unit section ranges.
Outputs: functions CSV, file-map CSV, a generated block inside the doc (between
<!-- BEGIN GENERATED --> and <!-- END GENERATED -->), and a text report.
Everything printed is addresses, sizes, names and counts (no code or data bytes).
"""
import argparse
import bisect
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from eeimage import (Image, decode_branch, find_jump_table, s16, JR_RA,  # noqa: E402
                     MEM_OPS, STORE_OPS, LOAD_OPS)

# ---------------------------------------------------------------- constants
SYSCALLS = {  # ps2sdk ee/kernel/include/syscallnr.h (number -> name)
    1: "ResetEE", 2: "SetGsCrt", 4: "KExit", 5: "ResumeIntrDispatch", 6: "_LoadExecPS2",
    7: "_ExecPS2", 8: "ResumeT3IntrDispatch", 10: "AddSbusIntcHandler",
    11: "RemoveSbusIntcHandler", 12: "Interrupt2Iop", 13: "SetVTLBRefillHandler",
    14: "SetVCommonHandler", 15: "SetVInterruptHandler", 16: "AddIntcHandler",
    17: "RemoveIntcHandler", 18: "AddDmacHandler", 19: "RemoveDmacHandler",
    20: "_EnableIntc", 21: "_DisableIntc", 22: "_EnableDmac", 23: "_DisableDmac",
    24: "_SetAlarm", 25: "_ReleaseAlarm", 252: "SetAlarm", -253: "iSetAlarm", 254: "ReleaseAlarm",
    -255: "iReleaseAlarm", -26: "_iEnableIntc", -27: "_iDisableIntc",
    -28: "_iEnableDmac", -29: "_iDisableDmac", -30: "_iSetAlarm", -31: "_iReleaseAlarm",
    32: "CreateThread", 33: "DeleteThread", 34: "StartThread", 35: "ExitThread",
    36: "ExitDeleteThread", 37: "TerminateThread", -38: "iTerminateThread",
    39: "DisableDispatchThread", 40: "EnableDispatchThread", 41: "ChangeThreadPriority",
    -42: "iChangeThreadPriority", 43: "RotateThreadReadyQueue",
    -44: "_iRotateThreadReadyQueue", 45: "ReleaseWaitThread", -46: "iReleaseWaitThread",
    47: "GetThreadId", -47: "_iGetThreadId", 48: "ReferThreadStatus",
    -49: "iReferThreadStatus", 50: "SleepThread", 51: "WakeupThread", -52: "_iWakeupThread",
    53: "CancelWakeupThread", -54: "iCancelWakeupThread", 55: "SuspendThread",
    -56: "_iSuspendThread", 57: "ResumeThread", -58: "iResumeThread", 59: "RFU059",
    60: "SetupThread", 61: "SetupHeap", 62: "EndOfHeap", 64: "CreateSema", 65: "DeleteSema",
    66: "SignalSema", -67: "iSignalSema", 68: "WaitSema", 69: "PollSema", -70: "iPollSema",
    71: "ReferSemaStatus", -72: "iReferSemaStatus", -73: "iDeleteSema",
    74: "SetOsdConfigParam", 75: "GetOsdConfigParam", 76: "GetGsHParam", 77: "GetGsVParam",
    78: "SetGsHParam", 79: "SetGsVParam", 80: "CreateEventFlag", 81: "DeleteEventFlag",
    82: "SetEventFlag", 83: "iSetEventFlag", 85: "PutTLBEntry", -85: "iPutTLBEntry",
    86: "_SetTLBEntry", -86: "iSetTLBEntry", 87: "GetTLBEntry", -87: "iGetTLBEntry",
    88: "ProbeTLBEntry", -88: "iProbeTLBEntry", 89: "ExpandScratchPad", 90: "Copy",
    91: "GetEntryAddress", 92: "EnableIntcHandler", -92: "iEnableIntcHandler",
    93: "DisableIntcHandler", -93: "iDisableIntcHandler", 94: "EnableDmacHandler",
    -94: "iEnableDmacHandler", 95: "DisableDmacHandler", -95: "iDisableDmacHandler",
    96: "KSeg0", 97: "EnableCache", 98: "DisableCache", 99: "GetCop0", 100: "FlushCache",
    102: "CpuConfig", -103: "iGetCop0", -104: "iFlushCache", -106: "iCpuConfig",
    107: "sceSifStopDma", 108: "SetCPUTimerHandler", 109: "SetCPUTimer",
    110: "SetOsdConfigParam2", 111: "GetOsdConfigParam2", 112: "GsGetIMR", -112: "iGsGetIMR",
    113: "GsPutIMR", -113: "iGsPutIMR", 114: "SetPgifHandler", 115: "SetVSyncFlag",
    116: "SetSyscall", 117: "_print", 118: "sceSifDmaStat", -118: "isceSifDmaStat",
    119: "sceSifSetDma", -119: "isceSifSetDma", 120: "sceSifSetDChain",
    -120: "isceSifSetDChain", 121: "sceSifSetReg", 122: "sceSifGetReg", 123: "_ExecOSD",
    124: "Deci2Call", 125: "PSMode", 126: "MachineType", 127: "GetMemorySize",
    128: "_GetGsDxDyOffset", 130: "_InitTLB", 131: "FindAddress", 133: "SetMemoryMode",
    134: "GetMemoryMode", 135: "ExecPSX",
}

# string regex -> library (seeds for naming the GCC islands)
LIB_SEEDS = [
    (r"sd_call\.c", "sd_call"),
    (r"^SceCd|sceCd|Libcdvd|ee call cmd|[NS]cmd fail", "libcdvd"),
    (r"^libdma", "libdma"),
    (r"vfprintf|^\(null\)$|^Infinity$|^NaN$|^Inf$", "libc"),
    (r"^sceGsSyncPath|_CHCR=|VIF1_STAT", "libgraph"),
    (r"libkernl|^SceKernel|^SceSifrpc|^SceStdio|rom0:UDNL|^# TLB spad", "libkernl"),
    (r"modion type|macroblock_address|slice_start_code|quantizer_matrix|ScalableExtension"
     r"|Unknown Extension|internal alignment error|picture sutructure|Too small buffer size"
     r"|MPEG ERROR|code detected\(BDEC\)", "libmpeg"),
    (r"^sceMc_", "libmc"),
    (r"libpad", "libpad"),
    (r"libmtap|sceMtap", "libmtap"),
]
# exact string -> name of the (single) function that references it. Only strings that
# name their function or are printed by exactly one well-known SDK function.
STRING_NAMES = {   # matched as string prefixes
    "sceGsSyncPath: DMA Ch.1 does not terminate": ("sceGsSyncPath", "high"),
    "sceCdStRead BLK Read cur_size=": ("sceCdStRead", "high"),
    "Libcdvd bind err %d CD_Init": ("sceCdInit", "medium"),
    "libpad: pad port is already open": ("scePadPortOpen", "medium"),
    "[libpad.a = %d.%d, padman.irx": ("scePadInit", "medium"),
    "[libmtap.a = %d.%d, mtapman.irx": ("sceMtapInit", "medium"),
    "bug in vfprintf: bad base": ("_vfprintf_r", "medium"),
    "SceSifrpcBind": ("sceSifBindRpc", "medium"),
}
for _n in ("Open", "Close", "Lseek", "Read", "Write", "Ioctl", "Ioctl2", "Mkdir", "Format",
           "AddDrv", "Dclose", "Dread", "Getstat", "Chstat", "Rename", "Sync", "Mount", "Lseek64",
           "Devctl", "Symlink", "Readlink"):
    STRING_NAMES["SceStdio%sSema" % _n] = ("sce" + _n, "medium")

# library -> hint word for game units that call it
LIB_HINT = {"libmc": "memcard", "libpad": "pad", "libmtap": "multitap", "libmpeg": "movie",
            "sd_call": "sound", "libcdvd": "cdvd", "libgraph": "gs", "libdma": "dma"}

CALLER_SAVED = (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31)
WRITES_RT = set(range(0x08, 0x10)) | {0x18, 0x19, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
                                       0x26, 0x27, 0x37, 0x1A, 0x1B, 0x1E}
SREGS = set(range(16, 24)) | {30}


def h(x):
    return "0x%06X" % x


def fname(a):
    return "func_%08X" % a


# ---------------------------------------------------------------- 1. functions
def sweep(img, ts, te, hard_starts):
    """Linear control-flow sweep. Returns list of [start, end, end_reason] and jump tables."""
    W = img.words
    base = img.base

    def ix(va):
        return (va - base) >> 2

    funcs, jtables, unresolved_jr = [], {}, []
    pos = ts
    while pos < te:
        while pos < te and W[ix(pos)] == 0:
            pos += 4
        if pos >= te:
            break
        start, maxt, i, end, why = pos, pos, pos, None, None
        while i < te:
            if i > start and i in hard_starts:
                end, why = i, ("split_at_call_target" if i >= maxt else "split_conflict")
                break
            br = decode_branch(W[ix(i)], i)
            if br:
                kind, t = br
                if kind == "b":
                    maxt = max(maxt, t)
                elif kind == "bu":
                    if t > i:
                        maxt = max(maxt, t)
                    elif maxt < i + 8:
                        end, why = i + 8, "back_branch"
                        break
                elif kind == "j":
                    dw = W[ix(i) + 1]
                    tail = (t in hard_starts or ((dw >> 16) == 0x27BD and not dw & 0x8000)
                            or any((W[ix(i) - k] >> 16) in (0xDFBF, 0x8FBF, 0x7BBF) for k in (1, 2, 3)))
                    if not tail and start <= t <= i:
                        if maxt < i + 8:
                            end, why = i + 8, "back_jump"
                            break
                    elif not tail and t > i and t - i < 0x2000:
                        maxt = max(maxt, t)
                    elif maxt < i + 8:
                        end, why = i + 8, "tail_j"
                        break
                elif kind == "jr_ra":
                    if maxt < i + 8:
                        end = i + 4 if (i + 4) in hard_starts else i + 8
                        why = "jr_ra"
                        break
                elif kind == "jr":
                    jt = find_jump_table(img, ix(i), ix(start), start, min(te, start + 0x20000))
                    if jt:
                        jtables[jt[0]] = (start, i, jt[1])
                        maxt = max(maxt, max(jt[1]))
                    else:
                        unresolved_jr.append(i)
                        nxt = W[ix(i) + 2] if ix(i) + 2 < len(W) else 0
                        if maxt < i + 8 and (nxt == 0 or (i + 8) in hard_starts):
                            end, why = i + 8, "tail_jr"
                            break
            i += 4
        if end is None:
            end, why = te, "end_of_text"
        funcs.append([start, end, why])
        pos = end
    return funcs, jtables, unresolved_jr


class Func:
    __slots__ = ("start", "end", "next", "why", "ev", "cls", "rule", "zone", "unit",
                 "name", "nconf", "lib", "feat")

    def __init__(self, s, e, why):
        self.start, self.end, self.why = s, e, why
        self.ev = ""
        self.cls = self.rule = self.zone = self.name = self.nconf = self.lib = ""
        self.unit = None
        self.feat = {}


def features(img, f):
    W = img.words
    c = collections.Counter()
    luis = collections.Counter()
    prev = None
    for va in range(f.start, f.end, 4):
        w = W[(va - img.base) >> 2]
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        c["n"] += 1
        if rs == 29 and rt in SREGS:
            if op == 0x1F:
                c["sq_s"] += 1
            elif op == 0x3F:
                c["sd_s"] += 1
        if (w & 0xFFFF8000) == 0x27BD8000 and va - f.start <= 8:
            c["frame"] = 1
        if w == 0x0000000C:
            c["syscall"] += 1
        if op == 0x12 or op in (0x36, 0x3E):
            c["vu0"] += 1
        if op == 0x11 or op in (0x31, 0x39):
            c["fpu"] += 1
        if (op == 0x10 and rs == 4) or op == 0x2F or w in (0x0000040F, 0x42000018):
            c["cop0"] += 1          # mtc0, cache, sync.p, eret
        if op == 2:
            c["j"] += 1
        if op == 0x0F:
            luis[(rt, w & 0xFFFF)] += 1
        if prev is not None and (prev >> 26) == 0 and (prev & 0x3F) == 0x2B and op == 0x0E \
                and (w & 0xFFFF) == 1 and ((prev >> 21) & 31) == 0:
            c["sltu_xori"] += 1
        if (w & 0xFFFF8000) == 0x27BD8000:
            c["sp_dec"] += 1
        prev = w
    c["lui_rep"] = sum(v - 1 for v in luis.values() if v > 1)
    return c


def syscall_stub_num(img, f):
    """`addiu v1,zero,N ; syscall ; jr ra ; nop` (in any order of the first two)."""
    W = img.words
    ws = [W[(va - img.base) >> 2] for va in range(f.start, min(f.end, f.start + 0x30), 4)]
    if 0x0000000C not in ws:
        return None
    k = ws.index(0x0000000C)
    for w in ws[:k + 1]:
        if (w >> 16) == 0x2403:          # addiu v1, zero, imm
            return s16(w & 0xFFFF)
    return None


# ---------------------------------------------------------------- data refs
def scan_refs(img, funcs, gp, lo, hi):
    W = img.words
    out = []   # (pc, func_index, target, kind)  kind in addr/load/store/gp_*
    for fi, f in enumerate(funcs):
        hreg = {}
        for pc in range(f.start, f.end, 4):
            w = W[(pc - img.base) >> 2]
            op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            imm = w & 0xFFFF
            simm = s16(imm)
            tgt = kind = None
            if op == 0x0F:
                hreg[rt] = imm << 16
                continue
            if op in (0x09, 0x19):
                if rs == 28:
                    tgt, kind = (gp + simm) & 0xFFFFFFFF, "gp_addr"
                    hreg.pop(rt, None)
                elif rs in hreg:
                    tgt, kind = (hreg[rs] + simm) & 0xFFFFFFFF, "addr"
                    hreg.pop(rt, None)
                else:
                    hreg.pop(rt, None)
            elif op == 0x0D:
                if rs in hreg and lo <= (hreg[rs] | imm) < hi:
                    tgt, kind = hreg[rs] | imm, "addr"
                hreg.pop(rt, None)
            elif op in MEM_OPS:
                st = op in STORE_OPS
                if rs == 28:
                    tgt, kind = (gp + simm) & 0xFFFFFFFF, "gp_store" if st else "gp_load"
                elif rs in hreg:
                    tgt, kind = (hreg[rs] + simm) & 0xFFFFFFFF, "store" if st else "load"
                if op in LOAD_OPS and op not in (0x31, 0x35, 0x36):
                    hreg.pop(rt, None)
            elif op in WRITES_RT:
                hreg.pop(rt, None)
            elif op in (0, 0x1C):
                hreg.pop(rd, None)
            elif op == 3:
                for r in CALLER_SAVED:
                    hreg.pop(r, None)
            elif op in (0x10, 0x11, 0x12) and rs in (0, 1, 2):
                hreg.pop(rt, None)
            if tgt is not None and lo <= tgt < hi:
                out.append((pc, fi, tgt, kind))
    return out


def lis_indices(seq):
    """Indices of a longest non-decreasing subsequence of seq."""
    tails, tails_i, parent = [], [], [-1] * len(seq)
    for i, v in enumerate(seq):
        k = bisect.bisect_right(tails, v)
        if k == len(tails):
            tails.append(v)
            tails_i.append(i)
        else:
            tails[k] = v
            tails_i[k] = i
        parent[i] = tails_i[k - 1] if k else -1
    res = []
    i = tails_i[-1] if tails_i else -1
    while i >= 0:
        res.append(i)
        i = parent[i]
    return res[::-1]


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("--text-start", type=lambda x: int(x, 0), default=0x100000)
    ap.add_argument("--text-end", type=lambda x: int(x, 0), default=0x356100)
    ap.add_argument("--gp", type=lambda x: int(x, 0), default=0x3A3EF0)
    ap.add_argument("--k", type=int, default=40, help="bond window in functions")
    ap.add_argument("--functions")
    ap.add_argument("--file-map")
    ap.add_argument("--doc")
    ap.add_argument("--report")
    a = ap.parse_args()

    rep = []

    def say(*x):
        rep.append(" ".join(str(y) for y in x))

    img = Image(a.elf)
    W = img.words
    TS, TE = a.text_start, a.text_end

    def ix(va):
        return (va - img.base) >> 2

    # -------- section layout (verified below)
    SECT = collections.OrderedDict([
        ("vu1", (TE, 0x35D600)),
        ("data", (0x35D600, 0x370080)),
        ("vu2", (0x370100, 0x374210)),
        ("rodata", (0x374300, 0x39BF00)),
        ("sdata", (0x39BF00, img.end)),
        ("sbss", (img.end, 0x39C880)),
        ("bss", (0x39C880, img.bss_end)),
    ])

    def sec_of(t):
        for n, (s, e) in SECT.items():
            if s <= t < e:
                return n
        return None

    # -------- 1. functions
    jal = collections.Counter()
    jtgt = collections.Counter()
    for va in range(TS, TE, 4):
        w = W[ix(va)]
        if w >> 26 in (2, 3):
            t = ((va + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            (jal if w >> 26 == 3 else jtgt)[t] += 1
    jal_in = {t for t in jal if TS <= t < TE}
    raw, jtables, unresolved = sweep(img, TS, TE, jal_in)
    funcs = []
    if raw[0][0] > TS:                      # leading nop words before the entry point
        funcs.append(Func(TS, raw[0][0], "leading_padding"))
    funcs += [Func(s, e, w) for s, e, w in raw]
    for k, f in enumerate(funcs):
        f.next = funcs[k + 1].start if k + 1 < len(funcs) else TE
    starts = [f.start for f in funcs]
    fidx = {s: i for i, s in enumerate(starts)}

    def f_of(pc):
        return bisect.bisect_right(starts, pc) - 1

    # data pointers into text (outside jump tables)
    jt_words = set()
    for tb, (fs, jrpc, ents) in jtables.items():
        jt_words.update(range(tb, tb + 4 * len(ents), 4))
    ptr_start, ptr_inside = collections.Counter(), collections.Counter()
    ptr_inside_aligned = 0
    data_lo = SECT["data"][0]
    for va in range(data_lo, img.end, 4):
        if va in jt_words or SECT["vu2"][0] <= va < SECT["vu2"][1]:
            continue
        w = W[ix(va)]
        if TS <= w < TE and not w & 3:
            if w in fidx:
                ptr_start[w] += 1
            else:
                ptr_inside[w] += 1
                if w % 16 == 0:
                    ptr_inside_aligned += 1
    prologue_inside = 0
    for f in funcs:
        for va in range(f.start + 12, f.end, 4):
            if (W[ix(va)] & 0xFFFF8000) == 0x27BD8000 and W[ix(va - 8)] == JR_RA:
                prologue_inside += 1
    for k, f in enumerate(funcs):
        ev = ""
        if f.start in jal_in:
            ev += "J"
        if f.start in ptr_start:
            ev += "D"
        if f.start in jtgt:
            ev += "T"
        prev_end = funcs[k - 1].end if k else TS
        if f.start > prev_end:
            ev += "A"           # preceded by nop alignment padding
        elif k and funcs[k - 1].why == "jr_ra":
            ev += "R"           # directly after jr ra + delay slot
        f.ev = ev or "-"
        f.feat = features(img, f)
    n_j = sum(1 for f in funcs if "J" in f.ev)
    n_d = sum(1 for f in funcs if "D" in f.ev)
    n_t = sum(1 for f in funcs if "T" in f.ev)
    n_a = sum(1 for f in funcs if "A" in f.ev)
    n_p = sum(1 for f in funcs if f.feat["frame"])
    n_unref = sum(1 for f in funcs if not set(f.ev) & set("JDT"))
    say("== functions")
    say("sweep functions:", len(funcs), dict(collections.Counter(f.why for f in funcs)))
    say("jal targets in text:", len(jal_in), "-> at a sweep start:", n_j,
        "inside a function:", len(jal_in - set(starts)))
    say("j targets:", len(jtgt), "(of which also jal targets: %d)" % len(set(jtgt) & jal_in))
    say("data words -> text: at function start %d (distinct %d), inside functions %d "
        "(16-aligned %d), jump-table entries %d in %d tables" % (
            sum(ptr_start.values()), len(ptr_start), sum(ptr_inside.values()),
            ptr_inside_aligned, len(jt_words), len(jtables)))
    say("starts with prologue (addiu sp,-N in first 3 words):", n_p,
        "| prologue right after an inner jr ra (missed split?):", prologue_inside)
    say("starts preceded by nop padding:", n_a, "| starts reached only by sweep (no jal/ptr/j):",
        n_unref, "| unresolved jr reg:", len(unresolved))
    say("start alignment mod16:", dict(collections.Counter(f.start % 16 for f in funcs)))

    # -------- 2. classification
    entry = 0x100008
    for f in funcs:
        c = f.feat
        if f.why == "leading_padding":
            f.cls, f.rule = "asm", "leading_nops"
            continue
        if f.start <= entry < f.end or f.start == entry:
            f.cls, f.rule = "asm", "crt0_entry"
            continue
        n = syscall_stub_num(img, f)
        if n is not None and c["n"] <= 6:
            f.cls, f.rule = "asm", "syscall_stub"
            continue
        if c["syscall"] and not c["frame"] and c["n"] <= 16:
            f.cls, f.rule = "asm", "syscall_noframe"
            continue
        if not c["frame"] and (c["cop0"] >= 3 or (c["vu0"] * 2 >= c["n"] and c["n"] >= 4)):
            f.cls, f.rule = "A?", "cop0_noframe" if c["cop0"] >= 3 else "vu0_macro_noframe"
            continue
        g = m = 0
        k = fidx[f.start]
        gap_before = f.start - funcs[k - 1].end if k else 0
        if f.start % 16 == 8:
            g += 3                  # GCC .align 3; MWCC always 16-aligns functions
        if c["sd_s"] and not c["sq_s"]:
            g += 2                  # s-regs saved with sd (GCC) instead of sq (MWCC)
        if c["sq_s"] and not c["sd_s"]:
            m += 2
        if c["j"]:
            g += 1                  # MWCC never emits j in this binary
        if gap_before >= 8:
            m += 1                  # >= 2 nop words of padding: needs 16-byte alignment
        if c["sltu_xori"]:
            m += 1                  # !x as sltu rd,zero,rs; xori rd,rd,1
        f.rule = "score g%d/m%d" % (g, m)
        f.cls = "G" if g > m else ("M" if m > g else "?")
    # zones: runs of decided G/M; undecided take the run they sit in
    decided = [k for k, f in enumerate(funcs) if f.cls in ("G", "M")]
    zone_of = [None] * len(funcs)
    for k in decided:
        zone_of[k] = funcs[k].cls
    for k, f in enumerate(funcs):
        if zone_of[k] is None:
            p = bisect.bisect_left(decided, k)
            prv = funcs[decided[p - 1]].cls if p > 0 else None
            nxt = funcs[decided[p]].cls if p < len(decided) else None
            # undecided functions at a zone edge stay with the previous zone: a function
            # that starts a GCC object is 8-aligned (decided G) and the first function of an
            # MWCC object after GCC code usually has >= 8 bytes of padding before it (M)
            zone_of[k] = prv if prv else nxt
            if prv and nxt and prv != nxt:
                f.rule += " zone_edge"
    # smoothing: islands of <= 2 functions inside a long run of the other compiler
    runs = []
    for k in range(len(funcs)):
        if runs and runs[-1][0] == zone_of[k]:
            runs[-1][2] = k
        else:
            runs.append([zone_of[k], k, k])
    for r in range(1, len(runs) - 1):
        z, i0, i1 = runs[r]
        zp, zn = runs[r - 1], runs[r + 1]
        if i1 - i0 < 2 and zp[0] == zn[0] != z and zp[2] - zp[1] >= 2 and zn[2] - zn[1] >= 2:
            for k in range(i0, i1 + 1):
                zone_of[k] = zp[0]
                funcs[k].rule += " smoothed"
    for k, f in enumerate(funcs):
        f.zone = {"G": "gcc", "M": "mwcc"}[zone_of[k]] if zone_of[k] else "gcc"
        if f.cls in ("asm",):
            continue
        if f.cls == "A?":
            if f.zone == "gcc":
                f.cls = "asm"
            else:
                f.cls, f.rule = "mwcc", f.rule + " (in mwcc zone)"
            continue
        if f.cls in ("G", "M"):
            want = {"G": "gcc", "M": "mwcc"}[f.cls]
            if "smoothed" in f.rule:
                f.cls = f.zone
            elif want != f.zone:          # isolated disagreement inside a zone
                f.rule += " vs_zone"
                f.cls = "unknown"
            else:
                f.cls = want
            continue
        f.cls = f.zone
        f.rule += " +zone"
    # crt0 object: entry point up to _root (the InitThread root, an ExitThread stub)
    for f in funcs:
        if f.start < 0x100240:
            f.zone = "asm"
            if f.cls != "asm":
                f.cls, f.rule = "asm", "crt0_object"
    zones = []   # [compiler, first_idx, last_idx]
    for k, f in enumerate(funcs):
        z = f.zone
        if zones and zones[-1][0] == z:
            zones[-1][2] = k
        else:
            zones.append([z, k, k])
    say("== classification")
    say("classes:", dict(collections.Counter(f.cls for f in funcs)))
    say("asm rules:", dict(collections.Counter(f.rule for f in funcs if f.cls == "asm")))
    say("compiler zones (first function .. end):")
    for z, i, j in zones:
        say("  %-5s %s-%s  %4d funcs  0x%06X bytes" % (z, h(funcs[i].start), h(funcs[j].next),
                                                       j - i + 1, funcs[j].next - funcs[i].start))

    # -------- syscall names, known names
    for f in funcs:
        if f.rule == "syscall_stub" or f.rule == "syscall_noframe":
            n = syscall_stub_num(img, f)
            if n is not None:
                f.name = SYSCALLS.get(n, "syscall_%s%X" % ("m" if n < 0 else "", abs(n)))
                f.nconf = "high" if n in SYSCALLS else "medium"
    known = {0x100008: "_start", 0x1029F0: "main"}
    for ad, nm in known.items():
        if ad in fidx:
            funcs[fidx[ad]].name, funcs[fidx[ad]].nconf = nm, "high"
    # crt0 tail: root (ExitThread wrapper) passed to InitThread
    if 0x100220 in fidx:
        funcs[fidx[0x100220]].name, funcs[fidx[0x100220]].nconf = "_root", "high"

    # -------- 3. data references
    allrefs = scan_refs(img, funcs, a.gp, TS, img.bss_end)
    code_ptr = collections.Counter(t for pc, fi, t, k in allrefs if TS <= t < TE and k == "addr")
    refs = [r for r in allrefs if r[2] >= SECT["vu1"][0]]
    for f in funcs:
        if f.start in code_ptr:
            f.ev = (f.ev if f.ev != "-" else "") + "C"
    say("code-built pointers (lui+addiu) to function starts: %d distinct; to non-starts: %d" % (
        sum(1 for t in code_ptr if t in fidx), sum(1 for t in code_ptr if t not in fidx)))
    say("starts with no reference of any kind (jal, j, data pointer, code pointer):",
        sum(1 for f in funcs if not set(f.ev) & set("JDTC")))
    item_funcs = collections.defaultdict(set)
    for pc, fi, t, kind in refs:
        item_funcs[t].add(fi)
    gp_t = [t for pc, fi, t, k in refs if k.startswith("gp")]
    say("== sections")
    say("data refs from code:", len(refs), dict(collections.Counter(r[3] for r in refs)))
    lo_gp = min(gp_t)
    hi_gp = max(t for t in gp_t if t != a.gp)
    say("gp-relative targets: lowest %s (gp-0x7FF0 = %s) highest %s" % (
        h(lo_gp), h(a.gp - 0x7FF0), h(hi_gp)))
    nongp = sorted(t for pc, fi, t, k in refs if not k.startswith("gp"))
    say("first non-gp ref >= sbss items end:", h(min(t for t in nongp if t > hi_gp)))
    say("last non-gp ref below sdata start:", h(max(t for t in nongp if t < a.gp - 0x7FF0)))

    def zero(lo_, hi_):
        return all(W[ix(v)] == 0 for v in range(lo_, hi_, 4))
    say("checks: vu1 tail 0x35D5C0-0x35D600 zero:", zero(0x35D5C0, 0x35D600),
        "| data tail 0x370080-0x370100 zero:", zero(0x370080, 0x370100),
        "| vu2 tail 0x374210-0x374300 zero:", zero(0x374210, 0x374300))
    stores_hi = max((t for pc, fi, t, k in refs if k == "store" and t < 0x39BF00), default=0)
    say("highest non-gp store target below sdata:", h(stores_hi),
        "| stores into rodata range:", sum(1 for pc, fi, t, k in refs
                                         if k == "store" and SECT["rodata"][0] <= t < SECT["rodata"][1]))
    vu2_refs = sorted(set(funcs[fi].start for pc, fi, t, k in refs if sec_of(t) == "vu2"))
    say("vu2 block referenced by functions:", " ".join(h(x) for x in vu2_refs))

    # -------- call graph
    callers = collections.defaultdict(set)
    callees = collections.defaultdict(set)
    for va in range(TS, TE, 4):
        w = W[ix(va)]
        if w >> 26 == 3:
            t = ((va + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if t in fidx:
                callers[fidx[t]].add(f_of(va))
                callees[f_of(va)].add(fidx[t])

    # -------- library naming in gcc zones
    def cstr(t):
        b = img.cstring(t, 300)
        if b and len(b) >= 2 and all(32 <= ch < 127 or ch in (9, 10, 13) for ch in b):
            return b.decode()
        return None
    seeds = collections.defaultdict(collections.Counter)
    for pc, fi, t, kind in refs:
        if funcs[fi].zone != "gcc":
            continue
        s = cstr(t)
        if not s:
            continue
        for rx, lib in LIB_SEEDS:
            if re.search(rx, s):
                seeds[fi][lib] += 1
    for k, f in enumerate(funcs):
        if f.zone == "gcc" and f.rule in ("syscall_stub", "syscall_noframe"):
            seeds[k]["libkernl"] += 1
    by_str = collections.defaultdict(set)
    for pc, fi, t, kind in refs:
        st_ = cstr(t)
        if st_:
            for key in STRING_NAMES:
                if st_ == key or (st_.startswith(key) and not key.startswith("SceStdio")):
                    by_str[key].add(fi)
    for st_, fl in by_str.items():
        if len(fl) == 1:
            fi = fl.pop()
            if not funcs[fi].name:
                funcs[fi].name, funcs[fi].nconf = STRING_NAMES[st_]
    # SDK version strings ("PsIIlibcdvd 3000") sit at the start of each library's .data
    # block; data follows text order, so the code that uses the next data item after the
    # string belongs to that library (checked: every hit lands on the expected library)
    item_keys = sorted(item_funcs)
    version_anchor = {}
    d0, d1 = SECT["data"]
    for m in re.finditer(rb"PsIIlib([a-z]+(?:0(?=[ ]))?)", img.data[d0 - img.base:d1 - img.base]):
        va = d0 + m.start()
        lib = "lib" + m.group(1).decode()
        q = bisect.bisect_right(item_keys, va + 4)
        if q < len(item_keys) and item_keys[q] - va <= 0x40:
            for fi in item_funcs[item_keys[q]]:
                if funcs[fi].zone == "gcc":
                    seeds[fi][lib] += 10
                    version_anchor[fi] = (lib, va)
    for k, c in seeds.items():
        funcs[k].lib = c.most_common(1)[0][0]
        funcs[k].feat["lib_rule"] = "version_string" if k in version_anchor else "string"
    gidx = [k for k, f in enumerate(funcs) if f.zone == "gcc"]
    BASE_LIBS = {"libkernl", "libc"}     # called by every library: say nothing about callers
    for _ in range(8):   # propagate: callers' library, or non-base callees' library
        changed = 0
        for k in gidx:
            if funcs[k].lib:
                continue
            c = collections.Counter(funcs[x].lib for x in callers[k]
                                    if funcs[x].lib and funcs[x].zone == "gcc")
            c.update(funcs[x].lib for x in callees[k]
                     if funcs[x].lib and funcs[x].zone == "gcc" and funcs[x].lib not in BASE_LIBS)
            # unanimous only: a function shared by several libraries (SIF RPC, stdio, ...)
            # must not take the label of one of its users
            if len(c) == 1 and not any(funcs[x].zone == "gcc" and not funcs[x].lib for x in callers[k]):
                lib, n = c.most_common(1)[0]
                if n >= 1:
                    funcs[k].lib = lib
                    funcs[k].feat["lib_rule"] = "calls"
                    changed += 1
        if not changed:
            break
    # sandwich fill: unnamed run between two equal libs in the same zone
    labeled = [k for k in gidx if funcs[k].lib]
    for p in range(len(labeled) - 1):
        k1, k2 = labeled[p], labeled[p + 1]
        if funcs[k1].lib == funcs[k2].lib and all(funcs[x].zone == "gcc" for x in range(k1, k2)):
            for x in range(k1 + 1, k2):
                funcs[x].lib = funcs[k1].lib
                funcs[x].feat["lib_rule"] = "between"

    say("== libraries")
    va_by = collections.defaultdict(list)
    for fi, (lib, va) in sorted(version_anchor.items()):
        va_by[(va, lib)].append(funcs[fi].start)
    for (va, lib), fl in sorted(va_by.items()):
        say("  version string %-9s at %s -> next data item used by %d gcc functions, first %s" % (
            lib, h(va), len(fl), h(min(fl))))
    say("gcc functions with a library label:", sum(1 for k in gidx if funcs[k].lib), "of", len(gidx),
        dict(collections.Counter(funcs[k].feat.get("lib_rule", "none") for k in gidx)))

    # -------- 4. translation units
    units = []   # dict(first, last, compiler, name, conf_start, ev_start, anchor, lib)
    names_at = {}
    for m in re.finditer(rb"[A-Za-z_][A-Za-z0-9_]*\.c\x00", img.data):
        # the real string start is the referenced one, or the first 4-aligned letter
        cands = [img.base + o for o in range(m.start(), m.end() - 3)]
        refd = [va for va in cands if va in item_funcs]
        pick = refd[0] if refd else next((va for va in cands if va % 4 == 0), cands[0])
        names_at[pick] = img.data[pick - img.base:m.end() - 1].decode()
    anchor = collections.defaultdict(set)
    for pc, fi, t, kind in refs:
        if t in names_at and funcs[fi].zone == "mwcc":
            anchor[fi].add(names_at[t])
    unref_names = sorted(n for t, n in names_at.items() if t not in item_funcs)

    K = a.k
    nF = len(funcs)
    cover = [0] * nF
    csrc = [collections.Counter() for _ in range(nF)]

    def bond(i, j, kind):
        for p in range(min(i, j), max(i, j)):
            cover[p] += 1
            csrc[p][kind] += 1
    hub_items = set()
    for f_i, cs in callers.items():
        allf = cs | {f_i}
        if max(allf) - min(allf) <= K:
            bond(min(allf), max(allf), "call")
    for t, fl in item_funcs.items():
        if len(fl) > 1:
            if max(fl) - min(fl) <= K:
                bond(min(fl), max(fl), "data")
            else:
                hub_items.add(t)
    run = []

    def flush_run():
        if len(run) >= 2:
            fl = {fidx[x] for x in run}
            if max(fl) - min(fl) <= K:
                bond(min(fl), max(fl), "fptr")
    for va in range(data_lo, img.end, 4):
        if va in jt_words:
            continue
        w = W[ix(va)]
        if w in fidx:
            run.append(w)
        elif w == 0 and run:
            continue
        else:
            flush_run()
            run = []
    flush_run()
    # same __FILE__ name -> one unit; collect anchor positions per name
    pos_by_name = collections.defaultdict(list)
    for fi, ns in anchor.items():
        for n in ns:
            pos_by_name[n].append(fi)
    for n, ps in pos_by_name.items():
        bond(min(ps), max(ps), "file")
    # interleaved data: if a data item used only by component B lies strictly inside the
    # data span (same section) of a nearby earlier component A, or vice versa, A..B are one
    # unit (unit data blocks are contiguous and ordered like text, so interleaving can only
    # happen inside one unit). Repeated until stable; window = 3 components.
    sec_items = collections.defaultdict(list)   # function index -> [(section, addr)]
    for t, fl in item_funcs.items():
        s_ = sec_of(t)
        if s_ in ("data", "rodata", "sdata", "sbss", "bss"):
            for fi in fl:
                sec_items[fi].append((s_, t, min(fl), max(fl)))
    n_inter = 0
    INTER_MODE = os.environ.get('SEGMAP_INTER', 'none')  # experiment: any|two|mutual
    INTER_SKIP = set(filter(None, os.environ.get('SEGMAP_INTER_SKIP', '').split(',')))
    for _ in range(6 if INTER_MODE != 'none' else 0):
        comps_all = []
        cur = 0
        for p in range(nF - 1):
            if cover[p] == 0 or funcs[p].zone != funcs[p + 1].zone:
                comps_all.append((cur, p))
                cur = p + 1
        comps_all.append((cur, nF - 1))
        spans = []
        for c0, c1 in comps_all:
            d = collections.defaultdict(list)
            for fi in range(c0, c1 + 1):
                for s_, t, lo_f, hi_f in sec_items.get(fi, ()):
                    if lo_f >= c0 and hi_f <= c1:          # component-private item
                        d[s_].append(t)
            spans.append({k: (min(v), max(v), v) for k, v in d.items()})
        added = 0
        for q in range(len(comps_all)):
            for r in range(q + 1, min(q + 4, len(comps_all))):
                if funcs[comps_all[q][0]].zone != funcs[comps_all[r][1]].zone:
                    break
                hit = False
                nb_in = na_in = 0
                for s_, (alo, ahi, av) in spans[q].items():
                    if s_ not in spans[r] or s_ in INTER_SKIP:
                        continue
                    blo, bhi, bv = spans[r][s_]
                    nb_in += sum(1 for t in bv if alo < t < ahi)
                    na_in += sum(1 for t in av if blo < t < bhi)
                if INTER_MODE == "mutual":
                    hit = nb_in > 0 and na_in > 0
                elif INTER_MODE == "two":
                    hit = nb_in + na_in >= 2
                else:
                    hit = nb_in + na_in >= 1
                if hit:
                    bond(comps_all[q][1], comps_all[r][0], "interleave")
                    added += 1
                    break
        n_inter += added
        if not added:
            break

    # cut candidates
    boundary = {}   # p -> (conf, evidence)  cut between p and p+1
    for zi, (z, i, j) in enumerate(zones):
        if zi:
            boundary[i - 1] = ("high", "compiler switch %s->%s" % (zones[zi - 1][0], z))
    # gcc + mwcc zones: cut only at un-bonded gaps; labels = __FILE__ (mwcc) or string-seeded
    # library (gcc); a component holding two different labels is split at its weakest gap
    seed_lib = {k: c.most_common(1)[0][0] for k, c in seeds.items()}
    gcc_gaps = sum(1 for z, i, j in zones if z == "gcc" for p in range(i, j)
                   if funcs[p + 1].start - funcs[p].end >= 8)
    conflicts_fixed = 0
    conflict_log = []
    for z, i, j in zones:
        if z not in ("gcc", "mwcc"):
            continue

        def labels(fi):
            if z == "mwcc":
                return anchor.get(fi, set())
            return {seed_lib[fi]} if fi in seed_lib else set()
        comps = []
        cur = i
        for p in range(i, j):
            if cover[p] == 0:
                comps.append([cur, p])
                cur = p + 1
        comps.append([cur, j])
        fixed = []
        for c0, c1 in comps:
            ann = [(fi, sorted(labels(fi))[0]) for fi in range(c0, c1 + 1) if labels(fi)]
            cuts = []
            for (fa, na), (fb, nb) in zip(ann, ann[1:]):
                if na != nb:
                    best = min(range(fa, fb), key=lambda p: (cover[p], abs(p - (fa + fb) // 2)))
                    cuts.append(best)
                    conflicts_fixed += 1
                    conflict_log.append("%s@%s / %s@%s cut after %s (cover %d: %s)" % (
                        na, h(funcs[fa].start), nb, h(funcs[fb].start), h(funcs[best].start),
                        cover[best], dict(csrc[best])))
            last = c0
            for p in cuts:
                fixed.append([last, p, "forced"])
                last = p + 1
            fixed.append([last, c1, "bonded" if c1 > c0 else "single"])

        def comp_of(fi):
            for q, (x0, x1, _) in enumerate(fixed):
                if x0 <= fi <= x1:
                    return q
            return None
        merged = True
        while merged:   # attach singletons whose callers all sit in one adjacent unit
            merged = False
            for q, (x0, x1, kind) in enumerate(fixed):
                if kind != "single":
                    continue
                cs = {comp_of(c) for c in callers[x0] if i <= c <= j}
                cs.discard(None)
                cs.discard(q)
                if len(cs) == 1:
                    t_ = cs.pop()
                    if t_ in (q - 1, q + 1) and fixed[t_][2] != "single":
                        lo_, hi_ = min(x0, fixed[t_][0]), max(x1, fixed[t_][1])
                        fixed[t_] = [lo_, hi_, "bonded+caller"]
                        del fixed[q]
                        merged = True
                        break
        grouped = []    # consecutive singletons form one unit (not across a library change)
        for x0, x1, kind in fixed:
            if kind == "single" and grouped and grouped[-1][2] == "single" and not (
                    z == "gcc" and funcs[grouped[-1][1]].lib and funcs[x0].lib
                    and funcs[grouped[-1][1]].lib != funcs[x0].lib):
                grouped[-1][1] = x1
            else:
                grouped.append([x0, x1, kind])
        what = "__FILE__ names" if z == "mwcc" else "libraries"
        for q in range(1, len(grouped)):
            p = grouped[q][0] - 1
            ka, kb = grouped[q - 1][2], grouped[q][2]
            la, lb = labels(p), labels(p + 1)
            na = set().union(*(labels(fi) for fi in range(grouped[q - 1][0], grouped[q - 1][1] + 1)))
            nb = set().union(*(labels(fi) for fi in range(grouped[q][0], grouped[q][1] + 1)))
            if la and lb and la != lb:
                boundary[p] = ("high", "last/first functions carry different " + what)
            elif kb == "forced" or ka == "forced":
                boundary[p] = ("medium", "split between different %s at weakest bond" % what)
            elif na and nb and na != nb and ka != "single" and kb != "single":
                boundary[p] = ("high", "adjacent bonded units with different " + what)
            elif z == "gcc" and funcs[p].lib and funcs[p + 1].lib and funcs[p].lib != funcs[p + 1].lib:
                boundary[p] = ("medium", "library change %s->%s" % (funcs[p].lib, funcs[p + 1].lib))
            elif ka != "single" and kb != "single":
                boundary[p] = ("medium", "gap between two bonded units")
            else:
                boundary[p] = ("low", "next to functions with no bonding evidence")
    say("== units")
    say("bonds: gaps covered %d of %d; gaps >= 8 bytes inside gcc zones: %d; label conflicts split: %d;"
        " hub data items (span > K): %d" % (sum(1 for c in cover if c), nF - 1, gcc_gaps,
                                            conflicts_fixed, len(hub_items)))
    for x in conflict_log:
        say("  label conflict:", x)
    cut_list = sorted(boundary)
    first = 0
    for p in cut_list + [nF - 1]:
        units.append({"first": first, "last": p})
        first = p + 1
    for ui, u in enumerate(units):
        fs = funcs[u["first"]:u["last"] + 1]
        for f in fs:
            f.unit = ui
        pb = u["first"] - 1
        u["conf"], u["ev"] = boundary.get(pb, ("high", "text start"))
        nb = boundary.get(u["last"], ("high", "text end"))
        u["conf_end"] = nb[0]
        comp = collections.Counter(f.cls for f in fs)
        u["compiler"] = fs[0].zone
        u["classes"] = comp
        ns = sorted({n for k in range(u["first"], u["last"] + 1) for n in anchor.get(k, ())})
        u["file"] = ns[0] if len(ns) == 1 else ("/".join(ns) if ns else "")
        libs = collections.Counter(f.lib for f in fs if f.lib)
        u["lib"] = libs.most_common(1)[0][0] if libs else ""
        u["start"], u["end"] = fs[0].start, fs[-1].next
        u["n"] = len(fs)
        u["bytes"] = u["end"] - u["start"]
        u["fpu"] = sum(f.feat["fpu"] for f in fs)
        u["vu0"] = sum(f.feat["vu0"] for f in fs)
        u["big"] = sum(1 for f in fs if f.end - f.start >= 0x1000)
        u["maxf"] = max(f.end - f.start for f in fs)
        u["ninstr"] = sum(f.feat["n"] for f in fs)
        u["kind"] = "bonded" if u["n"] > 1 else "single"
    # note cuts where unit-private data of the two sides interleave. Not used to change
    # confidence: certain (compiler-switch / label) cuts interleave about as often as the
    # others, so at this granularity interleaving is dominated by extern references.
    upriv = collections.defaultdict(lambda: collections.defaultdict(list))
    for t, fl in item_funcs.items():
        s_ = sec_of(t)
        us_ = {funcs[fi].unit for fi in fl}
        if s_ in ("data", "rodata", "sdata", "sbss", "bss") and len(us_) == 1:
            upriv[us_.pop()][s_].append(t)
    n_inter_cut = collections.Counter()
    for ui in range(1, len(units)):
        A, B = upriv.get(ui - 1, {}), upriv.get(ui, {})
        bad = [s_ for s_ in A if s_ in B and max(A[s_]) > min(B[s_])]
        if bad and units[ui]["compiler"] == units[ui - 1]["compiler"]:
            n_inter_cut[units[ui]["conf"]] += 1
            units[ui]["ev"] += " [data interleaves: %s]" % ",".join(sorted(bad))
    say("cuts whose two sides have interleaving unit-private data (by original confidence):",
        dict(n_inter_cut))
    # names
    for ui, u in enumerate(units):
        if u["compiler"] == "asm" and u["start"] < 0x100300:
            u["name"] = "crt0"
        elif u["compiler"] == "gcc":
            u["name"] = "%s_%08X" % (u["lib"] or "gcclib", u["start"])
        else:
            if u["file"]:
                u["name"] = u["file"]
            else:
                hint = collections.Counter()
                for k in range(u["first"], u["last"] + 1):
                    for c in callees[k]:
                        if funcs[c].zone == "gcc" and funcs[c].lib in LIB_HINT:
                            hint[LIB_HINT[funcs[c].lib]] += 1
                hw = "_" + "_".join(x for x, _ in hint.most_common(2)) if hint else ""
                u["name"] = "tu_%08X%s" % (u["start"], hw)
    for f in funcs:
        u = units[f.unit]
        if not f.name and f.zone == "gcc" and f.lib:
            pass
    say("units:", len(units), "by compiler:", dict(collections.Counter(u["compiler"] for u in units)))
    say("start-boundary confidence:", dict(collections.Counter(u["conf"] for u in units)))
    say("mwcc units by confidence:", dict(collections.Counter(u["conf"] for u in units if u["compiler"] == "mwcc")))
    say("named mwcc units (__FILE__):", sum(1 for u in units if u["file"]),
        "| names with no code reference found:", ", ".join(unref_names) or "-")

    # -------- 5. data ownership and order check
    say("== data order vs text order")
    unit_items = collections.defaultdict(list)    # section -> [(addr, unit)]
    for t, fl in item_funcs.items():
        s = sec_of(t)
        if not s:
            continue
        us = {funcs[fi].unit for fi in fl}
        if len(us) == 1:
            unit_items[s].append((t, us.pop()))
    zone_order = {}
    for zi, (z, i, j) in enumerate(zones):
        for k in range(i, j + 1):
            zone_order[k] = zi
    owned = collections.defaultdict(lambda: collections.defaultdict(list))
    for s in SECT:
        lst = sorted(unit_items.get(s, []))
        if not lst:
            continue
        seq = [u for _, u in lst]
        keep = lis_indices(seq)
        desc = sum(1 for x, y in zip(seq, seq[1:]) if y < x)
        # zone-level: items referenced by a single compiler zone
        zl = sorted((t, zone_order[min(fl)]) for t, fl in item_funcs.items()
                    if sec_of(t) == s and len({zone_order[x] for x in fl}) == 1)
        zdesc = sum(1 for x, y in zip(zl, zl[1:]) if y[1] < x[1])
        say("  %-6s unit-private items %5d, in longest monotone chain %5d (%.1f%%), descents %4d"
            " | single-zone items %5d, zone descents %d" % (
                s, len(lst), len(keep), 100.0 * len(keep) / len(lst), desc, len(zl), zdesc))
        for q in keep:
            t, u = lst[q]
            owned[s][u].append(t)
    # per-unit section ranges
    data_rows = []
    for s, (s0, s1) in SECT.items():
        if s in ("vu1", "vu2"):
            continue
        us = sorted(owned[s])
        for q, u in enumerate(us):
            first_t = min(owned[s][u]) if q else s0
            end_t = min(owned[s][us[q + 1]]) if q + 1 < len(us) else s1
            n_it = len(owned[s][u])
            conf = "medium" if n_it >= 3 and units[u]["conf"] != "low" else "low"
            data_rows.append((first_t, end_t, s, units[u], conf, n_it))
    say("per-unit data ranges:", len(data_rows), dict(collections.Counter(r[2] for r in data_rows)))

    # -------- outputs
    if a.functions:
        with open(a.functions, "w", newline="\n") as fh:
            wr = csv.writer(fh, lineterminator="\n")
            wr.writerow(["addr", "size", "class", "tu_name", "name", "name_confidence",
                         "start_evidence", "class_rule"])
            for f in funcs:
                u = units[f.unit]
                nm = f.name or fname(f.start)
                wr.writerow(["0x%08X" % f.start, "0x%X" % (f.next - f.start), f.cls, u["name"],
                             nm, f.nconf if f.name else "", f.ev, f.rule.strip()])
    if a.file_map:
        with open(a.file_map, "w", newline="\n") as fh:
            wr = csv.writer(fh, lineterminator="\n")
            wr.writerow(["start", "end", "section", "compiler", "name", "confidence", "evidence"])
            for u in units:
                conf = min(u["conf"], u["conf_end"], key=["low", "medium", "high"].index)
                ev = "start: %s; end: %s; %d funcs" % (u["ev"], u["conf_end"], u["n"])
                if u["file"]:
                    ev += "; __FILE__ %s" % u["file"]
                wr.writerow(["0x%08X" % u["start"], "0x%08X" % u["end"], ".text", u["compiler"],
                             u["name"], conf, ev])
            vu1_users = sorted({units[funcs[fi].unit]["name"] for pc, fi, t, k in refs if sec_of(t) == "vu1"})
            wr.writerow(["0x%08X" % SECT["vu1"][0], "0x%08X" % SECT["vu1"][1], ".vudata", "vu-asm",
                         "vu1_microcode", "high", "15 DMA-ret/VIF-MPG packets; used by " + " ".join(vu1_users[:6])])
            vu2_users = sorted({units[funcs[fi].unit]["name"] for pc, fi, t, k in refs if sec_of(t) == "vu2"})
            wr.writerow(["0x%08X" % SECT["vu2"][0], "0x%08X" % SECT["vu2"][1], ".vudata", "vu-asm",
                         "vu_microcode_2", "medium", "DMA/VIF MPG block between .data and .rodata; used by "
                         + " ".join(vu2_users)])
            for t0, t1, s, u, conf, n_it in sorted(data_rows, key=lambda r: r[0]):
                wr.writerow(["0x%08X" % t0, "0x%08X" % t1, "." + s, u["compiler"], u["name"], conf,
                             "%d unit-private items in monotone chain" % n_it])
    # report + doc
    if a.doc:
        gen = []
        gen.append("### Generated summary (tools/segmap.py)\n")
        gen.append("```")
        gen.extend(rep)
        gen.append("```\n")
        gen.append("### Compiler zones\n")
        gen.append("| zone | range | functions | bytes |")
        gen.append("|---|---|---:|---:|")
        for z, i, j in zones:
            gen.append("| %s | %s-%s | %d | 0x%X |" % (z, h(funcs[i].start), h(funcs[j].next), j - i + 1,
                                                    funcs[j].next - funcs[i].start))
        gen.append("\n### Library units (GCC zones)\n")
        gen.append("| range | name | funcs | bytes | fpu% | vu0% | start conf | start evidence |")
        gen.append("|---|---|---:|---:|---:|---:|---|---|")
        for u in units:
            if u["compiler"] in ("gcc", "asm"):
                gen.append("| %s-%s | %s | %d | 0x%X | %.1f | %.1f | %s | %s |" % (
                    h(u["start"]), h(u["end"]), u["name"], u["n"], u["bytes"],
                    100.0 * u["fpu"] / u["ninstr"], 100.0 * u["vu0"] / u["ninstr"], u["conf"], u["ev"]))
        gen.append("\n### Game-code units (MWCC zones)\n")
        gen.append("avg = average function size in bytes; big = functions >= 0x1000 bytes; "
                   "fpu/vu0 = % of instructions that are COP1 / COP2 (VU0 macro).\n")
        gen.append("| range | name | funcs | bytes | avg | big | max | fpu% | vu0% | start conf |")
        gen.append("|---|---|---:|---:|---:|---:|---:|---:|---:|---|")
        for u in units:
            if u["compiler"] == "mwcc":
                gen.append("| %s-%s | %s | %d | 0x%X | %d | %d | 0x%X | %.1f | %.1f | %s |" % (
                    h(u["start"]), h(u["end"]), u["name"], u["n"], u["bytes"], u["bytes"] // u["n"],
                    u["big"], u["maxf"], 100.0 * u["fpu"] / u["ninstr"], 100.0 * u["vu0"] / u["ninstr"],
                    u["conf"]))
        # first-target candidates
        cand = []
        for u in units:
            if u["compiler"] != "mwcc" or u["n"] < 2:
                continue
            fp = (u["fpu"] + u["vu0"]) / u["ninstr"]
            if fp > 0.02 or u["bytes"] > 0x1800 or u["maxf"] > 0x600:
                continue
            ext_calls = sum(1 for k in range(u["first"], u["last"] + 1) for c in callees[k]
                            if funcs[c].unit != funcs[k].unit)
            score = (0 if u["file"] else 2) + (u["conf"] != "high") + (u["conf_end"] != "high") \
                + ext_calls / max(1, u["n"]) + u["bytes"] / 0x1000
            cand.append((score, u, ext_calls))
        cand.sort(key=lambda x: x[0])
        gen.append("\n### First-target candidates (computed: small, integer-only, few outside calls)\n")
        gen.append("| unit | range | funcs | bytes | outside calls | boundary conf (start/end) |")
        gen.append("|---|---|---:|---:|---:|---|")
        for score, u, ec in cand[:12]:
            gen.append("| %s | %s-%s | %d | 0x%X | %d | %s/%s |" % (u["name"], h(u["start"]), h(u["end"]),
                                                                u["n"], u["bytes"], ec, u["conf"], u["conf_end"]))
        block = "\n".join(gen)
        try:
            doc = open(a.doc, encoding="utf-8").read()
        except FileNotFoundError:
            doc = "# Segment map\n\n<!-- BEGIN GENERATED -->\n<!-- END GENERATED -->\n"
        b0, b1 = "<!-- BEGIN GENERATED -->", "<!-- END GENERATED -->"
        if b0 in doc and b1 in doc:
            doc = doc[:doc.index(b0) + len(b0)] + "\n" + block + "\n" + doc[doc.index(b1):]
        else:
            doc += "\n" + b0 + "\n" + block + "\n" + b1 + "\n"
        with open(a.doc, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(doc)
    text = "\n".join(rep)
    if a.report:
        with open(a.report, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text + "\n")
    print(text)


if __name__ == "__main__":
    main()
