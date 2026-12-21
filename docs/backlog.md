# Backlog

Not yet queue items — the main session picks from here at a checkpoint and searches it
for a unit or function name when it writes an item. Agents do not read this file.
Older bullets (batches 60–216) are in `docs/backlog_archive.md`.

Older bullets (batches 60–216: parked functions with their leads, study candidates, header
candidates, chores) are in `docs/backlog_archive.md` — search it for a unit or function
name when an item is written; do not read it through.

- From batches 287–302 (2026-12-21; the newest state - where a bullet below disagrees,
  this one holds): 267 functions are left - 52 untried (241k bytes), 207 parked (214k
  bytes), 8 others; `staging/` holds no file. **Fresh, not in the queue yet**
  (`tools/next.py --state untried`): tu_0027C110's func_00281420 (0xA60), func_0027DF30
  (0xC70; it owns the table D_0036C9F0, `.data` 0x36C9B0-0x36C9F0), func_0027CBB0,
  func_00281FD0 - wait until one of the unit's two parked functions shows the unit's
  register forms (item 306 Parts B / C); MotionManager func_001718D0 (0xEC0),
  func_00174ED0 (0x1AD0); tu_00151020's last one after item 293; func_0017DAE0 (0x1BE0,
  the marker quad of func_0021CC70 / func_00181470); then the functions above 0x1400
  (about thirty; the giants func_00149B00 0x3C60, func_00273AA0 0x2EE0, func_00270C00
  0x2EA0 last). **Parked, close** (item 306): func_0025F040 99.8%, func_0027EBA0 93.5%,
  func_0027C110 66.8%. **Parked, dropped from study items:** func_0034CC10 97.6% (a
  select MWCC did not rebuild; the pragma costs the stage-word selects; an a0 / a1 swap
  of its own), func_0023FD00 99.0%, func_001A50E0 88.3%. **Parked, the cast or the
  rules did nothing:** func_00218550 74.2%, func_001ADFD0 90.4%, func_00276CA0 87.1%,
  func_00277330 85.0%, func_00202CA0, func_00199120 98.5%, func_001EB700 98.6%,
  func_0023ADC0, func_003205E0, func_00298590, func_0029A6F0. **An idea, not a part:** a
  parked file whose diff shows the argument copies of a call to a C callee swapped
  around the delay slot may have the callee's parameter order wrong (func_001D1480,
  batch 302 Part B) - only for a file whose own diff shows it. **Chores:** D_0039C56C
  and D_004E2FB4 are declared locally in several units (a header move);
  `tools/check_fixes.py` could run `tools/check_parked.sh` on the unit's parked files
  after `--apply`; Stage's func_00195130 / func_001954B0 wait on func_00194F50 (87.3%).
- From batches 283–298 (2026-12-20): 278 functions are left - 62 untried (275k bytes), 208 parked (213k
  bytes), 8 others; `staging/` holds no file. **Fresh with a twin, not in the queue yet**
  (`tools/next.py --state untried`): func_00281420 (tu_0027C110, 0xA60, 0.40),
  func_0027DF30 (0xC70, 0.37), func_00178CC0 (MotionManager, 0xC30, 0.36), func_00265BD0
  (tu_00260250, 0x1780, 0.37), func_00281FD0 (tu_0027C110, 0x1700, 0.36); then the
  functions above 0x1000 with a twin under 0.3 (about forty; the giants func_00149B00
  0x3C60, func_00273AA0 0x2EE0, func_00270C00 0x2EA0 last). **Parked, with a lead**
  (item 302): func_0018B1B0 92.8%, func_001D0F10 98.8%, func_0034CC10 97.6%,
  func_0021CC70 96.8%; func_001A50E0 88.3% (a colouring question: v0 kept busy across a
  store tail); func_0023FD00 99.0% (LICM's separate preheader block, three forms spent).
  **Parked, tried, no lead:** func_00276CA0 87.1%, func_00277330 85.0%, func_00277A00
  48.8% (their misses are in the loop bodies); Stage's func_00195130 / func_001954B0
  wait on func_00194F50 (87.3%). **Left in units:** PartsSugo6 nine asm functions (three
  parked), MiniMap func_00218550 (73.9%) and func_0021CC70, effect three (all parked).
  **Chores:** the 28 functions `tools/static_scan.py` now lists as "stays global (asm
  caller)" are left as they are; two small header moves named at the end of
  `docs/notes/batch257.md`; the open tool wishes are item 289 Part A.
