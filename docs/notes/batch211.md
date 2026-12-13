# Batch 211 (real build): tu_001C3350 joins tu_001BF8E0; tu_0016B6D0 and tu_0016B970 promoted

## Summary

(in progress)

## Part 1: tu_001C3350 joins tu_001BF8E0

### Step 1: the merge alone

- `config/units.csv`: `tu_001BF8E0,c,0x1BF8E0-0x1C40D0,0x377DD0-0x377DF0,,` (was ...-0x1C3350).
- `config/file_map.csv`: the `.text` rows tu_001BF8E0 (0x1BF8E0-0x1C3350) and tu_001C3350
  (0x1C3350-0x1C40D0) joined into one row tu_001BF8E0 0x1BF8E0-0x1C40D0 (24 funcs); the `.bss`
  rows 0x4E5BE0-0x4FC4B4 (tu_001BF8E0) and 0x4FC4B4-0x4FC500 (tu_001C3350) joined as one row
  tu_001BF8E0 0x4E5BE0-0x4FC500 (the block D_004E5BE0 and its tail D_004FC4AC .. D_004FC4F0).
- `config/functions.csv`: tu_name of 0x1C3350 / 0x1C39D0 / 0x1C3D80 / 0x1C3DB0 set to
  tu_001BF8E0.
- `src/tu_001BF8E0.c`: four `INCLUDE_ASM("asm/nonmatchings/tu_001BF8E0", ...)` lines after
  func_001C32E0.
- configure + ninja: sha1 OK at the first build, progress unchanged (57.239%, 3511 functions).
