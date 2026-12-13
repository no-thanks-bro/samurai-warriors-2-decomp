# Batch 208 (harness only, study): a reload the original keeps where MWCC forwards the value

## Summary

- Four parked functions MATCH in the harness, each as a fix file in `staging/fixes/`:
  tu_00327170 func_003271F0 (0x5E0, 90.2% -> MATCH), tu_001F6F20 func_001F8580 (0x2F0, 95.2% ->
  MATCH), tu_001B5390 func_001B6660 (0x1A4, 93.3% -> MATCH, found by the scan), tu_00329680
  func_00332030 (0x2E0, 95.7% -> MATCH, found by the scan).
- The matched func_001BB4A0 (tu_001B5390) has its plain spelling: the layout flag as a member of
  the unit's .bss struct, no `volatile` (fix file; the unit then has 35/35 with func_001B6660).
- Two rules, both checked in miniature and on real functions (sections 1 and 2):
  1. **A byte / halfword stored into a member of a bigger object is never forwarded.** MWCC
     forwards a stored `u8` / `u16` to a later read (`andi 0xFF` / `0xFFFF`) only when the object
     is exactly that size (a scalar, `x[1]`, a one-member struct). A member of a struct, an
     element of a longer array, an incomplete array or any pointer access is read again with
     `lbu` / `lhu`. Signed bytes / halves, words and floats are forwarded in every form.
  2. **A struct member's load and a pointer store are ordered; an incomplete array's are not.**
     Besides the known "a pointer store kills a struct member's load" (R2 of the reload model),
     the scheduler keeps a pointer store above a later load of a member of the same symbol the
     pointer points into (func_001B6660). And it lifts a load above a store to another member
     it can tell apart, so a load the original issues before a store is written after that
     store in the source (func_00332030).
- func_002374F0 and func_001E8BE0 (the other two named members): their reloads were already
  solved in batches 115 / 184; what is left is register colouring / address forming (unchanged).
- About 42 harness runs (the item said about 25: the extra ones are the whole-unit checks of the four
  fix units and the scan members) and 6 miniature compiles.

## 1. Rule 1: which stores MWCC forwards to a later read

Miniatures `scratch_reload2/m3.c`, `m4.c` (git-ignored; compiled with a copy of
`scratch_research1/mini.py`, which compiles each `//==` block of a file alone and greps the
disassembly). The form: `X = a + 1; g(X);` - does `g` get the stored value or a fresh load?

| object (byte stores) | result |
|---|---|
| `extern u8 N;` scalar | forwarded: `andi a0, v0, 0xFF` |
| `extern u8 N1[1];`, one-member struct `{u8 a;}` | forwarded |
| `(&N)[1]` (address arithmetic on the one-byte object) | forwarded |
| `extern u8 N2[2];` element 0 or 1 | **reload** `lbu` |
| incomplete `extern u8 NI[];` element 0 or 1 | **reload** |
| member of a 2-byte / 6-byte / 0x402-byte struct (offset 0 or not) | **reload** |
| `p[1]`, `p->b` (pointer) | **reload** |
| store of a constant, of a `u8` local, of a loaded byte into a member | **reload** |

| other widths | result |
|---|---|
| `u16` scalar | forwarded (`andi 0xFFFF`); `u16` member: **reload** `lhu` |
| `s8` / `s16` scalar AND member | forwarded with `dsll32 / dsra32` (24 or 16) |
| `int` scalar, `int` member of a 2-int struct (either member), float member | forwarded |

In a loop the scalar case is unsteady (`scratch_reload2/m1.c`): with `N = x + 1; for (i = 0; i <
N; i++) ...` (an unrolled loop) MWCC forwards at the first test and reloads at the remainder
guard; in func_003271F0 it is the other way round. The member forms (`SB.n` of a 6-byte struct,
`N6a[1]` of `u8 [6]`) reload at both places every time, as the original.

**Use**: when the original reads a byte / halfword again (`lbu` / `lhu`) right after storing it,
with nothing in between, and ours uses the stored value (`andi`), the object is a member of a
bigger object in the original: write the unit's .sbss / .bss bytes as one struct and use the
member. Two symbols (store through one label, read through another, e.g. `(&D_0039C7D0)[1] =
..` and a plain read) give the reload too (R1), but the struct is the honest form.

