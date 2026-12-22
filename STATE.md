# STATE — Samurai Warriors 2 (PS2, USA) decomp

Working memory for the project. Read `CLAUDE.md` first (ground rules), then this.

**New chat? ("continue")** Read this file from here down to `## Done`, then
`docs/playbook.md` (how the main session runs the loop: resume checklist, dispatching,
checkpoints, stop procedure) and `docs/queue.md` (the work that is lined up). "Done" and "Lessons learned" below are a
long reference log — search them, do not read them through. Nothing else is needed: no
chat history, no Claude memory. The game data and the tools are local to this folder;
the repo itself is published by the user, working files included (`CLAUDE.md` §9).

## Goal (decided by Fable, 2026-11-20)

A **matching decompilation** of the main game executable on the disc:

- Milestone 1: split the ELF and rebuild it **byte-identical** from disassembly
  (sha1 of rebuilt ELF == original). This is the hard verification gate.
- Milestone 2+: replace assembly with C, function by function, keeping the build
  byte-identical. Progress number = % of code bytes that are matching C.
- "Done" = 100% of game code (non-library) in matching C. Realistically a very long
  road; the loop runs until the user says stop.

If the compiler turns out to be unobtainable or matching is impractical, fall back to
"functionally equivalent, documented C" and note the change here.

## Rules of thumb

- Game data (ISO, extracted files, ELF, generated asm) is never committed — see `.gitignore`.
- Everything must be reproducible from the ISO + this repo + documented tool setup.
- Tools go in project-local places only (`.venv/`, Docker image, `tools/`); nothing system-wide.

## Environment (checked 2026-11-20)

- Windows 11, Git Bash + PowerShell. Python 3.12. Docker Desktop running (Linux
  containers). WSL2 Ubuntu available. No native gcc/make/binutils on Windows.
- Plan: run the build toolchain (mips binutils, splat, compiler) in Docker.

## Key facts (from triage, 2026-11-21 — details in `docs/triage.md`)

- Boot ELF: `disc/SLUS_214.62`, 2,739,504 B, sha1 `fbf675a6e7b35440f08999acb01f9b34c5cb0eb4`.
  Stripped, no symbols, no debug info. One unnamed section holding the whole image
  (vaddr 0x100000, filesz 0x29C380, memsz 0x515000), entry 0x100008, gp 0x3A3EF0.
- Compiler: **Metrowerks CodeWarrior for PS2** (`.comment` = "MW MIPS C Compiler (2.4.1.01)").
  Language: **C** (45 `.c` file names in strings, no C++ markers).
- Text 0x100000–0x356100 (~2.45 MB, ~5,700–6,200 functions). Game code (MWCC) is mostly
  0x172000–0x356100 (~4,500 functions). Sony SDK 3.0.x libs (built with GCC) sit in
  islands between ~0x107000 and 0x172000, mixed with game files.
- After text: 15 VU1 microcode packets, then data / rodata / sdata, then bss to 0x615000.
- No overlays: all EE code is in the boot ELF. One custom IOP module (KOEI_Sound_Driver).
- No public decomp or symbols found for this or sibling Koei Musou PS2 games.

## Decisions

- Scope of "game code" = the MWCC-compiled functions. Sony library islands (GCC) stay as
  assembly and do not count toward the progress number.
- The ELF has no real sections, so the byte-identical gate is: rebuilt image bytes ==
  original LOAD segment, then wrap to a full ELF whose sha1 matches (custom wrapper step
  is fine).
- Compiler to use: an MWCC PS2 build from the `decompme/compilers` GitHub set, run via
  wibo in Docker, kept in `tools/compilers/<id>/` (git-ignored). The user approved this
  download on 2026-11-21 (that source, PS2 MWCC builds only). Exact build/flags to be
  found by test-compiling sample functions.
- Commit identity (user, 2026-12-02): every commit carries the GitHub account's name and
  its noreply address, with times in UTC. New commits get this from this folder's local
  git settings (`git config --local user.name` / `user.email`) and from the local hook
  `.git/hooks/post-commit`, which rewrites a new commit's time to UTC; both live inside
  `.git`, so a clone or a copy on another PC does not have them and they must be set up
  again there. The whole earlier history was rewritten once to the same identity (and the
  local folder path in the brief and the playbook was replaced in every revision), so
  commit ids changed; the ids cited in this file and in the notes were updated to the new
  ones. Co-author lines stay as they are.
- Publishing (user, 2026-12-02): the repo is published as it is, process files included
  (the user chose this after a look at other decomp repos: projects that are openly
  AI-driven usually publish their agent files). At first only the user pushed; since
  later the same day every batch commit is pushed at once (next bullet but one).
  `README.md` is short on purpose, says the work is AI-assisted, and its progress
  line is rewritten by `tools/commit_batch.sh` with every real-build commit.
  `tools/check_personal.sh` (local hooks; full check before a push) keeps personal
  details out of files and commit messages. Rules: `CLAUDE.md` §9, `docs/playbook.md` §1.
- First push done 2026-12-02 (the user asked for it): remote `origin` on GitHub, branch
  `main`, repo created private (the user switches it to public). From here on the
  history is never rewritten. Git on this PC knows more than one GitHub login, so the
  remote URL carries the publishing account's name in front of `github.com`; keep it
  that way, or a push is tried with the wrong login and GitHub answers "Repository not
  found".
- Automatic push (user, 2026-12-02): the user wants GitHub to follow the work batch by
  batch, so `tools/commit_batch.sh` pushes after every batch commit (all three modes)
  and the main session pushes its own checkpoint / handoff commits — both through
  `tools/push.sh` (plain push of `main`, no force, the personal check runs first, last
  line `PUSH: OK …` / `PUSH: FAILED - …`). A failed push never undoes a commit; an agent
  reports it as `NEEDS FABLE: yes — push failed` and the main session runs
  `tools/push.sh` once. Pushing the main session's own commits too is Fable's reading of
  the rule (otherwise a handoff commit would wait for the next batch). Rules:
  `CLAUDE.md` §9, `docs/playbook.md` §1.
