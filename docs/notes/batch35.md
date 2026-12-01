# Batch 35 - effect.c into the real build (Job A), then 12 more functions (Job B)

Verify: `tools/dk.sh python3 tools/mwcc_try.py src/effect.c --short --data` -> `119/119 match`,
exit 0, no data items; `tools/dk.sh ninja` -> OK line; `tools/dk.sh ninja progress` -> 9.651%
(213,776 / 2,215,120 bytes; 908 / 4974 functions), effect 119/163, 26,608 / 52,528 bytes.

## Job A - staging/effect.c -> src/effect.c

- Batch 34 (interrupted, no notes) reconstructed from the diff in `docs/notes/batch34.md`: 17
  functions added (the 0x130 / 0x140 group and both static chains), nothing new parked.
- `src/effect.c` = the staging file (107 functions in C); `staging/effect.c` deleted. After the
  swap: OK line, 9.443% (209,168 bytes; 896 functions) = 790 + 106 as expected.
- The five `#if 0` attempts moved to `nonmatching/effect/` (re-scored in the real file):

  | function | score now | residual |
  | --- | --- | --- |
  | func_001C7E30 | 87.7% (103 bad, 523 / 530) | loop-exit label padding: one extra nop per rolled loop |
  | func_001C9D30 | 35.9% (26 bad) | blocked by func_001C7E30 (MATCH in batch 30 with it static C) |
  | func_001CCD70 | 83.6% (12 bad), plain form | register colouring of one temp; the batch-32 87.7% form passed the old flags as a 2nd argument and no longer compiles since func_001CC4A0 is prototyped C (81.0% through a function-pointer cast). Lead, not tried: make func_001CC4A0 static (its only caller is 1CCD70) |
  | func_001CF3D0 | 86.8% (9 bad) | empty default-return block vs v0/v1 colouring |
  | func_001D3110 | 41.2% (37 bad) | local vector copied twice from its .data template (1D3230 / 1D3350 same family) |

- Rodata: none needed (the C still emits no data items; harness and build agree).
- Headers (after each change all 50 `src/*.c` pass `mwcc_try.py --data`, build OK):
  - new `include/effect.h`: func_001CDB60, 1CE350, 1CE480, 1CEF70, 1CF060, 1CF140, 1CF1F0 (new
    from batch 34: 4 asm units call it), 1CFB80 (SecretsScene.c), 1CFCC0, 1D1F60, 1D2E10; in Job B
    + 1CEB30, 1CECA0, 1CEE10. Record types stay in effect.c; `struct Fx5765A0;` / `struct FxN2;`
    tags only (effect.c typedefs got the tags). SecretsScene.c casts its blocks:
    `func_001D1F60((struct Fx5765A0 *)D_00582EB0, 0x30)` (4 calls), tu_00151020.c
    `func_001CEE10((struct FxN2 *)&D_0057E7D0[...], ...)`; both still match. Local copies
    removed from SecretsScene.c (1CFB80, 1D1F60) and tu_00151020.c (1CF140, 1CEF70, 1CEB30,
    1CEE10). tu_00151020.c keeps `func_001CE7B0` (asm, single copy).
  - `include/macros.h`: `SCE_VIF1_SET_UNPACK` (from effect.c) and `SPR(T, ofs)` in `#ifndef SPR`.
    Local `SPR` removed from effect.c, SecretsScene.c, tu_00151020.c (all three now include
    macros.h). Nine units keep an identical local copy (Bullet, Field, MotionManager, Stage,
    StgTexture, im_manager, saveload, sc_ctrl, tu_0016E9E0); sc_ctrl.c includes macros.h and then
    redefines SPR with the same text - MWCC accepts it (sc_ctrl.c passes, untouched).
  - effect.c includes `ModelManager.h` (its local `func_001C5C10` line removed).
- `staging/sc_ctrl.c`: a snapshot taken before the first header change
  (`scratch_batch35/snap/sc_ctrl.c`) gives byte-identical harness output (exit 1, its own
  in-progress diffs) with the old and the new headers, after every change. The batch-36 version
  committed later (21dd85b) has dropped its local SPR and relies on macros.h: 79/79 match, exit 0
  with the new macros.h; with the old one it does not compile (SPR undefined).

## Job B - 12 attempted, 12 matched, 4,608 bytes

All priority items of the brief were already done by batch 34, so the next smallest non-parked
functions under 0x500 were taken, in sibling groups.

