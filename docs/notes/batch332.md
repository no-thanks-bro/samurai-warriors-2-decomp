# Batch 332 - study, fast lane: 27 parked functions in 13 units

## Part A - tu_001FEBA0: func_00203690, func_00202100

Both functions match. Check: `tools/dk.sh python3 tools/check_fixes.py
staging/fixes/tu_001FEBA0__func_*.c` -> 3 fix files MATCH, unit 15/15 MATCH, data OK.

**Put in together:** `func_00202090` and `func_00202100` (the first only makes a matched function
static, the second needs it; alone it scores less).

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00203690 | 0x2E0 | MATCH (was 96.7%), 2 runs | the left side in one local set before each of the three tests, the bound first: `d = cur - base; if (base * 5 / 100 <= d)` |
| func_00202100 | 0x340 | MATCH (was 89.4%), 9 runs (sweeps) | func_00202090 static; buffer local first, then `T1FEEnts *const d`, then k; msg read before the font size stores; the four `= 5` stores in address order |
| func_00202090 | 0x64 | matched before, now static | needed by func_00202100 |

New idioms:
- `slt at, d, pct; bnez at` where ours is `slt a0; bnez a0` for `d >= pct`, and `pct <= d` evaluates
  the bound first -> `d` in ONE local set before every test of the function (several definitions:
  not propagated), then `pct <= d`. A local per block is propagated and does not help.
- A void function whose head never uses v0 (temps v1, a0; longer-lived values a1, a2) while ours
  gives v0 to a base pointer -> look at the same-unit callee of the early exits: it is a C
  function without v0 in its asm -> make it `static` (the known rule "Static callee keeps
  registers"; the score fell first, 89.4% -> 83%, and the rest then fell into place). The old
  file's lead (the pointer's value numbering) was a symptom.
- After that, regwhatif `--passes` showed two values just over the neighbour limit (28 and 25 of
  25 registers), coloured first instead of last: fewer values alive around them -> move the other
  initialised local (`b = D[SPR]`) in front of the pointer and its load, so its address is not
  formed before them.
- `T *const d = &D_X;` keeps the address in a register, a plain `T *d = &D_X;` folds the first
  load into `%lo` (95.7%); both work only at the right place in the initialiser order.

What remained in the unit: func_00202CA0 (Part B, matched below).

## Part B - tu_001FEBA0: func_00202CA0

Matches. Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001FEBA0__func_*.c` ->
4 fix files MATCH, unit 16/16 MATCH, data OK (also with only this fix file named: it does not
depend on Part A's). The unit has no parked function left.

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00202CA0 | 0x9F0 | MATCH (was 67.0%), 3 runs of variants | the X word of every vertex in a `long` before the Y word's division; the sum forms `w[0] + (x + 0xE)` / `w[1] + (x + 0xE + w[0])` |

The fix file makes it static and adds the type T1FEGs, the macro T1FE_GS and the inline t1fe_xyz
above it.

New idiom:
- `SCE_GS_SET_XYZ(X, Y / divisor, z)` where the original sign-extends X (`dsll32 / dsra32`) before
  the `div` and loads its terms (stack array) before the previous vertex's `sd`, while ours does
  both after the division (the macro) or only the sign extension after it (an `int` local) -> X in
  a **`long`** local first (`xl = X; q->xyz0 = SCE_GS_SET_XYZ(xl, Y, z);`), or an inline with a
  long / u64 parameter or local. 13 of 15 spellings give the same bytes (one shared `long` or `u64`,
  one local per word, seven inlines); the two that do not: Y in an unshifted `long` local too
  (92.1%; with the `<< 16` in the Y statement it matches), and an inline that returns only X
  (62.4%).

Leads for others: any parked function that builds vertex words with a `/ SPR(int, 0x154)` in the Y
word and has an `[order]` or `[code]` miss there (loads or `dsll32` on the other side of the `div`):
try the `long` X local before anything else.

## Part C - DistantView: func_0023ADC0, func_0023B820

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/DistantView__func_*.c`.

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0023ADC0 | 0x360 | MATCH (was 69.5%) | a counter of its own (`n`) for the last nest (82.6%); the three small packets through `T *const` pointers, each opened in a nested block where its first store stands (92.0%); the texture word in the loop read through a one-member struct (100%) |

