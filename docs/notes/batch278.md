# Batch 278 (harness lane): the rows tu_0034A6A0, tu_0034B300 and tu_0034CB00

## Summary

The three asm rows between `src/tu_003498E0.c` and `src/tu_0034D1E0.c` (0x34A6A0-0x34D1E0,
16 functions) as two staging files:

- `staging/tu_0034A6A0.c` (row tu_0034A6A0, the partner-link effect): 5 of 6 MATCH;
  func_0034AB30 parked at 97.9% (registers).
- `staging/tu_0034B300.c` (rows tu_0034B300 + tu_0034CB00 joined, the pre-battle camera):
  8 of 10 MATCH; func_0034CC10 parked at 94.9% (addressing), func_0034C1E0 parked as a draft
  at 59.9%.

13 functions match (0x1520 bytes of the 0x2B40); 3 parked with their best versions in
`staging/nonmatching/tu_0034A6A0/` and `staging/nonmatching/tu_0034B300/`. Both files pass
`tools/verify.sh staging/<file>` against the live include/ (VERIFY PASS). Every compile of the
session used a scratch copy of include/ (`-I scratch_b278/inc`); the final check ran without it.

## Per function

| function | size | runs | result / what made it match |
|---|---|---|---|
| func_0034A6A0 | 0x2C0 | 3 | MATCH: u32 counters; `D_0039C314[(int)i]` (the per-pass recompute); uv[] declared before m[]; the UV corners as word copies `*(u32 *)&p->v[k].s = *(u32 *)&uv[..]` |
| func_0034A960 | 0x50 | 1 | MATCH (static: only this file calls it) |
| func_0034A9B0 | 0x180 | 7 | MATCH: the GS A+D block through one reassigned `T34AAd *t` (keeps the lui / addiu pairs); the 0x40 frame from an address-taken `u64 tag` (`t->a = *(u64 *)&tag`); `for (i = 0, e = D_005F3480; ...)` |
| func_0034AB30 | 0x550 | 9 + sweep | PARKED 97.9% (below) |
| func_0034B080 | 0x240 | 2 | MATCH: declaration order b, i, a, e; `&D_00484350[(int)i]` |
| func_0034B2C0 | 0x40 | 1 | MATCH |
| func_0034B300 | 0x380 | 5 (sets) | MATCH: locals m[4], ax, n in that order; lenA read before lenB through two block locals; the angle `a = angB - angA; a = a * t;` as two statements (mul.s operand order) |
| func_0034B680 | 0x4B0 | 3 | MATCH: the guide's "shape B" matrix template (`T34BMat m = D_0036FCC0;`, a union of 4-aligned vector unions); the 0x50 frame from an unused address-taken `QVec v; QVec *p = &v;` |
| func_0034BB30 | 0x2E0 | 2 | MATCH: `vu0DistanceXZ(&l, SPR 0xC0)` operand order; `MAX(count(r->dang), a)` - MAX evaluates twice and the second evaluation must re-read r->dang (the first takes the stored register) |
| func_0034BE10 | 0xC0 | 2 | MATCH (same distance operand order) |
| func_0034BED0 | 0x260 | 2 | MATCH: `vu0CopyVector(&o.f1D0, &D_00399B00[dd()])` - a struct copy is a store the next stage-word inline does not reload after |
| func_0034C130 | 0x20 | 1 | MATCH |
| func_0034C150 | 0x90 | 2 | MATCH: `(double)t34b_fabs(p->dang) <= (double)0.7853982f` (abs.s, then fptodp / _dpfle calls); the turn record's f40 through its own label `D_005F3C40[0]` (a cast member gave a LABELS line); store order fB8, f88, f38 |
| func_0034CB00 | 0x110 | 4 | MATCH: the differences as locals (`dx = fA8 - fA0; x = fA0 + dx * t;` gives madd's (difference, t) order); the lerp before the counter increment |
| func_0034CC10 | 0x5D0 | 9 + sweep | PARKED 94.9% (below) |
| func_0034C1E0 | 0x920 | 6 + sweep | PARKED 59.9%, draft (below) |

Loop guards: `tools/loop_guards.py --unit` reported 0 constant-init guards for all three rows.

## Parked

- func_0034AB30 (97.9%, 7 bad): only the two hoisted invariants of the clip loop's
  vu0ApplyMatrix are swapped (a1 / a2). 120 declaration orders, four spellings of the matrix
  pointer, a pointer local, an inline, an operand-reordered asm copy, block scopes: none.
- func_0034CC10 (94.9%, 23 bad): (1) the stage tables D_00399710 / D_00399860 are `u8[][16]`
  in types.h; the original folds `.y` into `%lo(D_00399710 + 0x4)`, which MWCC does only for a
  struct-typed array symbol (no cast does it). With both declared `extern QVec ...[]` (tested in
  a scratch copy of types.h) the function is 96.0%. (2) The stick bytes: the original addresses
  `%lo(D_0043FA04) + k * 0x68` and loads at 4 / 5 with a `bnez ok -> load; b; daddiu 0x80`
  select; no inline shape tried reproduces it (list in the parked file).
- func_0034C1E0 (59.9%, draft): mode switch, frame, call sites right; the at point's copy of
  SpbCam f10 is a two-pass element copy in the original (the guide's template double copy) and
  ours one pass; SpbCam f00 / f10 as a vector union (scratch types.h) did not change it.
  Full reading of the asm in the parked file's header.

## New idioms

- *MAX's double evaluation can carry a memory re-read* (0x34BB30): `n = MAX(expr(r->dang), a)`
  after `r->dang = k;` - the first evaluation uses the register just stored, the second reads
  r->dang back, as the original; `MAX(expr(k), a)` re-uses the register both times (10 bad).
- *A difference written as its own statement fixes madd / mul operand order* (0x34CB00,
  0x34B300): `dx = b - a; x = a + dx * t;` gives `madd.s d, dx, t` where `a + (b - a) * t`
  gives `madd.s d, t, dx`; for a plain product `a = hi - lo; a = a * t;` (`a = (hi - lo) * t`
  or `t * (hi - lo)` both give the swapped `mul.s`). Two block locals `a0 = lo; b = hi;` read
  in that order give the original's load order of the pair.
- *An unused vector whose address is taken keeps its frame slot* (0x34B680): `QVec v; QVec *p
  = &v;` - a plain unused local is dropped (frame 0x40 instead of 0x50); `*(f32 *)&a` on a
  float in use changes the code.
- *vu0CopyVector instead of a struct assignment before an inline that reads a global*
  (0x34BED0): the struct copy lets MWCC keep the mode word; the asm helper is a memory
  clobber, so the next stage-word inline reloads it as the original.
- *The clip test as an if-return inline* (0x34AB30): `if (x < -w || x > w) return 1;` per
  axis gives the original's `c.lt.s; bc1t; c.le.s; bc1t` ladder; one `return a || b || ...`
  expression does not.
- *An index read before the first store of a packet* (0x34AB30): the SPR 0x150 index is read
  above the packet stores only when the source reads it first (`T34APkt *pk = &s->p[SPR(int,
  0x150)];` at the top of the loop body); `&ss->p[..]` through a `T34ASub *ss` local gives the
  original's `addu` operand order.
- *A compare as doubles* (0x34C150): `(double)fabs_asm(x) <= (double)0.7853982f` emits
  `abs.s; jal fptodp; jal _dpfle` with the double constant 0x3FE921FB60000000 in a1, the
  original's code (game names func_00124CC8 / func_00143B50).

## Promotion list: staging/tu_0034A6A0.c

- config/units.csv row `tu_0034A6A0,c,0x34A6A0-0x34B300,,,` between `tu_003498E0` and the next
  row. rodata column empty: `tools/rodata_range.py --staging` proposes 0x37816D-0x3781B0, but
  D_0037816D is D_00378140 + 0x2D, a folded offset into the 0x70-byte rows table that effect.c
  and tu_00221B50 also read (the source reads `D_00378140[0x2D]`); keep it extern. Same for
  D_003781DD (D_003781B0 + 0x2D, the tool says so itself).
- func_0034AB30: `INCLUDE_ASM("asm/nonmatchings/tu_0034A6A0", func_0034AB30);` in place of
  the placeholder (prototype `void func_0034AB30(void);`, as effect.c).
- Data: the file's .sdata D_0039C30C / 0x39C310 / 0x39C314 (row 0x39C30C-0x39C318) and .bss
  D_005F3480 / 0x5F3B80 / 0x5F3B90 / 0x5F3BA0 (row 0x5F3480-0x5F3BB4) are this file's only;
  they stay extern in this batch (candidates for definitions at promotion). Note the .bss row
  end: 0x5F3BB0 is SpbCam (tu_0034B300's), so the row should end at 0x5F3BB0, not 0x5F3BB4.
  D_00368B58 (= D_003689F0 + 0x168, effect.c's .data TEX0 table) and D_0035C750 (the VU1
  program) stay extern.
- Linkage: static func_0034A960 (callers only here); func_0034A6A0 has no caller outside this
  file (could be static); global func_0034A9B0, 0x34AB30, 0x34B080 (effect.c), 0x34B2C0 (no
  caller; src/tu_0025CDA0.c has a prototype with a stale comment `tu_0034B2C0 (asm)`).
- Prototypes: all callers agree.

## Unit boundary: tu_0034A6A0

- tu_003498E0 (before, src): no calls either way, no shared data. Kept apart.
- tu_0034B300 (after): no calls either way; its data (SpbCam D_005F3BB0, SpbObj D_005F3C70)
  is not used here and this file's .bss ends at 0x5F3BB0. A different subject (an effect drawn
  by effect.c's frame calls) - its own file, as the file map has it.
- Inside the row: one source file (func_0034A6A0 / func_0034AB30 / func_0034B080 call the
  static func_0034A960; all share D_005F3480).

## Promotion list: staging/tu_0034B300.c

- The two file-map rows joined into one source file: config/units.csv row
  `tu_0034B300,c,0x34B300-0x34D1E0,,,` (replaces the asm rows tu_0034B300 and tu_0034CB00; the
  file_map / functions.csv names follow, guide section 2). rodata column empty (the tool: no
  .rodata of its own; D_00377170, the stage tables D_00399710 .. D_00399EA4 are shared with
  StatePreBattle.c / tu_0023C8C0.c and stay extern).
- func_0034CC10 and func_0034C1E0: `INCLUDE_ASM("asm/nonmatchings/tu_0034B300", ...)` in place
  of the placeholders (prototypes `void func_0034CC10(int k);`, `int func_0034C1E0(void);`).
- Symbols needed by the link: the C file calls MWCC's runtime by name (`fptodp`, `_dpfle`,
  from func_0034C150's double compare); config/symbol_addrs.txt needs `fptodp = 0x124CC8` and
  `_dpfle = 0x143B50` (the game's func_00124CC8 / func_00143B50; staging/tu_00143B50.c has the
  latter as C) - or equivalent aliases. The harness warns about both (VERIFY PASS anyway).
- New extern labels used (members types.h's SpbCam view leaves out): D_005F3C40 (`u32 []`,
  SpbCam + 0x90; func_0034C150 needs the label, a cast member gives a LABELS line); the
  parked func_0034C1E0 also uses D_005F3C30 / 3C / 44 / 48 (in the staging file).
- Data: .data D_0036FCC0 (the unit matrix, row 0x36FCC0-0x36FD00, func_0034B680 only) and
  .sbss D_0039C840 (shared with StatePreBattle.c) stay extern; .bss SpbCam D_005F3BB0 and
  SpbObj D_005F3C70 are shared with StatePreBattle.c / tu_0023C8C0.c (extern in types.h).
- Linkage: static func_0034B300 and func_0034B680 (only func_0034C1E0 calls them); global the
  rest (StatePreBattle.c, tu_0023C8C0.c).
- Header moves: `int func_0034CB00(void);` and `int func_0034C1E0(void);` are declared in both
  StatePreBattle.c and tu_0023C8C0.c (into types.h next to the others); `int
  func_0011BAB0(int x);` (abs) is declared locally here and in StateBattle.c.
- Header decision (for func_0034CC10): D_00399710 / D_00399860 as `QVec []` (96.0%, see Parked).
- Prototypes: all callers agree with the definitions.

## Unit boundary: tu_0034B300

- The rows tu_0034B300 (0x34B300-0x34CB00) and tu_0034CB00 (0x34CB00-0x34D1E0) are one source
  file: func_0034CB00 reads SpbCam fA0-fB4 (D_005F3C50-64, in the .bss row the file map gives
  tu_0034B300) and writes the object's f200 / f204 (D_005F3E70 / 74) as func_0034BED0 does;
  func_0034CC10 uses the object D_005F3C70 as func_0034BED0 / func_0034C130 / func_0034C1E0
  do; both rows read the same stage tables (the .rodata row 0x399714-0x399F50 the map tags
  tu_0034CB00 is read by func_0034BED0 too); the .bss chain SpbCam 0x5F3BB0-0x5F3C70 crosses
  the map's .bss rows 0x5F3BB4-0x5F3C58 / 0x5F3C58-0x5F3EB0. No call crosses the border, so
  the join rests on the shared data (rows low-confidence in the map).
- tu_0034A6A0 (before): see its section. tu_0034D1E0 (after, src): no calls, no shared data.
- The .bss row start 0x5F3BB4 should be 0x5F3BB0 (SpbCam's first word).

## What remains / next group

- func_0034C1E0 (draft 59.9%): the at point's copy shape is the open question.
- func_0034CC10: one header decision away from 96.0%; the stick addressing is open.
- func_0034AB30: 7 register lines.
- Both files are ready for the real-build lane (INCLUDE_ASM for the three parked).

## For the next review

- Boundary: the joined rows tu_0034B300 + tu_0034CB00 (shared data only) and the .bss row
  borders 0x5F3BB0 (not 0x5F3BB4) - `NEEDS FABLE: yes — boundary`.
- The MWCC runtime names fptodp / _dpfle need symbol_addrs lines when tu_0034B300 is promoted.
- types.h's stage tables as `QVec []` would help func_0034CC10 (and need `&D_00399710[k]` at
  the u8[][16] users).
