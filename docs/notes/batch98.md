# Batch 98: staging/tu_00257480.c (harness only)

**Summary.** New staging file `staging/tu_00257480.c` for tu_00257480, text 0x257480-0x258A10
(11 functions). **10 functions MATCH, 0xA70 = 2,672 bytes; 1 parked**: func_00257A50 (0xB20)
at 99.4%, where only the stack slot of one parameter differs. The map's text range is right:
tu_00258A10 / tu_00258DC0 are not part of this unit.

The unit is a small effect helper next to effect.c:
- 64 slots D_005A4320 with alloc, free, init, step and two draw functions.
- 16 group records D_005A42E0.
- A pool of 64 vectors D_005A4B20, with its used bytes D_005A4F20.
- func_00257A50 starts the effects for a hit or weapon id from ten `.rodata` tables.

Checks (live `include/`, no `-I scratch_98/inc`):
- `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00257480.c --data`: 10/10 match.
- `tools/verify.sh staging/tu_00257480.c`: VERIFY PASS.
- `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00257480.c --variants staging/nonmatching/tu_00257480/func_00257A50.c --short`:
  99.4%, 4 bad.
- `tools/dk.sh python3 tools/loop_guards.py`: 0 functions with a constant-init guard.

Scratch is in `scratch_98/`:
- templates `t650*.c`, `t570.c`, `t710.c`, `t760.c`, `t940.c` and `ta50*.c`;
- hand variants `v*.c`;
- a header snapshot `inc/`. It is identical to the live `include/` at the end of the batch.

## Functions

| address | size | runs | result / what made it match |
|---|---|---|---|
| 0x257480 | 0xA0 | 1 | MATCH. Pool vector alloc: `QVec *v = NULL; u32 i = D_0039C6E0;`, then the first-free search loop on the global itself. `static` |
| 0x257520 | 0x70 | 1 | MATCH. Slot alloc, same form. `static` |
| 0x257590 | 0xC0 | 2 | MATCH. Slot free. `if (D_0039C6D8 >= s->idx)`: this order gives the original's `$at` compare. `static` |
| 0x257650 | 0x2F0 | ~10 | MATCH, see below. `static` (only caller 0x2588C0) |
| 0x257940 | 0x110 | 2 | MATCH. Init: byte-clear loop, then per slot `func_00118BC0(s, 0x20)` and the defaults |
| 0x257A50 | 0xB20 | 12 (+1 check) | PARKED, 99.4% (4 bad, 710 = 710 insns): stack slot only (below) |
| 0x258570 | 0x1A0 | 2 | MATCH. `if (D_0039C6DC > 2)` (spelling of the `$at` compare). It keeps t1-t3 live across `jal func_00257480`, because that function is static C defined above |
| 0x258710 | 0x50 | 2 | MATCH. Pool vector free. The parameter must be `u32 k` (`sltiu`); `if (D_0039C6E0 >= k)` |
| 0x258760 | 0x160 | 5 | MATCH. Step. `s = &D_005A4320[(int)i]` with `u32 i`: the signedness cast stops strength reduction (loop rule B). The handle update is a block with `QVec m[4]; QVec *p;` and `p = s->pos;` before the copy |
| 0x2588C0 | 0x80 | 1 | MATCH. Draw loop `for (s = D_005A4320, i = 0; i < 0x40; i++, s++)` over func_00257650 |
| 0x258940 | 0xD0 | 1 | MATCH. Same loop for the slots with a handle (func_001D3470 + func_002ECEE0) |

About 35 compile runs in all. Notes on the run counts:
- 0x257650 took about 10 runs, over the cap of 8 for a small function. Two of them only re-showed
  output already compiled.
- 0x257A50 used its 12 runs; one more run only checks that the parked file re-runs.

### 0x257650 (draw one slot: cull, packet head, matrix, func_001D1480)

- The up vector `HxVU up = D_0036C6C0;` uses batch 68's union form:
  `union { f32 a[4]; QVec q; HxV4 s; }`, with an extern of the same union type. It gives the
  whole copy plus the element copies. The queue called it a matrix template, but it is this
  vector form, already solved.
- The cull test is written out as a flag: `if (hx_clip_out(&t) && !(n->f34 & 0x20)) c = 1; else c = 0;`.
  - A cull inline that calls hx_clip_out is not expanded at depth 2. It became
    `jal hx_clip_out` (62%).
