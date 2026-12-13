# Batch 216 (harness only, study): single instructions one slot off, every register exact

## Summary

- Three functions of tu_002C2160 MATCH in the harness, each as a fix file in `staging/fixes/`:
  func_002C69E0 (0x8B0, parked 98.7% -> MATCH), func_002C7350 (0x800, parked 99.0% -> MATCH)
  and the asm func_002C5FC0 (0x8E0, written from scratch -> MATCH; it has the same icon loops
  and number arms).
- Two forms close the shared residuals (sections 1 and 2):
  1. **A `.rodata` position table declared `const` lets its address go before the stack
     argument store.** In the number calls `func_00314810(v, 0, T[k][0], T[k][1], 0, 0x10,
     0x10, 0x80, 0)` (ninth argument = `sd zero, 0(sp)`) the original issues `lui %hi(T + 8k)`
     before the `sd` when v is a pointer load (`d->f50`); with a non-const `extern int T[][2]`
     ours does the `sd` first. `extern const int T[][2];` gives the original order. Arms whose
     v is a global (`W.cnt.f0`) keep the `sd` first in both. The same family as the guide's
     "A `const` table extern decides which filler the scheduler takes" (func_00315170).
  2. **A pin, no plain spelling found: the image id read volatile in the argument list.** In
     the icon loops `func_002C2F70(b, ID[i], X[i][0] - 2, X[i][1] - 2, 0, 0, 0x80)` the
     original sets `addiu t2, zero, 0x80` before `addiu a2, x, -2`. Only a volatile read of the
     id inside the call's argument list gives that order with every register exact.
- Leads, not fixes (the parked files belong to the real build): func_002C44C0 / func_002C4840
  gain 94.6% -> 97.3% with `extern const T2C2Pos D_0038E800[8];` (rule 1; the unit stays
  48/48, data OK). func_00346AF0: a 24-version sweep found nothing better than the parked
  99.6%. Scan member func_00199120: three volatile / two-definition forms, no gain.
- About 32 harness runs (the item said about 25; the extra ones are the asm function and the
  whole-unit checks) and miniatures m1 - m13 in `scratch_sched2/` (git-ignored).

## 1. Rule 1: a const table and the stack argument store

func_002C7350 parked: 99.0% (10 bad). Six of them were three else arms of the number block:

```
orig: lui  v1, %hi(D_0038E670 + 8k)      ours: sd   zero, 0(sp)
      sd   zero, 0(sp)                         lui  v1, %hi(D_0038E670 + 8k)
```

| form | func_002C7350 | func_002C69E0 |
|---|---|---|
| parked (all tables `extern int`) | 99.0% | 98.7% |
| the number position table `extern const int T[][2];` (D_0038E670 / D_0038E630) | 99.6% (only the icon loops left) | 99.5% |
| every table of the function const | 99.6% (no further change) | - |

- Where v is `d->f50` (a load through the record pointer) the const table's `lui` goes first;
  where v is the global `W.cnt.f0` the `sd` stays first (as the original); an arm whose v is a
  register copy puts the `sd` in the jal's delay slot (both forms).
- func_002C44C0 / func_002C4840 (the bar pages, parked 94.6%): `extern const T2C2Pos
  D_0038E800[8];` (the .rodata icon positions) removes their call argument set-up residual:
  97.3% each; the whole unit with that line: 48/48, data OK. Left: the prologue's `daddu t1,
  zero, zero` after `sq s4`, and the template copy's word-3 load / `addiu v1, sp, 0xA0` one
  slot off. Tried without gain: the index set first / after / at its declaration, the block
  pointer after, the index at the top (best 97.3%). Declaring the .data template D_0036D070
  (and D_0036D0A0) const as well turns the copy into `lq / sq` (86.9%): keep .data templates
  non-const.

## 2. Rule 2 (pin): the image id read volatile in the argument list

The two icon loops of func_002C69E0 / func_002C7350 / func_002C5FC0:

```
orig: addiu t2, zero, 0x80      ours: addiu a2, v1, -2
      addiu a2, v1, -2                addiu t2, zero, 0x80
