# Batch 286 (harness only, study): the Persona 4 project's tools for our compiler build

## Summary

- **Our compiler is theirs, byte for byte**: `mwccps2.exe` of mwcps2-3.0.1b210-060308 has the
  SHA-256 the debugger's b210 profile requires (step 1).
- **Their pass capture and register-colouring what-if run in our container** (a derived study
  image with GDB; wibo instead of Windows; about 3 s per capture, 1.4 s per what-if query). Pilot
  on 9 register-only parked functions: **one MATCH** - tu_00332E20 **func_00335220** (0x150,
  parked at 94.0% since batch 13; fix file `staging/fixes/tu_00332E20__func_00335220.c`); two
  where the model names the numbering the original needs but no source form was found; five
  where the model shows that **no renumbering** gives the original's registers (the interference
  graph itself differs - declaration-order sweeps cannot work there); plus one operand-order case
  located at the frontend's tree building with the compiler's own IR dump (step 3).
- **Many renamed copies per compile**: 120 versions of one function in one compile took 1.1 s
  against 15.7 s for 120 compiles at `-j 8` (14x; 88 s one at a time); 32 copies of a 0x380
  function 1.7 s against 4.5 s (2.6x). All 152 copies were byte-identical (relocations masked) to
  their own single compile (step 4).
- Their techniques collection: 22 entries we do not have (list in step 2). Tried on parked
  functions: the copy-use lever matched func_00335220; four others moved nothing.
- Address-space randomisation (the Persona 4 image runs wibo under `setarch -R`): **no effect
  at our compiler and flags** - 40 compiles of three units, one object each.
- Nothing in `src/`, `include/`, `tools/`, `config/` or the guide changed. One fix file. Scratch:
  `scratch_p4/` (git-ignored): the three clones, `work/` (our scripts, captures, variants files),
  `image/Dockerfile` (the study image, tag `sw2-p4study:latest`, local only).

## The downloads (rules of the queue item)

| repository | commit (shallow clone of `Persona4-Decompilation`) | licence |
|---|---|---|
| `Raikaru/Persona4-Decompilation` | `124a0ce167084e106588bdfce8c41844fd7b8916` (2026-12-13) | CC0 1.0 for its own source, tools and docs (`LICENSE`, README) |
| `Raikaru/mwccps2-debugger` | `d1a2fec345176f893eaf7bdfdb34b23db5f48b49` (2026-10-11) | MIT |
| `Raikaru/MWCCPS2-Matching-Techniques` | `7315793b6ccb0419fc80358183369f094cdea4b3` (2026-09-17) | **no licence file and no licence statement** - treat as all rights reserved: nothing of it is copied anywhere; this file only names its entries in our own words |

Run here: only Python scripts of the debugger (its GDB command `gdb/mwccps2_b210_snapshot.py`
and its pure models) and the Persona 4 script `tools/regalloc_whatif.py`, each read first, each
inside a container. No downloaded binary was run (GDB comes from Debian's package in the
derived image; wibo and the compiler are the toolchain's). Nothing was installed on the host.
No code of theirs is in this repo.

## Step 1 - is our compiler theirs?

```
sha256  tools/compilers/mwcps2-3.0.1b210-060308/mwccps2.exe
286548490e2e902cfef21dcf39cd5af23766731585d90dea747f8781eadcafd7
```

= the debugger's "MWCCPS2 3.0.1 b210 (2006-03-08)" live profile (`profiles/mwcps2-3.0.1-b210.json`,
PE time 0x440f429b, image base 0x400000, 2180096 bytes). Persona 4's README names the same build
("MWCCPS2 3.0.1 build 210") for its game code; their RenderWare units use build 119. Their
flags differ from ours: they build at `-O2` (some units `-O2,p`), we at `-O4,p`. So several of
their pragma recipes are inverted for us: `opt_lifetimes` and `opt_loop_invariants` are ON by
default at `-O4,p` (our `tools/pragma_variants.py` already tries them OFF), and their "split
lifetimes" lever (`opt_lifetimes on` + a reused variable) is our default - our batch 96 "later
webs" rule is that pass (`IRO_SplitLifetimes`).

