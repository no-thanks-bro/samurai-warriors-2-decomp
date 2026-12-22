# Batch 324 - study: the largest parked functions, one a part (harness-only)

## Part A

**Summary.** func_0022DAF0 (StatePostBattle, 0x1AD0, the update of the post-battle state) **MATCH** (was 74.6%, 1702 of 1714
instructions). One fix file, `staging/fixes/StatePostBattle__func_0022DAF0.c`; no parked file left behind, nothing in the build changed.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_0022DAF0 | 0x22DAF0 | 0x1AD0 | about 25 variants runs (over the item's ten; the score rose from step to step) | see below |

Check: `tools/check_fixes.py staging/fixes/StatePostBattle__func_0022DAF0.c` -> `MATCH 1714/1714`, `unit StatePostBattle: 18/18 MATCH, data OK`
(run against the live `include/` before the commit). The three jump tables compare equal too (0x37BFA0, 0x37BFC0, 0x37BFF0).

### What was wrong, in the order it was found

- 74.6 -> 84.1%: pages 2 and 3 put an item into the character's slot in three places, and the original keeps `W.p` in a register there while it reads `W.p` again only for
  `&W.pl[W.p]`. So the player number is a local, the "give" block one macro. Also in this step: `D_005C50D0 = W.f847` stands before `W.f00 = 2`; the price is
  subtracted in 64 bits (StateShop's `MAX((u64)..) - ..`); page 8 reads the floor `D_004E2FA8` once, before its switch.
- -> 87.2% (all 1714 instructions there): the character `SPOGS->pl[p].chara` is read three times and its address computed each time. MWCC merges equal spellings, so the
  three have three spellings: `[(u32)W.p]`, `[p]`, `[(s32)p]`.
- -> 94.2%: the head's order (b, a, pl, sel), page 0's `return 1`, `r > 1` for `r >= 2`, and the destination as a local of the function (see the idioms).
- -> 98.1%: the "next item" block starts with `W.f0C = 4; W.f846++;` (parked file: the other way round).
- -> 98.8%: page 8's message: the quotient, then the money, then the limit (`int g = fl / 10; u32 m = ..; .. SPO_MIN(g, 5)`).
- -> 99.9%: the character number `c` and the source `src` as locals of the function, set in every use of the macro, the destination written out.
- -> MATCH: page 0 ends with `break`, not `return 1` (the last two instructions were 0x500 bytes further on, in page 3: "Which branch to a shared `return 1` gets its delay
  slot filled").

Taken out of the final version one at a time: without the casts of the seen bit 93.8%, `(s32)p` 89.4%, `(u32)W.p` 95.2%, `(u32)` as `(s32)` 96.1%, `W.f00` first 98.9%,
`r >= 2` 99.9%, the quotient not in its own local 94.9%.

### Idioms

- `[order]` / `[regs]` in a struct copy `chara[c].r[k] = *src` (the original reads the index and forms the character before the source, ours the source first), and no
  order of block locals changes anything -> locals of the FUNCTION that are set again at each use (a second definition: MWCC does not substitute them), in the wanted
  order: `c = ..; src = ..; copy` (func_0022DAF0, 87% -> 99.9% together with the next one).
- `[code]` an address computed three times from one kept index -> three spellings of the index (`[(u32)i]`, `[i]`, `[(s32)i]`); a cast used twice is merged again.
- `[flow]` one `b L; nop` of the original is `b L+4; li v0, 1` in ours -> not that branch: an EARLIER path to `return 1` has its own `return 1` in ours and
  falls to the end by `break` in the original (the first branch in layout order takes the fill).
- `[code]` a load of a global in the delay slot of a switch's range check, the value used in two cases -> a local read before the switch.

### For the apply part

- `check_fixes.py --apply` with the one file. The head adds `#include "SeManager.h"` (func_00244890), six local prototypes and three externs.
- `config/units.csv`: no change; the unit's range 0x37BEA0-0x37C060 already holds the three tables.
- By hand: the unit's head comment (18 of 19 functions MATCH, func_0022DAF0 no longer parked, "the other jump tables belong to one asm function each").
- `func_002C5250` and `func_002C68A0` are declared with this unit's `SpoC *` / `SpoD *`; `src/tu_002C2160.c` defines them with `T2C2C *` / `T2C2D *`. Same as the unit's
  other local prototypes of that file.
- Linkage: global (the state table at 0x374594 holds the address). func_0022BEA0 is then the unit's only asm function; its prototype comes with the head.

### For the next review

- An item for the real-build lane is needed to apply the fix file.
- The full build was not run (harness-only).
- Lead, not tried: func_0022BEA0 (46.7%, the unit's last one) and other parked functions with record copies could take the function-level locals.
