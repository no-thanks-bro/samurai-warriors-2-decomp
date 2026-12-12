# Batch 187 (real build): promote the hit-system rows, tu_003498E0 and tu_0033BAB0

## Summary

- **Step 1: three units promoted from batch 186's staging files** (+15 functions, 0x18E0 bytes):
  - **tu_00341060** (9 of 9 C, 0x341060-0x342260): the file map's four rows tu_00341060,
    tu_003412E0, tu_00341980 and tu_00341D40 joined into one unit as the main session decided.
    The row change was made alone first (`config/file_map.csv` text rows joined, the two
    `.rodata` rows joined to 0x399550-0x3995F0, the `.bss` row `unknown_005F2C50` renamed
    tu_00341060, `config/functions.csv` tu_name of the eight functions set): configure + ninja
    gave sha1 OK and the same 49.468% / 3252 functions. Then the C: OK at the first build.
  - **tu_0033BAB0** (5 of 5 C, 0x33BAB0-0x33BE60): the file map's row as it is.
  - **tu_003498E0** (1 of 3 C, 0x3498E0-0x34A6A0): func_00349C10 (97.4%) and func_0034A040
    (98.3%) stay `INCLUDE_ASM`; their parked files moved to `nonmatching/tu_003498E0/`.
  - Linkage: 8 functions static (`tools/static_scan.py` / `tools/make_static.py`): tu_0033BAB0's
    func_0033BAB0 / BB40 / BC40 / BCA0, tu_00341060's func_003412E0 / 341460 / 341D40 / 341F40.
    Every unit still matches, all 170 parked files unchanged.
  - Headers: `include/types.h` declares `int func_00341AD0(SecHit *)` beside func_00342130 /
    func_00341980 (SecretsScene.c and the unit dropped their local copies); `include/vu0.h` took
    the unit's three local VU0 helpers as `vu0MinMaxVector`, `vu0GrowRectXZ`, `vu0FTOI0Vector`.
  - **49.755% (3267 functions, 109 C units)**, sha1 OK (commit 1 of the batch).
- **Step 2: the two parked rope functions**, one declaration-permutation run each (the queue's
  limit): func_00349C10 97.4% (all 24 orders of cam / t / i / j; the tag inline with the SPR
  macro in every expression instead of its local q: 91.8%) and func_0034A040 98.3% (all 120
  orders of t / s / ds / s2 / s3: 98.3% or 96.6%). No change; the parked headers say so.
- **Step 3 (item 185's leftovers)**:
  - the cheap forms on parked files: tu_001A1EB0 func_001A6FD0 got the `[(u32)i]` form on batch
    165's 1-byte struct copy (1 run, 6 versions: 59-75%, worse; the siblings 0x1A72A0 / 0x1A7580
    not run - same loop). The scratchpad-macro form was tried on func_00349C10 (above). No other
    parked file fits the three forms (checked: StateBattle func_001D9530, cmnparts
    func_001AF1F0, tu_00204B00 func_00205150, Stage func_00194F50, MiniMap func_0021CC70 - their
    misses are not a kept Chara-word address / a scratchpad pointer local / a strength-reduced
    index of this kind, or the form was tried before).
  - **tu_00167600 func_00169C30 (0x570) MATCH** in 3 runs (template from the m2c draft, 12 /
    12 / 24 versions): 88.7% -> 98.9% with the if chain and int bytes, MATCH with the delay-slot
    order of the two byte loads. Global (MotionManager.c calls it).
  - **tu_00167600 func_00168AD0 (0x7E0) parked at 84.8%** after 7 runs
    (`nonmatching/tu_00167600/func_00168AD0.c`, 71.6% at the first compile). Left: the registers
    of o / i / the slot IV (looks like the open class "loop counter against a compiler-made
    pointer IV": 24 declaration orders give the same), a byte range test's re-mask, the FPU
    clamp's compare form, one `andi`, one padding nop.
  - func_00167AD0 (0x1000) not started (budget).
- **End: 49.818% (3268 functions, 109 C units)**, sha1 OK.

## Step 1: the promotion

| unit | rows (text) | C | static | data |
| --- | --- | --- | --- | --- |
| tu_0033BAB0 | `tu_0033BAB0,c,0x33BAB0-0x33BE60,,,` (between tu_00332E20 and tu_0033BE60) | 5 / 5 | 4 | none |
| tu_00341060 | `tu_00341060,c,0x341060-0x342260,,,` (between tu_0033F050 and tu_00342260) | 9 / 9 | 4 | none from C (`.rodata` 0x399550-0x3995F0 and `.bss` 0x5F2C50-0x5F3150 stay externs) |
| tu_003498E0 | `tu_003498E0,c,0x3498E0-0x34A6A0,,,` (after tu_00348540) | 1 / 3 | 0 | none from C (`.rodata` 0x3996B0-0x399714 belongs to the two parked functions) |

- Order of the work: row change alone (sha1 OK, same progress number) -> `units.csv` rows ->
  configure -> `tools/promote.py` for each unit -> parked files moved (`git mv`) and their
  "Re-run" lines pointed at `nonmatching/` -> `mwcc_try.py --data` (5/5, 9/9, 1/1) -> ninja OK
  (49.755%) -> static scan -> header moves (`harness_all.py`: 109 units clean; `check_parked.sh`:
  170 OK, scores unchanged) -> staging files deleted.
- Prototype differences of the notes, decided:
  - `func_00341AD0(SecHit *)`: SecretsScene.c and the unit used the same type -> one declaration
    in types.h (the block that already had func_00342130 / func_00341980; its comment no longer
    says "owner still asm").
  - `func_00341060` (SecretsScene.c `float (void *)`, here `f32 (QVec *)`) and `func_00341520`
    (SecretsScene.c `HitObj *`, here `T341Pt *`, the same 0x40 record): **kept local**. A shared
    declaration needs a shared record type (SecretsScene.c's `HitObj` is a local type with
    `Vec4s` members; tu_00211C00.c, ItemModel.c, tu_00161620.c, tu_001E2F60.c have their own
    views of the same probe). Not worth a header now; same code either way.
  - Stage.c's `func_00194910` (int there, `T341Tex *` here) and StgTexture.c's
    `func_001FCB00(ObjNode *)` (`void *` here): kept local, as the notes advised.
  - tu_001E2F60.c's `func_003498E0(E2Obj *)` / `func_00349C10(E2Obj *)`: kept (E2Obj vs
    T349Obj; E2Obj would need the QVec f00 and u8 f2C members); only the comments now name the
    owner.
  - tu_0020ABD0.c's `func_0033BDC0(T20AE *)`: kept (T20AE vs T33BE, the same 0xC0 entry).