## Step 2 - their techniques against our guide section 6

Sources read: the kit's `SKILL.md`, `references/register-allocation.md` (R01-R16, G01-G06),
`references/techniques.md`, `references/additional-techniques.md` (S01-S10, X01), and the
"Register allocation and caching" part of Persona 4's `docs/matching.md` (where the levers
come from, measured with the debugger). Much of it we have in another form (declaration order
and later webs = batch 96 / 102; static same-unit callees = batch 80 / 175; pointer vs int
parameters = batch 87; u8 parameters = batch 65; the pragma sweep; local array initializers;
volatile pins; enum booleans). **Not in our guide** (symptom -> source form):

1. *The mechanism of the numbering* (theirs, measured in the compiler): every `local = expr` is
   a temporary plus a copy; `propagatecopyinstructions` folds a single-definition local into
   that temporary (its number becomes a late codegen number) **unless the local has a copy
   use**: passed as a call argument, copied into a conversion / CSE temporary, a struct-copy
   cursor or another local, or not available at a later use (assigned under a condition and
   used under it later; assigned in a loop and used after it). Our batch 102 "copied locals"
   rule is the first case; the other cases are new levers.
2. *A value numbered as a temporary must be a declared local* -> **give it a second name**
   read in a later block (`r = q;` then use `r`; `cursor = (s8 *)weights;`), then place the
   declaration. (Matched func_00335220 here, step 3.)
3. *The same* -> **repeat one conversion of it** (`(s32)x` / `(u32)x` at two uses, the first in a
   later block than the assignment): the CSE copy is a copy use (`(u8)` does not work - andi).
4. *The same* -> **make the defining copy a conversion** (the field typed `u32` while the local
   is `s32`; a parameter typed `void *` copied into a typed pointer).
5. *A read placed early / late against the original* -> a local with **one** definition is
   substituted into its use (`IRO_ExpressionPropagation`); with a second definition anywhere it
   stays where it is written - split or merge locals by site.
6. *An address `addiu t, b, K; lw x, 0(t)` where ours folds `lw x, K(b)`* -> the same field read
   twice (the CSE address temporary stays).
7. *Retail recomputes an expression before each call, ours computes it once* -> **assign one of
   its inputs again before each call** (`y = ofs.y + pos.y;`): each new definition ends the
   availability of the common expression (per-call copies do not: copy propagation runs first).
8. *A reload the original keeps after a copy* -> copy through **one-element aggregates**
   (`*(f32 (*)[1])&pos[0] = *(f32 (*)[1])src;`).
9. *`c.lt.s` + `nop` with no branch* -> the dead `if (a < 0) a += 360;` under
   `opt_dead_assignments off` (our pragma sweep has the pragma, not the symptom).
10. *Retail keeps `addiu sN, sN, 8` and a copy for an advanced pointer argument* ->
    `f(..., (T *)(entry += 8))`.
11. *A global loaded after index arithmetic, retail first* -> a block-scoped `u8 *base = g;` at
    the top of the loop body.
12. *`daddu s2, s1` at the top of each case, calls through s2* -> the copy survives only while its
    source is still live: keep using the source after the switch.
13. *Which of two equal values is spilled* -> an exact spill-score / degree tie goes to the
    virtual scanned later.
14. *`move v1, s2` where s2 already holds `a + i` (and a, i stay in s1 / s0)* -> the
    post-colouring CSE: write the later address expressions with conversions so the frontend
    does not merge them (`(u32)a + i`, `a + (u32)i`).
15. *Retail tests v0 before copying the call result to an s-register* -> the assignment inside
    the condition: `if ((t = f()) != 0)`.
