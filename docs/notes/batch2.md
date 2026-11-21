# Batch 2 — FlagModel, BriefingCmnParts, sc_sysmsg, RelayCamera, SecretsScene, StateDemo

Date: 2026-11-21. Compiler/flags: harness defaults from `config/compiler.txt`
(`-O4,p -flag no-tailcall -flag no_branch_likely -str readonly -flag divbyzerocheck`); no pragmas
in the new files. **[V]** = checked with the harness or a script, **[I]** = inference.
Read `docs/notes/pilot1.md` first; this file only adds what is new.

## 1. Result

| unit | matched | bytes matched | harness summary line [V] |
| --- | ---: | ---: | --- |
| FlagModel.c 0x2EBD50–0x2EC250 | 8/8 | 1280/1280 | `<defaults> 8/8 match` |
| BriefingCmnParts.c 0x31DD00–0x31DDD0 | 3/3 | 208/208 | `<defaults> 3/3 match` |
| sc_sysmsg.c 0x2486C0–0x2488C0 | 2/2 | 512/512 | `<defaults> 2/2 match` |
| RelayCamera.c 0x343710–0x343F40 | 9/13 | 944/2096 | `<defaults> 9/9 match` (4 parked, untagged) |
| SecretsScene.c 0x1FA130–0x1FACE0 | 16/20 | 1616/2992 | `<defaults> 16/16 match` (4 parked) |
| StateDemo.c 0x1C5F00–0x1C6780 | 11/11 | 2176/2176 | `<defaults> 11/11 match` |
| **total** | **49/57** | **6736/9264 (73%)** | all exit 0, no `MATCH*` |

Data check [V]: every string literal byte-checked against the ELF at the unit's address
(`scratch_batch2/datachk.py`, a copy of `scratch_pilot/objdata.py` that takes `-D` flags).
With `-DDEFINE_DATA` the .data tables of FlagModel (0x36D830) and StateDemo (0x364A80) are
defined in the file and their bytes found at exactly those addresses; the code still matches
with the define. StateDemo's jump table (0x377E80, 26 entries) checked entry by entry against
the original minus the function address (`scratch_batch2/jtchk.py`) — 0 differ.

### Per function

"runs" = harness runs for that function (a run can hold several variants).

