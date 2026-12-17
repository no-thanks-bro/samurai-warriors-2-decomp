# Batch 225 (real build): the open units' leftovers

## Summary

Nine functions MATCH (0x2110 bytes), none parked; one data step; progress 62.108% (part 1)
-> 62.306% (part 3), 3724 functions, 127 C units, sha1 OK at every commit.

- **Field** func_0018E700 (0x370) MATCH — the two ideas of its parked header plus one
  statement order (3 runs); now `static`. Field has no untried function left.
- **effect** func_001D1740 (0x330) MATCH — guide §6 "Loop pragmas as plain C" (B) on its last
  loop (1 run); now `static`.
- **effect** func_001D1480 (0x2C0, untried) MATCH in 6 runs; func_001CAC20 (0x310) and
  func_001C99C0 (0x370, VU0) MATCH at the first compile (written from their C twins
  func_001C9DC0 / func_001C9FE0); both now `static`.
- **SceneTitle** func_002A7270 (0x2E0, VU0, untried) MATCH in 2 runs; now `static`; SceneTitle.c
  includes `vu0.h` now.
- **sc_ctrl** func_00186470 (0x410) and the command switch func_0018A5A0 (0x550) MATCH (2 + 1
  runs); both now `static`. Prototypes of the five handlers still in asm (func_00188660 /
  func_00188A20 / func_00188EC0 / func_001894D0 / func_001898D0, `void (u16 *)`) above the switch.
- **effect** func_001CDD10 (0x4F0) MATCH in 2 runs (a `fx_sz` inline for the 0x800-rounded
  file sizes).
- **Step 4**: tu_003498E0's four `.rodata` vectors (0x3996B0-0x399710) are defined in C; units.csv
  row changed; sha1 OK.
- Step 1's const-table lever: no gain (see below).
- New idioms in guide §6 ("The open units' leftovers (batch 225)").

## Per function

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| Field func_0018E700 | 0x370 | 3 | header idea 1 (`t` declared before `m`: the stack slots), idea 2 (`if (a == NULL \|\| b == NULL) return;`), and in the `k >= 4` arm the load `t.w = *(u16 *)m;` written **before** `k = (k + 4) & 7;` (the two values had swapped registers) |
| effect func_001D1740 | 0x330 | 1 | last loop: `u32 i` with `&D_0057E7D0[(int)i]` — the index's signedness conversion stops strength reduction for that one access (rule (B)); the header had tried u32 / int / u16 / u8 counters, pointer and integer-address forms, inlines, but not the conversion |
| effect func_001D1480 | 0x2C0 | 6 | see below |
| effect func_001CAC20 | 0x310 | 1 | the FxNodeB step, written after func_001C9DC0 (the FxNodeA step): `r` left unset when neither 0x800000 nor 0x400000 is set (the original has no store either) |
| effect func_001C99C0 | 0x370 | 1 | the FxNodeA spawn, written after func_001C9FE0; the view matrix as `(Mat *)h->f50[SPR(int, 0x150)].m` (FX_VM is defined further down); `FxDef` got `int f0; u32 f4;` (were pad) |
| SceneTitle func_002A7270 | 0x2E0 | 2 | the pack and its entry table in a local struct `StPk { CpBuf *b; CpEnt *e; }` (SceneStageSel's SsPk idiom: the original stores both to the stack and never reads them), `pos` declared before `iv` (stack slots), the UV words through a NULL-testing inline taking a pointer to the two ints (`st_uvp(&p[5], &iv[0])`: the original's `addiu v0, s3, 0x28; beqz v0`; the same inline with two int values is 93.6%) |
| sc_ctrl func_00186470 | 0x410 | 2 | first draft 93.8% (s1 / s2 swapped); `//%%perm` of the three declarations: `sz` before `n` (n = s1, sz = s2) |
| sc_ctrl func_0018A5A0 | 0x550 | 1 | the command switch (47 cases 0 .. 0x2E, each `handler(p + 1, ...)`): chain tested from 0xFF down to 0, so the cases in source order 0 .. 0x2E and then an empty `case 0xFF: break;` last (batch 221's rule). Without the 0xFF case: a jump table (57.4%); with it first: 85.0% |
| effect func_001CDD10 | 0x4F0 | 2 | the stage's effect-file loader; draft 86.6%, then `int s; u32 i;` in that order (s = s2, i = s1), the pair record through `u8 *b = D_005BE140 + (int)i * 0x30 + 0x2E5D` (rule (B): no pointer IV; the offset in the pointer gives `s2 = v0 + 0x2E5D`), the stage record through a block pointer `Info64 *r = &D_004C7844[0][k]` (DistantView's form; a direct `D_004C7844[0][k].f2` loads the table first), the buffer passed as the local `buf` (the global D_0039C588 sign-extends it: `dsll32; dsra32`); the sizes through an inline `fx_sz` (`(int)size + 0x7FF) / 0x800 * 0x800`) |

### func_001D1480 (the D-list draw of an effect header)