- Stack order: `QVec t;` is declared before `up`.
- Exits: nested ifs and one `return p;` (early returns gave the wrong exit).
- `int g = s->grp;` is declared and initialised first. This fixed the lq / lbu register swap in
  the prologue; declaring `n` before `up` gave 84%.
- Packet head:
  - `p += 2` once, then `m = (QVec *)(p + 2)`;
  - `q = &m[4]; p = (u32 *)(q + 1);` before `vu0CopyVector(q, (void *)0x700000C0)`.

### 0x257A50 (parked)

All code and registers match. One difference is left: the parameter pb is spilled to a 4-byte home
at 0xEC (the top of its 16-byte area). The original has a 16-byte slot at 0xE0. This is the open
residual of docs/notes/research1.md §8. The keys found, one run each:

1. `int`, not `u8`, for kind / grp / lv. A u8 gives `andi 0xFF` re-masks after the calls.
2. Declaration order for the register numbering: `e` before `fl` (s1 / s0) and `grp` before `lv`
   (fp / s7). `ok` before `pl` gives the spill order.
3. Camera matrix through a block-local pointer:
   `{ QVec *cm = ((HxCam *)D_004C4130)[i].mC0; vu0ApplyMatrix(&t, cm, pos); }`. The matrix
   address is then in a0 before &t in v1. The direct argument swaps them.
4. Bitfields of a constant-index global record, with the base kept unfolded at the use
   (`lui; addiu %lo(D+0x630); lb 0x198(v1)`):
   - write a block-local pointer `Chara *c1 = &D_00484350[1]; if (c1->b198_1)`;
   - for camera 1's flag, declare `HxCam *c2 = &((HxCam *)D_004C4130)[1];` inside
     `if (pl && !out && D_0038AC20[id] != 0x1F)`. Declared one level higher, the address is
     hoisted above the tests.
   - The direct member (and a cast view) fold the offset into `%lo`.
5. The group record create call is `fl | 0x20000000 | f` with a block-local
   `u32 f = D_0038A1A0[id].a;`. The table address is then set up before the constant.
   - All 11 orders and groupings of the direct three-term OR give one of two wrong forms: MWCC
     reorders the ORs.
6. **pl's spill slot** (see the new idiom below):
   `int p = func_0016B230(o);` in the `o != NULL` block, then
   `if (f118 == 0x3C && fAC) pl = func_0016B230(fAC); else pl = p;`.

Tried for pb, all still at 0xEC:
- `register`;
- a function-scope copy `HxFx **q = pb`;
- the b path through an inline taking `HxFx **out`;
- `pa = pb`, reusing pa for the b stores;
- one local `pp` set to pa and later to pb;
- block scopes for the int locals.

## New idioms

1. **A 4-byte stack variable at the top of its 16-byte area, where the original has it at the
   start** (research1 §8, which is still open for parameters):
   - A single named variable is spilled to its own 4-byte home. The homes are laid out top-down
     next to the other locals.
   - A value that merges two named variables at a join gets a 16-byte allocator slot at +0, like
     the `sq` spills. A merge is a copy `pl = p` on one path and another definition on the other.
   - Here, pl moved from 0xCC to 0xC0 with `int p = f(o); ... if (c) pl = f(x); else pl = p;`.
     Nothing else changed.
   - Writing the copy after the if/else instead is propagated away (no change). Writing it after
     the inner if adds a block, so the store leaves the delay slot (711 insns).
   - The same logic probably explains func_001FDAA0's spilled return value: look for a second
     variable merged into it.
2. **A record byte reached as `lui / addiu base; lb off(base)` at its use**: use a block-local
   pointer to the record, declared in the innermost block that holds the test. Declared further
   out, the `lui / addiu` is hoisted.
3. **A `vu0ApplyMatrix` operand order (a0 = matrix, v1 = &t)** for a constant matrix address:
   pass it through a block-local pointer.
4. **`flags | CONST | table[i]` with the table address set up first**: load the table word into
   a block-local first. No operand order of the plain expression does it.

## Parked

| function | best | diff class | file |
|---|---|---|---|
| func_00257A50 (0xB20) | 99.4% (4 bad, 710 = 710) | stack slot only: parameter pb at 0xEC, original 0xE0 | `staging/nonmatching/tu_00257480/func_00257A50.c` |

The parked file is a `--variants` file run against the staging file. Its head has the
`HX_APPLY` macro. The re-run command is in its header.

## Promotion list