- Faster full check (2026-12-19). The user asked why the checkpoints took longer and
  left the decision to Fable "as long as the result is the same". Measured: a promotion
  step took about 12 minutes, 7.7 of them the full `tools/verify.sh` (configure 72 s,
  ninja 40 s, and about 350 s for the units, checked one after another with a new
  container each - that part grew with every unit). Now `tools/verify.sh` runs
  `tools/harness_all.py` (the same `mwcc_try.py --data`, all units in parallel in one
  container, about 30 s) and checks every unit that run calls BAD again on its own by
  the old rule; with no complete answer from the parallel run it checks every unit on
  its own as before. The full check takes about 2.5 minutes. Tested: serial and
  parallel output identical for all 186 units (three parallel runs, one on a cold
  compiler cache); a function broken on purpose gives VERIFY FAIL; a clean unit flagged
  by a stub passes after its re-check; a stub with no answer takes the old path.
  Grouped promotion (one full check for several staging files) was first left out,
  estimated at about 20% more. The round of batches 255 / 259 (2026-12-19) measured it:
  with the faster check a promotion takes 6.5–7 minutes (12 before), as estimated — but
  about 330 of batch 259's 410 s per file do not depend on the file (two configures of
  about 80 s, a rebuild of nearly every object after each `config/units.csv` change,
  about 115 s, the unit check, the push), so the 20% was wrong. **Decided at the
  checkpoint after batch 259: promotions go in groups from item 261 on** (four to seven
  plain files with one configure and one commit; the rule is at the top of the real-build
  lane in `docs/queue.md`; batch 261 is the pilot — compare its times at the next
  checkpoint). The gate and the build are the same; the price is one commit per group.
  **Measured in the round of batches 261–282 (2026-12-20):** three groups of six, seven
  and six files, each one session of 42–46 turns and 7–8 minutes with one configure and
  one commit (the commit's check 75 s) — about 0.5M token equivalents a group, 0.08M a
  file against 0.35M in batch 259. Grouped promotion stays.

## Phase

**Phase 1 — decompiling: complete (2026-12-22, 100% of the game code is matching C)**

Phase 0 (triage, toolchain, byte-identical rebuild, compiler, segment map, C workflow) is
complete. Current number (the line between the markers is rewritten by
`tools/commit_batch.sh` after every real-build batch — do not edit it by hand):

<!-- progress:begin -->
**Progress: 100.000% of game code in matching C (2,215,120 / 2,215,120 bytes; 4974 / 4974 functions), 243 C units, sha1 OK** — written by `tools/commit_batch.sh` after batch 313 (2026-12-22).
<!-- progress:end -->

Checked with `tools/verify.sh --clean` (empty build, fresh configure) by the main session
on 2026-12-22, after batch 313 Part B: sha1 OK (the same sha1 for `build/SLUS_214.62` and
`disc/SLUS_214.62`), 100.000%, 4974 functions, all 243 units pass `mwcc_try.py --data`; no
`INCLUDE_ASM` line is left in `src/`.
Docker Desktop must be running for every build step.
Nothing waits outside the build; nothing is parked.
Number: `tools/dk.sh ninja progress`.

### How C is built (details: `docs/build.md`, procedure: `docs/decomp_guide.md`)

- One `src/<unit>.c` per C unit: decompiled functions plus one
  `INCLUDE_ASM("asm/nonmatchings/<unit>", func_X);` line per function still in asm
  (mwccgap, official repo commit 147598b, pinned in the Docker image; run by `tools/cc.py`).
- `config/units.csv` = the C units (name, text range, data ranges the C object provides);
  all other units come from `config/file_map.csv` as plain asm. Flags live only in
  `config/compiler.txt` (`-O4,p -flag no-tailcall -flag no_branch_likely -str readonly
  -flag divbyzerocheck`), read by build and harness.
- "Done" for a function = `mwcc_try.py --data` MATCH with no data DIFF + build OK line +
  counted by progress. Non-matching attempts go to `nonmatching/<unit>/<func>.c`.
- Shared headers: `include/common.h` (long = 8 bytes, char signed, enum 4 bytes),
  `include/linkdata.h` (loader + allocator prototypes), `include/macros.h`,
  `include/model.h` (`Model` 0x30, `ModelInst` 0x170), `include/types.h` (shared things
  whose owning unit is unknown or still asm), `include/sc_ubase.h`. A declaration stays in its one C file until a
  second file needs it.

### Data from C: what works / what does not

- Works: jump tables, string literals, a unit defining all of its own
  `.rodata`/`.data`/`.sdata` (`file.c`). Float constants need nothing (immediates).
- **Not solved:** `.sbss`/`.bss` defined in C (alignment/spacing and reverse emit order);
  `.data`/`.sdata` in a unit that still has asm users of the range; `INCLUDE_RODATA`
  untested; a literal shared by a C and an asm function of one unit (workaround: extern).
  → Until solved, variables stay `extern` with correct sizes.

### Running / next

**The goal is reached (2026-12-22): 100% of the game code is matching C.** Nothing is running,
nothing is half-done. Fast mode ended with it (the user: "Keep it going until you finish the
decomp, or I tell you to stop") and its rules are out of `CLAUDE.md`, the brief and the queue.

- **What "100%" covers:** the 4974 functions the game's own compiler (MWCC) made, 2,215,120
  bytes. Not counted, and still assembled from the disassembly: 938 GCC library functions
  (228,628 bytes) and 197 hand-written assembly ones (5,916 bytes), as decided on
  2026-11-21. Data that no C unit owns also still comes from the split. Vector code
  (VU0) is inline assembly inside C (`include/vu0.h`).
- **What it does not cover:** most functions and many globals still carry address names
  (`func_00123456`), and matching C is not always the original wording: about 170 lines in
  `src/` are `#pragma` lines, and func_002391A0 needs a dead test.
- **Next, only when the user says so** (do not start by yourself on "continue": say that the
  decomp is done and ask which one): item 315 of `docs/queue.md` (comments, func_002391A0); the
  proper README (`CLAUDE.md` §9; until now only "work-in-progress" was taken out of its first
  sentence); real names for functions, types and globals; the library functions.
- Decisions of the last stage (do not re-decide): small apply groups, leads shared the moment
  a report names them, an empty lane takes parts of the longest one.
- Decisions of the sitting of 2026-12-22, batches 301–318 (do not re-decide): **with more
  than one round named, a lane that ends its round early starts its next item at once**
  (the mid-sitting checkpoint then covers what has reported; it does not wait for the
  early item); **apply parts are written into the running real-build item as fix files
  appear**, one group per unit set, a file with a config or header edit promoted alone.
  In the build: MotionManager, tu_0019E2E0, tu_0027C110, tu_002EC250, tu_0033BE60,
  im_manager, tu_002ED2E0, tu_0031EF00, tu_00260250 are all C; tu_002691D0 has only the
  parked func_00277A00 left and its four jump tables from C (`.rodata`
  0x38BC80–0x38BCF8); SceneTitle has only its five parked LZ functions and a `.sdata`
  range; `D_0038C9F0` is `const` in `include/types.h`; `Chara.f176` is a `u16`;
  `D_0037A34F` is declared once in `include/types.h`; func_002A7610 takes its floats
  before the two trailing ints; `include/tu_00260250.h` is new. New tools:
  `tools/order_sweep.py` (random legal statement orders of one function),
  `tools/sweep_parked.py` (the same over parked files by class), `card.py` names a
  parked sibling by shared callees, `check_parked.sh --unit U` alone. Method, new: a loop
  whose end has `slt at` is written `n > i` and needs no rotateloops pragma (a pragma
  can hide the right form); a `.rodata` table without `const` gives a "register" miss; a
  value gets a second name **of another type** before a switch (`Enum ty = type`); a
  16-byte struct assignment stops the hoisting of a loop's constants - `vu0CopyVector`;
  neighbouring `.bss` bytes stored as members of one global; a division moved into the
  loop head (`i++, a /= 10`); a pointer assigned in two steps with loop variables shared
  by both passes.
- Decisions of the round of 2026-12-22, batches 297–310 (do not re-decide): **a report's
  lead for the item's own unit becomes a part at once**; **a part stopped two
  instructions short by its form cap gets one more session** (func_0034CC10, dropped from
  study items two rounds ago, matched that way); "a newer sibling in the same unit" is a
  poor filter for parked retries (3 of 201) - the leads come from newer idioms read
  against the parked headers (`docs/notes/batch310.md`, Part C). In the build:
  tu_001D34B0 is all C; MotionManager has func_001718D0 static and only func_00174ED0
  untried (func_00172DD0 / func_00177CB0 parked); tu_0027C110 has `.data` to 0x36CA30 and
  `.rodata` from 0x38C320, `D_005BE12A` as a sized array, func_0027DF30 and func_00281420
  static, func_0027CBB0 global (callers in tu_00329680 / tu_0033BE60); tu_0019E2E0 has
  `.data` 0x3632A0–0x3635B0, func_001A0B20 static; func_002E72F0 / func_002E7A60 are in
  `include/ModelSugo6.h`, func_002898A0 in the new `include/tu_00289490.h`;
  func_0016A1A0 / func_0016A420 keep an `int` second argument in MotionManager's view.
  Method, new: the record index cast to an enum makes the compiler compute a record's
  address again (closed three functions); the stick byte passed by value through a small
  u8 inline inside the select's arm gives `daddiu` without a pragma; an enum-typed local
  for a loop bound instead of the rebuild pragma; an inline nested four levels deep is
  called, not expanded; a constant in an `s16` local is not folded into the screen-y
  formula; one `int` shared by two blocks swaps registers - a local for each block;
  `MATCH*` on the last miss can be a real error (a wrong symbol).
- Decisions of the round of 2026-12-22, batches 293–306 (do not re-decide): **the
  model of a fresh function is looked for in its own unit first** (a matched or parked
  sibling), then by callees, the twin of another unit last; **a parked function whose
  sibling matched later is written again as a copy of that sibling**. In the build:
  tu_00151020 has 70 of 72 functions in C (func_00159190, func_0015AEF0, func_0015DF70,
  func_00159A80 and func_0015C640 static; func_00156350 stays global; func_00155F00
  takes an unused `dt`); `D_00378000` is `const` (tu_0025CDA0, `.rodata`
  0x38BBE0–0x38BC40); tu_0027C110 has the `.data` range 0x36C9B0–0x36C9F0 (func_0027C110
  global, func_0027EBA0 and func_00283830 static); tu_0019E2E0 has `.data` / `.sdata`
  ranges; func_001B75D0, func_001BE520 and func_00172790 are static; Chara f15E / f194
  are u16, the 0x198 bits b198_4 / b198_5, `Mov` f70–f78, `Atk` f17 / f18, `Eff` f84 /
  f94 (u16), `Act` f10 are named in types.h. Method, new: the mode word as
  `D_004DEAB0.f4310` instead of `D_004E2DC0[0]` fixes a load order; a `.rodata` table
  declared `const` with the store written before the test (the comma condition is
  solved); no local for a shared address - getter / setter inlines and a pointer inline
  at each use renumber the s-registers; enum `?:` selects instead of the rebuild pragma
  where a register cycle is left; a record pointer passed to a small inline is numbered
  before the pointer it was loaded from; nested static inlines around VU0 helpers stay
  calls - repeated effect code as macros.
- Decisions of the round of 2026-12-21, batches 287–302 (do not re-decide): **a session
  stops at about 60 tool calls and a fresh one continues once** (`docs/agent_brief.md`);
  **one form is never tried across look-alike files**; **a fresh function is taken with a
  model** (twin, sibling of its unit, a C caller of the same callees). In the build:
  func_001D1480 (effect) takes its float before its trailing int, `(u32 *p, FxHdr *h,
  f32 f, u32 a)`, in its definition and its callers in tu_00257480.c / tu_002F3C20.c;
  cmnparts, tu_002BBF00 and tu_00181470 are all C; tu_002ED2E0's `.rodata` range is
  0x38F510–0x38F570; func_001B8CB0, func_002BE460, func_0018B1B0, func_0021CC70,
  func_001D0F10 and func_00181470 are static, func_002BC070 and func_0015AEF0 /
  func_00154380 stay global (callers in other units or still asm); `HitPrm` f15 / f1C /
  f28 / f2C, `Atk` f16 / f20 and `Chara` f192 are named in the unit / types.h;
  func_00153B50's k is `u8`; func_001B1B30's prototype is in `include/cmnparts.h`.
  func_0034CC10 (97.6%) is dropped from study items (two independent misses, both
  understood, no form found). Method, new: a `(f32)` cast on an int inside a float
  product decides which constant is built first; `#pragma opt_rebuildconditionals off`
  with written `?:` for the selects that must stay `addiu`, where a `daddiu` constant
  arm shows a select MWCC did not rebuild; a macro that reads its float arguments before
  the record pointer; a repeated set of stores kept by volatile stores; `(f32)(int)` for
  a u8 field; for a preheader or order miss compare the stages `codegen_entry` and
  `after_loop_invariants` / `before_scheduling` first.
- Decisions of the round of 2026-12-20, batches 283–298 (do not re-decide): **a part is
  one function** (two only when they share a lead); **the two lanes never work in one
  unit at the same time**; **fix files are applied by a part of their own**
  (`tools/check_fixes.py --apply`), written into the running real-build item when two or
  more wait. In the build: func_00156350 (tu_00151020) **stays global** although
  `tools/static_scan.py` lists it (func_00156EB0 only matches that way; the unit's
  comment says so); func_0021A820 / func_0021ABF0 (MiniMap) are static although their
  caller func_0021CC70 is asm (same unit); func_002E6990 (ModelSugo6) stays global;
  ModelSugo6 and StateTreasures are all C; SceneLoading's `.rodata` starts at 0x39B5E0,
  tu_002F9D10's is 0x38F960–0x38F9E0, PartsSugo6's `.sdata` starts at 0x39C138 and its
  `.rodata` ends at 0x38D300 (jump tables and templates from C; the strings "%4d" / "%d"
  as `const char [8]`, "%d" with `force_not_migration`); the packet / GIF-tag prototypes
  are in `include/tu_00104290.h`, new headers `include/tu_0030B0B0.h` and
  `include/tu_0027C110.h` (sc_ctrl.c and tu_00245B90.c keep their own view of
  func_0030B0B0). "An asm caller keeps a function global" stays the rule for a new
  static (`tools/static_scan.py` status ASM); the functions that are static already
  stay as they are. Method, new: `#pragma opt_serializeassignments on` for a
  constant-store schedule; an enum-typed local stops a constant from being folded into a
  float conversion; a 64-bit word as `f | g` with `g` set right after its input; a block
  of member stores as one struct copy; a cast struct view of a shared struct is not
  neutral (pad derefs are); a fresh store-blast switch with a matched twin goes through
  `tools/case_stores.py --draft` and the twin's inlines.
- Decisions of the round of 2026-12-20, batches 269–294 (do not re-decide): **tu_0034A6A0
  is its own unit** (6 of 6); **tu_0034B300 is two rows joined** (8 of 10; the stage
  tables D_00399710 / D_00399860 are `QVec []` in types.h; the `.bss` border is at
  0x5F3BB0; `_dpfle` is a linker-only `// ld:` name because 0x143B50 is a C function);
  **tu_0019E2E0 is four rows joined** (3 of 8; its parked files carry the superseded
  file's types); **tu_00337D30 is complete** (`.rodata` 0x399400–0x399470 and `.data`
  0x36E7C0–0x36E7E0 from C); **Bullet.c is 0x1B2E80–0x1B5390** (func_001B2E80 and
  func_001B2F90 static; only the giant func_001B3A90 is asm); **tu_0024BF70 and
  tu_0024C7F0 are complete units**; func_001499F0's third parameter is a pointer
  (`include/model.h`); GameState has `u32 f44C0`; `Act.f08` / `f0A` and fmodf
  (func_00137098) are in types.h; D_004E2FD4 / D_004E2FD6 / D_004E2FD9 are symbols of
  their own. Method: the register check (`tools/regwhatif.py`) names a change for
  `[regs]` files (26 of 51) but not for the classes "order" and "code" (2 of 45) - for
  those, read the PCode stages it keeps (`--keep`); a store and a load of one block keep
  source order through a byte-offset view; a tail of stores to neighbouring words goes
  through each word's own symbol; a study's better-but-not-matching version is committed
  under `staging/improved/`. Used up: the GS-word `or` form, the static-callee lever, the
  index-first `addu` form (the front end canonicalises an address sum).
- Decisions of the round of 2026-12-20, batches 265–290 (do not re-decide; those still to
  be carried out are under items 269 / 281 as "Changed by study ..."): **tu_00114ED0 is
  one unit** (0x114ED0–0x118010, 77 of 82 in C, its `.rodata` stays extern - the
  fallback; the file map's `.data` border is at 0x35D754); **tu_00118010 is three rows
  joined**; tu_00118310's `.data` comes from C (the border at 0x35E100); a second name at
  one address is a "linker-only" `// ld:` line in `config/symbol_addrs.txt` (splat
  refuses two names; `configure.py` and `tools/mwcc_try.py` read the lines since batch
  265); func_00115160 returns `int`; **func_001B2E80 stays `static`** when tu_001B2E80
  joins Bullet.c (func_001B3410's match depends on it); **the rows tu_0024BF70 and
  tu_0024C7F0 are promoted in full** (both helpers match since study 290 Part C); the
  kept-back money D_005C1228 is written as a byte offset of the board block (D_005BE140 +
  0x30E8) - a struct member does not work; the GS-word `or` form and the static-callee
  lever have no further parked candidates (study 290 Parts B and D); an "as budget
  allows" step is a part of its own.
- Decisions of the round of 2026-12-19 / 20, batches 261–282 (do not re-decide; those
  still to be carried out are under items 281 / 283 with their fallbacks): **tu_001B2E80
  is the head of `src/Bullet.c`** (item 281 Part A; fallback its own unit); **the row
  tu_0024C7F0 becomes a unit with one C function**, the row tu_0024BF70 waits (item 281
  Part B); the rows tu_00217F50 and tu_00353EC0 stay asm rows with standalone parked
  files (done, batch 263); tu_00278E50's `.rodata` starts at 0x38C150 (done, batch 263);
  a study's header lines for parked files under `nonmatching/` go through its notes and
  the real-build lane pastes them (study mode still refuses that path); a study's fix
  files left at the end of a round get a short apply item (279); the 102 functions that
  earlier batches made `static` although a data table holds their address
  (`tools/static_scan.py --tbl-statics`) **stay static** (same bytes either way, and a
  function reached through a table of its own file can well be static); the wide
  prototypes that item 261 Part B left as `int` keep their comment (func_00182550: the
  `u8` view drops func_002484A0 to 98.3%); func_002AF950 is parked at 81.1% and gets no
  more runs outside a study.
- **The process since 2026-12-19** (`docs/process_review.md`; playbook §2–§4): configure
  replaces only files whose bytes changed; `tools/verify.sh --clean` for the checkpoints;
  `tools/promote_group.py`; `tools/card.py`, `tools/mwcc_try.py --brief`, `tools/wall.py`
  + `docs/parked_triage.md`, `tools/next.py`; `tools/regwhatif.py` in a study image
  (which registers must renumber, or that no order can do it) and many copies per compile
  for sweeps; the guide as a short core + `docs/guide/` with a symptom index; the worker
  agent type `decomp-worker`; queue items as parts, one fresh session each;
  `tools/proto_sweep.py` (batch 261) and `tools/static_scan.py --tbl-statics` (batch 263).
- Decisions of the round of 2026-12-19, batches 255–280 (do not re-decide; those still to
  be carried out are under item 269 with their fallbacks): the full check runs the units
  in parallel and promotions go in groups ("Decisions" above); **tu_00221AA0 is the tail
  of StgAmbient.c** (item 255's join test, sha1 OK); the row tu_0033A640 stays an asm row
  (a standalone parked file); the twelve files of batches 266 / 268 are each their own
  unit (done in batch 259); **tu_0034A6A0** is its own unit, **tu_0034B300** is the rows
  tu_0034B300 + tu_0034CB00, **tu_0019E2E0** is four rows (0x19E2E0–0x1A1CA0, the parked
  row tu_001A0380 among them; not joined to tu_0019D020.c), **tu_00337D30** is its own
  unit; a callee that `tools/static_scan.py` lists stays global when its caller stops
  matching with it static (func_0018BDA0, func_00196D40) or an asm function calls it.
- Decisions of the sitting of 2026-12-18 / 19, batches 251–276 (do not re-decide; each is
  written under its queue item with its fallback): every staging file of batches 258–276
  becomes its own unit with its file-map row, except **tu_0017CEA0** (func_0017CEA0 + the
  rows tu_0017CF00 and tu_0017D0C0), **tu_00164810** (+ tu_00164C10), **tu_0018BC80**
  (five rows) and **tu_00118010** (three rows), which the harness agents showed to be one
  file each, and **tu_00114ED0**, whose whole 82-function row is one unit; a row that is
  "probably the tail / head" of a neighbouring C unit is **not** joined (a join pays only
  when a function needs the neighbour's statics — the candidates are in the queue's first
  backlog bullet); a row whose functions are all parked stays an asm row without a unit
  (tu_0033A640, tu_00217F50, tu_00353EC0; tu_001A0380 turned out to be part of the file
  tu_0019E2E0 — item 269); **tu_00211A80 is the tail of
  tu_00210B60.c** (item 251's join test, sha1 OK; its table is a global `const` until
  func_00211A80 is C); the same join test held for tu_00221AA0 into StgAmbient.c (batch
  255); the rows 0x1145F0–0x119208 between the library islands are game code built
  with the project's compiler and flags (batches 272 / 274); the real-build order puts
  the promotions (259, 261, 263, 265, 267) before the header item 257.
- Where the rest of the game code is: `tools/next.py` (a ranking), the first bullet of
  `docs/backlog.md` (groups
  of small rows nobody opened; they match best), `tools/rows.py` (prints a row group for a
  queue item and marks rows that are C units already) and `tools/untried.py`.
- All earlier decisions (batches up to 256) are in "Decisions by sitting" further down,
  before "Lessons learned" — search them by unit name before deciding a boundary or a
  prototype.
- Agents follow `docs/agent_brief.md`, check their work with `tools/verify.sh` and commit
  it themselves with `tools/commit_batch.sh` (`build` / `staging` / `study` modes; refuses
  to commit when the check fails; writes the progress line above; ticks the queue item).
  Over the batches since 60 every commit but one (batch 90, a hook — fixed) held the
  right files and the main session's own `tools/verify.sh` at each checkpoint gave the
  same number as the last agent commit.
- Between checkpoints the main session only dispatches (playbook §2). The full review —
  own `tools/verify.sh` run, reading the notes, lessons, refilling the queue, updating
  this file, the report to the user — happens at checkpoints (playbook §4).
- The "Done" list below gets one line per batch only at checkpoints; between them the
  record is `git log` and `docs/notes/batchN.md`.
- If the user later asks for "option B": the main session runs on Opus and does the same
  dispatching; Fable is used only for the checkpoint review. Not active.

## Done

- 2026-11-20: repo created, `.gitignore`, this file.
- 2026-11-21: ISO extracted to `disc/` (`tools/extract_iso.py`), triage written, helper
  scripts in `tools/` (elf_info, code_scan, xrefs, strings_scan, disasm_range, irx_scan,
  linkdata_scan). Python venv at `.venv/` (pycdlib, rabbitizer, spimdisasm, pyelftools, capstone).

- 2026-11-21: Docker toolchain image `sw2-decomp-toolchain` (Debian trixie; binutils
  mips-linux-gnu 2.44 + decompals PS2 binutils 0.10; splat 0.50.1, spimdisasm 1.42.4,
  rabbitizer 1.16.2, asm-differ, m2c, objdiff-cli 3.8.3, wibo 1.2.0, ninja, make). No
  compiler in it yet. Smoke test (toy ELF split → rebuild → byte-identical) passes.
- 2026-11-21: **Milestone 1 reached.** `configure.py` + ninja split the ELF with splat and
  rebuild it; sha1 matches the original. 6,108 functions found; 99.95% of text is real
  instructions; a shift test (relink 0x40 higher) shows all references are symbolic
  except a handful listed below. 23 MWCC PS2 builds fetched to `tools/compilers/`.
- 2026-11-21: **Compiler found.** MWCC PS2 3.0.1 build 210 (`mwcps2-3.0.1b210-060308`;
  b198/b205 give identical output) with `-O4,p -flag no-tailcall -flag no_branch_likely`.
  20 of 20 sample functions match byte for byte (5 were holdouts written after the flags
  were fixed). Their C is saved in `src/_pending/matched_samples.c` until the C build
  workflow places them in real source files. Compare tool: `tools/mwcc_try.py`.
- 2026-11-21: **Segment map done** (`tools/segmap.py` regenerates it in ~2 s).
  6,109 functions: **4,974 MWCC game functions = 2,215,120 bytes (the progress
  denominator)**, 938 GCC library, 197 hand-written asm (163 syscall stubs). 420 text units
  (360 game, 59 library, crt0); all 47 `__FILE__` names land in separate units. 194
  functions named (syscall stubs + some SDK). Corrected section map: .data 0x35D600,
  second VU block 0x370100–0x374210, .rodata 0x374300, .sdata 0x39BF00, .sbss 0x39C380,
  .bss 0x39C880–0x615000. MWCC zones: 0x100240–0x107928, 0x1145F0–0x119208,
  0x143B50–0x16F7D0, 0x1713B0–0x356100.
- First decomp targets (small, integer-only, named): `StateInitialize.c`
  0x161110–0x161620 (8 funcs), `file.c` 0x1023E0–0x1029F0 (10 funcs, holds the LINKDATA
  loader with 125 callers), `HorseModel.c` 0x2F3750–0x2F3AD0 (5 funcs). Backups:
  FlagModel.c, SeManager.c.
- 2026-11-21: **Pilot decomp batch 1: 23/23 functions match** (harness-verified by main
  session): `staging/StateInitialize.c` 8/8, `staging/file.c` 10/10, `staging/HorseModel.c`
  5/5 — 3.7 KB. Not yet in the real build (waiting for the C workflow). Notes, idioms,
  struct layouts, name suggestions: `docs/notes/pilot1.md`.
- 2026-11-21: **C workflow done.** mwccgap `INCLUDE_ASM` build, `tools/cc.py` (fixes two
  mwccgap problems: rodata alignment, jump-table label section), `tools/progress.py`,
  `tools/funcasm.py --refs`, `tools/refs.py`, `tools/m2c.py --ctx`, `tools/rodata_range.py`,
  `tools/import_names.py` (160 names imported), harness `--data` / `--short`. Splat config
  fixed from the segment map (second VU block, section starts, CpuConfig, func_001193E0).
  The 20 samples + 3 pilot units are in `src/`. Build: configure ~28 s, full ninja ~12 s,
  incremental 4–8 s, harness ~1.5 s.
- 2026-11-21: **Decomp batch 2: 49 / 57 functions match** (6,736 of 9,264 bytes;
  harness + `--data` re-run by the main session, all clean): `staging/FlagModel.c` 8/8,
  `BriefingCmnParts.c` 3/3, `sc_sysmsg.c` 2/2, `RelayCamera.c` 9/13, `SecretsScene.c`
  16/20, `StateDemo.c` 11/11. **Still in `staging/` — not in the real build, not counted
  in progress yet.** 8 parked (4 VU0 inline-asm, 2 GS-macro operand order, 1 if/else
  index, 1 struct-copy form); best attempts are under `#if 0` in the files. Notes, new
  idioms, shared types: `docs/notes/batch2.md`.
- 2026-11-21: **Decomp batch 3 (first one done in the real build): +59 functions,
  +7,104 B** → 0.537%. `ev_config.c` 47/47 (fully C), `im_main.c` 4/4, `Bullet.c` 5/8,
  `sc_ubase.c` 5/6. Nonmatching attempts saved in `nonmatching/Bullet/`,
  `nonmatching/sc_ubase/`. Notes + guide/tool defect list: `docs/notes/batch3.md`.
- 2026-11-21: **Decomp batch 4: 84 / 87 functions match** (12,032 of 14,496 bytes;
  harness + `--data` re-run by the main session, clean): `staging/SeManager.c` 48/50,
  `staging/ModelManager.c` 36/37. **In `staging/` — not in the real build, not counted
  yet.** Parked: 0x245190 (frame size 0x90 vs 0x80 + saved-register order), 0x245560
  (temp-register swap), 0x1C4330 (VU0, not attempted). Notes: `docs/notes/batch4.md`.
- 2026-11-21: **Batch 2 promoted into the real build** → 0.841% (152 functions).
  Shared headers `include/model.h`, `include/types.h` added; prototype conflicts settled
  from the asm (`int func_00102930(int wait)`, `func_00102D80(u32 align, u32 size)`,
  `int func_0017BD10(int)`). Guide now has the merged idiom list (§6) and the VU0 skip
  rule (§7). Tools: `funcasm.py` compact default + `--unit <unit>` (per-function
  VU0/FPU flags), `mwcc_try.py --variants FILE` (many versions of one function per run,
  one score line each; scores now 0–100% on a stable length), `rodata_range.py` and
  `m2c.py` fixes.
- 2026-11-21: **Decomp batch 5: 49 / 62 functions match** (7,536 of 15,696 bytes;
  harness + `--data` re-run by the main session, clean): `staging/ObjAction.c` 37/46,
  `staging/MovieTelop.c` 12/16. **In `staging/` — not counted yet.** 7 parked, 2 VU0
  skipped, 4 not attempted (ObjAction 0x2BBB60; MovieTelop 0x1F11E0, 0x1F1960, 0x1F1D30).
  `SceneChapterTitle.c` not started. Notes: `docs/notes/batch5.md`.
- 2026-11-21: **Batch 4 promoted + batch 6 (`StgTexture.c` 34/51 in the real build)** →
  1.676% (270 functions, 30 C units). StgTexture: 15 VU0 functions skipped (8,864 B),
  2 parked (register colouring; stack slot). `INCLUDE_RODATA` used for the first time
  (works; splat moves only jump tables). Headers: merged `Chara`, `GameState`,
  `Big4E5BE0` in `include/types.h`; `ModelInst2` in `model.h`; per-unit headers
  `SeManager.h`, `HorseModel.h`, `ModelManager.h`, `SecretsScene.h`, `tu_0017BFE0.h`.
  Notes: `docs/notes/batch6.md`.
- 2026-11-22: **Pattern study 1 done** (`docs/notes/research1.md`): 3 parked functions
  now MATCH (re-run by the main session, data clean) — fix files in `staging/fixes/`
  (`ObjAction__func_002BB340.c`, `ObjAction__func_002B9890.c`,
  `SecretsScene__func_001FA5E0.c`), to be applied in `src/` by the real-build agent.
- 2026-11-22: **Batch 7: batch 5 promoted, 3 study fixes applied, +new units** → 2.437%
  (352 functions, 35 C units). `ObjAction.c` 40/46, `MovieTelop.c` 14/16,
  `SceneChapterTitle.c` 14/15, `SceneLoading.c` 10/13 (55% VU0), `DistantView.c` 3/8
  (46% VU0; 0x23ADC0, 0x23B820 not attempted). `staging/fixes/` is gone. Shared inlines
  (`pad_ok`, `pad_trig`, `ready_4E5BCE`, `stg_cur`) and more types now in
  `include/types.h`; new `include/ObjAction.h`, `include/SceneLoading.h`.
  Notes: `docs/notes/batch7.md`.
- 2026-11-22: **VU0 study done — SOLVED** (`docs/notes/vu0_study.md`). 31 real VU0
  functions MATCH standalone (re-run by the main session: 31/31, data clean), fix files
  in `staging/vu0/`; helper library `include/vu0.h` (33 inline helpers; copied from
  `staging/vu0/vu0.h`). Not yet in the real build.
- 2026-11-22: **Batch 8** → 3.144% (403 functions, 37 C units): `saveload.c` 37/38
  (14,048 of 15,392 B), `StateConfig.c` 13/34 (20 not attempted), `SceneChapterTitle.c`
  now 15/15 (`configure.py` adds `. = ALIGN(0x20);` before `main_TEXT_END`, so the last
  text function builds from C). `tools/m2c.py` now handles functions with jump tables.
  VU0 share of the remaining candidates: Field 7.5%, Stage 21.5%, im_manager 28.6%.
  Notes: `docs/notes/batch8.md`.
- 2026-11-22: **Batch 9 (staging): `tu_00151020` 50 / 72 functions match** (13,808 of
  60,240 B; harness re-run by the main session: exit 0, 50/50) — character
  action/movement code, 65% VU0. 19 of 34 COP2 functions matched. 3 parked (register
  colouring ×2; an `lbu` in a `blez` delay slot — new residual). 19 functions remain,
  all ≥ 0x350 bytes (44,640 B). **In `staging/tu_00151020.c` — not counted yet.**
  Full `Ch`/`Chara`, `Mov`, `Act`, `MotSet`, `HitPrm`, `Eff` layouts: `docs/notes/batch9.md` §5.
- 2026-11-22: **Batch 11 (staging): `Stage.c` 60 / 72 (9,120 of 19,568 B) and
  `im_manager.c` 52 / 81 (7,392 of 30,416 B)** — harness re-run by the main session:
  exit 0, 60/60 and 52/52, data clean. **In `staging/` — not counted yet.** Parked: 5
  Stage functions (register/FPU colouring ×4, constant CSE ×1). Not attempted: Stage 7
  (0x195D40 VU0; ≥0x350: 0x193370, 0x195130, 0x191B40, 0x1920F0, 0x1927F0, 0x192CE0 —
  the last four are siblings of matched 0x191880), im_manager 29 (all ≥0x130;
  chain 0x2277A0 → 0x227BD0 → 0x229260 must be done in that order, as static C).
  Real-build caveat: Stage 0x1954B0 matches only if 0x194F50 (parked) is static C
  defined before it. Notes: `docs/notes/batch11.md`.
- 2026-11-22: **Batch 10** → 3.661% (446 functions, 49 C units). 27 VU0-study functions
  promoted (12 new C units: tu_00147B30, tu_00161620, tu_0016E9E0, Stage, effect,
  tu_001E2F60, tu_0020ABD0, tu_002179F0, im_manager, tu_00236970, tu_00300360,
  tu_00300B80) + 16 backlog VU0 functions matched (SecretsScene now 20/20, ModelManager
  37/37, sc_ubase 0x19A780, …); 7 parked. Guide §7 rewritten (VU0 recipe); new helper
  `vu0CopyMatrix`; `vu0InnerProduct` corrected (`f32 r = 0.0f;` first).
  Notes: `docs/notes/batch10.md`.
- 2026-11-22: **Batch 12 (staging, large-function pass): `Stage.c` now 67 / 72
  (17,600 of 19,568 B = 90%), `im_manager.c` 59 / 81 (12,768 of 30,416 B = 42%)** —
  harness re-run by the main session: exit 0, 67/67 and 59/59, data clean. +14 functions,
  +13,856 B this batch. **Still in `staging/` — not counted yet.** Stage: 5 parked remain
  (0x194F50, 0x1941E0, 0x194420, 0x1957B0, 0x191570; retry did not match them).
  im_manager: 22 not attempted (17,648 B, list in `docs/notes/batch12.md` §6).
  Real-build caveats: Stage 0x1954B0 and 0x195130 match only with the parked 0x194F50
  compiled `static` before them; im_manager's 7 chain functions (0x226850, 0x226C10,
  0x227010, 0x2273C0, 0x2277A0, 0x227BD0 static; 0x229260 global) must be promoted together.
- 2026-11-22: **Batch 13** → 4.456% (504 functions, 50 C units). `tu_00151020` promoted
  (50 functions; rodata 0x376E00–0x376E38); `Ch` merged into `Chara` in
  `include/types.h` (layouts agreed everywhere), `Act` / `Mov` shared, vector type named
  `QVec`. +8 VU0 functions (MotionManager 7, tu_00332E20 1); 2 parked. New helper
  `vu0InversMatrix`; `vu0MulMatrix` operand list put in Sony's order. `staging/vu0/` is
  gone. Notes: `docs/notes/batch13.md`.
- 2026-11-22: **Batch 14 (staging, capped): `im_manager.c` now 71 / 81 (18,192 of
  30,416 B = 60%)** — harness re-run by the main session: exit 0, 71/71, data clean.
  12 attempted, 12 matched, +5,424 B, ~196k tokens. **Still in `staging/` — not counted
  yet.** Remaining 10 (12,224 B): VU0 0x223760, 0x2241A0, 0x224AC0, 0x2254F0, 0x225BF0;
  plain 0x223EB0, 0x227E80, 0x228730 (owns jump table 0x37BE30), 0x228A50, 0x228D40.
  Promotion notes (statics, chains, `fabs_bits`): `docs/notes/batch14.md`.
- 2026-11-22: **Batch 16 (staging): `im_manager.c` now 79 / 81 (27,168 of 30,416 B =
  89%)** — harness re-run by the main session: exit 0, 79/79, data clean (jump table
  0x37BE30 + literal 0x37BE90). +8 functions, +8,976 B. **Still in `staging/` — not
  counted yet.** Left: 0x223EB0 parked at 90.4% (EE `max.s`/`min.s` clamp written into
  one register — MWCC inline asm refuses an output named twice); 0x224AC0 (0x9C0, VU0)
  not attempted (structure notes in `docs/notes/batch16.md` §6). Full promotion list
  (statics + order, rodata items, `fabs_bits`) in the same notes.
- 2026-11-22: **Batch 15** → 5.292% (571 functions, 50 C units). `Stage.c` promoted:
  65 of 72 functions are C (rodata 0x3775E8–0x3777C8; region tables spaced correctly on
  the first build); 7 stay asm — 5 parked plus 0x195130 / 0x1954B0, which wait for
  0x194F50 (87.3%, register colouring) to become static C. New `include/Stage.h`.
  `tu_00151020`: +3 large VU0 functions (0x1516C0, 0x157F00, 0x153B50), 2 parked
  (0x1589F0 86.3%, 0x156AF0 96.7%); now 53 of 72. Notes: `docs/notes/batch15.md`.
- 2026-11-22: **Batch 17 (staging copy): `StateConfig.c` now 24 / 34 (6,304 of 17,136 B
  = 37%)** — harness re-run by the main session: exit 0, 24/24, data clean (3 jump tables
  + literal); `src/StateConfig.c` untouched. 12 attempted, 11 matched, +4,736 B, ~245k
  tokens. **`staging/StateConfig.c` is a full replacement for the real file — not swapped
  in yet.** Proposed rodata range 0x37AFC0–0x37B070 (unconfirmed). Left: 8 not attempted
  (0x1EBB70, 0x1EB250, 0x1EB700, 0x1EC170, 0x1ED550, 0x1EE000, 0x1EC600, 0x1ECC80) and
  2 parked (0x1EAAB0, 0x1EA8C0 at 82.1%). Promotion list: `docs/notes/batch17.md`.
- 2026-11-22: **Batch 18** → 6.710% (651 functions, 50 C units). `im_manager.c` promoted
  and finished to 80 of 81 (0x224AC0, 0x9C0, matched in 5 runs; only 0x223EB0 parked at
  90.4%); rodata 0x37BE30–0x37BEA0; new `include/im_manager.h`; `fabs_bits` now in
  `vu0.h`. `tu_00151020` +2 large (0x153770, 0x15C240) → 56 of 72.
  `__fixunssfdi = 0x124A58` added to `config/symbol_addrs.txt` (MWCC emits a call to that
  name itself for a float→u64 cast, so the libgcc function must carry the real name).
  Notes: `docs/notes/batch18.md`.
- 2026-11-22: **Batch 19 (staging copy): `StateConfig.c` now 30 / 34 (13,648 of
  17,136 B = 80%)** — harness re-run by the main session: exit 0, 30/30, 7 data items
  clean; `src/StateConfig.c` untouched. +6 functions, +7,344 B. **`staging/StateConfig.c`
  is a full replacement for the real file — not swapped in yet.** Proposed rodata range
  0x37AFC0–0x37B110 (unconfirmed). 4 parked: 0x1EAAB0 (57.8%), 0x1EA8C0 (82.1%),
  0x1EB700 (98.6%, one lui-register swap), 0x1EC600 (90.1%, globals read twice).
  Promotion list (statics `func_001EA370`, `func_001EA430`; header moves; the
  0x2FCF30-family draw callees must keep `u8` parameters): `docs/notes/batch19.md`.
- 2026-11-22: **Batch 21 (staging copy): `MotionManager.c` now 23 / 50 (5,568 of
  40,384 B = 14%)** — harness re-run by the main session: exit 0, 23/23;
  `src/MotionManager.c` untouched. 12 attempted, 11 matched (7 on first compile), but
  only +1,520 B: they were the 12 smallest. ~166k tokens. **`staging/MotionManager.c`
  is a full replacement for the real file — not swapped in yet.** Parked: 0x17A840
  (matches unchanged once the parked 0x17A530 is static C before it — unpark together).
  27 still asm: 25 never tried (next smallest 0x17AB00, 0x17A950, 0x172CD0, 0x17ADF0,
  0x173DA0, 0x179AD0; the 7 big VU0 ones 0x172790–0x174ED0 untouched).
  Header defect to fix on promotion: `func_00118950` is `(void *p, u32 n, int c)`.
  Notes: `docs/notes/batch21.md`.
- 2026-11-22: **Batch 20** → 6.891% (654 functions). `tu_00151020` +3 large (0x151C00,
  0x155830, 0x159340) → 58 of 72; 0x152DA0 parked at 99.8% (one `b` to the next
  instruction after an inlined angle wrap, ours has a `nop`). New `VU0_DISTANCE2XZ`
  statement macro in `vu0.h`. 14 functions left in the unit (37.7 KB): 6 parked, 8 never
  attempted (0x6A0–0x1930). Notes: `docs/notes/batch20.md`.
- 2026-11-22: **Batch 22 (staging copy): `MotionManager.c` now 35 / 50 (9,680 of
  40,384 B = 24%)** — harness re-run by the main session: exit 0, 35/35;
  `src/MotionManager.c` untouched. 14 attempted, 12 matched, +4,112 B, ~279k tokens.
  **`staging/MotionManager.c` is a full replacement for the real file — not swapped in
  yet.** Parked: 0x17A950 (needs static C 0x17A530), 0x178240 (94.4%, a1/a2 colouring).
  15 still asm (30.7 KB): the 0x17A530 trio, 0x178240, and 11 never attempted
  (0x177750, 0x172790, 0x177CB0, 0x172DD0, 0x178440, 0x173380, 0x178CC0, 0x1769A0,
  0x174150, 0x1718D0, 0x174ED0 — mostly large VU0). Promotion list (statics 0x179C60,
  0x179CE0, 0x179D50, 0x17A890; header moves): `docs/notes/batch22.md` §6.
- 2026-11-22: **Batch 23** → 7.475% (685 functions). `StateConfig.c` copy swapped in
  (30 of 34; rodata 0x37AFC0–0x37B110; new `include/saveload.h`; pad-1 helpers,
  `Ent128`, `Big4E3090`, `E3090()` in `types.h`). `Field.c`: 14 attempted, 14 matched in
  2 compile runs (+864 B) → 16 of 50; new `include/Field.h`; `StageHdr` is the 0x110-byte
  Field object. ~194k tokens. Notes: `docs/notes/batch23.md`.
- 2026-11-22: **Angle-wrap study done — SOLVED** (`docs/notes/wrap_study.md`).
  `staging/MotionManager.c` is now 38 / 50 (harness re-run by the main session: exit 0,
  38/38): 0x17A530 matched as a `static` K&R function using `wrap_h`, and 0x17A840 /
  0x17A950 unparked unchanged. tu_00151020 0x152DA0 matches via
  `staging/fixes/tu_00151020__func_00152DA0.c` (a `--variants` file for the real unit;
  re-run by the main session) — to be applied in `src/` by the real-build agent.
- 2026-11-22: **Batch 24** → 7.691% (700 functions). `Field.c` 30 of 50 (+14, 3,120 B;
  2 parked: 0x18D840 scheduling, 0x18F370 field read three times); the angle-wrap fix
  applied to `src/tu_00151020.c` (0x152DA0 → 59 of 72; `staging/fixes/` gone); guide §6
  wrap entry split into `wrap_h` / `wrap_pi`. `wrap_h` is still unit-local (moving it to
  `vu0.h` collides with the staging MotionManager copy's own definition).
  Notes: `docs/notes/batch24.md`.
- 2026-11-22: **Batch 25 (staging copy): `effect.c` 24 / 163** (harness re-run by the
  main session: exit 0, 24/24; `src/effect.c` untouched) — 24 attempted, 23 matched in 4
  runs, ~155k tokens, +1,104 B. Six effect record pools pinned (`Fx…` types). Parked:
  0x1D3470 (needs 0x1D2B00 / 0x1D2BA0 as static C first). Notes: `docs/notes/batch25.md`.
- 2026-11-22: **Batch 27 (staging copy): `effect.c` now 55 / 163 (5,584 of 52,528 B =
  11%)** — harness re-run by the main session: exit 0, 55/55; `src/effect.c` untouched.
  30 attempted, 30 matched (+0x1D3470 unparked), +4,336 B, 15 runs, ~254k tokens.
  **`staging/effect.c` is a full replacement for the real file — not swapped in yet.**
  All six pool record sizes pinned (`Fx526730` is 0x390 × 255, not 254). Skipped because
  their callees must be static C first: 0x1C9D30 (needs 0x1C7B10, 0x1C7D40, 0x1C7E30),
  0x1CC4A0 (needs 0x1CC370). 108 functions still asm; next 0x1CD830, 0x1CF320, then the
  0xC0 ones (0x1C9ED0, 0x1CAF30 are siblings of 0x1CB4A0). Promotion list (statics
  0x1D2B00, 0x1D2BA0; `include/effect.h`; `SCE_VIF1_SET_UNPACK`, `SPR()` → `macros.h`):
  `docs/notes/batch27.md`.
- 2026-11-22: **Batch 26 (reconstructed in `docs/notes/batch26.md`) + batch 29** →
  8.169% (734 functions). MotionManager swapped in (38 of 50; `include/MotionManager.h`;
  `wrap_h` lives once in `include/vu0.h`; `func_00118950` prototype fixed). `Field.c`
  now 38 of 50 (7,952 of 15,952 B); 7 parked in `nonmatching/Field/`. A scan for names
  declared in two units moved the identical ones to headers (new `StateConfig.h`,
  `tu_00161620.h`, `RelayCamera.h`). Notes: `docs/notes/batch29.md`.
- 2026-11-22: **Batch 30 (staging copy): `effect.c` now 67 / 163 (8,320 of 52,528 B =
  16%)** — harness re-run by the main session: exit 0, 67/67; `src/effect.c` untouched.
  14 attempted, 12 matched, +2,736 B, ~418k tokens (over the session target).
  **`staging/effect.c` is a full replacement for the real file — not swapped in yet.**
  Parked: 0x1C7E30 (0x830, 87.7%: 7 extra `nop`s, one per rolled loop — loop-label
  padding) and 0x1C9D30 (its C matches once 0x1C7E30 is static C before it). Statics now:
  0x1D2B00, 0x1D2BA0, 0x1C7B10, 0x1C7D40. Second chain still to do: 0x1CB930, 0x1CBB90,
  0x1CBF50, 0x1CC1C0, 0x1CC290 (static) → 0x1CC370 (static) → 0x1CC4A0. Next small ones:
  0x1CDAA0 (VU0), the 0xD0 packet family 0x1D3110 / 0x1D3230 / 0x1D3350, then 0x1C7890,
  0x1CF060, 0x1D00C0. Notes: `docs/notes/batch30.md`.
- 2026-11-22: **Batch 31** → 8.260% (764 functions). `sc_ctrl.c` 34 of 130 (+30 in one
  session, 30 of 30 attempted, 26 on first compile, ~233k tokens; 2,032 B — the small
  ones). Types: `ScEnts` at 0x4C7970 (16 × 0x170), `ScBlk` at 0x4C7840 (the "sc_" units
  probably share one .bss work block), `ScCol D_004C9428[64]`. New `include/sc_sysmsg.h`.
  The "sc_ctrl.c" literal at 0x377220 is shared with asm functions 0x183A20 / 0x185AC0,
  so it stays an extern. Notes: `docs/notes/batch31.md`.
- 2026-11-22: **Batch 32 (staging copy): `effect.c` now 90 / 163 (14,032 of 52,528 B =
  27%)** — harness re-run by the main session: exit 0, 90/90; `src/effect.c` untouched.
  26 attempted, 23 matched (5 VU0), +5,856 B, 34 runs, ~393k tokens.
  **`staging/effect.c` is a full replacement for the real file — not swapped in yet
  (89 functions over the build).** Parked: 0x1D3110 / 0x1D3230 / 0x1D3350 (local vector
  copied twice from its .data template), 0x1CF3D0 (86.8%: empty return block vs register
  colouring), 0x1CCD70 (87.7%: one temp in v0 instead of v1). Blocked: 0x1C9DC0 needs
  0x1C9260, 0x1C87A0, 0x1C8A70, 0x1C8C70, 0x1C8CF0 as static C first (chain 3); chain 2
  (0x1CB930 … 0x1CC370 → 0x1CC4A0) not started. Next: 0x1CF1F0, the 0x140 group
  (0x1C72C0, 0x1C8660, 0x1CFB80, 0x1D22F0, 0x1D2CD0), then 0x150 and up.
  `include/effect.h` list (9 functions called by other units) and rodata externs
  (D_00377F80 "effect.c", D_003782B4…C0): `docs/notes/batch32.md`.
- 2026-11-22: **Batch 33** → 8.456% (790 functions). `sc_ctrl.c` 60 of 130 (+26 of 30
  attempted, 4,336 B, ~344k tokens); 4 parked (three are a single register: v0 vs v1 or
  a0 vs s0; 0x18AAF0 has the wrong loop structure) and 0x18ADD0 blocked by 0x18AAF0.
  `ScCol` renamed `ScReq` (a 64-entry request queue); `Unit88`, `UnitInfo`,
  `Big4E5BE0.grp[0x70]` fields added in `types.h`. Notes: `docs/notes/batch33.md`.
- 2026-11-28: **Batch 36 (staging copy): `sc_ctrl.c` now 79 / 130 (10,592 of 40,384 B =
  26%)** — harness re-run by the main session: exit 0, 79/79; `src/sc_ctrl.c` untouched.
  20 attempted, 19 matched, +3,984 B, 18 runs (~221 B/run), ~270k tokens.
  **`staging/sc_ctrl.c` is a full replacement for the real file — not swapped in yet;
  it relies on `SPR()` being defined in `include/macros.h` (batch 35's change).** Parked:
  0x1894D0 (95.7%, two values competing for a3). 51 still asm (29.8 KB): 6 parked, 3
  skipped on purpose (0x182B70, 0x183090, 0x18B1B0), 8 of ≥ 0x400. Next group: 0x186000,
  0x1838F0, 0x187540, 0x1898D0, 0x185080, 0x187E20, 0x18AC90, FPU 0x183440, 0x189BA0.
  Promotion list (header moves; four `types.h` fields currently written as cast macros
  `UNIT_F24`, `INFO_F06`, `GSPL_F14`, `GSPL_F40`): `docs/notes/batch36.md`.
- 2026-11-28: **Batch 35 (+ batch 34 reconstructed in `docs/notes/batch34.md`)** →
  9.651% (908 functions). The effect copy is swapped in: `effect.c` is 119 of 163
  (26,608 of 52,528 B); static chains 2 and 3 are complete (batch 34 had finished them
  before it was cut off); chain 1 (→ 0x1C9D30) is still blocked by the parked 0x1C7E30.
  New `include/effect.h`; `SCE_VIF1_SET_UNPACK` and a guarded `SPR()` are in
  `include/macros.h` (nine units still carry an identical local `SPR`). 5 attempts in
  `nonmatching/effect/`. Job B: 12 of 12 matched in 10 runs (461 B/run).
  Notes: `docs/notes/batch35.md`.
- 2026-11-28: **Register study done** (`docs/notes/reg_study.md`): the v0-vs-v1 cause is
  found and 3 parked functions MATCH via fix files (re-run by the main session, each
  100%): `staging/fixes/sc_ctrl__func_00182380.c`, `sc_ctrl__func_00182090.c`,
  `effect__func_001CCD70.c` — to be applied in `src/`. Explained but blocked: sc_ctrl
  0x18B130 (needs 0x18ADD0, 0x18AAF0, 0x18AC90 as static C). Narrowed: effect 0x1CF3D0
  (registers explained; a stray `b +1; nop` remains). Open: StateConfig 0x1EB700,
  StgTexture 0x1FCB90, Bullet 0x1B4B70, MotionManager 0x178240 (a0/a1/a2 choices).
- 2026-11-28: **Batch 37** → 9.950% (936 functions). The sc_ctrl copy is swapped in and
  extended: `sc_ctrl.c` is 88 of 130 (13,232 B); the two register-study fixes for
  sc_ctrl are applied (0x182380, 0x182090); its first rodata range is set
  (0x377230–0x377260, the jump table of 0x187540). Guide §6 now has the
  v0-live-at-exit rule as one merged entry. `func_00255E90(int, QVec *)` settled
  (`BulletVec` is `QVec`). 3 new parked: 0x1894D0, 0x1898D0, 0x18AC90.
  Notes: `docs/notes/batch37.md`.
- 2026-11-28: **Batch 39 (retry pass over parked functions)** → 9.967% (937 functions).
  54 triaged, 10 retried, 1 matched (ObjAction 0x2BA650, 384 B, with the three loop
  pragmas + the original's remaining folds written by hand); ObjAction 0x2BB4A0 improved
  to 96.7% and 0x2BA400 to 83.0%. No blocker cleared (Stage 0x194F50; sc_ctrl
  0x18AAF0 / 0x18AC90). Guide §6 now has batch 36's idioms and the full loop recipe.
  Notes + triage table + tally: `docs/notes/batch39.md`.
- 2026-11-28: **Batch 38 (staging copy): `effect.c` 136 / 163 (33,792 of 52,528 B = 64%)**
  — harness re-run by the main session: exit 0, 136/136; `src/effect.c` untouched. 17
  attempted, 16 matched (+ the 0x1CCD70 fix), +7,184 B, 35 runs, ~436k tokens. Parked:
  0x1CB770 (58.2%, copy-loop strength reduction around `vu0CopyVector`). 27 still asm.
  Notes: `docs/notes/batch38.md`.
- 2026-11-28: **Read-again study done** (`docs/notes/reread_study.md`): 5 parked
  functions MATCH via fix files (re-run by the main session, each 100%):
  `staging/fixes/DistantView__func_0023AC90.c`, `Field__func_0018F370.c`,
  `Field__func_0018F0F0.c`, `ObjAction__func_002BA400.c` (real build needs `int f4310;`
  as a declared `GameState` member in `types.h`), `StateConfig__func_001EC600.c` (the
  0x582950 work block declared as one struct `CfgBlk`, unit-local). Improved, still
  parked: tu_00332E20 0x335220 (94.0%, s0/s2 swap left), sc_ctrl 0x18AC90 (61.2%; needs
  `GameState` extended to 0x44C4 with `u32 f44C0;`). Open: sc_ctrl 0x18AAF0. To be
  applied in `src/` by the next real-build agent.
- 2026-11-28: **Batch 40** → **10.445%** (963 functions; the 10% mark is passed). The
  effect copy is swapped in: `effect.c` is 136 of 163 (27 asm left, 5 parked files);
  `sc_ctrl.c` is 97 of 130 (+9 of 10 attempted; 0x182810 parked at 98.1%, scheduling
  only). `Chara` + 0x118 is an anonymous union (`int f118` / `u8 b118`);
  `include/effect.h` gained three prototypes; guide §6 has the batch 38 and batch 40
  idiom blocks. Notes: `docs/notes/batch40.md`.
- 2026-11-28: **Batch 41 (staging, new unit): `ModelSugo6.c` 28 / 57 (2,864 of 12,976 B
  = 22%)** — harness re-run by the main session: exit 0, 28/28. 30 attempted, 28 matched
  (25 on their group's first compile), 16 runs, ~305k tokens. The unit is the
  board-game ("sugoroku") mode's model objects; one block struct `SgBlk D_005C5C30`
  (0x1F0) serves all matches (the file map's .bss start for the unit should probably be
  0x5C5C30, not 0x5C5C48). **`staging/ModelSugo6.c` is a from-scratch file (address
  order, `/* func_X: asm */` placeholders); the unit is still plain asm in the build.**
  Parked: 0x2E64B0 (94.4%, constant-temp colouring of pi), 0x2E7080 (89.5%, FPU
  colouring). 27 not attempted; next 0x2E7BC0, the pair 0x2E78E0 / 0x2E79A0, 0x2E8280,
  0x2E86D0, 0x2E87D0, 0x2E8420. Promotion list (effect.h / model.h additions, cast
  macros `MI_B166` / `MI_B167`, rodata externs): `docs/notes/batch41.md`.
- 2026-11-28: **Batch 42** → 10.590% (968 functions). The five read-again fixes are in
  the build (DistantView 0x23AC90; Field 0x18F370, 0x18F0F0 → Field is 40 of 50;
  StateConfig 0x1EC600 → 31 of 34; ObjAction 0x2BA400 → 44 of 46); `GameState.f4310` is
  a declared member. The reload model is guide §6 "Re-reads: when MWCC loads a value
  again". MovieTelop 0x1F0E30 improved to 96.2% and 0x1F1960 to 83 bad (was 88) — both
  now limited by GPR colouring. `staging/fixes/` is gone. Notes: `docs/notes/batch42.md`.
- 2026-11-28: **Batch 43 (staging): `ModelSugo6.c` 47 / 57 (8,320 of 12,976 B = 64%)** —
  harness re-run by the main session: exit 0, 47/47, jump table 0x38F080 (0x30) and the
  "ModelSugo6.c" literal 0x38F0B0 (0xD) data OK. 20 attempted, 19 matched (16 on first
  compile), +5,456 B, 15 runs (364 B/run), ~317k tokens. Parked: 0x2E9140 (96.2%, pragma
  conflict: one ternary needs `opt_rebuildconditionals off`, another select in the same
  function must not have it). Blocked: 0x2E6690 (needs the parked 0x2E64B0 as static C).
  Not attempted: 0x2E88B0, 0x2E8B20, 0x2E7D30, 0x2E67E0, 0x2E72F0, 0x2E6990. Rodata range
  for `config/units.csv`: 0x38F080–0x38F0C0 (`D_0038EFF0` stays extern). Promotion list:
  `docs/notes/batch43.md`.
- 2026-11-28: **Batch 44** → 10.887% (979 functions). `effect.c` is 147 of 163 (+11 of 12
  attempted, 6,576 B, 14 tuning runs = 470 B/run, ~360k tokens); `func_001C9020` and
  `func_001D1FD0` became `static` by the register rule; the reload model explained three
  functions' reloads from plain C. Parked: 0x1C6870 (42.3%, unrolled-init-loop index
  form: the original unrolls a 15-group reset loop 5× and recomputes the index with a
  `mult` in every copy). 16 asm left in effect: 8 parked, 3 set aside, 5 eligible.
  Notes: `docs/notes/batch44.md`.
- 2026-11-28: **Batch 45 (staging, new unit): `PartsSugo6.c` 30 / 87 (2,912 of 66,352 B
  = 4%)** — harness re-run by the main session: exit 0, 30/30, "PartsSugo6.c" literal
  (0x38D290, 0xD) data OK. 30 attempted, 30 matched (26 on their group's first compile),
  8 runs, ~247k tokens. Work block `PsWork D_005C1290` (0x5A4 bytes; the file map starts
  the unit's .bss at 0x5C12FC and gives 0x5C1290 / 0x5C1294 to neighbouring units — and
  tu_0028CC60 at 0x28CC60–0x28CD50 is probably this unit's first two functions).
  **A 0x810-byte sibling family of six** (0x28D210, 0x28E5F0, 0x28EE00, 0x28F610,
  0x28FE20, 0x290630; 0x28DA20 is a larger member) differs only in labels and immediates
  — 12.4 KB for one real match plus five derivations. 0x29BA10 must be `static` above
  0x29C020. 57 not attempted. Promotion list (new `cmnparts.h`, sugoroku header, rodata
  range 0x38D290–0x38D2A0): `docs/notes/batch45.md`.
- 2026-11-28: **Batch 46** → **11.345%** (1,030 functions, 51 C units). `ModelSugo6.c`
  is promoted from its from-scratch staging file (47 functions; the expected headline was
  hit exactly) and extended to 51 of 57 (+4 of 5 attempted; 0x2E67E0 is blocked by
  0x2E6690, which is blocked by the parked 0x2E64B0). `ModelInst` gained `m120[4][4]`,
  `u8 f166`, `u8 f167`; several prototypes moved to `effect.h`, `model.h`, `types.h`,
  `MotionManager.h`; `BulletInst` is a typedef of `ModelInst`. Guide §2 has a new step on
  promoting a harness-only staging file. Notes: `docs/notes/batch46.md`.
- 2026-11-28: **Batch 47 (staging): `PartsSugo6.c` 48 / 87 (18,416 of 66,352 B = 28%)** —
  harness re-run by the main session: exit 0, 48/48, data OK. 19 attempted, 18 matched,
  +15,504 B in 21 runs (~738 B/run), ~369k tokens. **The 0x810 family of six matched
  through ONE macro** `PS_FRAME(name, id, wmin, wsub, xl, hmin, hsub, yt, u1..u3, v1..v3)`
  (first member 3 runs, the five siblings in one run): a window frame drawn as 9
  GS-packet sprites, modelled on SceneChapterTitle 0x355230. `static` 0x29BA10 (above
  0x29C020). Parked: 0x29A6F0 (34.6%, the twin of StateConfig 0x1EA8C0). Not attempted:
  0x29C020 (0x730, VU0; prep in the notes). Left: 17 functions < 0x400, 21 of ≥ 0x400
  (try the `PS_FRAME` structure on 0x28DA20 first). Conflict to settle at promotion:
  ModelSugo6.c declares `D_005C127A` / `7E` / `7F` as `u8[]`, PartsSugo6 needs the struct
  `SgTurn D_005C127A`. Promotion list: `docs/notes/batch47.md`.
- 2026-11-28: **Batch 50** → 11.533% (1,056 functions, 52 C units). `cmnparts.c` is 26
  of 40 (+26 of 30 attempted; 4,160 B). New `include/cmnparts.h` with 29 prototypes
  (23 C functions, 6 asm) and the pack types; `BriefingCmnParts.c` uses it. Work block
  `CpWork D_004E2FE0` (0xB0 bytes). Parked: 0x1B0150 (blocked by 0x1AF990, which must be
  static C), 0x1B0B10 / 0x1B0250 (template vector copied twice from .data), 0x1AF1F0
  (81.2%). Not attempted: 4 functions < 0x400 and six of ≥ 0x400.
  Notes: `docs/notes/batch50.md`.
- 2026-11-28: **Batch 51 (staging): `PartsSugo6.c` 61 / 87 (26,080 of 66,352 B = 39%)** —
  harness re-run by the main session: exit 0, 61/61, 3 data items OK ("PartsSugo6.c"
  0x38D290, jump table 0x38D2B0 of 0x296C30, `.sdata` template 0x39C170 of 0x296F50).
  15 attempted, 13 matched, +7,664 B, 21 runs (365 B/run), ~447k tokens (over target).
  Parked: 0x298390 (95.2%, store/lui scheduling), 0x29B0B0 (66.7%, preamble scheduling
  around a rolled clear loop). 0x28DA20 characterised (same 3×3 layout as `PS_FRAME`;
  the six side pieces are 4-vertex gradient strips via `func_00105C70` /
  `func_00105D10` — plan in the notes), not attempted; 0x29C020 not attempted. Left: 3
  parked, 2 small (0x294590, 0x29BD70), 21 of ≥ 0x400. **Rodata ordering problem for
  promotion:** "%5d" (0x38D2A0, used by 0x294590) and "%02d" (0x38D2A8, used by
  0x2948C0) lie between the C-owned literal and jump table, so 0x296C30 can only go into
  the build together with those two functions as C (or with those strings defined in C
  in address order); `.sdata` has the same issue around 0x39C170.
  Promotion list: `docs/notes/batch51.md`.
- 2026-11-28: **Batch 52** → 11.652% (1,060 functions). **Build gap fixed** in
  `configure.py`: the `cc` rule now writes a depfile listing every header that exists at
  compile time (the static header list was frozen at configure time, so a header created
  later — like `cmnparts.h` — was a dependency of nothing), and the compiler id is part
  of the command; proven with a breakage test (a `#error` in a new header now fails the
  build). `cmnparts.c` is 30 of 40 (+4 of 6 attempted, incl. the sprite primitive
  0x1B0E20); parked: 0x1AF990 (67.6%, register colouring; blocks 0x1AFF60 at 95.1% and
  0x1B0150 at 90.8%). `CpLerp lerp[5]`, `CpFont` added. Notes: `docs/notes/batch52.md`.
- 2026-11-28: **Batch 53 (staging): `PartsSugo6.c` 64 / 87 (31,872 of 66,352 B = 48%)** —
  harness re-run by the main session: exit 0, 64/64, 10 data items OK. 5 attempted, 3
  matched: 0x2948C0 (0x840; owns "%02d", five `.sdata` templates and one `.data`
  template), 0x29BD70 (init block), **0x28DA20 (0xBD0) on the first compile** via the
  planned `PF_STRIP` macro. Parked: 0x294590 (99.0%, two selects needing opposite
  `opt_rebuildconditionals` settings), 0x29C020 (72.2%). +5,792 B in 24 runs, ~418k
  tokens. **The rodata ordering problem is NOT resolved:** "%5d" (0x38D2A0) belongs to
  the parked 0x294590 and still sits between C-owned items; the new `.sdata`
  (0x39C148–0x39C175) and `.data` (0x36CB10) items have asm-owned data on both sides.
  Untested idea: define `const char D_0038D2A0[] = "%5d";` in C at its position. Left: 5
  parked, 18 never-attempted functions of ≥ 0x400. Promotion list: `docs/notes/batch53.md`.
- 2026-11-28: **Select study done — SOLVED, with no pragma** (`docs/notes/select_study.md`).
  `staging/PartsSugo6.c` is now 65 / 87 (harness re-run by the main session: exit 0,
  65/65, 11 data items OK incl. "%5d" at 0x38D2A0 — **the rodata ordering blocker is
  gone**: C now owns 0x38D290–0x38D2C8 contiguously). ModelSugo6 0x2E9140 matches via
  `staging/fixes/ModelSugo6__func_002E9140.c` (re-run by the main session: 100%) — to be
  applied in `src/`.

- **Batch 54 (2026-11-28)**: `src/SceneTitle.c` opened in the real build (0x29DAD0–0x2A93A0,
  71 functions): 26 matched, rodata 0x38D7B0–0x38D7C0, new `include/SceneTitle.h`; work
  blocks `StObj D_005C1830`, `StWork D_005C1860`, `StFlags D_005C19F0`; parked: LZ family
  0x2A8F10/9000/90F0/91E0 and 0x2A9360. New idioms in guide §6 ("SceneTitle (batch 54)"):
  const table through a register base needs an inner-block `const s16 *const t` + inline;
  byte list by index through a plain local struct pointer. Progress 11.779% (1,086
  functions, 53 C units), sha1 OK. Details: `docs/notes/batch54.md`.

- **Loop-alignment study (2026-11-28, harness-only)**: MWCC pads a label to 8 bytes when
  the code just before it is inside a loop (if-joins in a loop body, inner-loop heads, the
  label after a back edge); checked on 275 matched functions with loops (0 labels padded
  after out-of-loop code). `#pragma opt_returnloopdepthinstatementvalue on` around a
  function (push/pop) turns the padding off and changed nothing else. Matched in the
  harness: effect 0x1C7E30, 0x1C9D30, 0x1C9FE0; sc_ctrl 0x182B70 (its fix was only
  "constant arm first" in a ternary). Fix files in `staging/fixes/`, not yet applied.
  Details: `docs/notes/align_followup.md`.
- **Batch 55 (2026-11-28)**: `staging/PartsSugo6.c` promoted to `src/PartsSugo6.c`
  (text 0x28CD50–0x29D080, rodata 0x38D290–0x38D2C8, data 0x36CB10–0x36CB20, sdata
  0x39C148–0x39C175; 65 of 87 functions C), ModelSugo6 0x2E9140 fix applied (52/57), new
  `include/sugoroku.h` (SgBits/SgPl/SgGame/D_005BE140), `func_002A7550` prototype moved to
  SceneTitle.h, `configure.py` counts a `//@` tag as a definition (silences 10 false
  warnings). Progress 13.278% (1,152 functions, 54 C units), sha1 OK.
  Details: `docs/notes/batch55.md`.
- **Batch 56 (2026-11-28)**: the four loop-alignment fix files applied (effect 0x1C7E30
  with the pragma, 0x1C9D30, 0x1C9FE0; sc_ctrl 0x182B70) and deleted; pragma rule in guide
  §6; the four pragma candidates in open units need no pragma (not decompiled);
  SceneTitle +20 (46 of 71): 0x2A8790, 0x2A8B20, 0x2A8CB0, 0x2A8DC0, 0x2A37B0 / 0x2A38E0,
  0x2A6910, 0x2A6A90, 0x2A64F0 and the 11 phase set-ups 0x2A44A0..0x2A5D50; 0x29DB30
  blocked (rodata shared with asm 0x29FB00). Prototypes moved into `ModelManager.h` /
  `MotionManager.h`, new `include/FlagModel.h`. Nothing parked. Progress 13.904% (1,176
  functions, 54 C units), sha1 OK. Details: `docs/notes/batch56.md`.
- **Batch 58 (2026-11-28; cut off by the usage limit and resumed)**: new
  `tools/store_decode.py` (lists a function's stores in order, records sorted by last /
  first store, `--src` side by side, `--variants`; replaces the `build/b56/` scripts;
  documented in guide §1 and §6). SceneTitle +12 (58 of 71): 0x2A6090, 0x2A3A10,
  0x2A0C60, 0x2A07B0, 0x2A0A40, the pair 0x2A7790 / 0x2A7F90, 0x2A6F90, 0x29E3C0,
  0x2A6680, and 0x29FB00 which unblocked 0x29DB30. SceneTitle rodata range now
  0x38D680–0x38D7C0. Nothing parked. Progress 14.569% (1,188 functions, 54 C units),
  sha1 OK. Details: `docs/notes/batch58.md`.
- **Batch 57 (2026-11-28, harness-only)**: `staging/StateShop.c` from scratch — 24 of 43
  functions match (all small ones tried, plus 0x2DE620), three jump tables data OK.
  Parked in `staging/nonmatching/StateShop/`: 0x2DF380 (loop induction variables, 69.9%),
  0x2E18F0 (t-register assignment, 84.0%), 0x2E3720 (same + `lui` never shared, 88.4%).
  Not in the build yet. Details and promotion list: `docs/notes/batch57.md`.
- **Batch 59 (2026-11-28, harness-only; cut off by the usage limit and resumed)**:
  `staging/StateBattle.c` from scratch — 30 of 33 functions match (9,568 of 12,768
  bytes), jump table 0x37AF00 data OK. Parked: 0x1D9530 (address CSE / folding, 96.2%).
  Not attempted: 0x1D8B50 (VU0), 0x1D9880. Not in the build yet. Details and promotion
  list: `docs/notes/batch59.md`.
- **Batch 61 (2026-11-28, harness-only)**: `staging/ScenePreBattle.c` from scratch — 26 of
  51 functions match (12,000 of 56,672 bytes; all 28 under 0x300 tried), no data emitted.
  Parked in `staging/nonmatching/ScenePreBattle/`: 0x2D6CB0 (one temp register, 98.7%),
  0x2DAAA0 (s0/s1 swapped, 89.4%), 0x2CF4C0 (s-register assignment, 66.8%). Not in the
  build yet. Details and promotion list: `docs/notes/batch61.md`.
- **2026-11-28 — light-Fable mode set up (user's decision, "option A")**:
  `tools/verify.sh` (full check / staging check), `tools/commit_batch.sh` (check, then
  commit; agents commit through it), `docs/agent_brief.md` (standing brief),
  `docs/queue.md` (work queue, items 60–66), rule in `CLAUDE.md` §7, playbook rewritten.
  From here on this list gets its batch lines at checkpoints.

- **2026-11-28 — batches 60, 62, 63, 64 (first checkpoint interval of light-Fable mode)**:
  - Batch 60 (a8e47af): StateShop (24/43) and StateBattle (30/33) promoted; the three
    type conflicts settled (`D_004E2FAC` `int[]`, `D_0039C640` `struct Obj1E8 *`,
    `Rec240` / `Rec0F0` in types.h); `tools/promote.py`. 15.275%, 56 units.
  - Batch 62 (919267f): ScenePreBattle 33/51 in staging (+7; parked 0x2D9EA0, 0x2D48F0,
    0x2D1A40).
  - Batch 63 (f8776e1, d0519cc): ScenePreBattle promoted (33/51), `include/font.h`;
    SceneTitle 0x2A0180 → 59/71. 16.232%, 1276 functions, 57 units.
  - Batch 64 (756f55e): `staging/SceneMugenSel.c` from scratch, 27/31, nothing parked.
  - Checkpoint: own `tools/verify.sh` PASS at 16.232%; `tools/commit_batch.sh` got a
    `study` mode; `docs/agent_brief.md` got four habits; queue refilled (65–70).

- **2026-11-28/29 — batches 65–68 (second checkpoint interval)**:
  - Batch 65 (525ddda, 4bac0e7): SceneMugenSel promoted (27/31, rodata from C); StateShop
    0x2E5200 / 0x2E57C0 / 0x2E5BD0 (rodata range to 0x38EFF0); StateBattle 0x1D9880.
    16.724%, 1307 functions, 58 units.
  - Batch 66 (12fdc11): `staging/SceneStageSel.c` from scratch, 29/38, parked 0x2B5960.
  - Batch 67 (71a411d, 0aa021a): `tools/check_parked.sh` (5 broken parked files
    repaired), `tools/gen_variants.py`, `tools/harness_all.py`, `tools/local_protos.py`;
    StateBattle.c's 56 foreign prototypes moved to owners' headers, camera-pointer
    conflict closed; ScenePreBattle 0x2D6610 / 0x2CEF70 / 0x2D9010 → 36/51. 16.920%, 1310.
  - Batch 68 (d25cca1, study): the `.data` template double copy solved for vectors
    (3-member union copied from an extern of the same union type); 5 fix files in
    `staging/fixes/`; the 4 × 4 matrix shape (0x2D48F0) still open at 72.7%.
  - Checkpoint: own `tools/verify.sh` PASS at 16.920%; queue refilled (69–74); brief:
    templates for every large function, union idiom, `u8` prototypes, parked check.

- **2026-11-29 — batches 69–72 (third checkpoint interval)**:
  - Batch 69 (03c5754, fc2274f): SceneStageSel promoted (29/38); the five template-copy
    fixes applied (effect ×2, cmnparts ×2, tu_00151020); StateShop 0x2E49C0 / 0x2E4DE0;
    tu_001E2F60 0x1E3580 parked 84.4%. 17.359%, 1346 functions, 59 units.
  - Batch 70 (aef59db): `staging/SceneCharaSel.c` from scratch, 16/25, 3 parked.
  - Batch 71 (fe35a4f, 76ca032): SceneMugenSel complete (31/31, jump table from C);
    StateShop 0x2DFF40 / 0x2E3A40 / 0x2E1BE0 / 0x2E3ED0 → 33/43; sc_ctrl's
    `func_00183090` prototype corrected. 17.968%, 1354 functions.
  - Batch 72 (5603000): `staging/StatePreBattle.c` from scratch, 18/27, 2 parked.
  - Checkpoint: own `tools/verify.sh` PASS at 17.968%; queue refilled (73–78); decisions
    for SceneCharaSel's two conflicts are in queue item 73.

- **2026-11-29 — batches 73–76 (fourth checkpoint interval), then stopped**:
  - Batch 73 (77afdeb, 7f3f547): SceneCharaSel promoted (16/25, new SceneCharaSel.h with
    `D_005C1B04` and `func_002ABF20(u8)`); `mwcc_try.py` accepts placeholder comments,
    `gen_variants.py` expands the template head; SceneStageSel 0x2B0730 / 0x2B49C0 /
    0x2B5D10 / 0x2B0B50 (first rodata range 0x38DD60–0x38DDA0), 0x2B4460 parked 97.1%;
    `tools/apply_variant.py`, `tools/case_stores.py`. 18.503%, 1374 functions, 60 units.
  - Batch 74 (e4fb767): `staging/StatePostBattle.c` from scratch, 11/19 + 3 true matches
    behind the harness MATCH* artefact; the unit's `.bss` is one struct.
  - Batch 75 (88925f2): `mwcc_try.py` HI16/LO16 pairing in table order; StatePreBattle
    promoted (18/27, rodata 0x37C0A0–0x37C0F0); StateShop 0x2E2310 (98.3%) / 0x2E04D0
    (86.8%) / 0x2DF5C0 parked — suspect: cast views of the game state. 18.794%, 1392
    functions, 61 units.
  - Batch 76 (ff5bb32, study): issue order of independent load chains solved (volatile
    head read / twice-assigned local); 4 fix files (SceneCharaSel 0x2AB6A0,
    StatePreBattle 0x232CF0, ModelSugo6 0x2E7080, SceneStageSel 0x2B4460).
  - Checkpoint + stop: own `tools/verify.sh` PASS at 18.794%; queue refilled (77–82);
    full handoff (this file, queue, playbook, agent brief).
  - Batch 77 (ca291a2): StatePostBattle promoted (14/19, the three former MATCH* are
    byte-exact in the build); batch 76's four fix files applied; `func_0031DC50` with
    `u8 alpha` in types.h; StatePreBattle pages 0x230F30 / 0x232060 MATCH at the first
    compile, 0x233120 parked 94.6%; `tools/od.sh`; `include/StateShop.h`. 19.523%, 1412
    functions, 62 units.
  - Batch 78 (6db3cb9): `staging/StateTreasures.c` from scratch, 16/17 (7,552 bytes),
    func_001EED10 parked 99.5%; the unit's `.bss` as one struct (third confirmation).
  - Batch 79 (42953eb): types.h game-state members (`GcItem`, `GameChara.r[8]`, status
    block, `GameState.money`, lists, 0x43D0–0x44C0 records); StateShop 0x2E04D0 /
    0x2E2310 MATCH; 0x2E18F0 91.4%, 0x2DF5C0 76.4%, 0x2DEA60 60.3% parked; the scheduling
    rule on RelayCamera / ModelSugo6 / cmnparts / Field: none matched;
    `tools/scan_parked.py`. 19.678%, 1414 functions, 62 units.
  - Batch 80 (96dd76e, study): VU0 pilot — every `vu0.h` block exact at the first
    compile in three new units; fix files StateBattle 0x1D8B50, SceneCharaSel 0x2AA470
    (4,096 bytes); ScenePreBattle 0x2D7320 / 0x2D78C0 match once `func_002D2CF0` is
    static C.
  - Checkpoint after batch 80 (2026-11-30): own `tools/verify.sh` PASS at 19.678%; queue
    refilled (81–86); agent brief (direct member vs cast view, VU0 rules, static callee,
    two-definition `or`, header snapshot for harness agents).
  - Batch 81 (571cfea, b12b908): StateTreasures promoted (16/17, the cast view replaced
    by the direct `GcItem` member); batch 80's two fix files in (func_002A76E0's
    parameters reordered); ScenePreBattle `func_002D2CF0` MATCH as a static function,
    then 0x2D7320 / 0x2D78C0 unchanged; StatePreBattle 0x230900 / 0x232580 MATCH;
    `tools/rodata_range.py --staging`. 20.566%, 1437 functions, 63 units.
  - Batch 82 (4ce7df9): `staging/Weapon.c` from scratch, 22/23 (8,208 bytes), nothing
    parked.
  - Batch 83 (9bcdd23, d744744, 7cf4b6f): Weapon promoted without a change and completed
    (23/23, 0x16C7B0 at the first compile once its two callees were static);
    StatePostBattle 0x22AF30, PartsSugo6 0x29B0B0 (`= {0}`) MATCH; 0x22BEA0 (43.4%) and
    SceneCharaSel 0x2AABA0 (97.7%) parked; `func_0014FBE0` stays a local declaration per
    unit; file-map corrections for Weapon. 21.149%, 1462 functions, 64 units.
  - Batch 84 (cd57cc5, study): register colour of two live values — the later-defined
    value gets the lower register; four fix files (StatePostBattle 0x22BE00, ObjAction
    0x2BB4A0, MotionManager 0x178240, ScenePreBattle 0x2D6CB0); 0x233120 / 0x1EED10 not
    solved.
  - Checkpoint after batch 84 (2026-11-30): own `tools/verify.sh` PASS at 21.149%; queue
    refilled (85–90); agent brief (colour rule, static linkage matters for callers, park
    a large function under 70% after 6 runs).
  - Batch 85 (86a26cf, e09bd78, 2bd9277): batch 84's four colour fixes applied;
    SceneCharaSel 0x2ADEE0 (0x1440, the 21-case phase switch) MATCH in 4 runs from the
    prepared `case_stores.py` draft; VU0 SceneCharaSel 0x2A9CB0, SceneStageSel 0x2B1360
    MATCH; `tools/win.py`. 21.659%, 1469 functions, 64 units.
  - Batch 86 (a5d8af4): `staging/MiniMap.c` from scratch, 18/25 (8,528 bytes), 0x21A820
    parked 97.5%; the file map's row was too narrow at both ends (unit 0x218550–0x21DBE0).
  - Batch 87 (e883b08, 64d7d54, d3060a3, 7f3ac10): MiniMap promoted with the corrected
    row; `D_004C7844[4]` / `D_004E2FA8[4]` sized in types.h; `include/MiniMap.h`;
    ScenePreBattle 0x2D7E80 (0x1190) and StatePreBattle 0x2345D0 (0x7E0, rodata range to
    0x37C150) MATCH; prototypes decide a caller's argument load order. 22.338%, 1489
    functions, 65 units.
  - Batch 88 (333c0dd): `staging/StgAmbient.c` from scratch, 18/23 (7,136 bytes), three
    parked (99.6% / 97.9% / 96.2%); three functions match only with per-function pragmas.
  - Checkpoint after batch 88 + stop (2026-11-30): own `tools/verify.sh` PASS at 22.338%;
    queue refilled (89–94); agent brief (unit-boundary check, prototypes and argument
    order, pragma try for loops, heredoc); playbook (decision patterns, costs, the
    from-scratch → promotion pattern, resuming cut-off agents); full handoff.
  - Batch 89 (51eef1f): StgAmbient promoted (18 functions, `include/StgAmbient.h`, 66
    units); StatePreBattle 0x22FB10 (0xCF0, VU0) and MiniMap 0x219F60 (0x500) MATCH;
    MiniMap 0x2191D0 parked 93.6%; `rodata_range.py` ends at the first shared item and
    knows static functions, `case_stores.py` follows a `--reg` base per block. 22.868%,
    1509 functions.
  - Batch 90 (a278422): loop study — an enum-typed loop counter = propagation + strength
    reduction off for that loop; an int / u32 conversion in an index or loop test = no
    strength reduction / no unrolling there; 16 fix files (14 MATCH, parked StgAmbient
    0x220860 solved, Field 0x18E410 → 95.3%, StateShop 0x2DEA60 → 92.8%).
  - Batch 91 (5cac60a): the 16 fix files applied (no loop pragma left in 11 matched
    functions; StgAmbient 0x220860 in C); StateShop 0x2E0BD0 parked 97.2%;
    `tools/loop_guards.py`; the post-commit hook and `tools/commit_batch.sh` no longer
    take another agent's staged files into a commit. 22.894%, 1510 functions.
  - Batch 92 (366627c): `staging/ItemModel.c` from scratch, 19/19 (10,352 bytes), nothing
    parked; the file map's rows hold.
  - Checkpoint after batch 92 + stop (2026-12-05): own `tools/verify.sh` PASS at 22.894%;
    queue refilled (93–98); agent brief (loop rules and `loop_guards.py`, dedicated
    locals, re-run an empty `rodata_range.py`); playbook (hook fix, cost of this
    interval, resume message); full handoff.
  - Batch 93 (a1c8d8a, 366a3de, da11ff6, 93ef307): ItemModel promoted (19 functions, 67
    units); StateShop 0x2E2980 (0xC70) and StgAmbient 0x21FE00 (0x9E0) MATCH;
    `apply_variant.py --func-only`, `loop_guards.py` with a wider guard window,
    `tools/join_variants.sh`. 23.619%, 1531 functions. (A PC crash cut it off once.)
  - Batch 94 (5fd3dc6): `staging/font.c` (10 of 17 match, 2 parked, the unit is
    0x144340–0x147B20) and `staging/tu_0021DBE0.c` (6 of 7, the unit is
    0x21DBE0–0x21E350, tu_0021DFD0 merged in); both boundary corrections confirmed by
    the main session (a8c8ba0).
  - Batch 95 (23cc92a, 8a77515, 7835bf4): font.c and tu_0021DBE0 promoted with the
    widened rows (69 units, no code change); MiniMap 0x21B470 (0xAF0) MATCH, MiniMap
    0x218550 parked 60.9% and 0x21CC70 parked 60.2%. 24.030%, 1548 functions.
  - Batch 96 (23443af): register study — MWCC numbers a function's values (parameters,
    real locals in declaration order, compiler values, then later webs of reused
    variables) and gives the later number the lower register; six fix files (4 MATCH:
    StateShop 0x2E0BD0, Stage 0x194420, ScenePreBattle 0x2DAAA0, SeManager 0x245560;
    StatePreBattle 0x231C50 → 96.2%, cmnparts 0x1AF990 → 83.2%).
  - Checkpoint after batch 96 + stop (2026-12-06): own `tools/verify.sh` PASS at 24.030%;
    queue refilled (97–102); agent brief (register-numbering recipe, asm callees with
    more arguments, park a large function below 70% after 3 runs); playbook (resume
    after a PC crash, push race, cost of this interval); full handoff.
  - Batch 97 (b2ddc03): batch 96's four MATCH fixes applied; font 0x146370 / 0x1471D0
    MATCH; loop-guard templates tu_00196E60 0x197070 (+ two getters), sc_ctrl 0x187F60,
    Field 0x18CF00 MATCH; MiniMap 0x21CC70 60.2% → 95.7% (same-unit callees static);
    tu_00304880 0x304AB0 parked 69.7% (unit boundary); `tools/od_regs.py`,
    `tools/scan_regonly.py`, compile-only check of an all-parked staging file. 24.344%,
    1559 functions.
  - Batch 98 (bac2a43): `staging/tu_00257480.c`, 10 of 11 match, 0x257A50 parked 99.4%
    (a parameter's stack slot); boundary confirmed; lead on the 16-byte spill slot (a
    merge of two named variables).
  - Batch 99 (9b9d3c4): tu_00257480 promoted (70 units, `include/tu_00257480.h`);
    font's five glyph draws MATCH (font.c is all C, 17 functions); the three large
    functions of its list not attempted. 24.829%, 1574 functions.
  - Batch 100 (ffda653): `staging/tu_00234E40.c`, all 18 functions match (6,960 bytes),
    boundary confirmed, four packet-code idioms.
  - Checkpoint after batch 100 (2026-12-06): own `tools/verify.sh` PASS at 24.829%;
    queue refilled (101–104): the three-unit merge around 0x304AB0, the temps study in
    place of the argument-load study (now in the backlog); agent brief ("as budget
    allows" is not optional, a compaction is no reason to stop).
  - Batch 101 (3e604a6): tu_00234E40 promoted (18 functions, 71 units); tu_00302200 /
    tu_00304700 / tu_00304880 merged into one C unit tu_00302200 (sha1 OK at the first
    build), func_003024E0 (static) and 0x304AB0 MATCH; StateShop 0x2DD770 (0xD40),
    SceneCharaSel 0x2A9410 (0x8A0), ScenePreBattle 0x2D0070 (0x900) MATCH; ScenePreBattle
    0x2D0970 parked 89.1%, 0x2D3850 left for a matrix study. 25.516%, 1597 functions.
  - Batch 102 (464af78): study of MWCC's value numbering — a local keeps declaration
    order only when it is copied to a call argument or returned; other locals and
    unnamed CSE values are numbered at their first definition / occurrence (right
    operand first, call arguments right to left); a named local ranks before an unnamed
    value. Two MATCH fix files (ModelSugo6 0x2E64B0, MovieTelop 0x1F0E30 — the second
    found by the scan step); seven members unchanged, each with its reason.
  - Batch 103 (0a60ed8): the two fix files applied, ModelSugo6 0x2E6690 / 0x2E67E0
    MATCH; StgTexture 0x1FDAA0 MATCH (batch 98's merged-local spill slot); tu_00236970
    typed, 7 functions MATCH, 4 parked (96.9 / 92.3 / 91.6 / 70.1%). 25.643%, 1609
    functions.
  - Batch 104 (968aefb): `staging/tu_00302200.c`, the front 0x302200–0x304880: 43 new
    functions match (0x2140 bytes), 0x3037D0 parked 98.2%; unit start confirmed.
  - Checkpoint after batch 104 + stop (2026-12-06): own `tools/verify.sh` PASS at
    25.643%; queue refilled (105–110); playbook (unit-merge decision pattern, what a
    batch's budget is, deferred list entries go first, cost of this sitting); full
    handoff.

  - Batch 105 (b1685e4, 528143c, b9b28b0): staging front merged into tu_00302200 (43
    functions), the unit's back (18 functions), ScenePreBattle 0x2CDBF0 MATCH;
    `vcallms` needed nothing new (`vu0Micro00` / `vu0Micro70` exist);
    `tools/case_stores.py` fixed (join blocks). 26.438%, 1671 functions.
  - Batch 106 (f82c47b): `staging/tu_00305AE0.c` from scratch, 16 of 17 MATCH, 0x306150
    parked 94.3%; boundary: the unit is part of a file 0x300360–0x30B0B0.
  - Batch 107 (faaf5be, 84d87cb, 7b94489, 323427a): 24 file-map units merged into the C
    unit tu_00300360 (0x300360–0x30B0B0, 201 functions, sha1 OK at the first build);
    tu_00305AE0's 16 functions promoted into it; tu_00236970 +19 functions (0x2384D0
    parked 97.1%). 26.989%, 1707 functions, 69 C units.
  - Batch 108 (f33d2e8): study, the 4 × 4 matrix template copy solved (member-by-member
    union copy + MWCC's 16-alignment rule); ScenePreBattle 0x2D48F0 MATCH as a fix file.
  - Checkpoint after batch 108 (2026-12-07): own `tools/verify.sh` PASS at 26.989%;
    queue refilled (109–114).

  - Batch 109 (4e8251b, 985b68e): ScenePreBattle 0x2D48F0 (fix file), 0x2D3850 (0x10A0)
    and Field 0x18DE30 MATCH; tu_00236970 0x2391A0 parked 97.1%; guide: matrix forms.
    27.295%, 1710 functions.
  - Batch 110 (f2f340b): `staging/tu_00300360.c` group A 0x3077F0–0x309350, 48 of 48
    MATCH.
  - Batch 111 (79ca0a6, 1673950): group A promoted (48 functions); SceneCharaSel
    0x2AC6E0 parked 68.5%, tu_00236970 0x238A50 parked 86.5%. 27.611%, 1758 functions.
  - Batch 112 (c628182): `staging/tu_001DB650.c` from scratch, 29 of 31 MATCH, 0x1DBC10
    parked 97.4%, 0x1DD0D0 parked 82.9%; the unit stands on its own.
  - Checkpoint after batch 112 + stop (2026-12-07): own `tools/verify.sh` PASS at
    27.611%; queue refilled (113–118); playbook (the three boundary signs, groups of a
    merged unit, cost of this sitting); full handoff.

  - Batch 113 (6521f12, d6bd92d, fc53b2e): tu_001DB650 promoted as a new unit (29
    functions), its shared declarations moved to types.h / `include/tu_001DB650.h`;
    tu_00236970 0x239920 MATCH; StatePostBattle 0x22DAF0 parked 74.4%. 27.995%, 1788
    functions, 70 C units.
  - Batch 114 (e5de42e): `staging/tu_00300360.c` group B 0x309350–0x30B0B0, 39 of 42
    MATCH, parked 0x309C20 / 0x30A990 / 0x30AFA0 (99.0 / 98.6 / 97.0%).
  - Batch 115 (aed1a0c, 1e462eb, ba6c235): group B promoted (39 functions; effect.h
    prototype fixed); tu_00236970 0x237EE0 / 0x237A90 MATCH, 0x238A50 91.4%, 0x2374F0
    96.9%. 28.390%, 1829 functions.
  - Batch 116 (19e4535): `staging/tu_001D5740.c` from scratch, 17 of 20 MATCH, 0x1D5740
    parked 95.7%, 0x1D5B10 parked 77.8%, 0x1D5B60 not tried.
  - Checkpoint after batch 116 + stop (2026-12-07): own `tools/verify.sh` PASS at
    28.390%; queue refilled (117–122); full handoff.

  - Batch 117 (dd39d5d): tu_001D5740 promoted as a new unit (17 of 20 functions;
    `include/tu_001D5740.h`, `struct Atk` in types.h); tu_002BBF00 0x2C04C0 parked
    98.9% after 12 runs; 0x30AFA0 still 97.0%. 28.636%, 1846 functions, 71 C units.
  - Batch 118 (7cf6de6): `staging/tu_00300360.c`, the unit's front 0x3003E0–0x301FC0
    (a small rigid-body library), 22 of 23 MATCH, 0x301530 parked 92.0%.
  - Batch 119 (738959f): the front merged (22 functions, no code change);
    `func_00191510` one declaration in types.h; tu_001D5740 0x1D5B60 (0x1500) MATCH in
    5 template runs (`func_00169350` takes `u8`). 29.175%, 1869 functions.
  - Batch 120 (87a2455): study of swapped register pairs — the rule (a value over the
    degree limit is deferred and coloured first), tu_001DB650 0x1DD0D0 MATCH as a fix
    file, scan of 16 register-only parked functions.
  - Checkpoint after batch 120 (2026-12-07): own `tools/verify.sh` PASS at 29.175%;
    queue refilled (121–128) from the open units that are still almost all asm.

  - Batch 121 (103c040): fix file applied (tu_001DB650 0x1DD0D0 MATCH); tu_002488C0
    promoted as a new unit (20 of 20); tu_002BBF00's 13 small functions MATCH directly
    in the build. 29.745%, 1903 functions, 72 C units.
  - Batch 122 (cf823ca): `staging/tu_002488C0.c` from scratch, 20 of 20 MATCH (spill
    homes and slots in declaration order).
  - Batch 123 (30e7f62): tu_001F6F20's group merged (39 functions; `.rodata`
    0x37B480–0x37B7B0 with `INCLUDE_RODATA`), its three large functions MATCH in 3–5
    runs each (43 of 45); tu_001DDC50 11 of 11. 30.407%, 1955 functions.
  - Batch 124 (b3cfc9c): `staging/tu_001F6F20.c`, 39 of the unit's 44 untried functions
    MATCH, 0x1F6F20 parked 99.0%, 0x1F8580 parked 95.2%.
  - Batch 126 (3fe6034, reported during the checkpoint): `staging/tu_0020ABD0.c`, group
    A, 40 of 44 MATCH, four parked (78.3–94.2%).
  - Checkpoint after batch 124 (2026-12-07): own `tools/verify.sh` PASS at 30.407%;
    queue refilled (129–132).

  - Batch 125 (287d70d): tu_0020ABD0's group A merged (40 functions) and seven of its
    larger functions MATCH (49 of 57); tu_0023C8C0's 12 small functions MATCH (13 of
    23). 31.221%, 2014 functions.
  - Batch 126 (3fe6034): `staging/tu_0020ABD0.c`, group A, 40 of 44 MATCH, four parked.
  - Batch 127 (2293be8; cut off by the usage limit once and resumed): the 13 file-map
    rows 0x258A10–0x25CDA0 merged into the unit tu_00258A10, batch 128's 45 functions
    promoted; tu_00161620's 14 small and four larger functions MATCH (19 of 22).
    32.039%, 2077 functions, 73 C units.
  - Batch 128 (2dd4b84): the rows around tu_0025A2A0 are one source file (88
    functions); `staging/tu_00258A10.c` group 1, 45 of 45 MATCH.
  - Batch 130 (f8d96c5, reported before the checkpoint): `staging/tu_001E2F60.c`, group
    A, 41 of 47 MATCH, six parked; the file runs to 0x1EA370 (decision in item 129).
  - Checkpoint after batch 128 (2026-12-08): own `tools/verify.sh` PASS at 32.039%;
    queue refilled (133–136).

  - Batch 129 (14fb345, 17ead2b): tu_001E2F60 widened to 0x1EA370 and its group A
    merged (41 functions, 42 of 73); tu_002BBF00's 0x2BCC40 / 0x2BDFE0 / 0x2C1570 /
    0x2BDA50 MATCH (a `.rodata` table declared `const`). 32.593%, 2122 functions.
  - Batch 131 (c886ba9, b368ff2): tu_00258A10's group 2 merged (88 of 88; new
    `include/tu_00258A10.h`); tu_00196E60 33 of 33; tu_002BBF00 0x2BD0F0 / 0x2BFA60
    MATCH with one optimizer pragma each (20 of 24). 33.228%, 2196 functions.
  - Batch 132 (ee6ecf1): `staging/tu_00258A10.c` group 2, 43 of 43 MATCH.
  - Batch 134 (8a51006; cut off by the usage limit once and resumed):
    `staging/tu_00197AB0.c` from scratch, 39 of 43 MATCH, four parked; its own file.
  - Batch 136 (6e41f3f): `staging/tu_00147B30.c` group A, 51 of 53 MATCH, two parked.
  - Checkpoint after batch 132 (2026-12-08): own `tools/verify.sh` PASS at 33.228%;
    queue written ahead for the next sitting (137–142).

  - Batch 133 (080a78b, abedc34): tu_00197AB0 promoted as a new unit (39 of 43, four
    parked; `include/tu_00197AB0.h`); tu_001E2F60's tail 3 of 3 and five of group B
    MATCH (50 of 73), three parked. 33.818%, 2243 functions, 74 C units.
  - Batch 135 (787e090, ae2f543, 84bc570): tu_00147B30's group A merged (51 functions,
    53 of 65); `func_0014D930` one declaration in model.h; tu_0020ABD0 0x20BBB0 /
    0x20F2E0 / 0x20AC50 MATCH (52 of 57); tu_00161620
    0x162DC0 / 0x1623E0 MATCH (21 of 22). 34.367%, 2299 functions.
  - Checkpoint after batch 136 + stop (2026-12-08): own `tools/verify.sh` PASS at
    34.367%; queue brought up to date (137–142); playbook; full handoff. The sitting:
    28.390% → 34.367% (+470 functions, 70 → 74 C units) in 20 batches.

  - Batch 137 (8aa21e7, c616696): tu_00147B30's group B 5 of 6 MATCH (58 of 65),
    tu_0023C8C0 0x23F910 / 0x23DDD0 / 0x23E200 / 0x23EB00 MATCH (17 of 23). 34.727%,
    2308 functions.
  - Batch 138 (20369fe): study — optimizer pragmas and `const` tables over the 122
    parked files: 6 MATCH fix files, 11 improved.
  - Batch 140 (ae9c6d5): `staging/tu_0027C110.c` group A, 71 of 71 MATCH.
  - Batch 139 (a113dc8, 313a925, f523f52): the 6 fix files applied; tu_0027C110's
    group A merged and 8 more of its functions MATCH (80 of 97, all under 0x400 done
    but one parked); `tools/pragma_variants.py`. 35.311%, 2393 functions.
  - Checkpoint after batch 140 (2026-12-08): own `tools/verify.sh` PASS at 35.311%;
    queue rewritten (141–144; the sitting stops after 144).

  - Batch 141 (20151c1): tu_0023C8C0 0x23F3F0 and nine functions of tu_001E2F60 MATCH
    (59 of 73; the guard / end two-spelling loop); stage-table and StateShop
    declarations into types.h, new `include/tu_002BBF00.h`. 35.629%, 2403 functions.
  - Batch 142 (6c4ed22): `staging/tu_00332E20.c`, 38 new functions MATCH, three parked.
  - Batch 144 (66589b4, 886d07f): `staging/tu_001DEA00.c` from scratch, 77 of 80
    MATCH, one parked.
  - Batch 143 (a32960d, 5f8e7e0, 9d7b543, dbdae3e): tu_00332E20's group merged and
    tu_001DEA00 promoted as a new unit; four prototype conflicts settled as shared
    declarations; seven more functions MATCH (tu_001DEA00 79 of 80, tu_00332E20 49 of
    56); found: tu_00332E20 starts at 0x332310 (not applied). 37.023%, 2525
    functions, 75 C units.
  - Checkpoint after batch 144 + stop (2026-12-09): own `tools/verify.sh` PASS at
    37.023%; queue written for the next sitting (145–150); playbook; full handoff.
    The sitting: 34.367% → 37.023% (+226 functions, 74 → 75 C units) in 8 batches.

  - Batch 145 (real build): tu_00332E20 widened to start at 0x332310 (sha1 OK at the
    merge build), 8 small front functions and the templates 0x335FE0 / 0x332500 MATCH
    (59 of 65 C); parked 0x1E73A0 96.6%, 0x280960 95.3%, 0x280520 95.5%; the
    `T_2081B0_U16` guard in types.h. 37.233%, 2535 functions.
  - Batch 146 (harness): tu_0024EDC0 from scratch, 54 of 56 MATCH; boundary corrected
    to 0x24E980–0x250FD0.
  - Batch 147 (real build): tu_0024EDC0 promoted (54 of 56 C, `include/tu_0024EDC0.h`);
    tu_0027C110 0x280FB0 and 0x27F780 MATCH, 0x285670 76.9 → 89.0%, 0x284FB0 parked
    88.6%. 37.757%, 2591 functions, 76 C units.
  - Batch 148 (harness): tu_001A1EB0 from scratch, 42 of 64 MATCH, 7 parked (0x1A6E30
    needs a `Flags4E18F0` change), ten of 0x200–0x400 not reached.
  - Batch 150 (harness, ran beside 147): tu_002413E0 from scratch, 41 of 41 MATCH.
  - Checkpoint after batch 148 (2026-12-09): own `tools/verify.sh` PASS at 37.757%;
    items 151 / 152 written; 149 also promotes tu_002413E0.

  - Batch 149 (real build): tu_001A1EB0 and tu_002413E0 promoted (42 + 41 functions);
    types.h `Flags4E18F0` names every field, 0x1A6E30 and 0x1A6900 MATCH; tu_0023C8C0
    gets its `.rodata` range 0x37C530–0x37C5F8, 0x240230 parked 82.2%. 38.552%, 2676
    functions, 78 C units.
  - Batch 151 (harness): tu_001F2180 from scratch, 47 of 49 MATCH (incl. the large
    0x1F2780); boundary: the row as it stands.
  - Batch 152 (real build): tu_001F2180 promoted (`include/tu_001F2180.h`);
    tu_001A1EB0 0x1A60E0, 0x1A3C40, 0x1A4460 MATCH, 0x1A4AD0 parked 62.6%; the
    size-byte lead gave nothing on 0x280960 / 0x285670. 39.320%, 2726 functions,
    79 C units.
  - Checkpoint after batch 152 + stop (2026-12-09): own `tools/verify.sh` PASS at
    39.320%; queue written for the next sitting (153–158); playbook; full handoff.
    The sitting: 37.023% → 39.320% (+201 functions, 75 → 79 C units) in 8 batches.
  - Batch 153 (real build): tu_001A1EB0 0x1A32C0 and 0x1A2830 MATCH; 0x1A7580 parked
    96.1%, 0x1A2C50 92.2%; 0x1A6FD0 / 0x1A72A0 raised to 92.9% / 95.1%. 39.414%.
  - Batch 154 (harness): tu_002E9440 from scratch, 39 of 41. Batch 156 (harness):
    tu_00212E40 from scratch, 39 of 40 (with func_002166E0 of the row after it).
  - Batch 155 (real build): tu_002E9440 (41 of 41) and tu_00212E40 (40 of 40, the row
    tu_002166E0 joined) promoted; header include/tu_002E9440.h; six parked functions
    and 0x2406E0 MATCH. 40.739%, 2813 functions.
  - Batch 158 (harness): tu_002F5C40 21 of 21 and tu_00240CE0 8 of 8 from scratch.
  - Batch 157 (real build): tu_002F5C40, tu_00240CE0 promoted; tu_00241190 and
    tu_00243DB0 as small units (2 + 2); func_0023C9A0 MATCH (a twin of StatePreBattle's
    func_0022FB10); 0x1A1F20 parked 30.3%. 41.289%, 2847 functions, 85 C units.
  - Checkpoint after batch 158 (2026-12-09): own `tools/verify.sh` PASS at 41.289%
    (a round of 6 batches, as the user asked for this sitting: +1.969%, +121
    functions, 79 → 85 C units).
  - Batch 159 (harness): tu_00211C00 8 of 8, tu_002EC250 14 of 16 from scratch.
    Batch 160 (harness): tu_002F3C20 17 of 21, tu_002F75C0 9 of 21. Batch 162
    (harness): tu_00245B90 23 of 25.
  - Batch 161 (real build): tu_00211C00 and tu_002EC250 promoted, header
    include/tu_00212E40.h; func_0023D6A0 MATCH; tu_001A1EB0's loop-remainder shape
    solved up to one register swap (three parked at 97.8–98.4%). 41.609%.
  - Batch 163 (real build): tu_002F3C20 and tu_002F75C0 promoted, 11 more of
    tu_002F75C0 MATCH (20 of 21); HorseModel.c's tail joined (4 of 4), `.bss` split at
    0x5E0B80; include/tu_002F3C20.h. 42.263%, 2911 functions.
  - Batch 164 (real build): tu_00245B90 promoted (24 of 25; func_00247240 MATCH);
    func_002F5690 MATCH; func_002F4000 22.8% → 90.0%. 42.777%, 2936 functions, 90 C
    units.
  - Checkpoint after batch 164 + stop (2026-12-09): own `tools/verify.sh` PASS at
    42.777%; queue written for the next sitting (165–170); playbook; full handoff.
    The sitting: 39.320% → 42.777% (+210 functions, 79 → 90 C units) in 12 batches.
  - Batch 165 (real build): tu_002F3C20 21 of 21 (0x2F3C20 / 0x2F4000 through a
    two-definition local, 0x2F4DD0 with them; `.rodata` 0x38F8E0–0x38F900),
    tu_002F75C0 21 of 21 (0x2F8690), tu_002EC250's 0x2EC2D0; 0x2EC600 parked 88.8%;
    tu_001A1EB0's remainder class studied, open; 12 parked header scores rewritten.
    42.927%, 2941 functions.
  - Batch 166 (harness): tu_00250FD0 17 of 30 from scratch. Batch 168 (harness):
    tu_00204B00 29 of 34. Batch 170 (harness): tu_002F9D10 24 of 24 small.
  - Batch 167 (real build): tu_00250FD0 and tu_00204B00 promoted (22 of 30, 32 of
    34; +8 new matches, the icon class among them); headers tu_00250FD0.h /
    tu_00204B00.h, vu0MulMatrix3 / vu0MinVector; a switch with its cases in the wrong
    order found by the sha1 gate, `mwcc_try.py --data` now compares jump-table words.
    43.818%, 2995 functions, 92 C units.
  - Batch 169 (real build): tu_002F9D10 promoted, 29 of 31 (five large functions
    MATCH); header tu_002F9D10.h, CfgOpt / PadW in StateConfig.h; file map: `.rodata`
    row split at 0x38FA30, `.sdata` row ends at 0x39C288; `mwcc_try.py` warns about
    calls without a prototype. 44.714%, 3024 functions, 93 C units.
  - Checkpoint after batch 170 (2026-12-10): own `tools/verify.sh` PASS at 44.714%
    (round 1 of this sitting, 6 batches: +1.937%, +88 functions, 90 → 93 C units);
    round 2's harness batches 172 / 174 / 176 were already done by then (four staging
    files wait for 171 / 173 / 175).
  - Batch 172 (harness): tu_002ED2E0 24 of 30 from scratch. Batch 174 (harness):
    tu_00343F40 23 of 24 and tu_00342260 11 of 15. Batch 176 (harness): tu_0025CDA0
    14 of 23.
  - Batch 171 (real build): tu_002ED2E0 promoted (26 of 30), header tu_002ED2E0.h;
    tu_00250FD0's three large functions MATCH (25 of 30); 0x205150 parked 96.2%,
    0x2FF940 parked 83.1%. 45.656%, 3053 functions, 94 C units.
  - Batch 173 (real build): tu_00343F40 (24 of 24, its `.data` row and three jump
    tables from C) and tu_00342260 (14 of 15) promoted; tu_002ED2E0 28 of 30;
    `tools/rodata_range.py` stops when `asm/` is being rewritten. 46.517%, 3093
    functions, 96 C units.
  - Batch 175 (real build; cut off by the usage limit once, resumed): tu_0025CDA0
    promoted, 17 of 23 (0x25E710 / 0x25E8B0 through a static callee, 0x25D680); its
    `.bss` row ends at 0x5BE0E0. 46.792%, 3110 functions, 97 C units.
  - Checkpoint after batch 176 + stop (2026-12-10): own `tools/verify.sh` PASS at
    46.792%; queue written for the next sitting (177–182); playbook; full handoff.
    The sitting: 42.777% → 46.792% (+174 functions, 90 → 97 C units) in 12 batches —
    the largest gain of a sitting so far.
  - Batch 177 (real build; cut by a power loss once, resumed): 630 same-unit callees
    made `static` in 51 units (`tools/static_scan.py`, `tools/make_static.py`);
    0x250690 (by linkage alone), 0x25E070 and 0x1E4C10 MATCH; tu_0025CDA0 gets its
    `.rodata` range. 46.932%, 3113 functions, 97 C units.
  - Batch 178 (harness): tu_00346AD0 10 of 13 and tu_00348540 9 of 11 from scratch.
    Batch 180 (harness): tu_0033BE60 17 of 23. Batch 182 (harness; power loss,
    resumed): tu_002081B0 11 of 11, tu_002ECBE0 6 of 6, tu_001F5F00 10 of 11. Batch
    183 (harness; power loss, resumed): tu_001AABA0 26 of 26 (runs to 0x1AD1A0),
    tu_0033F1B0 14 of 14 (starts at 0x33F050), tu_00167600 17 of 30.
  - Batch 179 (real build): tu_00346AD0 (12 of 13) and tu_00348540 (10 of 11)
    promoted with two of their large VU0 functions; the static scan fixed (a name in
    a comment counted as a use) — 299 more callees static in 49 units, 0x1DF190 MATCH
    by linkage alone; 0x161920, 0x148F30, 0x1E9420 MATCH. 47.547%, 3138 functions,
    99 C units.
  - Checkpoint after batch 179 (2026-12-12): own `tools/verify.sh` PASS at 47.547%;
    six of the sitting's eight batches reported; seven staging files wait for items
    181 / 184.
  - Batch 181 (real build): tu_0033BE60 (19 of 23, its `.bss` rows corrected first,
    its `.data` row from C), tu_002081B0 (11 of 11) and tu_002ECBE0 (6 of 6)
    promoted; headers tu_002081B0.h / tu_002ECBE0.h. 48.073%, 3174 functions, 102 C
    units.
  - Batch 184 (real build): tu_001AABA0 (26 of 26, to 0x1AD1A0), tu_0033F050 (14 of
    14, from 0x33F050), tu_001F5F00 (10 of 11) and tu_00167600 (17 of 30) promoted;
    StateShop 0x2DEA60 99.8%, 0x1E8BE0 93.9% (parked). 49.133%, 3241 functions, 106
    C units.
  - Checkpoint after batch 184 + stop (2026-12-12): own `tools/verify.sh` PASS at
    49.133%; queue written for the next sitting (185–191); playbook; full handoff.
    The sitting: 46.792% → 49.133% (+131 functions, 97 → 106 C units) in 8 batches.

  - Batch 185 (real build): tu_00167600 17 → 27 of 30 (its three parked and seven
    smaller VU0 / FPU / recursive functions); boundary of tu_00167600 looked at (rows
    unchanged); linkage sweep of the 26 unswept units — 293 functions static;
    StateShop 0x2DEA60 matched. 49.468%, 3252 functions, 106 C units.
  - Batch 186 (harness): from scratch — the four hit-system rows 0x341060–0x342260
    as one file (9 of 9), tu_0033BAB0 (5 of 5), tu_003498E0 (1 of 3, two parked at
    97.4% / 98.3%); boundary answers.
  - Batch 187 (real build): tu_00341060 (rows joined), tu_0033BAB0 and tu_003498E0
    promoted; tu_00167600 0x169C30 matched, 0x168AD0 parked 84.8%. 49.818%, 3268
    functions, 109 C units.
  - Checkpoint after batch 187 (2026-12-13): own `tools/verify.sh` PASS at 49.818%.
  - Batch 188 (harness): tu_002C2160 from scratch — 35 of the 40 functions under
    0x400, 4 parked.
  - Batch 189 (real build): tu_002C2160 promoted (35 C, 19 callees static,
    `include/tu_002C2160.h`), nine of its large functions matched (44 of 59 C),
    0x2C7B50 parked 97.3%; `tools/make_static.py` ignores header comments. 50.661%,
    3312 functions, 110 C units.
  - Batch 190 (harness): tu_00329680 (the board game's special-square events) from
    scratch — 16 of the 21 functions under 0x400, 5 parked at 95.7–96.8%; `.rodata`
    split at 0x398EA0.
  - Batch 192 (harness): tu_001B5390 (31 functions) and tu_001A9210 (4 of 6) from
    scratch; tu_001B5390's `.bss` is 0x4E3090–0x4E5BE0.
  - Batch 191 (real build): tu_00329680 (16 C), tu_001B5390 (31 C) and tu_001A9210
    (4 C) promoted with their file-map row changes; func_0032F7F0 and func_001B5E40
    matched; 0x32B210 / 0x32ED80 (97.0%) and 0x330620 (96.7%) parked. 51.727%, 3365
    functions, 113 C units.
  - Checkpoint after batch 192 + stop (2026-12-13): own `tools/verify.sh` PASS at
    51.727%; queue written for the next sitting (193–198, 200); playbook; full handoff.
    The sitting: 49.133% → 51.727% (+124 functions, 106 → 113 C units) in 8 batches.

  - Batch 193 (real build): six large functions matched — tu_002C2160 0x2C2160 (its
    `.rodata` range grew to 0x38E860), 0x2CC9B0, 0x2C9DE0, 0x2CAFD0 and tu_001B5390
    0x1BAF20, 0x1BB4A0; 0x2C7350 (99.0%) and 0x1B70C0 (92.5%) parked. 52.263%, 3371
    functions, 113 C units.
  - Batch 194 (harness): tu_00315390 from scratch — 24 of 33 (all 22 under 0x400
    plus two large), nothing parked.
  - Batch 196 (harness): tu_00327170 (11 of 17), tu_0016B1C0 (7 of 7) and
    tu_001652F0 (5 of 10) from scratch; four parked.
  - Batch 198 (harness): tu_001BF8E0 from scratch — 15 of 20, two parked (95.4% /
    93.1%); the `.bss` row 0x4E5BE0–0x4FC4B4 is this unit's.
  - Checkpoint when 193 / 194 / 196 / 198 had reported (2026-12-13): own
    `tools/verify.sh` PASS at 52.263%.
  - Batch 200 (harness, study): the load-order class of tu_00329680 solved — six
    fix files, two rules (k in a named local with the board size as the cell
    inline's argument; a load kept below a store is read through the stored-to
    block).
  - Batch 195 (real build): tu_00327170, tu_0016B1C0 and tu_001652F0 promoted (+23);
    0x165DC0, 0x165450, 0x327840, 0x328850 matched; 0x327EA0 (98.4%) and 0x3271F0
    (90.2%) parked; cut off by a power loss after its fourth commit and closed after
    the resume. 52.764%, 3398 functions, 116 C units.
  - Batch 197 (real build): tu_00315390 (24 C) and tu_001BF8E0 (15 C) promoted;
    0x319220 and 0x319710 matched; 0x31AA60 parked 97.6%. 53.700%, 3439 functions,
    118 C units.
  - Batch 199 (real build): study 200's six fix files applied; tu_001A9210 complete
    (0x1A9210, 0x1A9DE0); tu_00329680 0x32A530, 0x32AD30, 0x32E8C0, 0x32F1C0 and
    tu_00315390 0x315AF0, 0x317500 matched; 0x315430 parked 80.9%. 54.550%, 3453
    functions, 118 C units.
  - Checkpoint after batch 200 + stop (2026-12-13): own `tools/verify.sh` PASS at
    54.550%; queue written for the next sitting (201–208, spare 210); playbook; full
    handoff. The sitting: 51.727% → 54.550% (+88 functions, 113 → 118 C units) in 8
    batches.

  - Batch 201 (real build, 2026-12-13): tu_001BF8E0 0x1C1F90, 0x1C0930 (its jump
    table from C), tu_00329680 0x330AD0, 0x32C910, 0x32D360 matched; 0x167AD0 parked
    71.3%, 0x1C2770 99.1%, 0x2C69E0 98.7%. 55.120%, 3458 functions.
  - Batch 202 (harness): staging/tu_00314CC0.c 8 of 8 and staging/tu_00313FD0.c 10 of
    10; boundary — the four rows 0x313FD0–0x31D9C0 are one file, probably from
    tu_0030BFF0; fix file func_003183B0, func_0031A050 at 81.0%.
  - Batch 204 (harness): staging/tu_001FEBA0.c 9 of 16 (two parked).
  - Batch 206 (harness): staging/tu_00260250.c 11 of 16 (one parked).
  - Batch 208 (study, reloads): four parked functions MATCH as fix files
    (0x3271F0, 0x1F8580, 0x1B6660, 0x332030) and func_001BB4A0's plain spelling;
    two rules for guide §6.
  - Batch 203 (real build): the four rows merged into the unit tu_00313FD0 (51
    functions), 18 staging functions promoted, 0x3183B0, 0x31A050, 0x31AA60
    matched. 55.603%, 3479 functions.
  - Batch 205 (real build): tu_001FEBA0 and tu_00260250 promoted; 0x1FEBA0,
    0x202440 matched; 0x267350 parked 80.2%, 0x202CA0 58.1%. 56.448%, 3501
    functions, 120 C units.
  - Batch 207 (real build): study 208's five fix files applied; 0x1BE520, 0x201470
    matched; 0x2CBBD0 parked 94.9%, 0x1B70C0 92.5% → 94.1%. 56.844%, 3507 functions.
  - Checkpoint after batch 207 + stop (2026-12-13): own `tools/verify.sh` PASS at
    56.844%; queue written for the next sitting (209–216); playbook; agent brief
    (perm sweeps first, two cheap checks); full handoff. The sitting: 54.550% →
    56.844% (+54 functions, 118 → 120 C units) in 8 batches.

  - Batch 209 (real build, 2026-12-13): tu_00260250 0x261DB0, tu_001B5390 0x1BA1F0,
    0x1B97C0, 0x1BDA90 matched; 0x32B650 parked 99.9%, 0x267350 80.2% → 87.6%; two
    cheap checks over 195 parked files: nothing; `tools/sized_check.py`. 57.239%,
    3511 functions.
  - Batch 210 (harness): staging/tu_001C3350.c 4 of 4, tu_0016B6D0.c 2 of 2,
    tu_0016B970.c 3 of 3; Bullet.c was already C (the item was wrong).
  - Batch 212 (harness): staging/tu_00310490.c 27 of 27 (the rows 0x310490–0x313FD0).
  - Batch 214 (harness): staging/tu_001AD1A0.c 9 of 10 (three rows as one file),
    staging/tu_00268030.c 4 of 5.
  - Batch 216 (study, one slot off): tu_002C2160 0x2C69E0, 0x2C7350 and the asm
    0x2C5FC0 MATCH as fix files; two forms for guide §6.
  - Batch 211 (real build): tu_001C3350 joined tu_001BF8E0 (+4), tu_0016B6D0 and
    tu_0016B970 promoted, 0x32B650 matched. 57.666%, 3521 functions, 122 C units.
  - Batch 213 (real build): the unit tu_00310490 (0x310490–0x31D9C0, 78 functions),
    27 staging functions promoted, `.rodata` 0x398410–0x3986B0 from C. 58.351%, 3548
    functions.
  - Batch 215 (real build): tu_001AD1A0 and tu_00268030 promoted; study 216's three
    fix files applied; tu_002C2160 0x2C5390, 0x2C8EA0 matched; 0x2CBBD0 94.9% →
    99.9%. 59.242%, 3566 functions, 124 C units.
  - Checkpoint after batch 215 + stop (2026-12-13): own `tools/verify.sh` PASS at
    59.242%; queue written for the next sitting (217–224); playbook; agent brief;
    full handoff. The sitting: 56.844% → 59.242% (+59 functions, 120 → 124 C
    units) in 8 batches.
  - Batch 217 (real build): `tools/untried.py`; the untried small functions of
    tu_0018C480 (9), tu_002179F0 (4), tu_0017BFE0 (13), tu_0016E9E0 (5 of 6),
    StgTexture (10) — 41 functions. 59.772%, 3607 functions.
  - Batch 218 (harness): `staging/tu_0030BFF0.c`, the rows 0x30BFF0–0x310490 as
    the front of tu_00310490's file, 31 of 31 (func_0030C330 with a pragma).
  - Batch 220 (harness): `staging/tu_0027B5C0.c` (with the row tu_0027C0C0, 20 of
    21) and `staging/tu_00278E50.c` (12 of 14).
  - Batch 222 (harness): `staging/tu_0034D1E0.c` from scratch, 21 of 25, none
    parked; its `.rodata` row ends at 0x39A270.
  - Batch 224 (study): `//%%perm` sweeps over register-only parked functions — four
    match as fix files (func_001B70C0, func_001F51C0, func_0034A040,
    func_00252270), eleven did not move.
  - Checkpoint 1 of the sitting of 2026-12-15: own `tools/verify.sh` PASS at
    59.772%; the four staging files pass their harness check; decisions written
    into items 219 / 221 / 223.

  - Batch 219 (real build): the rows 0x30BFF0–0x310490 joined tu_00310490's unit
    (now tu_0030BFF0, 107 of 109 C; 31 functions promoted without a code change);
    `include/tu_0030BFF0.h`; Field 0x18F590 / 0x18FF00 and effect 0x1D2430 /
    0x1D3350 matched; Field 0x18E700 (91.7%) and effect 0x1D1740 (96.6%) parked.
    60.678%, 3642 functions.
  - Batch 221 (real build): tu_0027B5C0 (with the row tu_0027C0C0, 20 of 21) and
    tu_00278E50 (12 of 14) promoted; 14 of sc_ctrl's 16 untried small functions
    and MotionManager 0x177750 matched; `tools/mwcc_try.py --timeout`. 61.198%,
    3689 functions, 126 C units.
  - Batch 223 (real build): tu_0034D1E0 promoted (21 of 25;
    `include/tu_0034D1E0.h`); study 224's four fix files applied; func_00349C10
    matched (tu_003498E0 complete); func_0034FF80 parked 98.0%, func_0034DEF0
    21.5%. 61.924%, 3715 functions, 127 C units.
  - Checkpoint after batch 223 + stop (2026-12-16): own `tools/verify.sh` PASS at
    61.924%; queue written for the next sitting (225–232); playbook; agent brief;
    full handoff. The sitting: 59.242% → 61.924% (+149 functions, 124 → 127 C
    units) in 8 batches.
  - Batch 225 (real build): nine functions of Field / effect / SceneTitle / sc_ctrl
    matched, tu_003498E0's last `.rodata` from C. 62.306%, 3724 functions, 127 C units.
  - Batch 226 (harness): tu_0026A1B0 from scratch, 12 of 23, 4 parked; found that
    tu_002691D0 is its head.
  - Batch 227 (real build): tu_002691D0 joined and promoted (12 of 25) with the six
    board-game units (36 of 41). 62.975%, 3772 functions, 134 C units.
  - Batch 228 (harness): the six rows 0x2889A0–0x28AFD0 from scratch, 36 of 41.
  - Batch 229 (real build): tu_00277F50, tu_003524F0, tu_00352680, tu_00352ED0 promoted
    (39 of 39), `include/tu_003524F0.h`; func_0027A620 (0xF30) matched from its
    StateShop.c twin, func_00278FD0 (0x1470) parked 99.4%. 63.622%, 3812 functions, 138 C
    units.
  - Batch 230 (harness): those four units from scratch, 39 of 39.
  - Batch 231 (real build): study 232's two fix files applied; sc_ctrl func_00182BE0 and
    func_00188EC0 matched, func_00183F40 (0x810) parked 70.2%. 63.796%, 3816
    functions, 138 C units.
  - Batch 232 (study): first definitions and loop forms over 19 parked functions — 2
    matches, one lead (func_00348540 97.8%).
  - Checkpoint after batch 231 + stop (2026-12-17): own `tools/verify.sh` PASS at 63.796%;
    queue written for the next sitting (233–240); the old backlog, the cost history and
    the old decisions moved into reference files / sections; full handoff. The sitting:
    61.924% → 63.796% (3715 → 3816 functions, 127 → 138 C units) in 8 batches.
  - Batch 233 (real build): tu_0034D1E0's `.rodata` from 0x399F50, func_0034D1E0 (0xD10)
    and sc_ctrl func_001851C0 (0x8C0) matched, func_00351000 parked 97.0%. 64.048%.
  - Batch 234 (harness): the engine's front from scratch, 51 of 51.
  - Batch 235 (real build): the `LABELS:` check in `mwcc_try.py`; batches 234 and 236
    promoted (nine units, 139 functions with the old tu_0020ABD0's), two PartsSugo6
    functions matched. 64.970%, 3902 functions, 146 C units.
  - Batch 236 (harness): the six rows 0x208760–0x20ABD0, 30 of 31.
  - Batch 237 (real build): batch 238's four units promoted, tu_0019D020 func_0019DA50
    (0x890) and PartsSugo6 func_00290F20 matched, three functions parked. 65.542%, 3938
    functions, 150 C units.
  - Batch 238 (harness): the five rows 0x19AD10–0x19E2E0, 34 of 38.
  - Batch 239 (real build): batch 240's six units promoted (36 functions), four PartsSugo6
    functions matched (0x295CA0, 0x291D20, 0x29A830, 0x299BF0). 66.316%, 3978 functions,
    156 C units.
  - Batch 240 (harness): the twelve rows 0x2B6E30–0x2B9890 (officer fight routines), 36
    of 36.
  - Checkpoint after batch 239 + stop (2026-12-17): own `tools/verify.sh` PASS at 66.316%;
    queue written for the next sitting (241–248); full handoff. The sitting: 63.796% →
    66.316% (3816 → 3978 functions, 138 → 156 C units) in 8 batches.
  - Batch 241 (real build): `include/tu_001A1EB0.h`; tu_0027C110 func_00286110, cmnparts
    func_001AF330 / func_001AEAF0 and PartsSugo6 func_002962F0 matched, three functions
    parked at 99.1–99.6%; `configure.py` gives a C-provided data name an asm function
    still reads an absolute entry (D_0039C140). 66.659%, 3982 functions, 156 C units.
  - Batch 242 (harness): the rows 0x24A2C0–0x24E980, 23 of 31 (five not attempted).
  - Batch 244 (harness): the allocator and the pad / multitap rows, 30 of 33.
  - Batch 246 (harness): the rows 0x31D9C0–0x31FC30, 25 of 29.
  - Batch 248 (harness): the rows 0x190780–0x191540 and 0x210220–0x211A80, 44 of 51.
  - Checkpoint after batch 248 + stop (2026-12-18): own `tools/verify.sh` PASS at 66.659%;
    the user asked to finish the round and wrap up, so the four harness batches' fourteen
    staging files (122 matched functions) wait for the promotions 243 / 245 / 247; queue
    written for the next sitting (243–256); full handoff. The sitting: 66.316% → 66.659%
    (3978 → 3982 functions, 156 C units) in 5 batches.
  - Batch 243 (real build): the six staging files of batches 242 and 244 promoted (53
    functions), MotionManager func_00178440 matched. 67.149%, 4036 functions, 162 C units.
  - Batch 250 (harness): the four rows 0x104290–0x106300 (one file), 57 of 57.
  - Batch 252 (harness): 0x106300–0x107928 and tu_0030B0B0, 46 of 46.
  - Batch 254 (harness): the four rows before StateShop.c, 18 of 20; the two rows batch
    242 left stay parked.
  - Batch 256 (harness): tu_00143B80, tu_0029D080, tu_0014FF00, 43 of 44.
  - Checkpoint after batch 243 (2026-12-18): own `tools/verify.sh` PASS at 67.149%.
  - Batch 245 (real build): batch 246's four staging files promoted (tu_0031FBB0 into
    saveload.c, tu_0031DDD0, tu_0031EF00, tu_0031D9C0 as the tail of tu_0030BFF0.c);
    func_0031F0A0, tu_002BBF00 func_002BEE40 and tu_0027C110 func_0027FCE0 matched; tool
    fixes (promote.py, static_scan.py, rodata_range.py). 67.653%, 4064 functions, 164 C
    units.
  - Batch 247 (real build): batch 248's four staging files promoted (tu_002105B0,
    func_00210220 into tu_0020A1F0.c, tu_00210B60, tu_00190780); func_002118E0,
    func_00211270 and func_0031F7A0 matched. 68.041%, 4111 functions, 167 C units.
  - Batch 249 (real build): the four staging files of batches 250 / 252 promoted
    (tu_00104290, tu_00106300, tu_00106C80, tu_0030B0B0: 103 of 103); `configure.py`'s
    `.data.chunk` fix; `include/tu_00104290.h`; a power cut during the header step, the
    agent was resumed and closed it. 68.848%, 4214 functions, 171 C units.
  - Checkpoint after batch 249 + stop (2026-12-18): own `tools/verify.sh` PASS at 68.848%;
    the seven staging files of batches 254 / 256 (61 matched functions) wait for item 251;
    queue written for the next sitting (251–264); full handoff. The sitting: 66.659% →
    68.848% (3982 → 4214 functions, 156 → 171 C units) in 8 batches.
  - Batch 251 (real build): the seven staging files of batches 254 / 256 promoted
    (tu_002DB8E0, tu_002DBD20, tu_002DC210, tu_002DC670, tu_00143B80, tu_0029D080,
    tu_0014FF00: 61 functions); the row tu_00211A80 joined to tu_00210B60.c; MotionManager
    func_00172790 and SceneTitle func_0029DE40 matched. 69.609%, 4277 functions, 178 C
    units.
  - Batch 258 (harness): the memory-card row and the message-window row, 37 of 38.
  - Batch 260 (harness): the small rows before sc_ctrl.c, 17 of 19 in six files.
  - Batch 262 (harness): tu_0015FFD0 and tu_00221B50, 23 of 23.
  - Batch 264 (harness): the rows 0x339C10–0x33BAB0 and tu_001D34B0's small functions, 19
    of 22; found the compile-check race of `tools/mwcc_try.py`.
  - Batch 266 (harness): eleven small rows 0x15FB70–0x16E9E0 / 0x18BC80–0x18C480, 36 of 36.
  - Batch 268 (harness): thirteen small rows 0x1961E0–0x1DEA00, 35 of 41.
  - Checkpoint after batch 251 (2026-12-19): own `tools/verify.sh` PASS at 69.609%; six
    harness batches had reported before the one real-build batch, so about thirty staging
    files wait; promotion items 259 / 261 added before 257, harness items 266–274 written.
  - Batch 253 (real build): the compile-check race of `tools/mwcc_try.py` fixed; the eight
    staging files of batches 258 / 260 promoted (tu_0023A040, tu_0023BAE0, tu_0017C2F0,
    tu_0017CEA0, tu_0017D360, tu_00180FF0, tu_00181470, tu_00181970). func_0023C070 keeps its 89.4% after the three lead runs. 70.176%, 4331
    functions, 186 C units.
  - Batch 270 (harness): fifteen small rows 0x1029F0–0x353EC0, 40 of 44; cut off by the
    usage limit and resumed.
  - Batch 272 (harness): the CD / GS / sound service row tu_00114ED0, 77 of 82 in one file.
  - Batch 274 (harness): the rows around it (0x1145F0, 0x118010–0x119208), 26 of 27.
  - Batch 276 (harness): the unit-pool row tu_0017DAE0 and the stream row tu_0017B170, 16
    of 18.
  - Checkpoint after batch 253 + stop (2026-12-19): own `tools/verify.sh` PASS at 70.176%;
    the user asked to let the round finish and wrap up; 46 staging files (272 matched
    functions) wait for the promotions 255–267; queue written for the next sitting; full
    handoff. The sitting: 68.848% → 70.176% (4214 → 4331 functions, 171 → 186 C
    units) in 2 real-build and 10 harness batches.
  - 2026-12-19, before the next round: the faster full check — `tools/verify.sh` runs the
    units in parallel through `tools/harness_all.py` and re-checks what that run calls BAD
    ("Decisions": "Faster full check"); 462 s → about 140 s, same result.
  - Batch 255 (real build): `tools/mwcc_try.py --data` prints a layout line per data
    section; the seven staging files of batches 262 / 264 promoted (tu_00221B50,
    tu_0015FFD0, tu_00339C10, tu_0033A180, tu_0033AAC0, tu_0033B5C0, tu_001D34B0); the row
    tu_00221AA0 joined to StgAmbient.c; func_002DCC40 matched. 70.978%, 4374 functions,
    193 C units.
  - Batch 278 (harness): the rows 0x34A6A0–0x34D1E0 in two files, 13 of 16.
  - Batch 280 (harness): rows of large functions (tu_0019E2E0 as four rows, tu_00337D30),
    5 of 10.
  - Batch 259 (real build): the six files of batch 266 and six of batch 268 promoted
    (tu_0015FB70, tu_0015FE20, tu_00164810, tu_0016BB80, tu_0016E910, tu_0018BC80,
    tu_001961E0, tu_00196C20, tu_00196D40, tu_001C5DE0, tu_001DD9B0, tu_001DE8B0);
    func_0027BC30 (by its callee's `u8` prototype) and func_00221AA0 matched;
    `tools/verify.sh` prints a `timing:` line. 71.424%, 4437 functions, 205 C units.
  - Checkpoint after batch 259 + stop (2026-12-19): own `tools/verify.sh` PASS at 71.424%
    in 134 s; the round was the test of the faster full check (a promotion 6.5–7 minutes
    against 12, no failed check); promotions go in groups from item 261 on; 31 staging
    files (187 matched functions) wait for items 261–269; full handoff. The round:
    70.176% → 71.424% (4331 → 4437 functions, 186 → 205 C units) in 2 real-build and 2
    harness batches.
  - After the round, on the user's word (2026-12-19): the process review
    (`docs/process_review.md`) and its tooling, no decomp — batch 286 (study: the Persona
    4 project's tools run on our compiler; func_00335220 matched as a fix file), 271
    (configure replaces only changed files, `tools/verify.sh --clean`,
    `tools/promote_group.py`), 273 (`tools/card.py`, `--brief`, `tools/wall.py`, the
    parked triage, `tools/next.py`), 277 (`tools/regwhatif.py`, many copies per compile),
    275 (guide core + `docs/guide/`, the symptom index, the brief); the worker agent
    type; queue items in parts. `tools/verify.sh --clean` PASS at 71.424%.
  - Batch 261 (2026-12-19, three parts): the six files of batch 268 promoted as one group
    (tu_001A1CA0, tu_001A7980, tu_001A7B50, tu_001A7EA0, tu_001A8A00, tu_001D5280) and
    func_00335220 / func_002C04C0 put in; the prototype sweep (`tools/proto_sweep.py`: 15
    callees take the definition's narrow type, no parked score moved); the three large
    functions func_001D5310, func_00196450 and func_001A7EA0 match (4–7 runs each).
    72.051%, 4452 functions, 211 C units.
  - Batch 288 (study, three parts): the register leads of `tools/regwhatif.py` — 21
    parked functions match as fix files (4 + 6 + 11), func_0034AB30 99.4%, func_00343800
    99.0%, func_001A1CA0 93.1%; nine unchanged.
  - Batch 263 (three parts): the thirteen files of batch 270 promoted as two groups
    (seven and six; tu_002AF810 6 of 7), study 288's first ten fix files put in,
    tu_00278E50's `.rodata` from 0x38C150; tu_00217F50 / tu_00353EC0 stay asm rows;
    func_002AF950 parked at 81.1%; `tools/static_scan.py` sees raw-word tables. 72.943%,
    4502 functions, 224 C units.
  - Batch 279 (2026-12-20, one short session): study 288's last eleven fix files put in.
    73.229%, 4513 functions, 224 C units.
  - Batch 282 (two parts): the row tu_001B2E80 as a staging file (4 of 6 match,
    func_001B3410 parked at 98.7%, the giant func_001B3A90 asm; it is the head of
    Bullet.c); func_0024CA70 and func_0024C240 match as standalone files of their rows.
  - Checkpoint after batch 282 + stop (2026-12-20): `tools/verify.sh --clean` PASS at
    73.229% in 115 s; all 14 staging files pass; the round was the test of the process
    changes (about 18M token equivalents and 1 h 45 of agent time for +1.805 points,
    against 23M and 3 h for +1.248); full handoff. The round: 71.424% → 73.229% (4437 →
    4513 functions, 205 → 224 C units).
  - Batch 284 (2026-12-20, study, one session): two stores that may alias keep source
    order - func_00338910 and func_00339300 match (`staging/tu_00337D30.c` complete), and
    func_00288DB0 / func_00288F40 by the same rule (fix files).
  - Batch 265 (two parts): tu_00114ED0 promoted alone (77 of 82 functions,
    `include/tu_00114ED0.h`); the five files of batch 274 (tu_001145F0, tu_00118670,
    tu_00118010 as three rows, tu_001181C0, tu_00118310 with its `.data`) and study 284's
    two fix files; "linker-only" names in `config/symbol_addrs.txt`. 74.019%, 4618
    functions, 230 C units.
  - Batch 290 (study, four parts): the four near misses match (func_0034AB30,
    func_001B3410, func_00343800, func_001A1CA0); the GS-word form on five more: none;
    the pair func_0024BF70 / func_0024C7F0 matches and with it the rows tu_0024BF70 and
    tu_0024C7F0 in full; the static-callee lever: no candidate left (func_0018B130
    matches behind three parked callees).
  - Batch 267 (one session): tu_0017DAE0 (11 of 12) and tu_0017B170 (5 of 6) promoted as
    one group, study 290's two fix files put in (RelayCamera complete); func_002691D0
    parked at 94.8%. 74.409%, 4636 functions, 232 C units.
  - Checkpoint after batch 290 + stop (2026-12-20): `tools/verify.sh --clean` PASS at
    74.409% in 124 s; all six staging files and 222 parked files pass; the second
    round after the process changes (about 11M token equivalents and 1 h 10 of agent time
    for +1.180 points); full handoff. The round: 73.229% → 74.409% (4513 → 4636
    functions, 224 → 232 C units).
  - Batch 269 (2026-12-20, four parts): the files of batches 278 / 280 promoted
    (tu_0034A6A0 6 of 6, tu_0034B300 8 of 10 as two rows, tu_0019E2E0 3 of 8 as four
    rows, tu_00337D30 4 of 4); study 292's func_00283830 put in and 44 parked files given
    the studies' header lines; func_00156450 (tu_00151020, 0x6A0) matched from the asm in
    8 runs. 75.427%, 4659 functions, 236 C units.
  - Batch 292 (study, three parts): the register check over the 45 parked files of the
    classes "order" and "code" at 95% and more - 2 renumber, 11 order only, 26 graph
    differs; of 12 leads 5 match (func_00283830, func_001E39D0, func_0024E240,
    func_00182810, func_00331B60). Part D dropped.
  - Batch 281 (three parts): seven fix files put in (studies 292 and 294); the row
    tu_001B2E80 joined into `src/Bullet.c` (five functions); the rows tu_0024BF70 and
    tu_0024C7F0 as complete units (five functions). 76.042%, 4676 functions, 238 C units.
  - Batch 294 (study, four parts): the tu_002691D0 family matches (three functions: the
    record pointer taken from the symbol before the base pointer); func_001A4F70 /
    func_001A4E30 match (each tail word its own symbol), func_002191D0 98.8%; the
    index-first `addu` form on six: none; the sc_ctrl chain matches (four functions,
    three of them rewritten from the asm).
  - Batch 285 (one short session): study 294's six fix files and four improved parked
    versions put in. 76.115%, 4682 functions, 238 C units.
  - Checkpoint after batch 294 + stop (2026-12-20): `tools/verify.sh --clean` PASS at
    76.115% in 122 s; 213 parked files pass; nothing waits in `staging/`; the
    third round after the process changes (about 15.6M token equivalents and 2 h of agent
    time for +1.706 points); full handoff. The round: 74.409% → 76.115% (4636 → 4682
    functions, 232 → 238 C units).
  - Batch 283 (2026-12-20, three parts, tools): `tools/check_fixes.py [--apply]`,
    `tools/check_parked.sh --unit`, `tools/apply_variant.py` (no header copy, unknown
    options refused), `tools/mwcc_try.py --opdiff`, `tools/gen_variants.py` (unique
    names), `tools/regwhatif.py` (best-scoring version), `tools/promote_group.py --join`,
    `tools/static_scan.py` status ASM, `tools/staging_order.py`, `tools/tidy_comments.py`
    (18 stale parked blocks and 141 `(asm)` marks out of `src/`), `tools/wall.py` WAITS /
    STALE marks, three lines in the agent brief. Nothing in the build changed.
  - Batch 296 (study, three parts): nine named leads, six match - func_00298390,
    func_00354B20, func_0019D730, func_002191D0, func_002CBBD0, func_001EED10; func_001A50E0
    88.3%, func_0034CC10 97.6%, func_0023FD00 no gain.
  - Batch 257 (six parts): the nine fix files of studies 296 and 298 put in (Parts A, E);
    five small untried functions: MiniMap func_0021ABF0 (and its parked sibling
    func_0021A820), PartsSugo6 func_00299220 and func_002916A0, ModelSugo6 func_002E6990
    match, effect func_001D0F10 parked at 98.8%; the three tu_002691D0 prologue files: no
    gain; the header steps (three headers, 16 callers of tu_00104290). 77.218%, 4696
    functions.
  - Batch 298 (study, four parts): four fresh large functions from the asm, three match -
    func_0015DF70 (0xA60) and func_00156EB0 (0xD40) of tu_00151020, func_002F9D10 (0xEB0,
    at the first compile in its twin's form); func_0018B1B0 (sc_ctrl, 0x8E0) parked at
    92.8%.
  - Checkpoint after batch 298 + stop (2026-12-20): `tools/verify.sh --clean` PASS at
    77.218% in 118 s; 208 parked files pass; nothing waits in `staging/`; the
    fourth round after the process changes (about 25.4M token equivalents and 2 h 20 of
    agent time for +1.103 points); full handoff. The round: 76.115% → 77.218% (4682 →
    4696 functions, 238 C units).
  - Batch 287 (2026-12-20/21, five parts): fresh functions in the real build -
    func_001B1B30 (cmnparts, 0xAD0), func_002BC070 (0xA50, at the first compile) and
    func_002BE460 (0x960) of tu_002BBF00 match; func_0025F040 (tu_0025CDA0, 0xE70) parked
    at 99.7%; study 300's first two fix files put in (Part E).
  - Batch 300 (study, four parts): fresh functions - func_002ED2E0 (0xF70, at the first
    compile in its twin's form) and func_001B8CB0 (0xB10, in its unit sibling's form)
    match; func_0027C110 (66.8%) and func_0027EBA0 (93.5%) of tu_0027C110 parked with
    the original's instruction counts.
  - Batch 289 (four parts): four small tool steps (`tools/case_stores.py` through jump
    tables, `tools/mwcc_try.py --version`, a what-it-does comment from
    `tools/check_fixes.py --apply`, `tools/make_static.py --help`); func_00154380
    (0x1290) and func_0015AEF0 (0x1350) of tu_00151020 match from the asm; study 302's
    three fix files put in (Part D).
  - Batch 302 (study, five parts): func_0018B1B0 (sc_ctrl, was 92.8%), func_001D0F10
    (effect, 98.8%), func_0021CC70 (MiniMap, 96.8%) and func_00181470 (tu_00181470,
    89.6%) match; func_0025F040 99.7 → 99.8%; func_0034CC10 no gain; study 296's three
    rules on six other parked files: none.
  - Batch 291 (two short parts): func_00181470 put in, func_0025F040's improved file;
    the `(f32)` cast on five look-alike parked files: none. 78.689%, 4707 functions.
  - Checkpoint after batch 302 + stop (2026-12-21): `tools/verify.sh --clean` PASS at
    78.689% in 144 s; 207 parked files pass; nothing waits in `staging/`; the
    fifth round after the process changes (about 25.6M token equivalents and 2 h 30 of
    agent time for +1.471 points); full handoff. The round: 77.218% → 78.689% (4696 →
    4707 functions, 238 C units).
  - Batch 293 (five parts): `tools/card.py` names a function's models, `tools/case_stores.py
    --base`; func_0015EE50, func_00159A80, func_0015C640 (tu_00151020) matched from the
    asm; study 304's three fix files put in. 79.923%, 4713 functions.
  - Batch 304 (study, four parts): four fresh functions matched as fix files - func_001B75D0,
    func_001769A0, func_00178CC0, func_00265BD0 (15–18 turns each).
  - Batch 306 (study, three parts): the parked func_0025F040 (99.8%), func_0027EBA0
    (93.5%) and func_0027C110 (66.8%) matched as fix files.
  - Batch 295 (five parts, two of them continued once): func_0026F750, func_001D37B0,
    func_0019F230 matched from the asm; the parked sibling func_0026EBA0 written again
    (46.4% to MATCH in two runs); four fix files put in. 81.386%, 4721 functions.
  - Checkpoint after batch 306 + stop (2026-12-22): `tools/verify.sh --clean` PASS at
    81.386% in 136 s; 203 parked files pass; nothing waits in `staging/`; the sixth
    round after the process changes and the first with Opus 5.6 agents (about 15.4M token
    equivalents and 2 h 45 for +2.697 points); full handoff. The round: 78.689% → 81.386%
    (4707 → 4721 functions, 238 C units).
  - Batch 297 (six parts): func_001A0B20, func_0027DF30, func_0027CBB0, func_00262770
    matched from the asm; the parked func_0019E7D0 through the enum index (func_001A0580
    70.8% → 91.1%); study 308's four fix files put in. 82.876%, 4730 functions.
  - Batch 308 (study, four parts): four fresh functions matched as fix files -
    func_00173380, func_00174150, func_001718D0 (MotionManager), func_00299650 (PartsSugo6).
  - Batch 310 (study, four parts): the parked func_001D34B0 (95.1%) and func_0034CC10
    (97.6%, in two sessions) matched as fix files; the lists of parked functions with a
    newer idiom (five leads).
  - Batch 299 (four parts): three tool fixes (`check_fixes.py --apply` keeps a comment,
    `card.py` names a parked sibling, `regwhatif.py --passes`), study 310's two fix files
    put in; func_00287030, func_00281420, func_00264A70 matched from the asm. 83.357%,
    4735 functions.
  - Checkpoint after batch 310 + stop (2026-12-22): `tools/verify.sh --clean` PASS at
    83.357% in 139 s; 200 parked files pass; nothing waits in `staging/`; the seventh
    round after the process changes (about 8.6M token equivalents and 1 h 40 for +1.971
    points); full handoff. The round: 81.386% → 83.357% (4721 → 4735 functions, 238 C
    units).
  - Round of batches 301, 303, 312, 314 (2026-12-22): 32 functions, 83.357% → 86.647%.
    301: func_00281FD0 fresh, six parked functions of tu_0027C110 / tu_00260250 /
    tu_0019E2E0 through their leads. 312 (study): six fresh functions (five PartsSugo6,
    MotionManager func_00174ED0). 314 (study): eight of ten parked functions with a lead.
    303: three tool fixes, three fresh functions of tu_002691D0 (func_002696A0,
    func_0026B840, func_0026D1D0), `tools/order_sweep.py`, and the apply parts for
    studies 314 and 316 (SceneTitle four, cmnparts three, tu_001652F0 one). Checkpoint:
    `tools/verify.sh --clean` PASS at 86.647%.
  - Round of batches 305, 307, 316, 318 (2026-12-22): 20 functions in the round's own
    commits, 86.647% → 89.576%. 316 (study): six fresh functions (four SceneTitle,
    cmnparts func_001B04F0, tu_001652F0 func_00166280) and two parked cmnparts ones. 318
    (study): two fresh giants (SceneTitle func_002A1970, tu_001FEBA0 func_001FF360) and
    eight parked functions through their leads. 305: study 318's fix files, the two
    parked files and the two 12 kB giants of tu_002691D0. 307: four fresh functions
    (Bullet, ScenePreBattle, StgAmbient, tu_0020A1F0), study 318's last files,
    `tools/sweep_parked.py` (two more matches).
  - Checkpoint after batch 307 + stop (2026-12-22): `tools/verify.sh --clean` PASS at
    89.576%; 176 parked files pass; nothing waits in `staging/`; full handoff.
    The sitting: 83.357% → 89.576% (4735 → 4787 functions, 238 C units), about 19.3M
    token equivalents.
  - Items 309, 311, 320, 322 (2026-12-22): 35 functions, 89.576% → 93.330%: the large fresh
    ones (func_00149B00, 0x3C60, the largest left; func_0017DAE0, func_0031B3D0, func_001BBBA0,
    func_0022DAF0), the order sweep over the parked files, study 322's fix files.
  - Fast mode, first stage (2026-12-22): item 313 Part A put 93 functions in (93.330% →
    97.496%, 4822 → 4915) from studies 324–334, in 12 commits. One function of the six
    lanes stayed parked (func_002391A0, 97.1%).
  - Checkpoint after 313 Part A (2026-12-22): `tools/verify.sh --clean` PASS at 97.496%.
  - Fast mode, second stage (2026-12-22): item 313 Part B put the last 59 functions in (51 fix
    files, five whole units: tu_0028AFD0, tu_0024A750, tu_00217F50, tu_00353EC0, tu_0033A640)
    from studies 324–336. **100.000%, 4974 of 4974 functions, 243 C units.** Final check:
    `tools/verify.sh --clean` PASS. This chat: 89.576% → 100% (187 functions).








## Decisions by sitting (reference — search, do not re-decide)

The decisions up to batch 256, moved here from "Running / next" at the handoffs after
batches 231, 239, 248, 249 and 253. They hold unless a newer one in "Running / next" says otherwise.

- Decisions of the sitting of 2026-12-18, batches 243–256 (do not re-decide; item 251
  carries those that are still to be carried out, with their fallbacks): the four rows
  0x104290–0x106300 are one unit **tu_00104290** (`.bss` 0x43FC10–0x46FC20 stays extern,
  the file-map row carries the unit's name as its likely owner); **tu_00106300** is
  0x106300–0x106C80 with its `.rodata` / `.data` from C, **tu_00106C80** is
  0x106C80–0x107928 (three rows), **tu_0030B0B0** is its row; the packet records live in
  `include/tu_00104290.h`, `TexInfo` in `types.h` is the full TIM2 picture header, the
  packet functions func_00104B00 / func_00104E20 / func_00107000 are `u64` (callers keep
  `u64` locals); effect.c keeps its own `u64` view of func_001072F0; the units of batch
  254 are the file map's four rows (**tu_002DB8E0**, **tu_002DBD20**, **tu_002DC210**,
  **tu_002DC670**), none is StateShop.c's head; **tu_00143B80** and **tu_0029D080** are
  their rows (tu_0029D080 is battle code, not the board game); **tu_0014FF00** stays one
  row (the split at 0x150660 is not proven); the rows tu_0024BF70 / tu_0024C7F0 stay asm
  rows without a staging file; tu_00211A80 is a join candidate for tu_00210B60 (tested in
  item 251, the sha1 gate decides); `configure.py`'s `.data.chunk` section and the
  dropped empty `.data` entries of asm text units are accepted (`docs/build.md`, fixups
  item 4); the earlier decisions of this chat (batches 241–248) are in "Decisions by
  sitting".
- Decisions of the sitting of 2026-12-17 / 18, batches 241–248 (do not re-decide; all
  carried out in batches 243 / 245 / 247): the pad rows are two
  units, **tu_00102A50** and **tu_00103060**, main stays its own row, the pad unit's `.bss`
  row ends at 0x43FC10; the rows 0x24A2C0–0x24E980 become **tu_0024A2C0**, **tu_0024D360**
  (with the row tu_0024D480), **tu_0024DAA0** and **tu_0024DFE0** (with tu_0024E5C0), the
  rows tu_0024A750 / tu_0024BF70 / tu_0024C7F0 stay rows (one file per row when written);
  tu_0031FBB0 joins **saveload** (0x31FBB0–0x323850), the four rows 0x31DDD0–0x31EF00 are
  one unit **tu_0031DDD0**, tu_0031EF00 is its row, tu_0031D9C0 is the tail of
  **tu_0030BFF0** (0x30BFF0–0x31DD00); BriefingCmnParts (0x31DD00–0x31DDD0) is a C unit
  since batch 2; the row tu_00210220 is split at 0x2105B0: func_00210220 joins
  **tu_0020A1F0** (0x20A1F0–0x2105B0), **tu_002105B0** is 0x2105B0–0x210B60, **tu_00210B60**
  is 0x210B60–0x211A80 with empty data columns, tu_00211A80 stays a row; the four rows
  0x190780–0x191540 are one unit **tu_00190780** (the merge into Field.c is a backlog
  candidate, not done); `include/tu_001A1EB0.h` holds the stat functions' one declaration
  (`int (int ch)`); `configure.py`'s add_unlinked_data_refs with the `D_0039C140` line of
  `config/symbol_addrs.txt` is accepted (opt-in; the line goes when func_002916A0 is C); a
  `#pragma` around one function is an acceptable final form when it is what matches.
- Decisions of the sitting of 2026-12-17, batches 233–240 (do not re-decide): the file
  map's row tu_00100240 is two files, **tu_00100240** (0x100240–0x100840) and
  **tu_00100840** (0x100840–0x100DE0); tu_00100DE0 drops its `_gs_dma` suffix; the row
  tu_0020A1F0 joined tu_0020ABD0.c, the unit is **tu_0020A1F0** (0x20A1F0–0x210220); the
  five rows 0x208760–0x20A1F0 are five units; the rows tu_0019D020 and tu_0019D310 are one
  unit, **tu_0019D020** (0x19D020–0x19E2E0, one string pool), tu_0019E2E0 stays a row of its
  own; the twelve rows 0x2B6E30–0x2B9890 are six units, one per character kind 12–17
  (tu_002B6E30, tu_002B75C0, tu_002B79A0,
  tu_002B8110, tu_002B8AF0, tu_002B9230); tu_0034D1E0's `.rodata` from C starts at 0x399F50
  (labels inside its tables go through `config/reloc_addrs.txt`); the definitions' types
  decide the new headers `include/tu_00100DE0.h`, `include/tu_00100840.h` and
  `include/tu_0019D020.h` (func_0019D1E0 / func_0019D220 are `u16 (int)`); func_00102040
  stays global; three prototypes of batch 236's rows differ between units and stay local
  (`docs/notes/batch235.md`).
- Decisions of the sitting of 2026-12-17, batches 225–232 (do not re-decide): the rows
  tu_002691D0 and tu_0026A1B0 are one unit, **tu_002691D0** (0x2691D0–0x277F50, sha1 OK
  with the join alone); the six board-game rows 0x2889A0–0x28AFD0 are six units of their
  own (tu_00289F90's `.rodata` from C is 0x38C9A0–0x38C9F0; D_0038C9F0 stays outside);
  tu_0028AFD0 stays a row of its own; tu_00278980 joined **tu_00277F50**
  (0x277F50–0x278E50) and tu_00352660 joined **tu_003524F0** (0x3524F0–0x352680, the save
  block); tu_00352680 and tu_00352ED0 are units of their own; tu_0034D1E0's `.bss` row ends
  at 0x5F4200 and tu_00352680's `.data` row at 0x36FF30; the definitions' types decide
  func_002890D0 (`int`), func_00270420 (`int k`), func_003525B0 (`u8 *(int)`) and
  func_00193CD0 (`u8 *(u8 *)`); `include/tu_003524F0.h` is new; func_00288D20 stays global
  (static costs its parked caller 38 points); volatile reads and optimizer pragmas that
  give a match are accepted as before (func_0033D680, func_00188EC0). tu_0034D1E0's
  `.rodata` range may start at 0x399F50 (item 233 step 1 tries it, the sha1 gate is the
  judge).
- Decisions of the sitting of 2026-12-15 / 16, batches 217–224 (do not re-decide):
  the ten rows 0x30BFF0–0x310490 joined tu_00310490's unit, which is
  **tu_0030BFF0** now (0x30BFF0–0x31D9C0; in the build since batch 219, sha1 OK
  with the merge alone; `.data` 0x36E160–0x36E1A0 and `.sdata` 0x39C290 from C;
  `src/tu_00310490.c` / `include/tu_00310490.h` no longer exist under those
  names); tu_0030B0B0 stays a row of its own; the definitions' types decide the
  shared declarations in `include/tu_0030BFF0.h` (tu_002ED2E0.c keeps its `u8`
  view of func_0031B090); func_0030C330's `#pragma opt_dead_assignments off` is
  accepted like the earlier sweep pragmas; **tu_0027B5C0** is 0x27B5C0–0x27C110
  (the one-function row tu_0027C0C0 joined: its function is the only user of the
  handler table D_0036C990) and **tu_00278E50** is the file map's row, each a
  unit of its own — neither is tu_0027C110.c's front, tu_00278980 stays its own
  row (both in the build since batch 221); **tu_0034D1E0** is the file map's text
  row, a unit of its own (in the build since batch 223); its `.rodata` row ends
  at 0x39A270, 0x39A270–0x39A2D0 is tu_003524F0's row and 0x39A2D0–0x39B568 the
  row `unknown_0039A2D0`; its `.rodata` from C is the one range
  0x39A190–0x39A270 ("%d" at 0x399FF0 stays an asm item: one range per section),
  `.data` 0x36FD00–0x36FD40 and `.sdata` 0x39C318–0x39C320 are from C;
  func_0034F9B0 stays global; `include/tu_0034D1E0.h` has the 13 functions
  StateTreasures.c calls with the definitions' types; study 224's four fix files
  are applied (func_001B70C0, func_001F51C0, func_0034A040, func_00252270) and
  tu_003498E0 is complete; `#pragma opt_rebuildconditionals off` around sc_ctrl's
  func_001876E0 (batch 221) is accepted like the earlier sweep pragmas; the class "loop counter against a compiler-made
  pointer IV" is solved only where the original has the counter in the lower
  register (one counter reused for two loops) — where it has the counter in the
  higher register (func_00168AD0, func_001E44D0) it is open (the brief's §5 line
  and the guide's list of open classes say so; study 232 has a miniature).
- Decisions of the sitting of 2026-12-13, batches 209–216 (do not re-decide): the
  rows tu_00310490 / tu_00312030 / tu_003126C0 / tu_00312BE0 joined the unit
  tu_00313FD0, which is **tu_00310490** now (0x310490–0x31D9C0; in the build since
  batch 213, sha1 OK with the merge alone; its `.rodata` from C is the one range
  0x398410–0x3986B0, its `.sdata` template 0x39C294 is from C), and the ten rows
  0x30BFF0–0x310490 before it are the same file — item 219 merges them once item
  218 has written them; tu_0030B0B0 stays a row of its own (no evidence);
  tu_001C3350 is tu_001BF8E0's tail (one unit 0x1BF8E0–0x1C40D0 since batch 211;
  the `.bss` rows 0x4E5BE0–0x4FC4B4 and 0x4FC4B4–0x4FC500 are one object);
  tu_0016B6D0 and tu_0016B970 are units of their own (tu_0016B6D0 does not join
  tu_0016B1C0); the three rows tu_001AD1A0 / tu_001AD7E0 / tu_001ADFD0 are one
  unit tu_001AD1A0 (0x1AD1A0–0x1AE940) and tu_00268030 is a unit of its own (both
  since batch 215); Bullet.c was already a C unit and its prototype conflicts
  stay; study 216's two forms are accepted — `.rodata` position tables as `extern
  const`, and a volatile read of the image id inside an argument list (noted in
  each function's comment, like func_001F8580's volatile parameter);
  func_001C3DB0's `#pragma opt_rebuildconditionals off` is accepted like the
  earlier sweep pragmas; `include/cmnparts.h` has func_001AFF60 in the
  definition's order; func_00311E40 has one shared declaration in
  `include/tu_00310490.h`; func_002C3AD0 stays global although the static scan
  lists it.
- Decisions of the sitting of 2026-12-13, batches 201–208 (do not re-decide): the
  four file-map rows tu_00313FD0 / tu_00314CC0 / tu_00315070 / tu_00315390 are one
  source file, the unit **tu_00313FD0** (0x313FD0–0x31D9C0; in the build since
  batch 203, sha1 OK with the merge alone; `src/tu_00315390.c` no longer exists),
  and the rows 0x310490–0x313FD0 before it are very probably the same file — item
  213 merges them once item 212 has written them, the sha1 gate is the judge;
  tu_001FEBA0 and tu_00260250 (in the build since batch 205) are the file map's
  text rows as they stand, each a unit of its own (tu_001FEBA0 is not
  tu_00204B00.c's front, tu_00260250 is not tu_0025CDA0's rest, tu_00268030 stays
  its own row); tu_00260250 gives no `.rodata` from C; the `.bss` split
  StgTexture.c / tu_001FEBA0 is 0x583100 and the `.bss` row 0x5BE0E0–0x5BE120 is
  tu_00260250's; tu_001BF8E0's `.rodata` from C is 0x377DD0–0x377DF0 (batch 201);
  func_00203E20's `#pragma opt_rebuildconditionals off` is accepted like the
  earlier sweep pragmas; func_001BB4A0 has its plain spelling now (`W.flag`, no
  volatile view), while func_001F8580 matches with a `volatile T *p` parameter
  (accepted, noted in its comment; no plain spelling found); `struct Atk` in
  types.h has `u16 f12`; the table externs D_00379F10 / D_003985F0 are `const` in
  tu_00313FD0.c.
- Decisions of the sitting of 2026-12-13, batches 193–200 (do not re-decide):
  tu_002C2160's `.rodata` range is 0x38E860–0x38E900 (batch 193, sha1 OK);
  tu_00327170, tu_0016B1C0, tu_001652F0 (in the build since batch 195),
  tu_00315390 and tu_001BF8E0 (since batch 197) are the file map's rows as they
  stand, each a unit of its own; tu_00327170 is not SceneMugenSel.c's tail and
  its `.rodata` from C ends at 0x398E9C (the zero word up to 0x398EA0 stays an
  asm chunk); tu_0016B6D0 does not join tu_0016B1C0 unless item 210 finds
  evidence; the `.bss` row 0x4E5BE0–0x4FC4B4 is tu_001BF8E0's (the split to
  tu_001C3350's row stays at 0x4FC4B4); the rows tu_00314CC0 / tu_00315070 are
  very probably tu_00315390's front (one pooled "%d") — item 203 merges them, the
  sha1 gate is the judge; func_00328670's `#pragma opt_rebuildconditionals off` is
  accepted like the earlier sweep pragmas, and a `volatile` second read
  (func_001BB4A0) is accepted as a way to a match, noted in the function's
  comment (study 208 looks for the plain spelling); func_0016B260 / func_0016B370
  have shared declarations in types.h and func_001659B0 in
  `include/tu_001652F0.h`; func_0031DC50 keeps `u8 alpha` in types.h;
  func_0031B090, func_00317C40 / func_00317F30, func_001BFC90 and func_001C1E70
  keep local declarations per unit.
- Decisions of the sitting of 2026-12-12 / 13, second chat (do not re-decide): the
  four file-map rows 0x341060–0x342260 are one source file, the unit tu_00341060
  (their `.rodata` lies in the reverse of the users' text order; in the build
  since batch 187, sha1 OK with the row change alone) — tu_0033F050.c does not
  join it (both readings build the same); the `.bss` row 0x5F2C50–0x5F3150 is
  tu_00341060's; tu_003498E0 and tu_0033BAB0 are units of their own; tu_002C2160
  is the file map's row 0x2C2160–0x2CDB80 with `.rodata` 0x38E8A0–0x38E900 (its
  func_002C2160's jump table at 0x38E860 lies before that range — item 193
  decides by `tools/rodata_range.py` and the sha1 gate); tu_00329680 is the row
  0x329680–0x332310, tu_00327170 before it is a unit of its own, and the `.rodata`
  split between the two is 0x398EA0; tu_001B5390 (0x1B5390–0x1BF8E0) is not
  Bullet.c's rest and tu_001A9210 (0x1A9210–0x1AABA0) is not tu_001AABA0.c's
  front; tu_001B5390's `.bss` row is 0x4E3090–0x4E5BE0, cmnparts.c's ends at
  0x4E3090, and 0x4E5BE0–0x4FC4B4 is `unknown_004E5BE0` until item 198 names its
  owner; tu_00167600's ends stay the file map's (batch 185 found no hard
  evidence either way); `func_0031B090` keeps a local declaration per unit.
- Decisions of the sitting of 2026-12-12 (do not re-decide): tu_00346AD0 and
  tu_00348540 (in the build since batch 179) are the file map's text rows as they
  stand, tu_00348540's `.sbss` row ends at 0x39C840; tu_0033BE60 is the row
  0x33BE60–0x33F050 as it stands, its `.bss` row is 0x5F2B30–0x5F2C50 and
  tu_00332E20's `.bss` row ends at 0x5F2B30 (in the build since batch 181);
  tu_002081B0, tu_002ECBE0 and tu_001F5F00 are the file map's rows as they stand;
  tu_001AABA0 is 0x1AABA0–0x1AD1A0 (the rows tu_001ACA90 and tu_001ACD60 join it);
  tu_0033F1B0 took the row tu_0033F050 and is the unit tu_0033F050,
  0x33F050–0x341060 (both in the build since batch 184, sha1 OK at the first
  build); tu_00167600's ends are not settled (it is in the build with the file
  map's row; item 185 step 2 looks at them). The `.bss` row 0x5F2C50–0x5F3150 is
  `unknown_005F2C50` until item 186 names its owner. Same-unit callees
  that nothing outside the unit uses are `static` wherever no unit and no parked
  score gets worse (batches 177 / 179: 929 functions) — a promotion runs
  `tools/static_scan.py` / `tools/make_static.py` for its new unit
  (`docs/agent_brief.md`). An optimizer pragma that a sweep finds is accepted as
  before (func_0033CF50, func_00161920).
- Decisions of the sitting of 2026-12-09 / 10, third chat (do not re-decide):
  tu_00250FD0, tu_00204B00, tu_002F9D10, tu_002ED2E0, tu_00343F40, tu_00342260 and
  tu_0025CDA0 (all in the build since batches 167–175) are the file map's text rows
  as they stand, each a file of its own; tu_0025CDA0's `.bss` row ends at 0x5BE0E0; tu_002081B0 (after tu_00204B00) and tu_002ECBE0 (before
  tu_002ED2E0) stay asm units of their own; the file map's `.rodata` row of
  tu_002F9D10 ends at 0x38FA30 (the rest is the row `unknown_0038FA30`, owners open)
  and its `.sdata` row at 0x39C288; an optimizer pragma found by the sweep
  (func_002075F0, `opt_strength_reduction off`) is accepted as before.
- Decisions of the sitting of 2026-12-09, second chat (do not re-decide):
  tu_00212E40 is 0x212E40–0x2167F0 (the row tu_002166E0 joined; in the build since
  batch 155) and tu_00211C00 before it is a unit of its own; tu_002E9440,
  tu_002F5C40, tu_00240CE0, tu_002EC250, tu_002F3C20, tu_002F75C0 and tu_00245B90
  are the file map's rows as they stand; tu_00241190 and tu_00243DB0 are small units
  of their own; HorseModel.c runs to 0x2F3C20 (the row tu_002F3AD0 is its tail) and
  the `.bss` boundary HorseModel / tu_002F3C20 is 0x5E0B80 (batch 163, sha1 OK).
- Decisions of the sitting of 2026-12-09 (do not re-decide): tu_001F2180 is the
  row 0x1F2180–0x1F5F00 as it stands (tu_001F5F00 does not join; in the build since
  batch 152); tu_0024EDC0 is 0x24E980–0x250FD0
  (the task pool of tu_0024E5C0's row and the row tu_00250F30 joined; in the build
  since batch 147); tu_002413E0 is one unit 0x2413E0–0x243DB0, no neighbour row
  joins; tu_001A1EB0 keeps its start 0x1A1EB0 unless a function needs tu_001A1CA0
  above it; func_002081F0 / func_002081D0 stay `u16` in types.h.
- Decision taken in this sitting (do not re-decide): **tu_00332E20.c starts at
  0x332310** (the four file-map rows before it are its front; batch 143 found it,
  item 145 applies it with the sha1 gate as the judge). tu_001DEA00 is a unit of its
  own (0x1DEA00–0x1E2F60, in the build since batch 143); tu_001DE8B0's four helpers
  before it are not part of it (batch 144).
- The small functions of the units already in the build are used up; the harness lane
  opens new units from scratch again, each promoted by the next real-build item.
- Found at the checkpoint after batch 120 (and mostly worked through by batch 135 —
  the current counts are in the queue's backlog): eleven units that are in the build since
  batch 10 are still almost all asm (opened then for one or two VU0 functions) — about
  480 untried functions, most of them small. They are the queue's main source now
  (list and order: backlog of `docs/queue.md`, first bullet).
- Decisions taken in this sitting (do not re-decide): tu_00258A10 is one source file
  0x258A10–0x25CDA0 (13 file-map rows, batch 128 → 127); tu_001E2F60 runs to 0x1EA370
  (the old row tu_001EA080 is its end, batch 130 → 129; D_003690F0 has a `.data` row
  of its own, owner open); tu_00197AB0, tu_002488C0 and tu_00196E60 are files of their
  own. An optimizer pragma around one function is an accepted way to a match (batch
  131) — it may stand for a source spelling nobody found, so the pragma is noted in
  the function's comment.
- Decisions taken at the checkpoints of the sitting before (do not re-decide): the 24 file-map
  units 0x300360–0x30B0B0 are one source file, the C unit **tu_00300360** (201
  functions; batch 106 found it, batch 107 merged it, sha1 OK at the first build; 173
  of its functions are C after batch 115, the 23 of its front are item 118, 5 are
  parked); tu_0030B0B0 after it is not part of the file (batch 114). tu_001DB650 (in
  the build since batch 113) and tu_001D5740 are units of their own — nothing joins
  them to StateBattle's file.
- Nothing is half-done. Every queue item up to 104 is ticked and its agent has reported.
- Decisions of the sitting of 2026-12-06 (do not re-decide): the study of compiler-value
  numbering ran as batch 102 in place of the argument-load study, which is in the
  queue's backlog as the next study after the matrix one (item 108).
- The local git hooks were reinstalled in this checkout by batch 91 (the post-commit hook
  no longer takes another agent's staged files into a commit). On another PC or a fresh
  clone run `bash tools/check_personal.sh --install-hooks` (playbook §1 and §5).
- Decisions already taken by the main session (do not re-decide): `func_0014FBE0` and
  `func_00311E40` stay local declarations per C unit (a shared `u8` prototype broke
  effect.c's caller, batch 83; `func_00311E40`'s owner is asm); a unit's cast view of the
  game state is replaced by direct members only per function, while it still matches;
  MiniMap's unit is 0x218550–0x21DBE0 (confirmed by the build, batch 87);
  `D_004C7844[4]` / `D_004E2FA8[4]` are sized in types.h (no unit changed).
  font.c is 0x144340–0x147B20 (the file map's tu_00144340 is its six glyph draws) and
  tu_0021DBE0 is 0x21DBE0–0x21E350 (tu_0021DFD0 merged in) — batch 94 found both, the
  build confirmed them in batch 95.

### Reference for writing queue items (old, details)

- **SceneTitle** (59 of 71 are C after batch 63; 12 remain; 0x2A0180 is done): next the
  VU0 functions starting with
  0x2A7270 (0x29DE40, 0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970). Still PARKED: the
  LZ family (0x2A8F10 / 0x2A9000 / 0x2A90F0 / 0x2A91E0) and 0x2A9360. List and header
  candidates in `docs/notes/batch58.md`.
- StateBattle: once the parked 0x1D9530 (address CSE / folding, 96.2%) is C, the rodata
  range grows to 0x37AEE8–0x37AF20.
- The loop-alignment pragma candidates in open units (sc_ctrl 0x1851C0; tu_002BBF00
  0x2BCC40, 0x2BD0F0, 0x2C1570) were checked in batch 56: **none needs the pragma** —
  they are ordinary large targets. The candidates in unopened units (0x2F1470 in
  tu_002ED2E0, 0x2C4840 / 0x2C44C0 in tu_002C2160, 0x1F6A10 in tu_001F5F00) are still
  unchecked; check them when those units are opened.
- Backlog detail (the short list is at the end of `docs/queue.md`): PartsSugo6's remaining 22 (65 of 87 are C; 4 parked with files in
  `nonmatching/PartsSugo6/`, 18 never attempted, all large — list in
  `docs/notes/batch55.md`; when 0x29B0B0 matches, the unit's `.sdata` range in
  `config/units.csv` (now ending 0x39C175) must grow to include its templates at 0x39C178
  and 0x39C180; tu_0028CC60 is very probably the start of this file — merge when one of
  its two functions is decompiled); cmnparts' remainder (30 of 40 are C: six large incl.
  0x1B04F0, probably a sibling of the parked 0x1AF990, which blocks 0x1AFF60 and
  0x1B0150); ModelSugo6's last 5; effect's remainder; sc_ctrl's last 32; ObjAction
  0x2BB4A0; the other `wrap_h` sites; Field; StgTexture 8; tu_00332E20; MotionManager's
  11 large VU0 functions; more named units (StateBattle 0x1D8470–0x1DB650, 33 functions;
  ScenePreBattle 0x2CDB80–0x2DB8E0, 51 functions; …) and unnamed `tu_*` units — open each
  with its 30 smallest functions (draft-all), one struct per work block, linkage decided
  early, sibling families first (one macro per family); open API units early.
- Studies done since batch 60 (each unlocked several parked functions): the `.data`
  template double copy for vectors (batch 68 — a 3-member union; the 4 × 4 matrix shape
  is still open) and the issue order of independent load chains (batch 76 — a volatile
  head read or a twice-assigned local). Next candidates are in the queue's backlog:
  VU0 pilot (queue item 80), register colouring, the matrix triple copy, the SceneTitle
  LZ family (untried: n / w / len types, the flag word through an index —
  `docs/notes/batch54.md`).
- Header candidates: `docs/notes/batch55.md` lists ~20 local declarations duplicated
  across C files (one with different types: MovieTelop's `func_001475B0`).
- Still-unexplained residual classes: GPR colouring with no call involved (the largest
  class, ~25 parked incl. cmnparts 0x1AF990 which blocks two more), scheduling that is
  not the batch 76 class (load after a branch, register pressure across a block), FPU
  colouring (5), the matrix triple copy (3), cast views of the game state (StateShop,
  batch 75 — queue item 79), commutative operand order (3),
  stack frame / spill slot (3), `min.s`/`max.s` sharing (2), loop-label padding,
  opposite-pragma selects (1), unrolled-init-loop index form (1).
- Declarations duplicated with DIFFERENT types (unify before a header move):
  `D_00363120`, `D_00378680`, `D_004C3F50`, `D_0051F8A0`, `D_005F4200`,
  `func_001B3A30` / `func_001B4B40`, `func_001FC720`, `func_003525B0`, `GND`.
- Open tool work: `configure.py` warns about a static K&R function (`func_0017A530`,
  harmless); `mwcc_try.py` shows a missing float prototype only as a bad score and reads
  a `//@` tag inside `#if 0`; `rodata_range.py` (item sizes; extern tables; folded
  labels); `--data` spacing check. `tools/split_stats.py` / `tools/shift_test.py` not
  re-run since per-unit asm.

## Lessons learned

- **Per-select control without a pragma:** write the select that must stay branchy as an
  if/else into a local whose type is an ENUM (`typedef enum { X_0 } T; T n;
  if (c) n = A; else n = B;`) — MWCC does not rebuild a two-armed if/else whose target
  has enum type, so it keeps its branches (and, inside a loop, its padding nops) while
  every other select in the function gets default code. For a select in a loop test use
  an inline helper returning the enum local, or `(c ? (n = A) : (n = B)), n > i`.
- **What the padding nops are:** 8-byte alignment of labels INSIDE LOOPS, applied only to
  if/else blocks that stay as branches (a rebuilt select is never aligned; blocks on a
  `break` path are not aligned). `opt_rebuildconditionals off` merely stops the rebuild
  for the whole function, so every in-loop select gets aligned labels.
  `opt_returnloopdepthinstatementvalue on` removes all label alignment.
- Pragma granularity, confirmed: the state at the function's closing brace applies to the
  whole function (push/off/pop around one statement does nothing).
- About 58 game functions show the same mix of padded and unpadded selects in loops
  (heuristic scan, list in the notes); the five ModelSugo6 functions that use the pragma
  could probably use the enum form instead (untested).
- Six studies, six residual classes solved. The label-alignment finding may also explain
  the "one nop per rolled loop" residual (effect 0x1C7E30, sc_ctrl 0x182B70) — follow-up.

- A planned macro pays off: 0x28DA20 (3 KB) matched on the FIRST compile from the
  characterisation written the session before (frame layout + one strip macro). Writing
  down the structure of a large function before attempting it is worth a session's tail.
- Loop test `n > j` gives `sltu $at; bnez $at` with no nop, `j < n` gives `nop; sltu v0`
  whatever the types or pragmas; a bit test turned into 0/1 by branches is
  `if ((x) == 0 ? 0 : 1)` (`x ? 1 : 0` swaps the arms); in init blocks the non-zero
  constant stores are scheduled first and the `$zero` stores last, each group in source
  order — so the zero stores reveal the source order.
- "Two selects needing opposite `opt_rebuildconditionals` settings" now parks two
  functions (ModelSugo6 0x2E9140 at 96.2%, PartsSugo6 0x294590 at 99.0%) and holds up a
  unit's data promotion — a study target.
- Data items in `.sdata` / `.data` have the same contiguity constraint as rodata.

- The dependency gap was narrower than first described: existing headers WERE tracked;
  only headers created after the last `configure.py` run were not. Depfiles written at
  compile time close it. A header edit now costs ~28 s (all 52 C units rebuild).
- For a multi-record init, write the stores grouped as the original has them (all "from"
  groups, then all "to" groups, records in order 0, 2, 1, 3) — store order follows the
  source; loads of the same global in several branches come from an inline helper with
  early returns.
- A parked large function can block several small ones (cmnparts 0x1AF990 → 0x1AFF60,
  0x1B0150): GPR colouring "from the first instruction on" in a VU0 function is the
  residual to study next if it recurs in its probable sibling 0x1B04F0.

- **Data ownership constrains promotion order.** A unit's C-emitted rodata / sdata must
  form one contiguous range, so a function that owns an item cannot be promoted while a
  function still in asm owns an item lying between two C-owned ones. Staging agents must
  record, per data item, its address and owner, and flag "sandwiched" items — and it is
  worth doing the owners of sandwiched items early.
- New idioms (`docs/notes/batch51.md`): a u8 out-parameter test is `if (vis == 0) return;`
  (no `andi`); a fill loop after an `n++` chain needs a fresh variable to get the 8×
  unroll; texels are `t << 4 | 8`, not `* 16 + 8`; a local's address passed as `int` is
  hoisted into an s-register — type the parameter `u8 *`; only `do { } while (--n)` keeps
  a constant-count clear loop rolled; an s16-array initialiser copies the whole template,
  a struct initialiser only its constant members; a pointer member of another unit's
  block is read through its own label as a struct view larger than 8 bytes.
- Sessions on mid/large PartsSugo6 functions run long (~447k tokens for 15 functions):
  cap large-function sessions at 8 functions.

- **Build gap found: ninja does not rebuild a C object when only a header changes.** A
  header that broke a unit still gave the sha1 OK line until the source was touched. All
  earlier verifications ran `mwcc_try.py --data` on every unit (which compiles from
  scratch), so nothing wrong slipped through — confirmed now by a forced full rebuild —
  but the build alone was not a sufficient check. Fix the dependencies; until then
  `touch src/*.c` before `ninja`.
- Stack parameters pin widths: `lw` from the incoming stack slot means `int`, `lbu` means
  `u8`; a wrapper chain with no `andi` has one width throughout. (An alpha parameter
  assumed `u8` by two callers is `int` along the whole cmnparts chain.)
- `#pragma opt_strength_reduction off` ALONE matched a loop that recomputes `i * 0x1600`
  and `&e[i]` every iteration (the three-pragma set was worse) — try the loop pragmas
  singly as well as together.
- A missing prototype for a callee that takes floats shows in the harness only as a bad
  score (~15%) and fails the link with `fptodp` — check prototypes before tuning.
- An API unit's real prototypes can contradict what earlier callers assumed (here two):
  open API units early so callers are written against true signatures.

- **A sibling family written as one macro** matched six 2 KB functions in four runs
  (738 B per run for the batch — the best rate of the whole project). The original
  source almost certainly used a macro or copy-paste here; when listings differ only in
  immediates, write the family as a parameterised macro, not six hand-edited copies.
- An already-matched function in ANOTHER unit can be the template for a large function
  (SceneChapterTitle's frame drawer for PartsSugo6's): search matched code for the same
  call sequence before drafting a large function from the listing.
- An int argument set up after the float arguments is declared after the float
  parameters (ints and floats use separate registers, so the callee's code is unchanged).
- Small byte globals that the original re-reads after pointer stores need ONE struct
  larger than 8 bytes (incomplete arrays stay cached; small sized arrays go gp-relative).
- One field read twice: first read through the global member, second through a local
  pointer to the sub-struct.

- Promoting a from-scratch staging file is scriptable: a merge script maps the three
  placeholder kinds (plain asm, parked `#if 0`, blocked) onto the skeleton's
  `INCLUDE_ASM` list and checks the function order; parked blocks become `--variants`
  files with their helpers above the `//@` tag. It cost about as much as swapping a copy.
- A matrix member inside a shared struct must not raise the struct's alignment: use
  `f32 m[4][4]`, not `QVec[4]` (QVec is aligned(16)).
- A callee's parameter type can be settled from which offsets it reads (0x160, 0x164,
  0x165, an `lq` copy of the matrix at 0x120 ⇒ `ModelInst *`), which let two units'
  differently-typed declarations be unified with a typedef.
- Parked functions now form chains inside units (0x2E64B0 → 0x2E6690 → 0x2E67E0): a
  single colouring residual can hold three functions. Worth remembering when choosing
  what to study next.

- Before opening a unit, diff the instruction lists of equal-sized functions: PartsSugo6
  has six 0x810-byte functions that differ only in labels and immediates — sibling
  families are the cheapest bytes there are, also among LARGE functions.
- A plain (non-`const`) `T *w = &global;` gives `lui` + `%lo(D+off)` for accesses in the
  function's first basic block and the base register for later blocks; `const` makes the
  entry block use the register too; direct struct members give every access its own
  `lui`. Pick the form from where the original first uses a base register.
- A byte field used unmasked as an index goes into a `u32` local (a `u8` local re-masks,
  an `int` local moves the loop's registers); argument registers a wrapper never sets
  (t0, f12, f13) are its own parameters passed through.
- The file map's .bss ownership near unit borders is unreliable (two units so far):
  derive a unit's work-block start from its code, not from the map.

- With the register rule and the reload model in the guide, mid-sized effect functions
  went at 470 B per tuning run (11 of 12, six on the first draft) — the two studies paid
  for themselves within one batch.
- Call arguments that some switch arms leave unset are uninitialised locals (MWCC leaves
  them in a1/a2, which still hold the parameters); a sparse 14-case switch becomes a
  compare chain in reverse source order (not only "≤ 5 cases" — guide corrected).
- Write a constant vector's stores before the arm's arithmetic; put a factor in a local
  to keep the `mul.s` operand order; a preset-flag predicate taking the record pointer
  keeps its branches, the same body taking a `u32` flags parameter becomes `sltu`.
- A heredoc-broken variants file still costs a run: write variants files with the
  file-writing tool.

- A pragma's state at the END of a function applies to all of it (an off/on pair inside
  one body acts as on; an inline defined under the pragma does not carry it). So two
  selects in one function that need opposite `opt_rebuildconditionals` settings cannot
  both be satisfied by pragmas — new unsolved residual (ModelSugo6 0x2E9140).
- `opt_rebuildconditionals off` is what adds the padding nops in a two-constant ternary
  (`bne; nop; b; li; nop; li; nop`), and it adds them to every select in the function.
- New idioms (`docs/notes/batch43.md`): bound first for an `slt at` loop test
  (`(c ? 0x50 : 0x39) > i`); a u8-index form `D[0x2E73 + k * 0x30]` re-materialises the
  base register where a struct lookup shares it with the pointer IV; `k >= 4 ? 4 : tbl[k]`
  (constant arm first) for `slti v0; bnez v0`; a caller's `mov.s f12, f20` before calling
  a function that never writes f12 means that function takes a float and passes it on.
- Second session on a freshly opened unit: 364 B per run (vs 179 in the first) — the
  first session's types pay off immediately.

- A fix file's function-local `static const` table can land in the unit's C rodata range
  and break the link: when the table already exists in the asm data, reference it as an
  `extern` (and mind splat's folded labels — `D_0038DDAF` with the `a0-1` index folded
  in, there is no `D_0038DDB0`). Fix files prove code bytes, not data layout.
- The reload model, applied: with nothing between a loop test and the body read, the
  second load is a `volatile` read; when pointer stores sit between two reads of an
  incomplete array, the original's reload comes from a SECOND symbol for the same
  address (or the struct-block form).
- Once a residual class is solved, what remains in its functions is usually GPR
  colouring — now clearly the dominant unexplained class.

- Opening a new unit with the reload model in hand: declaring the unit's work block as
  ONE struct global from the start (`extern SgBlk D_005C5C30;`) matched 28 functions with
  no re-read residual at all — make "one struct per work block" the default when opening
  a unit, instead of separate incomplete-array externs.
- The alias rule also orders the schedule: with an incomplete array a pointer store is
  scheduled above a later load from it; with a sized array the loads stay first.
- New idioms (`docs/notes/batch41.md`): `abs.s` with a matching constraint
  (`"abs.s %0, %0" : "=f"(r) : "0"(x)`); write `D.a[i] = alloc(..); p = D.a[i];` to get
  the slot address computed before the call; `SgBlk *const b = &D;` with early reads as
  `D.x` and later ones as `b->x` keeps the base register only for the later accesses;
  a table after a header kept as its own pointer: `e = (Ent *)(t + 1);`.

- A staging agent's "new field" may land on an existing field of another width
  (`CHR_B118` vs `int f118`, 27 users): an anonymous union gives the byte view without
  touching the other users.
- Pin a callee's parameter widths from the CALLEE's own code (unmasked copy at entry,
  `andi` before each use ⇒ `u8`) — it settled 0x182550 and kept its caller matching.
- A list and count inside a big block must be real struct members (not cast views) —
  consistent with the reload model.
- Fix files written against a tree that another agent is changing must be re-checked
  against the final tree before applying (done here: all seven unchanged).

- **The compiler's reload model.** Forces a reload: a call (extern or non-inline static)
  reloads every global; a store through ANY pointer kills loads of members of
  struct-typed globals, scalars, sized arrays and every pointer-based load; a
  variable-index store into an object kills that object's other members. Does NOT force
  a reload: pointer stores never kill an INCOMPLETE array `extern T X[];` (the project's
  convention for lui-addressed objects — which is why our code reuses values the
  original reloads); direct stores to other named objects kill nothing.
- Loads are merged exactly when they name the same symbol and offset: two symbols for
  one address (`D_004DEAB0+0x4310` vs `D_004E2DC0`) always load again; with nothing
  between two reads only `volatile` gives a second load (write the volatile read first).
- **Recipes:** the original reloads a global after a pointer store, or keeps its `lw`
  inside a loop → reach it as a declared MEMBER of its block's struct (not an incomplete
  array, not a cast view — a cast view breaks inside loops / with `opt_propagation off`);
  the original reloads with nothing in between → read once through the label and once
  through the block; a work block whose words are reloaded after stores → declare the
  whole block as one struct (`CfgBlk`); a field read twice → one `volatile` read first.
- The harness accepts "several globals through one base symbol": it derives each
  symbol's address from the original's %hi/%lo minus the compiled offset. No tool change
  is needed. (A cast view fails for a different reason: it compiles to different code.)
- Five studies, five residual classes solved or mostly solved. Remaining big classes:
  GPR colouring with no call involved (14), scheduling (9).

- **A blanket retry pass over parked functions has low yield** (1 of 10): functions are
  parked for reasons the known recipes do not cover, and the recipes were mostly already
  applied where they fit. Don't repeat it; target parked functions only when a new study
  solves their specific residual class.
- The full "unfolded loop" recipe is THREE pragmas around the function —
  `opt_propagation off`, `opt_strength_reduction off`, `opt_loop_invariants off` — with
  every fold the original still has written out by hand (do-while outer loop, hoisted
  bound and table pointer, masked constant in a local). The earlier verdict that
  propagation-off "is not the explanation" for ObjAction's loops was wrong.
- v0 rule nuance: a variable with a definition on a call-free path to the exit avoids v0
  (effect 0x1CCC00: an otherwise-uninitialised pointer defaults to
  `(Mat *)0x70000000` and lands in v1). `int` functions ending in `return CONST` keep
  temps in v0, as predicted.
- effect idioms (`docs/notes/batch38.md`): one plain group pointer reassigned
  (`g = &D[1]; … g = &D[0];`) keeps base+offset where const pointers / inlines fold; an
  identity inline into a local keeps a sub-pointer unfolded; parameter order decides what
  fills a branch delay slot; plain locals for global vector addresses load them at entry
  in declaration order.
- Save `--variants` output to a file and grep it instead of re-running to filter.

- Turning a staging agent's cast macros into real header fields can change register
  choices in one place (`D[0][k].f06` swapped three registers; a block-local
  `Info64 *r = &D[0][k];` restored the match) — re-verify after that conversion.
- A parameter's true type can be settled from the callee's code (one `lq` copy ⇒ a
  16-byte vector ⇒ `QVec *`), which removes a "declared differently in two units" case.
- New idioms (guide §6 "sc_ctrl (batch 37)"): a 1-bit field set from a bool is
  `!f ? 0 : 1`; `b join; nop` followed by `join: b epilogue+4; ld ra` means an explicit
  `return;` after an if/else; a .data table copied as `lwc1/swc1` pairs comes from
  `*(T *)D_x` with `extern int D_x[]`.
- Guide upkeep slipped once (batch 36's idioms never reached §6): staging agents cannot
  edit the guide, so the promoting agent must copy their idioms in — say so in the brief.

- **The v0-vs-v1 rule:** in a `void` function MWCC treats v0 as live at exit, so a short
  temp avoids v0 (takes v1) whenever some path from it reaches the exit without a call
  that clobbers v0. Calls that clobber v0: extern functions, asm functions, functions
  defined later in the file. Calls that do NOT: a `static` function defined EARLIER in
  the file whose code (and callees) never writes v0. An `int` function ending in
  `return CONST` has v0 dead (temps take v0); one that falls off the end behaves like
  `void`. **Recipe:** original has v1 where ours has v0 for a temp in a void function,
  and the next call on that path goes to a same-unit function → make that callee
  `static` and define it above the caller. The reverse (original v0, ours v1) means the
  callee should NOT be static, or the function ends in `return CONST`.
- This unifies earlier findings ("static callee changes the caller's register
  allocation", "static callee picks the copy register"). Scan: 416 game functions never
  touch v0 and are called only from their own unit (59 are non-static C now) — every one
  is a candidate `static` (`scratch_regstudy/scan_v0.py`; lists in the notes).
- A `u8` callee parameter makes the caller load that argument late, through an
  s-register copy of the pointer (sc_ctrl 0x182090) — another case of "callee parameter
  widths set argument load order".
- Four studies, four recurring residuals solved (pragma/switch, VU0, angle wrap,
  v0/v1): keep doing a ~200k-token study whenever one residual parks 3+ functions.

- The swap of a 107-function staging copy hit the expected headline exactly (790 + 106)
  and cost one short session including header moves — large staging backlogs are safe,
  but they hide progress; swap whenever a copy is clean and the build slot is free.
- A cut-off agent's file can be fully usable: batch 34's staging file was clean
  (107/107) and its work was documented afterwards from `git diff` alone. Always run the
  harness on an interrupted agent's file before assuming it is broken.
- A parked attempt can go stale when a callee's prototype changes (0x1CCD70's best form
  no longer compiles): parked files should be self-contained or re-scored at promotion.
- Sibling groups in a known unit: 12 functions in 10 runs. Writing an SPR read twice
  instead of through an `int k` local gives the original index register.

- sc_ctrl mid-sized functions on a staging copy: 19 of 20 in 18 runs — the best rate for
  mid-sized code so far (221 B/run). The unit's types being pinned is what makes it cheap.
- New idioms (`docs/notes/batch36.md`): reuse the parameter for a call result
  (`id = f(id);`) to get the original s-register assignment; upper clamp is
  `v = v > 19 ? 19 : v;` (not `if`/`MIN`); read a field into a local before a call whose
  other argument is a ternary; a block-local `Unit88 *u` keeps `lw 0x80(u)` where passing
  `&D.unit[i]` straight to an inline folds the offset; a two-step bool comes from an
  inline that declares `r = 0` first and writes `int z = !((f & C) != 0); if (z) r = 1;`.
- A staging agent cannot add fields to shared headers; it writes cast macros instead —
  the promotion step must turn those into real fields.

- The "one register, v0 vs v1" residual is now the most common parked pattern (4+
  functions in two units, each at 93–98% with otherwise exact code) — the next research
  task should target it.
- In a `for (;;)`, write the first exit test as `if ((x & 8) != 0) return;` (a plain
  `if (x & 8)` becomes a computed loop condition); `u8 z = r != K; if (z)` keeps a
  computed compare-then-branch; `*(u64 *)D = *(u64 *)&pt;` with the inputs read into int
  locals first gives the `ld` / `sd` copy.
- A helper placed between a `//@` tag and its function breaks `--variants` ("object
  redefined") — keep helpers above the tag (guide §3 fixed).

- The strict 8-run cap held (the worst function took 7 runs) and the session still
  matched 23; but ~393k tokens for 26 functions is high — mid-sized effect functions with
  VU0 cost more context than runs. Keep the cap at ~20 functions for this unit's
  mid-sized range.
- New idioms (`docs/notes/batch32.md`): an `(int)` cast on a `u32` loop index stops table
  indexing from becoming extra pointer registers (`D + (int)i * 0x30`); a shift written
  as its own statement stays inside the loop while the load hoists
  (`int v = D[0]; v <<= 5;`); `{ f32 t = a * b; x += t * c; }` gives the right `madd`
  operand order; relocate-in-place is `*(u32 *)&e->p = (u32)e->p + base;`; a local
  `Vec *p = &s->v` plus a literal `&s->v` reproduces two registers holding one address.
- Residual seen twice now: one temp/compare constant in v0 vs v1 with otherwise exact
  code (0x1CF3D0, 0x1CCD70) — possibly a v0-avoidance rule tied to how the return value
  is produced. Add to the register-colouring study list.

- A fresh unit's 30 smallest functions take one ~230k-token session with the draft-all
  method (sc_ctrl: 30/30). That is the standard opening move for every remaining unit.
- Work-area arrays inside a unit's .bss block are reached from the block's first label
  with the offset in the store: write `((ScBlk *)&D_004C7840)->arr[i]`.
- In a switch whose cases all end in `break`, `default: return;` flips which branch to
  the epilogue gets `ld ra` in its delay slot; `x == 1 || x == 2` gives `sltiu at, 2`
  while `(u32)(x - 1) < 2` gives `sltiu v1`; a static callee also decides the register a
  saved parameter is copied to (v1 instead of v0).

- **Enforce the per-function run cap.** One large function (0x1C7E30) took 22 of batch
  30's 30 runs and still parked at 87.7%; the other 10 functions took 4 runs (~484 B per
  run). A function that is not converging by ~8 runs gets parked, whatever its size —
  say so explicitly in every brief, and put large chain-blockers at the END of a
  session, not the start.
- New unsolved residual: **loop-label padding** — a `nop` per rolled loop, either before
  the loop's test label or after its `bnez; nop` (our labels land 8-aligned, the
  original's sit at 4 mod 8). Not fixed by loop forms, per-loop counters,
  `opt_unroll_loops off`, linkage or 9 other pragmas. Candidate for a study if it
  recurs (it blocks 0x1C9D30 and probably 0x1C9FE0 too).
- New idioms (`docs/notes/batch30.md`): random-range inline `fx_rnd(b, r)` over an
  expression-macro LCG with `(int)` before `% 0xFFFF`; keep a product from fusing into
  `madda.s` by putting it in a local (`f32 h = 0.5f*r; … b + (f32)h - …`); give each
  rolled loop its own counter (inline helper with a local `u32 i`); a no-op cast on an
  argument reorders argument loads; `madd.s fd,t,c` for `c + t*c` needs the quotient in a
  local first.

- An interrupted agent's work can be recovered cheaply from its single checkpoint commit:
  the review found batch 26 had in fact finished everything it started; only notes were
  missing. Checkpoint-commit at every stop makes this possible.
- A periodic "declared in two units" scan (`scratch_batch29/dups.py`) catches prototype
  drift before it breaks matches; worth re-running after every promotion.
- `opt_rebuildconditionals off` also applies when the two arms load 0 and 2 (not only
  0 and 1); a `void` function whose caller uses `v0` should return its callees' results;
  a volatile `abs.s` stays right after its `sub.s`.
- "Read twice" now has a third flavour: a LOCAL re-read from the stack inside an inline
  (`fld_cell`, Field 0x18F0F0) — the family is growing and merits a study.

- effect.c confirms the cheap shape: 30 of 30 small/mid functions, 26 on first compile,
  289 B per run. Six near-identical pool allocators matched from one shape in one
  compile — look for sibling families first in every unit.
- New idioms (`docs/notes/batch27.md`): a return value built as two separate `addiu`s
  comes from passing the pointer through inline-function returns
  (`return pk_mscnt(pk_unp18(p, a, f));`); `xori; xori; sltu; sltu; and; beqz` is
  `s != 4 && ((s != 1) & (s != 3))`; `xor` keeps source operand order
  (`int h = n == l->d;`); a float's bits to a packet is `p[5] = *(u32 *)&f;`; a search
  loop testing `sltu; xori 1; bnez` is `int z = !(m & (1 << i)); if (!z) {…}` with `u32 i`.
- "Callee must be static C first" recurs in every unit (effect: two chains). Scan a unit
  for callers that keep t-registers live across calls and do those callees early.

- Field's mid-sized functions cost ~95 B per run (vs 432 B/run for its small ones):
  the draft-all method wins on small functions; mid-sized ones still need per-function
  work. Mix both in a session, small group first.
- A VIF UNPACK word with a variable address needs Sony's macro shape
  (`SCE_VIF1_SET_UNPACK(vuaddr, num, cmd, irq)` with each field cast to `u32`); every
  hand-written OR folded the 0x8000 into the constant.
- Moving a shared inline into a header breaks any staging copy that defines it locally
  ("redefined") — do such moves in the same session that swaps the copy in.
- Field idioms (guide §6 "Field (batch 24)"): one `||` condition with `(int)c[0] < 0`
  casts keeps `bltz`; inner loop guard unfolded but outer folded = `opt_propagation off`
  with the outer loop as `if (n > 0) do {…} while`; `(tbl + ia*w)[ib]` for row-pointer
  first; `u8 p[2]` locals give 4-byte stack slots.

- **Angle wrap in straight-line code = `wrap_h`:**
  `static inline f32 wrap_h(f32 a) { if (PI < a) { return a - TWO_PI; } return (-PI >= a) ? TWO_PI + a : a; }`
  — an if-return followed by a ternary, second test spelled `-PI >= a`. Recognise it:
  `c.lt.s -pi,a; bc1t J` … `mtc1; b J; add.s a,2pi,a` with J right after that delay slot.
  The older `wrap_pi` (all if-returns) is only for the in-loop form with a dead nop after
  each arm. Test spelling matters: `-PI >= a` → `c.lt.s -pi,a; bc1t`; `a <= -PI` →
  `c.le.s a,-pi; bc1f`.
- Scale of the unlock: 61 such sites in 36 functions across the game (all two-sided wraps
  whose second test is `c.lt.s -pi,a; bc1t`); 34 functions remain — 11 in existing C
  units (tu_00151020 0x156EB0, 0x15AEF0, 0x15C640, 0x15EE50; effect 0x1C87A0, 0x1C9260,
  0x1CA580, 0x1CA730; tu_0020ABD0 0x20AC50, 0x20BBB0; DistantView 0x23B120).
- Research tasks on a recurring residual keep paying off (pattern study, VU0 study, wrap
  study): when one residual blocks 3+ functions, study it in miniature instead of
  retrying per function. Next candidates: "global/field read twice" (struct-typed work
  blocks), pure register colouring, the `max.s`/`min.s` shared-register clamp.

- **Draft-all-then-compile-once** is the cheapest method for small functions in a unit
  with known types: 14 Field functions drafted, one whole-file compile matched 13, one
  `--variants` run fixed the last (2 runs total, 432 B/run). Use it for every unit's
  small functions instead of one compile per function.
- Swapping a staging copy in is mechanical and cheap (17 functions counted; the expected
  headline was hit exactly): the copy route is now the standard way to extend a built unit.
- For a clamped `u16` local, `return 0xFFF;` gives `addiu`, `r = 0xFFF;` gives `daddiu`,
  and an `int r` adds an extra `andi 0xFFFF`.

- **0x17A530 (98.3%, the inlined angle wrap) now blocks three functions / 0x400 bytes in
  MotionManager** (0x17A530 itself, 0x17A840, 0x17A950 — both callers match unchanged
  once it is static C) and the same wrap residual parks tu_00151020 0x152DA0 at 99.8%.
  → a focused angle-wrap study is the best-value research task right now.
- New idioms (`docs/notes/batch22.md`): a sub-record local pointer (`b = &r->s60;`) folds
  the bit test but routes the field load through `addiu`; on a u8 field `x == 0 || x == 3`
  keeps the load in one register while `!x` re-masks; write a 64-bit expression twice
  rather than through a `u64` local; `static inline T *rec(int i) { return &D[i]; }`
  swaps the s-registers of parameter and pointer; `vu0CopyMatrix(m++, a);` reproduces
  next-pointer-before-copy; independent global stores matched when grouped per player.

- **Float-returning VU0 helpers (any helper with an `"=f"` output) never inline inside
  another inline function** — you get `jal vu0Distance2XZ` / `jal vu0Sqrt` — whatever the
  wrapper's linkage. Write the asm as a statement macro inside the wrapper (guide §7
  corrected). Helpers without an output (`vu0AddVector`) do inline there.
- The "inlined angle wrap" residual now has three victims (MotionManager 0x17A530 at
  98.3%, tu_00151020 0x152DA0 at 99.8%, and 0x17A840 which depends on the first): the
  original has a `b` over nothing / a missing `b join` after the wrap's last arm. A
  focused study of how the original wrote the wrap (macro vs inline, `while` vs `if`
  chains, `fmodf`-based) would unlock all three plus callers — worth one research task.
- Identity inlines control folding: `inline T *vp(T *p) { return p; }` keeps a pointer
  from being folded into its uses; `inline R *fx(R *t, int i) { return &t[i]; }` keeps
  table base + constant index as two `addiu`s.
- Identical asm text in a unit is not independent: merely defining an unused asm inline
  changed another helper's register choice — keep unused helpers out of a unit.
- Large functions that need a NEW mechanism are the expensive ones (0x155830 took ~20
  runs to discover the non-inlining rule); the rest went in 2–6 runs. Overall 93 B/run.

- "12 smallest functions" is cheap in tokens (~166k) but can be tiny in bytes (1.5 KB in
  a 40 KB unit). Cap by a mix: finish the remaining small ones quickly, then spend the
  session on mid-sized and large functions — the progress number is bytes.
- Declaration order of LOOP variables matters even without initialisers (`Chara *c;
  int i;` vs the reverse swaps s0/s1) — the guide's "only with initialisers" note is too
  narrow.
- `if (n) { for (i = 0; i < n; i++) … }` gives the doubled `beqz`; a parameter copied to
  an s-register then `addiu +4` is the walking pointer itself (`*d++`);
  `andi tX, $zero, 1` + `or` in a bitfield store is just `b = 0` on an `s8 : 1` field;
  `andi 0xFFFF; xori 0xFFFF; sltu` after a call is `return f(i) != 0xFFFF;` with a
  `u16` return.
- A caller can depend on a callee that is only PARKED (0x17A840 needs the 98.3% C of
  0x17A530 as static): parked near-misses block their callers, so they are worth a
  second look when a caller is otherwise identical.

- Make a same-file callee `static` even when nothing is live across the call: if the code
  before the call merely avoids a register, the caller knows the callee's clobber set
  (0x1EC170: 13 bad → 0).
- Callee parameter types set argument LOAD ORDER: `u8` parameters load u8 globals in the
  original order, `int` parameters load them first and the handle last (0x1EE000: 57
  bad → 0). Shared prototypes must therefore keep the exact widths.
- `b +4; ld ra` lands on the first unconditional jump to the epilogue in source order —
  place an explicit `return;` (or `default: return;`) to move it. Compare spellings:
  `x > C` → `slti at, C+1; bnez`; `x <= C` → `slti at, C+1; beqz`; `x >= C` → `slti vN`.
- The "global read twice" residual (0x1EC600) reproduces only when several globals are
  reached through ONE base symbol — a hint that the original treats that work block
  (0x582950) as one struct; the harness rejects it because relocations then name another
  symbol. Open question for a later study: struct-typed work blocks vs splat's symbols.

- A `static` C function called by a function that is still asm in the same unit links
  fine (local symbol + `R_MIPS_26` relocations) — no workaround needed.
- Compiler runtime helpers (`__fixunssfdi` and other `__` names) must be named in
  `config/symbol_addrs.txt`; they cannot be declared under a `func_XXXXXXXX` name.
- Once a unit's pieces are known, its large functions go at ~410 B per run (3 of 3
  matched, 11 runs). CSE matches loads by base pointer: read through the same pointer
  the original used (`mv->f30`, not `o->m.f30`).
- A promotion session now costs ~300k tokens including 3 extra large functions; the
  staging copy route keeps the build agent and the staging agent from blocking each other.

- Working on a staging COPY of a unit that already exists in `src/` works: the copy keeps
  its `INCLUDE_ASM` lines, the harness accepts it, and it can replace the real file
  unchanged. This lets a harness-only agent extend a built unit without touching the build.
- New idioms (`docs/notes/batch17.md`): constants assigned in a switch with `daddiu` mean
  a `u8` local and `u8` return type; keep pad words in `int` locals (a `u16` re-masks
  before every test); where a `u8 *` base pointer is assigned decides where its
  `addiu %lo` lands; in a jump-table switch every case ends in `break`; two independent
  stores after a switch join come out in reverse source order; a 1-bit field needs
  `f->b = a != 0;`; clamp spellings `v < -K ? -K : v` and `v < K ? v : K` match,
  `v > K-1 ? K : v` does not.
- `opt_rebuildconditionals off` + `if (x == 0) on = 0; else on = 1; a = x == 0;` gives
  branches with both flags at the top — try it first on the parked 0x1EAAB0.

- Large functions in a unit whose pieces are NOT yet all known are slower: tu_00151020's
  first large-function pass gave ~83 B per run overall (vs ~360 B/run in Stage /
  im_manager), 3 of 5 matched. Expect the first large functions of a unit to be
  expensive and the later siblings cheap.
- New unsolved residual: a local vector copied from its `.data` template twice into the
  same slot (element-wise lwc1/swc1 AND block lq/sq) — likely MWCC aggregate-initialiser
  behaviour (tu_00151020 0x1589F0).
- VU0 helpers inside a NON-static inline function used twice are not inlined
  (`jal vu0Normalize`): write the block out, or make the wrapper `static inline`.
- Declaration order decides s-registers only for declarations with initialisers; a frame
  16 bytes too small with all offsets right means a local struct is bigger than assumed.

- im_manager went from 0 to 89% of its bytes in four staging sessions (batches 11, 12,
  14, 16): small functions → dependency chain → mid-sized → large/VU0. That sequence is
  the template for a unit.
- New idioms (`docs/notes/batch16.md`): an inline helper's value arguments are evaluated
  before its body (pass pointers and dereference in the body when the original reads
  some fields before a VU0 block and others after); an inline's own locals get one stack
  slot set per call (pass the caller's locals by pointer for a single pair);
  `(u64)` of a float in a GS macro is `jal __fixunssfdi` (func_00124A58);
  `m->f80[(u32)i + 2]` stops an `i*4` induction variable; compute a call's pointer
  argument in a statement before the call when the original loads it first.
- New open residual: an EE `max.s`/`min.s` clamp whose two instructions share one output
  register (0x223EB0) — MWCC inline asm cannot name an output twice.

- **Best session shape so far:** one unit whose structs/helpers are already pinned, 12
  functions in ascending size, hard cap → 12 of 12 matched (10 on first compile),
  ~387 B per run, under 200k tokens. Mid-sized functions (0x130–0x280) in a
  well-understood unit are the cheapest bytes in the project; prefer finishing units
  over opening new ones.
- New idioms (`docs/notes/batch14.md` §2): previous-element pointer as `&xs[i] - 1`
  (not `&xs[i - 1]`); sums computed in earlier branches' delay slots are locals assigned
  before the tests; in GS macro arguments `dsll32; dsrl32` = `u32` parameter,
  `dsll32; dsra32` = `int`; `lhu; bltz` before `cvt.s.w` = u16 converted through u32.

- Capped sessions work: batch 13 finished a promotion plus 10 attempted functions in
  ~350k tokens and reported cleanly. Keep caps of roughly "one promotion + 10–12
  functions" (real build) or "12 functions" (staging) per session.
- Making three callees `static` took their caller from 82.5% to 99% — when a large
  function is stuck in the 80s, check the linkage of its same-file callees first.
- MWCC computes inline-asm operand addresses in operand-list order, so a helper's
  operand list must follow the original (Sony's) order even if the text is renumbered.
- New open residuals: a missing `b join` after an inlined angle wrap stored straight to
  memory (MotionManager 0x17A530, 98.3%); a field the original reads twice where C
  merges the loads (tu_00332E20 0x335220).

- **Large functions are not slower per byte:** ~363 B per compile run for functions
  ≥ 0x350 (vs ~190 B/run for the small ones in the same batch), 1–8 runs each, when the
  unit's pieces are already solved. What works: start from a matched sibling's source;
  write shared inline predicates once (five predicates were ~60% of five functions);
  one whole-file compile per shared fix; `--variants` for ordering (120 declaration
  orders in one run); fix only the first differing region. m2c drafts help for plain
  control flow, not where static callees keep values in t-registers.
- So the order per unit is: small functions first (pins structs, helpers, predicates),
  then a large-function pass in the same unit — that is where the bytes are.
- Revert a speculative pragma that does not help at once: an unneeded
  `opt_rebuildconditionals off` silently broke another function later (it changes FPU
  colouring of float ternaries).
- Static leaf callees must have exactly the original's clobber set; a caller that keeps
  a0/a1/f12 live across calls forces a whole chain of callees to be static C first.
- The fabs sequence through fixed `$t1/$t2` (`mfc1 $t2; lui/ori $t1 0x7FFFFFFF; and;
  mtc1`) is an inline-asm helper (`fabs_bits` in `staging/im_manager.c`; also in
  DistantView 0x23B120 and 3 other functions) — move it to a shared header on promotion.
- The static-callee and pass-through checks did not rescue any of Stage's 5 parked
  functions; pure colouring residuals remain the main unsolved class.

- **Usage limit hit again (2026-11-22)** with only 2 agents, after ~10 long agent
  sessions in one 5-hour window (each used 400–600k tokens). Two agents at a time is not
  enough of a brake on its own: also cap the work per agent (shorter target lists, ask
  for the report earlier) so sessions end around 300k tokens, and prefer one long-lived
  build agent plus one staging agent rather than back-to-back relaunches.

- **VU0 in the real build:** 21 attempted, 16 matched; in the parked ones the VU0 blocks
  were exact and only the surrounding C differed. Operand-register swaps were fixed each
  time by a local pointer for one operand. `abs.s` / `min.s` / `max.s` come from
  one-instruction asm helpers in the same style (`abs.s` needs `__volatile__`; never
  `__fabsf()`).
- A shared helper can be subtly wrong and still match its first users (`vu0InnerProduct`):
  when a helper is changed, re-run every unit and staging file that includes it (done:
  all pass).
- Heredocs in the Bash tool lose `
` / `\` escapes — write files containing asm
  strings or backslashes with the Write tool, not a heredoc.
- Budget reality: one real-build session = ~27 mechanical promotions + ~21 attempted
  functions. Backlog lists must be sized to that; unattempted items roll forward.

- **A static callee changes the caller's register allocation, not only reloads**
  (symptom: ours is one register lower everywhere). Two "pure register colouring"
  residuals were really (a) a callee that must be `static` and defined earlier, and
  (b) pass-through parameters (the original loads into a3 because a0–a2 hold parameters
  it forwards). Check both before parking a colouring residual — this may reopen
  earlier parked functions.
- `#pragma opt_propagation off` around one function reproduces the unfolded loop guard
  (Stage 0x193AB0) — retry ObjAction's parked 0x2BB4A0 / 0x2BA650 / 0x2BA400 with it.
- `opt_rebuildconditionals off` is common: 6 functions in Stage/im_manager alone.
- 5-byte tables that the original does not merge are `static const u8 t[5]`, not strings.
- Small functions are plentiful but light: Stage's 60 matched functions are only 47% of
  its bytes, im_manager's 52 only 24%. Bytes — the progress metric — sit in the large
  functions, so a large-function pass is needed to move the number.

- **The VU0 recipe works cold:** an agent that did not develop it recognised every COP2
  block from `vu0_study.md` §6 at first sight, and every `include/vu0.h` helper matched
  byte-exact as written, first time (21 COP2 functions; no new helper; no operand
  steering needed). VU0 functions cost the same as plain ones (2.5 vs 2.3 runs each).
  → VU0 is no longer a reason to defer a unit.
- Pin callee parameter widths before tuning callers: one wrong width (`u16 id` in
  func_00156EB0) broke 3 matched functions at once.
- New idioms (examples in `docs/notes/batch9.md` §4): `return r;` with `r` uninitialised
  gives the early-return layout with no v0 set; several 1-bit stores sharing
  `andi tN, zero, 1` come from an inline with an int value parameter called with 0;
  `(f32)` of a u8 gives the unsigned sequence, `(f32)(int)` the plain one;
  `x = a; x += K;` keeps the operand order `x = a + K` swaps; `sizeof(T)/sizeof(T[0])`
  loop bound gives `b test` + `sltiu`; a callee must be `static` when its caller keeps
  t0–t3 live across the call.
- What is left in a unit after one session is its large functions (≥ 0x350 B): those
  need a different rhythm (m2c control flow first, more runs each). Plan a "large
  functions" pass per unit rather than mixing them with small ones.

- **A "register swap" can be a missing call argument:** a constant loaded into an
  argument register for a compare right before a call is that call's argument
  (`if (x == 5) f(s, 5);`). Two functions parked as colouring-only matched once the
  argument was added — check this before parking a colouring residual.
- New idioms in guide §6: static callees keep `v0` too; rolled constant-count loop →
  `#pragma opt_unroll_loops off` around the function; loads hoisted out of a loop only
  from a `const` table; a byte read twice with nothing between → `volatile` global;
  `xor x,x,$zero; sltiu 1` is a written-out `(x == 0)`.
- Low-VU0 integer units go fast: saveload was 37 of 38 in one session, 44 of 51 new
  functions within 2 runs. Remaining residual class is instruction scheduling of
  stores/loads (saveload 0x3205E0, StateConfig 0x1EAAB0) — park on sight.

- **VU0 recipe:** GCC-style `__asm__ __volatile__` inside a `static inline` function with
  `void *` parameters (destination first, Sony order), asm text starting with
  `".set noreorder
"` and ending with `".set reorder
"`. No pragma, no flag. Inside
  such a block MWCC neither schedules, nor inserts the `mfc1` hazard nop, nor folds
  offsets. Without the closing `.set reorder` the mode leaks into the following C.
  A macro instead of an inline function breaks operand registers; never nest one helper
  call inside another's arguments (the inner one becomes a `jal`).
- **Size of VU0:** 588 of 4,974 game functions (601 KB = 27.2% of game-code bytes) use
  COP2; 33 helper templates cover 98.4% of the COP2 instructions. Attemptable now:
  class A 470 functions / 456 KB (only proven helpers), B 45 / 45 KB, C 41 / 67 KB;
  class D 32 / 34 KB (C instructions inside a block — still open, park). Plus 156
  non-COP2 functions that contain the same `lq $a2 / sq $a2` copy: an adjacent
  `lq $a2 / sq $a2` pair is always `vu0CopyVector`.
- The earlier "skip VU0" rule is obsolete once guide §7 is rewritten; unit choice no
  longer needs to avoid VU0-heavy units (prefer units with many class-A functions).

- **`--data` checks data contents, not the spacing between C data items.** ObjAction's
  two `static const u8 t[4]` tables were packed 4 bytes apart where the original has 8 →
  build 16 bytes short although the harness was clean (fixed with `t[5]`). Symptom
  "16 bytes short, first difference at `_start+0x11C`" is in guide §3.4.
- `rodata_range.py` still gets range ends wrong without real item sizes (hand-correct
  per guide §5). Open tool work: item sizes in `rodata_range.py`; section-layout
  simulation in `mwcc_try.py --data`.
- Header moves cost time because every affected unit must be re-verified — still worth
  it; prototype conflicts settled this batch: `int func_002BB320(int)`,
  `func_002081B0(int id)`, `ObjNode.id` is `u32`.
- New open residual: a global re-read after an inline helper call (DistantView 0x23AC90,
  ObjAction 0x2BA400 part 3) — not fixed by any `opt_*` pragma tried.

- **The game was NOT built with one setting everywhere.** `SecretsScene.c` (at least
  func_001FA5E0) needs `#pragma opt_rebuildconditionals off`: with it a plain
  `if (c) i = 0; else i = 1;` keeps its branches. It is not global (on the command line it
  breaks 10 matched functions). Recognise it: one compare-and-branch followed by two arms
  loading 0 and 1 — default MWCC never emits that. 153 candidate sites in 55 units.
  Pragmas apply to the calling function (no effect on an inlined helper).
- **Switch join with `andi` in the delay slot — solved:** add a seemingly redundant
  `default: k = a; break;` that copies the int back into the u8. Recognise it: default arm
  is `b join; nop` and the join is `b next; andi rX,rY,0xFF` (49 such shapes in 24 units,
  untested beyond 2). Related: a `u8` parameter makes every caller mask the argument in
  the `jal` delay slot — use an `int` parameter and `switch ((u8)a)` when callers don't.
- Still open after the study (park on sight, don't spend runs): the unfolded loop guard
  (exists only in 3 ObjAction functions — leave parked); unused stack-frame space /
  4-byte slot at the start of its 16-byte area (likely a leftover 64-bit temp spill);
  pure register colouring (no pragma changes it); GS-macro OR order; the 16-byte copy
  through a2 (it is Sony's `sceVu0CopyVector` inline asm → belongs to the VU0 study).

- **VU0 share varies a lot by unit:** StgTexture had 55% of its bytes in VU0 functions,
  so only 40% of the unit was reachable. Until the VU0 study is done, check
  `funcasm.py --unit` before choosing a unit and prefer low-VU0 ones; the VU0 study
  gains priority as integer-only units run out.
- Prototype drift keeps happening between staging files and the build (e.g.
  `func_002BB320` `u8` vs `int`; `func_00118BC0`; `func_00102FD0`). Promotion must
  re-check every unit with `--data` after header merges (it does).
- New idioms from batch 6 are already in guide §6 (K&R/no-prototype static callee,
  `x != 0` on `u8` re-masks, empty `case` labels force a jump table, `(a << 1) + b`
  operand order, `SPR()` / `PKT32` / `PKT64` macros).

- **Batch 5:** the match rate dropped (49 of 62) on units with larger functions. Two
  recurring residual patterns ate ~32 runs: (1) a `for (j = const; j < global; j++)` loop
  where the original keeps the guard and recomputes `j*3`/`j*4` each pass while our
  build folds/strength-reduces it (3 ObjAction functions; `#pragma opt_propagation off` +
  `opt_strength_reduction off` fixes one but worsens the others); (2) a switch join where
  the original has the `andi` in the branch delay slot. These need a focused compiler
  study, not more per-function attempts → park them at first sight.
- Bulk permutation pays: all declaration/statement orders in one `--variants` run (24–48
  variants) matched three functions in one run each. Keep variant delimiters that cannot
  collide with C.
- New idioms (examples in `docs/notes/batch5.md`): `1U << (n % 8)` vs `1 << …`; a `u8`
  local's range carries into inline helpers (`/8` → `srl`); `x==0 || x==1` merges to
  `sltiu 2` — use `switch` with two cases to keep the chain; u8 argument masking depends
  on the callee prototype; `a = c ? a : !a;` tail form; chained stores to separate
  lui-addressed globals store the left side first (a swap shows as `MATCH*`).
- Running total of functions that resisted matching (parked/nonmatching, excluding VU0):
  about 20 of ~310 attempted. Their patterns repeat, so they are a research target.

- Promotion is cheap when scripted (6 units, 49 functions in one agent pass) — the
  staging route costs little. `cc.py` refuses a unit that emits rodata without a range,
  so set each unit's range before building.
- Identical declarations drifted between units within three batches (three prototype
  conflicts). Rule: when a second unit needs a declaration it moves to a header at once.

- **Batch 4:** ~60 of 87 functions matched on first compile; almost all remaining cost was
  register-colouring residuals in a handful of functions (two never matched after ~10
  runs each). Generating 6–12 variants per run from a template is the workable method;
  a permuter remains the main missing tool. More `-O4,p` evidence (0x1C5200).
- A harness-only agent broke mid-batch when the build agent changed `include/linkdata.h`
  (new prototype conflicting with a local `extern`). Tell staging agents that shared
  headers can change under them and that the header wins.
- New idioms (examples in `docs/notes/batch4.md`): bound spelling (`>= N` vs `> N-1`)
  picks the compare register; block-scoped `T *const p = &global;` places the address
  load at that block; an inline helper with a `u32` index / `u8` return changes index
  scaling and boolean materialisation; write `t *= x; r = 255 - t;` to stop `msub.s`
  fusion; original `MIN` is probably `a > b ? b : a`; chained assignments store
  right-to-left; `for (p = D, i = 0; …)` vs `for (i = 0, p = D; …)` swaps saved registers.
- Shared types found: `SeBank` (0x24), `SeQueue` at 0x59AAB8 (global), unit array at
  0x4E5BE0 (0x88-byte slots), `Chara` 0x630 × 143 at 0x484350, `ModelInst2` (0x220),
  `MdlRes` (0x150 × 64), texture upload `func_001077D0` (7 args).

- **Batch 3:** plain integer code runs at ~1.3 functions per harness run (ev_config: 33 of
  47 matched on first compile). **VU0 inline-asm code cost ~20 runs for 0 matches** —
  two unsolved blockers: MWCC inserts a nop between `mfc1` and `qmtc2.ni` inside asm
  blocks, and folds address offsets into asm operands unless `#pragma peephole off`.
  Rule until a focused VU0 study is done: **skip any function using lqc2/sqc2/qmtc2/
  qmfc2/vcallms/v-ops** (leave as INCLUDE_ASM, no attempts).
- New idioms (examples in `docs/notes/batch3.md` §2): make a same-file callee `static`
  when the caller does not reload a0 after calling it; booleans as
  `int r = 0; if (c) r = 1; return r;` with r declared first; `x |= A; x |= B;` as two
  statements; `&((T *)S.arr)[i]` to get the member offset folded into `%lo`; `u16` return
  type adds `andi`; first-declared local gets the highest stack slot; 4-byte bss reached
  via `lui` → `extern T *D_X[];` used as `[0]`; `1.0f - 0.8f` for a one-ulp-off constant.
- Guide/tool defects found by the first cold run of the guide are listed (ranked) in
  `docs/notes/batch3.md` §5 — being fixed by the promotion agent.

- **Batch 2:** ~60% of harness runs went to register/schedule-only diffs in 5 functions;
  testing 4–8 variants per compile keeps that affordable. VU0 inline-asm functions are a
  time sink — park them at once (MWCC optimises inside `asm {}`; needs its own study).
- First evidence for `-O4,p` over `-O3,p`: two StateDemo functions (0x1C5F10, 0x1C6010)
  match only with `-O4,p`. `-inline auto` wrong again (breaks 5).
- New idioms (examples in `docs/notes/batch2.md`): `T *const r = &global;` keeps an
  address in one register; `for (i = 0, p = D; …)` ≠ `p = D; for (…)`; `a && (b && c)` ≠
  `a && b && c`; write float compares in instruction order; statement order picks temp
  registers; small globals reached via `lui` must be declared as incomplete arrays (plain
  `extern int` goes gp-relative); stack args 9+ are stored with `sd`;
  `__attribute__((aligned(16)))` gives single `lq`/`sq` copies.
- Shared types to put in headers when promoting: generic model/instance structs (pilot's
  HorseModel 0x30 / HorseInst 0x170 are also FlagModel's — rename neutrally), `PackHeader`,
  scene struct 0x582DE0, Camera 0x5F31A0, game-state block 0x4DEAB0, `fminf` inline helper,
  scratchpad RNG at 0x7000015C, `SCE_GS_SET_SCISSOR`, GS_X/GS_Y.
- Do not run two agents in the real build at once (shared `build/`, `config/units.csv`):
  one works in the build, the other harness-only in `staging/`, then a promotion step.

- **Pilot 1 (decomp procedure):** 14 of 23 small functions matched on first compile; most
  retries were register/schedule-only diffs in 5 functions. Throughput estimate per Opus
  session (integer code): 30–40 small (<0x80 B), 12–20 medium, 3–6 large; ~5–10 KB.
- The harness masks relocated fields and does **not** check data bytes (a wrong string
  literal still showed MATCH). "Done" must include a data check — prototype
  `scratch_pilot/objdata.py`, to be folded into the harness as `--data`.
- `#pragma divbyzerocheck on` (or `-flag divbyzerocheck`) is needed — very likely
  game-wide (1,274 checked divisions in the ELF). `-inline auto` is wrong (default inline
  only). Char is probably signed (default). `-O3,p` vs `-O4,p` and enum size still open.
- Key MWCC idioms (full list with examples in `docs/notes/pilot1.md`): switch compare
  chains are emitted in reverse case order; local declaration order picks s-registers;
  write unsigned range tests literally; never add NOPs by hand; `long` is 64-bit;
  `__FILE__` is the basename so files must keep original names and line numbers literal.
- Data rule: one rodata section per literal, align 16 if ≥16 bytes else 8;
  data-initialiser strings first, then function literals by first use, duplicates merged.
- Wanted tooling (ranked): harness `--data` + diff-only mode + `-I`; disassembly view
  with resolved branch targets and gp/`lui` addresses; gp/abs reference finder;
  decomp-permuter with MWCC for register-only diffs; shared header (loader prototype,
  `FileState`, pad struct at 0x43FA4C with ~50 inlined uses, `SCE_GS_SET_*`).
- Order of attack: small named state/manager/model units first; units with jump tables or
  float constants once data placement works; VU0/float-heavy code and library islands last.

- Unit boundaries: only compiler switches and differently-named neighbours are certain.
  Most cuts are "safe to split the build at" but not proven real file borders — treat
  unit names without a `__FILE__` string as placeholders, and expect to merge units later.
- Each object's data/rodata/sdata/bss follows text link order (verified on the 8 Sony
  libs and all 47 `__FILE__` strings) — use this to place C-emitted data.

- The ELF's "MW MIPS C Compiler (2.4.1.01)" string is written by the **linker**, not the
  compiler — it says nothing about the compiler build.
- Game code has no tail calls and no branch-likely instructions → needs the two `-flag`s.
  Default small-data threshold (8 bytes) is right: `extern`s must be declared with the
  correct size or gp-relative vs `lui` access comes out wrong.
- wibo on the 9p mount is ~15x slower than in `/tmp`; the harness copies the compiler
  to `/tmp/mwcc_cc` first. The project build should do the same.
- Still open (no sample distinguishes them): `-O3,p` vs `-O4,p`, `-inline` setting, char
  signedness, enum size.

- splat 0.50.1 lists symbols in `undefined_*_auto.txt` that the asm itself defines; this
  silently makes them absolute (non-shiftable). `configure.py` strips them.
- EE `cvt.w.s` must be written as `trunc.w.s` for gas (`configure.py` rewrites 1,231).
- 283 `vsqrt` stay `.word` (game encoding 0x4A0503BD differs from gas's) — needs a macro
  before m2c can read those functions.
- `.gitignore` pattern `SLUS_*` also hid `config/SLUS_214.62.yaml`; fixed with a negation.
  Always check `git status` for expected new files after an agent finishes.
- Known non-shiftable leftovers (matter only once C replaces asm): ~60 `lui` halves that
  MWCC saves to the stack and reloads (cannot be auto-paired), 237 raw data words inside
  the image range (unchecked), `D_615000` heap-start marker.
- No 3-operand `multu` in this game, so the rabbitizer gap does not matter here.

- **Usage limit (2026-11-21):** three heavy Opus agents at once (after two earlier ones)
  hit the 5-hour usage limit and all three died mid-task. From now on run **2 agents at
  a time**, give them narrower tasks, and tell them to keep bulk output (disassembly,
  dumps) out of their context by using scripts that print summaries. Interrupted agents
  can be resumed with SendMessage; their partial files are checkpoint-committed.

- Debian's stock mips binutils handle R5900 fine (`-march=r5900`); no custom build needed.
- rabbitizer 1.16.2 cannot decode EE 3-operand `multu rd,rs,rt` → such functions come out
  as `.word` (bytes still match, just unreadable). Watch for it; may need a workaround.
- `/work` is a 9p mount of C:\ — old 32-bit tools may fail `stat()` (EOVERFLOW) there;
  if a compiler misbehaves, compile under `/tmp` in the container or use a Docker volume.
- gas adds R5900 short-loop NOPs only in `.set reorder` mode; splat output is noreorder (safe).
- Whole-file rebuild recipe (from sly1): split as `[0, databin, elf_header]` + code
  segment + databin trailer, link with splat's script, `objcopy -O binary`, compare sha1.
- Reference MWCC PS2 project: Persona 4 decomp (MWCCPS2 3.0.1 via wibo, `mwccgap` for
  INCLUDE_ASM, splat `compiler: MWCCPS2`).
- Promotions: if every data item in a range has only C users (`refs.py` on each item and
  its neighbours) and the harness says data OK, set all data ranges before the first
  configure — the build passed first try. When a header widens a callee parameter
  (u8 → int) the mask moves up to the next caller: fix the wrapper's parameter, then
  re-check every caller of that wrapper.
- Store-blast set-up functions (long runs of field stores from small inline commands,
  batch 56): the position-based diff score is misleading (10–50% for a nearly right
  order). Decode both sides into a list of stores and compare the lists. Statement order
  = records sorted by where their LAST store appears in the original. A scan that flags
  "pragma candidates" only finds places to look — check the label addresses by hand
  before spending runs (all four flagged functions needed no pragma).
- Batch 58: `MATCH*` on a store blast = two stores swapped — `tools/store_decode.py`
  shows which. Always include the natural (source) order among the variants, not only
  orders read off the schedule (0x2A3A10 matched only in natural order). A caller's
  register choice can depend on its callees being static C (0x2A6680 needed 0x29DB30,
  0x2A3A10 and 0x29DAD0 static): test that cheaply with a variant that calls
  already-matched static leaves before decompiling the callees. MWCC emits a function's
  string literals first (in order of first use), then its jump table — one scratch
  compile of the rodata order shows which single function really blocks a range.
- From-scratch staging units (batches 57 / 59 / 61): 24–30 small functions per session,
  7–16 match on the first compile, the rest come from `--variants` files with 5–7 forms
  each. Set parameter widths from each callee's entry code (`sb` / `andi` = u8, `sw` =
  int). For 1–3-instruction misses change the expression or branch structure, not the
  declaration order. A `volatile` member / store keeps a re-read or a store the
  optimiser would drop. Remaining parked functions are almost all register assignment.

- **Checkpoint after batch 64 (2026-11-28).** (1) Light-Fable mode works: agents
  verified and committed through the scripts without a single failed or wrong commit, and
  promotions with `tools/promote.py` are mechanical (25 minutes, ~250k tokens, built OK at
  the first `ninja` each time). (2) From-scratch staging units stay the best yield: 27 of
  31 in one batch for SceneMugenSel (23 of 26 drafts matched at the first compile) — a
  sibling of units already done is cheap; open siblings in a row (SceneStageSel,
  SceneCharaSel). (3) Type conflicts named by staging notes were all type-only — they
  never changed code; settle them at promotion, do not fear them. (4) Staging files must
  not reuse names that shared headers use (promotion renames). (5) Nothing checks the
  parked `nonmatching/` files: two had not compiled for many batches → queue item 67 adds
  `tools/check_parked.sh` (report-only). (6) The `.data` template double copy now has
  four known members → study in queue item 68. New residual kind: inline sprite-block
  scheduling (ScenePreBattle 0x2D1A40) — study candidate. (7) Multi-part functions match
  fastest with generated variant combinations (one dictionary per part) → item 67 makes
  it `tools/gen_variants.py`.

- **Checkpoint after batch 68 (2026-11-29).** (1) **Variant templates make large
  functions cheap**: with `tools/gen_variants.py` three large ScenePreBattle functions
  matched in 9 runs, four more (StateShop, StateBattle) in 1–2 runs each. Large
  functions of open units are no longer something to postpone — every large function is
  written as a template from the first draft (agent brief §5). (2) **Studies keep paying**:
  the template double copy (parked on sight since batch 15) is a union copied member by
  member; 5 functions at once, ~10 more members known. One recurring class → one study.
  (3) A report-only parked-file check found 6 of 78 parked attempts broken (one had its
  whole body commented out since batch 42): parked files rot unless checked — the
  real-build agent now runs `tools/check_parked.sh` after header changes. (4) The
  header clean-up of one unit (56 prototypes) was mechanical and changed no code;
  `tools/local_protos.py` gives the worklist for the next one. (5) A harness agent can be
  hit by the real-build agent's `configure.py` rewriting `asm/` — copy the unit's asm to
  scratch first (brief). (6) A study batch needs `tools/commit_batch.sh study` (no unit
  file to check) — worked as written.

- **Checkpoint after batch 72 (2026-11-29).** (1) Templates hold up: batch 71 did 8
  large functions (13,504 bytes) with nothing parked, 2–7 runs each; the misses were
  structural (shared return blocks, static callees, declaration order), not register
  noise. A 0xBD0 phase switch placed 522 stores at the first compile once the commands
  were written in the order of each case's last store. (2) From-scratch units of *new
  families* yield less than siblings: SceneCharaSel 16/25 and StatePreBattle 18/27 (the
  small half plus one large) against 27/31 and 29/38 for the two before — what is left
  in each new unit is 6–9 large / VU0 functions, so real-build batches of large functions
  are now where the bytes are. (3) The remaining parked functions of the new units are
  95–99% exact and fall into two classes: load / argument issue order (→ study, queue
  item 76) and register colouring. (4) A queue item must not call a function "cheap"
  from a scan hit alone — give its size (0x14EAC0 was 0x9D0 VU0). (5) Harness agents
  needed a scratch stub for every large function still held as a placeholder comment →
  `mwcc_try.py` fix in item 73. (6) Ownership of a shared work block shows up only when
  the owning unit is written (`D_005C1B04`): the defining unit's type wins at promotion,
  a caller that stops matching keeps a local declaration. (7) No VU0 function has been
  attempted in the six newest units — a VU0 pilot is the next unexplored area (backlog).

- **Checkpoint after batch 76 (2026-11-29).** (1) **Second study, second class solved**:
  MWCC folds every once-assigned local into its use, so only a volatile read or a
  twice-assigned local pins which of two independent chains is issued first — 4 parked
  functions (95–97%) matched at once, more candidates listed. Studies remain the best
  use of the harness lane whenever a class has 3+ members. (2) **When siblings fail the
  same way, stop**: batch 75 spent 36 runs on three StateShop siblings with no match;
  the cause was a type question (cast view vs direct members of the game state), not a
  spelling — the brief now says to stop after the second and write down the suspected
  common cause. (3) **The harness can be wrong in the safe direction**: MATCH* on three
  true matches came from HI16/LO16 pairing in `mwcc_try.py`; an agent proved it by
  linking with GNU ld. The sha1 of the real build stays the only judge. (4) One struct
  per State unit `.bss`. (5) Small "NEEDS FABLE: yes" decisions do not need a full
  checkpoint: write the decision into the queue item that will act on it and commit only
  `docs/queue.md` (playbook §2). (6) Real-build agents often commit twice; the queue
  item is ticked at the first commit while the agent is still working — launch the
  lane's next item only after the agent's report (playbook §2). (7) First-pass yield by
  unit family so far: sibling select screens 85–90% of functions, new families 55–65%
  (the small half); what remains everywhere is large, VU0 and register-colouring work.
- **Checkpoint after batch 80 (2026-11-30).** Interval 77–80: 18.794% → 19.678%
  (+0.884%), 1.78M agent tokens, four commits, own verify equal to the last agent commit.
  (1) **A direct member and a cast view of a global are different code** (even a cast to
  the same type), and the original mixes both in one function: direct folds offsets into
  `%lo` and its stores force no reloads; a view keeps the offsets and its stores make
  other reads reload. So a unit's view is never replaced as a clean-up, only per
  function (brief §5). (2) **VU0 is no longer a blocker class**: the `vu0.h` forms were
  exact at the first compile in three new units; the ~12 waiting VU0 functions are
  ordinary large work with three rules (call at depth 1, the include, same-unit
  callees). (3) **A caller can depend on its callee being static C** (argument register
  kept across the call): then the callee is the prerequisite, not more runs on the
  caller. (4) **Applying a solved rule to "candidates" from a scan paid nothing** (batch
  79 part 3: 0 of 5; the functions were not that class) while the retries that had a
  *new, tested idea* paid 2 of 5 — queue a retry only with a test that showed the idea
  on that function, and keep the lower cap. Batch 79 was the dearest batch (555k tokens,
  55 minutes) for +2 functions. (5) Promotions and first-compile page templates are the
  cheapest progress (batch 77: +20 functions for 338k tokens). (6) Harness agents
  snapshot `include/` while a real-build agent edits headers (brief §5). (7) The largest
  open class is still "two live values, registers swapped" — it is in four of the five
  newest parks; batch 84 is the study.
- **Checkpoint after batch 84 (2026-11-30).** Interval 81–84: 19.678% → 21.149%
  (+1.471%, the best interval so far), 1.93M agent tokens, own verify equal to the last
  agent commit. (1) **From-scratch unit → promotion in the next real-build batch is the
  best-paying pattern**: StateTreasures and Weapon gave 39 functions, both promoted
  without a code change (the harness numbers were exact), Weapon complete. Keep one
  from-scratch unit in the harness lane per pair while named units last. (2) **Third
  study, a rule again, but a smaller class than estimated**: the later-defined of two
  live values gets the lower register (four fixes); about 12 parked functions fit the
  strict shape, not 25, and the two main members stay open (the value to rank first
  feeds the block's branch; a constant assignment in the block). Estimate a class from a
  scan, not from the notes' wording. (3) **Static linkage decides callers**: three more
  functions matched only once their same-unit callee was static C (0x2D7320, 0x2D78C0,
  Weapon 0x16C7B0) — linkage is checked for every function with no outside caller.
  (4) **A large function under 70% after 6 runs is a structure problem**: batch 83 used
  12 runs each on two functions that parked (43.4%, 97.7%) and was the dearest batch
  (600k tokens); the brief now says to park the low one at 6. (5) A shared prototype is
  widened only if every caller still matches (`func_0014FBE0`: `u8` broke effect.c).
  (6) Prepared-but-not-started is a good way to end a batch: batch 83 left the
  `case_stores.py` command and control flow of 0x2ADEE0 in its notes for batch 85.
- **Checkpoint after batch 88 (2026-11-30).** Interval 85–88: 21.149% → 22.338%
  (+1.189%), about 2.3M agent tokens, own verify equal to the last agent commit. The
  chat as a whole (batches 77–88, three intervals): 18.794% → 22.338%, +97 functions
  and 4 C units in the build, about 6.0M agent tokens. (1) **The file map's unit rows can be too narrow**: MiniMap was
  25 functions, not 21 — the harness agent found it from data use, the build confirmed
  it. It also made that batch the dearest so far (810k tokens); the brief now asks for
  the boundary check before drafting. (2) **Prototypes decide a caller's argument load
  order** (an `(int)`-cast pointer is evaluated first; `u8` for a pass-through byte) —
  a new, untried explanation for parked callers with scrambled argument loads (study
  candidate in the backlog). (3) **Per-function pragmas match loops that plain C does
  not** (three in StgAmbient): the loop shape is per function in the original too; batch
  90 asks what source construct that is. (4) A prepared draft pays: 0x2ADEE0 (5,184
  bytes) matched in 4 runs. (5) The "try the shared declaration, keep it only if nothing
  else changes" decision was right a third time (sized arrays in types.h: adopted).
  (6) A usage-limit cut-off in the middle of a pair cost nothing: both agents were
  resumed with `SendMessage` and finished normally (playbook §5). (7) Named units are
  nearly used up (ItemModel and font are the last); the from-scratch lane moves to the
  unnamed `tu_*` units next to finished ones.
- **Checkpoint after batch 92 (2026-12-05).** Interval 89–92: 22.338% → 22.894%
  (+0.556%) in the build, ItemModel complete in staging (+0.47% waiting). (1) A study of
  one mismatch class paid again, and more than any before: the loop study gave a rule
  (enum-typed counter; int / u32 conversions) that removed every loop pragma and applies
  to ~25 functions still to be written. Per-function pragmas that "work" are a sign of a
  source construct not yet found — queue a study, do not spread the pragma. (2) A
  `MATCH*` in the harness was a real miss once more (two swapped byte stores); only the
  sha1 gate caught it — the gate stays the judge. (3) The one wrong commit of light-Fable
  mode (foreign staged renames in batch 90's commit) came from a local git hook, not
  from an agent or the script; the fix went to the next real-build item as a queue
  decision, which is the right size of response. (4) `static` is evidence-driven both
  ways: MiniMap 0x219F60 needed two callees static, ItemModel's func_00254FD0 must stay
  global. (5) One interval of 4 batches is about one 5-hour usage window with the main
  session on Fable; the limit cut the second pair off and resuming with "finish what is
  in hand, start nothing new" closed the round in minutes. (6) Next study: register webs
  (a variable reused by several loops is coloured before a single-use one) — the largest
  parked class.
- **Checkpoint after batch 96 (2026-12-06).** Interval 93–96: 22.894% → 24.030%
  (+1.136%, +38 functions, 66 → 69 units) for about 1.16M agent tokens — the best
  interval per token so far. (1) Three promotions without a code change again
  (ItemModel, font, tu_0021DBE0): from-scratch unit → promotion stays the base of the
  plan. (2) The third study in a row that paid: the register-numbering rule solved four
  parked functions at once, corrected two earlier notes (batch 84: declaration order
  does matter for real variables; batch 91's note on 0x2E0BD0) and names the next
  candidates. A parked class is worth a study as soon as it has 3+ members. (3) The file
  map's unit boundaries are wrong often enough (font.c was 6 functions short; two
  "units" were one) that every from-scratch item must check them first — the harness
  agent's evidence plus the sha1 gate at promotion settled both without the main
  session reading code. (4) Large VU0 functions taken to 6 runs each ended at 60% twice
  (MiniMap 0x218550 / 0x21CC70): a large function below 70% after 3 runs is now parked
  at once (agent brief). (5) A matched caller can prove a callee's prototype: StgAmbient
  0x21FE00 matched only when the asm callee func_0021EB30 got its second argument.
  (6) A PC crash during a pair cost little: Docker restarted, both agents resumed from
  their transcripts with `SendMessage`, the commit script had left no half commit.
  (7) Next study: header prototypes and the order of argument loads (item 102).
- **Checkpoint after batch 100 (2026-12-06).** Interval 97–100: 24.030% → 24.829%
  (+0.799%, +26 functions, 69 → 70 units) plus 18 matched functions waiting in staging
  (+0.31%), for about 0.86M agent tokens. (1) A function can prove a unit boundary:
  0x304AB0 matches only with a leaf of the "previous unit" defined above it in the same
  file (an argument register kept across the call), so three file-map units are one
  file; the same kind of evidence (static callees that never write `v0`) took MiniMap
  0x21CC70 from 60% to 96%. Linkage and file membership of callees are part of a
  function's match — check them before spelling variants. (2) The register-numbering
  rule of batch 96 stops at compiler values (CSE'd sums, hoisted values): nine parked
  functions are in that class, so it is the next study (item 102); the argument-load
  study moved to the backlog (one known member). (3) A real-build agent stopped after
  its fixed parts because its context was compacted once (batch 99, a third of the
  usual cost, three large functions untouched): the brief now says that "as budget
  allows" is the main part of a batch and a compaction is no reason to stop. (4) Both
  from-scratch units of the interval had correct file-map boundaries; checking them
  cost little and stays in every item. (5) A sibling unit of a finished one matched
  18 / 18 (tu_00234E40 next to effect.c).
- **Checkpoint after batch 104 (2026-12-06).** Interval 101–104: 24.829% → 25.643%
  (+0.814%, +35 functions, 70 → 71 units) plus 43 matched functions waiting in staging
  (+0.38%), for about 0.91M agent tokens. The sitting (97–104, two intervals): +1.613%,
  +61 functions, about 1.77M agent tokens, no cut-off. (1) Merging three file-map units
  into one on the evidence of a single function paid at once: the merged unit built
  identical at the first try, the blocked function matched, and the unit's front gave
  43 functions in one harness batch (static callees above their callers are part of the
  match). Look for the same evidence at every low-confidence boundary. (2) The fourth
  study in a row that paid, but less (2 functions): the numbering rule is now precise
  (copied locals vs. the rest), and seven members turned out to be other problems
  (missing static callees, data labels, code order). Its best find came from the scan
  step, not from the member list — every study gets a scan step. (3) Agents treat about
  250 tool calls as the size of a batch. A real-build item's fixed parts plus two or
  three large functions fill that; entries further down an "as budget allows" list are
  not reached (ScenePreBattle 0x2CDBF0 and SceneCharaSel 0x2AC6E0 were deferred by three
  batches in a row). An entry deferred twice goes to the top of the next item or back
  to the backlog. (4) The queue text was wrong once ("19 C functions" was the count of
  `INCLUDE_ASM` lines): take such numbers from `mwcc_try.py`'s N / N line. Both agents
  noticed and worked from the file. (5) The original's stack frame holes give the
  locals' real sizes — a lead for parked functions with frame offsets off by 4 or 8.
  (6) Next study: the 4 × 4 matrix copy from a `.data` template (item 108); it blocks
  about 2,000 instructions in four functions of C units.

- **Checkpoint after batch 108 (2026-12-07).** (1) A harness agent's boundary check can
  find a whole source file: batch 106 showed that a callee must be `static` for its
  callers to match, so every caller's unit is in that file; `.bss` / `.sbss` in reverse
  text order across file-map units and a table mixing units confirmed it. The merge of
  24 units (201 functions) matched at the first build (batch 107: first the merge alone
  with an unchanged progress number, then the new functions). The file map's "low"
  rows are often pieces of one file — check with these three signs before opening a
  `tu_*` unit. (2) A merged unit turns many small asm units into one open unit with
  shared types: its untouched functions go to the harness lane in groups of 40–50
  small functions, each promoted by the next real-build item. (3) Two harness items
  that write the same staging file must not follow each other directly — put another
  unit between them so that no lane waits for the other's promotion. (4) The matrix
  study (batch 108) solved its class in 2 harness runs after miniatures: MWCC treats
  every object of 16+ bytes as 16-aligned and copies a 4-aligned array member at offset
  16 / 32 / 48 word by word. (5) A tool that drafts code can be wrong
  (`tools/case_stores.py` gave a case block the values of the block above it): a first
  run far below expectation is a reason to check the tool. (6) "As budget allows"
  entries were again not reached (Field 0x18DE30, ScenePreBattle 0x2D0970); they stand
  first in such lists now.

- **Checkpoint after batch 112 (2026-12-07).** (1) Groups of 40–50 small functions of an
  open unit are the cheapest work so far: batch 110 matched 48 of 48 for 206k tokens and
  batch 111 promoted them without a code change. (2) The main session called two
  functions "twin" / "stamp" from a study's and a batch's side remarks (tu_002BBF00
  0x2C04C0, tu_00236970 0x2391A0); both were wrong and the agent lost time finding
  out. Write "twin" into an item only when a notes file shows it with a diff or a
  shared template; otherwise write "may be related — check before stamping". (3) Large
  functions as "as budget allows" entries after a promotion cost a real-build batch its
  second half for little (batch 111 part 2: two functions parked, none matched); a
  retry gets a named idea and a low run cap, a new large function gets the template
  rule — and a lane's fixed part (the promotion) is what the batch is for. (4) New
  class with enough members for a study: swapped register pair / parameters coloured
  first (tu_001DB650 0x1DD0D0 is a small clean sample). (5) `tools/commit_batch.sh`
  says "no open item to tick" at a batch's second commit — expected, the item is
  ticked at the first.

- **Checkpoint after batch 116 (2026-12-07).** (1) The interval brought +0.779% for
  about 0.83M agent tokens; staging group → promotion again needed no code change
  (39 functions in batch 115, 29 in batch 113). (2) A wrong header prototype costs
  runs far from where it is written: effect.h declared a pointer argument as `int`
  and a caller in another unit took 11 runs (batch 114). When a small function keeps
  one extra saved register across a call, check the callee's real parameter types
  first. (3) Several parked functions now end in the same residual — two values in
  each other's registers where the value to move is a parameter or a constant
  address; statement order does not reach it (3 more runs on ScenePreBattle 0x2D0970
  changed nothing). That is the next study (item 120), not more retries. (4) An item
  step that changes a shared declaration must not run while the harness lane writes a
  staging group of the same unit (its local copies would clash with the new header):
  such steps go into the promotion item after that group.

- **Checkpoint after batch 120 (2026-12-07).** (1) The interval brought +0.785%
  (28.390% → 29.175%, +40 functions) for about 0.83M agent tokens (235k / 195k / 320k /
  80k); both promotions needed no code change. (2) A large function written as a
  template can go fast when the types around it are known: tu_001D5740 0x1D5B60
  (0x1500) matched in 5 runs, first draft 94.6% — and its last mismatches were a callee
  prototype that was too wide (`int` for a byte), not a spelling. Check callee
  prototypes before spending runs on register residue. (3) The pair study found the
  allocator's rule (deferred values are coloured first) but matched only one of its
  members: the lever (number the loop counters and short temps first) reaches small
  groups, not functions with spills. A study with a small clean sample pays; the large
  members stay parked. (4) The cheap check `tools/funcasm.py --unit <unit>` on every
  open unit showed eleven units opened in batch 10 with nearly all functions untried
  (about 480 functions): the backlog had listed only unopened units. At a checkpoint,
  count what is still asm in the units that are already in the build before looking
  for new units. (5) 0x2C04C0 took the full 12-run cap for 98.9% and no match — a
  large function that is one difference short after 6 runs should be parked there.

- **Checkpoint after batch 124 (2026-12-07).** (1) The interval brought +1.232%
  (29.175% → 30.407%, +86 functions) for about 0.94M agent tokens (365k / 98k / 174k /
  298k) — the best interval per token so far. It came from units that were already in
  the build with nearly all functions untried. (2) A real-build item can carry more
  than a promotion when the second step is "the 10–15 small functions of an open
  unit, directly in the build": 13 of 13 and 10 of 10, most at the first compile.
  (3) Once a unit's small functions are C, its large ones go as templates in 3–5 runs
  (three of three in tu_001F6F20) — so put a unit's large functions into the
  real-build item that merges its small ones, not into a later one. (4)
  `INCLUDE_RODATA` works in the real build for tables inside a unit's `.rodata` range
  (a table read by C stays an `extern const` with the macro line above its user); the
  fallback written into the item was not needed. (5) A harness item of 44 functions
  with four large ones at the end ran out of tool calls before the large ones: the
  large ones belong to the real-build side (point 3).

- **Checkpoint after batch 128 (2026-12-08).** (1) The interval brought +1.632%
  (30.407% → 32.039%, +122 functions) for about 0.83M agent tokens (235k / 255k /
  207k / 132k) — the largest interval so far. (2) A real-build agent that works in a
  unit whose small functions are C finishes its list and has budget left (batch 125
  matched its four listed larger functions at about 135 tool calls and took three
  more): for such units an "as budget allows" list may hold 8–10 functions in order;
  the three-or-four-entry rule is for parked retries and for units with unknown
  types. (3) A harness lane that would wait for a promotion gets the next item that
  needs nothing, launched early (134 beside 127) — write such an item ahead at every
  checkpoint. (4) One 5-hour usage window held about ten and a half batches of this
  chat (117–127 and part of 134) with the main session on Fable; both cut-off agents
  carried on after `SendMessage` and finished normally. (5) A row of small file-map
  units with repeated shapes was one source file again (0x258A10–0x25CDA0, 13 rows):
  sha1 OK at the first build of the merge.

- **Checkpoint after batch 132 (2026-12-08).** (1) The interval brought +1.189%
  (32.039% → 33.228%, +119 functions) for about 0.82M agent tokens; four units are
  complete or nearly so (tu_00258A10 88 / 88, tu_00196E60 33 / 33, tu_002BBF00
  20 / 24, tu_001E2F60 42 / 73). (2) Three levers each turned a function that was one
  difference short into a match, and each had been tried only where it was found: an
  optimizer pragma around one function (`opt_dead_assignments off`,
  `opt_loop_invariants off`), a `.rodata` table declared `const`, declaration order
  for spill slots. With 107 parked functions that is worth one sweep (item 138)
  instead of rediscovering them unit by unit. (3) "Near copy of …" in an agent's
  notes was wrong again (0x2BD0F0 against func_002D4CE0): the item said "check with a
  diff before stamping" and that cost nothing — keep that wording. (4) A merge can
  break a parked file of the same unit silently (two were found BROKEN and repaired,
  one of them a batch late): `tools/check_parked.sh` after every merge is in the
  items and must stay there. (5) With both lanes working inside units that are
  already in the build, three agents at a time (one real build, two harness) ran
  without a path conflict.

- **Checkpoint after batch 136 (2026-12-08).** (1) The interval brought +1.139%
  (33.228% → 34.367%, +103 functions) for about 0.74M agent tokens. The whole sitting:
  +5.977% in 20 batches for about 4.2M agent tokens — the four intervals after the
  find of the checkpoint after batch 120 brought 1.1–1.6% each, against 0.6–0.8%
  before it. (2) The source of that — units already in the build with untried small
  functions — is nearly used up after items 137–142; the next sittings open new units
  again (function-dense rows first, and a look for rows that are one source file),
  so expect the yield per interval to fall back toward 0.8–1.0%. (3) Leads that an
  agent writes under "For the next review" are cheap when they are put into the very
  next item of the same unit (the single early-return form, the guard operand pair,
  the contraction cast): copy them into an item at once instead of into the backlog.
  (4) Reports can arrive twice, and an agent can be shown as "waiting on its own
  background work" before its report: act only on a hand-back with the two closing
  lines, and compare the commit hash with `git log`.

- Checkpoint after batch 140 (2026-12-08). (1) The interval 137–140 brought +0.944%
  (34.367% → 35.311%, +94 functions) for about 1.31M agent tokens (314k / 366k / 322k /
  306k). (2) A sweep over everything parked with one mechanical lever (each optimizer
  pragma, `const` externs) is cheap and found 6 matches in 122 files; it is a tool
  now (`tools/pragma_variants.py`) and every newly parked function gets one run. 104
  of the 122 did not move — the pragmas are not the general answer. (3) A staging
  group of small functions in a unit with sibling families costs little (71 functions
  in 60 tool calls): give a harness item every function of the unit under 0x400, not
  only the 40–50 smallest. (4) A real-build item must not wait for a staging file when
  it has steps that need none: order the steps so the lane can start at once and put
  the merge into the next item (141 / 143).

- Checkpoint after batch 144 (2026-12-09). (1) The interval 141–144 brought +1.712%
  (35.311% → 37.023%, +132 functions) for about 1.15M agent tokens (263k / 246k /
  362k / 277k) — the best interval so far; the sitting +2.656% in 8 batches for about
  2.46M. (2) What paid: two harness agents side by side, each with a whole unit's
  functions under 0x400 (38 and 77 functions), and one real-build item that merged
  both and still had budget for seven large functions. Three agents ran without a
  path conflict; the real-build lane did not idle because its item needed no staging
  file. (3) Decisions that an agent's report asks for (a prototype two units want
  differently, parked files to move) go into the promotion item at once as "Decision
  (main session)" — all four conflicts were settled by the test without a question.
  (4) A boundary finding can come from the real-build lane too (a callee that must be
  static above): it is written into the next real-build item as its first step.

- Checkpoint after batch 148 (2026-12-09), batches 145–148 (+0.734%, +66 functions,
  about 1.19M agent tokens): (1) a from-scratch unit keeps finding its real boundary
  (tu_0024EDC0 gained a task pool before it and a row after it); the two-build recipe
  (row changes alone, then the C) passed the sha1 gate at once both times. (2) A
  harness agent that reports before the real-build agent leaves its lane idle: write
  the next from-scratch item at once (151) instead of waiting for the checkpoint, and
  let one real-build item take two promotions. (3) A from-scratch unit of a new family
  with many 0x200–0x400 functions (tu_001A1EB0) fills a batch with its small ones —
  give the promotion item the rest as templates. (4) One answer for a recurring
  pattern (the two square selections of tu_0027C110: int + u32 inlines, then the
  single size-byte load) moved three parked functions — leads from one batch's notes
  go into the next item of the same unit at once.

- Checkpoint after batch 152 (2026-12-09), batches 149–152 (+1.563%, +135 functions,
  about 0.73M agent tokens — the cheapest interval per percent so far): (1) three
  from-scratch units promoted in one interval, two of them by one real-build item:
  a promotion of a file that matches in the harness costs little, so "two promotions
  plus leftovers" is a good real-build item. (2) A lead that worked on one function
  (the single size-byte load) did not carry to its siblings — three runs each was the
  right cap. (3) Units between two finished C units of one family (officer kinds,
  battle-map units) match at 95–100% from scratch; choose such neighbours first.
- Checkpoint after batch 158 (2026-12-09), batches 153–158 (+1.969%, +121 functions):
  (1) a header that gives a callee its owner's real parameter type can match a parked
  caller with no other change (func_001D5B10, u8 → u32) — look at
  `tools/check_parked.sh` after every promotion that brings a header. (2) A large
  function of a menu / state unit often has a twin in a sibling unit that is already C
  (func_002406E0, func_0023C9A0 from StatePreBattle.c: one or two runs each) — look
  for the twin before writing a template. (3) Three parked functions of one unit that
  miss on the same loop form are one small study, not three retries. (4) The harness
  lane finishes long before the real-build lane: the next from-scratch items can be
  written and launched before the checkpoint, but then several staging files wait —
  the real-build items that follow are two promotions each.

- Checkpoint after batch 164 (2026-12-09), batches 159–164 (+1.488%, +89 functions):
  (1) the twin search paid again — before a large VU0 / FPU function, grep a
  distinctive constant in `src/` (tu_002F75C0's VU0 pair were copies of
  tu_0020ABD0.c's turn code; func_0023D6A0 a sibling in its own unit). (2) A `.rodata`
  table declared `const` is loaded above a store (func_002F8FC0 97.1% → MATCH). (3)
  A promotion can come out a few bytes short when a string literal lands elsewhere
  than in the harness (tu_00245B90: an empty literal, fixed with
  `static const char empty[16]`) — the sha1 gate catches it. (4) Sitting shape: three
  harness items launched early gave five staging files at once; the real-build lane
  then ran four promotion items in a row (two promotions each) and nothing was left
  waiting at the stop. The real-build lane is the bottleneck — a sitting of 12
  batches is about six real-build batches long.

- Checkpoint after batch 170 (2026-12-10), batches 165–170 (+1.937%, +88 functions):
  (1) **The harness could say MATCH while a jump table was wrong** (batch 168's switch
  with its cases in another order: same instructions, other table words; `--data`
  masked relocated words). The sha1 gate caught it at the promotion; since batch 167
  `mwcc_try.py --data` compares code pointers in data. A staging file checked before
  that fix gets one `--data` run before its promotion. (2) MWCC compiles a call to an
  unknown name silently (a macro used above its `#define`, an inline used above its
  definition) — since batch 169 `mwcc_try.py` warns about calls without a prototype.
  (3) A unit's large functions go in cheaply right after its small ones are C (batch
  169: five of seven in one batch, with the promotion). (4) A value written as a
  local with two definitions changes the order in which MWCC colours hoisted float
  constants (0x2F3C20 / 0x2F4000, parked for two sittings). (5) Sitting shape: the
  six harness batches were done while the real-build lane was at its third — the
  real-build lane is the bottleneck; with three harness batches written ahead the
  main session only wrote decisions into the promotion items as reports came in.

- Checkpoint after batch 176 (2026-12-10), batches 171–176 (+2.078%, +86 functions):
  (1) **A same-unit C callee made `static` changes its callers' code on both sides of
  the call** (batch 175: two functions matched that way) — MWCC then knows which
  registers the callee uses. Item 177 scans the C units with parked files for global
  functions nobody else calls. (2) **A GS packet function written in the form of its
  nearest matched sibling often matches at the first compile** (batch 173: three
  large ones) — vary only the store grouping. (3) A unit can define a whole `.data`
  row of initialised-local templates from C (tu_00343F40, 24 templates, sha1 OK at
  the first build). (4) A tool that reads `asm/` gives a wrong answer while another
  agent's configure rewrites it (batch 174's "no .rodata") — `rodata_range.py` stops
  with a message now; for the others, retry. (5) `tools/commit_batch.sh` commits only
  the listed paths: a staging parked file that matched during the batch must be named
  too (batch 171's second commit). (6) Sitting shape, confirmed a second time: all
  six from-scratch items written at the very start, launched as slots came free; the
  real-build lane ran six items in a row (one of leads, five with promotions) and
  nothing waited in staging at the stop. Seven units from scratch gave 169 of their
  187 functions in the same sitting — small ones in the harness batch, most large
  ones in the promotion batch right after.
- Checkpoint after batch 179 (2026-12-12), batches 177–180, 182, 183 (+0.755% in the
  build, +28 functions, 97 → 99 C units; 7 staging files with 101 matching functions
  wait): (1) Linkage is code: MWCC knows which registers a `static` callee leaves
  free, so a caller's code changes with the callee's linkage. 929 same-unit callees
  became static by scan; two parked functions matched by that alone and four rose by
  12–52 points; two matched functions broke (their callees stay global — evidence
  that the original had them global). The scan belongs to every promotion (brief).
  (2) A tool that decides "used elsewhere" must not read comments (the first scan
  was blind for most units). (3) Untried large functions of old units as templates:
  4 of 7 matched over two batches once the linkage was right — worth it only after
  the static pass. (4) Sibling families are the cheapest code in the game: 40
  functions of two units (tu_001AABA0, tu_0033F1B0) matched in a few compile runs
  with one body macro per kind; a short neighbour row with the same pattern is part
  of the file. (5) A Chara word without a member is read through its pad array
  (`*(f32 *)o->pad168`), not through a cast view of the object — the cast view makes
  MWCC keep the word's address in a register (batch 183). (6) Power loss with
  agents running: no file was half-written; Docker must be started first, then each
  agent is resumed from its transcript (third time this recovery worked).
- Checkpoint after batch 184 (2026-12-12), batches 181 and 184 (+1.586%, +103
  functions, 99 → 106 C units): (1) Seven staging files went into the build in two
  batches without a failed build — each boundary change as rows alone first (sha1
  OK, same number), then the C. A promotion batch can take four units when two of
  them are complete sibling families with no data and no parked file. (2) A shared
  prototype takes the type the **callers'** code needs, not always the
  definition's: `int w, h` for the tu_001AABA0 wrappers dropped a font.c caller to
  46.5%, `u32` keeps everything (the definition copies into int locals); the same
  for tu_00212E40.h's `int` returns against tu_002081B0.h's `u8`. The harness over
  all units and the parked scores are the judge, as before. (3) Linkage pays twice:
  after the static pass two old parked functions rose again with ordinary source
  work (StateShop 0x2DEA60 92.8% → 99.8%, 0x1E8BE0 75.9% → 93.9%) — a parked
  function whose callees changed linkage is worth one fresh look. (4) Sitting
  shape: four from-scratch harness batches first, the real-build lane promoting
  behind them; the main session wrote the next sitting's queue and the playbook
  while the last two real-build batches ran alone, so the stop was short.

- Checkpoints after batches 187 and 192 (2026-12-13), batches 185–192 (+0.685% and
  +1.909%, +124 functions, 106 → 113 C units): (1) A file-map boundary can be read
  from the data order alone: `.rodata` that lies in the reverse of its users' text
  order across several rows is one source file with file-scope consts (a scratch
  compile showed MWCC emits them in declaration order) — four rows became
  tu_00341060 and built sha1 OK with the row change alone. (2) Large set-up
  functions that look like store-scheduling traps matched at once when written
  with the unit's existing inlines in record order (nine large functions of
  tu_002C2160 in one batch) — write them that way before reading the store order.
  (3) A static function whose only caller is asm is not dropped by MWCC; the tree
  is now swept for linkage completely, and what stays global is evidence. (4) A
  shared prototype is still decided by the harness over all units:
  `func_0031B090` broke two units either way and stays local per unit. (5) Six
  parked functions of one unit miss the same thing (the order of two loads after
  a loop / a load kept after a store) — a class with that many members is a study,
  not six retries (item 200). (6) Python run on Windows outside `tools/dk.sh`
  writes cp1252 with CRLF unless told otherwise; one `§` written that way broke
  configure (the commit script refused, nothing was lost). The agent brief has
  the rule now. (7) Sitting shape: all four harness items needed nothing, so they
  had all reported before the second real-build batch ended; the last real-build
  item took three promotions and still matched two large functions.

- Checkpoints of the sitting of batches 193–200 (2026-12-13; +0.536% and +2.287%,
  +88 functions, 113 → 118 C units): (1) A study of one class with six members in
  one unit (batch 200) solved all six for 120k tokens — the cheapest functions of
  the sitting; its scan of three members elsewhere moved nothing: a class is a
  diff with the same cause, not the same words in a parked header. (2) The
  real-build lane took 6–8 large functions per batch four times (22 matched, 6
  parked): once a unit's small functions and types are C, its large ones go in
  3–11 runs each, and the parked ones eat most of a batch (12 runs + sweeps) — the
  cap stands. (3) A C object's data range ends where its last item ends: a zero
  word after a jump table, which splat puts under the table's label, made a first
  build 16 bytes short (tu_00327170, 0x398E9C; the check is in guide §6). (4) A
  reload the original keeps where MWCC forwards the value came up three times
  (func_003271F0 parked; func_001BB4A0 matched only with a volatile read) — item
  208 is a second reread study with study 200's Rule 2 as its new lever. (5) New
  unexplained diffs with one member each, no study yet: a once-used global
  address numbered first (func_001B70C0), a register avoided with no user
  (func_0031AA60), one `.sdata` symbol reached by `lui / addiu` and by gp in one
  file (func_00315430). (6) Shared prototypes decided by the harness over all
  units again: three adopted, five kept local. (7) Double arithmetic in game code
  links against MWCC's helpers — `config/symbol_addrs.txt` names them now. (8) A
  power loss with one real-build agent whose work was all committed: the resume
  message was "verify first, start nothing new, complete the notes, commit" — 12
  minutes. (9) The first checkpoint's own verify ran as soon as the first
  real-build batch had reported, before the next one was launched (the build
  directory is free only then); an "as budget allows" entry that three items in
  a row did not reach goes to the top of the next item.

- Batches 201–208 (2026-12-13): (1) A merge of file-map rows into one unit can
  match a parked function with no code change (func_0031AA60: MWCC's file-level
  state — an earlier function of the same file with the same double constant) —
  look at the unit's parked scores after every merge or promotion. (2) An unsized
  extern table read after stores loads in another order than a sized one
  (func_0031A050: `T315Rank [16]` gave MATCH, `[]` 69.9%). (3) Study 208: a u8 /
  u16 stored into a member of a bigger object is never forwarded to a later read
  (a fresh `lbu` / `lhu` = the byte is a member of its unit's block); a store
  through a pointer stays above a later load of a member of the same symbol, and
  a load is lifted above a store to another member. (4) `//%%perm` sweeps of a
  block of independent stores or of the declarations closed two large functions
  in batch 207 — the agent brief now says to run one before hand-written forms.
  (5) The place of float parameters in a prototype changes the scheduling of the
  argument set-up (func_001AFF60). (6) A caller can depend on a callee being
  static C in the same file: the original keeps a value in t6 across calls to
  func_00261DB0, so func_00267350 cannot match while that callee is asm. (7)
  `const` on a table extern changes the code around it (batch 202, a new face of
  the batch 138 rule). (8) A `MATCH*` on a parked function hid a wrong callee
  (func_003271F0's pad helper). (9) How the sitting ran: three agents at the
  start, the harness lane finished its four batches while the first real-build
  batch still ran (86 minutes — it took all eight large functions of its cap);
  the next sitting's promotion and harness items were written while the
  real-build lane ran alone, so the stop needed one script.

- Batches 209–216 (2026-12-13): (1) A `.rodata` table read as an argument of a
  call with a stack argument must be `extern const` for the original's order
  (`lui` of the table before `sd zero, 0(sp)`); a `.data` template copied as a
  whole stays non-const. (2) A volatile read inside an argument list pins the
  order of the argument set-up (tu_002C2160's icon loops) — accepted, no plain
  spelling found. (3) Short strings can be defined in C as 8-byte const arrays
  to make a unit's `.rodata` one range (batch 213) — no `INCLUDE_RODATA` needed.
  (4) A nested call chain split into separate `src = …` statements took a large
  function from 83.7% to 98.1% (func_001C3350); an inline with early returns
  behaves differently inside a loop than the `t = …` arms form (func_00268130).
  (5) A callee that the static scan lists can still have to stay global
  (func_002C3AD0: its caller matches only so). (6) The two cheap checks of batch
  203 (sized extern, re-run after a merge) found nothing over all 195 parked
  files — they stay habits at a merge, not a study. (7) A queue item written
  from an old backlog line was wrong (Bullet.c was already a C unit): before
  writing a from-scratch item, look the unit up in `config/units.csv`. (8) A
  count of untried functions inside the C units (176 functions, 319,840 bytes,
  about 70 small ones) showed that old open units still hold easy work — item
  217 makes the count a tool. (9) A PC crash with three agents running: clean
  tree, no lock, Docker down; one `SendMessage` each brought all three back.

- Checkpoint 1 of the sitting of 2026-12-15 (batches 217, 218, 220, 222, 224).
  (1) The untried small functions inside old C units pay like a from-scratch
  unit: 41 functions in one real-build batch (five of ten units reached — a
  list of ten units is two batches' work). (2) In a register-only miss the
  order of the FIRST DEFINITIONS (statements, for-inits, an earlier loop)
  moves more than the order of declarations: three of study 224's four matches;
  declaration order of plain uninitialised locals never moved a score. Sweep
  two parts jointly when one alone changes the score without matching. (3) One
  counter reused for two loops settles "loop counter against a compiler-made
  pointer IV" (func_00252270) — that class is no longer open. (4) Unrolled GS
  store runs with swapped `or` operands: one element's stores in a `static
  inline` helper whose parameters are what the stores compute (batch 218). (5)
  The harness does not see an `INCLUDE_RODATA` type clash (`extern const f32
  X[2]` matched in `mwcc_try.py`, the build refused it): a table that still has
  an `INCLUDE_RODATA` line is `extern const u8 X[]` plus a cast. (6) A
  from-scratch unit whose neighbours are all asm still gave 21 of 25 with none
  parked when its one C caller (StateTreasures.c) supplied the types.

- **Checkpoint after batch 223 (2026-12-16), batches 219–223:** (1) A staging file
  that passes its harness check promotes without a code change even through a
  merge of ten rows (219: 31 functions at the first build) — the price of a
  promotion is the data ranges and the shared declarations, not the functions.
  (2) A unit gives one range per data section: when two stretches of `.rodata`
  could come from C, keep the smaller one an asm item read through an extern
  (tu_0034D1E0's "%d"). (3) The untried small functions of an old unit pay as
  well as a new unit when the unit's types are fresh: sc_ctrl 14 of 16 in one
  batch. (4) A switch's compare chain is its case labels in exact reverse source
  order, also inside a group of labels (batch 221). (5) An extern `.rodata`
  table declared `const` lets MWCC hoist its loads out of a loop with calls, and
  a loop value written `i * step` gives the compiler's own induction variable
  where a counter of our own does not (func_0034FF80, 62% → 98%). (6) A value
  returned by an inline is numbered at its expansion, after the declared locals
  — write the inline's body out when its result sits in the wrong s-register;
  hoisted byte loads of a local word need a union, not a `u8[2]` (batch 219).
  (7) A study's idiom has a direction: the reused counter helps where the
  original has the counter in the LOWER register; func_00168AD0 / func_001E44D0
  have it higher and got worse — check the direction in the asm before applying
  an idiom. (8) An agent cannot edit `docs/agent_brief.md`: a queue step that
  asks for it is the main session's own job.

- **Sitting of 2026-12-17 (batches 225–232):** (1) The small file-map rows nobody opened
  match best: 75 of 80 functions in two harness batches; contiguous small rows are often
  one source file. (2) A twin search in `src/` first: func_0027A620 (0xF30) took 3 runs
  from StateShop.c's twin. (3) An index with a signedness conversion (`u32 i`, `&T[(int)i]`)
  stops strength reduction for that one access — four functions matched with it (225, 228);
  it does not reach an unrolled loop. (4) Arm-local pointers live across calls push a loop
  counter below the compiler's induction variable: declare them at the head before the
  counter (232). (5) Two stores of one value to separate labels come out in reverse source
  order and the harness masks the labels: only the build's sha1 sees it (231). (6) A
  function that keeps `a0` free without reading it has a parameter it passes on (231:
  48.7% → 89.7%). (7) A range test `x == 1 || x == 2` stays two compares only when the byte
  is read through two spellings (229). (8) Study yield is falling (2 matches of 19
  members, 355k tokens): run a study only for a class with a new idea, and put a
  from-scratch group in the harness slot instead.
- **Sitting 233–240 (2026-12-17).** (1) From-scratch groups of small rows stay the best
  source: 151 of 156 functions in four harness batches, every unit sha1 OK at the first
  build. (2) An idiom one lane finds should reach the other lane at once: batch 240's enum
  local in an if / else matched batch 236's only small parked function in one run; the
  single-branch shape needs "set TRUE, then clear in an if" (235). (3) A no-op `(s32)i`
  stops MWCC reusing index math (233: 76.6% → 90.1%). (4) A `const` table whose inner
  labels asm code reads can still come from C: `config/reloc_addrs.txt` addends (233).
  (5) The harness now names wrong labels (`LABELS:`), the class that cost two batches a
  failed build. (6) FPU / VU0 functions with many register webs (0x26EBA0 46.4%, 0x177CB0
  69.6%) ate the runs for nothing: take functions without VU0 / FPU first.
  (7) A callee's float parameters may stand before its trailing int parameters: the order
  does not change the registers, only where the caller's `mov.s` lands (239: two matches;
  item 241 sweeps the parked files for it).
- **Sitting 241–248 (2026-12-17 / 18, five batches, stopped by the user after one round).**
  (1) The four from-scratch groups gave 122 of 144 functions; the small-row groups stay
  the best source. (2) The sitting's shape puts all harness batches first, so a stop after
  the first round leaves every staging file unpromoted (fourteen here) — the next sitting
  then opens with three promotion items; nothing is lost, but the number does not move
  until then. (3) A queue item named a row that had been a C unit since batch 2
  (BriefingCmnParts): `tools/rows.py` prints a row group with a `C UNIT` mark — use it for
  every from-scratch item. (4) The float-before-ints class of batch 239 had no further
  member among the parked files (closed). (5) Large functions next to matched siblings
  went in 1–5 runs (cmnparts 0x1AEAF0 in one run from 0x1AF330's macro); the three that
  were parked ended at 99%+ on scheduling or operand order, where more runs do not help.
  (6) An inline's `.sdata` initializer template is emitted where the inline is defined, and
  an asm function that inlined the same thing reads it by name: the name gets an absolute
  entry through `config/symbol_addrs.txt` (241).
- **Sitting 243–256 (2026-12-18, eight batches).** (1) Eighteen from-scratch staging files
  went into the build with the sha1 OK at the first build but one (below); the four
  harness batches gave 164 of 167 functions; the sitting added 2.189% and 232 functions.
  (2) A `.data` range from C that ends off a 16-byte boundary made the build 16 bytes
  long: GNU as aligns every object's `.data` to 16, so the next asm chunk moved.
  `configure.py` now gives such a chunk its own section and drops the empty `.data`
  entries of asm text units (249). (3) The "as budget allows" step after a promotion
  pays: seven large functions matched next to freshly promoted siblings in 1–4 template
  runs (0x211270 is VU0, 0x670). (4) When a shared prototype gets the definition's wider
  type and callers drop, look at the callers' locals first: four callers matched again
  with `u64` locals (249) — the local's type was the wrong part, not the prototype.
  (5) `.rodata` order is evidence for a join: a row's constants lying before its
  neighbour's jump table while its text lies after says one file (247, tu_00211A80).
  (6) A queue item guessed a row's subject from its neighbours and was wrong (tu_0029D080
  is battle code): name the neighbours' files, do not name the subject. (7) A power cut
  in the middle of a commit step lost nothing: the agent was resumed with `SendMessage`
  from the "stopped" notice, ran `configure.py --clean` and a full rebuild first, and
  committed.
- Checkpoint after batch 251 (2026-12-19): (1) Small unopened rows match almost
  completely (batches 258–268: 167 of 179), and a harness batch of 20–45 such functions
  takes 35–45 minutes, while a real-build batch with seven promotions and two large
  functions takes two and a half hours — two harness agents beside one real-build agent
  pile up staging files (thirty after six batches). Keep the "as budget allows" tail of a
  promotion item short when files wait, and run one harness agent while more than about
  ten files wait. (2) A staging file whose functions are all parked cannot be committed
  until `tools/mwcc_try.py`'s compile-check path is fixed (two threads fill one cold
  compiler cache); such a row stays an asm row anyway. (3) What is left after these rows:
  70 untried functions inside C units, all of 0x400 bytes and more (272,816 bytes), 235
  parked ones (236,640 bytes), the library-side rows 0x1145F0–0x119208 and a dozen rows of
  large functions — the work moves from small rows to large functions and studies.
  (4) A join test of a one-function row (item 251 step 3) costs one build and settles a
  boundary; the joined table had to stay a global `const` while an asm function reads it.
- Checkpoint after batch 253 + stop (2026-12-19): (1) The small unopened rows are used
  up: ten harness batches matched 336 of 373 functions from them in one sitting (about
  90%), and the rows between the library islands turned out to be ordinary game code.
  What is left is large functions (70 untried inside C units, a dozen rows of large or
  VU0 functions, four giants) and 235 parked ones — the next sittings need templates,
  twin searches and studies, and will bring less per batch. (2) The promotion is the
  narrow place, not the matching: one real-build agent promotes about eight small files
  in two hours. Do not write more than two harness batches ahead of the promotions.
  (3) A usage cut-off in the middle of a harness batch lost nothing: the agent was
  resumed with `SendMessage`, checked its files on disk and committed 15 minutes later.
  (4) A caller stuck near 98% with a callee in the same file: try the callee `static`
  before a pragma sweep (batch 272).
- Checkpoint after batch 259 + stop (2026-12-19), the round that tested the faster full
  check: (1) The check held: 25 agent commits and the main session's own run all passed
  at the first try, with no re-check and no fall-back to the one-by-one loop; the own run
  took 134 s at 205 units (462 s at 186 before); a small promotion took 6.5–7 minutes
  against 12 — the estimate. (2) The estimate for grouped promotion (20% more) was wrong:
  with the check fast, about 330 of a promotion's 410 s are still fixed cost (two
  configures, a rebuild of everything per `config/units.csv` change). Measure a step
  before estimating what a change to it brings. (3) A commit's seconds say little when
  the agent builds before it (255: 2.6 minutes per commit after an own `ninja`; 259: 4
  minutes with the build left to the commit; the promotions took the same time) — time a
  promotion from the first edit to the `RESULT:` line. (4) A callee declared wider than
  its definition can hold a parked caller back: func_001DE8F0's `u8` parameters in four
  callers matched func_0027BC30 (92.0%) with no change of its own — the sweep over all
  such prototypes is item 261 step 3. (5) A lead written into a parked file's header
  pays: func_00221AA0 (81.0%) matched in one run from the lead batch 255 left there.
  (6) `tools/static_scan.py` is right about linkage but cannot see that MWCC inlines a
  static callee (func_0018BDA0, func_00196D40 stay global); "keep it only if the unit
  still matches" caught both. (7) Rows of large functions give about half (278: 13 of
  16, 280: 5 of 10) at about 300k tokens a batch, and few rows are left (tu_001B2E80,
  tu_0024A750, tu_0028AFD0): after items 282 / 284 the harness lane is fix files and
  studies.
- Checkpoint after batch 282 + stop (2026-12-20), the first round with the process
  changes: (1) A session's cost goes with the square of its turns (the context grows 2–3k
  tokens a turn and every turn reads it again): the parts of 37–46 turns cost about 0.5M
  token equivalents each, those of 89–110 turns about 2M, the one of 132 turns 3.1M. A
  part should stay near 50 turns — six register leads, not nine; one group of files; one
  large function or two. (2) Grouped promotion is the largest single saving: 19 files in
  three sessions of 7–8 minutes, about a quarter of the tokens per file. (3) The register
  check makes parked functions cheaper than fresh ones: 21 of 33 leads matched with at
  most three forms each. What worked: the value in a variable the compiler does not
  forward-substitute (a second definition, a reused local, a named call argument), a
  declaration swap, a constant in a declared local, the operand order of an asm
  statement, one pragma. What did not: values the code generator or a macro expansion
  makes (a `lui`, an assignment's right side, an induction step, a ternary's temporary).
  A form that matched one function is worth one run on its neighbours with the same
  verdict (two more matches that way). (4) Large functions without a twin are within
  reach: three matched in 4–7 runs each from a careful first draft, `--brief` for the
  class and the register check for each register step. (5) Fix files written against a
  unit that changed afterwards still held (two of two); the apply step is cheap (eleven
  in one session of 37 turns) and should follow the study closely so the number shows it.
  (6) The main session's part was small: per report one look at `git log` and one launch;
  three short decisions written into queue items while the agents ran (each committed
  `--only docs/queue.md` at once). (7) An agent's notice "waiting on its own background
  work" needs nothing: its report comes when the commit check ends.
- Checkpoint after batch 290 + stop (2026-12-20), the second round with the process
  changes: (1) The gain held: 9.5M token equivalents and 58 minutes of agent time a point
  of progress, as in the round before (18.5M and 147 minutes before the changes). (2) The
  sessions were 47–111 turns, not 50: the promotions of this round were not plain (one
  82-function unit with a header, a join of three rows, data from C - four commits in one
  part), and item 267's "as budget allows" tail (ten runs on a large function, parked)
  cost about half its session. Such a tail is a part of its own from now on. (3) A lead
  with a named next step pays; a form tried on files that only look alike does not: all
  twelve matches of the two studies came from leads an earlier study or batch had written
  down (two stores, four near misses, the twin helpers and their callers), while the two
  sweeps of a form over similar files matched nothing (the GS-word form on five, the
  static-callee lever). Write study parts from named leads; a sweep gets one small part
  at most. (4) A parked function cost 0.5M this round (0.36M in the round before): the
  best leads go first, so this number will keep rising - watch it at each checkpoint and
  move the harness lane back to fresh code (large functions with `tools/card.py`) when it
  passes what a fresh function costs (about 0.6M). (5) A helper that matches frees its
  callers: two helpers gave four functions and two whole rows; chains of small parked
  callees are worth an item (294 Part D). (6) Promotion agents repaired tools on the way
  (`tools/promote_group.py`, `tools/promote.py`, the `// ld:` lines in `configure.py`);
  the commit's full check and the checkpoint's clean check cover that, no extra step.
  (7) What a study changes for a waiting promotion item was written into that item at
  once (four short `--only docs/queue.md` commits); the promotion sessions then needed no
  word from the main session.
- Checkpoint after batch 294 + stop (2026-12-20), the third round with the process
  changes: (1) The cost a point stays where the changes put it: 9.1M token equivalents
  (9.5M, 10.0M; 18.5M before). Nine of fifteen sessions had 53 turns or fewer (0.5–0.8M
  each); the long ones were study and from-scratch sessions of 78–90 turns (1.5–2.4M).
  Splitting an item into an apply part, a join part and a rows part before launching it
  (281) gave three sessions of 39–48 turns. (2) The backlog of finished files is used up:
  about half of the last three rounds' points came from promoting files matched earlier.
  From here a round is worth what it matches - expect about half the points for the same
  cost. (3) A parked function now costs what a fresh one does (0.36M → 0.5M → 0.67M a
  function; per kB about the same as the fresh func_00156450). The harness lane is half
  named leads, half fresh functions from the next round on. (4) Named leads against
  sweeps, again: the tu_002691D0 family 3 of 3, the tail pair 2 of 3, the sc_ctrl chain
  4 of 4, the second half of study 292 4 of 6 once it looked for alias pairs first -
  against 0 of 6 for the index-first form and 1 of 6 for study 292's first half. The
  register check does not name a change for the classes "order" and "code" (2 of 45);
  what explained those misses was reading the PCode stages `regwhatif.py --keep` saves.
  No sweep parts any more. (5) A parked first draft with a low score says nothing about
  the function: the three sc_ctrl callees (8%, 15%, 61%) matched when they were written
  again from the asm with `tools/card.py`. Below about 60%, write again; do not patch.
  (6) A study that improves a parked file must commit the version (`staging/improved/`);
  three improved versions had been left in a git-ignored scratch directory and were only
  found because the next agent looked there. (7) A power cut in the middle of a part cost
  one resume message and about 0.3M of re-read context; the scratch files had survived
  and the agent re-ran its last check before going on. Nothing else was touched, because
  every finished part was already committed and pushed.
- Checkpoint after batch 298 + stop (2026-12-20), the fourth round with the process
  changes and the first without a backlog to promote: (1) A point now costs 23.0M token
  equivalents (17.8M without the tools item and the header part) against 9–10M in the
  three rounds before: those drew half their points from finished files; this round's 14
  functions are all new matches. The forecast "half the points for the same cost" was too
  kind - it was two thirds of the points for 1.6 times the cost. (2) Where the points
  came from: three fresh large functions 0.44 points for 4.7M (the fourth, not matched,
  2.3M more); six named leads 0.41 points for 6.0M; five small untried functions 0.25
  points for 2.9M (a sixth, parked at 98.8%, 2.4M more). The cheapest by far was the
  fresh function with a matched twin of the same shape: 3.8 kB at the first compile, 41
  turns, 0.63M. Take functions with a twin first. (3) The sessions grew long again: 9 of
  16 ran 79 turns or more (1.05–2.5M each). The study parts held three functions each
  (86–93 turns), the tools parts four steps (75 and 125 turns). From here a part is one
  function, a tools part three small steps. (4) The tools item cost 4.7M and the header
  steps 1.05M for no progress - 23% of the round. `tools/check_fixes.py --apply` paid at
  once (nine fix files in two parts of 45 and 55 turns); the rest is convenience. Tool
  wishes are now collected until they fill one part, and only those a coming item needs.
  (5) Named leads keep working (6 of 9), and what found them was reading the compiler's
  stages (`tools/regwhatif.py --keep`, also on a miniature of the block) before writing a
  form; the one rule tried across three look-alike files (257 step 3) moved nothing,
  again. (6) Both lanes worked in tu_00151020 without a clash only because the real-build
  lane happened not to touch it; the queue now gives each lane its own units. (7) Apply
  parts were written into the running real-build item as fix files arrived (Parts A and
  E of 257), with the word to leave untracked study files alone - this kept the build
  number current and needed no extra item at the end.
- Checkpoint after batch 302 + stop (2026-12-21), the fifth round with the process
  changes: (1) One function a part and functions with a model first brought the cost of
  a point from 23.0M to 17.4M, for the same 25.6M: +1.47 points against +1.10. (2) A
  fresh large function that has a model matches cheaply and nearly always: seven of
  seven (2.4–4.9 kB each, 0.66–2.8M, 8.6M a point) - two of them at the first compile in
  the twin's store-blast form, two in the form of a sibling of their own unit that the
  card had not named, three in tu_00151020 on the unit's own macros. The three without a
  model (tu_0027C110 twice, tu_0025CDA0) reached the original's instruction count and
  stopped on registers or one constant: 99.7%, 93.5%, 66.8% for 8.1M, a third of the
  round. The twin similarity number did not tell the two groups apart (0.28–0.52
  against 0.28–0.41); what did was whether a matched function of the same shape exists.
  (3) The five sessions of 88–115 turns cost 12.8M, half the round; two of them matched.
  Cutting them would have lost those matches, so the rule is not a cap but a relay: stop
  at about 60 tool calls with the best version and the next step written down, and one
  fresh session continues (`docs/agent_brief.md`). (4) Parked functions with a lead read
  from the compiler's stages: four of six matched (4.4M, 11.7M a point), each by one
  specific finding - a cast, a prototype's parameter order, the read order in a macro.
  The lead written in a parked file's header was wrong twice (the direction of a
  constant order; a web split); the stage dump settled it in one call each time. (5) One
  form tried across look-alike files: 0 of 6 (study 296's rules) and 0 of 5 (the cast,
  item 291 Part B, which the main session added on its own) - seven such parts by now,
  next to nothing. It is a rule of the queue now, not a lesson to re-learn. (6) Apply
  parts written into the running item kept working: three sessions of 26–36 turns put in
  six fix files (1.0M); `tools/check_fixes.py --apply` should be followed by
  `tools/check_parked.sh` on the unit's parked files (a fix's head broke one).
- **Checkpoint after batch 306 (2026-12-22), the sixth round with the new process, the
  first with Opus 5.6 agents:** +2.697 points (14 functions) for 15.4M token equivalents
  in 19 sessions - 5.7M a point against 17.4M. (1) Fresh functions: ten of ten matched
  (0.35–0.9M each in one session; two needed the one continuation, 3.0M and 3.5M with
  it). No session passed 67 turns. (2) The model was a function of the same unit every
  time; the twin of another unit that the item named helped in none of seven parts. The
  queue now names the unit's own functions first. (3) The relay worked: both `CONTINUE`
  parts matched in their second session, each by dropping what the first session had
  held on to (the rebuild pragma; a symbol view). (4) Parked functions with a lead: three
  of three, but two of them took about twenty variants files instead of three forms
  (1.6M each) - the item's own lead was wrong both times and a trace of the colouring
  passes named the fix. (5) A parked function written again after its sibling matched:
  two runs (0.2M). A list of such pairs is item 310 Part C. (6) Apply parts stay cheap
  (0.2–0.3M for three or four fix files); a study's unit must be free before its fix
  file is applied, so the apply part is launched when the study has left that unit.
  (7) Both lanes tick parts in `docs/queue.md`; a tick lands in the other lane's commit
  now and then - harmless.
- **Checkpoint after batch 310 (2026-12-22), the seventh round with the new process:**
  +1.971 points (14 functions) for 8.6M token equivalents in 18 sessions - 4.4M a point
  (5.7M the round before). (1) Fresh functions: eleven of eleven matched, each in one
  session of 12–42 turns (0.3–1.3M); no part needed the relay. (2) The model rule held
  with one correction: the model was a function of the same unit every time, but often
  not the one the item named - the card and the unit's source find it; a parked sibling
  that shares the callees was the model once (func_00267350 for func_00264A70). (3)
  Leads from a report turned into a part of the same item at once: three of three
  matched (func_0019E7D0 through Part A's enum index, func_0034CC10 through one more
  session after its cap, func_00299650's select). (4) The list part (310 Part C, 0.5M):
  the filter it was given found nothing (3 of 201 parked functions have a newer sibling
  in their unit), reading the newer idioms against the parked headers found five leads -
  item 314 is written from them. (5) Agents went past the cap of ten runs four times by
  one to twenty variants files and matched each time; the cap stays a signal to stop
  and save, not a hard stop for a function that is closing. (6) The harness lane was
  done after 35 minutes of the round's 100: its next item has six parts.
- **Checkpoints after batches 303 and 307 (2026-12-22), the eighth and ninth round with
  the new process:** +6.219 points (52 functions) for 19.3M token equivalents in 49
  sessions - 3.1M a point (4.4M the round before). (1) Fresh functions: 24 of 24 matched,
  each in one session; the two 12 kB giants cost 0.6M and 0.2M because the second was a
  copy of the first. (2) Parked functions with a named lead: 28 matched, but in about a
  third of them the lead was not what closed it - the session found the real cause while
  reading the diff (a missing `const`, a pragma that hid the form, a struct copy). A
  lead is a reason to open the file; the cap of three forms was passed in most of these
  and each time it paid. (3) Leads feed on each other inside a sitting: study 316's key
  loop closed three functions in study 318 an hour later, batch 305 Part B's `n > i`
  wrote the giants' first drafts. Writing a lead into the queue the moment it is
  reported is worth more than a list part at the checkpoint. (4) The apply parts (eight
  of them, 0.2–0.4M each) kept the fix files from piling up; a file with a config or
  header edit went in alone and none missed. (5) The harness lane ran two items a round
  and the real build one and a half; starting the next harness item early kept both
  busy. (6) One agent's task ended without a report while its commit check ran;
  resuming it with a message finished the commit.
- **Checkpoint after batch 313 Part A (2026-12-22), the first stage of fast mode:** (1) Nearly
  every parked function matched, also from 10–40%, when a fresh session read it again
  against the unit as it is now (types, inlines and parameter orders known since it was
  parked) and wrote it from the asm. The parked score said little about how far away it was.
  (2) The usual causes: a callee that is `static` in the original; a `const` table read
  through a cast; a flag that is an enum; a parameter of another type or in another place; an
  old pragma, or an order sweep's best score, that hid the natural form. (3) A session with
  one to four functions, committed one by one, never lost work. (4) The bottleneck was the one
  real-build agent, not the studies: small groups, committed at once. (5) A command that
  waits on stdin hangs an agent without a sign (15 minutes lost): give every command its
  input.


## How to build / verify

- Build image: `tools/dk.sh --build` (Git Bash) or `.	ools\dk.ps1 --build`.
- Run anything in the container (repo at `/work`): `tools/dk.sh <cmd> [args]`.
- Toolchain self-check: `tools/smoke_test.sh` → must end with `SMOKE TEST: PASS`.
- Extract the disc: `.venv/Scripts/python tools/extract_iso.py "<iso>" disc`.
- Game build + match check (details in `docs/build.md`):
  `tools/dk.sh python3 configure.py` then `tools/dk.sh ninja` → must print
  `OK   build/SLUS_214.62: sha1 fbf675a6… matches`. `tools/dk.sh ninja check` re-checks.
- Try a C function against the original: `tools/dk.sh python3 tools/mwcc_try.py FILE.c`
  (functions tagged `//@ name 0xADDR`; `--diff` for a side-by-side; see `docs/compiler.md`).
- Fetch compilers: `tools/fetch_compilers.sh` (checksums in `tools/compilers.sha256`).
- Progress: `tools/dk.sh python3 tools/progress.py`. Decomp procedure: `docs/decomp_guide.md`.
- **Everything in one command:** `tools/verify.sh` (configure, ninja, sha1 line, progress,
  every `src/*.c` through `mwcc_try.py --data` - all units in parallel, a unit that is
  not clean again on its own; about 2.5 minutes; ends `VERIFY PASS` / `VERIFY FAIL`).
  A staging file only: `tools/verify.sh staging/<Unit>.c`. Check + commit a batch:
  `tools/commit_batch.sh build|staging <N> "<what>" [paths]` (see its header).
- Stats: `tools/dk.sh python3 tools/split_stats.py`; shiftability: `tools/dk.sh python3 tools/shift_test.py`.
