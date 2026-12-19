# Batch 261 (real build): promote the other six files of batch 268 (queue item 261)

## Part A

### Summary

- **One group of six files promoted with `tools/promote_group.py`** (the pilot of the promotion
  in groups): tu_001A1CA0, tu_001A7980, tu_001A7B50, tu_001A7EA0, tu_001A8A00, tu_001D5280 -
  six new C units (rows as batch 268 / the decision under the item; no data ranges). 10
  functions in C (4112 bytes); 3 stay `INCLUDE_ASM` (func_001A1CA0 parked 92.0%, its file moved
  to `nonmatching/tu_001A1CA0/`; func_001A7EA0 0x9C0 and func_001D5310 0x430 for Part C).
- **Two waiting matches applied**: func_00335220 (tu_00332E20, 0x150; study 286's fix file) and
  func_002C04C0 (tu_002BBF00, 0x10B0; batch 277's version `direct_ocf`). Their parked files and
  the fix file are deleted.
- Total: **12 functions, 8720 bytes**. Nothing parked or tried new.

### Per-function table

| unit | function | size | runs | what |
| --- | --- | --- | --- | --- |
| tu_001A1CA0 | func_001A1E00 | 0xB0 | 0 | staging file as written (batch 268) |
| tu_001A7980 | func_001A7980 / func_001A79D0 / func_001A7AA0 | 0x50 / 0xD0 / 0xB0 | 0 | as written |
| tu_001A7B50 | func_001A7B50 (static) / func_001A7D60 | 0x210 / 0x140 | 1 (--data after static) | as written; func_001A7B50 made static (only func_001A7D60 calls it), still MATCH |
| tu_001A7EA0 | func_001A8860 | 0x1A0 | 0 | as written |
| tu_001A8A00 | func_001A8A00 (static) / func_001A9110 | 0x710 / 0x100 | 1 (--data after static) | as written; func_001A8A00 made static (only func_001A9110 calls it), still MATCH |
| tu_001D5280 | func_001D5280 | 0x90 | 0 | as written; **stays global**: its only caller func_001D5310 is asm (brief §5) |
| tu_00332E20 | func_00335220 | 0x150 | 1 | `apply_variant.py ... fix --func-only`; the unit's `void func_003355B0(O33 *o, int k);` moved up above it (it stood below func_003355B0's INCLUDE_ASM line); unit 60/60 |
| tu_002BBF00 | func_002C04C0 | 0x10B0 | 2 (--variants, --data) | `apply_variant.py ... direct_ocf` (whole head: its typedefs / inlines); the long parked header comment cut to a short MATCH note + the history; unit 22/22 |

### Step 2 (prototypes)

Nothing to change: every caller's prototype of the ten new C functions already has the
definition's types (all `int` / pointer parameters, no narrow ones): tu_002C2160.c,
tu_0030BFF0.c (func_001A7980 / func_001A7AA0), PartsSugo6.c (func_001A7D60), types.h
(func_001A9110, func_001A8860 - only their comments changed from "asm" to "C, batch 261"),
the parked nonmatching/tu_002691D0 files and the former func_002C04C0 file. func_001A1E00 has no
C caller (tu_001D34B0's func_001D37B0 is asm).

### New idioms

- *A loop's close inverted around the body's first load* (ours `beqz join; nop; b body; lw`,
  the original `bnez body; nop; b join; nop`): `#pragma opt_optimizecontrolflow off` around the
  function (func_002C04C0) - appended to `docs/guide/idioms.md`, one line in the `[flow]` part
  of `docs/guide/index.md` (`tools/guide_index.py --check`: INDEX OK 364). Batch 268's six
  idioms were already in the guide (batch 259 added them with the first six files).
  func_00335220's "copy use" idiom is in the guide since study 286.

### Timing (the pilot of the promotion in groups)

| group | files | first edit -> commit start | commit script |
| --- | --- | --- | --- |
| 1 | the six files + the two applied matches | 21:58:58 UTC -> about 22:05 UTC (~6 min, of which `promote_group.py` 38 s: configure 14 s split + 4 s copy-back, six `promote.py`, `--data`, parked check, static scan) | the batch 261 commit's time in `git log` is the end; its `timing:` line is in the final report |

The group's fixed cost is one configure (~18 s) and one commit check instead of six of each:
batch 259 measured about 410 s per promoted file (330 s fixed), so six files cost about 41
minutes then; this group took about 6 minutes of work plus one commit check.

### What remains

- Part B: step 3 (a), the prototype sweep (`tools/proto_sweep.py`).
- Part C: step 3 (b), func_001D5310 (0x430, src/tu_001D5280.c), func_00196450 (0x640, in
  src/tu_001961E0.c since batch 259), func_001A7EA0 (0x9C0, src/tu_001A7EA0.c).
- Parked: func_001A1CA0 92.0% (nonmatching/tu_001A1CA0/func_001A1CA0.c, not retried).
- The joins batch 268 suggested (tu_001A7980 + tu_001A7B50 one file; tu_001A8A00 as the head of
  tu_001A9210.c) stay backlog candidates.

### For the next review

- `tools/promote_group.py` worked as written for six plain files (exit 0, one table, the static
  candidates named). It lists a static candidate whose only caller is an asm function of the
  same unit (func_001D5280); the brief keeps those global, the tool could say so itself.
- `tools/apply_variant.py` without `--func-only` copies the parked file's long header comment into
  the unit; it has to be cut by hand (here: func_002C04C0).

## Part B

### Summary

- **The prototype sweep (step 3 (a))**: new `tools/proto_sweep.py`. Scan: every non-static C
  definition in `src/` with a `u8` / `s8` / `u16` / `s16` parameter or return type, against every
  other declaration of it (`include/`, `src/`, `staging/*.c`, `nonmatching/`,
  `staging/nonmatching/`): **27 callees, 39 declarations** disagreed. `--apply` then did the
  whole step by itself, callee by callee: give the declarations the definition's type at the
  narrow positions, compile the units that see them (`mwcc_try.py --data`, the same check as
  `tools/harness_all.py`) and their parked files (`check_parked.py`) before and after, put back
  what got worse with a comment at the prototype. One run, 25 callees, **2.5 minutes**
  (22:10:37-22:13:05 UTC), one tool call.
- Result: **15 callees kept** (every caller copy has the definition's type now), **1 partly**,
  **9 keep the callers' view** (comment `keeps its view: ... (batch 261)` at the prototype, or
  `int kept` in `include/tu_00212E40.h`), **2 not touched** (only a staging file disagrees).
- **No parked score moved** (not one of the parked files of the affected units: no MATCH, no
  rise, no fall, nothing broken), so nothing went into a unit with `apply_variant.py`. The batch
  259 case (func_0027BC30) did not repeat: the remaining wide prototypes were in matched units.
- No function added; the progress number does not change.

### The callees (log of `tools/proto_sweep.py --apply`)

| callee (definition) | type at the definition | result |
| --- | --- | --- |
| func_00149670 / func_00149780 (tu_00147B30) | `u8 n` | KEPT: ModelManager.c |
| func_0014FBE0 (tu_00147B30) | `u8 k` | PARTLY: tu_001E2F60.c (+ its parked func_001E5D60), tu_00250FD0.c kept; effect.c keeps `int` (func_001CCC00 falls to 97.8%) |
| func_0015FB70 (tu_0015FB70) | `u16 id` | KEPT: tu_001F2180.c |
| func_0016E910 (tu_0016E910) | `u8 side` | REVERTED: tu_00167600.c keeps `int` (func_00167600 73.9%, as batch 259 found) |
| func_0016F0D0 (tu_0016E9E0) | `u8 alpha` | KEPT: tu_002EC250.c |
| func_001F9030 (tu_001F6F20) | returns `u8` | REVERTED: sc_ctrl.c (func_00182BE0 97.7%), tu_0017D360.c (func_0017D360 99.0%) keep `int` |
| func_002065B0 (tu_00204B00) | `u16 id` | KEPT: nonmatching/tu_00300360/func_00306150.c (94.3% before and after) |
| func_002081D0 / func_002081F0 (tu_002081B0) | `u16 id` | REVERTED: tu_0024EDC0.c keeps `int` (func_002500A0 99.2% / func_0024F8B0 98.4%) |
| func_00208310 / func_00208340 (tu_002081B0) | returns `u8` | REVERTED: include/tu_00212E40.h keeps `int` (tu_00211C00 func_00211EC0 98.4% / func_00212950 97.6%, tu_00212E40 func_00215780 95.5% / func_00214840 88.0%) |
| func_002105B0 (tu_002105B0) | returns `u8` | REVERTED: tu_00204B00.c keeps `int` (func_00207F70 98.4%) |
| func_00249D30 / func_00249D60 / func_00249E00 / func_00249FE0 (tu_002488C0) | `u8 k` | KEPT: effect.c, tu_001652F0.c |
| func_0025C9D0 (tu_00258A10) | `u8 k` | KEPT: the four parked files of tu_00151020 (96.7 / 99.6 / 89.6 / 97.8%, unchanged) |
| func_0027B860 (tu_0027B5C0) | `u16 k` | KEPT: tu_001DEA00.c |
| func_002BA640 (ObjAction) | returns `u8` | REVERTED: tu_00212E40.c keeps `int` (func_00213EF0 99.0%) |
| func_00309B10 (tu_00300360) | returns `u8` | REVERTED: ObjAction.c keeps `int` (func_002BA400 98.6%; its parked func_002B9B40 copy too) |
| func_00318DB0 / func_00319220 / func_00319710 / func_0031B040 (tu_0030BFF0) | `u8 a` | KEPT: ScenePreBattle.c, tu_002F9D10.c, tu_002BBF00.c |
| func_00182550 (sc_ctrl) | `u8 d` | not touched: only `staging/tu_00248460.c` says `int` - item 263's third bullet decides it |
| func_00201470 (tu_001FEBA0) | `u8 a, u8 lv` | not touched: only `staging/tu_001A0380.c` says `int, int` - for item 269 (tu_0019E2E0's promotion supersedes that file) |

The comments of the five return-type views were written by the tool as "has (params)" and
corrected by hand to "returns u8"; the tool now writes "returns u8" itself and takes `--batch N`.

### New idioms

- *A caller's prototype of a callee with a narrow definition*: a `u8` / `u16` parameter carried
  over in 25 of 29 caller copies, a `u8` return in 0 of 8 (the callers say `int`) - appended to
  `docs/guide/idioms.md`, referenced in `docs/guide/index.md`'s `andi` line
  (`tools/guide_index.py --check`: INDEX OK 365).

### For the next review

- **The sweep found no parked function this time.** The remaining wide prototypes sat in matched
  units; the parked files of those units did not move. The tool is cheap (scan 4 s, `--apply` 2.5
  minutes for 25 callees), so it can run after every promotion round as a check (new C
  definitions bring new narrow types): `tools/dk.sh python3 tools/proto_sweep.py` lists, `--apply
  --batch N --log build/x.log` does the step.
- `--reverse` lists the opposite case (the definition says `int` / `u32`, a caller says `u8` /
  `u16` / `s16`): 17 callees, 25 declarations (e.g. func_002EB0E0 in the four tu_00151020 parked
  files, func_0024F8B0 / func_0024F9B0 in tu_00300360.c and tu_00332E20.c, func_0031DC50 in
  types.h). Not in this item and mostly deliberate (a caller that masks); a candidate for a later
  sweep with the same test if the main session wants it.
- Several of the changed lines still say "(asm)" for a callee that is C now (e.g. tu_001652F0.c's
  func_00249FE0, tu_001DEA00.c's func_0027B860); left as they were.

### What remains

- Part C: step 3 (b), the three large functions (unchanged from Part A's list).

## Part C

### Summary

- **The three large functions batch 268 did not reach (step 3 (b)) all match**, each as a
  `tools/gen_variants.py` template from the first draft: func_001D5310 (0x430, tu_001D5280),
  func_00196450 (0x640, tu_001961E0), func_001A7EA0 (0x9C0, tu_001A7EA0). **3 functions, 0x1430
  = 5168 bytes**; nothing parked. Every unit of the three is now fully C.
- `card.py` found no twin for 0x1D5310 / 0x196450 (best 0.32 / 0.28); 0x1A7EA0's twins
  (0.47, func_001A8A00 / func_001A9210's sprite macro) gave its form: tu_001A8A00.c's
  `T1A8_SPR` with the screen scaling applied to each y on its own.
- Linkage: func_001D5280, func_00196390 and func_001A7EA0 have only C callers of their own unit
  now and became `static` (`tools/make_static.py`; each unit still all MATCH with `--data`).
- Step 2 for the new definitions: the callers already had the definitions' types
  (`void func_001D5310(Chara *)` in tu_001652F0.c / tu_001D5740.c - tu_001652F0.c's comment
  "(asm)" dropped; `void func_00196450(void)` in Stage.c; func_001A7EA0 has no other caller).

### Per-function table

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| func_001D5310 (tu_001D5280) | 0x430 | 7 + 1 regwhatif | the battle entry as a local `T1D5E` (tu_002F75C0.c's T2F7E view of `D_004E5BE0.e[]`); the slot index `D_004FC4E0[...] = 0x184` as an enum local set in if / else (an int ternary gave `xor; sltu`); the loop over the entries' `f08` as `p = next; if (p != NULL) do ... while` (`beqz s4; daddu a1, s4` - a plain `if (next)` left a nop); **`int n = u->f74`** (a `u8` n lost the `andi a2, s1, 0xFF` and swapped s1 / s2); the clamp `u8 t = n + v->f74; v->f74 = t > 9 ? 9 : t;` (`slti at`; `if (t >= 10) t = 9` gave `slti v0` - regwhatif: "instruction selection") |
| func_00196450 (tu_001961E0) | 0x640 | 4 + 1 regwhatif | first draft 91.2%: `QVec pos` declared before `Cell *q[4]` (frame: q at 0x60, pos at 0x70) -> 97.5%; then only the first loop's counters swapped (s1 / s2): `int x` declared before `int z` -> MATCH. Local `T196Cell` / `T196Blk` views of Stage.c's Cell / Blk with the 7-bit fields at 0x0C / 0x06 |
| func_001A7EA0 (tu_001A7EA0) | 0x9C0 | 5 + 1 regwhatif | the twin's sprite macro, the y scaling per coordinate; prologue and spills matched at once (alpha spilled, t0 / t1 kept with `sq`); **sprite 4's `b + 2`**: written out, MWCC folds `l + (y + 0x12) + 2` to `l + (y + 0x14)` (one instruction more, 18.8%); a local `b` set before sprite 3 -> 94.8% [order]; `b` set right before sprite 3's second XYZ store (that sprite unrolled) -> MATCH |

Also learned: batch 268's note "the 0x3F28 handle is fetched and not used" holds only for
func_001A8860 - func_001A7EA0 fetches it too and uses it for the last three sprites (the thumb);
the unit's header comment says so now.

### New idioms

Appended to `docs/guide/idioms.md` (one reference each in `docs/guide/index.md`;
`tools/guide_index.py --check`: INDEX OK 368):

- *A constant added to a reused sum is folded into it* (ours `l + (y + 0x14)`, the original
  `CSE + 2`) -> a named local assigned right before the store that first uses it.
- *A byte field kept in an s-register and passed with `andi aN, sX, 0xFF` to a `u8` parameter*
  -> the local is an `int`.
- *Two loops reuse the counters, only one loop's pair is swapped* -> swap the counters'
  declarations (copied locals; each loop is its own web).

### Timing

Part C ran from about 22:15 UTC (first card) to 22:31 UTC (notes); the three functions took 16
compile runs together (about 1-2 s each, variants files of 1-12 versions) and 3 regwhatif runs.
The commit script's `timing:` line is in the final report.

### For the next review

- Large functions with no twin are not out of reach: both no-twin functions here matched in
  4-7 runs from a careful first draft (types from the neighbours' views, then `--brief` class ->
  idiom). `tools/regwhatif.py` decided each `[regs]` step in one run: "renumber ... swap r33 /
  r34" (a declaration swap), "instruction selection" (a spelling, not an order), "split web"
  (a value the original keeps apart - here the folded sum).
- `--diff` output of a 600-instruction function is hard to align when the count differs by one;
  a small opcode-only diff (difflib on the mnemonics) found the extra `addu` at once. Worth a
  `--opdiff` option in `tools/mwcc_try.py` (not done here).

### What remains

- tu_001D5280, tu_001961E0, tu_001A7EA0: nothing (all functions C).
- Item 261 is done with this part.
