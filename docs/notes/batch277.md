# Batch 277 — process tooling 3: the register-colouring check, many copies per compile

Real-build lane, queue item 277. No decomp: tools only. The build is unchanged (no `src/`,
`include/` or `config/` edit). It adopts the two finds of study 286 (`docs/notes/batch286.md`)
as tools.

## Summary

- Step 1: `docker/Dockerfile.study` (study image `sw2-decomp-study:latest`, FROM the toolchain
  image + GDB + mwccps2-debugger (MIT) at d1a2fec and the Persona 4 project's
  `tools/regalloc_whatif.py` (CC0) at 124a0ce, checked by sha256) and `tools/dk.sh --build-study`
  / `--study`. Nothing of MWCCPS2-Matching-Techniques (no licence) is used.
- Step 2: `tools/regcapture.py` (clean rewrite of the study's `capture.py`) and
  `tools/regwhatif.py` (the check). `tools/wall.py` names it in its `[regs]` detail.
- Step 3: many copies per compile in `tools/mwcc_try.py --variants` (default from 8 versions).
- Step 4: guide §2 item 4 (regwhatif), §3 (many copies), §6 "Register numbering" (first bullet).
- One commit for all steps: the commit script adds all of `tools/`, and every step's files existed
  before the first step's check could run (batch 273 found the same).
- Found on the way: **`nonmatching/tu_002BBF00/func_002C04C0.c` has a MATCH** (1066 insns): the
  `direct` version inside `#pragma opt_optimizecontrolflow off` (step 3's check sweep). Recorded as
  version `direct_ocf` in the parked file with a new header line; not applied (tooling item).

## Tools — usage in three lines each

**`tools/dk.sh --build-study`** (once per machine, ~25 s) builds the study image from
`docker/Dockerfile.study`; **`tools/dk.sh --study <cmd>`** runs a command in it (adds
`--cap-add=SYS_PTRACE --security-opt seccomp=unconfined` for GDB). The toolchain image is unchanged.

**`tools/dk.sh --study python3 tools/regcapture.py SRC.c FUNC [OUTDIR] [-I DIR]`** compiles SRC.c
under GDB and keeps the register-allocation snapshots of FUNC (one JSON + PCode text per class
round, and the final PCode); it checks that the object equals a plain compile. ~1-3 s.

**`tools/dk.sh --study python3 tools/regwhatif.py src/<Unit>.c func_X [--variants v.c --version
NAME]`** or **`... tools/regwhatif.py nonmatching/<Unit>/func_X.c`** (a parked file): prints the
virtuals to recolour and one verdict: renumber (which move / swap) / graph differs (why, where) /
not a colouring question (operand or instruction order) / no single move or swap. 1-5 s.

**`tools/mwcc_try.py SRC --variants V.c`**: from 8 versions on, the versions go as renamed copies
into one unit text (up to 64 a compile, the compiles in parallel); the best and the MATCH versions
are compiled again alone and that is the line printed. `--single` / `MWCC_TRY_SINGLE=1`: the old way.

## How regwhatif.py works (as built)

1. Capture (regcapture.py), compare our object with the original (mwcc_try's compare).
2. Align our instructions with the original's **ignoring registers** (opcode + immediates); a pair
   counts only where the two differ in registers only and the `$zero` pattern is the same (a move
   vs a clear is not a register question). A commutative operator (`or`, `addu`, `add.s`, ...)
   may pair its operands crossed: when that has fewer conflicts it is used and named
   ("operands of a commutative operator in the other order - the frontend's tree").
3. Instructions in the other order: a greedy exchange search (same opcode, within 12 places)
   that removes conflicts; printed as "in the other order in the original (their partners
   exchanged)". When only those differ: "not a colouring question ... an order question".
4. Map each operand to its virtual through the class's `after_colorgraph_assignment` PCode
   (coalescing followed through `parent_map`), so every virtual gets the colour the original
   gives it.
5. Graph checks, each a sure "no renumbering": a fixed physical register differs; one virtual
   needs two colours (split web); a colour the allocator never gives (`at`: instruction
   selection); two interfering virtuals need one colour; the target colour is held by a fixed
   neighbour; **a lower colour that nothing live with the virtual can hold** (colours go lowest
   first, so the original must have had another value live there).
6. Otherwise the model: each virtual moved to every place in the scan order, and each virtual to
   recolour swapped with every other. Hits are grouped into runs ("number rA anywhere after rB and
   before rC"); bystander swaps are dropped when a single move already works.
7. Speed: the search uses a copy of the model with its fixed set-up done once (degrees, edge
   weights, spill scores) and the same steps; equal to the original on 3000 random moves / swaps
   over the study's captures (`0 differ`), about 2x faster per run, and it runs in up to 8 forked
   processes when the graph is large. Every printed hit is confirmed with the original model, and
   the tool says whether the model reproduces the compiler's captured colouring first.

## Check 1: the study's pilot functions (batch 286's table)

| function | study 286 | regwhatif.py | agrees |
|---|---|---|---|
| func_00335220 | swap k (r36) and q (r64) | swap r36 / r64 (or r36 / r65) | yes |
| func_00236C40 | offset IV between p and the node IV | number r39 after r37 (before r38) | yes |
| func_0024F6B0 | quotient after the attack's conversion | number r38 after r40 (before r42); add.s operands crossed | yes |
| func_0018B130 | no position: a live value in v0 | graph: r49 needs v1, v0 comes first, nothing live can hold it | yes |
| func_001B4B70 | no position (a1 / a0) | graph: r35 needs a1, a0 first, nothing live holds it | yes |
| func_0026A520 | no position | graph: r56 and r255 both need v0, live together | yes |
| func_002DD150 | no position | graph: r36 one value, a0 and a1 in the original (split web) | yes |
| func_002970C0 | not colouring (`or` operands) | not a colouring question: operand order | yes |
| func_00203690 | not colouring (`slt $at`) | graph: needs `at` (instruction selection) | yes |
| func_002C2AA0 | no single move; coalescing | **renumber: swap r74 / r76, or move r74 / r76** | **no** |

func_002C2AA0: checked straight with the pinned model on the study's own capture
(`/opt/p4/regalloc_whatif.py --swap 74,76`: r39 20->21, r74 21->20, r76 20->21 = every target).
The study's query was by hand and did not try that pair. So it is a lead (r74 / r76 are compiler
temporaries; which C makes the swap is open), not a contradiction of the model.

## Check 2: all 51 `[regs]` parked functions (docs/parked_triage.md, 2026-12-19)

One container, one after the other: 103 s in all, median 1.8 s, max 5.1 s a function (before the
fast model: func_00351000 81 s, func_00278FD0 25 s; now 5.1 s and 4.4 s, same answers). No crash;
the model reproduces the captured colouring in every class it was asked about (43; the rest
stop before the model: order or operand verdicts, no differing virtual).

| verdict | functions |
|---|---:|
| renumber (a move or swap works) | 26 |
| no renumbering: the graph differs | 13 |
| not colouring: operand order only | 3 |
| not colouring: instruction order only | 4 |
| no single move or swap | 4 |
| no register of a virtual differs (stack slots) | 1 |

Renumber leads: 00278FD0 99.4%, 001EB700 98.6%, 001A7580 98.4%, 00327EA0 98.4%, 003372D0 98.1%,
0034AB30 97.9%, 001A6FD0 97.8%, 00348540 97.8%, 00351000 97.0%, 003355B0 96.9%, 00152B30 96.7%,
00205150 96.2%, 002C2AA0 96.1%, 001BFC90 95.4%, 001A3FA0 95.3%, 001E3290 94.7%, 00335220 94.0%,
0028A820 93.6%, 003283A0 93.3%, 0024F6B0 92.6%, 00236C40 92.3%, 00343800 92.1%, 001A1CA0 92.0%,
00159190 89.6%, 00194F50 87.3%, 00335830 80.0%. Graph differs: 0026A520, 00309C20, 002C04C0
(`split`), 00270910, 002391A0, 0025D030, 001D34B0, 002DD150, 0018B130, 001FCB90, 001B4B70,
00203690, 001F1960. Order only: 002970C0, 0030A990, 00343710 (operands); 00156AF0, 00346AF0,
0019C3F0, 0020D840 (instructions). None: 00231C50, 00233120, 00301530, 0014DBB0. 00257A50: slots.
A renumber verdict says which virtuals; which C gives that numbering is still the work (guide §6).

## Check 3: many copies per compile — the same lines, the seconds

Wall time of the whole `tools/dk.sh python3 tools/mwcc_try.py ...` call, nothing else running,
20 CPUs; "same" = every printed line equal except the `multi:` line.

| sweep | versions | `--single` | many copies | same |
|---|---:|---:|---:|---|
| func_00335220 on src/tu_00332E20.c, 120 declaration orders (study's v120.c) | 120 | 11.9 s | 3.5 s (8 compiles) | yes (60 MATCH) |
| func_00166C40 on src/tu_001652F0.c, `pragma_variants.py --set all` | 174 | 14.9 s | 3.2 s (11 compiles) | yes |
| func_002C04C0 on src/tu_002BBF00.c, `pragma_variants.py --set all` | 116 | 10.4 s | 4.6 s (8 compiles) | yes (MATCH found) |

- `tools/check_parked.sh nonmatching staging/nonmatching` gives the same output with
  `MWCC_TRY_SINGLE=1` and without (262 OK); most parked files have under 8 versions, so ~32 s both.
- Copies whose text around the function differs (e.g. push/pop pragma wrappers) are grouped so
  each copy keeps its own wrapper; a chunk that does not compile, or a missing copy, falls back to
  one compile per version. Of the remaining time, about 1 s is the re-check of the best / MATCH
  versions alone (the single compile stays the judge) and the docker start.
- The objects of a many-copies compile are read once (the 120-version sweep: 2.3 s of tool time, of it
  compiles 1.1 s, scores 0.1 s, re-check 1.0 s; the `multi:` line prints this split).

## Left out / limits

- The study's IR-dump script was not made a tool (not in the item).
- regwhatif tries single moves and pair swaps only; "no single move or swap" may need two moves or
  is coalescing. It needs the study image (GDB); the normal toolchain image is untouched.
- The model is the pinned CC0 script; the fast copy lives in `tools/regwhatif.py` and is checked
  against it on every printed hit.

## For the next review

- func_002C04C0 is a MATCH waiting to be applied (version `direct_ocf` of its parked file):
  a real-build item with `tools/apply_variant.py` (and `--data` if needed). Also a hint that a
  `--set all` pragma sweep is now cheap (3-5 s) and worth one run on every parked `[flow]` file.
- The 26 renumber leads above, best first (00278FD0, 001EB700, 001A7580, 00327EA0, 003372D0,
  0034AB30): a study or real-build item that turns each answer into C (which declaration / which
  temporary), and 002C2AA0's swap.
- The 13 "graph differs" files: no order sweep for them; their headers could say so.