| func_0023B820 | 0x230 | MATCH (was 52.8%, 142 instructions against 140), 1 run of 304 variants | every packet step an inline that returns the moved pointer, on one `u32 *p` |

New idioms:
- A later loop nest has its counter in the highest of its registers, ours in the lowest, everything
  else one off -> the nest has its own counter variable, not the `i` of the first loop.
- A global (or other load) hoisted out of a loop whose register lies between those of the constants
  hoisted with it, ours beside the straight-line code's -> in the original only the back end hoists
  it. A plain `u64` read is hoisted by the front end (codegen-entry stage: `ld` already before the
  loop). Read through another type (`((struct { u64 v; } *)D)->v`, a one-member struct assignment, a
  cast through `u8 *`) it stays in the loop until `after_loop_invariants`, where it is numbered in
  loop order.
- Several small global packets, each address in a register -> `u64 *const p = D;` in a nested block
  opened directly before its first store; at the top of the block they are in the wrong place
  (92.0% against 90.1%). A constant in a local (also `const u64`) is always propagated and never
  changes anything.
- **The packet pointer's `addiu` chain names the inlines.** The original moves its copy of SPR 0x158
  by +0x10, +8, +8, (+0x10 folded into the later offsets) for "4 words, 4 words, 2 dwords", the
  stores all off the old base -> inlines that return the pointer: `p[0..3] = ..; return p + 4;`
  (+0x10, for the DMA tag group), two of `p[0], p[1] = ..; return p + 2;` (+8, +8, for the VIF
  codes) and `u64 *q = (u64 *)p; *q++ = a; *q++ = b; return (u32 *)q;` for a GS register pair.
  All of it on one `u32 *` variable; a macro or a plain `p[0] = ..; p += 4;` folds the adds (84%), and
  `q[0], q[1], return q + 2` in the pair scores 83%.

Both functions go in together or alone (checked both ways; the shared head lines are the same).

Leads for others:
- **func_0023B120 (Part D)**: the same packet words (0x30000003 / 0x13000000 / 0x51000003,
  0x10000002 / 0 / 0x11000000 / 0x50000002, the tag pair, the colour pair, the 0x3A000000 pair).
  Start from the head of `staging/fixes/DistantView__func_0023B820.c`. Its pointer moves by +4 eight
  times, then +8, +8: there the word steps are single `*p++ = x` (or an inline of them), the pairs
  probably dv_ad. The call's result goes straight into the pair's argument, no local `r`. Sweep the
  spelling per kind of step (the 304 variants took 2 s).
- Any parked function that writes packets through a local copy of SPR 0x158 with an unfolded
  `addiu` chain: the same three inlines.

## Part D - DistantView: func_0023B120; tu_00114ED0: func_00115580, func_001166C0

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/DistantView__func_*.c` -> 3 fix files
MATCH, unit 8/8 MATCH, data OK (func_0023B120's file also alone).

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0023B120 | 0x700 | MATCH (was 47.9%), ~12 runs of variants | single packet words as `p = dv_w1(p, x)` (`*p++ = a; return p;`), pairs dv_ad; loops with a stepped pointer next to the counter, `v = vt, i = 0` in this order; the S / T pair copied as two ints (a struct assignment uses `lwc1`); `wrap_h` and `fabs_bits` of vu0.h; `#pragma opt_propagation off`; the third loop's pointer set before the two constant stores |

| func_00115580 | 0xB0 | MATCH (was 93.0%), 4 runs | the once-flag D_0039C438 is a function-local static in the original; as an extern it must be `const` with a section attribute |
| func_001166C0 | 0x220 | MATCH (was 90.4%), 4 runs | the parameter copied into a `T114Cd *const d` declared after the request words; all locals declared in the order of their registers |

With func_0023B120 DistantView has no parked function left. tu_00114ED0 keeps the three of Part E.

**func_00115580 needs one edit in `src/tu_00114ED0.c` before its fix file goes in** (the
declaration of D_0039C438, used by this function only; without it the file scores 93.0%):

```
sed -i 's/^extern int D_0039C438;$/extern const int D_0039C438 __attribute__((section(".sbss")));/' src/tu_00114ED0.c
```

