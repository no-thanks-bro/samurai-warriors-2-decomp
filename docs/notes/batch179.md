# Batch 179 (real build): tu_00346AD0 and tu_00348540 promoted

## Summary

- Step 1: `staging/tu_00346AD0.c` and `staging/tu_00348540.c` (batch 178) promoted as two new C
  units - tu_00346AD0 10 of 13 C, tu_00348540 9 of 11 C (+19 functions, 0x1688 bytes); the
  file map's `.sbss` row of tu_00348540 corrected first (alone, sha1 OK); func_003433F0 returns
  `f32`; two new headers; 8 same-unit callees static; static_scan.py ignores comments.
- Step 2: func_00347600 (0x530) and func_00348A30 (0x540) match; func_00346ED0 (0x570) parked
  98.8% (delay slots only).
- Step 3: 299 static callees in 49 units from the fixed scan (func_001DF190 matches by it);
  func_00161920 (0x600, with a pragma), func_00148F30 (0x650), func_001E9420 (0x660) match.
- Batch total: +25 C functions (19 promoted, 6 new matches), 1 parked file added and 1 removed; progress
  46.932% -> 47.547%.

## Step 1: the promotion

- `config/file_map.csv` first, alone (the main session's decision): `0x39C820-0x39C844 .sbss
  tu_00348540` became `0x39C820-0x39C840`, plus a new row `0x39C840-0x39C844 .sbss tu_0034B300`
  (D_0039C840: tu_0034B300 and StatePreBattle.c use it). configure + `ninja`: sha1 OK, progress
  unchanged at 46.932%.
- `config/units.csv` after tu_00343F40: `tu_00346AD0,c,0x346AD0-0x348540,,,` and
  `tu_00348540,c,0x348540-0x3498E0,,,` (no data columns; batch 178: no `.rodata`, all data
  extern). configure, `tools/promote.py` for each (13 functions: 10 C, 3 INCLUDE_ASM, parked
  func_00346AF0; 11 functions: 9 C, 2 INCLUDE_ASM, parked func_00348540).
- Parked files moved with `git mv` to `nonmatching/tu_00346AD0/func_00346AF0.c` and
  `nonmatching/tu_00348540/func_00348540.c`, their check line pointing at `src/`;
  `tools/check_parked.sh`: 99.6% / 93.4%, as their headers say.
- `mwcc_try.py --data` 10/10 and 9/9 MATCH; `ninja` sha1 OK at the first build: 47.194%,
  3132 functions (+19).
- `staging/tu_00346AD0.c` / `staging/tu_00348540.c` deleted (verified in the build).

### Prototypes and headers

- **func_003433F0 returns f32** (the main session's decision): tu_00342260.c's definition is
  now `f32 func_003433F0(void *p) { return func_001FA700(p); }`; `tools/harness_all.py` 99 units
  clean, its parked func_00343290 unchanged (65.1%), every parked score unchanged (164 files,
  `tools/check_parked.sh`: the only `OK MATCH` are Stage's two standalone files, as before).
- **New headers** `include/tu_00346AD0.h` (func_00346AD0 / 6AE0 / 6ED0 / 7440 / 7570 / 7600 /
  8050) and `include/tu_00348540.h` (func_003488E0 / 89A0 / 8A30 / 9590): batch 174's
  suggestion ("keep them in one header when the units come to C"). The definitions agree with
  the old local prototypes (batch 178 checked them). tu_00342260.c and StgAmbient.c dropped
  their local copies and include the headers; each unit includes its own.
- `include/tu_00342260.h` gained func_00343150 / func_003431D0 / func_00343290 /
  func_003433F0 (tu_00346AD0.c's draw uses them); tu_00346AD0.c and tu_00342260.c dropped their
  local copies.
- Every unit (`harness_all.py`) and every parked file (`check_parked.sh`, 164) unchanged after
  the moves.
- The "asm callees whose prototypes tu_00343F40.c took from register use only" of the queue
  item: those prototypes are in tu_00342260.c (batch 174's idiom 7 was found there, 343410 /
  3435A0), not tu_00343F40.c; they all agree with the definitions (batch 178) and are now the
  two headers above.

### Static callees

`tools/static_scan.py tu_00346AD0 tu_00348540`: func_00347C30 / 7C80 / 7E30 and func_00348F70
/ 9010 / 9060 / 9190 have no caller outside their unit; made `static` with
`tools/make_static.py` - both units still 10/10 and 9/9, parked scores unchanged. (Batch 178's
func_00347D90 / func_00349260 / func_003492C0 were static already.) func_00347B30 came out
`TBL` (an address use in its own file) only because a multi-line comment of the unit names it
on a continuation line; made static by hand, still 10/10.

**Tool fix: `tools/static_scan.py` now blanks every C comment before scanning** (it skipped
only lines starting with `//`, `/*` or `*`, so a function named on a comment's continuation
line - in its own file or in any other src / staging file - counted as a use). Candidates over
the default units (every C unit with parked files): 20 before, **336 after** - most of them
were held back by a mention in another unit's comment, not by a real reference.