Called by tu_00257480.c and tu_002F3C20.c (local prototypes `(u32 *, <own type> *, int, f32)`;
the definition is `u32 *func_001D1480(u32 *p, FxHdr *h, u32 a, f32 f)`). Three things decided it:

1. **The "next record differs" flag** is `ok = X || Y; ok = ok || Z;` where each operand is an
   inline `static inline u32 fx_neu(int a, int b) { return a != b; }`. The original normalises
   every operand twice (`xor; sltu; sltu; bnez`, and `sltu s0, zero, v0` at the join). With a
   plain `!=`, an `int`-returning inline, `(a != b) != 0`, an if/return inline or a
   two-definition local MWCC folds the second `sltu` (93.6%); an inline returning **u32, s16,
   u64 or long** keeps it (MATCH). New idiom (guide §6).
2. **The texture height goes to func_001D2700's `int h` unconverted** (`daddu t3, v0, zero`),
   while func_001D2970 (same file, later) sign-extends the same call's result (`dsll32; dsra32`
   — the file's `u64 func_001072F0(void *)`). A block-scope `int func_001072F0(void *);` inside
   func_001D1480 gives the first; the file-scope u64 prototype stays after it (MWCC accepts the
   two; a file-scope `int` copy is "redeclared"). Changing func_001D2700's `h` to `u64` instead
   breaks func_001D2700 (73.7%: h also goes to func_001D1FD0).
3. Registers: the loop-block declarations in the order `n, fl, t, ok` (ok = s0, t = s1, fl = s2
   as in the original — the later-declared gets the lower register); `int nf = n->f270;` as a
   local of the else-arm (the original loads it before the first compare).

## Step 4: tu_003498E0's .rodata from C

`tools/rodata_range.py tu_003498E0` lists the four items (D_003996B0 [2], D_003996D0 [2],
D_003996F0, D_00399700; 0x3996B0-0x399710) as "declared extern in the C file - keep it an
extern" and suggests no range: that only reflects the file's own externs (no other unit uses
them). Defined in C as `const QVec` tables in address order (the values from the splat data
file: 0 / 1 / 1.5 corner offsets, the rope ends (45, -15, +-5, 1)); units.csv row
`tu_003498E0,c,0x3498E0-0x34A6A0,0x3996B0-0x399710,,`; `mwcc_try.py --data`: all four OK at
their addresses; the full build's sha1 at the commit.

## The const-table lever (item step 1, third part)

Grep of the parked headers (outside the study 232 members and the units 228 / 230 read) for a
table load inside a loop / hoisted: two candidates with a `.rodata` table extern —
PartsSugo6 func_0029C020 (D_0038C9F0) and tu_001A1EB0 func_001A63F0 (D_00378680). Both
tried with the table `const` in a scratch copy of `include/` (`mwcc_try.py -I`):
func_001A63F0 unchanged (71.5%); PartsSugo6.c does not compile with a const D_0038C9F0
(another function assigns it to a non-const pointer) — not pursued, both are ~72% with
structure residuals the const view cannot reach. No other header names such a load.

## Skipped / not reached (step 3)

Stopped after effect func_001CDD10 for budget. Not started, in queue order: sc_ctrl 0x188EC0
(0x430 FPU; its two map-slot blocks are parked func_00182810's code — that file's 98.1%
scheduling residual will likely come back), 0x188A20 (0x440 FPU), 0x182BE0 (0x4B0; many
GameState words), 0x183F40 (0x810), 0x1851C0 (0x8C0 FPU), 0x18B1B0 (0x8E0 FPU); PartsSugo6's
15 (docs/notes/batch55.md); effect 0x1D0F10 (0x570 VU0: m2c read only — a frustum test, two
packet forms and a 4-way corner switch with a 0x40-byte matrix copy; several runs);
MotionManager 0x177CB0 / 0x172DD0 / 0x178440 / 0x172790 / 0x173380; ModelSugo6 0x2E6990;
MiniMap 0x21ABF0 (its distance block is the one parked func_0021A820 stops at, 97.5%: park
at once if it stops there).

## What is left per unit (untried, `tools/untried.py --list --unit`)

- Field: none. effect: 0x1D0F10 only (+ the two parked files, 42.3% / 61.8%).
- sc_ctrl: the six above (0x26D0 bytes). SceneTitle: six VU0 / FPU functions 0x580-0x1E30
  (0x29DE40, 0x29E680, 0x29F470, 0x29ECB0, 0x2A11B0, 0x2A1970).

## For the next review

- Header candidate: func_001D1480 is now C with `(u32 *, FxHdr *, u32, f32)`; its callers
  tu_00257480.c and tu_002F3C20.c keep local prototypes with their own types (same code).
- effect.c's `FxDef` typedef is now `{ int f0; u32 f4; u8 pad8[8]; FxAnim anim; }` (was pad);
  no shared header changed in this batch.
- `tools/rodata_range.py` says "keep it an extern" for items the C file itself declares
  extern, even when no other unit uses them; it could say "defined nowhere else: define in C"
  for that case (tu_003498E0's four were defined by hand, sha1 OK).