| address | size | result | runs | data it emits / uses |
| --- | --- | --- | ---: | --- |
| 0x2EBD50 | 0x90 | MATCH | 1 | sbss 0x39C750; bss 0x5CEBB0, 0x5CFA10 |
| 0x2EBDE0 | 0xA0 | MATCH | 2 | same |
| 0x2EBE80 | 0x100 | MATCH | 1 | **emits .rodata 0x38F4D8 "FlagModel.c"** (2 uses, 1 copy); .data 0x36D830 u16[15][2]; sbss 0x39C750; bss 0x5CFA10 |
| 0x2EBF80 | 0xF0 | MATCH | 3 | bss 0x5CFA10 |
| 0x2EC070 | 0xB0 | MATCH | 3 | bss 0x5CFA10 |
| 0x2EC120 | 0xA0 | MATCH | 1 | bss 0x5CFA10, 0x5CEBB0; sbss 0x39C750 |
| 0x2EC1C0 | 0x40 | MATCH | 1 | bss 0x5CFA10 |
| 0x2EC200 | 0x50 | MATCH | 1 | bss 0x5CEBB0 |
| 0x31DD00 | 0x50 | MATCH | 1 | **emits .rodata 0x398B80 "BriefingCmnParts.c"**; bss 0x5EC5DC |
| 0x31DD50 | 0x20 | MATCH | 1 | bss 0x5EC5DC |
| 0x31DD70 | 0x60 | MATCH | 1 | bss 0x5EC5DC |
| 0x2486C0 | 0x20 | MATCH | 1 | bss 0x4C7868 (not owned, see 4) |
| 0x2486E0 | 0x1E0 | MATCH | ~10 | **emits .rodata 0x389C88 "sc_sysmsg.c"**; bss 0x4C7868 |
| 0x343710 | 0xF0 | parked 96.6% | ~12 | – |
| 0x343800 | 0x1A0 | parked 92.1% | 4 | – |
| 0x3439A0 | 0x50 | MATCH | 1 | **emits .rodata 0x3995F0 "RelayCamera.c"**; bss 0x5F33E0 |
| 0x3439F0 | 0x20 | MATCH | 1 | bss 0x5F33F8 |
| 0x343A10 | 0xF0 | parked 37.5% (VU0) | 3 | – |
| 0x343B00 | 0x20 | MATCH | 1 | – |
| 0x343B20 | 0x20 | MATCH | 1 | bss 0x5F33E0 |
| 0x343B40 | 0x60 | MATCH | 1 | – (float constants via lui/ori, no data) |
| 0x343BA0 | 0x100 | parked 55.2% (VU0) | 4 | – |
| 0x343CA0 | 0x60 | MATCH | 2 | bss 0x5F33E0 |
| 0x343D00 | 0x60 | MATCH | 1 | bss 0x5F33E0; sbss 0x39C7F0 |
| 0x343D60 | 0x1C0 | MATCH | 3 | bss 0x5F33E0; sbss 0x39C7F0 |
| 0x343F20 | 0x20 | MATCH | 1 | sbss 0x39C7F0 |
| 0x1FA130 | 0x70 | MATCH | 1 | **emits .rodata 0x37BAE8 "SecretsScene.c"**; bss 0x582DE0/EB0/FD0 |
| 0x1FA1A0 | 0x40 | MATCH | 1 | bss 0x582EB0, 0x582FD0 |
| 0x1FA1E0 | 0x30 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA210 | 0xA0 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA2B0 | 0xC0 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA370 | 0x100 | MATCH | 4 | bss 0x582DE0 |
| 0x1FA470 | 0x70 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA4E0 | 0x70 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA550 | 0x30 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA580 | 0x50 | MATCH | 2 | bss 0x582DE0 |
| 0x1FA5D0 | 0x10 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA5E0 | 0x80 | parked 75.9% | ~6 | – |
| 0x1FA660 | 0x20 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA680 | 0x80 | MATCH | 1 | bss 0x582DE0 |
| 0x1FA700 | 0x40 | MATCH | 2 | – |
| 0x1FA740 | 0x40 | MATCH | 2 | – |
| 0x1FA780 | 0x70 | parked 8.3% | 3 | – |
| 0x1FA7F0 | 0x80 | MATCH | 2 | – |
| 0x1FA870 | 0x210 | parked, VU0, not attempted | 0 | – |
| 0x1FAA80 | 0x260 | parked, VU0, not attempted | 0 | – |
| 0x1C5F00 | 0x10 | MATCH | 1 | sbss 0x39C516 |
| 0x1C5F10 | 0x30 | MATCH | 2 | sbss 0x39C517 |
| 0x1C5F40 | 0x50 | MATCH | 1 | **emits .rodata 0x377E70 "StateDemo.c"**; sbss 0x39C510 |
| 0x1C5F90 | 0x30 | MATCH | 1 | sbss 0x39C510 |
| 0x1C5FC0 | 0x50 | MATCH | 1 | sbss 0x39C510 |
| 0x1C6010 | 0x4C0 | MATCH | ~9 | **emits .rodata 0x377E80 jump table (0x68, align 16)**; .data 0x364A80 DemoPair[19]; sbss 0x39C517 |
| 0x1C64D0 | 0x10 | MATCH | 1 | sbss 0x39C515 |
| 0x1C64E0 | 0x30 | MATCH | 2 | sbss 0x39C514, 0x39C516 |
| 0x1C6510 | 0x250 | MATCH | 1 | sbss 0x39C514/515 |
| 0x1C6760 | 0x10 | MATCH | 1 | – |
| 0x1C6770 | 0x10 | MATCH | 1 | – |

About 100 harness runs in total; 35 of 57 functions matched on the first compile.

### Parked (best attempt kept under `#if 0` in the file)