## Step 2: the large functions of the two units

Batch 178 left nothing under 0x400 except its two parked functions (not retried); 0x348050 was
already matched by batch 178. Twin search: func_00347600 and func_00348A30 are each other's
twin (the step of the snow / rain system; no C twin elsewhere in `src/`).

| function | size | result | runs | what made it match |
|---|---|---|---|---|
| func_00347600 | 0x530 VU0 | MATCH | 5 | the four wrap bounds as locals before the loop (`x0 = d.x - h; x1 = d.x + h; z0 = ...; z1 = ...`) - their FPRs (f4 / f3 / f2 / f1) and the hoisted `y - 1200.0f` in f6; the vectors declared `w, d, v, r` (the frame: r 0x60, v 0xA0, d 0xB0, w 0xC0); `p->f28 > p->f2C` and `p->f2C > -2` (the load order of the two fields and the `slti at`) |
| func_00348A30 | 0x540 VU0 | MATCH | 2 | written from func_00347600's form; `int s;` declared before `T348Pt *p;` (s in s3, p in s2); the clamps as `x = (x > k) ? k : x;` (the store before the test and again at the join; `MIN()` gives `sltiu 0x78; beqz`), `D_0039C820[s] > 4`, `50.0f > m - p->b.y` (`c.le.s` + `bc1t`); D_0039C820 is `u32` (`sltiu`, the unsigned int -> float conversion) |
| func_00346ED0 | 0x570 VU0 | PARKED 98.8% | 9 | see below |

- **func_00346ED0** (`nonmatching/tu_00346AD0/func_00346ED0.c`): every instruction right at the
  first compile apart from the angle (0.6981317f gives 0x3F32B8C2, the original's 0x3F32B8C3 is
  0.69813174f). What is left is branch delay slots only: without a pragma the entry `b` of the
  two rand loops has a `nop` in its slot where the original copies the loop test `slti t3, s0,
  8` (the "b filled from its target" class, guide section 8); with `#pragma
  opt_returnloopdepthinstatementvalue on` (the only one of the 57 sweep settings that moves it)
  both are filled, but the ApplyMatrix loop then loses the `nop` the original has between its
  increment and its test label. The pragma is function-level (placed before each loop, only the
  last setting counted). A second sweep on top, int / enum counter, while / goto / do-while
  loops and six forms of the ApplyMatrix loop changed nothing. **Lead for a study**: the
  original has both effects at once; this pragma is the first knob found that controls the
  fill-from-target of a loop's entry `b` at all. (StgAmbient 0x2210F0, 96.2%, the same class but
  no loop: the pragma does not move it - checked, 1 run.)
- `src/tu_00348540.c` gained the declarations func_00190910 / func_001DF460 (local, as in
  tu_00346AD0.c) and `extern T348Cam *D_0058D380[]`, and includes tu_00342260.h for
  func_003433F0.
- New idiom (both functions): **a wrap test against bounds computed from a loop-invariant
  vector** - write the bounds as locals assigned before the loop; written inline
  (`p->a.x < d.x - h`) MWCC hoists them itself but numbers them after the other invariants
  (all four FPRs shifted, 77%).