16. *`add.s` with the conversion first* -> the product in its own named local.
17. *Index-first `addu`* -> `s32 off = i * 12; p = (u8 *)(off + (s32)base);` (base-first:
    byte-offset form `*(T *)((int)base + i * 4 + off)`).
18. *A struct-returning call's hidden slot misplaced in the frame* -> name the result in a
    function-scope local declared at the slot's place; *frame copies of structs* -> a
    `static inline` helper taking them by value (its parameter order sets the slots).
19. *The callee's prologue copy order* is its parameter order (int and float parameters can be
    reordered freely against each other - EE registers are separate).
20. *Kit S01*: a field read before a callback and narrowed after it -> a `u32` snapshot before,
    a separate `u8` conversion after. *S03*: an `addu` operand residual on a table index -> the
    table's real record type (two-halfword records) instead of a flat array.
21. *Kit S07*: a narrow decimal cursor -> `u16 n; ... n /= 10U;` (compound, unsigned).
    *S08*: a merged boolean -> fallback-first `act = act == 0 ? (count > 0) : act;`.
22. *Kit R04*: allocation result / header cursor rotating v0 / v1 / a0 -> derive the advancing
    cursor from the result first, then the stable alias. *R14*: a collapsed join block -> assign
    the arms' pointer in each arm and the continuing base once after the join. *R15 / S09*: a
    float operand orientation -> the new value into a different dead float local.

Tried here (compile runs against the live units; scores before -> best):