| function | best | residual |
| --- | --- | --- |
| 0x343710 | 96.6% (2/58) | `x \| y<<16` OR has swapped operands. Sony operand order (`SCE_GS_SET_XYZ`) gives the right ORs but schedules x+w before y+h and swaps the s1/s5 parameter registers (41%). y-term-first macro fixes schedule/registers, flips the ORs. |
| 0x343800 | 92.1% (8/101) | same OR flip; plus the CSE'd sums x+w/y+h land in s6/s7 swapped (Sony order gets those right, 77%) |
| 0x343A10 | 37.5% | VU0 inline asm (ApplyMatrix + AddVector bodies), see 2.10 |
| 0x343BA0 | 55.2% | VU0 inline asm (UnitMatrix + vcallms 0x70 rotation); original forwards just-stored r->pos/r->mat, mine reloads; angle GPR t1 vs v1 |
| 0x1FA5E0 | 75.9% (7/29) | 0/1 index from a two-armed if/else is always if-converted (xor+sltu) by our compile; the original keeps branches into a0 |
| 0x1FA780 | 8.3% (logic complete) | 16-byte scratchpad copies: original uses an address register + a2 temp (`addiu a1,s0,0x10; lq a2; sq a2,0(a1)`), struct assignment gives `lq v1; sq v1,0x10(s0)` |
| 0x1FA870, 0x1FAA80 | not attempted | long hand-padded VU0 asm (vnop, vsqrt, vdiv, cfc2.ni $vi22); structure written down in the file |

## 2. New idioms (relative to pilot1.md)

1. **`for (i = 0, p = D; ...)` vs `p = D; for (i = 0; ...)`**: the init order decides whether
   `daddu sN, zero, zero` lands between `lui`/`addiu` of the pointer (0x2EC070, 0x2EBF80). Together
   with pilot idiom 7 (pointer declared before `i`). Measured: 8 forms, 2 match.
   ```c
   FlagSlot *s; int i;
   for (i = 0, s = D_005CFA10; i < 4; i++, s++) { ... }
   ```
2. **A fully unrolled small loop over a global array needs a pointer IV** to get one base register
   with offsets (`sw 0x48($a0)`); `D[i].x = ...` gives a new `lui` per store (0x2EBDE0).
3. **`T *const r = &global;` keeps the address in a register**; a plain `T *r = &global;` is
   constant-propagated and every `r->x` before the first loop becomes `%lo(D+ofs)` (0x2486E0,
   ~8 variants until found). A plain pointer *did* work in 0x343CA0 / 0x343D60 (float fields), so
   try both.
   ```c
   SysMsgRes *const r = &D_004C7868;   /* r->buf = h; r->p4 = ... all via s0 */
   ```
4. **A local for an inner-array base** (`PackEntry *e = h->e;`) shows up as its own register
   (`addiu a0, v0, 4`) used for the later loads (0x2486E0).
5. **`&&` grouping changes branch targets**: `a && (b && c)` makes every failing test jump straight to
   the return; `a && b && c` makes the first one jump to the second test (0x1FA580).
6. **if / else-if with a shared fall-through `return 1`** (0x1FA7F0):
   ```c
   if (p->f118 == 0x3C) { if (!q) return 1; if (q->f14E >= 2) return 0; }
   else if (p->f185 == 0x17 && p->f14E >= 2) return 0;
   return 1;
   ```
7. **Float compares: write the operand order of the `c.cond.s`.** `t < 12.0f` → `c.lt.s t,12; bc1f`.
   `t > 188.0f` became `c.le.s t,188; bc1t`; the original `c.lt.s 188,t; bc1f` needs
   `188.0f < t`. A boolean `xori 1` after `c.le.s a,b` is `return !(a <= b);` (0x343D60, 0x1FA370,
   0x1FA5E0 `0.0f < x`).
8. **Statement order of independent stores/computations matters even when the scheduler reorders
   them**: it decides temp/lui register assignment. 0x343D60 needed `w = ...; h = ...;` before
   both `x += ...; y += ...;`; 0x1FA370 needed `t2, t0, t1`; 0x1C64E0 needed the `% 3` statement
   before `flag = 1` although the flag is stored first; 0x1C6010's tail needed one specific order of
   six global stores (8 orders tried in one run, 1 matched).
9. **`x ? 1 : 0` vs `x != 0`** for a 1-bit field store swaps load registers (0x1C5F10):
   `D_004E18F0.b1 = D_0039C517 ? 1 : 0;`