## New idioms (batch 186's, copied into guide §6 "tu_00341060 / tu_0033BAB0 / tu_003498E0 promoted")

See `docs/notes/batch186.md` "New idioms"; all of them except the per-function declaration-order
notes are in the guide now, plus the three new vu0.h helpers.

## Steps 2 and 3: per function

| function | unit | size | runs | result / what made it match |
| --- | --- | --- | --- | --- |
| func_00349C10 | tu_003498E0 | 0x430 | 1 (48 versions) | parked 97.4% (unchanged): local declaration order and the SPR-macro tag inline do not move the t0 / a2 swap |
| func_0034A040 | tu_003498E0 | 0x660 | 1 (120 versions) | parked 98.3% (unchanged): the s / ds swap does not follow declaration order |
| func_001A6FD0 | tu_001A1EB0 | 0x2D0 | 1 (6 versions) | parked 97.8% (unchanged): `[(u32)i]` on the 1-byte struct copy 59-60%, on the plain copy 75.3% |
| func_00169C30 | tu_00167600 | 0x570 | 3 (12 + 12 + 24 versions) | **MATCH**: the tests of func_00152DA0's result as an if chain (`t == 1` ... `t == 4`; a switch is a beq tree); the f157 / f194 test an int flag `(il = o->f157 != 0 \|\| CH_F194(o) != 0)`; the bytes for func_001D37B0's stack arguments int locals, read `x = p->f17E; y = p->f17F;` in both arms; func_001694F0 (static, above) keeps a3 / t0 alive across its call |
| func_00168AD0 | tu_00167600 | 0x7E0 | 7 (48 + 24 + 24 + 12 + 8 + 4 + 96 versions) | parked 84.8% (77 bad), see its header |

Prototypes the unit now declares for func_00169C30 (in its list of other units' functions):
tu_00151020.c's func_00152DA0 / func_00152080 / func_00153420 / func_001536D0 / func_00152AA0 /
func_00153650 / func_00153770 with `T167Mot *` for their `Atk *`, tu_001D5740.c's
func_001D7820, the asm func_00152B30 (5 arguments: the 5th an `int *`), func_001D34B0 (returns
an int the caller narrows to s16), func_0016BD30, func_001D37B0 (10 arguments, an int result -
tu_00151020.c declares it `void`), func_00154380 (7 arguments). MotionManager.c keeps its own
`void func_00169C30(Chara *, Chara *, int, Vec *, s16 *, int)` (the definition returns int).

## New idioms (in guide §6, "tu_00167600 func_00169C30 matched, func_00168AD0 parked")

1. A `bne` chain on a call result is an if chain on a local; a four-case `switch` gives a `beq`
   tree from the highest case.
2. `sltu v1, zero, x; bnez; ...; sltu v1, zero, y; beqz v1` = an `||` kept as an **int** flag.
3. Bytes passed as stack arguments are int locals; the delay-slot fill follows their load order.
4. An extern the original reaches with `lui / lw %lo` (ours gp-relative): an incomplete array.
5. An empty `bltz x, next` = a dead float conversion of an unsigned byte local (converted again
   at its real use).
6. GIF words with `*g++` across an if / else: `g + k` formed in both arms, as the original.
7. A Chara-relative array in a loop whose IV is the Chara pointer: a whole-object view with the
   array as a member, written at each use.
8. Open: a byte range test re-masked (`andi; sltiu; xori`) after an earlier `slti` on the byte.

## What remains

- tu_00167600: 28 of 30 C; func_00168AD0 parked 84.8% (its header lists five residuals),
  func_00167AD0 (0x1000) not started - the unit's types and helpers are in place, and
  func_00168AD0's head (T167Slot / T167ChW, the extern arrays, the GS packet macros) is a
  start for any packet code in it.
- tu_003498E0: func_00349C10 (97.4%) and func_0034A040 (98.3%) - no lead from declaration
  order; the next idea would have to be a different expression shape.
- tu_00341060 and tu_0033BAB0: complete.

## For the next review

- The hit-system boundary is done as decided: one unit tu_00341060 for 0x341060-0x342260 (row
  change alone first: sha1 OK, same progress number), `.rodata` 0x399550-0x3995F0 and `.bss`
  0x5F2C50-0x5F3150 owned by it in the file map (still externs in C).
- func_00168AD0's main residual is the register numbering of o / counter / slot IV with every
  declaration order equal - the guide's open class (a loop counter against a compiler-made
  pointer IV). Worth a study only together with other members of that class.
- No tool problems. Two commits for this batch (step 1, then steps 2-3).