| technique | function (header symptom) | runs (forms) | result |
|---|---|---|---|
| 2 (second name) | tu_00332E20 func_00335220 (k / q swapped in s0 / s2) | 3 (6 + 2 + 4) | **MATCH** (with step 3's model) |
| 3 (repeated conversion) | func_00335220 | in the 6 above | q survives too (83.3%; then same as 2) |
| 2 / 3 on IVs | tu_00236970 func_00236C40 (two strength-reduction IVs swapped) | 1 (6) | 92.3% -> 92.3% (a real offset variable 80.8%, a pointer IV 63.5%) |
| 22 R15 / S09, the order of the product | tu_0024EDC0 func_0024F6B0 (FPR quotient / attack swapped) | 2 (5 + 24 trees) | 92.6% -> 92.6% (others 80.0-91.2%) |
| 5 (two definitions keep a load in place) + operand order | tu_00300360 func_0030A990 (`and` operands swapped) | 1 (4) | 98.6% -> 98.6% (mask first: 82.6%) |

Not tried, no parked header names the symptom: 6-19 (except 13, seen in the model only), 20-22
(S01, S03, S07, S08, R04, R14). They go into the guide as a list; a later item can scan the
parked diffs for 8, 9, 14 and 15 (each has a clear instruction signature).

## Step 3 - the pass capture and the colouring what-if

**What they need and what runs here.** The debugger is a GDB Python command for the Windows
compiler under Windows GDB ("Wine/Wibo: not validated" in its README). It runs in our Linux
container with three changes made by our own driver (`scratch_p4/work/capture.py`, about 100
lines; not copied anywhere):

- GDB runs `wibo` with the compiler and the build's flags (`config/compiler.txt`, `-c -nostdinc
  -stderr`, `-I` the source's directory, `-I include`, `-I src`). The PE is not mapped when GDB
  starts, so: `starti`, `hbreak *0x401000` (the PE entry; a hardware breakpoint needs a started
  process), `continue`, `delete`, then load the debugger's command;
- its identity check reads GDB's own file (wibo): pointed at the real `mwccps2.exe` (SHA-256
  checked) - and its image check reads `MZ` at 0x400000, which wibo does not map: replaced by a
  comparison of the 64 code bytes at CodeGen_Generator (0x435D90) with the file;
- only one function is captured: at each CodeGen entry the function name is read from the
  frontend's `gFunction` (0x00636144 -> +8 -> name at +0x0A, the b210 profile's `frontend_ir`).
- The container needs `DK_DOCKER_ARGS="--cap-add=SYS_PTRACE --security-opt seccomp=unconfined"`
  and the study image (`FROM sw2-decomp-toolchain:latest` + Debian's `gdb`); the toolchain image
  is unchanged. Every capture compiled the file a second time without GDB: the two objects
  were identical in all 14 captures (the debugger's own admission rule).
- Cost: **2.8 s per capture** (container start + both compiles), **1.4 s per what-if query**.
  Output per function: 9-10 PCode stages, one `after_colorgraph_assignment` per register class
  (GPR, then FPR - the second file is the FPR class, not a spill), with each virtual's colour,
  spill score and neighbours.
- The compiler's own frontend IR dump (Persona 4 `docs/matching.md` "Frontend IR dumps": set byte
  0x00637374 at 0x004d1279 and byte 0x006365e8 at every function entry 0x004d13a0) works the same
  way (`scratch_p4/work/irdump.py`): PartsSugo6.c gave a 105 MB log with every `IRO_*` pass of
  every function.

**The what-if model** (`tools/regalloc_whatif.py` of Persona 4, run unchanged with
`MWCCPS2_DEBUGGER` pointing at the debugger clone): it rebuilds the compiler's simplify stack from
the captured graph (values with degree below K = 25 GPRs pushed in ascending virtual number,
otherwise the lowest spill score / degree, an exact tie to the later one; colours in reverse
push order, lowest free colour), checks that it reproduces the captured colouring (it did in all
9 functions), then answers "which scan position of value N gives the original's colours"
(`--search N --anchors ... --target N:C,...`) or `--swap A,B`. It does not name a source change:
the agent maps the numbering back to declarations / copy uses (step 2, items 1-4).

**Pilot** (register-only parked functions from `tools/scan_parked.py . --max-bad 40` +
`tools/scan_regonly.py`; the small ones score below 95% with 2-4 bad instructions):

| function | parked | model's answer | outcome |
|---|---|---|---|
| tu_00332E20 func_00335220 | 94.0% (k / q in s0 / s2) | swap k and q's scan places; q was a codegen temporary (r64), k a declared local | q given a copy use (`r = q;` in a later block) -> 83.3%, captured again; model: "o right after q, or k after o" -> 4 of 4 such declaration orders **MATCH** |
| tu_00236970 func_00236C40 | 92.3% (offset IV / node IV in s0 / s1) | the offset IV must be numbered between p and the node IV | both are compiler IVs; 6 forms, none moved it (lead) |
| tu_0024EDC0 func_0024F6B0 | 92.6% (FPR quotient / attack) | the quotient must be numbered after the attack's conversion | 29 forms, none moved it (lead) |
| sc_ctrl func_0018B130 | 93.5% (n + 1 in v0, orig v1) | **no position** gives v1 | the graph differs (a live value in v0 in the original) - not an order question |
| Bullet func_001B4B70 | 85.7% (q->f1A loaded into a0, orig a1) | no position gives a1 | graph (a1 / a0 liveness at the load) |
| tu_002691D0 func_0026A520 | 99.0% (v0 / v1 chain) | no position | graph |
| tu_002DC670 func_002DD150 | 94.5% (a sign-extended short in t0, orig a0) | no position | graph |
| tu_002C2160 func_002C2AA0 | 96.1% (img / ti in s4 / s5) | no single move; a swap gives other colours | the original coalesces ti with the dead sel (s4): coalescing, not order |
| PartsSugo6 func_002970C0 | 99.1% (`or` operands swapped) | (not a colouring case) | the IR dump shows the swap already at `IRO_BuildflowGraph`: the frontend builds `EOR(y << 16, x)` from `(u64)x | (u64)y << 16`. Miniature (`scratch_p4/work/m_or.c`, `tools/od.sh`): with x an inline float -> int expression the `or` takes y first; with x a plain int / parameter / an int local, source order (x first). Batch 247 had found that the int local costs the schedule (88.8%) - so this one is tied, as its header says |
| tu_001FEBA0 func_00203690 | 96.7% | (not colouring) | the original uses `slt $at` (instruction selection) |

So on the class it is made for (s-register swaps between a declared local and a temporary) the
model gave the answer in two queries and one parked function matched in 3 compile runs (it had
been parked since batch 13, retried in batches 42 and 165); on five of nine it settled in one query that no declaration order can
work - the main saving: those functions should not get more `//%%perm` sweeps.

## Step 4 - many copies per compile

`scratch_p4/work/multicopy.py SRC.c VARIANTS.c` (ours, from the description of Persona 4's
`tools/multiscore.py`): every version of a `--variants` file renamed `func_X__vK`, all put where
the function's `INCLUDE_ASM` line is, one compile; each copy cut from the object (bytes with the
relocated fields masked, plus its relocation list) and compared with the same version compiled
alone the normal way. Measured while batch 271 ran beside it (one container, `-j 8`):