- From batches 269–294 (2026-12-20): **everything matched is in the build; `staging/` holds no file.**
  292 functions are left (`tools/next.py`; `tools/untried.py` by unit: tu_002691D0 six
  untried / 43 kB, tu_00151020 seven / 31 kB, tu_0027C110 seven / 24 kB, MotionManager six
  / 23 kB, tu_00260250 three / 18 kB, tu_00147B30 two / 18 kB, tu_001B5390 three / 17 kB).
  **Parked, with a lead** (items 296 / 257): func_001A50E0 86.2%, func_00298390 95.2%,
  func_00354B20, func_0019D730 98.0%, func_002191D0 98.8%, func_0034CC10 96.0%,
  func_002CBBD0 99.9%, func_001EED10 99.5%, func_0023FD00 99.0%, the three tu_002691D0
  files with the `h` / `r` prologue. **Parked, tried, no lead:** study 292's seven misses
  (func_0021F9B0, func_00288190, func_002AD970, func_0018D8E0, func_001A72A0,
  func_00204C50, func_002CBBD0's three forms), the functions first meant for its Part D
  (func_002374F0 and the four "registers agree, an instruction more or less" files:
  func_00346ED0, func_003037D0, func_0015EB70, func_00329370), study 294 Part C's three
  without gain (func_00254AB0, func_00202100, func_001A36D0), the 26 "graph differs"
  files of `docs/notes/batch292.md`. **Fresh, named** (items 298 / 287): func_0015DF70,
  func_00156EB0, func_002F9D10, func_0018B1B0, func_001B1B30, func_002BC070,
  func_0027C110. **Giants:** func_001B3A90 (Bullet.c, 0xFA0), func_0017DAE0,
  func_0019F230, func_001A0B20. **Chores:** one type for Bullet.c's `Bullet` and
  MotionManager.h's `Eff`; tu_00151020.c's `Mdl` and model.h's `ModelInst2` are likely one
  object; func_0018D6C0's third parameter as `long r` when func_0018D8E0 is worked again.
- From batches 265–290 (2026-12-20): **in the build** - tu_00114ED0 (77 of 82; five parked in
  `nonmatching/tu_00114ED0/`), tu_001145F0 (func_00114840 parked 93.7%), tu_00118670,
  tu_00118010, tu_001181C0, tu_00118310, tu_0017DAE0 (the giant func_0017DAE0 asm),
  tu_0017B170 (func_0017B170 parked 74.4%), func_00288DB0 / func_00288F40, func_00343800
  (RelayCamera complete), func_001A1CA0. **Matched and waiting:** func_0034AB30,
  func_001B3410, func_00338910, func_00339300 (staging files, items 269 / 281) and the
  five functions of the rows tu_0024BF70 / tu_0024C7F0 (item 281). **Parked, with a lead**
  (study 294): the tu_002691D0 family (func_0026A520 99.0%, func_00270910 98.4%,
  func_002691D0 94.8%), func_002191D0 96.3%, func_001A4F70 98.9% / func_001A4E30, the
  swapped address sums (func_00254AB0 97.7% and five more), the sc_ctrl chain
  (func_0018B130 93.5% behind func_0018ADD0 / func_0018AAF0 / func_0018AC90). **Parked,
  improved, no lead:** func_003542E0 91.8%, func_00202CA0 67.0%. **Used up:** the GS-word
  `or` form; the static-callee lever. **Chores** beyond item 283: func_00118160 /
  func_001181A0's prototypes into a header of tu_00118010; the rest of the 40-file
  commutative-swap list of `docs/notes/batch290.md`, Part B.
- From batches 261–282 (2026-12-20): **in the build** — the nineteen
  files of batches 268 and 270, the three large functions func_001D5310 / func_00196450 /
  func_001A7EA0, and the 21 parked functions study 288 matched. **Parked, with a lead**
  (study 290): func_00343800 99.0% (one `or`), func_0034AB30 99.4%, func_001B3410 98.7%
  (`staging/nonmatching/tu_001B2E80/`), func_001A1CA0 93.1%, the pair func_0024BF70 90.4%
  / func_0024C7F0 61.6% (three more functions follow them). **Parked, no lead:**
  func_002AF950 81.1% (registers; 82.1% with its two callees static - make them static
  when it matches), and study 288's nine unchanged ones (func_001EB700, func_001A6FD0,
  func_001A7580, func_001A3FA0, func_001E3290, func_00194F50, func_0030A990,
  func_0019C3F0, func_00156AF0: values the code generator makes - not a statement change).
  **Not tried by the register check:** the 13 "graph differs" and 4 "no single change"
  files of batch 277's list, and the triage classes "order" and "code" (item 292).
  **Open giants:** func_001B3A90 (0xFA0, the per-frame step of Bullet.c, no twin).
  **Chores:** the reverse prototype case (`tools/proto_sweep.py --reverse`: 17 callees
  whose definition is wide and a caller narrow - mostly deliberate); Bullet.c's `Bullet`
  and MotionManager.h's `Eff` are one 0xC0 object (a header step after item 281).