- `config/units.csv`: add `tu_00257480,c,0x257480-0x258A10,,,` between the `ItemModel,...` row and
  the `tu_0027C110,...` row.
  - No C-emitted data: `rodata_range.py --staging staging/tu_00257480.c` says "its C functions
    use no .rodata".
  - All tables and data are extern, so the rodata / data / sdata columns stay empty.
- Data of the unit, for the map; refs.py shows all of it used only by this unit:
  - `.rodata` 0x389D80-0x38AD40: ten extern const tables of func_00257A50, 0x83 rows each.
  - `.data` 0x36C6C0-0x36C6D0 holds only D_0036C6C0, the `{0, 1, 0, 0}` up vector.
    file_map.csv's row 0x36C6C0-0x36C708 also covers D_0036C6D0 / D_0036C6F0. Those are used by
    tu_0025A2A0 (func_0025BE90, func_0025C020, func_0025C1A0).
  - `.sbss` 0x39C6D4-0x39C6F0: D_0039C6D4 .. D_0039C6E0 are used; 0x39C6E4 .. 0x39C6EC have no
    references.
  - `.bss` 0x5A42E0-0x5A4F60: D_005A42E0[16], D_005A4320[64], D_005A4B20[64], D_005A4F20[64].
- Linkage (from refs.py):
  - `static`: func_00257480, func_00257520, func_00257590, func_00257650. All their callers are
    in this unit.
    - 0x258570 needs func_00257480 static.
    - func_00257520's only caller is the parked asm 0x257A50. The harness compiles it as an
      unreferenced static and it matches, so MWCC emits it. In the build the asm `jal` relocates
      against the local symbol (guide §6, static callee with asm callers).
    - If the build drops it after all, remove `static`. Its own code is the same.
  - Global:
    - func_00257940, func_00258710, func_00258760, func_002588C0, func_00258940: called from
      effect.c;
    - func_00257A50, func_00258570: called from tu_001B2E80.
- Header and prototype notes:
  - effect.c line 229 declares `void func_00258710(int k);`. The definition needs `u32 k`
    (`sltiu`). Change effect.c's prototype, or move all of effect.c's prototypes of this unit
    (lines 178, 190, 229, 246, 289) into a new `include/tu_00257480.h`.
  - effect.c line 1443 has `func_002ECDB0(int idx, Fx50 *v)`. This unit passes a 4 x 4 matrix
    and declares it `(u32 idx, void *m)`. Reconcile the two when tu_002ECBE0 gets a header.
  - func_002ECC40 takes a `u8` first parameter; func_00235B70 takes `int k`.
  - Chara byte 0xD4 is read as a byte (macro `HX_D4`). types.h could get `u8 fD4` inside its
    `pad0D0`.
  - HxCam is a local view of types.h's Rec240 `D_004C4130[]`, with the view-clip matrix at 0xC0.
    Camera 1's flag byte at 0x230 is MotionManager.h's D_004C45A0.
  - HxFx is effect.c's FxN2 (0x120). HxSub is the part of its FxSub at f18 that is used here.

## Unit boundary

- Start: ItemModel.c ends at 0x257480 (its `__FILE__` unit in file_map.csv).
- End stays 0x258A10. tu_00258A10 and tu_00258DC0 use none of this unit's data. They use
  tu_0025A2A0's `.bss` D_005A4FF0 / D_005BD9C0, which tu_00259330, tu_002595C0, tu_00259B30 and
  tu_0025A0E0 share. They belong with that group, not here.

## What remains

Nothing in the unit except the parked func_00257A50. Next step: promote with the row above. In
the build, 0x257A50 goes back to its INCLUDE_ASM line, and the parked file moves to
`nonmatching/tu_00257480/`.

## For the next review

- **research1 §8 has a lead.** See new idiom 1: a merge of two named variables gives the 16-byte
  slot. It fixed a local here, but not the parameter. Worth a guide line and one more try on
  func_001FDAA0 / func_002B9B40.
- The queue item called 0x257650's template a matrix. It is the vector union, already solved.
- Cap: 0x257650 took about 10 runs against the cap of 8.
- refs.py crashed once mid-batch with FileNotFoundError on `asm/matchings/...`, while batch 97
  was regenerating `asm/`. Re-run later, it worked. Harness agents should expect this while a
  build runs.
- file_map.csv's `.data` row for tu_00257480 (0x36C6C0-0x36C708) reaches into tu_0025A2A0's data.
