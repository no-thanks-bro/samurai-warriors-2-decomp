# Batch 243 (real build): promote the units of batches 244 and 242

## Summary

Queue item 243. Order as decided: batch 244's two units first, then batch 242's four.

- **tu_00102A50** (0x102A50-0x103060, the allocator): 11 of 13 C, 2 parked
  (func_00102BA0 94.3%, func_00102FF0 86.7%). sha1 OK at the first build.
- **tu_00103060** (0x103060-0x104290, the pads / multitap): 19 of 20 C, 1 parked
  (func_001038F0 87.8%). sha1 OK at the first build.

## Part 1: tu_00102A50 and tu_00103060 (batch 244's staging files)

- `config/units.csv`: `tu_00102A50,c,0x102A50-0x103060,,,` and
  `tu_00103060,c,0x103060-0x104290,,,` after `file`'s row (main's row tu_001029F0 stays an
  asm row between them). The file map's `.text` row keeps its name
  `tu_00103060_pad_multitap`: units.csv's name wins in configure.py, nothing needed it equal.
- `tools/promote.py` on both, the three parked files moved to `nonmatching/<Unit>/` (headers:
  "standalone file", re-run paths without `staging/`), promote.py's doubled-parenthesis
  NON-MATCHING comments rewritten in the usual short form. `--data`: 11/11 and 19/19, no data
  from C, no `LABELS:` line; `ninja` sha1 OK; `tools/static_scan.py`: no further static
  candidates (5 and 11 statics as the staging files had them); `tools/check_parked.sh`: the
  three parked scores as their headers (94.3 / 86.7 / 87.8%).
- **Pad record type (the main session's decision)**: new header `include/tu_00103060.h` with
  `T103Flags`, `T103Pad` (now `struct T103Pad`) and `extern T103Pad D_0043FA00[]`, plus the
  pad unit's global prototypes; `include/types.h` includes it at the top and its `Pad68` is
  `typedef T103Pad Pad68;`. To keep the readers' `pd->f64 & 1` / `pd->f65 & 1` (types.h
  padn_ok) as they are, the two flag bytes are anonymous unions in T103Pad:
  `union { T103Flags fl; u8 f64; };` and `union { struct { u8 ok : 1; u8 pad65 : 7; }; u8 f65; };`
  (MWCC accepts the anonymous struct of bitfields). `tools/harness_all.py` (158 units, bad 0)
  and `tools/check_parked.sh` (223 files, identical output to the run before the change):
  **every unit and parked score the same - that is the declaration now.** The pad unit
  includes only `tu_00103060.h` (and vu0.h), not types.h.
- Prototypes moved into `tu_00103060.h` with the definitions' types (all users agreed):
  `int func_00103810(int on)` (out of types.h), `func_00103FE0` / `func_00104050`
  (tu_00100240.c's local copies dropped), `int func_001040E0(void)` (saveload.c's dropped),
  and the rest of the unit's globals. The parked StateConfig `func_001EA8C0.c` keeps its own
  `func_001036C0(int port, int on)` line (same type).
- `include/linkdata.h`: the allocator's four lines are tu_00102A50.c's definitions now (the
  comment said "still asm"). `func_00102B50` / `func_00103030` have no C caller outside the
  unit (only the asm tu_00106300_cdvd_dma): no header line.
- **File map `.bss` row** (decision): `tu_00103060_pad_multitap` 0x43F500-0x46FC20 now ends at
  0x43FC10, and 0x43FC10-0x46FC20 is a row of its own, `unknown_0043FC10` (owner open: the
  0x30000-byte buffer D_0043FC10 and D_0046FC10 / D_0046FC14, used by tu_00104290 ..
  tu_00105100, tu_00106300_cdvd_dma, tu_0017B170_gs_dma). `ninja` sha1 OK after it.
- Guide: §6 block "The allocator and the pads" (batch 244's idioms + the shared-record header);
  §4 headers table row `include/tu_00103060.h`.