- From batches 255–280 (where an older bullet disagrees, this one
  holds): **in the build since batch 255** — tu_00221B50 (12 of 12, its `.data` / `.sdata`
  from C), tu_0015FFD0 (11 of 11), tu_00339C10 (2 of 2), tu_0033A180 (4 of 4), tu_0033AAC0
  (6 of 6), tu_0033B5C0 (1 of 2), tu_001D34B0 (6 of 8), tu_0015FB70 (4 of 4), tu_0015FE20
  (5 of 5), tu_00164810 (8 of 8, two rows), tu_0016BB80 (5 of 5), tu_0016E910 (1 of 1),
  tu_0018BC80 (13 of 13, five rows), tu_001961E0 (5 of 6), tu_00196C20 (1 of 1),
  tu_00196D40 (2 of 2), tu_001C5DE0 (9 of 9), tu_001DD9B0 (4 of 4), tu_001DE8B0 (4 of 4);
  the row tu_00221AA0 is StgAmbient.c's tail (complete, 21 of 21); tu_0027B5C0 is complete
  (func_0027BC30 matched by its callee's `u8` prototype); tu_002DC670 is 7 of 8
  (func_002DCC40 matched; func_002DD150 94.5%, no lead left). **Waiting in staging**
  (items 261–269): the 31 files of batches 268–280. Parked by batches 278 / 280 (no retry
  without a new idea): 0x34AB30 (97.9%), 0x34CC10 (94.9%; 96.0% with the stage tables as
  `QVec []`), 0x34C1E0 (59.9%), 0x19E7D0 (95.7%, the twin of tu_0019D020's
  func_0019DA50), 0x338910 / 0x339300 (99.5% each, one shared miss — item 284). Parked in
  the build by batch 255: 0x33B6D0 (57.3%), 0x1D34B0 (95.1%); 0x33A640 (69.0%) is a
  standalone file under `staging/nonmatching/`. Step-3 leftovers nobody reached:
  0x17CFA0 (66.7%), 0x211A80 (84.4%, VU0), 0x150080 (91.5%, scheduling only); untried
  relatives SceneTitle 0x29E680 / 0x29F470, PartsSugo6 0x299650, tu_0027C110 0x287030,
  cmnparts 0x1B04F0; not attempted: 0x196450, 0x1D5310, 0x1A7EA0 (item 261 step 3),
  0x2AF950 (item 263 step 3), the giants 0x1D37B0, 0x17DAE0, 0x19F230, 0x1A0B20, 0x1B3A90,
  0x24AAE0. Must stay global (static, MWCC inlines them and the caller stops matching):
  func_0018BDA0, func_00196D40; func_00196390 while the asm func_00196450 calls it. New
  join candidate: tu_0019E2E0 → tu_0019D020.c's tail. **The prototype sweep** (a callee
  declared wider than its definition holds a parked caller back) is item 261 step 3.
  Rows still unopened after items 282 / 284: tu_0024A750 (24A750/390 parked earlier at
  44.3%, the giant 24AAE0/1490), tu_0028AFD0 (28AFD0/1240, 28C210/A50; owner of `.bss`
  0x5BE144–0x5C1294) — then the harness lane's work is large functions of C units as fix
  files (`staging/fixes/<Unit>__func_XXXXXXXX.c`, templates; the pools are in the next
  bullet) and studies of parked classes.
