# Batch 154 — tu_002E9440 from scratch (harness only)

Queue item 154: a new staging file `staging/tu_002E9440.c` for the file map's row
0x2E9440-0x2EBD50 (41 functions, all under 0x400 bytes), check both ends of the unit.

**Result: 39 / 41 MATCH** in the harness against the live `include/` (`tools/verify.sh
staging/tu_002E9440.c`: VERIFY PASS, 39/39 tagged). Two are parked in
`staging/nonmatching/tu_002E9440/`: func_002EA910 (85.1%) and func_002E94F0 (48.5%).
The unit boundary stays as it is (section "Unit boundary").

What the unit is: the 3D sound-effect layer above SeManager.c. Sounds sit on "objects"
(0x107) that follow a position; up to two listeners (the players' cameras) hear them; 100
voices play them through the sound library's 3D calls (func_00114xxx) and SeManager.c's
play / update / stop (func_00244890 / func_002447F0 / func_00244840). Also the stage's
ambient sources (SeManager's queue lists p3C / p40 / p44) and two crossfaded background
loops (queue slots 0x4C.. and 0x5C..). All of its .bss is one struct, `Se3Work D_005C5E20`.

## Functions

| function | size | result | note |
|---|---|---|---|
| 0x2E9440 | 0xB0 | MATCH | voice stop; `w = &D_005C5E20;` before the counter test |
| 0x2E94F0 | 0x3C0 | PARKED 48.5% | voice update; register colouring (see the parked file) |
| 0x2E98B0 | 0x2A0 | MATCH | static; voice allocator, f32 tables per bank, one common `v->t = t` |
| 0x2E9B50 | 0xF0 | MATCH | init; `voice[(int)i]` keeps the index form |
| 0x2E9C40 | 0x170 | MATCH | object positions; l0 / l1 locals, `z, y, x` float copy |
| 0x2E9DB0 | 0x70 | MATCH | start a voice on an object |
| 0x2E9E20 | 0xB0 | MATCH | object distance / volume parameters |
| 0x2E9ED0 | 0xD0 | MATCH | free a dynamic object; `obj < 0xF3 \|\| obj >= 0x107` |
| 0x2E9FA0 | 0x60 | MATCH | |
| 0x2EA000 | 0xC0 | MATCH | static; dynamic-object allocator, `Se3Work *w = &D_005C5E20;` |
| 0x2EA0C0 | 0x70 | MATCH | |
| 0x2EA130 | 0x160 | MATCH | ambient object set-up; switch with `case 0x403` first |
| 0x2EA290 | 0x100 | MATCH | pointer loop over the voices |
| 0x2EA390 .. 0x2EA400 | | MATCH | |
| 0x2EA480 | 0x1D0 | MATCH | listeners; vu0CopyVector, `c = &D_0058D380[0][i]` |
| 0x2EA650 .. 0x2EA690 | | MATCH | |
| 0x2EA700 | 0xA0 | MATCH | timers; pointer loop |
| 0x2EA7A0 | 0x50 | MATCH | static; vu0CopyVector |
| 0x2EA7F0 | 0x40 | MATCH | static; pointer loop |
| 0x2EA830 | 0x50 | MATCH | stores in the order obj, se, t |
| 0x2EA880 | 0x90 | MATCH | bank remap, k-first variable order |
| 0x2EA910 | 0x220 | PARKED 85.1% | play once per frame; the first flag and the ok register |
| 0x2EAB30 | 0x1A0 | MATCH | stop; the positionless test as two switches |
| 0x2EACD0 | 0xC0 | MATCH | `int func_002EACD0(int se, int a, void *pos)` (types.h's prototype) |
| 0x2EAD90 | 0x30 | MATCH | |
| 0x2EADC0 | 0x320 | MATCH | battle-entry sounds; cast views, `cd` camera pointer |
| 0x2EB0E0 | 0x30 | MATCH | |
| 0x2EB110 | 0x2A0 | MATCH | ambient sources; k / i counters and p / id / kind pointers |
| 0x2EB3B0 / 0x2EB7B0 | | MATCH | the two crossfaded loops; `MIN(.. + 0x26, 0x2CDC)` |
| 0x2EB560 / 0x2EB670 | | MATCH | ambient loop choice; enum local, bank-first remap |
| 0x2EB920 | 0x260 | MATCH | ambient per frame |
| 0x2EBB80 .. 0x2EBD00 | | MATCH | |

## Idioms (for the guide)

- *Counter read-modify-write through a base register* (`lui a0,1; daddu v1,a0,zero; addu a0,
  base,a0; addu v1,base,v1; lw -0x73BC(a0); addiu -1; sw -0x73BC(v1)`), while the test before
  it is folded (`lw %lo(D_005CEA64)`): `w = &D_005C5E20; if (D_005C5E20.voiceCur > 0)
  w->voiceCur--;` - the test reads the global directly, the update goes through `w`
  (0x2E9440, 0x2E9ED0). In the allocators `Se3Work *w = &D_005C5E20;` at the declaration
  and every access through `w` except the guard (0x2E98B0, 0x2EA000).
- *`lq a2 / sq a2` is vu0CopyVector* (guide rule; 0x2E9C40, 0x2EA480 twice, 0x2EA7A0,
  0x2EACD0) - a struct assignment gives other registers and scheduling.
- *Three floats out of a QVec in f0 / f1 / f2 order*: `z = v.z; y = v.y; x = v.x;
  o->px = x; o->py = y; o->pz = z;` (f32 locals); `o->px = v.x; ...` colours them f2 / f1 / f0
  (0x2E9C40, 0x2EA480 twice).
- *Small switches compare in reverse case-label order, the blocks stay in source order*:
  `case 0x403: ...; case 0x600: .. case 0x606: ...` gives 0x606 .. 0x600, 0x403
  (0x2EA130); `case 5: case 3: case 8:` gives 8, 3, 5 and `case 0xB: case 0x23C:` gives
  0x23C, 0xB (the positionless-sound test, 0x2EAB30). An if-chain inverts the last compare.
- *An enum local is not constant-propagated* (guide rule again): `enum Se3Se se =
  SE3_SE_508; remap(se)` keeps `li 0x508; sra 8` and gives `daddiu a0, zero, 8` for the
  `& 0xFF` (0x2EB560).
- *The remap inline exists in two variable orders*: k-first (`k = se & 0xFF; b = se >> 8;
  q = ...`) for func_002EA880 / func_002EAB30, b-first for the ambient functions 0x2EB560 /
  0x2EB670 / 0x2EB920 (registers a1 / a0 swap); both with `r = ...; break;` and `default:`.
- *Cast views keep the base*: `q = (Se3Queue *)&D_0059AAB8;` keeps `&D_0059AAB8` in a register
  for a load and a store of f28 (0x2EADC0; `q = &D_0059AAB8` folds the load);
  `((Se3E *)&((Big4E5BE0 *)&D_004E5BE0)->e[obj])->f68` keeps 0xFDC8 in the displacement
  (`lui 1; addu; lw -0x238`).
- *A pointer local for an asm operand changes the colouring*: `cd = &((Se3Cam *)
  D_004C4130)[side].dir;` written after the `o->se` store gives the original a0 (camera) /
  v1 (&d) in vu0OuterProduct (0x2EADC0); `c = &D_0058D380[0][i];` in 0x2EA480.
- *`ok = 1` first, then `m = 1 << k; f = q->f28; if (f & m) ok = 0; else q->f28 = f | m;`*
  shares the constant 1 between ok and the shift (0x2EADC0).
- *Loops*: `for (i = 0, v = D_005C5E20.voice; ...; i++, v++)` (0x2EA290, 0x2E9C40 objects),
  `voice[(int)i]` keeps the index form with an `u32 i` (0x2E9B50, 0x2EAB30). 0x2EB110: no
  `if (n == 0) return;` (the loop guard is the original's only test), `for (k = 0x8F, i = 0;
  i < n; i++, k++, p++, id++, kind++)` and the declarations in the order i, k, n, p, id, kind.
- *Fade clamps*: `v = MIN(q->f54 + 0x26, 0x2CDC); q->f54 = v;`; the take-over test as
  `if (q->f50 != se) stop; else take;` (0x2EB3B0, 0x2EB7B0).

## Unit boundary

Both ends checked; **the row stays 0x2E9440-0x2EBD50**.
- Start: ModelSugo6.c (0x2E6190-0x2E9440) is a C unit with its own data (.rodata ends
  0x38F0C0, .bss ends 0x5C5E20); 0x2E9440 starts a new prologue and nothing in this unit
  touches ModelSugo6's data or the other way round.
- End: FlagModel (0x2EBD50-) is a C unit with its own .rodata from 0x38F4D8 and .bss from
  0x5CEBB0.
- Data: the .bss labels from 0x5C5E20 (D_005C5E20 and the labels splat put inside it) are
  used only by this unit, and the work struct exactly fills 0x5C5E20-0x5CEBB0. The .rodata
  0x38F0C0-0x38F4D8 (nine f32 tables, the sound lengths per bank) is read only by
  func_002E98B0. Both sit exactly between the neighbours' data.

## Promotion list

- `config/units.csv` row, between ModelSugo6 and FlagModel:
  `tu_002E9440,c,0x2E9440-0x2EBD50,,,` (the rodata tables stay `extern` in the C, so no
  rodata range is needed; a range 0x38F0C0-0x38F4D8 would need them defined in the C).
- `src/tu_002E9440.c` = the staging file; `nonmatching/tu_002E9440/func_002E94F0.c` and
  `func_002EA910.c` from `staging/nonmatching/tu_002E9440/` (two asm placeholders).
- **Linkage**: static — func_002E98B0 (func_002E9DB0 keeps t2 across the call),
  func_002EA000 (func_002EA7A0 / func_002EACD0 keep t1 / t2 / t3), func_002EA7A0 and
  func_002EA7F0 (func_002EADC0 keeps a3 / t0 / t4 / $f0 across them). Static candidates
  without evidence (same-unit callers only): func_002E9440, func_002E9DB0.
  Called from other C units: SeManager.c 0x2EA130, 0x2EB920, 0x2EBB80, 0x2EBBD0, 0x2EBC00,
  0x2EBC40, 0x2EBD00; several units 0x2E9E20, 0x2E9ED0, 0x2EA880 (tu_0027B5C0), 0x2EAB30,
  0x2EACD0, 0x2EAD90 (tu_00181970), 0x2EADC0, 0x2EB0E0. The rest stay global (callers in
  this unit or in asm).
- **Prototype conflicts** (same code either way, to settle at promotion or in a header):
  func_002EA130 is `(long, SeEnt16 *, int)` in SeManager.c and `(u32, QVec *, int)` here;
  func_002EB0E0's first parameter is u8 / int / u32 across ItemModel.c, tu_00151020.c,
  tu_001D5740.c, tu_0020ABD0.c; func_002E9E20 / func_002E9ED0 take int in tu_00300360.c and
  u32 here; D_0058D380 is `TdeCam *[]` in tu_001DEA00.c and `Se3Cam *[]` here.
- **Header candidates**: the file copies SeManager.c's `SeQueue` layout as `Se3Queue`
  (D_0059AAB8) and uses `D_0059AA9C[]` (SeManager's bank pair; SeManager.c's comment says
  only that unit uses it) — both could move to SeManager.h. `Se3Work`, `Se3Obj`, `Se3Voice`,
  `Se3Lis`, `Se3Tm` belong to this unit only.

## What remains

- func_002EA910 (85.1%) and func_002E94F0 (48.5%): the parked files list what was tried
  and the next idea for each.

## For the next review

- `NEEDS FABLE: yes — boundary` is only the boundary confirmation the queue asked for: no
  change to the row, promotion row above.
- Compile runs: within the caps (12 for each of the two parked functions, fewer elsewhere).