**func_003271F0** (tu_00327170): `D_0039C7D1 = PS.f589 + 1; for (i = 0; i < D_0039C7D1; i++)`
- the original reloads D_0039C7D1 for the remainder guard of the unrolled loop (`lbu a3`), ours
used the stored value (`addiu a3, v0, 1` ... `andi a3, a3, 0xFF`) and every register of the
unrolled body moved. With the six .sbss bytes D_0039C7D0..D5 as one struct `T327Sb` (gp-relative:
6 bytes) and `T327_SB.n`: MATCH. A second miss was hidden behind a MATCH*: the back test is
`pad_rep() & 0x10` (the original's `lhu` reads D_0043FA4E), not `pad_trig()`.

| form of D_0039C7D1 (store / read) | score |
|---|---|
| scalar / scalar (parked) | 90.2% |
| member of the 6-byte struct / member | MATCH (with pad_rep) |
| `u8 [6]` element 1 / element 1 | 0 bad (a run before the pad_rep fix: MATCH* from it) |
| scalar / member, member / scalar (two symbols) | 0 bad (the same run) |
| `(&D_0039C7D0)[1]` / same | 90.2% (forwarded: address arithmetic on a one-byte object) |
| `(&D_0039C7D0)[1]` / scalar, scalar / `(&D_0039C7D0)[1]` | MATCH (two symbols) |

The whole unit with the struct and every use renamed: 14/14, data OK; the parked
func_00327EA0 (98.4%) and func_003283A0 (93.3%) keep their scores.

## 2. Rule 2: struct member loads, pointer stores and the scheduler

**func_001BB4A0** (tu_001B5390, matched in batch 193 with `*(volatile u8 *)D_004E5BD8` for the
second read of the layout flag after the q1 packet stores). The flag (0x4E5BD8) lies in the
unit's .bss row right after the window block D_004E3090 (0x4E3090-0x4E5BCC), the fade
D_004E5BCC and the option list D_004E5BD0, up to 0x4E5BE0. As a member of that block (T1B5Work
completed to 0x2B50: `fade[4]`, `msg[8]`, `flag`, `pad[7]`) both reads `W.flag` give the
original: the pointer stores kill the member's load (R2), the incomplete array never is killed.

| second read (first read the same form unless said) | score |
|---|---|
| `*(volatile u8 *)D_004E5BD8` (first `D_004E5BD8[0]`) | MATCH (as committed) |
| `D_004E5BD8[0]` both | 71.7% |
| cast view `((T1B5All *)&D_004E3090)->flag` both | 71.7% (the address goes into a register) |
| member of a struct global, both reads | MATCH |

**func_001B6660** (tu_001B5390, parked 93.3%, found by the scan - its header named the same
flag): slot 3's `e->time = 0` (e = &W.e[i]) is a store the original keeps right after the jal,
with `beq a0, v1; nop` on the flag test; ours moved the store into that delay slot. With
`W.flag` MWCC cannot move the store below the flag's load: MATCH. With the flag as a member of a
*stand-in* struct under another symbol it is still 93.3% - the scheduler knows e points into
D_004E3090, so only a flag inside that same symbol may alias the store. (The CSE kill of rule R2
does not look at the symbol: the stand-in gives func_001BB4A0's reload too.)

**func_00332030** (tu_00329680, parked 95.7%, found by the scan; its header asked for "the event
bytes D_005BE120.. as one struct"): at the end the original reads D_005BE122 again for the
return value after the two `f1D4` pointer stores. With tu_0027C110's event bytes
0x5BE120-0x5BE140 as one struct `T329Ev` at D_005BE120 (lui-addressed, 0x20 bytes) and every
event byte of the function a member: the reload comes (98.9%), but the load sinks below the
`step = 0` store (two members MWCC tells apart). Written `T329_EV.step = 0; r = T329_EV.next;`
(the store first in the source) MWCC lifts the load above it: MATCH. This is batch 200's Rule 2
the other way round: to keep a load below a store read it through the stored-to block; to get a
load above a store to a known-different member, write the store first.

| tail of func_00332030 | score |
|---|---|
| incomplete arrays (parked) | 95.7% |
| members, `r = next; step = 0; next = 13;` | 98.9% (load after the store) |
| the same with `*(volatile u8 *)&step = 0`, or `u8 r = 0;` (two definitions) | 98.9% |
| members, `next = 13; step = 0;` order | 98.4% |
| members, `step = 0; r = next; next = 13;` | **MATCH** (also with the step store as `D_005BE130[0]`) |

## 3. A field read afresh for every use: a volatile parameter

**func_001F8580** (tu_001F6F20, parked 95.2%): the original loads p->x and p->z for each use -
the two tests, the two conversions, the later z tests and the copies at the end - with no store
or call between the first two reads of x. Every plain spelling keeps x (miniature
`scratch_reload2/m5.c` / `m6.c`: the test in place, through an inline returning int / enum /
from an if, through a by-value inline, goto, nested ifs, an f32 array view `((f32 *)p)[0]`, a
pointer copy, `0.0f < p->x`). An `s32` view `*(s32 *)&p->x > 0` does reload (an int load does not
merge with a float load) but tests with `blez`, not `c.le.s`. What matches:

| form | score |
|---|---|
| test inline (parked) | 95.2% |
| `volatile T1F6XZ *p` parameter, the test in place | **MATCH** |
| both test reads `*(volatile f32 *)&p->..`, test in place | MATCH |
| only the x read volatile, in place | 90.8% |
| volatile reads inside the test inline, or a `volatile T1F6XZ *` inline parameter | 91.8% |

The fix file uses the parameter form (one qualifier, the body plain). This is the R5 recipe
("make the first read volatile") for a whole object; no non-volatile spelling exists in the
forms above.

## 4. The other named members

- **func_002374F0** (tu_00236970, 96.9%): the k reload is solved since batch 115 (`volatile int
  k[2]`). One volatile read in the first loop's else arm (`*(volatile int *)&k[0]`, k plain) or
  in the table index gives the same 96.9%; `int *kp = &k[0]` for the table index and a plain k
  give 92.5%. The 12 bad are only the s0 / s1 swap of dir / goal (colouring), unchanged.
- **func_001E8BE0** (tu_001E2F60, 93.9%): the side index reload is solved since batch 184 (the
  direct `E2_EVD`); the 27 bad are the first loop's record address (`subu t0` / `lui a2` early)
  and the last loop's s-registers, unchanged (one run to look).

## 5. Scan (parked headers with "reload", "re-read", "again", "forward", "after the store")

| function | score | result |
|---|---|---|
| tu_001B5390 func_001B6660 | 93.3% | **MATCH** (rule 2, the layout flag as `W.flag`) |
| tu_00329680 func_00332030 | 95.7% | **MATCH** (R2 + the store written first) |
| SceneCharaSel func_002AD970 | 99.4% | not tried: D_0039C710 (a gp byte) loaded after `beq; nop` in the original - a placement / numbering question, not a reload |
| tu_0021DBE0 func_0021DBE0 | 97.6% | not tried; lead: its missing `dsll32 / dsra32 16` of the CSE'd `*pu` at `found:` is the sign extension MWCC adds when it forwards an `s16` store (rule 1 table) - look for the store of `*pu` the original forwards |
| tu_001BF8E0 func_001C2770, tu_0023C8C0 func_0023FD00, StatePreBattle func_00233120, tu_001A1EB0 func_001A7580, MovieTelop func_001F1960, tu_00236970 func_00238780 | 99.1-66.7% | their reloads are already reproduced; the residuals are colouring / strength reduction |
| SceneCharaSel func_002AABA0 | 97.7% | not tried: the original recomputes `&D_00388EC0[k]` (address CSE, not a memory reload) |
| StatePostBattle func_0022DAF0 | 74.4% | not tried: 51 instructions missing (structure first) |

## 6. Fix files and the order to apply them (batch 207)

One build per unit; each file's header has "Checked" and "Apply".

1. `staging/fixes/tu_00329680__func_00332030.c` - the head (typedef T329Ev, `extern T329Ev
   D_005BE120;`, `#define T329_EV`) with the unit's types, the function for the INCLUDE_ASM
   line. Checked in the live unit: MATCH; in a copy with the fix applied: 28/28, data OK.
2. `staging/fixes/tu_001F6F20__func_001F8580.c` - the function only (`volatile T1F6XZ *p`).
   Live: MATCH; copy: 45/45, data OK.
3. `staging/fixes/tu_001B5390__func_001BB4A0.c` and `..._func_001B6660.c` - first complete
   T1B5Work (Apply (a), shared), then both functions with `W.flag`. Checked against a copy of the
   live unit with (a) only: both MATCH; with both applied: 35/35. Before (a) they do not compile
   against src/ (W has no `flag`). If the build disagrees on 0x1BB4A0, keep the committed
   volatile version.
4. `staging/fixes/tu_00327170__func_003271F0.c` - Apply (a) + (b): the six .sbss externs become
   the struct T327Sb over D_0039C7D0, every code use renamed in the unit AND in
   `nonmatching/tu_00327170/func_00327EA0.c` / `func_003283A0.c` (else they stop compiling);
   then the function (`--func-only`: the file's head is a stand-in). Live check with the
   stand-in: MATCH; a copy of the live unit with (a) + (b) + the function: 14/14, data OK.
   The rename was done with a small script, `scratch_reload2/apply_327sb.py IN OUT [--parked]`
   (git-ignored): it puts the struct in place of the six extern lines and renames
   `D_0039C7D0..5` to `T327_SB.phase / n / cur / next / hold / step` outside comments.

Commands (all from the repo root; "copy" = a scratch copy of `src/<Unit>.c`):

```
tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants staging/fixes/tu_00327170__func_003271F0.c  -> fix MATCH 0 bad comp 376 (warning: stand-in D_0039C7D0x)
tools/dk.sh python3 tools/mwcc_try.py src/tu_001F6F20.c --variants staging/fixes/tu_001F6F20__func_001F8580.c  -> fix MATCH 0 bad comp 185
tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants staging/fixes/tu_00329680__func_00332030.c  -> fix MATCH 0 bad comp 184
tools/dk.sh python3 tools/mwcc_try.py <copy with T1B5Work completed> --variants staging/fixes/tu_001B5390__func_001BB4A0.c  -> fix MATCH 0 bad comp 445
tools/dk.sh python3 tools/mwcc_try.py <copy with T1B5Work completed> --variants staging/fixes/tu_001B5390__func_001B6660.c  -> fix MATCH 0 bad comp 105
tools/dk.sh python3 tools/mwcc_try.py <copy, fix applied> --data   -> tu_00327170 14/14, tu_001B5390 35/35, tu_00329680 28/28, tu_001F6F20 45/45; data OK
```

## For the next review

- Guide §6 "Re-reads" should get the two rules (batch 207 copies them, the study agent may not
  edit the guide). Proposed text:
  - *A stored byte / halfword is forwarded only from a whole object* (batch 208): `x = v; ..x..`
    uses the stored value (`andi 0xFF` / `0xFFFF`) when x is a `u8` / `u16` scalar, `x[1]` or a
    one-member struct; a member of a bigger struct, an element of a longer or incomplete array,
    or any pointer access is read again (`lbu` / `lhu`). Signed bytes / halves, words and
    floats are forwarded in every form (`dsll32 / dsra32` for s8 / s16). So an `lbu` of a
    just-stored .sbss / .bss byte = the byte is a member of its unit's block (tu_00327170's
    six .sbss bytes as one struct; func_003271F0).
  - *Pointer stores and member loads keep their order*: the scheduler keeps a store through a
    pointer above a later load of a member of the symbol the pointer points into
    (func_001B6660: `e = &W.e[i]; e->time = 0; if (W.flag ..)` - with the flag as the incomplete
    array `D_004E5BD8[]` the store moves into the branch's delay slot). And it lifts a load
    above a store to another member it can tell apart: a load the original issues before such
    a store is written after it (func_00332030: `step = 0; r = next;`).
  - *Every read of an object fresh, nothing in between*: a `volatile T *p` parameter
    (func_001F8580); no plain spelling found.
- The unit-.bss-as-one-struct rule (batches 72 / 74) now has three more cases (tu_00327170's
  .sbss, tu_001B5390's .bss tail, tu_0027C110's event bytes seen from tu_00329680). Other units
  whose parked functions miss a reload or a store / load order around their own .bss bytes
  declared as separate `u8 X[]` are worth one run with the struct form.
- tu_00327170's parked func_003271F0 had a wrong pad helper hidden behind MATCH*: a MATCH* or
  "inconsistent:" on a parked function is worth one look at the symbol's offsets.
- tu_00329680 reads tu_0027C110's event bytes: when tu_0027C110 gets C functions that touch
  them, the same struct (T329Ev, or a shared header type) belongs there.
