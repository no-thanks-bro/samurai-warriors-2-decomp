# Batch 259 (real build): promote the six files of batch 266 and six of batch 268

## Summary

Queue item 259, in the order of the main session's decisions (a commit after each promotion).
Work in progress - the totals follow at the end.

## Promotion 1: tu_0015FB70 (character helpers on tu_00151020.c's types, 4 / 4)

- `config/units.csv`: `tu_0015FB70,c,0x15FB70-0x15FE20,,,` after tu_00151020 (its own row, as
  decided - not tu_00151020.c's tail). File-map row and the 4 tu_names were already
  `tu_0015FB70`. No data (`tools/rodata_range.py --staging`: no .rodata).
- configure + `tools/promote.py tu_0015FB70`: 4 / 4, `--data` clean, no `LABELS:`.
- Linkage: `tools/static_scan.py tu_0015FB70` (staging file deleted first): no candidate - all
  four are used outside (tu_00167600, MotionManager, tu_001F2180).
- Prototypes (step 2; baseline `tools/harness_all.py` 194 units bad 0, `tools/check_parked.sh`
  241 OK / MATCH 2): **new `include/tu_0015FB70.h`** with the definitions' types
  `void func_0015FB70(Chara *o, u16 id)` and `void func_0015FB90(Chara *o, Chara *p)`;
  tu_00167600.c, tu_0024DFE0.c and tu_0031EF00.c dropped their local `(Chara *o, int k)` copies
  and include it (every call passes a constant: same code), the unit includes it too, and the
  parked `nonmatching/tu_0024DFE0/func_0024E240.c` dropped its `int` copy (it would conflict).
  tu_001F2180.c keeps its `(T1F2Chr *c, int k)` view (a differing struct view stays local).
  func_0015FD50: MotionManager.c's local view is `int func_0015FD50(void *p, void *q, u8 k)` now
  (the definition returns 0 / 1; the void * views of the motion set stay local, like
  func_0015FD30's). `tools/harness_all.py` 194 units bad 0, `tools/check_parked.sh` identical.

## Promotion 2: tu_0015FE20 (a small game state: init / exit / update, 5 / 5)

- `config/units.csv`: `tu_0015FE20,c,0x15FE20-0x15FFD0,,,` between tu_0015FB70 and tu_0015FFD0.
  File-map row and the 5 tu_names were already `tu_0015FE20`. No data.
- configure + `tools/promote.py tu_0015FE20`: 5 / 5, `--data` clean, no `LABELS:`.
- Linkage: **all five static** - `tools/static_scan.py` listed all five, and the entries reach
  their state table the way StateInitialize.c's / tu_0015FFD0's do: the table in `.rodata`
  0x374300 holds them as raw words with no symbol (0x3746D0-0x3746E0: 0x15FF30, 0x15FFB0,
  0x15FE40, 0x15FE30, 0x15FE20), so a static entry needs no relocation. `tools/make_static.py`,
  still 5 / 5. The mode inlines t15e_mode_req / t15e_mode_step stay local copies of
  tu_0015FFD0.c's tt_mode_req / tt_mode_step (no decision asked for a shared header).
- `tools/verify.sh` prints a `timing:` line now (configure / ninja / progress + units / total
  seconds, report only) - for the timing table at the end.
