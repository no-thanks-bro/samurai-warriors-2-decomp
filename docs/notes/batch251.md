# Batch 251 (real build): promote the seven staging files of batches 254 and 256

## Summary

Queue item 251, in the order of the main session's decisions (a commit after each promotion).

- **tu_002DB8E0** (0x2DB8E0-0x2DBD20): 6/6 C, no data, sha1 OK at the first build.
- **tu_002DBD20** (0x2DBD20-0x2DC210): 4/4 C, no data, sha1 OK at the first build; new headers
  `include/tu_002DB8E0.h` / `include/tu_002DBD20.h` (tu_00161620.c's six local copies and
  StateBattle.c's `int a` copy of func_002DBF60 dropped).
- **tu_002DC210** (0x2DC210-0x2DC670): 2/2 C; `.data` 0x36D620-0x36D730 (D_0036D620, `u16
  [27][5]`) defined in C - sha1 OK with it (first built with the data column empty: OK too).

## Promotion 1: tu_002DB8E0

- `config/units.csv`: `tu_002DB8E0,c,0x2DB8E0-0x2DBD20,,,` after ScenePreBattle (data columns
  empty). `config/file_map.csv` / `config/functions.csv` already had the row and the tu_name.
- configure + `tools/promote.py tu_002DB8E0`: 6/6, `--data` clean, no `LABELS:`; `ninja` sha1 OK
  at the first build.
- Linkage as decided: the three springs func_002DB8E0 / func_002DBA40 / func_002DBAB0 static
  (they already were in the staging file), the three wrappers global. `tools/static_scan.py
  tu_002DB8E0` (staging file deleted first): no candidate.

## Promotion 2: tu_002DBD20

- `config/units.csv`: `tu_002DBD20,c,0x2DBD20-0x2DC210,,,` after tu_002DB8E0 (no data; D_00377170
  stays types.h's extern). configure + `tools/promote.py tu_002DBD20`: 4/4, `--data` clean, no
  `LABELS:`; `tools/static_scan.py tu_002DBD20`: no candidate (all four have callers outside).
- Prototypes (step 2; baseline `tools/harness_all.py` 173 units bad 0, `tools/check_parked.sh`
  232 files OK 232 / MATCH 2 - identical after the step):
  - new `include/tu_002DBD20.h`: func_002DBD20 / 0x2DBDE0 / 0x2DBE10 with the definitions' types
    and **`void func_002DBF60(T2DBCam *cam, QVec *v)`** with the camera as an incomplete
    `typedef struct T2DBCam T2DBCam;` (the unit's layout is `struct T2DBCam {...}` now).
    StateBattle.c had `void func_002DBF60(int a, QVec *v)`: it includes the header and casts
    `(T2DBCam *)D_004C3F50[i].f0` at its one call - same code.
  - new `include/tu_002DB8E0.h`: the three wrappers func_002DBC30 / 0x2DBC80 / 0x2DBCD0 (the
    unit includes it).
  - tu_00161620.c includes both and dropped its six local copies (they agreed already).

## Promotion 3: tu_002DC210

- `config/units.csv`: first `tu_002DC210,c,0x2DC210-0x2DC670,,,` after tu_002DBD20; configure +
  `tools/promote.py tu_002DC210`: 2/2, `--data` clean, no `LABELS:`; `ninja` sha1 OK.
- Then the data step of the decision: `tools/refs.py D_0036D620` = only func_002DC210 /
  func_002DC500 (this unit). The table is defined in C, `u16 D_0036D620[27][5] = {...}` (the 135
  values written from the asm data file by a scratch script; the row's last 2 bytes are padding),
  the row is `tu_002DC210,c,0x2DC210-0x2DC670,,0x36D620-0x36D730,`. `--data`: `data OK
  D_0036D620 .data size 0x10e @ 0x36d620`; `ninja` sha1 OK (the linker pads to 0x36D730, a
  16-aligned start, so no `.data.chunk` fixup is involved).
- Linkage: `tools/static_scan.py tu_002DC210`: no candidate.
- Prototypes: not part of the decision. tu_00151020.c declares `func_002DC210(Rec0F0 *, int)`
  and tu_00161620.c `func_002DC500(T161Rec *, f32)` against the definitions' `T2DCRec *` (the
  same record, three views) - left local; a header would need an incomplete `struct T2DCRec` and
  casts in two units and three tu_00151020 parked files.
