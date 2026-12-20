# Batch 285 (real build): what study 294 left put in

**Summary:** one session, no decomp of its own (standing line 3 of the real-build lane for
`docs/notes/batch294.md` Parts B, C and D). **6 functions added (0x6A0 bytes)**, 4 parked
versions improved, 3 parked headers extended, 14 guide lines, one types.h member.

- `src/tu_001A1EB0.c`: func_001A4E30 (0x130) and func_001A4F70 (0x170) from their fix files
  (`tools/apply_variant.py ... fix --func-only`); the three new externs `D_004E2FD4` /
  `D_004E2FD6` (s16) / `D_004E2FD9` (u8) went into the unit's "---- data ----" block next to
  D_004E2FCC..FD2; the two `NON-MATCHING` comments above them replaced. `--data`: 52/52 match,
  the one `layout .rodata GAP` line is the known jtbl_00377C00 one (as before).
- `src/sc_ctrl.c`: func_0018AAF0 (0x1A0, static), func_0018AC90 (0x140, static),
  func_0018ADD0 (0x60, static), func_0018B130 (0x80, global as before), in this order; the
  prototypes of func_0018AC90 / func_0018ADD0 made `static`; the inline `sc_map_clr` came in with
  func_0018AAF0 (applied without `--func-only`), its long fix-file comment cut to three lines.
  `--data`: 123/123 match, data OK x2, `layout .rodata OK`, no `LABELS:` line.
- `include/types.h`: GameState `u32 f44C0;` (0x44C0 = D_004E2F70) after `GsGet f4480[8];`, the
  closing comment "at least 0x44C4". `tools/harness_all.py`: units 238, bad 0;
  `tools/check_parked.sh`: 213 OK, BROKEN 0 (MATCH 2 = the two standalone Stage files, as before).
  `docs/guide/headers.md`: the short row and the long description of types.h.
- Improved parked files copied over `nonmatching/`: MiniMap func_002191D0 98.8%, StateShop
  func_002E18F0 92.0%, tu_0019D020 func_0019D730 98.0%, tu_001E2F60 func_001E5D60 89.5%
  (`tools/check_parked.sh` on the four: OK at exactly those scores); the `NON-MATCHING` comments
  above their `INCLUDE_ASM` lines carry the new scores.
- Header lines of Part C written into `nonmatching/tu_00250FD0/func_00254AB0.c`,
  `nonmatching/tu_001FEBA0/func_00202100.c`, `nonmatching/tu_001A1EB0/func_001A36D0.c`.
- Deleted: the six parked files of the matched functions, the six fix files and the four
  improved copies (`staging/fixes/` and `staging/improved/` are empty now).
- Guide: the 14 forms of Parts B, C and D at the end of `docs/guide/idioms.md` ("Study 294
  Parts B-D (put in by batch 285)"), one line each in `docs/guide/index.md` ([flow] 1, [regs] 3,
  [order] 6, [code] 4); `tools/guide_index.py --check`: INDEX OK 480 references. Part A's idiom
  was in the guide already (batch 281 Part A applied Part A's fix files).
- `tools/check_parked.sh --triage`: `docs/parked_triage.md` rebuilt (217 files: calls 1, flow 52,
  regs 24, order 73, code 65, match 2).

| function | unit | size | runs | what made it match (study 294) |
| --- | --- | ---: | ---: | --- |
| func_001A4E30 | tu_001A1EB0 | 0x130 | 0 | player stores in the natural order; tail words through their own symbols |
| func_001A4F70 | tu_001A1EB0 | 0x170 | 0 | the six tail words each through its own symbol, not the GS view |
| func_0018AAF0 | sc_ctrl | 0x1A0 | 0 | flag as the member `D_004DEAB0.f44C0`; map pointers as locals; stored u8 compare; two `u64 *` |
| func_0018AC90 | sc_ctrl | 0x140 | 0 | `i = 0;` before the early return; byte-offset map 0 base; fresh q2 / j2 |
| func_0018ADD0 | sc_ctrl | 0x60 | 0 | `u8 ok = d->f1724 < 16;`, static after func_0018AAF0 |
| func_0018B130 | sc_ctrl | 0x80 | 0 | batch 33's text with func_0018ADD0 static C above |

Parked: none new. Nothing failed to hold: every fix matched at the first check in the live unit.

## Timing

One group (two units, one header): about 330 s from the first edit to the notes (all harness
checks included); the commit script's `RESULT:` / `timing:` line follows in the commit.

## What remains / next

- sc_ctrl: func_0018B1B0 (asm, large) now has its static callees func_0018AAF0 / func_0018ADD0
  as C - a fresh try is cheaper (study 294 Part D's note).
- tu_001A1EB0: func_001A50E0 (86.2%, parked) has the same tail miss as func_001A4F70 - one run
  with every tail word its own symbol and the player stores in the natural order.
- tu_002691D0: func_00276CA0 / func_00277330 / func_00277A00 - one run each with r taken from
  the symbol before h (study 294 Part A's lead).

## For the next review

- Nothing blocked. `tools/check_parked.sh` cannot check a file under `staging/improved/` (the
  unit comes from the path; study 294 Part B asked for a `--unit` option) - a line for item 283.
- `tools/apply_variant.py` silently writes nothing when given `-I` (study 294 Part D) - the
  same item could make it refuse unknown options.
