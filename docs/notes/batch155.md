# Batch 155 (real build): tu_002E9440 and tu_00212E40 promoted, both complete; five parked or asm functions matched

Queue item 155.

## Summary

- **Step 1**: `staging/tu_002E9440.c` (batch 154) is the new C unit **tu_002E9440**
  (0x2E9440-0x2EBD50, 41 functions; the file map's row unchanged). Skeleton alone: sha1 OK,
  39.414% (2728). Promoted: 39 C, sha1 OK, 39.821% (2767).
  - New header **`include/tu_002E9440.h`** (the functions other C units call, with the
    definitions' types); SeManager.c, ItemModel.c, tu_00151020.c, tu_001D5740.c, tu_0020ABD0.c,
    tu_00300360.c dropped their local copies. harness_all: 80 units, bad 0; check_parked: every
    score the same **except tu_001D5740's parked func_001D5B10: 83.3% -> MATCH** (its call of
    func_002EB0E0 had a `u8 side` prototype; the definition's `u32 obj` removes the caller's
    `andi`). Matched as it was written, moved into src (2768).
- **Step 2**: `staging/tu_00212E40.c` (batch 156) is the new C unit **tu_00212E40**
  (0x212E40-**0x2167F0**, 40 functions: the main session's decision, the row tu_002166E0 joins).
  Row change alone: sha1 OK, same progress (39.824%, 2768). Promoted: 39 C, sha1 OK, 40.482%
  (2807). The prototype differences of its notes stay local (no header).
- **Step 3** (the parked functions the two batches left, smallest first): **all three MATCH** -
  func_00213E20 (0xD0, was 92.2%), func_002EA910 (0x220, was 85.1%), func_002E94F0 (0x3C0, was
  48.5%). Both units are complete now: tu_002E9440 41/41, tu_00212E40 40/40.
- After step 3: sha1 OK, **40.559% (2810 functions, 82 C units)**. The staging files and their
  parked directories are deleted (nothing parked is left of either unit).
- **Step 3, continued** (item 153's leftovers): **three more MATCH** - tu_001A1EB0's parked
  func_001A2C50 (0x670, was 92.2%), tu_0023C8C0's parked func_00240230 (0x490, was 82.2%) and
  its asm func_002406E0 (0x490, new, first run). Final: sha1 OK, **40.739% (902,416 bytes;
  2813 functions, 82 C units)**; check_parked 143 OK, no other score moved.

## Step 1: tu_002E9440

1. `config/units.csv`: `tu_002E9440,c,0x2E9440-0x2EBD50,,,` between ModelSugo6 and FlagModel
   (no data ranges: the .rodata tables stay externs, .bss is extern). configure + ninja: sha1 OK,
   39.414% (2728), the same number.
2. `tools/promote.py tu_002E9440` (order OK, 39 C, 2 placeholders), the two parked files
   `git mv`'d to `nonmatching/tu_002E9440/` (their check lines now name `src/`), `mwcc_try --data`
   39/39, ninja sha1 OK, 39.821% (2767).
3. **The header `include/tu_002E9440.h`** (new): `func_002E9E20(u32 obj, 5 f32)`,
   `func_002E9ED0(u32 obj)`, `func_002EAB30(u32 obj, int se)`, `func_002EADC0(u32 obj, int k)`,
   `func_002EB0E0(u32 obj, int se)`, `func_002EB920` / `BB80` / `BBD0` / `BC00` / `BC40` /
   `BD00(void)`. Callers that dropped their copies: SeManager.c (six `void`), tu_00300360.c (9E20 /
   9ED0 had `int h`), tu_00151020.c (B0E0 `u8 side`, ADC0 `int side`), tu_001D5740.c (B0E0 `u8
   side`), tu_0020ABD0.c (AB30 / B0E0 `int k`), ItemModel.c (B0E0 `int a`). The unit includes its
   header and dropped four forward declarations.
   - **Kept local**: `func_002EA130` in SeManager.c (`(long, SeEnt16 *, int)`: its only caller is
     the parked func_00245190, whose original passes a sign-extended `long`); `D_0058D380` stays
     per unit (`Se3Cam *[]` here, `TdeCam *[]` in tu_001DEA00.c, owner ev_config.c);
     `func_002EACD0` stays in types.h (the definition matches its prototype).
   - Not done (optional): SeManager.c's `SeQueue` / `D_0059AA9C` into SeManager.h - this unit
     copies the layout as `Se3Queue` with its own member names; sharing it is a rename across
     the unit.
4. `harness_all`: 80 units, bad 0. `check_parked`: 148 OK, the same scores, except
   `nonmatching/tu_001D5740/func_001D5B10.c` 83.3% -> MATCH (version `best`, 77.8% before the
   switch). Applied to src/tu_001D5740.c with `tools/apply_variant.py`, the parked file deleted,
   the unit 19/19.

## Step 2: tu_00212E40

1. Map rows (the queue item's decision; evidence `docs/notes/batch156.md` "Unit boundary"):
   - `config/file_map.csv` `.text`: `tu_00212E40` **0x212E40-0x2167F0** (40 funcs, "joined by
     hand in batch 155"), the row `tu_002166E0` deleted; `.data` 0x3693E0-0x369450 renamed to
     tu_00212E40 (configure reads only the `.text` rows).
   - `config/functions.csv`: tu_name of 0x2166E0 = tu_00212E40.
   - `config/units.csv`: `tu_00212E40,c,0x212E40-0x2167F0,,,` between tu_0020ABD0 and ev_config
     (no data ranges: D_003693E0 stays asm data, extern in the C file).
   - configure (skeleton of 40 INCLUDE_ASM lines; build.ninja 445 objects, one less) + ninja:
     **sha1 OK, 39.824% (2768), the same number**.
2. `tools/promote.py tu_00212E40` (39 C, 1 placeholder), the parked file moved, `--data` 39/39,
   ninja sha1 OK, 40.482% (2807).
3. Prototype differences (func_002082E0 / 08310 / 08340, func_002BA640, func_001C5EE0, the
   SecHit / T212Hit views of SecretsScene.c / StgTexture.c): local, as the queue says.

## Step 3: the three parked functions

| function | size | before | runs | what made it match |
|---|---|---|---|---|
| func_00213E20 | 0xD0 | 92.2% | 4 | two int locals with **two definitions each**, loads first: `s = q[i]; m = e->f8; s = s + o->f5B; m = m + s; f(m % 4)` |
| func_002EA910 | 0x220 | 85.1% | 2 | `if (obj == 0 \|\| obj == 0) first = 1; else first = 0;` (the `beqz; bnez` pair) and `case 2: ..; default: set: ok = 1; break;` with case 1 ending `goto set;` |
| func_002E94F0 | 0x3C0 | 48.5% | 10 | see below (2 runs over the cap: the last two combined two known parts) |

func_002E94F0, step by step (runs 1-10, ~350 versions with `gen_variants.py` /
`join_variants.sh`):
- the cases in the order `0x125, 0x124, 0x127, 0x126` (the original compares 0x126, 0x127,
  0x124, 0x125) and the switch on `*(volatile int *)&v->se` (the original loads v->se a second
  time; `D_005C5E20.voice[i].se` gave a second IV): 48.5% -> 83.5% with the declaration order
  o, i, v, c1;
- `D_004E2F70[0]` read at its two uses instead of a `u32 f` local (f / v->f14 into a3 / t0):
  90.8%;
- `p += o->f5C;` before the two `x = x * o->f60 / 100` lines (f60 / f5C into a2 / t0): 95.4%;
- **`Se3Obj *o;` declared block-local in the loop body**: o s3 / the hoisted c1 s2 as in the
  original (no declaration order at function level, no c1 form - const, u8 pointer, inline, set
  in the loop - moved it): 98.7%;
- c1 as a pointer to the bit byte (`Se3B19C *c1 = (Se3B19C *)((u8 *)&D_00484350[1] + 0x19C);
  c1->b1`: `lb 0(s2)` with 0x7CC in the hoisted address): 99.2%;
- c1 set in the for-init after i / v: `for (i = 0, v = D_005C5E20.voice, c1 = ..; ..)` (the
  order of the prologue's `addiu s2` / `lui s0`): **MATCH**.

## New idioms (in guide §6, block "tu_002E9440 and tu_00212E40")

- The colour rule with **two-definition locals** (0x213E20): single-definition locals are
  folded and numbered as temps, so they never move colours; a local with two definitions is
  numbered in declaration order, and separate statements stop MWCC from re-associating the sum
  (one expression `e->f8 + (s + o->f5B)` became `(e8 + f5B) + s`).
- **`if (x == 0 || x == 0)`** gives the `beqz x, T; ..; bnez x, F` pair of a 0 / 1 flag.
- **A default that shares a tail**: `b J+4` with J's first instruction in the delay slot = the
  default label placed on a shared `set: ok = 1;` reached by another case's `goto` (a separate
  `default: ok = 1;` was deleted as redundant: a3 held the compare constant 1). Added as a lead to
  §8's open class "an unconditional b whose delay slot the original fills from the target"
  (StgAmbient 0x2210F0).
- A hoisted constant address takes the highest s-register; a **block-local** record pointer in
  the loop body goes above it (0x2E94F0).
- A field loaded twice with no store between: the second read through a volatile.
- A callee's `u8` parameter adds an `andi` in the caller that moves its scheduling: the
  owner's `u32` prototype matched a parked caller (func_001D5B10).
- Headers table: a row for `include/tu_002E9440.h`.

## Promotion facts

- tu_002E9440: static func_002E98B0, func_002EA000, func_002EA7A0, func_002EA7F0 (batch 154's
  evidence); the rest global. `Se3B19C` (new, unit-local) for func_002E94F0.
- tu_00212E40: static func_002130D0, func_00213790; the rest global.
- `staging/tu_002E9440.c`, `staging/tu_00212E40.c` and their `staging/nonmatching/` directories
  are deleted (batch 159 was told to copy what it needs from them; the same types are in the
  `src/` files now).

## Step 3, continued: item 153's leftovers

| function | size | before | runs | result |
|---|---|---|---|---|
| tu_001A1EB0 func_001A2C50 | 0x670 | 92.2% (batch 153) | 3 | **MATCH** |
| tu_0023C8C0 func_00240230 | 0x490 | 82.2% (batch 149) | 7 | **MATCH** |
| tu_0023C8C0 func_002406E0 | 0x490 | asm | 1 | **MATCH** (new) |
| tu_0027C110 func_00287030 | 0x5E0 | asm | 0 | not tried: the board-square selection class (below) |
| tu_001A1EB0 func_001A1F20 | 0x870 | asm | 0 | not reached |
| tu_0023C8C0 func_0023C9A0 | 0xD00 | asm | 0 | not reached |

func_001A2C50 (batch 153's "For the next review": the side select): three levers, one per run:
- the side as an **enum** local set by if / else (`T1ASide s; if (p == 0) s = T1A_S0; else s =
  T1A_S1; be = &e[s];` - the unit's own T1ASide idiom of 0x1A5F20): 92.7%;
- **fresh loop counters** `n` (the r6C search) and `c` (the fill loop, declared before `fl`):
  the reused `i` was a later web, numbered after the pointer IV (lower register): 99.8%;
- `u32 t; t = t1a_rnd(v + 0x12); t = t + v; x = (t + 4) / 2;` for the `addu t3, t3, t6` operand
  order: **MATCH**. The parked file is deleted; tu_001A1EB0 50/50 of its C functions.

func_00240230 (the pre-battle menu's update; batch 149's two leftovers were both the same
shape): the save-request switch and the player-1 switch end in `default: goto ret;` with
`ret: return 1;` right after the switch (the original's `b R; li v0, 1` join: 82.2% -> 91.1%);
the sub-state switch gets an empty `case 1: break;` and case 4's inner path falls to the shared
`return 0` (99.3%); the page switch's case 0 is one `if (DC0 == 2) .. else if (F7C == 1) ..
else ..` chain ending in break - the early `return 1` of the first arm made the next arm's `b`
copy the return's `li v0, 1` into its delay slot: **MATCH**. The parked file is deleted.

func_002406E0 (the menu's draw): StatePreBattle.c's matched func_002345D0 is the same function
with this menu's objects; written from it with the callees' prototypes of tu_002BBF00.c and the
help strings as StateConfig.c declares them: **MATCH at the first run**. tu_0023C8C0 is 20 / 23
(left: func_0023C9A0 0xD00 VU0, func_0023D6A0 0x600, the parked func_0023FD00 at 99.0%).

func_00287030 was looked at, not written: its three square-position blocks are the selection
class of the four parked tu_0027C110 functions (0x280520 / 0x280960 / 0x284FB0 / 0x285670, stuck
at ~89%: the size byte D_005C127F loaded once and reused by the second selection). Seen here: the
first loop keeps the size in a2 for the whole loop (bound and both selections), `base + sq * 14`
is computed in both arms of the first selection and reused by the second (available across the
join), whose else arm adds 0x460 to it in place. A ternary macro for both reads
(`size == 1 ? cell : cell + 0x460`, the same text twice) may be the spelling; worth one run on
the smallest parked one before this function.

## What remains

- tu_002E9440 and tu_00212E40: nothing (all C).
- Item 153's leftovers not reached: func_00287030, func_001A1F20, func_0023C9A0 (table above);
  the loop-1 remainder class of tu_001A1EB0 (three parked save copies at 92.9-96.1%) not tried.

## For the next review

- The u8 / u32 prototype finding: a parked caller whose miss sits around an argument may be
  waiting for its callee's real parameter width - a header with the owner's type is worth a
  `check_parked` run whenever a unit is promoted.
- The §8 open class "b J+4 with J's first instruction in the delay slot" has a lead now (a
  shared tail reached by goto / fall-through); StgAmbient 0x2210F0 (96.2%) could get one run.
- The tu_0027C110 board-square selection class (four parked at ~89%, plus func_00287030 and
  its siblings): see the func_00287030 paragraph above for what its asm shows.
- A matched function of a sibling unit is the fastest template (func_002406E0 from
  StatePreBattle.c's func_002345D0, first run): the tu_0023C8C0 page handlers may have more
  StatePreBattle.c twins (func_0023D6A0, 0x600).