10. **Index vs element pointer**: `k = rand() % 19; tbl[k].a / tbl[k].b` fixed all loop registers of
    0x1C6010 where `DemoPair *e = &tbl[...]` did not.
11. **switch whose case 0 and the initialiser both set the value**: `st = 0; switch (a) { case 0:
    st = 0; break; ...}` gives `v1 = 0` in the bounds-check delay slot and a `b join` stub for case 0
    (0x1C6010). `default: st = 0` or `case 0: break;` alone do not.
12. **Inline asm works in MWCC** [V]: GCC-style `__asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a),
    "f"(b))` reproduces `min.s` exactly (0x1FA700/740; `MIN()` gives c.lt + branches). VU0
    mnemonics (`lqc2`, `vmulax.xyzw $ACC, $vf1, $vf5x`, `vcallms`, `qmtc2.ni`) assemble to the same
    words in both `__asm__("...")` and `asm { }` blocks. BUT MWCC optimises across and inside them:
    it schedules C code into the asm, folds `0(%0)` + base+offset into `0x1C0($a2)`, and replaces
    `sqc2 vf6,(a2); lqc2 vf1,(a2)` with `vmove`. In `asm { }` blocks C parameter names must not be
    register names (`v0`, `v1`, `a0` were taken as registers). VU0 functions remain expensive.
13. **`__attribute__((aligned(16)))` is honoured** [V]: a 16-byte aligned struct is copied with one
    `lq`/`sq` and changed the parameter register order of 0x343BA0 to the original's.
14. **Stack arguments 9+ are stored with `sd`** even for `int` (0x31DD70). A `u8` parameter of the
    callee makes the caller emit `andi 0xFF` on that argument; a `u8` parameter of *our* function
    is re-masked inside it — if the original compares a raw `a0`, the parameter is `int` (0x1FA5E0).
15. **Small globals that are `lui`-addressed** (0x5EC5DC, 0x4E2DC0..., 0x4C7844, 0x4E2F70) must be
    declared as incomplete arrays (`extern int D_004E2DC0[];`) or members of a big struct; a plain
    `extern int` goes gp-relative. Seen often: these are words inside big game-state blocks.
16. **`% constant` stays a real `div`/`divu`** with the constant in a register and no zero check
    (`(x + 1) % 3`, `rand() % 19`) — natural, nothing to do.
17. **Signed `n % 8` / `n >> 3` bit-array test** compiles to the `bgez/andi/beqz/addiu -8/sllv/andi
    0xFF` sequence: `flags[n >> 3] & (u8)(1 << (n % 8))`.

Unchanged from pilot1 and re-confirmed: idiom 12 (cast on the base keeps the member offset in the
load: `((SecretScene *)&D)->e[i].f20`, `((GameState *)&D)->chara[a].f2C`), switch case order from the
compare chain (0x1C6510, two nested switches, matched first try), the `ready_4E5BCE` and Mode-block
code from StateInitialize.c (reused verbatim in 0x1C6510).

## 3. Types and prototypes other units will need

- **Model (0x30) / ModelInst (0x170)** = pilot's `HorseModel`/`HorseInst`: they are generic, used by
  FlagModel too with the same functions (`func_00148500` init, `func_001486C0(file, Model*, u64
  tex)` setup, `func_00148740` release; `func_0014FC20/FC80(inst,int)/FD20/func_00150070(inst,
  model)`). ModelInst: `+0x160 int`, `+0x168 s8 used:1`. Rename in the shared header.
- **PackHeader** `{ u32 count; {u32 ofs; u32 size;} e[]; }` — packed resource files loaded from
  LINKDATA; sub-tables are bare `{ofs,size}` arrays; offsets relative to the table start
  (sc_sysmsg 0x2486E0, RelayCamera 0x343BA0 `buf + e[0].ofs`).
- **func_001077F0(void *tex, int vram, int cbp)** returns a `u64` handle (FlagModel, StateInitialize);
  `func_00102FD0(int)` brackets it (0 before, 1 after; probably DMA/VSync lock).
