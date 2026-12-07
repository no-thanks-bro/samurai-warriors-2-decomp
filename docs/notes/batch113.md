# Batch 113 (real build): promote tu_001DB650, Stage's two "MATCH" parked files, large functions

Queue item 113.

## Summary

- **Part 1: tu_001DB650 promoted** (new unit, 0x1DB650-0x1DD9B0, the battle unit groups of
  batch 112): `config/units.csv` row `tu_001DB650,c,0x1DB650-0x1DD9B0,,,` between StateBattle
  and tu_001DDC50 (no data ranges), configure, `tools/promote.py tu_001DB650`, the two parked
  files moved to `nonmatching/tu_001DB650/` (re-run paths fixed), `staging/tu_001DB650.c` and
  `staging/nonmatching/tu_001DB650/` deleted. **sha1 OK at the first build**; 29 functions
  (0x1BE4 bytes) added. The unit keeps batch 112's private views for now (part 2 settles the
  shared declarations).