## Step 3: what item 177 did not reach

### 3a. The static callees the fixed scan finds (299 functions in 49 units)

`tools/static_scan.py` (comments blanked) lists 336 candidates over the units with parked files;
316 are new against the old scan. Left out: 15 declared in a shared header (`include/*.h`; making
them static needs the header line moved - not done). The rest went in unit by unit with a
throwaway script (make_static, then `mwcc_try --data` of the unit, then check_parked of the
unit against the scores before; a unit is kept only when every function still matches and no
parked score drops):

- 47 units kept as they were (292 functions); **RelayCamera** not changed (its one candidate
  func_00343B00 static turns func_00343BA0 to 96.8%); **tu_001F6F20** kept without func_001F9580
  (static, it breaks its caller func_001F9680: 35.7%, 24 instructions for 28) - 7 functions.
- No parked score dropped; four rose:
  - **tu_001DEA00 func_001DF190 88.6% -> MATCH** (applied to `src/`, parked file removed). The
    cause, checked with one compile: func_001DEA00 static (defined earlier in the file, called
    in the middle of func_001DF190). Batch 144's whole diff was "v0 for v1 in the block after
    the call" - with the callee static MWCC knows which caller-saved registers it leaves alone.
  - StateShop func_002DEA60 40.3% -> 92.8%, func_002DF5C0 64.6% -> 76.4%; tu_001E2F60
    func_001E8BE0 48.9% -> 75.9% (parked files not rewritten; their headers still give the old
    score, check_parked gives the new one).

### 3b. tu_00161620 func_00161920 (0x600 VU0) - MATCH, 8 runs