- From batches 251–270 (the newest state; where an older bullet disagrees, this one
  holds): **in the build since batch 251** — tu_002DB8E0 (6 of 6), tu_002DBD20 (4 of 4),
  tu_002DC210 (2 of 2, its `.data` from C), tu_002DC670 (6 of 8), tu_00143B80 (14 of 14),
  tu_0029D080 (13 of 13), tu_0014FF00 (16 of 17); the row tu_00211A80 is tu_00210B60.c's
  tail (func_00211A80 parked at 84.4%; when it is C, make D_0037BCF0 `static const` and
  take the `D_0037BCF1` line out of `config/symbol_addrs.txt`). Matched large functions:
  MotionManager 0x172790, SceneTitle 0x29DE40; batch 253 put the eight files of batches
  258 / 260 into the build (`docs/notes/batch253.md`). **Waiting in staging** (items 255 /
  259 / 261 / 263 / 265 / 267): the files of batches 262–276. Parked in staging in this sitting (no retry
  without a new idea): 0x23C070 (89.4%, s-register order — one lead in item 253),
  0x17CFA0 (66.7%), 0x181470 (89.6%, the order of the float constants), 0x33B6D0 (57.3%),
  0x1D34B0 (95.1%), 0x33A640 (69.0%), 0x1A1CA0 (92.0%), 0x1A0380 / 0x1A0580 (62.2% /
  71.1%). Not attempted: 0x196450, 0x1D5310, 0x1A7EA0 (item 261 step 3), the giant
  0x1D37B0. **Join candidates, not done** (a join pays only when a function needs the
  neighbour's statics; evidence in the notes of batches 260–268): tu_0015FB70 →
  tu_00151020.c's tail; tu_00164810 → tu_001652F0.c's head; tu_0016E910 → tu_0016E9E0.c's
  head; tu_0018BC80 → sc_ctrl.c's tail; tu_001961E0 and tu_00196C20 → Stage.c's tail;
  tu_001C5DE0 → ModelManager.c's tail; tu_001DD9B0 → tu_001DB650.c's tail; tu_001DE8B0 →
  split between tu_001DDC50.c and tu_001DEA00.c; tu_001A8A00 → tu_001A9210.c's head (twin
  functions); tu_001A7980 + tu_001A7B50 one file; tu_00181470 + tu_00181970 one file;
  tu_00180FF0 → tu_0017DAE0's tail; tu_001A0380 with tu_0019E2E0 / tu_0019F230. The
  `.sbss` row 0x39C4E0–0x39C4EC mixes tu_00181470 (D_0039C4E0) and Field.c (D_0039C4E8).
  A pattern worth one match in its largest member: the 1.1666666f / 0xFFFB marker code
  (func_00181470, sc_ctrl func_0018B1B0, tu_0017DAE0 0x17DF80). **Where the rest is**
  (`tools/untried.py` at this checkpoint): 70 untried functions inside C units, all of
  0x400 and more (272,816 bytes; pools: tu_002691D0 7 / 44,432, tu_00151020 8 / 32,480,
  MotionManager 7 / 24,080, tu_0027C110 7 / 23,984, tu_00260250 3 / 18,256, tu_00147B30
  2 / 17,968, tu_001B5390 3 / 16,608, SceneTitle 6 / 16,368, PartsSugo6 8 / 14,832) and
  235 parked ones (236,640 bytes). Parked in staging by batches 270–276: 0x353EC0
  (91.3%), 0x217F50 (15.0%), the five of tu_00114ED0 (0x115580 93.0%, 0x115C60 73.8%,
  0x1166C0 90.4%, 0x1169D0 25.2%, 0x116C10 46.4% — the last two copy bit-field structs),
  0x114840 (93.7%, FP registers), 0x17B170 (74.4%); not attempted: 0x2181C0 (hand-written
  VU0), 0x2AF950 (item 263 step 3), the giant 0x17DAE0. More join candidates: tu_00217CC0
  → tu_002179F0.c's tail, tu_00223410 → im_main.c's tail, tu_0028CC60 → PartsSugo6.c's
  head, tu_00245B50 → SeManager.c's tail, tu_00118010 → tu_00114ED0's tail. Rows still
  unopened after items 278 / 280: tu_001B2E80 (6, VU0), tu_0024A750 (the giant 0x24AAE0),
  tu_0024BF70 / tu_0024C7F0 (0x24C240, 0x24CA70 not attempted), tu_0028AFD0 (2 large), the
  giants 0x1D37B0, 0x17DAE0, 0x1A0B20, 0x19F230 — the small rows are used up. When the small rows are used
  up, the harness lane's work is large functions of C units as fix files
  (`staging/fixes/<Unit>__func_XXXXXXXX.c`, templates) and studies of parked classes.