```

| spelling (loop body) | result |
|---|---|
| `func_002C2F70(b, *(volatile int *)&D_0038E7D0[i], X[i][0] - 2, X[i][1] - 2, 0, 0, 0x80)` | MATCH |
| offset loop: `((volatile int *)D_0038E7D0)[i + 2]`, `*(volatile int *)(&D_0038E7D0[2] + i)`, `*((volatile int *)D_0038E7D0 + i + 2)`, `*(volatile int *)&(D_0038E7D0 + 2)[i]` | MATCH |
| offset loop: `*(volatile int *)&D_0038E7D0[i + 2]` | loses the strength reduction (sll / addu each pass), 99.8% |
| offset loop: `((volatile int *)&D_0038E7D0[2])[i]` | 99.8% |
| `m = *(volatile int *)&D[i]` inside the argument; `volatile int *vp = D; vp[i]`; pointer IVs with a volatile `*q` | exact loop (miniature) |
| the volatile read as a statement before the call (also through an inline or a comma expression) | t2 / a2 right, but the two pointer IVs (s3 / s4) swap |
| `y` volatile instead | x / y swap; `x` volatile: no change |

Ruled out in miniatures (no change in the t2 / a2 pair): the callee prototype with `u8` /
`int` last parameter, static / extern / defined after; inlines with the `- 2` inside or the
`0x80` as a parameter; a `u8` local for 0x80; `-2 + x`, `x + -2`, `x - o`; an `{x, y}` struct
table or a row pointer; one- and two-definition x / y locals; `a = 0; a = 0x80`; do-while;
short casts (other code); 128 / -0x80 / 0x180 / `'\x80'` / `z | 0x80` / `z + 0x80`; a u32 or
`k++` index; sized externs; `int *ip`; `m = D[i]` in the argument without volatile; pointer IVs
with post-increments; the tables const (no effect on this pair). The mechanism is not
established: the short parameter-based miniatures did not reproduce the original order.

## 3. Members

| member | before | after | note |
|---|---|---|---|
| tu_002C2160 func_002C69E0 | 98.7% | **MATCH** | rules 1 + 2; fix file |
| tu_002C2160 func_002C7350 | 99.0% | **MATCH** | rules 1 + 2; fix file |
| tu_002C2160 func_002C5FC0 (asm) | asm | **MATCH** | written from scratch (not from 69E0's file: different content), with rules 1 + 2 from the start (the plain forms not tried); `min(n, 999)` as `n < 999 ? n : 999` (`n >= 999 ? 999 : n`: 99.3%, branch shape); fix file |
| tu_002C2160 func_002C44C0 / 0x2C4840 | 94.6% | 97.3% (lead) | rule 1 on D_0038E800 (section 1) |
| tu_002C2160 func_002CBBD0 | 94.9% | not tried | budget |
| tu_001FEBA0 func_00202CA0 | 58.1% | not tried | budget |
| tu_002C2160 func_002C7B50 | 97.3% | baseline only | extra padding nops / delay-slot fill: another class |
| tu_001BF8E0 func_001C2770 | 99.1% | baseline only | branch shape: another class |
| tu_0033BE60 func_0033C5A0 / 0x33C8C0 | 98.5% | baseline only | `sll v1, v0, 1; addu a0, v1, v0` (ours `sll a0 ..; addu a0, a0, v0`) and the `%lo(D_005BE140)` placement: address forming / colouring, not one slot |
| tu_00346AD0 func_00346ED0 | 98.8% in the harness (header 98.0%) | baseline only | delay slot / nop placement: another class |
| tu_00346AD0 func_00346AF0 | 99.6% | 99.6% | `daddu t7, zero, zero` (i = 0) one slot before `daddu t6, a0, zero` (e = p). Sweep: 6 declaration orders of i / e / j x the init order of both loops (24 versions): the parked form stays best; `e = p, i = 0` in the first loop: 96.8% (the second loop's e / i swap) |

## 4. Fix files, order, checks

1. `staging/fixes/tu_002C2160__func_002C69E0.c` - apply FIRST.
2. `staging/fixes/tu_002C2160__func_002C7350.c` - its head declares only what the first one
   does not (T2C2Def, the shared externs and callee prototypes come from the first).
3. `staging/fixes/tu_002C2160__func_002C5FC0.c` - self-contained head (local record view
   T2C2E5), any order.

After applying: the C jump tables jtbl_0038E930 (func_002C5FC0) and jtbl_0038E950
(func_002C69E0) lie past the unit's .rodata range 0x38E860-0x38E900 - re-run
`tools/rodata_range.py` and widen the `config/units.csv` column (guide section 5; jtbl_0038E900
of the asm func_002C5390 inside the range is fine; D_0038E978 / D_0038E980 stay externs).

Commands (from the repo root; "copy" = a scratch copy of `src/tu_002C2160.c` as on 2026-12-13):

```
tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants staging/fixes/tu_002C2160__func_002C69E0.c  -> fix MATCH 0 bad comp 556
tools/dk.sh python3 tools/mwcc_try.py <copy, 69E0 applied> --variants staging/fixes/tu_002C2160__func_002C7350.c  -> fix MATCH 0 bad comp 512
tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants staging/fixes/tu_002C2160__func_002C5FC0.c  -> fix MATCH 0 bad comp 565
tools/dk.sh python3 tools/mwcc_try.py <copy, all three applied> --data  -> 51/51 match, every data item OK (0x38E930, 0x38E950 included)
```

## 5. Scan step

`grep -il "scheduling only\|one slot\|delay slot\|scheduling" nonmatching/*/*.c`, the ones
near a match:

| function | score | residual (from its header) | tried |
|---|---|---|---|
| tu_00197AB0 func_00199120 | 98.5% | stage `D_004E2DF0` loaded after `D_004E2DC4` (orig: two `lui`, stage first) | the stage read volatile in the switch / in a local after `c` / before `c` (96.3%), a two-definition local: no gain (2 runs) |
| tu_001E2F60 func_001E39D0 | 99.1% | call argument order a1 before a2 (`addiu a2, s0, 0xE0`) | no; the same family as rule 2 (an argument's set-up order), worth one run with a volatile / reordered argument |
| tu_0023C8C0 func_0023FD00 | 99.0% | `lui %hi(D_0059AA72)` before a constant | no; D_0059AA72 (`u8 []` at 0x59AA72) is not .rodata, so rule 1 does not apply |
| tu_00300360 func_00309C20 | 99.0% | `bne` operand order | no (another class) |
| StgAmbient func_0021F9B0 | 99.6% | scheduling | no |
| StateTreasures func_001EED10 | 99.5% | index chain order | no |
| Field func_0018D8E0 | 99.3% | colouring + a `dsra32` delay slot | no |
| sc_ctrl func_00182810 | 98.1% | load order | no |
| tu_00151020 func_0015EB70, tu_00197AB0 func_00197C10, tu_00332E20 func_003379F0 / 0x3376F0, cmnparts func_001AFF60 | 97.5 - 97.9% | delay-slot fill | no (another class) |

## For the next review

- Guide section 6 ("Re-reads" / scheduling) should get the two forms (batch 215 copies them).
  Proposed text:
  - *A .rodata table read as an argument: declare it `const`* (batch 216): in a call with a
    stack argument (`sd zero, 0(sp)` for the ninth word) whose x / y come from a .rodata
    table, the original issues the table's `lui` before the `sd` when the first argument is a
    pointer load; `extern int T[][2]` puts the `sd` first, `extern const int T[][2]` gives the
    original (func_002C69E0 / 0x2C7350 / 0x2C5FC0; func_002C44C0 / 0x2C4840 94.6% -> 97.3%).
    A .data template copied as a whole stays non-const (const makes the copy `lq / sq`).
  - *An argument read volatile, a pin* (batch 216): in `f(b, ID[i], X[i][0] - 2, X[i][1] -
    2, 0, 0, 0x80)` the original sets the last register argument (t2 = 0x80) before `a2 = x -
    2`; only `*(volatile int *)&ID[i]` inside the argument list gives it with every register
    exact (offset index: `((volatile int *)ID)[i + 2]`, not `&ID[i + 2]`, which loses the
    strength reduction). As a statement before the call it swaps the loop's pointer IVs. No
    plain spelling found (list in section 2).
- func_002C44C0 / func_002C4840: when batch 215 touches tu_002C2160, the line `extern const
  T2C2Pos D_0038E800[8];` in the unit lifts both parked files to 97.3% (re-park with it).
- The other tu_002C2160 position tables (D_0038E650, D_0038E6A0, D_0038E6D0, D_0038E6F0,
  D_0038E7D0, D_0038E610, D_0038E690, D_0038E6E0) are .rodata too; const on them changed
  nothing here, but it is plausible for the unit's remaining asm callers of func_00314810.