The camera's pitch limit (header comment in the unit). Everything but the registers at the
second run: the clamp `if (h > 0.9f) h = 0.9f;` (the ternary gives a `b`), the angle
`0.0017453293f` (0x3AE4C389; ...92f gives ...88), the eye-drop modes as `int` locals (u8 gives
`andi`), T161Rec.f38 is `f32` (was int; the unit's other user only clears it). Then 97.9%: k
(t0) in s5 and the return value in s0, the original the other way round. Without a change:
the decl order, `int ret = 0` / late init, a local copy of k, the param reused as the result,
k and h swapped in the signature (callers too). The pragma sweep: **`#pragma
opt_returnloopdepthinstatementvalue on`** swaps them (99.7%; the epilogue then restored f20
one slot early), and with the b3C_1 path as `if ... else if` and one `return ret` at the end
(the epilogue a block of its own) it matches.

- **Lead**: the same pragma is the only knob in batch 179's two pragma sweeps that moves
  anything - func_00346ED0's delay slots and func_00161920's register pair; with
  effect.c 0x1C7E30 (batch 56) it is the third function. Worth one sweep with it on top of
  other parked large functions whose diff is a register pair or a delay slot.

### 3c. tu_00147B30 func_00148F30 (0x650) - MATCH, 1 run

Bones a..b of a ModelInst2 back to their model's rest rotation (`e->v00 = s->f18..f20, w = 1`),
then, when the instance has a second model with bones, the same loop again - over the *first*
model and bone set (f1E8 / f1F0 again; the original's own copy-paste, the asm has no f1EC /
f1F4 load in the second loop). Its size is MWCC's 8x unroll of two `for (i = a; i <= b; i++)`
loops with the overflow guards. Bone and source pointers as locals in the loop body match
(both block-local and function-scope); the fields indexed twice (`p->f1F0[i].v00.x =
p->f1E8->f18[i].f18`) are not unrolled (2.7%).

### 3d. The parked scores the statics moved

- StateShop func_002DEA60 is at its batch 90 score 92.8% now without a scratch copy (batch
  90 needed func_002DEA30 static; it is now); the pragma sweep on it moves nothing. Header
  line updated; func_002DF5C0 likewise (76.4%).
- tu_001E2F60 func_001E8BE0 75.9% (was 48.9%): the rest is register colouring of the side
  record address and of D_0039C5C0's load in the two count loops (107 bad) - not worked on.

### 3e. tu_001E2F60 func_001E9420 (0x660) - MATCH, 5 runs

The side's animation clocks (header comment in the unit). The size is the accessor chains:
each test is a `cond ? x : 0` value tested again (E2_VALID, then `? f04[k].f0 != NULL : 0`;
for the parts e2_f2b, then `? p[j].fC : 0`, then `? p[j].f4 : 0`), written as small inlines
over the batch 133 macros (`e2_has04`, `e2_has08`, `e2_fc`, `e2_anm4`) - 98.0% at the first
compile. Then: the three clamps as `if ((f32)(n - 1) < t) t -= dt;` (`t > (f32)...` gives
c.le.s + bc1t), and for the two clocks read through `E2_SET->...[k]` the add as two statements
`t = E2_SET->f10[k]; t += dt;` (`t = E2_SET->f10[k] + dt` and `dt + ...` both give `add.s f1,
f21, f0`, the operands swapped; an inline `v += d` or a block-local copy match as well). The
part's clock through a pointer local matched as `t = e->f8 + dt`. E2Set.f14 is read as f32
here (int in the struct; cast at the use). The names E2Anm / e2_f4 are taken by the parked
files func_001E73A0 / func_001E8BE0 of the unit (check_parked: BROKEN, redeclared) - the unit
uses E2Frm / e2_anm4.

### 3f. The pragma on every parked file (one run, a throwaway script)

`#pragma opt_returnloopdepthinstatementvalue on` around the first version of every parked file
without a pragma of its own (114 files): 2 rise a little (tu_001A1EB0 func_001A4250 68.4% ->
70.5%, func_001A6730 7.6% -> 9.1%), 63 drop, 49 stay. Not a general fix - it helped where the
miss was a b's delay slot or one s-register pair (func_00346ED0, func_00161920).

## What remains

- tu_00346AD0: func_00346AF0 (parked 99.6%) and func_00346ED0 (parked 98.8%) asm;
  tu_00348540: func_00348540 (parked 93.4%) asm. Nothing else of the two units.
- Batch 177's step 4 not started: tu_0025CDA0 0x25F040 (0xE70, 51 calls), tu_002F9D10 0x2F9D10
  (0xEB0) and tu_002ED2E0 0x2ED2E0 (0xF70). The last two are the same kind: a switch over the
  argument (29 / 23 cases, jump tables jtbl_0038F960 / jtbl_0038F510) whose cases are long
  straight runs of constant stores to separate `.bss` symbols (386 / 380 stores, 239 distinct
  D_005E7xxx in 0x2F9D10) with a few calls (func_0030C160 / func_0030C190 / func_002CDBF0).
  Matching them is mostly the store order after scheduling and which symbols are one struct -
  a batch of its own, maybe with a generator from the asm.
- 15 static candidates declared in shared headers (Field.h, types.h, sugoroku.h, MiniMap.h,
  ScenePreBattle.h, SceneCharaSel.h / SceneMugenSel.h, tu_00234E40.h, tu_002ED2E0.h) not made
  static (the header lines would have to move); RelayCamera func_00343B00 and tu_001F6F20
  func_001F9580 stay global (static breaks a caller).

## For the next review

- **The static scan was blind for most units** until this batch's tool fix (a function named
  in any comment counted as used): 299 functions in 49 units became static, and linkage changes
  code - one parked function matched by it alone (func_001DF190), three rose (StateShop
  func_002DEA60 40.3% -> 92.8%, the score batch 90 had only in a scratch copy; func_002DF5C0
  64.6% -> 76.4%; tu_001E2F60 func_001E8BE0 48.9% -> 75.9%), two matched functions broke
  (kept global). Units without parked files were not swept (the scan's default); a run over all
  units (`tools/static_scan.py <unit> ...` takes a unit list; nothing parked there, so only linkage and
  possible breakage of matched callers to check) may move more.
- func_001E8BE0 at 75.9% and StateShop func_002DEA60 at 92.8% are worth a fresh look now that
  their callees have the original's linkage.
- `#pragma opt_returnloopdepthinstatementvalue on` is now in three matched functions (effect
  0x1C7E30, tu_00161620 0x161920) and the best of one parked one (0x346ED0); see 3b / 3f.