Checked on a copy with that edit: `tools/dk.sh python3 tools/check_fixes.py --unit-file <copy>
staging/fixes/tu_00114ED0__func_00115580.c staging/fixes/tu_00114ED0__func_001166C0.c` -> 2 MATCH,
unit 79/79 MATCH, data OK. func_001166C0 alone against the live unit: MATCH, 78/78. The declaration
puts nothing into the object (the symbol stays undefined, `R_MIPS_GPREL16`); no full build was run.

New idioms:
- A packet pointer the original keeps in ONE s-register across a call (`addiu s1, v1, 8` in the
  `jal`'s delay slot, after the last `sd` off the old s1), ours in two (`addiu s2` before the
  stores, one saved register more) -> `#pragma opt_propagation off` with every step an inline that
  returns the pointer (77.8% -> 98.9% here). Without the pragma none of about 100 spellings
  (macros, inlines, const parameters or locals, a union) does it.
- Two constant stores before a loop (`lui; ori; sw` twice) with the two constants' registers
  exchanged (original: first v1 / v1, second v1 / a0; ours first v0 / v0) -> the loop pointer that
  gets v0 is already live at the first store: set it (`v = &vt[2];`) before the two stores.
- `lw v0, %gp_rel(FLAG)` ABOVE the register saves, with a save in the first branch's delay slot
  (ours: the saves first, then `lw; bnez; nop`) -> the flag is a function-local `static` of the
  original (written `static int ready;` it matches at once; a file-level static or a plain extern
  does not). While `.sbss` cannot come from C: `extern const int D_X
  __attribute__((section(".sbss")));` and the one write as `*(int *)&D_X = 1;`. Plain `extern const`
  also moves the load, but reaches it with `lui`.
- Two s-registers exchanged, one of them the parameter's, regwhatif "swap" with no single move, and
  no declaration order helps -> the parameter is numbered first whatever the order; copy it into a
  `T *const d = arg;` and declare all locals in the order of the original's registers, the highest
  register first. Without `const` the copy is propagated and changes nothing.

Leads for others:
- `T *const d = param;` is worth one run for every parked `[regs]` / `[order]` miss whose swapped
  pair holds a parameter.