| addr | size | VU0 | result | runs | notes |
| --- | --- | --- | --- | --- | --- |
| 0x1CCEA0 | 0x160 | no | MATCH | 1 | `func_0025C1A0();` then 10x `FX_DRAW_GRP(w, k)` (1CD4E0 as a macro) |
| 0x1CD000 | 0x1C0 | no | MATCH | 1 | same, 13 groups |
| 0x1CD1C0 | 0x1C0 | no | MATCH | 1 | same, 13 groups, other order |
| 0x1CD380 | 0x160 | no | MATCH | 1 | same, 10 groups |
| 0x1CE200 | 0x150 | no | MATCH | 1 | `fx_tex_clr` / `fx_res_set` loops, two `fx_res_set(k, D); func_001CF4E0(k);` blocks |
| 0x1CEB30 | 0x170 | lq/sq | MATCH | 2 | new pooled record (func_001D1B40) + `FX_VIEW_COPY` + `FX_LINK2` |
| 0x1CECA0 | 0x170 | lq/sq | MATCH | 2 | 1CEB30 with b to fF8 |
| 0x1CEE10 | 0x160 | lq/sq | MATCH | 4 | caller-owned record; needs func_001CDAA0 `static` (flags in t1 across it); idiom 1 |
| 0x1D0610 | 0x180 | no | MATCH | 1 | `FX_PKT_GRP` x3 + `FX_CAM_GRP(5)` (the 1D0C00 camera block as a macro) |
| 0x1D0790 | 0x1B0 | no | MATCH | 1 | sibling |
| 0x1D0940 | 0x1A0 | no | MATCH | 1 | sibling |
| 0x1CB580 | 0x160 | no | MATCH | 5 | sorted insert into FxHdr.d; if/else (main body first), decl order tail, p, head; idiom 3 |

10 compile-compare runs (5 whole-file, 3 `--variants` - one of them `--short` -, 2 `-f --diff`).
Bytes matched per run: R1 1,936 (five functions), R5 2,320 (six), R10 352; 4,608 / 10 = 461
bytes per run. 8 matched on their first compile, 2 more (1CEB30 / 1CECA0) with 1CEE10's fix.

New in effect.c: `static` func_001CDAA0 (callers only in effect.c: 1CD5A0 / 1CE5A0 asm, 1CEB30 /
1CECA0 / 1CEE10); FxN2 `f3C`, `fF0`, `fF8`; FxSub bit fields `f2AC_1` / `f2AC_2`; externs
`D_0057EA24[]`, `D_0057EA30[]`, `D_004E2E38[]`; `void func_0025C1A0(void)`; macros `FX_DRAW_GRP`,
`FX_PKT_GRP`, `FX_CAM_GRP`, `FX_VIEW_COPY`, `FX_LINK2`; `fx_tex_clr` moved up next to
`fx_res_set`.

## New idioms (also in guide section 6, "effect (batch 35)")

1. *Index register picked by a repeated SPR read*: an `int k = SPR(int, 0x150)` local for
   `f50[k ^ 1]` / `f50[k]` put k in a0 (20 bad); the SPR read written twice (CSE'd) gave a1:
   ```c
   vu0CopyMatrix(h->f50[SPR(int, 0x150) ^ 1].m, h->f50[SPR(int, 0x150)].m);
   ```
2. *A flags parameter kept in a t-register across a call* = the callee is a same-file static
   function defined before (0x1CEE10 across func_001CDAA0; guide "static callee keeps registers").
3. *Consecutive narrowing scans* `for (; p; p = p->next) if (...) break;` - each loop's own guard
   is the only NULL test; an extra `if (p != NULL)` around one adds a second `beqz` (0x1CB580).

## What remains in effect.c

44 functions in asm, 25,920 bytes; 7 of them parked (0x1C7E30, 0x1C9D30, 0x1CCD70, 0x1CF3D0,
0x1D3110 with files in `nonmatching/effect/`; 0x1D3230 / 0x1D3350 same family, untried). Leave:
0x1C9FE0 (0x5A0, also keeps v0 across func_001C7E30), 0x1CDD10 (0x4F0, 16 calls), 0x1D0F10
(0x570). Next by size: 0x170 0x1CE7B0 (VU0), 0x1CCC00; 0x180 0x1CE5A0; 0x190 0x1C75D0, 0x1CF4E0,
0x1CF6C0, 0x1D2970; 0x1A0 0x1CA730; 0x1B0 0x1CA580; 0x1C0 0x1C6EF0, 0x1CB770, 0x1CD8E0, 0x1D2130.
Cheap lead: 0x1CCD70 with func_001CC4A0 made static.

Static chains: chain 1 (func_001C7B10 / 1C7D40 static C, 1C7E30 parked) -> 0x1C9D30 blocked by
1C7E30. Chain 2 complete (1CB930, 1CBB90, 1CBF50, 1CC1C0, 1CC290, 1CC370 static; 1CC4A0 C, its
only caller 1CCD70 parked). Chain 3 complete (1C87A0, 1C8A70, 1C8C70, 1C8CF0, 1C9260 static;
1C9DC0 C). Other statics: 1D2B00, 1D2BA0, 1CDAA0.
