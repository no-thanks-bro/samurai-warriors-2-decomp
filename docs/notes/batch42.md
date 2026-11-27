# Batch 42 (2026-11-28): the re-read study applied in the real build

Input: `docs/notes/reread_study.md` and its seven fix files in `staging/fixes/` (all deleted
now). Gate after every unit: `mwcc_try.py src/<unit>.c --short --data` with every function of
the unit matching, then `tools/dk.sh ninja` with the sha1 OK line.

## Job A: the five matching fixes

| function | applied | unit result | notes |
|---|---|---|---|
| DistantView 0x23AC90 | as written (typedef `GsMode4310` + `GS_MODE` macro above the function) | 5/5 MATCH, data OK | R1 cast view, no loop |
| Field 0x18F370 | as written | 40/40 MATCH (with 0x18F0F0) | R3, `volatile u32 *f = &e->f10;` inside the block |
| Field 0x18F0F0 | as written, with its `#pragma push / opt_rebuildconditionals off / pop` | 40/40 MATCH | R4, `u8 *q = c; n[1] = q[1] + ..` |
| StateConfig 0x1EC600 | as written: `extern CfgBlk D_00582950;` (unit-local struct), the 5 `&D_00582950` uses cast to `(CfgOpt *)`, the function with `D_00582950x` renamed. `void func_001A6CF0(int);` was already in the unit (not added twice) | 31/31 MATCH, 7 rodata items OK | R1 + R2 (same object) |
| ObjAction 0x2BA400 | **differs in one point**: the function-local `static const u8 D_0038DDB0[16] = { 0x11 };` became `extern const u8 D_0038DDAF[];` (file scope) and `type = D_0038DDAF[a0];` | 44/44 MATCH, 3 rodata items OK | see below |

Why ObjAction had to differ: the fix was verified harness-only. `--data` checks contents, not
placement; a function-local static table puts its 16 bytes into this C object's `.rodata`,
whose range is 0x38E360-0x38E37C (units.csv), while the table lives at 0x38DDB0 in the asm
data, so the link would shift everything after it. Splat's label for the table is
`D_0038DDAF` (the `a0 - 1` index folded into `%lo`); there is no `D_0038DDB0` symbol to link
against. `D_0038DDAF[a0]` gives the same code (MATCH, 141/141) and the build is OK. Added to
the guide §5.

The shared header change: `include/types.h` `GameState`: `u8 pad2184[0x4318 - 0x2184];`
split into `u8 pad2184[0x4310 - 0x2184]; int f4310; u8 pad4314[0x4318 - 0x4314];` (layout
unchanged). After it, `mwcc_try.py --data` on every `src/*.c` (50 units): no failures,
967/967 tagged functions MATCH at that point (963 + the 4 already applied). The ObjAction
function then made 968.

Build after each unit: OK (sha1 fbf675a6...). Headline after the five:
`progress: 10.590% of game code in matching C (234,576 / 2,215,120 bytes; 968 / 4974 functions)`
(was 10.445%, 231,376 B, 963: +5 functions, +3,200 B).

`staging/ModelSugo6.c` (the other agent's unit, read-only): a snapshot was compiled with the
harness (`--short --data`) against the new header and, with `-I scratch_batch42/oldinc`,
against the old `types.h` (the override was checked: ObjAction 0x2BA400 does not compile with
it). Output byte-identical both times (first snapshot 9/14 match, a later one 28/28 match).
The member carved from padding changed nothing there.

## Job A: the two improved bodies

- `nonmatching/tu_00332E20/func_00335220.c`: T33Tm's f04 no longer volatile, the add reads
  `*(volatile f32 *)&p->f04` first. Standalone re-run of the parked file: 5 bad, 84/84, 94.0%
  (was 91.7%). Left: k / q in s0 / s2 (GPR colouring). Dated note at the top.
- `nonmatching/sc_ctrl/func_0018AC90.c`: the new body (flag as a member `D_004DEAB0x.fl` of
  a stand-in `GsX44C0`, `u32 n = e->m; if (n == 0) return;`, new declaration order) with the
  fix file's score 61.2% (37 bad, 80/80; not re-run here) and the residual (t-register
  colouring and the prologue). The `GameState` member at 0x44C0 is NOT added (no matched
  function needs it); the file says how to add it.
- Both fix files deleted, and the empty `staging/fixes/`.

## Job B: parked functions retried with the model

Triage: the batch-39 "field / global / stack re-read" class had 8 functions; 6 were handled
by the study (5 matched above, 335220 improved), the other two are MovieTelop's. A one-line
grep of every `nonmatching/` top comment for re-read / reload / twice / CSE / hoist / load-once
found no other re-read residual (Field 0x18C9A0: sign-extending copy; MotionManager 0x178240,
RelayCamera 0x343710/0x343800, StgTexture 0x1FCB90, effect 0x1CF3D0: colouring; StgTexture
0x1FDAA0: stack slot; Stage 0x191570, saveload 0x3205E0, SceneLoading 0x3542E0: scheduling /
lui). So 2 functions retried, not 6.