- `static` callees (the first check of the queue's list) changed nothing for func_001166C0.

## Part E - tu_00114ED0: func_00115C60, func_00116C10, func_001169D0; tu_00197AB0: func_00199120

Check, on a copy of `src/tu_00114ED0.c` with the two `sed` edits of the headers:
`tools/dk.sh python3 tools/check_fixes.py --unit-file <copy> staging/fixes/tu_00114ED0__func_*.c` ->
3 MATCH, unit 82/82 MATCH, data OK. No full build was run. tu_00114ED0 is all C with them.

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00115C60 | 0x100 | MATCH (was 73.8%), 5 runs | the character an `int`, tested for 0, then copied into a `u8` for the compares and the call; the source pointer from a `const` copy of the parameter; locals declared in register order |
| func_00116C10 | 0xE0 | MATCH (was 46.4%), 4 runs | the 8-byte registers copied by a two-pass word loop (an inline), the address as `(T *)&rec[0].member + k`, each updated right after its copy |
| func_001169D0 | 0x240 | MATCH (was 25.2%), 3 runs | plain struct assignments of a u64-bitfield struct into an element of a declared array |
| func_00199120 | 0x220 | MATCH (was 98.5%), 4 runs | the character-to-stage switch and its compare in one inline that takes the character and the stage as arguments, `#pragma opt_propagation off` |

**Edits outside the functions** (also in the fix files' headers): func_00115C60 needs the rodata range
`tu_00114ED0,c,0x114ED0-0x118010,0x374840-0x374850,,` in `config/units.csv` (its literal and "cdrom0:"
of func_00115E80) with one `sed`; func_001169D0 needs a `sed` (T114Frame with u64 fields,
T114Frame64 dropped, D_0035DF60 as an array of frame + address). func_00116C10 needs none.

New idioms:
- One `ld` of a register struct, every bitfield inserted into the other one in registers
  (`dsll32 / dsrl32 / andi / dsll / and / or`, a `pcpyld` mask for the last), one `sd` (ours: only
  `ld / sd`) -> a plain struct assignment `arr[5].frame = db.frame;`: MWCC copies a struct of u64
  bitfields field by field when the destination is an element of a **declared array** at a constant
  index and neither side is a cast. A destination that is a plain global or a cast gives `ld / sd`;
  field-by-field C gives `lhu / lbu / sb`.
- An 8-byte struct copied to a local as `lw / lw / sw / sw`, ours `lwc1 / swc1` -> a word loop
  `for (i = 0; i < 2; i++) d[i] = s[i];`; no struct type or cast gives `lw` (11 types tried), and
  two written-out word copies lose the stores the later code forwards.
- Two members of one indexed record, each with its own `lui %hi(D + off)` and its own `addu`, ours one
  base with offsets -> `(u32 *)((Rec *)&rec[0].member + k)`, not `&rec[k].member`.
- `lbu v1; bnez v1; ... andi a0, v1, 0xFF` and a0 used from there on -> `int c = *q;` tested, then
  `u8 d = c;` for the rest.
- Two globals loaded before a switch in the order (switch value, other), two `lui` first; ours loads
  the other one first and the switch value last -> both as arguments of one inline (switch value
  first) that holds the switch and the compare, with `#pragma opt_propagation off`. The pragma
  alone or the inline alone does not do it (6 to 7 bad, or 3 bad).

func_00199120's check: `tools/dk.sh python3 tools/check_fixes.py
staging/fixes/tu_00197AB0__func_00199120.c` -> MATCH, unit 40/40 MATCH, data OK. Its jump table
0x377880 is already inside the unit's rodata range; no edit outside the function.

Leads for others:
- Any parked function with a libgraph register copy (frame, zbuf, tex0, dispfb, display): the
  first and second idiom above.
- A `[order]` miss at 98-99% where two loads before a switch or a compare are exchanged: both as
  arguments of an inline, with and without `opt_propagation off`.

## Part F - tu_00197AB0: func_00197C10, func_00198C20, func_00199510

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_00197C10 | 0x140 | MATCH (was 97.5%), 1 run | the hit leaves the loop with a `goto` to the end of the function, the loop's normal end has its own `return r;`, case 1 sets `r` and breaks |
| func_00198C20 | 0x1F0 | MATCH (was 71.4%), 1 run | the parked text unchanged, once func_00197C10 is static C: the two fix files go in together |
| func_00199510 | 0x90 | MATCH (was 55.6%), 4 runs | the player's index in a local, the word read as `*(int *)&pl[k].f04`, `#pragma opt_propagation off` |

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00197AB0__func_*.c`: func_00197C10
and func_00198C20 (with Part E's func_00199120) 3 MATCH, unit 42/42; func_00199510 MATCH, unit 43/43,
data OK, run after the real-build agent had put the other three into `src/`. No full build was run
here. tu_00197AB0 is all C with func_00199510. No edit outside the functions: the script turns the
prototypes static.

New idioms:
- `b J+4` with `ld ra` in its delay slot at a loop's normal end, ours `b J; nop`, while the hit's
  `bnez v0, J` stays `nop` -> `return r;` right after the loop, the hit as `goto out;` to the
  function's last `return r;`, the other switch case `r = f(); break;` (not `return f();`).
- A small function whose argument halfwords are loaded in another order (original: index, op, second
  index, value) and whose two table bases have exchanged registers -> the first index in a local and
  `#pragma opt_propagation off`; the local without the pragma and the pragma without the local both
  leave it at 50%. With them, a member read as another type goes through the member's address
  (`*(int *)&t[k].m`): `((T *)&t[k])->m` adds the index in another order (75%).

Leads for others:
- A parked function whose header says "matches only with X as static C": re-run it as soon as X has a
  fix file, both files together.

## Part G - tu_0017B170: func_0017B170

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0017B170 | 0x8E0 | MATCH (was 81.3%), 5 runs | tail: `q = D_0039C4D8;` after the last vertex word, then `q[0]`, `q[1]`, the pointer's store, in the loop's order; `u, v, k, x, y` declared in this order; in the loop `(int)(x + (u32)c->w)` and `(int)(y + (u32)c->h)` |

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0017B170__func_0017B170.c`: MATCH
567/567, unit 6/6, data OK (against the live unit). No full build was run here. No edit outside the
function. The unit is all C with it.

The steps: the parked version came from an order sweep (batch 311) that had left q early in the tail;
with q at the end every order miss was gone at once (the score itself fell, 81.3 -> 80.1%, but the
class went from [order] to [regs]). Then `k` after `u, v` (86.9%). Then `regwhatif.py` showed x and y
numbered as temporaries (r143 / r153), above the texture and the packet pointer; the original has
them below, as declared locals.

New idioms:
- [regs] A local used only in arithmetic is numbered as a temporary and takes a lower register than an
  inline's result; the original has it as a declared local -> a conversion of it in a later statement:
  `(int)(x + (u32)w)` (or `(int)((u32)x + w)`), then place its declaration. No code is added.
  What did not do it: `x = a; x += b;`, a second name, `x += w` in the last use, a cast on the
  assignment, x declared u32, an inline with x / y as parameters, `(int)(u32)w` alone.
- [order] A block that repeats a loop's body (the same packet once more after the loop): write its
  statements in the loop's order first, also when a sweep scored higher with another order. Judge by
  the class of `--brief`: [regs] at 80.1% was nearer than [order] at 81.3%.

Leads for others:
- Functions built on the font callback context (`c->w`, `c->h`; tu_001B5390's twins read them as
  `(u32)c->w`): the fields are probably u32 in the original.
- A parked file whose header says "statement order from a sweep": put the statements back into the
  natural order and look at the class, not the score.

## Part H - tu_00332E20: func_003376F0, func_003379F0; tu_0019BA20: func_0019C3F0

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_003376F0 | 0x300 | MATCH (was 98.9%), 4 runs | `u16 id = o->f54;`, then a second pointer to the object (its matrix) used from there on, then the call with `id` |
| func_003379F0 | 0x310 | MATCH (was 97.9%), 1 run | the same |
| func_0019C3F0 | 0x1A0 | MATCH (was 99.0%), 1 run | the group record indexed by a counter of its own, `g++; k++;` |

Check: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00332E20__func_003376F0.c
staging/fixes/tu_00332E20__func_003379F0.c` -> 2 MATCH, unit 65/65, data OK. No full build was run
here. No edit outside the functions. The unit is all C with them.
`tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0019BA20__func_0019C3F0.c` -> MATCH, data
OK, no edit outside the function. Only func_0019C050 (Part I) is left in tu_0019BA20.

New idioms:
- `lhu v0, N(a0); jal; daddu a0, v0` (ours `lhu a0, N(a0)` in the delay slot) and the parameter kept in
  an s-register for later -> the parameter is still live between the load and the call's argument: read
  the argument into a local, copy the parameter to a second pointer (`T *q = o;`, any type), then make
  the call, and use the second pointer from there on. With the copy before the load nothing changes.
  The same `lhu v0 / daddu a0, v0` comes when a later argument is read through a0
  (`f(p[0], p[1])`).
- [order] Two strength-reduced pointers over parallel arrays (`s1 += 0x6C`, `s2 += 0x88`, `k++`) stepped
  in the other order, all registers right -> the second array gets a counter of its own with the same
  start (`g++; k++;`): the compiler drops the counter but keeps the order. `k++; g++;` changes nothing;
  explicit pointers as the loop variables give 71-95%.

Leads for others:
- Any parked loop at 97-99.9% whose only miss is the order of the increments at its end: a second
  counter per array, in both orders.
- A `[code]` miss of one instruction at a call, a load into v0 / v1 and a copy into the argument
  register: the second pointer to the parameter between the load and the call (above).

## Part I - tu_0019BA20: func_0019C050; tu_001DB650: func_001DBC10; tu_00102A50: func_00102BA0, func_00102FF0

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_0019C050 | 0x3A0 | MATCH (was 82.8%), 7 runs | the parameter `u32 m` (it was int); the ids read as `ids[k]`, not through a pointer; set-up order n, w, u, stop; `k` declared before `w` before `u` |
| func_00102FF0 | 0x40 | MATCH (was 86.7%), 4 runs | it returns the arena's size (the caller ignores it) |
| func_00102BA0 | 0x160 | MATCH (was 94.3%), 7 runs | the loop `for (b = h->first; ; b = b->next)` ending in `if (b->next == 0) return 0;` |
| func_001DBC10 | 0x430 | MATCH (was 97.4%), 3 runs | `int need = 0;` before `int idx = ...`, and `idx == 0x1F9 \|\| (u32)(idx - 0x1FA) < 4` |

Check of func_0019C050: **one edit outside the function**, the unit's prototype gets the u32
parameter (the `sed` line is in the fix file's header). On a copy of the unit with that line,
`tools/dk.sh python3 tools/check_fixes.py --unit-file COPY staging/fixes/tu_0019BA20__func_0019C050.c
staging/fixes/tu_0019BA20__func_0019C3F0.c` -> 2 MATCH, unit 10/10, data OK; without the line it is a
CLASH (redeclared). The unit is all C with the two. No full build was run here.

New idioms:
- A spilled parameter stored to its slot in the loop's pre-header (`sw a0, 0xFC(sp)` after the entry
  test), the original in the prologue and in the highest slot (`sw a0, 0x11C(sp)`) -> the parameter
  has the wrong signedness for the callee that takes it: `int m` passed to a `u32` parameter makes a
  converted copy, which is hoisted out of the loop and spilled on its own. Give it the callee's type.
- `beqz` of an inner loop's entry test before `addiu s2, sp, N` (ours: before the branch) -> the
  array read as `ids[k]`, no pointer of its own.
- `subu v0, v0, a0; jal f; daddu a1, v0` (ours `subu a1, v0, a0` in the delay slot), f static and
  already compiled -> the value is used after the call and f is known to leave v0 alone: the function
  returns it (`return n;`), also when no caller looks at the result. Neither a local, an inline, a cast
  nor a pragma (290 versions) gives the copy.

Check of func_00102FF0: **one edit outside the function**, its prototype returns u32 (the `sed` line is
in the fix file's header). On a copy of the unit with that line, `tools/dk.sh python3
tools/check_fixes.py --unit-file COPY staging/fixes/tu_00102A50__func_00102FF0.c` -> MATCH, unit 12/12,
data OK.

Check of func_00102BA0: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00102A50__func_00102BA0.c`
-> MATCH, data OK; no edit outside the function. tu_00102A50 is all C with the two.

- [flow] A padding nop the original has in front of a label right after a loop's `return 0;` arm (`lw v1,
  4(v1); bnez v1, head; nop; b end; daddu v0, zero, zero; nop; found:`), ours without it, everything else
  exact -> the test looks at the next element before the step: `for (b = first; ; b = b->next) { ...; if
  (b->next == 0) return 0; }` (also as `while (1)` with the step after the test). The step block is empty
  after the copy is merged, but it counted as the loop code in front of the label. `do ... while (b)`,
  `b = b->next; if (b == 0) return 0;` and some 60 other shapes (outer loops, dead blocks, inlines) lack
  the nop.

Check of func_001DBC10: `tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001DB650__func_001DBC10.c`
-> MATCH, data OK; no edit outside the function.

- [order] The magic constant of a division by a constant: the original `lw a0; lw a1; lui v0; ori v1, v0;
  subu; mult; addiu v0, K; nop; mfhi`, ours `lw a0; lui v1; lw a1; ori v1, v1; addiu v0, K; subu; mult;
  mfhi` -> a flag's `x = 0` stands between the quotient and its test in ours: set the flag before the
  quotient is computed. The parked file had tried ten forms of the test, never this order.

Leads for others:
- A parked function whose first miss is the division's `lui` / `ori` pair (the record index
  `x - D_004C7850[0]`, 0x2E8BA2E9): move the statement between the index and its first test in front of
  the index, then try the test forms again (the best form changes with it).
- A parked file that scores low in its last arm by exactly one pad nop: the test on `b->next` before the
  step (func_00102BA0 above).
- A parked function that calls a static function of its unit last or passes a value on: does it return
  that value (func_00102FF0 above)?

## Part J - tu_00353EC0: func_00353EC0; tu_001D5740: func_001D5740; SceneStageSel: func_002B5960; cmnparts: func_001AF1F0

| function | size | result | what made it match |
| --- | --- | --- | --- |
| func_001D5740 | 0x290 | MATCH (was 95.7%), 2 runs | `a->f0C = T57_E(..); b = a->f0C;`: the entry pointer read back from the store |
| func_00353EC0 | 0x340 | MATCH (was 91.3%), 1 run | `for (i = sum = 0; ...)`, chained in this order |
| func_001AF1F0 | 0x140 | MATCH (was 81.2%), 5 runs | the block pointer as the first local, the low byte before the high byte, the palette's address `(void *)((int)img + 0x1200)` |
| func_002B5960 | 0x1D0 | MATCH (was 63.8%), 3 runs + one permutation of the entry | `i, s, f` declared before the pointers, `f = 1;` straight after `t = ...`, the test as `p >= pos(t, s)` |

Check of func_001D5740: `tools/dk.sh python3 tools/check_fixes.py
staging/fixes/tu_001D5740__func_001D5740.c` -> MATCH, data OK; no edit outside the function.
tu_001D5740 is all C with it. No full build was run here.

Check of func_001AF1F0: `tools/dk.sh python3 tools/check_fixes.py
staging/fixes/cmnparts__func_001AF1F0.c` -> MATCH, data OK; outside the function only the prototype of
func_00104640 at the head of the fix file (the owner's; tu_00143B80.c has the same local copy: a
candidate for tu_00104290.h). cmnparts is all C with it.

Check of func_002B5960: `tools/dk.sh python3 tools/check_fixes.py
staging/fixes/SceneStageSel__func_002B5960.c` -> MATCH, data OK; outside the function two types and one
inline (in the fix file). SceneStageSel is all C with it. The const table object was not needed.

Check of func_00353EC0: it is a staging unit again, `staging/tu_00353EC0.c` (the parked standalone file
is deleted): `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00353EC0.c --data` -> 1/1 MATCH, data OK
(the jump table).

Promotion list, tu_00353EC0:
- `config/units.csv`, between tu_00352ED0 and SceneLoading:
  `tu_00353EC0,c,0x353EC0-0x354200,0x39B5C0-0x39B5E0,,` (the .data rows D_00370000 stay extern, so no
  data range; batch 270's row had one).
- global (tu_0020A1F0.c's func_0020C8D0 calls it). Its types and helpers are private copies (t353_*,
  T353*) of tu_0020A1F0.c's. No header move is needed. Boundary: as the file map has it.

New idioms:
- [order] `b->flags |= bit; GLOBAL = b;` with the global's store scheduled above the `or`, the original
  in source order -> b was computed as `&TABLE[k]`, so the compiler knows its stores stay inside TABLE
  and cannot touch the global. Read the pointer back from memory (`a->link = &TABLE[k]; b = a->link;`):
  no instruction is added, but b may now point anywhere. `volatile`, casts, inlines, a bitfield and
  integer arithmetic for the address change nothing.
- [order] A call's `addiu a1, s1, K` two places after `addiu a0, s0, K2`, the original a1 first with the
  stack argument's `sd` between them -> the second address added as an int, `(void *)((int)img + K)`
  (also: the parameter declared int). The cast on the first argument changes nothing.
- [order] `lui; addiu` of a block's address first in the entry block, ours after the byte extraction, all
  registers one off -> not the pointer: the two bytes of a u16 parameter taken in the other order (the
  low one first).
- [regs] / [order] A parked function with "every register one step down" in its entry and first loop: the
  short locals (`i, s`, the flag) declared before the pointers and the loaded bytes (63.8 -> 87.9%), then
  the entry's plain assignments permuted (2 of about 570 orders match, the flag second).
- [code] `slt v1, p, j; bnez v1` where ours has `slt at` -> the compare written from the other side,
  `p >= pos(...)` for `pos(...) <= p`; `!(p < pos(...))` gives v1 too, but one more branch.
- [code] The set-up of a strength-reduced pointer that computes `i * 4` from a register just set to 0
  (`daddu v1, zero, zero; sll a2, v1, 2; addu`), ours folds it away -> the counter and the sum set in one
  chained statement, `i = sum = 0` (the counter outermost; `sum = i = 0` gives 84%). SceneMugenSel's
  func_00325E50 has the same form, found by a scan of the asm for `daddu rX, zero, zero` followed by
  `sll rY, rX, n`. The other sources of that pair in matched code: `cond ? x % n : 0` as an index, and an
  index stored to memory and read back (`s->f04 = 0; T[s->f04]`, func_0025ED70).

Leads for others:
- Parked files with a flag / slot store after `p->flags |= bit` in the wrong order: is p an element of a
  global array taken by index? Read it back from memory (func_001D5740 above).
- Every callee whose image / data argument is a sum `ptr + K`: try the sum as an int before any other
  form (func_001AF1F0 above).

Nothing of Part J is left; item 332 is done.
