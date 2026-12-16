# Batch 223 (real build): promote tu_0034D1E0, apply the fix files of batch 224

## Summary

- Step 1: tu_0034D1E0 (0x34D1E0-0x3524F0) promoted from `staging/tu_0034D1E0.c` (batch 222):
  21 of 25 functions C (0x2AA0 bytes), the four large ones asm as batch 222 left them; nothing
  parked. sha1 OK at the first build. New header `include/tu_0034D1E0.h` for StateTreasures.c.
  (part 1)

## Step 1: tu_0034D1E0 promoted

- **Row change alone first** (`config/file_map.csv`): the `.rodata` row tu_0034D1E0
  0x399F50-0x39B568 cut into tu_0034D1E0 0x399F50-0x39A270, tu_003524F0 0x39A270-0x39A2D0 and
  `unknown_0039A2D0` 0x39A2D0-0x39B568 (owners open), as the main session decided. configure +
  ninja: sha1 OK, progress unchanged (61.198%, 3689 functions).
- `config/units.csv`: `tu_0034D1E0,c,0x34D1E0-0x3524F0,0x39A190-0x39A270,0x36FD00-0x36FD40,0x39C318-0x39C320`
  (after tu_003498E0); configure; `tools/promote.py tu_0034D1E0` (25 functions, 21 C, 4
  INCLUDE_ASM, no parked); `staging/tu_0034D1E0.c` deleted. Harness `--data`: 21 / 21 MATCH, all
  data OK. sha1 OK at the first build: 61.691% (3710 functions, 127 C units).
- **`.rodata`**: units.csv takes one range per section, so the two stretches the decision expected
  (0x399FF0-0x39A000 "%d" and 0x39A190-0x39A270) cannot both come from C. With "%d" a C literal
  `tools/rodata_range.py tu_0034D1E0` gave 0x399FF0-0x39A000 (it stops at D_0039A001, a folded
  label StateTreasures.c uses), and then the two C jump tables would have nowhere to go. So
  func_0034F0C0 passes `extern char D_00399FF0[]` ("%d", kept in asm data; same code, MATCH) and
  the tool then gives **0x39A190-0x39A270** (D_0039A190 "?????", D_0039A198 "%s",
  jtbl_0039A1A0 of func_0034FAA0, jtbl_0039A200 of func_00350730 - all `ok`, only C users). The
  tables D_0039A000 .. D_0039A14C stay asm chunks (`extern`): D_0039A000 / D_0039A001 /
  D_0039A0A8 / D_0039A0A9 / D_0039A0B0 are byte items at odd addresses (folded labels),
  D_0039A140 / D_0039A14C words of the asm func_0034FF80. Putting them in one range with
  `INCLUDE_RODATA` lines was not tried (mwccgap's `const u8 X[n]` replacement would 16-align the
  0xA7-byte D_0039A001).
- **`.data` 0x36FD00-0x36FD40 / `.sdata` 0x39C318-0x39C320**: `tools/users.py D_0036FD00
  D_0039C318` - only func_00351E80 / func_0034E8B0 (their initialiser templates); from C, data OK.
- `.bss` stays extern (`T34DWork D_005F3EB0`).
- **Linkage**: `tools/static_scan.py tu_0034D1E0` listed 9 (batch 222's twelve minus the three
  asm ones); `tools/make_static.py` made them static, then func_0034FA70 fell to 33.3%: with its
  callee func_0034F9B0 static it keeps `cur` in a1 across the call (the original saves it). So
  **func_0034F9B0 stays global** (a comment at the definition says why); the other eight are
  static (0x34E670, 0x34EE60, 0x34F0C0, 0x34F2F0, 0x34F7B0, 0x34FAA0, 0x350C10, 0x351E80).
- **Header `include/tu_0034D1E0.h`** (new): the 13 functions StateTreasures.c calls with the
  definitions' types (`struct CpBuf *`, `int *l`). StateTreasures.c includes it, dropped its 13
  local copies (`void *` / `TrList *`) and casts `(int *)&W.list[k]` at its five list calls (MWCC
  refuses the implicit `TrList *` -> `int *`). StateTreasures.c 16 / 16 MATCH, its parked
  func_001EED10 99.5% as its header - no function needed a local declaration. The unit includes
  the header and dropped its own copies of the 13.
- **func_0030C740**: the unit includes `include/tu_0030BFF0.h` and dropped its local copy (same
  type). func_00315070 / func_00315300 / func_00317F30 (tu_0030BFF0.c) stay local: ScenePreBattle.c
  (which includes tu_0030BFF0.h) and tu_002ED2E0.c declare func_00315300 / func_00317F30 with
  their own parameter types.
- `tools/harness_all.py`: 127 units, 0 bad; `tools/check_parked.sh`: 204 OK, 0 BROKEN.
- Guide: header table row for `tu_0034D1E0.h`, §6 block "tu_0034D1E0 promoted" with batch 222's
  idioms.
- Chore: the four empty (untracked) directories under `staging/nonmatching/` removed.

## Step 2: the fix files of study 224 (part 2)

Each applied with `tools/apply_variant.py src/<Unit>.c staging/fixes/<Unit>__<func>.c fix`, the
fix file's long header replaced by a short comment at the definition, its head declarations
moved where the unit keeps them; `mwcc_try.py --data`, `ninja` (sha1 OK) and
`tools/check_parked.sh nonmatching/<Unit>` after each unit; the parked file and the fix file
removed.