- **Camera (0x240)** at 0x5F31A0: `+0x1C0 eye[4]`, `+0x1D0 at[4]`, floats at 0x1F8..0x22C
  (0x343B40 writes 153.6, 44.8, 2212.8, 2066.4, 1868.77, 1958.37, 22.4). `D_0039C4C0` = current
  camera pointer (184 refs), `func_0017A1F0(cam)`, `func_00179EC0(cam)` init.
- **SecretScene (0xD0)** at 0x582DE0: `mode` (0/1/2 variant, 3 idle), `dt, t0, t1, t2, tend`
  floats at 8..0x18, `step` u32 0x1C, `p28/p2C` Chara*, `buf` 0x30, u8 flags 0x44/0x45, `e[2]`
  (0x30 each, float at +0x20) at 0x70. Passed to `func_0025xxxx` per-mode handlers.
- **Chara** (big object): `+0x118 int kind (0x3C special)`, `+0x14E u8`, `+0x185 u8`, `+0x28C Chara*`.
- **Game state block at 0x4DEAB0**: `chara[]` stride 0xEC (`+0x2C u8`), bit array at `+0x2144`;
  words 0x4E2DC0/C4/C8/DC/F0, 0x4E2E38, 0x4E2F70 (flags; bits 0x1, 0x2, 0x10, 0x200, 0x800000,
  0x2000000 used), 0x4E2F7C, 0x4E2FA8. Byte flags 0x4E18F0 (u8 bitfield, bit 1), 0x4C4360 (s8
  bitfield, bit 1), 0x58DE23 / 0x58E0B3 (u8, bit 2).
- **GS helpers**: `SCE_GS_SET_SCISSOR` (Sony order) matched in 0x343800's scissor part;
  `GS_X(x) = (x << 4) + 0x7000`, `GS_Y(y) = (y << 4) + 0x7900`; `SCE_GS_SCISSOR_1 = 0x40`.
  `func_00106170()/func_00106210(p, z)/func_001062E0(p)` and `func_001051D0/105510/105670/105490`
  are packet open/fill/close pairs.
- **fminf via `min.s`** inline asm helper (2.12) — add to the shared header next to `MIN`.
- **Scratchpad**: LCG seed at 0x7000015C (`seed = seed * 0x41C64E6D + 12345; (seed >> 16) & 0xFFFF`);
  vectors at 0x700000C0 / 0x70000130; work area 0x700006E0..0x7000073F (SecretsScene VU0 code).

## 4. Data ownership notes

- sc_sysmsg's `D_004C7868` (0xE0) is read by code 0x246170–0x2480EC, i.e. *before* this unit's start:
  either the unit starts earlier than file_map says or the object is a shared global [V refs, I
  conclusion]. Owned for sure: .rodata 0x389C88.
- BriefingCmnParts .bss 0x5EC5DC is a 4-byte object addressed absolutely, between other 4-byte
  absolute objects (0x5EC5D8 used by 15 places in other units, 0x5EC5E0.. by the next unit) — so in
  the original these were not small data; how MWCC put a 4-byte object in .bss is open
  (`#pragma`/`-sdatathreshold` per file?) [I].
- RelayCamera `D_0039C7F0` and all StateDemo .sbss (0x39C510..517) are referenced only inside their
  unit → static candidates [V gpref].
- SecretsScene bss 0x582DE0..0x5830F0 = 0xD0 + 2×0x120 exactly; all references inside the unit [V].

## 5. Name suggestions (not applied)

