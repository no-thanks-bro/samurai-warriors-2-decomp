# Batch 207 (real build): the fix files of study 208, then the large functions left

## Summary

- Part 1: the five fix files of study 208 applied, one unit each, all hold in the real build
  (sha1 OK): tu_00329680 func_00332030 (0x2E0), tu_001F6F20 func_001F8580 (0x2F0), tu_001B5390
  func_001B6660 (0x1A4) and func_001BB4A0 (0x700, already C: its volatile view replaced by the
  plain member `W.flag`), tu_00327170 func_003271F0 (0x5E0). Four new C functions (0xC04 bytes
  + the replaced func_001BB4A0); four parked files removed; the five fix files deleted.
  `tools/harness_all.py`: 120 units, bad 0.
- Guide §6 "Re-reads" has the study's rules (stored byte / halfword forwarded only from a
  whole object; pointer stores and member loads keep their order; a `volatile T *p` parameter
  for "every read fresh"; the unit-.bss-as-one-struct rule now covers .sbss bytes and a .bss
  tail).

## Part 1: the fix files (study 208, `docs/notes/batch208.md` §6)

| unit | function | size | result | what was done |
|---|---|---|---|---|
| tu_00329680 | func_00332030 | 0x2E0 | MATCH, 31/31 | typedef T329Ev + `extern T329Ev D_005BE120;` + `#define T329_EV` after the unit's event-byte externs (the incomplete arrays stay for the other functions), `apply_variant.py --func-only` |
| tu_001F6F20 | func_001F8580 | 0x2F0 | MATCH, 45/45 | `apply_variant.py` (no head); the fix file's long header replaced by a short comment; the unit's "Parked:" line updated |
| tu_001B5390 | (a) T1B5Work | - | - | completed to 0x2B50: `fade[4]` 0x2B3C, `msg[8]` 0x2B40, `flag` 0x2B48, `pad2B49[7]` |
| tu_001B5390 | func_001B6660 | 0x1A4 | MATCH | `--func-only`, the head's two inlines `t1b5_fmax` / `t1b5_mapy` put above the function |
| tu_001B5390 | func_001BB4A0 | 0x700 | MATCH (was MATCH with volatile) | both flag reads `W.flag`; 35/35 |
| tu_00327170 | func_003271F0 | 0x5E0 | MATCH, 14/14 | the six `extern u8 D_0039C7D0..5` became `T327Sb` at D_0039C7D0 (`#define T327_SB`), every code use renamed (`phase / n / cur / next / hold / step`) in the unit and in the parked func_00327EA0.c / func_003283A0.c (comments keep the addresses); `--func-only` |

The rename of tu_00327170 was done with a small script (comments and strings skipped; a regex
`\bD_0039C7D[0-5]\b` -> `T327_SB.<member>` on the code after the struct). Parked scores of
tu_00327170 after the rename: func_00327EA0 98.4%, func_003283A0 93.3%, func_00329370 96.9%
(all unchanged).
