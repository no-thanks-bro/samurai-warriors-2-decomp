# Batch 195 (real build): promote tu_00327170, tu_0016B1C0 and tu_001652F0, then their large functions

## Summary

- **Step 1: three units promoted** from batch 196's staging files, as the file map's rows (the
  main session's decision under queue item 195): +23 functions (tu_00327170 11 of 17,
  tu_0016B1C0 7 of 7 - a complete C file, tu_001652F0 5 of 10). Progress 52.263% -> **52.509%
  (3394 functions, 116 C units)**, sha1 OK.
  - `config/units.csv`: `tu_001652F0,c,0x1652F0-0x167600,,,` (before tu_00167600),
    `tu_0016B1C0,c,0x16B1C0-0x16B6D0,,,` (after tu_00167600), `tu_00327170,c,0x327170-0x329680,
    0x398E70-0x398E9C,,` (between SceneMugenSel and tu_00329680).
  - `tools/promote.py` for each, `--data` 11/11 (+ the jump table), 7/7, 5/5.
  - **The first build was 16 bytes short**: with the staging notes' range 0x398E70-0x398EA0 the
    C object gives jtbl_00398E70 as 0x2C bytes, but splat's label (and the original) runs to
    0x398EA0 over a zero word that no code reads (`refs.py` / grep of `asm/`: no user of
    0x398E9C). tu_00329680's `"%s"` (4-aligned) then moved from 0x398EA0 to 0x398E9C and its jump
    table from 0x398EB0 to 0x398EA0. Fix: the range ends where the C's last item ends,
    **0x398E70-0x398E9C**; configure makes the zero word the asm gap chunk `rodata_00398E9C` -
    sha1 OK, no C change. The same shape as ObjAction's D_0038E37C (guide §5). A map scan
    (`build/SLUS_214.62.map`) found no short C literal at a 4-mod-8 address anywhere else, and
    batch 164's `""` after a 0x2C jump table may be the same zero word seen from the literal's
    side; written into guide §6 as a check for "16 bytes short after a promotion".
  - The four parked files moved to `nonmatching/tu_00327170/` and `nonmatching/tu_001652F0/`
    (Re-run lines now point at `src/`); `tools/check_parked.sh`: 93.3 / 96.9 / 77.8 / 72.4%, as
    in batch 196 (func_003283A0's header also names its earlier 94.4% with another declaration).
  - `tools/static_scan.py tu_00327170 tu_0016B1C0 tu_001652F0`: no candidates (every C function
    has a caller in another unit or in the scene table).
  - Shared declarations (the queue: shared if nothing gets worse) - **types.h**:
    - Chara: `u8 pad1BB; u8 f1BC; u8 pad1BD[...]` (0x1BC the musou fraction in sixteenths).
      tu_0016B1C0.c's union T16BCh is gone; func_0016B370 takes `Chara *o` and writes
      `o->f1BC` (batch 196 had checked this with a header copy: same code - 7/7 MATCH).
    - `int func_0016B260(Chara *o);` (was local in ItemModel.c, StateBattle.c, tu_00161620.c,
      tu_001652F0.c).
    - `int func_0016B370(Chara *o, f32 f);` (was a local `void` in tu_00151020.c,
      tu_00167600.c, tu_001D5740.c and the four parked nonmatching/tu_00151020/func_00152B30.c,
      0x156AF0, 0x159190, 0x15EB70; the callers ignore the result - no code change).
    - func_0016B230's comment no longer says asm.
    - `tools/harness_all.py`: 116 units, 0 bad; `tools/check_parked.sh`: 192 OK, every score
      equal to its header (the known exceptions: Stage's two standalone MATCH files, im_manager's
      header without a score, func_003283A0 above); ninja sha1 OK, progress unchanged.
  - Left as they are (separate files, no conflict): Bullet.c's `extern void
    func_0016B1C0(void *, Bullet *)` (the definition takes `Chara *, T16BBul *`, a view of
    Bullet) and tu_00327170.c's `extern T327Game D_005BE140` against sugoroku.h's type (the unit
    does not include sugoroku.h).
  - Guide §6: "tu_00327170 ..., tu_0016B1C0 ... and tu_001652F0 ... promoted" (batch 196's
    idioms and the zero-word rule); the headers table's types.h row.
  - The staging files `staging/tu_00327170.c`, `staging/tu_0016B1C0.c`, `staging/tu_001652F0.c`
    are deleted.
