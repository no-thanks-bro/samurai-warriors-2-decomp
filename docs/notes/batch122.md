# Batch 122 (harness only): tu_002488C0 from scratch, 0x2488C0-0x24A2C0

Queue item 122. Staging file `staging/tu_002488C0.c`. Nothing parked.

## Summary

- **20 / 20 functions MATCH** in the harness (0x1A00 bytes, the whole unit), checked against
  the live `include/` (no `-I`), `--data` clean. The C emits no .rodata, .data or .bss:
  `tools/rodata_range.py --staging` says "its C functions use no .rodata - leave the rodata
  column empty". **0 parked.**
- `tools/loop_guards.py`: no function of this unit has a constant-init loop guard.
- The unit holds a character's attack-element effects (header comment of the staging file).
  `D_0059AB28[143]` (.bss, 0x70 each, `T24Rec`) has one record per character. A record holds:
  - the flag word of the last update (f08);
  - the effect objects this unit started per element slot (f1C[13], effect.c's FxLists);
  - the FxLists effects effect.c registers on the character (f50[8], free count n50);
  - the tu_00221B50 objects registered on it (fC[4], free count nC).
- func_0024A0A0 (called from tu_00151020's func_0015AEF0) is the update. It turns the attack's
  Atk.f12 bits into two element codes through the .data table D_0036C340 (0x2E = none). Then
  it calls each element group whose bits are set now or were set at the last update:
  0x248900, 0x249090, 0x2493A0, 0x2496C0 and 0x248C30.
- The rest:
  - func_00249960 starts or stops one effect slot by its bit;
  - func_00249A30 starts one tu_00221B50 object;
  - func_00249AD0 stops one slot;
  - func_00249B90 / BD0 / C10 end one record's three lists;
  - func_00249C70 clears every record (from effect.c);
  - func_00249FE0 ends everything of one character (from tu_001652F0);
  - func_00249D30 / D60 / E00 are the room test / add / remove of the effect.c list;
  - func_00249EB0 / F50 are the add / remove of the tu_00221B50 list.
- The biggest lesson: MWCC lays out **spill homes and spill slots in declaration order**
  (idiom 1). It fixed the three big group functions.

## Unit boundary (agent_brief §5)

No hard evidence against either end of the file map row; both look right.

- **Start (sc_sysmsg.c before, 0x2486C0-0x2488C0, 2 functions):**
  - No calls go between sc_sysmsg and this unit, in either direction.
  - sc_sysmsg's data (.rodata 0x389C88, .bss D_004C7868) sits in the 0x4C78xx .bss region,
    with sc_ctrl, tu_00245B90 (0x4C786C+) and tu_00248460 (D_004C7840).
  - This unit's only .bss, D_0059AB28 (0x3E90 bytes, up to 0x59E9B8), comes right after
    SeManager.c's .bss items (0x59AA90-0x59AB28). That keeps the forward .bss order of a
    separate file after SeManager / sc_sysmsg.
  - So the unit is not part of sc_sysmsg.c, and the start at 0x2488C0 holds.
- **End (tu_0024A2C0 after, 0x24A2C0-0x24A750, 7 functions):**
  - No calls go between the two units.
  - All 7 functions of tu_0024A2C0 are called from other units (tu_00151020, tu_00164C10,
    StateBattle, tu_0024A750, ...).
  - Its .sbss D_0039C6A4 follows in forward order.
  - One lead: tu_0024A2C0's func_0024A440 reads D_0059AB28 inline (the same `n50 > 0` test
    as func_00249D30). effect.c and tu_00151020 read the symbol too, so it is global. This is
    weak evidence that tu_0024A2C0 shares the file, and none that it does not.
- **File map:** D_0059AB28 (0x59AB28-0x59E9B8) lies inside SeManager.c's .bss row
  (0x59AA90-0x5A1C04, `config/file_map.csv` line 813). That row is too wide: the symbol is
  used only by this unit, effect.c, tu_00151020 and tu_0024A2C0, never by SeManager. Not
  changed here (config/ is outside a harness batch).
- **Helper:** `scratch_b122/sym_users.py LO HI [LO HI ...]` (git-ignored) lists every data
  symbol in the address ranges with its users grouped by unit. It is built on
  `tools/progress.py`'s map_symbols and `tools/rodata_range.py`'s refs_by_function. It was used
  for the .bss / .sbss order check above. Example:
  `tools/dk.sh python3 scratch_b122/sym_users.py 0x59AA90 0x5A1C04`.

## Per-function table

"Runs" counts mwcc_try runs on the function. Variants in a run are given as "+N v".
Everything else matched in the first "draft all, compile once" run.

| address | size | runs | what made it match |
|---|---|---|---|
| 2488C0 | 0x40 | 1 | draft (`*p` 0x14 -> 0x12, 0x15 -> 0x13) |
| 248900 | 0x330 | ~4 (+24 v) | case labels `5, 6, 0x11` then `0xF` (the compare chain is emitted in reverse, idiom 3); the materialised `t = r->f1C[3] == NULL && r->f1C[4] == NULL; if (!t) h = 0;` (idiom 4) |
| 248C30 | 0x460 | ~3 (+2 v) | template: `if (func_0016B230(c)) fl[i] = 0x200; else fl[i] = 0;` (the ternary moves the store after the join); the first switch's labels in the original's order: `0,1,6,0xC,0xE,0x10,0x12,0x14` OR 0x200000, `5,0x18` break, default OR 0x100000; the second switch `0,1,5,6,0xB,0xE,0x10,0x11,0x12,0x16` / `0xF` / `0x14` / `0xA,0x17,0x18,0x19` |
| 249090 | 0x310 | ~6 (+132 v) | the declaration order `m1, m0, two, flC, flA, flB, id0, id1, id2, spr0, spr1, ok, on` (idiom 1); `ok = 1;` first in case 2 (idiom 7); the flag words set in both arms (idiom 2) |
| 2493A0 | 0x320 | ~8 (+180 v) | the declaration order `flA, flB, sprB, m0, sprA, idA, id0, idB, m1, flC, kA, kB, QVec p, void *a`; the 0x20000 arm is `flA \|= 0x10000` (a misread 0x10001 cost a run); `kA = 0x14;` last and `id0 = ...` after `idB = ...` (idiom 8) |
| 2496C0 | 0x2A0 | ~10 (+292 v) | the declaration order `flA, flB, sprB, m0, m1, idA, id0, idB, sprA, flC, kA, kB, p, a`; the flag words set in both arms (the first drafts spilled kA instead of flC) |
| 249960 | 0xD0 | ~2 (+4 v) | `int ret = 0;` with `ret = 1` in both arms of the if / else-if (idiom 5); the 9th argument `skip` on the stack |
| 249A30 | 0xA0 | ~2 (+3 v) | `u32 i; int ret = 0; int ok = 1;`; k passed on as u8 (idiom 9) |
| 249AD0 | 0xC0 | ~3 (+11 v) | `T24Fx **p = (T24Fx **)((u8 *)r->f1C + slot * 4);` (idiom 6) |
| 249B90 | 0x40 | 1 | draft |
| 249BD0 | 0x40 | 1 | draft |
| 249C10 | 0x60 | 1 | draft |
| 249C70 | 0xC0 | ~2 (+4 v) | `for (i = 0, r = D_0059AB28; i < 143; i++, r++)` (t0 = 0 before the `%lo`) |
| 249D30 | 0x30 | 1 | draft (`u8 k`) |
| 249D60 | 0xA0 | 1 | draft (`u8 i`, `T24Rec *r = &D_0059AB28[k]` under `k < 143`) |
| 249E00 | 0xB0 | 1 | draft (func_0025CBC0 takes u8, u8) |
| 249EB0 | 0xA0 | 1 | draft |
| 249F50 | 0x90 | 1 | draft |
| 249FE0 | 0xC0 | ~2 (+4 v) | the declaration order `u32 i; T24Rec *r; Chara *c; T24Trail *t;` (the walking Chara pointer gets s1) |
| 24A0A0 | 0x220 | ~4 (+20 v) | `T24Rec *r; Chara *c; T24Atk *a; u32 n, i; u32 old; u8 e[2];`; first loop `for (i = 0, n = 0; i < 12 && n < 2; i++) if (a->f12 & (1 << i)) { e[n] = D_0036C340[(int)i]; n++; }`, then `for (; n < 2; n++) e[n] = 0x2E;` (idiom 6b) |

## Parked

None.

## New idioms (for the guide)

1. **Spill homes and spill slots are laid out top-down in DECLARATION order.**
   - This holds for the 4-byte homes of singly defined locals and for the 16-byte allocator
     slots of multiply defined locals alike.
   - Memory locals (a QVec whose address is taken) take the top of the frame
     first.
   - Declaration order also decides which locals get the s-registers and which are spilled.
   - When the instructions match but the sp offsets of the spills differ, permute the
     declarations of the spilled locals: `gen_variants.py`'s `//%%perm` over the declaration
     lines, 24-120 variants.
   - This fixed 0x249090, 0x2493A0 and 0x2496C0.
   - **Lever for parked functions whose only diff is spill offsets.**
2. **Flag words set in both arms.**
   `if (func_0016B230(c)) { flA = 0x200; flB = 0x200; flC = 0x200; } else { flA = 0; flB = 0; flC = 0; }`
   gives the original's copies and stores inside each arm. A chained ternary
   (`flA = flB = flC = x ? 0x200 : 0`) gives the copies after the join. The one-variable
   version in 0x248C30 is `if (x) fl[i] = 0x200; else fl[i] = 0;`. 0x2493A0 and 0x2496C0 use the
   same three-word form as 0x249090; 0x248900 matched with the plain ternary for its single fl.
3. **A sparse switch's compare chain comes out in REVERSE source order of the case labels.**
   The case bodies come out in source order. The original compares 0xF, 0x11, 6, 5, so the
   source is `case 5: case 6: case 0x11: ... case 0xF:`. Read the labels off the compare chain
   backwards.
4. **Materialised `&&`.** `t = a == NULL && b == NULL; if (!t) h = 0;` gives `xor; sltiu 1`
   (a value), whereas `if (!(a == NULL && b == NULL))` branches.
5. **Result variable.** `int ret = 0; if (...) { ...; ret = 1; } else if (...) { ...; ret = 1; } return ret;`
   gives `li v0, 0` at the top. Early `return 1`s put the 0 in the epilogue.
6. **Address forms.**
   - a. `(T24Fx **)((u8 *)r->f1C + slot * 4)` gives the original's `sll; addu v1, v1, a1`
     operand order. Five other forms (`&r->f1C[slot]` among them) gave
     `addu v1, a1, v1` (1 bad line).
   - b. With a u32 counter, the table read `D_0036C340[(int)i]` is not strength-reduced into a
     walking pointer (guide (B)). `u32 n, i;` with n first gives i the lower register.
7. **Statement position decides the register of a stored constant.** `ok = 1;` as the first
   statement of case 2 lets `two` be stored from ok's register. Without it, ours merged them
   into one 16-byte slot.
8. **Statement position moves the scheduling of stack stores.** In 0x2493A0, `kA = 0x14;`
   last and `id0 = ...` after `idB = ...`.
9. **Pass-through u8 parameter** (as in batch 119): give the callee's prototype a `u8`
   (func_00223040's k, func_0025CBC0's two arguments). The caller then passes its raw u8
   parameter without an `andi`.

## Promotion list

1. **`config/units.csv`**: add `tu_002488C0,c,0x2488C0-0x24A2C0,,,` right after the
   `sc_sysmsg` row (line 70). The rodata column is empty (no .rodata). The data column is also
   empty: the .data table D_0036C340 (0x36C340-0x36C370, 12 ints) stays in the asm data, and
   the staging file has it as `extern int D_0036C340[12];`. D_0059AB28 stays `extern` (.bss
   from the asm side).
2. **`src/tu_002488C0.c`** = the staging file as it is. It uses the includes `common.h`,
   `types.h`, `macros.h` (SPR), `vu0.h` and `effect.h` (func_001CEF70, func_001CE7B0); none of
   them change. The asm `asm/tu_002488C0.s` is then no longer built. Every function is
   defined, so no INCLUDE_ASM is left.
3. **Linkage**: all 20 global.
   - Called from other units: 0x249C70, 0x249D30, 0x249D60, 0x249E00 (effect.c); 0x249EB0,
     0x249F50 (tu_00221B50, asm); 0x249FE0 (tu_001652F0); 0x24A0A0 (tu_00151020).
   - The other 12 are called only inside the unit and could be static. They matched as global,
     and their callees are defined below them, so linkage changes no code here.
4. **Header** (optional now, needed when a C caller wants the types): `include/tu_002488C0.h`
   with the T24Rec / T24Fx / T24Obj views and the prototypes of the 8 entry points above.
   Type conflicts to settle when it is made:
   - effect.c declares `int func_00249D30(int side)`, `void func_00249D60(int side, FxLists *l)`
     and `void func_00249E00(int side, FxLists *o)`. Here the first parameter is `u8 k` (the
     callee masks it with `andi 0xFF`), and the list is `T24Fx *`, a view of FxLists. effect.c
     passes `o->f14E` (a byte). Making the header `u8` must be checked on effect.c's callers.
   - effect.c's `Fx59AB28 { u8 pad0[0x50]; FxLists *l[8]; }` view of D_0059AB28 is T24Rec's f50.
     One shared type would take FxLists in place of T24Fx.
   - effect.c's local `int func_0016B230(Chara *o);` says "(tu_00151020.c)", but
     `config/functions.csv` puts 0x16B230 in tu_0016B1C0. The same prototype is in effect.c,
     tu_00151020.c and here: a types.h candidate.
   - func_001CEFA0 is defined in effect.c but missing from `include/effect.h`. The staging file
     declares it as `int func_001CEFA0(int id, Chara *o, int b, int c);`.
   - func_002111B0 takes `WpTrail *` in Weapon.c; here it is `void *` (T24Trail.f28).
5. **Data**: none moves. D_0059AB28 is read by effect.c, tu_00151020 and tu_0024A2C0 too, so
   it stays global.

## What remains

Nothing in this unit: all 20 functions are in C.

## For the next review

- **Idiom 1 (spill layout in declaration order) is a guide candidate.** It is a cheap lever
  for parked functions whose only remaining diff is spill offsets or which locals spill: one
  `//%%perm` run over the declarations.
- `config/file_map.csv` line 813: SeManager.c's .bss row 0x59AA90-0x5A1C04 covers D_0059AB28
  (0x59AB28-0x59E9B8), which belongs to this unit and its readers. The row should be split
  when the map is next corrected.
- tu_0024A2C0 might be part of the same source file (its func_0024A440 reads D_0059AB28 with
  func_00249D30's test). Look at it when that unit is decompiled; the batch 106 evidence
  found nothing either way.
- func_00249D30 / D60 / E00: the `u8` vs `int side` conflict with effect.c (promotion item 4).
- effect.c's comment on func_0016B230 names the wrong unit (tu_00151020.c; it is tu_0016B1C0).