- From batches 243–256 (the newest state; where an older bullet disagrees, this one
  holds): **in the build now** — all fourteen staging files of batches 242–248 and the four
  of 250 / 252: the new units tu_00102A50 (11 of 13), tu_00103060 (19 of 20), tu_0024A2C0
  (7 of 7), tu_0024D360 (7 of 7), tu_0024DAA0 (2 of 3), tu_0024DFE0 (7 of 8), tu_0031DDD0
  (14 of 14), tu_0031EF00 (8 of 9), tu_002105B0 (15 of 15), tu_00210B60 (9 of 11),
  tu_00190780 (21 of 23), tu_00104290 (57 of 57), tu_00106300 (13 of 13), tu_00106C80 (19
  of 19), tu_0030B0B0 (14 of 14); saveload.c got the row tu_0031FBB0, tu_0030BFF0.c the
  row tu_0031D9C0, tu_0020A1F0.c func_00210220. **Waiting in staging** (item 251):
  tu_002DB8E0 (6 of 6), tu_002DBD20 (4 of 4), tu_002DC210 (2 of 2), tu_002DC670 (6 of 8),
  tu_00143B80 (14 of 14), tu_0029D080 (13 of 13), tu_0014FF00 (16 of 17). Matched large
  functions of the sitting: MotionManager 0x178440, tu_002BBF00 0x2BEE40, tu_0027C110
  0x27FCE0, tu_0031EF00 0x31F0A0 / 0x31F7A0, tu_00210B60 0x2118E0 / 0x211270 (VU0, four
  template runs). Parked in this sitting (no retry without a new idea): MotionManager
  0x172DD0 (74.4%), tu_0030BFF0 0x31D9C0 (84.7%), tu_0031EF00 0x31F300 (77.7%),
  tu_00210B60 0x210B60 (21.5%) and 0x210E40 (10.2%; 34.7% with func_00210CD0 static),
  tu_00190780 0x1909B0 (90.5%) / 0x190B60 (82.9%, one missing `andi` each), PartsSugo6
  0x2970C0 (99.1% after four more runs — the `or` operand order; closed); in staging:
  0x2DCC40 (99.1%), 0x2DD150 (94.5%), 0x150080 (91.5%). The rows tu_0024BF70 /
  tu_0024C7F0 have no staging file: 0x24BF70 (90.4%) and 0x24C7F0 (61.6%) are parked as
  standalone files, 0x24D1D0 matches only with 0x24C7F0 static above it, 0x24C240 /
  0x24CA70 were not attempted. Untried: PartsSugo6 0x29B250 (its data lies past the
  unit's ranges); the smallest untried functions in C units are item 257's list. Join
  candidate: tu_00211A80 into tu_00210B60 (item 251 step 3). Header candidates: item 257
  step 1; effect.c keeps its `u64` view of func_001072F0; tu_00204B00.c keeps its `int
  func_002105B0` view, tu_00332E20.c its `T33Vec *func_002106B0`; tu_00190780's
  prototypes stay local until the Field.c merge. Build: `configure.py` gives a `.data`
  chunk at an address that is not 16-aligned its own section `.data.chunk` and drops the
  empty `.data` of asm text units from the linker script (`docs/build.md`, fixups item 4;
  accepted at the checkpoint — any C `.data` range that ends off 16 relies on it). File
  map: `.data` 0x35D6F8–0x35D6FC is the row gcclib_00107928; the `.bss` row
  0x43FC10–0x46FC20 is named tu_00104290 (likely owner, still extern). Groups of rows
  still unopened after items 258–264 (`tools/rows.py <start>-<end>` prints a group):
  0x1145F0–0x119208 (109 / 0x4C18, check the compiler class first), tu_0017DAE0 (12 /
  0x3510, the giant 0x17DAE0), tu_00337D30 (4 / 0x1EE0, three of 0x900 and more), the
  giant 0x1D37B0 of tu_001D34B0, tu_0024BF70 / tu_0024C7F0 (above), tu_001B2E80 (6, VU0),
  0x34A6A0–0x34D1E0 (16, mostly VU0), tu_0028AFD0 (2 large), tu_00164C10 (4), tu_00245B50,
  tu_00248460, and the rest of the list three bullets down.
- From batches 241–248 (the newest state; where an older bullet disagrees, this one
  holds): **waiting in staging** (items 243 / 245 / 247 promote them): tu_00102A50 (11 of
  13), tu_00103060 (19 of 20), tu_0024A2C0 (7 of 7), tu_0024D360 (7 of 7), tu_0024DAA0 (2
  of 3), tu_0024DFE0 (7 of 8), tu_0031D9C0 (1 of 2), tu_0031DDD0 (14 of 14), tu_0031EF00
  (6 of 9), tu_0031FBB0 (4 of 4), tu_00190780 (21 of 23), tu_00210220 (1 of 1),
  tu_002105B0 (15 of 15), tu_00210B60 (7 of 11). Parked in this sitting (no retry without
  a new idea): tu_0027C110 0x288190 (99.6%) and 0x283830 (99.3%), PartsSugo6 0x2970C0
  (99.1%) — scheduling / operand order; in staging: 0x102BA0 (94.3%, a padding nop before
  a label), 0x102FF0 (86.7%), 0x1038F0 (87.8%, two saved registers swapped), 0x24E240
  (99.1%; untried: u32 e / f / g declared at the top), 0x24DB00 (83.0%; cases 0–2 match
  only under `#pragma opt_propagation off` — fine as the final form if case 3 is solved),
  0x24A750 (44.3%), 0x31D9C0 (84.7%), 0x31F300 (77.7%), 0x1909B0 (90.5%) and 0x190B60
  (82.9%, one missing `andi 0xFF` in the inner loop), 0x210B60 (21.5%), 0x210E40 (34.7%
  with func_00210CD0 static). Not attempted: 0x24BF70 / 0x24C240 / 0x24C7F0 / 0x24CA70 /
  0x24D1D0 (item 254), 0x31F0A0 (item 245), 0x2118E0 / 0x211270 (item 247); VU0, left for
  later: 0x31F7A0, 0x211A80 (the row tu_00211A80; whether it joins tu_00210B60 is open).
  Untried from item 241's FPU list: PartsSugo6 0x29B250 (its `.data` 0x36CB20–0x36CB4C and
  `.sdata` 0x39C188–0x39C18E lie just past the unit's ranges and grow with it),
  MotionManager 0x172DD0 / 0x178440, tu_002BBF00 0x2BEE40, tu_0027C110 0x27FCE0. The
  float-before-ints sweep of the parked files found no member (class closed).
  Build: `config/symbol_addrs.txt` lists `D_0039C140` and `configure.py`'s
  add_unlinked_data_refs turns it into an absolute entry (PartsSugo6's ps_badge template,
  read by the asm func_002916A0) — accepted at the checkpoint (opt-in, sha1 OK); take the
  line out when func_002916A0 is C. Merge candidates, not done: tu_00190780 and
  tu_00191540 into Field.c (`docs/notes/batch248.md`, "Unit boundary" — it pays only when
  a function needs Field.c's statics). cmnparts func_001B2820 must stay global (static, it
  is inlined into func_001B2840). Groups of small rows still unopened after items 250–256
  (`tools/rows.py <start>-<end>` prints a group): 0x1145F0–0x119208 (109 / 0x4C18, check
  the compiler class first), 0x17C2F0–0x181EC0 before sc_ctrl.c (31 / 0x5BD0),
  0x337D30–0x33BAB0 (19 / 0x3D80), 0x23A040 / 0x23BAE0 (28 + 10), tu_00221B50 (12, 3
  large), tu_0015FFD0 (11, 1 large), tu_001D34B0 (8), and the rest of the list two bullets
  down.

- From batches 233–240 (the newest state; where an older bullet disagrees, this one
  holds): units new in the build: tu_00100240, tu_00100840, tu_00100DE0 (complete),
  tu_00208760, tu_00208B40, tu_00208D40, tu_00208EC0, tu_00209B20 (complete),
  **tu_0020A1F0** (the old tu_0020ABD0 with the row before it), tu_0019AD10, tu_0019CBE0
  (complete), tu_0019BA20 (8 of 10), tu_0019D020 (14 of 15),
  and the six fight-routine units tu_002B6E30, tu_002B75C0, tu_002B79A0, tu_002B8110,
  tu_002B8AF0, tu_002B9230 (complete). Parked in this
  sitting: tu_0034D1E0 0x351000 (97.0%, loop 2's register numbers); PartsSugo6 0x298590
  (96.6%, the prologue's materialised address);
  tu_0019BA20 0x19C3F0 (99.0%, the order of two induction steps) and 0x19C050 (82.8%);
  tu_0019D020 0x19D730 (96.0%); tu_002691D0 0x26EBA0 (46.4%, right logic; its twin 0x26F750
  untried — no retry without a new idea); MotionManager 0x177CB0 (69.6%, hoisted
  constants). SgPl (sugoroku.h) probably starts 8 bytes earlier, at 0x2E48.
  Groups of small rows still unopened after items 242–248: 0x104290–0x107928 (89 /
  0x3698), 0x1145F0–0x119208 (109 / 0x4C18, check the compiler class first),
  0x2DB8E0–0x2DD390 (20), tu_0014FF00 (17), tu_0030B0B0 (14), tu_00143B80 (14) and the
  rest of the list in the next bullet. tu_0019E2E0 (3) stays a row of its own.

- From batches 225–232 (where an older bullet disagrees, this one holds): eleven new units in the build — tu_002691D0 (0x2691D0–0x277F50, the rows
  tu_002691D0 and tu_0026A1B0 joined, 12 of 25 C), the six board-game units tu_002889A0
  (3 of 3), tu_00288B80 (2 of 2), tu_00288D20 (1 of 3), tu_002890D0 (4 of 4), tu_00289490
  (13 of 13), tu_00289F90 (13 of 16), and tu_00277F50 (0x277F50–0x278E50, 16 of 16),
  tu_003524F0 (0x3524F0–0x352680, the save block, 6 of 6), tu_00352680 (the effect pool, 6
  of 6), tu_00352ED0 (11 of 11). Parked in this sitting: tu_002691D0 0x26A520 (99.0%) and
  0x270910 (98.4%, one residue: v0 / v1 of the record pointer's multiply), 0x276CA0
  (87.1%) / 0x277330 (85.0%, its twin; `opt_rotateloops off` fixes the colouring but
  leaves the main loop unrotated), 0x277A00 (48.5%); tu_00289F90 0x28A820 / 0x28A960 /
  0x28ADB0 (93.6–94.0%); tu_00288D20 0x288DB0 / 0x288F40 (99.0%, twins, a `lui` after an
  `sh`); tu_00278E50 0x278FD0 (99.4%); sc_ctrl 0x188A20 (87.0%) and 0x183F40 (70.2%, 0x810:
  stat-block register numbering and the spill choice); tu_001A1EB0 0x1A36D0 (88.7%); tu_00348540 0x348540
  (97.8%). Untried large in tu_002691D0: 0x2691D0 0x4D0, 0x2696A0 0xB10 VU0, the pairs
  0x26EBA0 / 0x26F750, 0x26B840 / 0x26D1D0 (0x1990, VU0), 0x270C00 / 0x273AA0 (0x2EA0,
  VU0; the unit's `.rodata` 0x38BC80–0x38BCF8 is their jump tables).
  **Groups of small rows nobody opened** (the best source, `docs/playbook.md` §3; after
  items 234–240; functions / bytes): 0x24A2C0–0x24E980 after tu_002488C0.c (32 / 0x46C0,
  28 under 0x400; the giant 0x24AAE0 0x1490); 0x102A50–0x104290 pad / multitap, plus
  main 0x1029F0 (34 / 0x18A0); 0x104290–0x107928 (89 / 0x3698, all under 0x400);
  0x1145F0–0x119208 between library islands (109 / 0x4C18, 108 under 0x400; check the
  compiler class first); 0x210220–0x211C00 before tu_00211C00.c (28 / 0x19E0);
  0x190780–0x191540 after Field.c (23 / 0xDC0); 0x31D9C0–0x31FC30 before saveload.c (32 /
  0x2270); 0x2DB8E0–0x2DD390 before StateShop.c (20 / 0x1AB0); 0x337D30–0x33BAB0 (19 /
  0x3D80); 0x17C2F0–0x181EC0 before sc_ctrl.c (31 / 0x5BD0); tu_0030B0B0 (14 / 0xF40);
  tu_0014FF00 (17 / 0x1120); tu_0015FFD0 (11 / 0x1140); tu_00221B50 (12 / 0x1720);
  tu_00143B80 (14 / 0x7C0); tu_0029D080 (13 / 0xA50); 0x23A040 / 0x23BAE0 (28 + 10);
  tu_001D34B0 (8 / 0x1DD0); tu_001B2E80 (6, VU0); 0x34A6A0–0x34D1E0 (16, mostly VU0);
  tu_0028AFD0 (2 large; owner of `.bss` 0x5BE144–0x5C1294 and very likely of D_0038C9F0).
  File map: `unknown_0036FF30` (`.data` 0x36FF30–0x36FF90, used by Field.c and MiniMap.c)
  and `unknown_0039A2D0` have no checked owners. Header candidate: func_001D1480's
  definition type against the local prototypes of tu_00257480.c and tu_002F3C20.c. Tool
  ideas: `tools/rodata_range.py` could say "used by no other unit: define it in C" for an
  extern the C file itself declares; `tools/mwcc_try.py` could print a warning when two
  stores to separate labels carry one value (it masks the labels). Study idea: parked loops
  whose body has block-local pointers live across calls (study 232's idiom 1) are used up;
  the open class is a counter in the HIGHER register without such locals (tu_00167600
  func_00168AD0).

- From batches 217–224 (the newest state; where an older bullet below disagrees, this
  one holds): three new units in the build — tu_0027B5C0 (0x27B5C0–0x27C110, the row
  tu_0027C0C0 joined; 20 of 21 C), tu_00278E50 (12 of 14; `.rodata`
  0x38C260–0x38C320 from C) and tu_0034D1E0 (21 of 25; `.rodata` 0x39A190–0x39A270,
  `.data` 0x36FD00–0x36FD40 and `.sdata` 0x39C318–0x39C320 from C; "%d" stays the
  asm item D_00399FF0 because a unit has one range per section); the unit
  tu_00310490 is **tu_0030BFF0** now (0x30BFF0–0x31D9C0, 107 of 109 C; `.data`
  0x36E160–0x36E1A0 and `.sdata` 0x39C290 from C; `include/tu_0030BFF0.h`).
  Complete now: tu_0018C480, tu_002179F0, tu_0017BFE0, tu_003498E0. **Where the
  rest is** (`tools/untried.py` after batch 223): 843,424 bytes are not C yet —
  about 355,216 in rows nobody opened, 293,712 in 99 untried functions inside C
  units (4 under 0x400, 50 under 0x900 — item 225 has the lists; pools: tu_0027C110
  11 functions / 33,552 bytes, tu_00151020 8 / 32,480, PartsSugo6 18 / 30,576,
  MotionManager 10 / 28,592, tu_00260250 3 / 18,256, tu_00147B30 2 / 17,968,
  SceneTitle 7 / 17,104, tu_001B5390 3 / 16,608, sc_ctrl 8 / 12,336, SceneStageSel
  2 / 10,080, tu_00278E50 2 / 9,120, tu_001FEBA0 1 / 8,464, cmnparts 4 / 7,648,
  tu_0030BFF0 1 / 7,584, tu_002BBF00 3 / 7,216, tu_0034D1E0 2 / 6,464, effect 5 /
  5,024) and 194,496 in 201 parked functions. Parked in this sitting: tu_0016E9E0
  0x16ED30 (88.9%, colouring of the loop-body stores), Field 0x18E700 (91.7%, two
  ideas in its header), effect 0x1D1740 (96.6%, one loop's induction variable),
  sc_ctrl 0x183A20 (91.0%) and 0x188660 (93.7%, a materialised `sltu; bnez`),
  tu_0027B5C0 0x27BC30 (92.0%, a3 instead of a2), tu_0034D1E0 0x34FF80 (98.0%, one
  load order in the tail) and 0x34DEF0 (21.5%, one block of 45 stores), tu_00348540
  0x348540 (94.3%), SceneTitle's LZ family 0x2A9000 / 0x2A90F0 / 0x2A91E0 (56.7%,
  records only — no retry). Untried large in the new units: tu_00278E50 0x27A620
  0xF30 / 0x278FD0 0x1470, tu_0034D1E0 0x351000 0xC30 / 0x34D1E0 0xD10, tu_0030BFF0
  0x31B3D0 0x1DA0 (item 219 did not reach it). Study 224 gave four matches and
  three idioms (guide §6 "Register numbering": the order of the first definitions;
  one counter reused for two loops; the doubled guard); batch 223 found the
  reused-counter idiom points the wrong way for func_00168AD0 / func_001E44D0
  (there the original has the counter in the HIGHER register) — study 232's
  miniature. Header notes: tu_002ED2E0.c keeps a `u8 a` view of func_0031B090 (the
  shared `int a` costs func_002EFE30 three instructions); func_00315300 /
  func_00317F30 have different views in ScenePreBattle.c and tu_002ED2E0.c, so
  tu_0034D1E0.c keeps local prototypes; `D_0039C3C8` is declared in tu_001B5390.c
  and cmnparts.c (a header candidate); `ScBe` (sc_ctrl.c) is tu_0020ABD0.c's T20AE
  (one header type when a third unit needs it); func_0034F9B0 must stay global
  (static, its caller func_0034FA70 falls to 33.3%); `tools/static_scan.py` lists
  tu_001B5390's func_001BE520 (not touched); `#pragma opt_rebuildconditionals off`
  is around sc_ctrl's func_00186880 and func_001876E0 (maybe one region in the
  original); Field.c's prototype of func_0018F590 has tu_00236970's types. File
  map: the `.rodata` row `unknown_0039A2D0` (0x39A2D0–0x39B568) has no checked
  owners; tu_003498E0's `.rodata` 0x3996B0–0x399710 has only C users (item 225
  step 4). Tools: `tools/untried.py` (the count above), `tools/mwcc_try.py
  --timeout SEC` (a compile that hangs is one TIMEOUT line; `pragma_variants.py
  --set all --timeout 60`). From-scratch candidates after items 226 / 228 / 230
  (asm rows): tu_0017DAE0 (12 functions, 0x3510), tu_0034A6A0 / tu_0034B300 /
  tu_0034CB00 (16, mostly VU0, between tu_003498E0.c and tu_0034D1E0.c),
  tu_001D34B0 (8, 0x1DD0), tu_00337D30 (4, 0x1EE0), tu_001B2E80 (6, 5 VU0, before
  Bullet.c), tu_00221B50 (12), tu_0019BA20 (10), tu_0014FF00 (17), tu_0015FFD0
  (11), tu_00210B60 (11), tu_0030B0B0 (14 font / text wrappers before
  tu_0030BFF0.c), tu_002691D0 (2 functions, 0xFE0), tu_0028AFD0 (2 large
  functions after item 228's rows), tu_00164C10 (4), tu_00245B50 and tu_00248460.