| test | single compile | N single compiles, -j 8 | one compile with N copies | copies = their single compile |
|---|---|---|---|---|
| tu_00332E20 (1860 lines), func_00335220 (0x150), 120 declaration orders | 0.73 s | 15.7 s (0.13 s each) | **1.1 s** (0.009 s each) | 120 / 120 |
| tu_001652F0 (663 lines), func_00166C40 (0x380), 32 versions | 0.89 s | 4.5 s (0.14 s each) | **1.7 s** (0.052 s each) | 32 / 32 |

The fixed part of a compile (headers, the rest of the unit) is about 0.6-0.7 s; a copy costs
3 ms (84 instructions) to 25 ms (224 instructions). No copy depended on its neighbours.

What a later real-build item should build: a `--multi` mode of `tools/mwcc_try.py --variants`
(or a default above ~8 versions): group the versions by identical text outside the function
(gen_variants' head placeholders and pragma wrappers make groups), up to 64 copies per compile,
the groups' compiles in parallel, each `func_X__vK` scored exactly as now; then compile the best
version (and every MATCH) once more the normal way and print that line - it stays the judge, with
`--data` and the `LABELS:` check (string literals and jump tables of copies are not compared by
the multi compile). Expected: a 120-version sweep from ~16 s to ~1-2 s, a 1260-version sweep from
about 2 minutes to ~10-15 s; the saving is wall time (fewer minutes per batch), not tokens.

Not measured here (needs `build/`, which this study does not touch): Persona 4's object cache
(`tools/build_cache.py`: an object is reused when the SHA-256 of the compiler, the flags, the
source and every project file it includes are unchanged; their warm build 37 min -> 115 s). For
us it would remove the rebuild of nearly every C object after a `config/units.csv` change (about
115 s per promotion group, batch 259). The key must also cover the `INCLUDE_ASM` `.s` contents
that mwccgap assembles in (contents, not times: configure rewrites `asm/`).

## Step 5 - other things in their docs (at most ten lines)

- Their handoff (`docs/first_party_matching_handoff.md`) is one dated section per session with
  each function's trajectory (`39 -> 16 -> 0`), the levers in two lines and "Owner 64/64" - the
  same shape as our notes; nothing to change.
- Their order of work for a stuck function (`docs/matching.md` "operating procedure"): frame /
  structs / contracts / per-phase locals / evaluation order first, then the allocator evidence
  (capture + what-if), scoped pragmas last, and "no permutation, random or climb search". The
  what-if step is what our process lacks; the rest matches our guide.
- `tools/residual_signature.py` classifies parked residuals by signature (mask
  rematerialisation -> a narrow callee parameter; conversion-register selection -> CSE in
  scope) - the same idea as our `tools/scan_regonly.py`, worth two more signatures in ours.
- Scores: their `normalized_diff` counts relocation-masked differing bytes, ours aligned
  instructions; no reason to change.
- "A MATCH row is not enough: a new data symbol can drop the whole unit from the link"
  (`docs/lane_findings_20260928.md`) - our sha1 gate already catches it.

## Fix file

`staging/fixes/tu_00332E20__func_00335220.c` - func_00335220 in the unit's own types (T33Own,
T33Tm, O33) and with the unit's two-argument `func_0024F9B0(u16, T33Vec *)` (the original passes
&v in a1; the parked standalone file had a one-argument prototype and matched only because a1
already held &v). Checked against the live `src/` and `include/`:

```
tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_00335220.c
  fix MATCH    0 bad  comp  84  100.0%
```

Apply (a real-build item): `tools/apply_variant.py src/tu_00332E20.c
staging/fixes/tu_00332E20__func_00335220.c fix --func-only`, move the unit's
`void func_003355B0(O33 *o, int k);` (now below func_003355B0's `INCLUDE_ASM`) up into the
prototype list above func_00335220, delete `nonmatching/tu_00332E20/func_00335220.c` and the fix
file, update the unit's PARKED comment, `--data`, the build.

## New idioms for the guide (section 6)

- *A temporary that must be a declared local* (the colouring needs it numbered among the
  declared locals): give it a **copy use** - a second name read in a later block
  (`r = q; f(r + 0x20, r + 0x10)`), or the same conversion twice in a later block - then
  place its declaration (func_00335220, batch 286). Our "copied locals" rule (batch 102) is one
  case of the compiler's rule (step 2, item 1).
- *Call-crossing values* are coloured by the compiler's simplify stack (ascending virtual
  number while the degree is below 25, otherwise the lowest spill score / degree, ties to the
  later virtual) - this is why "a parameter live through the whole function is sometimes
  coloured first against the rule" (the guide's open item in "Register numbering").
- *Operand order of a commutative operator* is fixed when the frontend builds the tree: an
  operand that is an inline float -> int expression is put second; a named int local keeps the
  source order (`scratch_p4/work/m_or.c`).
- The step-2 list (items 2-22) as candidate forms, each with its symptom.

## Adopt this (ranked for the main session)

1. **The colouring what-if before any sweep on a register-only parked function** (biggest
   effect per token on the near-miss tail). Real-build item: `tools/regcapture.py` (the driver
   above, a `tools/dk.sh` image option for the GDB image) + a wrapper that aligns our object with
   the original, derives each differing register's virtual and target colour itself and runs the
   model's single moves and pair swaps; it prints the numbering needed or "no renumbering: the
   graph differs". The debugger (MIT) and the model script (CC0) are fetched pinned at the
   commits above, like m2c. Then a study item runs it over the ~30 register-only parked
   functions. Pilot: 1 of 9 matched, 5 of 9 closed to sweeps in one query each.
2. **`mwcc_try.py --variants` with many copies per compile** (14x on a 120-version sweep, step 4).
   An hour of tooling, no risk (the single compile stays the judge).
3. **Guide section 6**: the idioms above and step 2's list, indexed by symptom.
4. **The object cache for the build** (Persona 4's design; not measured here): a promotion
   group's rebuild of every object after a `config/units.csv` change goes away.
5. The IR dump as a tool for frontend questions (a local that disappears, an operand order) -
   niche, 100 MB per large unit; keep the recipe in the guide rather than a tool.
6. Not needed: `setarch -R` (our compiles are deterministic); their permuters (their own doc
   advises against them).

## For the next review

- The study image and `scratch_p4/` are local only (git-ignored); item 1 above has to fetch and
  pin the two repositories the way `docker/Dockerfile` pins m2c.
- `MWCCPS2-Matching-Techniques` has no licence: use only our own summary (step 2), no text.
- `tools/promote_group.py` (untracked) is batch 271's file, not this batch's.