| address | suggestion | confidence | why |
| --- | --- | --- | --- |
| 0x2EBD50 / 0x2EBDE0 | `FlagModel_Init` / `FlagModel_Exit` | high | init/free of 4 slots + 10 instances |
| 0x2EBE80 | `FlagModel_Load(type, wait)` | high | loads texture+model of flag type 0..14 |
| 0x2EBF80 | `FlagModel_Setup` (upload pending) | medium | uploads textures, sets models up, returns 1 |
| 0x2EC070 / 0x2EC120 | `FlagModel_Cancel` / `FlagModel_Release` | medium | |
| 0x2EC1C0 / 0x2EC200 | `FlagModel_GetModel(type)` / `FlagModel_AllocInst()` | high | |
| 0x31DD00 / DD50 / DD70 | `BriefingCmnParts_Load / _Free / _Draw(8 args)` | medium | |
| 0x2486E0 / 0x2486C0 | `SysMsg_Load` / `SysMsg_Free` | high | loads BNS 0x25 and fixes up 34+17 pointers |
| 0x343710 / 0x343800 | `RelayCamera_DrawFrame(x,y,w,h,z)` / `RelayCamera_DrawWindow(x,y,w,h)` | medium | GS sprite + scissor |
| 0x3439A0 / 0x3439F0 | `RelayCamera_Load` / `RelayCamera_Free` | high | BNS 0x36 |
| 0x343BA0 | `RelayCamera_Start(pos, key, angle)` | medium | |
| 0x343CA0 | `RelayCamera_Update(dt)` (returns t < 200) | medium | |
| 0x343D60 | `RelayCamera_Draw` | medium | window grows during t<12, shrinks after 188 |
| 0x1FA130 / 0x1FA1E0 | `SecretsScene_Load` / `SecretsScene_Free` | high | BNS 0x891 |
| 0x1FA210 / 0x1FA2B0 / 0x1FA370 / 0x1FA470 | `SecretsScene_Start(a, b, mode)` / `_End` / `_Update(dt)` / `_Draw` | medium | per-mode dispatch to 0x25xxxx |
| 0x1FA700 / 0x1FA740 | `MinRange_xxx(obj)` | low | min of two float queries |
| 0x1C6010 | `StateDemo_PickDemo(two_players)` | medium | random pair of characters, stage from table |
| 0x1C6510 | `StateDemo_Update` | medium | state-machine like StateInitialize |
| 0x1C5F40 / 0x1C5F90 / 0x1C5FC0 | `StateDemo_LoadLogo / _FreeLogo / _DrawLogo` | low | BNS 10, drawn at (300,16) |

## 6. Open compiler questions — new evidence

| question | answer | evidence |
| --- | --- | --- |
| `-O3,p` vs `-O4,p` | **first evidence for `-O4,p`** | Every function of all six units matches with `-O4,p`; with `-O3,p` two StateDemo functions fail [V]: 0x1C5F10 (7 bad; all 4 C variants tried fail under -O3,p) and 0x1C6010 (30 bad; none of ~30 variants from 8 scratch files matches under -O3,p). The other 47 matched functions are identical under both. Not a proof (some other C could match -O3,p), but the first discriminating sample. |
| `-inline` | `-inline auto` wrong (again) | breaks 3 RelayCamera, 1 SecretsScene, 1 StateDemo function [V] |
| char signedness | no new evidence | all new code uses explicit `u8`/`s8`; `-char unsigned` changes nothing [V]. The 0x4C4360 flag is read with `lb` (signed), 0x4E18F0/0x58DE23 with `lbu`, so both signednesses exist as declared types. |
| enum size | no evidence | no enum-typed values found |

## 7. What slowed me down

1. **Register/schedule-only residuals** (OR operand order, s-register swaps, lui temp assignment):
   about 60% of all runs went into five functions (0x343710/800, 0x2486E0, 0x1FA5E0, 0x1C6010).
   Batching 4–8 variants per run (scripts in `scratch_batch2/*_v*.c`) made it bearable; a permuter
   would do this unattended.
2. **VU0 inline asm**: matching needs the original helper forms; MWCC optimises inside asm. Park on
   sight unless the asm is tiny (`min.s`).
3. **Reading branch targets / gp offsets** — solved with `scratch_batch2/b2dis.py` (annotated
   disassembly: gp-relative and lui-pair addresses, strings, float constants, jal names, branch
   targets). Worth promoting to `tools/`.
4. **`lui`-addressed small globals** (2.15) cost one round each time before I recognised them.

## 8. Files

- `staging/FlagModel.c`, `staging/BriefingCmnParts.c`, `staging/sc_sysmsg.c`,
  `staging/RelayCamera.c`, `staging/SecretsScene.c`, `staging/StateDemo.c`.
- Scratch (git-ignored, `scratch_batch2/`): `b2dis.py` (annotated disassembler), `d.sh`
  (harness wrapper printing only differing lines), `datachk.py`, `jtchk.py`, `hexd.py`, `f32.py`
  (float32 → shortest literal), all variant files, `log.txt`.
