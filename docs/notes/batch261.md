# Batch 261 (real build): promote the other six files of batch 268 (queue item 261)

## Part A

### Summary

- **One group of six files promoted with `tools/promote_group.py`** (the pilot of the promotion
  in groups): tu_001A1CA0, tu_001A7980, tu_001A7B50, tu_001A7EA0, tu_001A8A00, tu_001D5280 -
  six new C units (rows as batch 268 / the decision under the item; no data ranges). 10
  functions in C (4112 bytes); 3 stay `INCLUDE_ASM` (func_001A1CA0 parked 92.0%, its file moved
  to `nonmatching/tu_001A1CA0/`; func_001A7EA0 0x9C0 and func_001D5310 0x430 for Part C).
- **Two waiting matches applied**: func_00335220 (tu_00332E20, 0x150; study 286's fix file) and
  func_002C04C0 (tu_002BBF00, 0x10B0; batch 277's version `direct_ocf`). Their parked files and
  the fix file are deleted.
- Total: **12 functions, 8720 bytes**. Nothing parked or tried new.

### Per-function table

| unit | function | size | runs | what |
| --- | --- | --- | --- | --- |
| tu_001A1CA0 | func_001A1E00 | 0xB0 | 0 | staging file as written (batch 268) |
| tu_001A7980 | func_001A7980 / func_001A79D0 / func_001A7AA0 | 0x50 / 0xD0 / 0xB0 | 0 | as written |
| tu_001A7B50 | func_001A7B50 (static) / func_001A7D60 | 0x210 / 0x140 | 1 (--data after static) | as written; func_001A7B50 made static (only func_001A7D60 calls it), still MATCH |
| tu_001A7EA0 | func_001A8860 | 0x1A0 | 0 | as written |
| tu_001A8A00 | func_001A8A00 (static) / func_001A9110 | 0x710 / 0x100 | 1 (--data after static) | as written; func_001A8A00 made static (only func_001A9110 calls it), still MATCH |
| tu_001D5280 | func_001D5280 | 0x90 | 0 | as written; **stays global**: its only caller func_001D5310 is asm (brief §5) |
| tu_00332E20 | func_00335220 | 0x150 | 1 | `apply_variant.py ... fix --func-only`; the unit's `void func_003355B0(O33 *o, int k);` moved up above it (it stood below func_003355B0's INCLUDE_ASM line); unit 60/60 |
| tu_002BBF00 | func_002C04C0 | 0x10B0 | 2 (--variants, --data) | `apply_variant.py ... direct_ocf` (whole head: its typedefs / inlines); the long parked header comment cut to a short MATCH note + the history; unit 22/22 |

### Step 2 (prototypes)

Nothing to change: every caller's prototype of the ten new C functions already has the
definition's types (all `int` / pointer parameters, no narrow ones): tu_002C2160.c,
tu_0030BFF0.c (func_001A7980 / func_001A7AA0), PartsSugo6.c (func_001A7D60), types.h
(func_001A9110, func_001A8860 - only their comments changed from "asm" to "C, batch 261"),
the parked nonmatching/tu_002691D0 files and the former func_002C04C0 file. func_001A1E00 has no
C caller (tu_001D34B0's func_001D37B0 is asm).

### New idioms

- *A loop's close inverted around the body's first load* (ours `beqz join; nop; b body; lw`,
  the original `bnez body; nop; b join; nop`): `#pragma opt_optimizecontrolflow off` around the
  function (func_002C04C0) - appended to `docs/guide/idioms.md`, one line in the `[flow]` part
  of `docs/guide/index.md` (`tools/guide_index.py --check`: INDEX OK 364). Batch 268's six
  idioms were already in the guide (batch 259 added them with the first six files).
  func_00335220's "copy use" idiom is in the guide since study 286.

### Timing (the pilot of the promotion in groups)

| group | files | first edit -> commit start | commit script |
| --- | --- | --- | --- |
| 1 | the six files + the two applied matches | 21:58:58 UTC -> about 22:05 UTC (~6 min, of which `promote_group.py` 38 s: configure 14 s split + 4 s copy-back, six `promote.py`, `--data`, parked check, static scan) | the batch 261 commit's time in `git log` is the end; its `timing:` line is in the final report |

The group's fixed cost is one configure (~18 s) and one commit check instead of six of each:
batch 259 measured about 410 s per promoted file (330 s fixed), so six files cost about 41
minutes then; this group took about 6 minutes of work plus one commit check.

### What remains

- Part B: step 3 (a), the prototype sweep (`tools/proto_sweep.py`).
- Part C: step 3 (b), func_001D5310 (0x430, src/tu_001D5280.c), func_00196450 (0x640, in
  src/tu_001961E0.c since batch 259), func_001A7EA0 (0x9C0, src/tu_001A7EA0.c).
- Parked: func_001A1CA0 92.0% (nonmatching/tu_001A1CA0/func_001A1CA0.c, not retried).
- The joins batch 268 suggested (tu_001A7980 + tu_001A7B50 one file; tu_001A8A00 as the head of
  tu_001A9210.c) stay backlog candidates.

### For the next review

- `tools/promote_group.py` worked as written for six plain files (exit 0, one table, the static
  candidates named). It lists a static candidate whose only caller is an asm function of the
  same unit (func_001D5280); the brief keeps those global, the tool could say so itself.
- `tools/apply_variant.py` without `--func-only` copies the parked file's long header comment into
  the unit; it has to be cut by hand (here: func_002C04C0).