| unit | function | size | was | now | unit check | notes |
|---|---|---|---|---|---|---|
| tu_001B5390 | func_001B70C0 | 0x510 | 94.1% | MATCH | 40 / 40 | `#include "vu0.h"` moved to the unit's include list; `extern int D_0039C3C8` (cmnparts.c declares the same - a header candidate), T1B5IVec and t1b5_scr above the function |
| tu_001F2180 | func_001F51C0 | 0x2C0 | 97.1% | MATCH | 48 / 48 | made static (`tools/static_scan.py` listed it; unit 48 / 48, parked func_001F4A20 67.1% unchanged); the unit's header now says 48 C, 1 parked |
| tu_003498E0 | func_0034A040 | 0x660 | 98.3% | MATCH | 2 / 2 | T349Mat into the unit's types, D_003996F0 / D_00399700 into a data section (externs, asm data), T34A_MAX0 above the function; the unit's "Data:" comment rewritten. The parked func_00349C10 stays a standalone file with its own T349Mat (97.4%) |
| tu_00250FD0 | func_00252270 | 0x1D0 | 94.0% | MATCH | 26 / 26 | the unit's status line now 26 of 30, 4 parked (their scores unchanged) |

All four held in the real build (sha1 OK after each). `tools/static_scan.py` on the four units:
tu_001B5390 lists func_001BE520 (not touched - an older candidate, not this batch's), tu_001F2180
func_001F51C0 (made static), the other two none. `tools/harness_all.py` 127 units 0 bad,
`tools/check_parked.sh` 200 OK, 0 BROKEN.

- Guide §6 "Register numbering": the study's three idioms (later webs in a later loop; a counter
  against a compiler IV = reuse the earlier loop's counter; joint sweeps). Guide §8: "a loop
  counter against a compiler-made pointer IV" taken out of the open classes (pointing at the
  idiom).
- **Not done: the brief's §5 line** "a loop counter against a compiler-made pointer IV - those are
  open". The queue item asks to drop it, but the brief's hard rules (§2) forbid an agent to edit
  `docs/agent_brief.md`, and the commit script does not commit it. Left for the main session.
- func_00348540 (tu_00348540): its parked file now has the study's form `for (e = p, i = 0; ...)`
  in the first loop: **94.3%** (13 bad; was 93.4%), header rewritten (one "best" score first),
  the unit's NON-MATCHING comment says 94.3%.
- Correction: part 2's commit message says "0xCF0 bytes"; the four functions are **0x1000** bytes
  (0x510 + 0x2C0 + 0x660 + 0x1D0).

## Step 3: study 224's leads (part 3)

| unit / function | was | now | runs | what |
|---|---|---|---|---|
| tu_003498E0 func_00349C10 (0x430) | 97.4% | **MATCH** | 2 (18 + 6 versions) | the GIF tag as a u64 local with two definitions, `u64 v = o->f1C * 2; v \|= 0x2026400000008000; q = SPR(u64 *, 0x158); q[0] = v; q[1] = 0x41;` in the body |
| tu_00167600 func_00168AD0 (0x7E0) | 84.8% | 84.8% | 1 (5) | nothing - see below |
| tu_001E2F60 func_001E44D0 (0x260) | 88.0% | 88.0% | 1 (5) | nothing - see below |

- **func_00349C10**: run 1 (template `scratch_223/t_9c10.c`, 18 versions: the order of the head's
  first definitions - the corner table `t` before / after the transpose, a ternary - times six
  spellings of the GIF tag: the inline, an inline with a copied `k = n`, one taking `o`, `i` or `j`
  assigned o->f1C first, the tag in the body as one expression): the head orders change nothing
  (the transpose first breaks the function, 65%), the tag in one expression 92.5%, the rest 97.4%.
  Run 2 (six two-definition forms): only a **u64** local defined twice matches; an `int k = o->f1C;
  k = k * 2;` (four placements, also with `i` / `j` reused) stays at 97.4%. So the first-definition
  idiom of the study was not what decided it; the brief's two-definition rule (§5, "Two values live
  at the same time with their registers swapped") was - with the 64-bit type of the value the
  store takes. Written into `src/tu_003498E0.c` with the parked file's helpers (the PKT macros,
  t349TransposeMatrix, t349Outside, t349Dma; the inline t349Gif dropped), `#include "macros.h"`,
  the externs D_003996B0 / D_003996D0 in the data section: 3 / 3 MATCH, sha1 OK; the parked file
  removed (`nonmatching/tu_003498E0/` is empty). **tu_003498E0 is complete** (3 of 3). Its four
  `.rodata` items (0x3996B0-0x399710) now have only C users; they stay externs (defining them in
  C was not tried).
- **func_00168AD0 / func_001E44D0**: the study's idiom 2 (a counter reused from an earlier loop =
  a later web, numbered after the IV, lower register) points the wrong way for both: there the
  ORIGINAL has the counter in the higher register and the IV lower (func_00168AD0: i s2 / IV s0;
  func_001E44D0: i s3 / offset s1), ours the reverse - ours already numbers the counter after the
  IV. One run each: func_00168AD0 - the counter as a reuse of `n` 76.9%, `i` declared first 81.4%,
  `i` doing n's job before the loop 82.2%, a do-while 84.8%; func_001E44D0 - `i = j;` before
  func_001E4370 (an earlier web) 81.6%, the double guard 85.5%, a block-local `i` 88.0%. Recorded
  in both parked headers. What numbers our counter after the IV is the open question (a miniature
  of one of them would tell).
