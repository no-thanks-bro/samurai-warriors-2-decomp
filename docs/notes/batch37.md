# Batch 37 - sc_ctrl.c: staging copy swapped in, 7 more functions, 2 register-study fixes

Unit `sc_ctrl` (0x181EC0-0x18BC80, 130 functions, 40,384 bytes), worked in the real build.

| point | sc_ctrl C | progress headline |
| --- | --- | --- |
| start (f67cb17) | 60 / 130 | 9.651% (213,776 B; 908 / 4,974) |
| after Job A (swap) | 79 / 130, 10,592 B | 9.831% (217,760 B; 927 / 4,974) |
| end | 88 / 130, 13,232 B | 9.950% (220,400 B; 936 / 4,974) |

Every build: `OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches
disc/SLUS_214.62 (2739504 bytes)`. Final `mwcc_try.py --data`: sc_ctrl 88/88, all 50 units clean.

## Job A - swap

- `staging/sc_ctrl.c` -> `src/sc_ctrl.c` (deleted from staging). The `#if 0` attempt of
  0x1894D0 moved to `nonmatching/sc_ctrl/func_001894D0.c` (95.7%, 2 bad, 8 runs, residual and
  the two callee prototypes it needs in its header comment).
- `include/types.h` fields carved from padding (sizes unchanged): `Unit88.f24` (f32, 0x24),
  `Info64.f06` (u8), `GsPlayer.f14` (int) / `f40` (u16). The four cast macros are gone.
  One function needed a form change: 0x183200 `v = D_004C7844[0][k].f06;` swapped a0/a1/v1
  (6 bad); `{ Info64 *r = &D_004C7844[0][k]; v = r->f06; }` matches (guide 6 "record pointer
  for a table element"; the macro form `((u8 *)&...)[6]` had the same effect).
- Header moves: `int func_0019A520(u32)` -> `sc_ubase.h`; `void func_002BA080(int, u8)` ->
  `ObjAction.h`; `void func_0019DA50(int, int)` -> `types.h` (StateDemo.c's copy removed).
- `func_00255E90` decision: **`void func_00255E90(int a, QVec *pos)` in types.h**. The callee
  (ItemModel, asm) copies `*pos` with one `lq`, so it is a 16-byte vector. Bullet.c's
  `BulletVec` had exactly QVec's layout and alignment: it is now `typedef QVec BulletVec;` and
  its extern is gone; sc_ctrl 0x188420 passes its 0x18-byte stack buffer as `(QVec *)out`
  (a cast, no code change). Both units match.
- No rodata from the swapped C; the "sc_ctrl.c" literal 0x377220 stays an extern.
- Nothing failed to carry over. 19 functions counted as expected (908 -> 927).

## Extra item - register-study fixes (coordinator request)

- `staging/fixes/sc_ctrl__func_00182380.c`: `static void func_00182150(...)` + body -> MATCH.
- `staging/fixes/sc_ctrl__func_00182090.c`: `void func_0018A5A0(u16 *p, u8 a1, int a2);`, `u8 a =
  p[1];` in func_00185EE0, body -> MATCH.
- Both verified in the real file (harness 86/86 at that point, then the full build OK).
  Deleted: `nonmatching/sc_ctrl/func_00182380.c`, `func_00182090.c`, the two sc_ctrl fix files.
  `staging/fixes/effect__func_001CCD70.c` and `src/effect.c` untouched.
- Guide 6: the v0-live-at-exit rule is one entry under "Register assignment" ("Static callee keeps
  registers; v0 is live at the exit of a void function"), merging the old static-callee entry,
  the sc_ctrl batch 31 copy-register entry and the effect batch 35 t-register entry (those two
  now point to it); new entry "Callee parameter widths set the argument load order" under
  "Types, conversions, calls".
- Use in Job B: no function was parked on a v0/v1 residual, so the rule was not needed. 0x18AC90
  (v0-free leaf) is noted as a future `static` for 0x18B130's chain.

## Job B - per-function table

runs = compile-compare runs that served the function (a whole-file run counts for each
function in it). 9 never-attempted functions attempted (cap 12; stopped at 9 for context length).

| addr | size | FPU | result | runs | note |
| --- | --- | --- | --- | --- | --- |
| 0x186000 | 0x130 | | MATCH | 1 | sibling of 0x186130; `u8 z = e[2] != 0; if (!z)` |
| 0x1838F0 | 0x130 | | MATCH | 1 | block-local `Unit88 *u = &D.unit[1]`; `((u8 *)&D_004DEAB0)[0x450E + i]` loop |
| 0x187540 | 0x130 | | MATCH | 3 | owns its jump table (rodata range 0x377230-0x377260); bitfield `!f ? 0 : 1` |
| 0x1898D0 | 0x110 | | 90.8% parked | 8 | branch layout of one early return (see below) |
| 0x185080 | 0x140 | | MATCH | 1 | `stg_cur()` inline; `int s = D_004E2DC0[0]` override as in 0x183200 |
| 0x187E20 | 0x140 | | MATCH | 1 | `Sc4C90A0 *const s`, `u8 *q = s->f8`; `u8 buf[0x100]` |
| 0x18AC90 | 0x140 | | 36.2% parked | 2 | loop structure / t-register colouring (see below) |
| 0x183440 | 0x110 | FPU* | MATCH | 2 | *FPU only for the word copy: `*(ScIdx11 *)D_00363210` |
| 0x189BA0 | 0x110 | FPU | MATCH | 2 | `0.01f * (s16)p[3]`; `Rec6C *g` local + `return;` after the if/else |

Matched: 7 functions, 2,096 bytes (plus the 2 fixes, 544 bytes). Runs: 16 in all (4 whole-file,
12 `--variants`; the fix check is one of the whole-file runs) = 131 bytes of new matches per
run (165 with the fixes). 5 of 7 matched on their group's first compile.

Data owned: 0x187540's 10-entry jump table `jtbl_00377230` (0x28 bytes). `config/units.csv`
sc_ctrl rodata = `0x377230-0x377260` (from `rodata_range.py sc_ctrl --also func_00187540`:
only that item, `ok`; ends at the next 16-byte boundary). `--data`: `data OK .rodata size 0x28
@ 0x377230`; the build is OK with it.

## Parked

- `func_001898D0` (0x110) 90.8%, 6 bad, 8 runs - `nonmatching/sc_ctrl/func_001898D0.c`. Pattern:
  branch layout of one early return: the original tests `fl & 4` as `beqz v1, L; nop; b
  epilogue+4; ld ra`, ours `bnez v1, epilogue` (2 instructions shorter). A `return;` after the
  call if/else fixed the other spot (`b epilogue; nop` after func_001DC140). Tried: returns /
  nested ifs / && / empty then-arm / if-else chains / goto / inline helpers / per-test reads.
- `func_0018AC90` (0x140, leaf) 36.2%, 2 runs - `nonmatching/sc_ctrl/func_0018AC90.c`. Pattern:
  the original reloads D_004E2F70 inside the outer loop (ours hoists it), keeps five constants /
  bases in a3/a2/t5/v1/t6, walks `d->f1704[i]` by incrementing a0 and tests `e->m` twice before
  the loop. Not tuned (far off; budget). Once matched it should be `static` above 0x18ADD0.

## New idioms (also in guide section 6, "sc_ctrl (batch 37)")

- *1-bit field from a bool* (`sltu; xori; sltu; xori; andi 1; sll 2`): `D_0058DE23.b2 = !f ? 0 : 1;`
  (`!(f == 0)` -> `xor; sltiu`; `f != 0` / `!!f` / `f ? 1 : 0` / `!(!f)` fold to 4 insns).
- *`b join; nop` + `join: b epilogue+4; ld ra`* = an explicit `return;` after an if/else:
  ```c
  if (p[0] == 0 && u->f10 < 0x70) { Rec6C *g = &D_004E5BE0.grp[u->f10];
      if (p[1] == 0) func_001DC5F0(g, (s16)p[3]); else func_001DC5A0(g, (s16)p[3]); return; }
  ```
  (0x189BA0: without `return;` 4 bad; the `g` local shares one address computation.)
- *Local copy of a .data table with `lwc1/swc1` pairs*: `extern int D_00363210[];` +
  `ScIdx11 t = *(ScIdx11 *)D_00363210;` (an `extern ScIdx11` copies with `lq/sq/ld/sd`; 0x183440).

## Types and prototypes added

[V] = proven by matched code, [I] = inferred.

- types.h: `Unit88.f58` / `f5C` (f32, = 0.01f * arg) [V 0x189BA0]; `Flags16` + `D_0058DE23` /
  `D_0058E0B3` moved from StateDemo.c [V 0x187540]; `u8 D_004E2FC1[]` / `D_004E2FC2[]` (the
  unused copies in tu_00151020.c removed); `extern int D_004E2E38[]` (StateDemo.c's copy removed;
  **effect.c keeps its identical copy** because effect.c must not be edited now - drop it when
  the effect staging copy is promoted); `void func_00120C98(void *dst, const void *src)` (string
  copy [I]; the sc_ctrl `(void *, int)` and saveload `(u8 *, char *)` copies removed).
- sc_ctrl.c: `Sc4C90A0` (0x4C90A0 object of tu_0023BAE0_gs: `f8` buffer, `f14C`) [V 0x187E20];
  `ScIdx11` + `extern int D_00363210[]` [V]; byte flags `D_004CA8C8/C9/CA/CC`, `D_004E2FB9/BA/C3`
  [V]; prototypes `int func_00182550(int, u32, int, int, int)` (widths pinned only by the caller
  0x186000 - recheck when 0x182550 is decompiled: its a3 is used as `andi 0xFF`, and a u8 width
  would move the caller's argument loads), `func_00183440/183550/1836C0/2A8790/1F80E0/2A8AA0/
  2A8CB0/19CCF0/186470/23C870/23C8A0/1C3DB0/184B30/31EB60/1DC140/1F42B0/23BE00/23BAE0/1DC5F0/
  1DC5A0`; forward prototypes for the C `func_0018B020(u8, int)` / `func_0018B0F0(u8, u8 *)`.
- `func_0018B0F0`'s second parameter is now `u8 *` (it is a string copied by func_00120C98; same
  code). `func_0018B130` is declared `(int id, int a1, int a2, u8 *s)` (0x187E20 passes a
  buffer); the parked `nonmatching/sc_ctrl/func_0018B130.c` still says `int a3` (not edited).
- `GsPlayer`, `Info64`, `Unit88` field comments name the sc_ctrl functions that prove them.

## Guide changes

- Section 4 headers table: batch 37 entries for types.h, sc_ubase.h, ObjAction.h.
- Section 6: merged static-callee / v0 rule entry (above), parameter-width entry, sc_ctrl
  (batch 37) block. The batch 36 idioms (staging) were never copied into section 6 as a block;
  only the width one is in now - the rest remain in `docs/notes/batch36.md`.

## What remains / next group

42 functions still asm (27,152 bytes): 6 parked (0x1894D0, 0x1898D0, 0x18AAF0, 0x18AC90,
0x18ADD0, 0x18B130), 3 skipped (0x182B70, 0x183090, 0x18B1B0), 7 of >= 0x400 (0x182BE0,
0x183F40, 0x1851C0, 0x186470, 0x188A20, 0x188EC0, 0x18A5A0), 26 eligible.
Suggested next group (ascending size, known shapes first):
- 0x187330 (0x160), 0x18BB20 (0x160, no calls), 0x183550 (0x170, FPU; callee of 0x1838F0),
  0x189E10 (0x170), 0x18A120 (0x180), 0x1884E0 (0x180), 0x182550 (0x190; pin its widths, then
  re-check 0x186000), 0x1829C0 (0x190, FPU);
- 0x185AC0 (0x190) uses the shared "sc_ctrl.c" literal: fine as long as it stays the extern.
- reg_study: 0x1851C0 and 0x18A5A0 (both >= 0x400) call v0-free same-unit functions.
