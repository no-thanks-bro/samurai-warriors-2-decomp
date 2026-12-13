# Batch 205 (real build): promote tu_001FEBA0 and tu_00260250

## Summary

- **tu_001FEBA0 promoted** (staging file of batch 204): new C unit 0x1FEBA0-0x204B00, 9 of 16
  functions C (all MATCH), 7 `INCLUDE_ASM` (two of them parked: func_00202100 89.4%,
  func_00203690 96.7%, now in `nonmatching/tu_001FEBA0/`). sha1 OK at the first build.
  - `config/units.csv`: `tu_001FEBA0,c,0x1FEBA0-0x204B00,0x37BB40-0x37BB80,,` between
    StgTexture and tu_00204B00. `.rodata` = func_00204350's two jump tables (`--data`: both OK);
    `.data` 0x369130-0x369150 stays extern (its users func_001FF360 / func_00201470 are asm).
  - `.bss` boundary (the main session's decision, one look): `tools/users.py` for D_00583100,
    D_005833E0, D_005833E8, D_00583488 (every symbol of 0x583100-0x583498) lists tu_00151020,
    tu_001A1EB0, tu_001FEBA0, tu_00250FD0, tu_00260250, tu_00268030, tu_002691D0, tu_0026A1B0 -
    no user in StgTexture.c. The file map's `.bss` split StgTexture.c / tu_001FEBA0 moved from
    0x583498 to 0x583100 (`config/file_map.csv`; labels only, the symbols stay extern). sha1 OK.
  - Linkage: `tools/static_scan.py tu_001FEBA0` gave 5 candidates; **4 made static**
    (func_001FF2D0, func_00201FA0, func_00203E20, func_00204790). func_00202090 stays global:
    static, it took the parked func_00202100 (its caller) from 89.4% to 83.2%.
  - Guide §6: block "tu_001FEBA0 ... promoted (batch 205)" with batch 204's idioms.
  - No shared header: the unit's types (T1FEHud, T1FEBuf, ...) stay local (batch 204's list);
    D_004E2F84 / D_004E2F88 local externs.