### MovieTelop 0x1F0E30 (4 runs): 90.6% -> 96.2% (11 bad, 234/234), still parked

- Between the reads: the loop test `lbu t2, 0(t1)` at the bottom and the body's
  `lbu t3, 0(t1)` at the top have nothing in between (back edge only; also the guard before
  the loop). By the model only a volatile read gives the second load:
  `c = *(volatile u8 *)str;` (25 -> 22 bad; the parse loop then matches).
- The header words are stored through their own labels `D_00582DA0[0]` / `D_00582DA4[0]`
  (separate luis as in the original), and `str = buf + D_00582DDC[0];` placed after those two
  stores (22 -> 11 bad). `D_00582DDC` is reloaded after the strlen loop in ours too.
- Left (colouring / scheduling, outside the model): buf and the DD8 value in t3 / t1 instead
  of t1 / t3 (a `u8 *buf` local, operand order, declaration order: no change; DD8 += 8 before
  str: 19 bad), and the `cnt[0] = cnt[1] = 0` pair (the original `lui v0; sb DC0; lui v0; sb
  DC1`; separate labels, chained `=` either way, members, a 2-pass loop: all 11 bad).
- Parked file rewritten as a `--variants` file against the current `src/MovieTelop.c`
  (re-run line at its top); the batch-7 whole-unit copy it used to be is in git history.

### MovieTelop 0x1F1960 (4 runs, the 4th a check of the parked file): 88 bad / 239 insns -> 83 bad / 243 insns (66.7%), still parked

- Between the reads: each `L->f210 / f214 / x0 / y0 = ...` is a store through the pointer L.
  It kills the loads of struct members and scalars (D_0039C5E8, a gp scalar, was already
  reloaded) but never of the incomplete arrays `D_00582B78[]` / `D_00582B7C[]`, which the
  original loads again for the second word. Two forms tried, both 243 insns and the same
  code: R1 (second read through a second symbol: `D_00582B74[1]` for B78, `D_00582B78[1]` for
  B7C; no declaration change) and the model's struct form (the reader block 0x582B70 as one
  struct `{ n, f4, f8, fC, f10 }` with every access a member, via a stand-in symbol; for the
  real build it would mean converting func_001F1870 / func_001F1D30 too). The parse loop needs
  the same volatile read as 0x1F0E30.
- `int len;` declared before `int found;` puts found / len into the original's v0 / v1
  (101 -> 83 bad).
- Left (83 bad, all after `if (found)`): str in a2 instead of a1 (the `addu` takes the
  pointer operand's register) and with it the colouring of the parse loop's five constants
  and c. Declaration order of str / q / c and `str = buf; str += B80;`: no change. The
  volatile read alone on the old 239-insn body is worse (127 bad), so judge it only together
  with the header reloads.
- Parked file rewritten as a `--variants` file (R1 form); its own run reproduces 83 bad.

Matched in Job B: none.

## Guide (`docs/decomp_guide.md`)

- §6 new entry "Re-reads: when MWCC loads a value again (the reload model)": what forces a
  reload (call; any pointer store kills struct-global members, scalars, sized arrays and every
  pointer load; a variable-index store kills the object's other members; address-taken
  locals), what does not (pointer stores never kill an incomplete array; direct stores to
  other named objects / other constant members; direct stores vs pointer loads; forwarding),
  when loads merge (same symbol + offset; two symbols always reload; with nothing in between
  only volatile), the recipes (member of the block's struct, label + block, whole block as one
  struct, pointer to the field, pointer to the local array, one volatile read first), and the
  harness note (several globals through one base symbol are fine; a stand-in symbol to try a
  member form first).
- §6 "Small globals reached with lui" (and the §4 sentence): caution that the incomplete-array
  form makes MWCC reuse values, so it is wrong wherever the original reloads.
- §6 "CSE is lexical on the base" replaced by "What a load is matched on".
- §6 "A byte read twice ..." and "A field read twice ...": point to the model / the R5 form.
- §6 batch-39 pragma line and batch-40 "list and its count" entry: their cause named.
- §5: the static-const-outside-the-rodata-range lesson from ObjAction 0x2BA400.

## Not verified

- sc_ctrl 0x18AC90's 61.2% was not re-run in this batch (taken from the fix file, which the
  main session re-ran at 26770a8).
- The parked 0x1F0E30 file was not run in its final form (it would have been a 5th run); its
  body and prefix declarations are byte-identical to the tested variant P1, only the comment
  block in front differs. The same format was checked on 0x1F1960.
