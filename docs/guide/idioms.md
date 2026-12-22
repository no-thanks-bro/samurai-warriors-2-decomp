# MWCC idioms (guide §6 before batch 275)

Reference file of the guide: what made the matched functions match. **Do not read it through** (about 140k tokens): find the idioms that fit a diff in `docs/guide/index.md` (by symptom, with line ranges here) or with `grep -n`, and read only those lines (`Read` with offset / limit). The text is unchanged from the guide's §6; the blocks at the end came in batch 275.

**New idioms go at the end of this file** (one bullet, the symptom first, the form, the function and batch), and each gets one line in `docs/guide/index.md`; `tools/dk.sh python3 tools/guide_index.py --check` says whether every line range of the index still points at its idiom (`--fix` moves them after an insertion).

Old section numbers (`guide §N`, `section N` in notes, tools and this text) point here:
§0–§3, §8, §9 = the core `docs/decomp_guide.md` (long form: `docs/guide/procedure.md`);
§4 = `docs/guide/conventions.md` + `docs/guide/headers.md`; §5 = `docs/guide/data.md`;
§6 = `docs/guide/idioms.md` (by symptom: `docs/guide/index.md`); §7 = `docs/guide/vu0.md`.

---

## 6. MWCC idioms

What made the matched functions match. When the diff is small, look here first.

**Fixed by the flags** (`config/compiler.txt`: `-O4,p -flag no-tailcall -flag
no_branch_likely -str readonly -flag divbyzerocheck`): no tail calls (`jal`+return,
never `j func`), no branch-likely, every division by a variable gets `bnez; div; break 7`;
`% constant` stays a real `div`/`divu` without the check. `-inline auto` is wrong: only
functions declared `inline` are inlined. `sd ra` / `sq s0` in the prologue are just the
compiler; `daddu rd, rs, $zero` is a move. MWCC pads short loops (7 instructions) and
leaves nops before labels by itself - never add nops by hand. The label rule
(docs/notes/align_followup.md): MWCC 8-aligns, with nops, every branch-target label whose
preceding code is inside a loop (if-joins in a loop body, the label right after a back edge,
inner loop heads) - not loop heads entered from outside, not the code after a `return` /
`break` arm, not rebuilt selects, not the `break 7` / `/2^n` labels. A function whose original
has NO such padding at all: see "Loop labels never padded" below.

**Addressing and `%lo` folding**
- *Member offset folding, two directions*. A load `S.arr[i].f` folds the member
  offset into `%lo(S+off)`. If the original keeps it in the load (`lw 0x18(base)`), cast the
  base: `((FileState *)&D_0043F460)->hdr[arc].table`. For an *address* `&S.arr[i]` (variable
  i) MWCC adds the offset separately (`addiu %lo(S); addu; addiu +off`); if the original
  has `%lo(S+off)`, write `&((T *)S.arr)[i]` or use the member's own `D_` symbol.
  Changing a plain extern into a struct member (or back) flips this.
- *Small globals reached with `lui`*: declare as an incomplete array and use
  `[0]`: `extern UBaseRec *D_004C7850[]; ... D_004C7850[0][i]`, `extern int D_004E2DC0[];`.
  Typical for words inside big game-state blocks and some 4-byte `.bss` objects.
  **Caution**: this form makes MWCC REUSE the value - pointer stores never kill an incomplete
  array's load, so it is hoisted out of loops and kept across stores. Where the original
  reloads such a word, it is wrong: use a member of the block's struct (see "Re-reads" below).
- *`T *const r = &global;`* keeps the address in a register for all `r->x`; a plain
  `T *r = &global` is constant-propagated to `%lo(D+ofs)` per access. Try both.
  Declared *inside a block*, the `lui/addiu` lands at the start of that block (function scope:
  at entry). Two blocks each with their own `Unit88 *const o = &D.unit[2]` / `[3]` keep a
  base + offsets for both; one reassigned plain pointer folds the first into `%lo(sym+0x80)`.
- *Pointer + large constant* uses `at`: `lui at; ori at; addu a0,v0,at` is
  `(u8 *)p + 0x28000`. In `int + call()` MWCC puts a pointer operand first; to keep the
  source order the call result must be an int: `a2 + (int)func_00118150()`.
- *A pointer kept in its own register = a local pointer variable*: an
  extra s-register equal to "IV + constant", an inner-array base (`PackEntry *e = h->e;`),
  or a global base hoisted out of a loop:
  ```c
  UBaseRec *rec = &D_004C7850[0][0x24E];
  for (i = 0x24E; i < 0x252; i++, rec++) { memcpy(rec, src, 0x2C); src += 0x2C; }
  ```
- *Element k > 0 of a global array kept in a register*: `addiu a0,%lo(D+0x98)` then
  `lwc1 0x70(a0)` while element 0 uses `%lo(D+0x70)` directly = a cast base for k > 0:
  `#define CHAP(k) ((ChapEnt *)((u8 *)D_00614740 + (k) * 0x98))`, `CHAP(1)->cur[4]`, and plain
  `D_00614740[0].cur[4]` for element 0 (`&D[1]` cast or `T *const` locals do not do it).
- *Byte-pointer indexing keeps the operand order*: `addu v1,base,i*0x238; addu v1,v1,i` came
  from `(D_0039C5E4 + i * 0x238)[0x230 + i]`; `((T *)D_0039C5E4)[i].cnt[i]` swaps the operands.
- *Index vs element pointer*: `k = rand() % 19; tbl[k].a / tbl[k].b` vs
  `DemoPair *e = &tbl[k]` assign the loop registers differently - try both.

**Re-reads: when MWCC loads a value again (the reload model)** (reread study 2026-11-28,
`docs/notes/reread_study.md`; verified in miniature and on 5 real matches, batch 42). When the
original loads a value our C loads once (or the other way round), find what lies between the
two reads in the original and use this table:
- *What forces a reload*: (1) a call reloads every global (an inline without stores is
  transparent); (2) a store through ANY pointer, of any type, kills loads of members of
  struct-typed globals, of scalars, of sized arrays (`extern int G[4];`) and every
  pointer-based load (`p->x`, `p[1]`, also through the same p; no type or offset
  disambiguation); (3) a variable-index store into an object (`G[i] = ..`, `s.key[i] = ..`)
  kills that object's other members; (4) a load through a pointer to an address-taken local
  is killed by any store to an address-taken local.
- *What does not*: a pointer store never kills a load of an incomplete array `extern T X[];`
  (whatever the pointer's type); direct stores to other named objects, or to other constant
  members of the same object, kill nothing; direct global stores do not kill pointer loads.
  A load after a store through the same pointer gets the stored value forwarded.
- *When two loads merge*: globals exactly when they name the same symbol and offset (syntax
  does not matter: `*G` = `G[0]`, a cast view of the same symbol = its member). Two symbols for
  one address (`D_004E2DC0` vs `D_004DEAB0 + 0x4310`) always load again, even with nothing in
  between. Pointer loads merge on the base pointer. With nothing at all between two reads,
  only `volatile` gives a second load (and a volatile read keeps its place in the order).
- *Recipes* (see the study for the full forms):
  - original reloads a lui-addressed global after a pointer store, or keeps its `lw` inside a
    loop while the `lui` is hoisted (sc_ctrl 0x18AC90, `sw` through `d` in the body) ->
    declare it as a MEMBER of its block's struct and read it as `D_004DEAB0.f44C0` (not as an
    incomplete array, which is hoisted and the loop unswitched; not as a cast view
    `((T *)&D_004DEAB0)->f`, which inside a loop or under `opt_propagation off` puts the
    whole address into a register: `lui; addiu; lw 0(reg)`).
  - original reloads a global with no store or call in between (typically right after a
    header inline such as `stg_cur()`) -> read it once through its label (`D_004E2DC0[0]`)
    and once through its block (`D_004DEAB0.f4310`, or a cast view in plain code); DistantView
    0x23AC90, ObjAction 0x2BA400, StateConfig 0x1EC600.
  - a work block whose words are reloaded after stores into one part of it -> declare the
    whole block as ONE struct and reach the stored-into array through a member pointer
    (`extern CfgBlk D_00582950; PadW *const w = &D_00582950.w;`, the reloaded bytes as
    `D_00582950.b2D`; StateConfig 0x1EC600). The other functions keep their own labels.
  - a field read again after a store through the record -> a separate pointer to the field,
    declared in the block where it is used: `volatile u32 *f = &e->f10;` (the first use folds
    into `0x10(a2)`; Field 0x18F370).
  - a stack element re-read inside an inline -> read that element in the caller through a
    pointer to the local array (`u8 *q = c; n[1] = q[1] + ..;`, `c[0]` direct; Field 0x18F0F0).
  - a field read twice in a row -> make ONE read volatile and write it first, the other plain
    after it: `t = *(volatile f32 *)&p->f04 + dt; a = 4.0f * p->f04;` (a volatile field, both
    reads volatile, gives the wrong order / FPR; tu_00332E20 0x335220).
  - *every read of an object fresh, nothing in between* (several fields, each loaded again
    for every use) -> a `volatile T *p` parameter, the body plain (func_001F8580, batch 208;
    no plain spelling found).
- *A stored byte / halfword is forwarded only from a whole object* (study 208, batch 207
  applied it): `x = v; ..x..` uses the stored value (`andi 0xFF` / `0xFFFF`) when x is a `u8` /
  `u16` scalar, `x[1]` or a one-member struct; a member of a bigger struct, an element of a
  longer or incomplete array, or any pointer access is read again (`lbu` / `lhu`). Signed bytes
  / halves, words and floats are forwarded in every form (`dsll32 / dsra32` for s8 / s16). So an
  `lbu` of a just-stored .sbss / .bss byte = the byte is a member of its unit's block: declare
  the unit's bytes as one struct (tu_00327170's six .sbss bytes as `T327Sb`; func_003271F0's
  unrolled loop's remainder guard). Two symbols (store through one, read through the other)
  reload too, but the struct is the honest form.
- *Pointer stores and member loads keep their order* (study 208): the scheduler keeps a store
  through a pointer above a later load of a member of the symbol the pointer points into
  (func_001B6660: `e = &W.e[i]; e->time = 0; if (W.flag ..)` - with the flag as the incomplete
  array `D_004E5BD8[]`, or as a member of a stand-in struct under another symbol, the store
  moves into the branch's delay slot). And it lifts a load above a store to another member it
  can tell apart: a load the original issues before such a store is written AFTER it in the
  source (func_00332030: `T329_EV.step = 0; r = T329_EV.next;`). The reverse of batch 200's
  Rule 2 (to keep a load below a store, read it through the stored-to block).
- The unit-.bss-as-one-struct rule (batches 72 / 74) thus also covers a unit's .sbss bytes and a
  tail of its .bss row (tu_001B5390's T1B5Work completed to 0x2B50 with `flag`, which also
  replaced func_001BB4A0's volatile view): a parked function that misses a reload or a store /
  load order around its unit's own bytes declared as separate `u8 X[]` is worth one run with
  the struct form.
- *Harness*: several globals reached through one base symbol are fine (`compare()` derives
  each symbol address from the original's %hi/%lo minus the compiled addend and never
  compares names); no tool change is needed. A unit-local stand-in (`extern GsX D_004DEAB0x;`
  with a padded struct) is enough to try a member form before touching `include/types.h`.

**Register assignment and order**
- *Static callee keeps registers; v0 is live at the exit of a void function* (the rule;
  docs/notes/reg_study.md). MWCC knows the register use of a `static` function defined
  EARLIER in the file (and of its callees): registers it never writes stay live across the
  call. Every other call (extern, asm `INCLUDE_ASM`, or a function defined later) clobbers all
  caller-saved registers. Consequences:
  - Argument / temp registers kept across the call: `jal f; daddu a0, s0` then `jal g` with no
    `a0` set-up although `a0` must be `s0`; `addiu v0, %lo(D); jal f; daddu a0, v0` then
    `addiu a0, v0, 8` (a `T *const p = &D;` kept in v0, StateConfig 0x1EACF0); a flags parameter
    kept in a t-register (`or t1, t0, ...; jal f; andi v0, t1`, effect 0x1CEE10 across
    func_001CDAA0) -> make the callee `static` (works while asm callers in the unit still
    reference it: their `jal` relocates against the local symbol in the same object -
    im_manager func_002236C0 / 0x223EB0, batch 18).
  - **v0 vs v1 for a short temp**: in a `void` function MWCC treats v0 as live at the exit,
    so a temp avoids v0 (takes v1) whenever some path from it reaches the exit without a call
    that clobbers v0. A `static` function defined earlier whose code (and callees) never
    writes v0 does not clobber it. An `int` function ending in `return CONST;` has v0 dead
    (temps take v0); one that falls off the end behaves like `void`.
    **Recipe**: original v1 where ours has v0 for a temp in a void function, and the next call
    on that path goes to a same-unit function -> make that callee `static` and define it above
    the caller (sc_ctrl 0x182380: `static void func_00182150(...)`, whose only callee is the
    static leaf 0x182130; effect 0x1CCD70: `static` func_001CC4A0). The reverse (original v0,
    ours v1) = the callee should not be static, or the function ends in `return CONST`. The
    same mechanism picks a copy register: `daddu v1, a0` ... `jal f; daddu a1, v1` came out
    `v0` with an extern callee, `v1` with the static 0x182130 (sc_ctrl 0x182150, batch 31).
  - Before parking a "one value in v0 vs v1" residual, check the next same-unit callee on
    that path: its asm has no `$v0` and it calls only functions of the same kind -> it should
    be a static C function defined earlier (it may have to be decompiled first: sc_ctrl
    0x18B130 needs 0x18ADD0 / 0x18AAF0 / 0x18AC90 as static C).
- *A constant loaded into an argument register for a compare just before a call is that
  call's argument*: `li a1, 5; bne v1, a1; ...; jal f` with no other `a1` set-up =
  `if (s->f90 == 5) f(s, 5);` (saveload 0x322530: looked like a pure register swap until the
  callee was found to take two arguments); same for `li a1, 1` before `f(s, 1)` (0x322300).
- *Declaration order of locals*: declared first = higher s-register (also with
  initialisers: `u32 size; u8 *p = ...;` gives p s2, size s3) and higher stack address.
  `ModelInst *p = D_005D3010; int i;` swaps s0/s1 against `int i; ModelInst *p`.
  **Qualifier (batch 84):** it held in no test of batch 84 (a-registers in miniature,
  s-registers in tu_00332E20 0x335220): what counts is the **definition** order after forward
  substitution - the later-defined value gets the lower register (block "Register colour of two
  live values (batch 84)" below). Declarations with initialisers are definitions, so the examples
  above are that rule; batch 83's "local declared last" fix of SceneCharaSel 0x2AABA0 is the same
  thing. Plain declarations followed by separate assignments do not count.
  **Qualifier (batch 96):** batch 84's values were forward-substituted loads, which follow the
  definition order. **Real variables** (a call result, a pointer / absolute load, a counter, a
  variable with two unfolded definitions, a value live across a call) are numbered in
  **declaration order**, also when declared without initialiser and assigned later - the one
  declared later gets the lower register (StateShop 0x2E0BD0: `int k; int m; int n; ShopSp i;`).
  Later webs of reused variables come after all of them. Block "Register numbering: declaration
  order and later webs (batch 96)" below.
- *Statement order matters even for independent statements*: it decides
  temp/`lui` register assignment and the order of stores before a possibly aliasing load.
  When only registers differ, try the permutations of the independent statements (variants).
- *Loop forms*: `for (i = 0, p = D; ...; i++, p++)` vs `p = D; for (i = 0;
  ...)` moves `daddu sN, zero, zero` between the `lui`/`addiu`; a pointer IV vs `&arr[i]`
  changes which increment lands in the delay slot; a fully unrolled loop over a global
  array needs a pointer IV to get one base register. `for (p = D, i = 0; …)` vs
  `for (i = 0, p = D; …)` (and `p++, i++` vs `i++, p++`) swaps the s0/s1 colouring; each
  loop is coloured on its own even when nine loops reuse the same `i, p`. Index vs pointer
  is decided per loop: one search loop needed `D[i].id`, another `p` for the test and `D[i]`
  for the store (two registers walking one array).
- *`addiu v0, zero, C` (not `daddiu`) for a clamp of a `u16` local* = return the constant
  instead of assigning it: `u16 r = f(h, q); if (r > 0x100) return 0xFFF; return r;`
  (`r = 0xFFF;` gives `daddiu`, an `int r` adds an `andi 0xFFFF` at the return; Field 0x18F9E0).
- *Init loops unroll by themselves*: a plain `for (i = 0; i < 0xCE; i++) {…}` becomes
  8x body + remainder; never unroll by hand. Store order inside the body follows source order.
- *Chained assignment stores right to left*: `a = b = c = 0;` stores `c` first
  (`q->f00 = q->f08 = q->f10 = q->f18 = 0` stores 0x18 first).
- *Commutative operands*: `x = y + x` is turned into `x += y`; reusing a parameter as
  the temporary (`idx = table[idx].sector; lsn = base + idx;`) kept the original order.
  Copy a parameter before overwriting it (`u32 len = size; if (!size) size = f();`).
- *Parameter signedness*: `u32 i` instead of `int i` moved the copy of the parameter
  to its s-register from a delay slot to the top.
- *A value kept in an argument register across a test is an argument*: `andi a0, v0, 0xFF;
  beqz a0; jal f` with no `a0` set-up means `f(r)` - check the callee's asm
  (`if (r && !func_002BB320(r))`, `int r = func_002081B0(...)`). Declaring such an `r` as
  `int` (not `u8`) also fixed the s-register assignment of a whole function (0x1FD8E0).
- *A call without its argument*: the caller relies on a static callee before it leaving
  `a0` alone (`jal func_001FD330; jal func_001FDAA0` with no `a0` set-up). While that
  callee is asm, give the second function no prototype (`void *func_001FDAA0();` and a
  K&R definition `void *func_001FDAA0(o) Obj70 *o; {...}`) and call it with `()`; a cast
  to a function pointer becomes `jalr`.
- *Indexed loops make their own IVs*: `for (i…) { dst = SPR(TexRegs *, 0x760)[i].d;
  e = t->ofs[i] + …; }` gives the `i*16` and `t+4i` registers the compiler creates (set
  after the loop guard); written as pointer IVs they are set before it. The order of the
  two statements decided which IV got which s-register (0x1FC720).
- *Copy the parameter to test it before the loop*: `Node *n = list; while (n) {...}` gives
  `beqz a0; daddu s0,a0` (test the argument register, copy in the delay slot), same for
  `if (tbl) t = tbl; else {...}`.
- *Store-forwarded zero index*: a zero kept in a register for an index
  (`daddu v1,0,0; addiu a0,v1,1; sw a0,cnt; sll v1,2; lw arr(v1)`) comes from a global:
  `D.f38 = 0; D.f7C = D.f3C[D.f38++];` (every local form of `i = 0` is folded).
- *A global loaded in the delay slot of the first branch* (`bne s0,a0,L; lw a2,%gp_rel(D)`)
  was read into a local before the test: `int v = D_0039C644; if (i == 1) { if (v == 5) ...`.
- *Init blocks: generate the store orders*: a 3 x 27-store init matched at once in the order
  "one value for all four key frames, then the next value" (`key[0..3][j]`), not row by row;
  a 3-statement block needed its natural `[0], [1], [2]` order although the stores came out
  `[1], [0], [2]`. Put each order into one `--variants` file instead of reading the schedule.
- *An `int` index strength-reduced into an extra s-register* (frame 16 bytes bigger, `i*4` IV)
  where the original recomputes `sll` per use: move the indexed read into an inline helper
  with a `u32` index (`static inline void *img(Load *L, u32 k)`, SceneLoading 0x354B20).
- *Permute wholesale*: one function needed the full reverse of first-assignment order
  (`ObjNode *n; int x, y1, y, x1, x0;` for code computing x0, x1, y, y1), another one store
  order DD0, DD4, DD8, DDC out of 24. Generate all permutations into one `--variants` file.
- *Compute from the global just stored*: `B74 = 8; B78 = B74 + p[1];` reuses the register
  holding 8 (`addu v0,t1,t0`); `B78 = 8 + p[1]` gives `addiu`.
- *Separate local for a late call argument*: the original loading the third argument before
  the second argument's inline switch was `f = o->f69 & 1; ...; func(o, act_on(a1), !f);`.
- *Two `x |= (u8)(1 << (i % 8));` statements* (one per array) instead of a shared `u8 m`
  temporary fixed the register choice of a bit-set pair.
- *A constant-count loop the original did not unroll*: every plain form is unrolled 8x;
  `#pragma push` / `#pragma opt_unroll_loops off` / ... / `#pragma pop` around that one function
  gives the rolled loop (saveload 0x31FC90, 0x23000 iterations). **Superseded (batch 90)**: an
  int counter against an unsigned bound, `i < 0x23000u` - §6 "Loop pragmas as plain C" (C).
- *Loop labels never padded*: no padding nop before any label in a function with loops
  (if-joins / loop-exit labels after in-loop code at addresses ending in 4 / C, ours with a
  `nop` in front of each) = `#pragma push` / `#pragma opt_returnloopdepthinstatementvalue on` /
  ... / `#pragma pop` around that function (state at the closing brace; it changes nothing
  else). Loop forms, counter types and the other loop pragmas keep the pads;
  `optimize_for_size on` drops them but changes other code. effect 0x1C7E30 (87.7% -> MATCH,
  batch 56; docs/notes/align_followup.md). Check by hand first: the default rule above already
  explains most padding, and functions with rebuilt selects match without it.
- *Several selections passed as call arguments*: a `c ? a : b` macro/inline is evaluated right to
  left across the arguments; an inline with `if (c) return a; return b;` keeps left to right
  (saveload `msg()`).
- *Loads hoisted out of a loop (and spilled to 16-byte stack slots)* need a `const` table:
  `extern char *const D_00388EC0[];` (saveload 0x3205E0); 35 other functions were unaffected.
- *A byte read twice although nothing in between could change it* = a `volatile` global
  (`extern volatile s8 D_004E18F5[];`, StateConfig 0x1EA370; it also fixed the load order of
  0x1EA670). First check that it is not two symbols for one address or an aliasing reload
  (§6 "Re-reads"); with truly nothing in between, only `volatile` gives the second load.
- *Duplicated store tails are not merged*: two `sw zero, state` in different arms = the store is
  written in both arms (`if (!x) s->state = 0; else if (...) {...} else s->state = 0;`).
- *Switch case bodies follow source order*: when a jump table's targets are not in case order,
  write the cases in the order of their blocks (saveload 0x322B50).
- *`int r = 0;` at the declaration* vs `r = 0;` after the first statement changed the scheduling
  of the function's first stores (saveload 0x322300).
- *Chained stores of separate lui-addressed bytes store the left lvalue first*:
  `D_0047C0C9[0] = D_0047C0C8[0] = a;` stores C9 then C8 (struct members: rightmost first).
  The harness shows a swapped pair as `MATCH*`, not as a diff.
- *Compare of two loaded bytes with swapped `bne` operands* (loads already in the right order):
  read the second operand into a local first: `u8 a = p->f154; if (o->f154 == a) return 0;`
  (MotionManager 0x171540 / 0x1713B0 / 0x171650; batch 13).
  Also when the other operand is computed, not loaded: StateShop 0x2DEA60 (batch 185) had
  `bne a1(count + 1), v1(f8)` for `if (it[k - 1].f8 == SHOP_CNT(i) + 1 && ...)` in every spelling
  of the compare (swapped, `!=`, casts, if / else if, one `||`); a block local
  `{ int c = it[k - 1].f8; if (c == SHOP_CNT(i) + 1 && ...) }` gave the original's `bne v1, a1`
  (the count in a local instead made no change).
- *`i++` in the delay slot of the loop's last call*: put the call into the for-increment after
  `i++`: `for (i = 0, e = q->e; i < n; i++, e = func_002082B0(e))` (also sets `e` after the
  loop guard, in the `beqz` delay slot); tu_00332E20 0x3337C0.
- *Offset kept in the load of a table entry* (`addiu v0,%lo(D); addu v0,v1; lbu 0x1D07(v0)`):
  a byte-pointer local, `u8 *b = D_00378680 + o->f180 * 2; c = b[0x1D07];` (a plain
  `D[i*2 + 0x1D07]` folds 0x1D07 into `%lo`); MotionManager 0x171650.
- *A field read twice with nothing in between* (two `lwc1` of `p->f04`): plain C CSEs it; a
  `volatile` field gives two loads but not in the original order. Make ONE read volatile and
  write it first: `t = *(volatile f32 *)&p->f04 + dt; a = 4.0f * p->f04;` gives the original's
  two loads in its order (tu_00332E20 0x335220, batch 42; that function is still parked on
  GPR colouring).
- *Sub-record pointer kept unfolded* (`ori at,0xFD60; addu v1; addiu a0,v1,0x80; lh 0x86(v1)`
  then `lh 6(a0)` / `sh 8(a0)`): pass the RECORD pointer to an inline and form the +0x80 there;
  formed in the caller, 0x80 is folded into the 0xFD60 (`ori 0xFDE0`). A double-evaluating
  max over an s16 inline re-reads the field (`bgez`/sign-extend twice), tu_00151020 0x157F00:
  ```c
  inline void e80_clr(Obj4F5940 *r) { E80 *s = (E80 *)(r->data + 0x80);
      s->f8 = neg0(s->f6) > 0 ? neg0(s->f6) : 0; }      /* e80_clr(&D_004E5BE0.e[o->f178]); */
  ```
- *Two pointer locals swapped in s1/s2*: the order counts only for declarations WITH
  initialisers: `Act *b = o->m.f34; Act *a = o->m.f30;` (b declared first -> s2) fixed it, the
  same declarations followed by separate assignments changed nothing (0x156AF0, parked 96.7%).
- *`i + base` recomputed per iteration* (no IV): a separate `int base = ...;` local before the
  loop; `CH(i + o->f14E * 3 + 0x89)` strength-reduced into an incremented register.
- *u16 local tested lazily*: `andi v0,v0,0xFFFF` only in the second condition
  (`andi v1,fl,2; bnez v1; nop; andi v0,0xFFFF; bnez v0`) = `u16 h; ... if ((fl & 2) || h == 0)`
  (`!h` tests the register unmasked; an `int` h with `(u16)h` gives `addiu` instead of the
  original's `daddiu v0,zero,1` for `h = 1`), tu_00151020 0x153B50.
- *LCG bit without the 0xFFFF mask*: `srl v0,v1,16; andi v0,1` = an rand inline returning
  `SPR(u32, 0x15C) >> 16` (no `& 0xFFFF`) with `% 2`; with the masked `rand_sp()` the
  `andi 0xFFFF` stays in front of the `andi 1` (0x153B50 `rand_raw`).
- *Frame 16 bytes too small with every offset right*: a local struct is bigger than the type
  you used - types.h `SecHit` is 0x30, the game's hit block on the stack is 0x40:
  `typedef struct { SecHit h; u8 pad30[0x10]; } Hit40;` (0x1516C0; its trace call is compiled
  out, the code still reads `w.h.f18.w & 0x100` of the uninitialised block).

**im_manager / tu_00151020 (batches 14, 16, 18; details in docs/notes/batch14.md, batch16.md, batch18.md)**
- *Previous-element pointer from the store pointer*: `px = &xs[i] - 1;` (not `&xs[i - 1]`) when the
  original derives it with `addiu a2, a3, -4` (0x224840).
- *Sums in the delay slots of earlier branches* = locals assigned before the tests
  (`e0 = b[0] + b[6]; e1 = b[1] + b[4]; if (x < e0) ... if (y < e1) ...`, 0x2246A0).
- *GS macro arguments*: `dsll32; dsrl32` = `u32` parameter, `dsll32; dsra32` = `int` (0x228310).
- *u16 field to float*: write the cast: `(u32)t->w` for `lhu; bltz; ... cvt.s.w`, `(int)t->w`
  for the plain `cvt.s.w` (the bare field gave the plain form in `1.0f / t->w`, 0x223540, but
  the unsigned one in `t->w * sx`, 0x223EB0).
- *Inline-helper locals get a stack slot per inlined call* (vectors, also an `int f` passed as
  `&f`: four copies at sp+0x3C/38/34/30 in 0x15C240); for one shared slot pass the caller's
  locals (`im_xyz(&v, &iv, ...)`, 0x223760).
- *Inline value arguments are evaluated before the body*: when the original reads x / y before a
  VU0 block and z after it, pass pointers and dereference in the body (`im_xyzp`, 0x2241A0).
- *`(u64)` of a float* is a `jal __fixunssfdi` (0x2254F0; see section 3 step 4 for the link).
- *A call's pointer argument loaded first* = computed in a statement before the call
  (`p = t[5 + n++]; f(p, ...)`, 0x225BF0).
- *Stop an `i * 4` IV with a `u32` index*: `m->f80[(u32)i + 2]` (0x228730).
- *Compare operand order through a pointer IV*: `for (i = 0, p = ids; ...; i++, p++) if (*p != D)`
  (0x228730).
- *The game's MIN as one assignment*: `ub = SL_MIN((f32)(w - 1), ua + du);` with
  `#define SL_MIN(a, b) ((a) > (b) ? (b) : (a))` fixed rotated f20-f23 that the two-step
  `ub = ua + du; ub = (wm1 > ub) ? ub : wm1;` gave (0x224AC0).
- *s16 field minus an int*: `o->f1B8 = o->f1B8 - k;` (`-=` sign-extends k first; 0x153770).
  `lhu` of an `s16` field in a test: `(u16)o->f194`.
- *What a load is matched on*: globals on symbol + offset, pointer loads on the base pointer,
  and any pointer store kills every pointer load (§6 "Re-reads"). So `Atk *t = o->m.f30->f14;`
  makes every later `o->m.f30` reuse the load; through `Mov *mv = &o->m; t = mv->f30->f14;`
  (another base pointer) the original's later reloads stay (0x15C240). An `addiu s0, s1, 0x1E0` repeated in a tail = an inline with its own
  `Mov *mv = &o->m;`.
- *`addiu s0, s3, 0x1E0` inside each switch case* (not at entry): a `Mov *mv = &o->m;` declared
  in each case block; one function-scope initialised `mv` is computed at entry (0x159340).
- *Materialised `&&` sign-extended before a bit store* (`sltu; beqz; ...; dsll32/dsra32 24;
  andi 1; sll 1`): `o->b19F_1 = (s8)(func_00278100(o) && !o->b19E_2);` (0x151C00).
- *`andi 1` kept between `sltu` and the bit store's `sll`*: `mv_b1(mv, r->f2E ? 1 : 0);` -
  with `r->f2E != 0` (inline or direct) MWCC drops the `andi` (0x159340).
- *Two `addiu`s for table base + constant index* (`addiu v1, 0x10; addiu s1, v1, 0x5E8`; plain C
  folds to `+0x5F8`): the index added in an inline that takes the table base,
  `inline Rec48 *fx(Rec48 *t, int i) { return &t[i]; }` called as `fx(FXT, 21)` (0x155830).
- *A field loaded in the delay slot of the first float test and stored later*: read it into a
  block-local before the `if`: `{ f32 h = GND(o)->f10; if (mv->f44 < -0.0001f &&
  o->f40.y > 0.0001f + h) { o->f40.y = h; ... } }` (0x155830).
- *Identical inline asm text is not independent*: in 0x152DA0 merely DEFINING an unused
  `static inline` with `__asm__ __volatile__("abs.s %0, %1" ...)` changed the colouring of the
  unit's non-volatile `fabsf_ee` (`lwc1 f0; abs.s f1, f0` vs `lwc1 f1; abs.s f1, f1`) - so
  adding such a helper to a unit can move other functions; re-run `--data` on the whole unit.

**Field (batch 24; docs/notes/batch24.md)**
- *Bounds test of a `u8 *` pair with `lbu; bltz` and the fail block (`b J; a0 = 0`) before the
  lookup*: one `||` condition with `(int)` casts (an int-parameter helper or `&&` materialise 0/1):
  ```c
  if (c == NULL || (int)c[0] < 0 || (int)c[0] >= 0x20 || (int)c[1] < 0 || (int)c[1] >= 0x20)
      return NULL;
  return ((FldCell **)h->f4)[c[1] * 32 + c[0]];          /* fld_cell, 9 Field functions */
  ```
- *`sltu; xori 1; beqz` on a plain int parameter*: `int z = !(on != 0); if (z) ...` (`!on`,
  `(on != 0) == 0` and `int f = on != 0; if (!f)` all test the register directly).
- *Inner loop guard unfolded (`slti at, s0(=0), 2`) but the outer one folded (`blez n`)*:
  `opt_propagation off` on the function and the outer loop written out:
  `i = 0; if (h->f54 > 0) { do { for (j = 0; j < 2; j++) ...; i++; } while (i < h->f54); }`.
  **The full form (ObjAction, batch 39)**: a loop whose guard keeps `j = 1` (`sltu at, s0, v0`)
  *and* recomputes `j*3` / `j*4` every iteration (no strength-reduced IV) *and* leaves a float
  constant store in the loop = `opt_propagation off` + `opt_strength_reduction off` +
  `opt_loop_invariants off` on the function; then write by hand every fold / IV / hoist the
  original still has: a constant-bound outer loop as `i = 0; do {...} while (i++, s++, i < 50);`,
  a folded `beqz n` guard as `if (n != 0) do {...} while (i < n);`, an IV the original keeps as
  `off = 0; ... off += 0x70;`, a table load after the guard as `n = D_0039C740; j = 0; if (j < n)
  { tbl = D_0039C73C; do {...} while (j < n); }`, an early `lui` mask as `u32 m = 0x100000; fl = D
  & m;` (0x2BA650 MATCH; 0x2BB4A0 3 bad; 0x2BA400 28 bad, MATCH in batch 42 with §6 "Re-reads"). `&D_0039C71C[j]` into an `ActEnt *e`
  local fixed a base/index swap of the `addu` (0x2BA400). Loads the original re-reads after
  stores in a loop are aliasing re-reads, not this pragma (0x18AAF0 / 0x18AC90 got worse):
  the cause is the incomplete-array declaration, the fix a struct member (§6 "Re-reads").
  **Superseded (batch 90)**: both forms are an enum-typed counter for the guarded loop and plain
  `for` loops, no pragma (all four functions applied in batch 91) - §6 "Loop pragmas as plain C".
- *64-bit halves*: `h += (int)(*k->f0 >> 32); h += (int)(*k->f0 & 0xFFFFFFFF);` with the
  dereference repeated (CSE'd); `u64 a = *k->f0;` locals colour the loads differently.
- *A variable-bound loop the original unrolls 8x*: read the bound into a local first
  (`u32 n = h->f54; for (i = 0; i < n; i++)`); a field bound re-read per iteration stays rolled.
- *Row pointer first*: `(tbl + ia * w)[ib]` gives `tbl + ia*w*2`, then `+ ib*2`;
  `tbl[ia * w + ib]` adds the indices first.
- *`addu off, base` (offset first) for `base[i].f`*: a local `FldNode *base = h->f100;` -
  `((FldNode *)h->f100)[i].f` gives `addu base, off`.
- *Switch inside an `if` that materialises v0 = 0/1 with a `b L; nop` stub after the default*:
  put the `if`, the switch with `return 1;` / `return 0;` cases and both trailing `return 0;`
  into one inline (`fb_ok`, 0x18FB90); a local `r` assigned in cases lands in `a0`.
- *Locals 4 bytes apart on the stack* (0x1C / 0x18 / 0x14) where `u16` locals pack 2 apart:
  `u8 p[2]` arrays with `*(u16 *)p = v;` (0x190220).
- *A load the original schedules above an aliasing store*: read it into a local between the
  stores (`*(u16 *)p0 = ...; k = e1->f0->f9; *(u16 *)p1 = ...; f(k, p0, p1);`).

**Field (batch 29; docs/notes/batch29.md)**
- *One s-register for an allocation size and a later counter* = the same variable reused:
  `n = h->fF9; cells = alloc(n * 2); dirs = alloc(n); n = 0; ... dirs[n] = j; n++;` (0x190350).
- *Record-offset IV set with `daddu sN, zero, zero` under `opt_propagation off`* (ours: `sll sN,
  i, 7` from the unpropagated `i = 0`): an explicit byte-offset local declared before the write
  pointer, `u32 off; u16 *w; ... off = 0; do { r = (FldCell *)((u8 *)h->f50 + off); ... off +=
  0x80; } while (i < h->f54);` (0x190350).
- *`sltu; xori 1; beqz/bnez` as a loop condition*: `while (tm_ok(&done))` with `static inline int
  tm_ok(int *f) { int z = !(*f != 0); return z; }` (or `while (z = !(done != 0), z)`); `!done`,
  `done == 0` and `(done != 0) == 0` test the word directly (0x1905D0).
- *`opt_rebuildconditionals off` for constant arms other than 0 / 1*: `bnez c; b J; li 0` / `li 2`
  = `if (!(fl & 1)) d = 0; else d = 2;` under the pragma (without it every spelling gives `beqz`
  with `d = 2` first); there `return s ? r : !(r != 0);` gave the `b end; nop` tail (0x18F0F0).
- *`abs.s` right after its `sub.s`, the next constant's `lui` after it*: `__asm__ __volatile__(
  "abs.s %0, %1" ...)`; the non-volatile form lets the `lui` move above the `abs.s` (0x18FCA0).
- *A caller uses `v0` after calling a `void` C function*: give that function the result of its
  callees (`if (...) return func_0018F050(p); else return func_0018F0F0(p);`) - same bytes, it
  still matches (0x18F010 for 0x18EC20 / 0x18EE10).
- *A pointer field loaded right after the first field read*: initialise the local at its
  declaration (`FldInfo *info = (FldInfo *)part->p;`); assigned after the first statement it is
  loaded late (0x18CCD0).

**sc_ctrl (batch 31; docs/notes/batch31.md)**
- *Static callee picks the copy register* (0x182150 -> static 0x182130): merged into
  "Static callee keeps registers; v0 is live at the exit" under Register assignment.
- *`default: return;`* in a switch whose cases end in `break`, when the original's default is
  `b L_ld; nop` and the case-0 call's `b L_jr; ld ra` (the plain switch fills the other branch's
  delay slot; every case order / fall-through gave 4 bad; 0x188E60).
- *Two plain locals in a1/a2 swapped*: declare them in the opposite order of their loads
  (`u32 c = d->f1724; u32 n = d->f1700;`, loads 0x1700 first; 0x18AE30) - the s-register rule
  holds for temporaries too.
- *`x == 1 || x == 2` gives `addiu -1; sltiu at, 2`*; the literal `(u32)(x - 1) < 2` gave
  `sltiu v1` (`> 1` / `<= 1` also give `at`; 0x182500).
- *Arrays inside a unit's .bss work area addressed from its first label* (`addiu %lo(D_004C7840)`,
  index, `sw 0x1BA8(v1)`): the cast base, `((ScBlk *)&D_004C7840)->f1BA8[p[0]] = ...` (0x189410).

**sc_ctrl (batch 33; docs/notes/batch33.md)**
- *First exit test of a `for (;;)` materialised* (`andi; sltu; xori 1; beqz`, original `andi; bnez`):
  MWCC turns `if (x & 8) return;` at the top of an endless loop into the loop condition; write
  `if ((c[0] & 8) != 0) return;` (0x182270, 0x182380; `while`, `do`, `goto` and `break` forms
  all stay materialised or get worse).
- *Address kept in an s-register but set after an early-return test* (`bnez; nop; lui s1`): a
  plain pointer assigned after the test, `u8 *c; if (D[0] & 0x20) return; c = D_004C952C;` -
  `u8 *const c = D_004C952C;` is set at entry, a block-local one changed the loop (0x182270).
- *t-register order of `buf + ofs[k]` and `tbl[k]`*: a `u32 k = p[2];` index local (the same
  byte index used for the offset table and a pointer table) swapped t0/t1 and a2/a3 into the
  original order (0x182190, 0x182090).
- *Materialised `xori; sltu; beqz` on a u16 compare*: `u8 z = r != 0x184; if (z) id = r;`
  (an `int z`, `(r != 0x184) != 0` and the plain `if` give `beq`); an inline returning `u8`
  works too (0x185E40).
- *Double-evaluated s16 min inside MAX* (`slt; ... dsll32/dsra32 16` twice, the fields loaded
  once): `u->f52 = MAX(sc_lt16(u->f50, u->f4E), 0);` with `static inline s16 sc_lt16(s16 a,
  s16 b) { return a < b ? a : b; }`; the argument order decides which `lh` gets which register
  (0x1871C0).
- *8-byte float pair copied with `ld; sd`, both bytes read before the float stores*: read the
  inputs into int locals and copy as u64 - `int a = (u8)p[0]; int b = (u8)p[1]; pt.x = 1000.0f
  * a + 500.0f; ... *(u64 *)D_004CA8B0 = *(u64 *)&pt;` (an aligned(8) struct assignment copies per
  member with lwc1/swc1; reading `p[1]` after storing `pt.x` re-reads it; 0x189D90).
- *Which arm follows the compare*: `slt at, a, b; bnez` to the `a < b` arm with the other arm
  falling through = `if (b <= a) { ... } else { ... }` (`a >= b` / `!(a < b)` keep 2 bad; 0x189370).
- *Byte-copy loops*: in `e[0] = *src++; m = e[4]; for (j...)` the original loaded `e[4]`
  first: `m = e[4]; e[0] = *src++;`; declare the loop's `u32 j; u32 m;` before the initialised
  pointer locals for the original j/d registers (0x186220, 0x186320).

**sc_ctrl (batch 36; docs/notes/batch36.md)**
- *Bool built in two steps* (`andi 1; beqz L; li r,0 / and; sltu; xori 1; beqz L; nop; li r,1`):
  an inline with the result first and the second test double-negated: `int r = 0; if (u->flags &
  1) { int z = !((u->flags & 0xC40002) != 0); if (z) r = 1; } return r;` (`&&` if-converts; 0x185D60).
- *Parameter reused for a call result*: `id = func_00185E40(id);` copies the other parameter in
  the jal delay slot and gives the result the higher s-register (`u32 i = ...` swapped s0/s1).
- *Field load in the delay slot of the `p[0] == 0` test* (`bnez v0; lw v1, 0x10(a0)`): read it
  into a local first, `g = u->f10; if (p[0] == 0 && g < 0x70)` (0x186B80, 0x186E20).
- *Upper clamp `slti at, v, 20; bnez skip; nop; li 19`* = `v = v > 19 ? 19 : v;` (`if (v > 19)
  v = 19;`, `MIN(v, 19)` and `v < 20 ? v : 19` all differ; 0x183130, 0x183200).
- *A local read on a path where it is never set lives in a1* = a second parameter: `if (s == 2) k
  = 0x54; else if (s == 3) k = 0x55;` then used -> `void func_00183200(int m, int k)` (inferred).
- *A call argument loaded before a ternary argument*: read it into a local first, `UnitInfo *inf =
  u->info; func_0031E9A0(inf, (f & X) ? a : b, p[0] + 1);` (inline, the ternary is evaluated first).
- *64-bit counter add with unsigned clamp* (`dsll32/dsra32` or `dsrl32`, `daddu`, `sltu`): `u64 s =
  (u64)v + D_004E2FC8[0];` (int global), `u64 s = D_004E0BF8[0] + (u64)(u32)v;` (u32 global, `lwu`).
- *Pointer passed straight to an inline folds the member offset* (`addiu %lo(D+0x80); lw 0`); a
  block-local `Unit88 *u = &D.unit[i];` keeps `lw 0x80(u)` (0x189CE0).

**sc_ctrl (batch 37; docs/notes/batch37.md)**
- *1-bit field set from a bool with `sltu; xori 1; sltu; xori 1; andi 1; sll 2`*: `b.b2 = !f ? 0 :
  1;` (also `!(!f != 0)`, `!(f != 0) ? 0 : 1`). `!(f == 0)` gives `xor; sltiu`; `f != 0`, `!!f`,
  `f ? 1 : 0`, `!(!f)` fold to 4 instructions (0x187540, where the byte flags take `f != 0`).
- *`b join; nop` then `join: b epilogue+4; ld ra`* after an if/else of two calls = an explicit
  `return;` after the if/else; without it the first arm ends `b epilogue+4; ld ra` and the
  outer arm `b; nop` (0x189BA0; it also fixed one of the two spots of the parked 0x1898D0):
  ```c
  if (p[0] == 0 && u->f10 < 0x70) { Rec6C *g = &D_004E5BE0.grp[u->f10];
      if (p[1] == 0) func_001DC5F0(g, (s16)p[3]); else func_001DC5A0(g, (s16)p[3]); return; }
  ```
  The `Rec6C *g` local shares one address computation before the `p[1]` test; the expression
  in each arm was computed twice.
- *Local copy of a .data table as `lwc1/swc1` word pairs* (each word its own `lui`/`%lo`, splat
  labels D_00363210..38): `extern int D_00363210[];` and `ScIdx11 t = *(ScIdx11 *)D_00363210;`
  (`typedef struct { int v[11]; } ScIdx11;`). An `extern ScIdx11 D_00363210;` copies with
  `lq/sq/ld/sd` (it assumes the extern 16-aligned; 0x183440). The same form matched 0x183550
  at once (`ScIdx10` of D_00363240).

**sc_ctrl (batch 40; docs/notes/batch40.md)**
- *A list and its count inside a big block object* (the walk `lui a0, 1; addu a0, base, a0; lw
  0x68B0(a0)` from the block's own base register, the count re-read with its own `lui` after
  every list store): make both real members of the block's struct and use them directly,
  `D_004E5BE0.list[k]` / `D_004E5BE0.n` (0x1884E0). A cast-base view `((ScBig *)&D_004E5BE0)->n`
  keeps the count's address in a register (CSE), separate externs hoist the count out of the
  copy loop (no alias with the list). This is rule (3) of §6 "Re-reads" (a variable-index
  store into the same object).
- *Walking pointer in the base's register*: `ScEnts *const d = &D_004C7970; u32 i; ScEnt *e;`
  with `for (i = 0, e = d->e; ...)` gives d / e one register (a1) and i a2; `ScEnt *e` declared
  before `u32 i` swaps them (0x18BB20, every init / increment order the same).
- *Call argument already in a0, the result variable a copy* (`addu a0, v1, a0; ...; daddu a1, a0`
  in a delay slot, then `jal f` with no a0 set-up): test one pointer and assign a copy,
  `Unit88 *w = &D.unit[j]; t = w; if (!sc_unit_ok(w)) return; if (w->flags & 0x30) t = f(w);`
  (0x18A120; testing and passing `t` itself adds `daddu a0, a1` before the jal).
- *`slt at` vs `slt v0` in a loop exit test of a byte field*: `if (m > q->f3) break;` gave the
  original `slt at, v0, v1`, `q->f3 < m` gave `slt v0` (0x182550); `for (p = &T[0x3F], j = 0x3F;
  i < j; ...)` puts `j = 0x3F` into the guard's delay slot (`j` first: before the branch).
- *u8 parameter confirmed from the callee alone*: `daddu s4, a3` at entry, `andi v1, s4, 0xFF`
  before each compare and `daddiu s4, zero, 6` for a constant = `u8 d` (not `int`); the caller
  0x186000 (passing `lbu` values) still matched with the narrowed prototype.

- *Index register picked by a repeated SPR read*: `f50[k ^ 1]` / `f50[k]` with an `int k = SPR(int,
  0x150);` local put k in a0 (20 bad); the SPR expression written twice (CSE'd into one `lw`) gave
  the original a1 (0x1CEE10, 0x1CEB30, 0x1CECA0):
  ```c
  vu0CopyMatrix(h->f50[SPR(int, 0x150) ^ 1].m, h->f50[SPR(int, 0x150)].m);
  ```
- *A flags parameter kept in a t-register across a call* (0x1CEE10 across the static
  func_001CDAA0): merged into "Static callee keeps registers" under Register assignment.
- *Consecutive narrowing list scans*: `for (p = head; p; p = p->next) if (A) break; for (; p; p =
  p->next) if (B) break; ...` - each loop's own guard is the only NULL test; an extra
  `if (p != NULL)` around a scan adds a second `beqz` (0x1CB580).

**effect (batch 38; docs/notes/batch38.md)**
- *Group k > 0 kept as base + offset, group 0 folded* (`addiu %lo(D+0x350); lw 0xF4(v1)` but
  `lw %lo(D+0x33C)` for group 0): one plain pointer, reassigned: `FxGrp *g; g = &D_0057EA50[1];
  ... g->h1 ...; g = &D_0057EA50[0]; ... g = &D_0057EA50[3]; ...` (0x1CF6C0). Block-scope `const`
  pointers, an inline `fx_grp(k)` or the cast base fold every group when each has one use.
- *A pointer defaulted to the scratchpad matrix* shares the SPR `lui` and stops taking v0 on the
  uninitialised path: `Mat *m = (Mat *)0x70000000;` then reassigned from call results; a variable
  defined only by call results coalesces with v0 [I] (0x1CCC00).
- *A record sub-pointer kept unfolded* (`addiu v1, a1, 0x10` in a delay slot, then `lwc1 0xC(v1)`):
  an identity inline into a local, `FxAnim *an = fx_vp(&d->anim);` (`&d->anim` directly folds into
  `lwc1 0x1C(a1)`); an inline predicate `return a && b && c;` materialises 0/1 here (0x1C6EF0).
- *Parameter order moves a copy into a delay slot*: `(..., u32 f, f32 ang, f32 r, int k)` fills
  `bc1f`'s slot with `daddu s0, t0`; `int k` before the floats put the next `lui` there (0x1CA580).
- *Global vector addresses loaded at entry in declaration order* (a3 / a2 / a1 before any block):
  plain locals `u8 *p60 = D_00364B60; u8 *p70 = D_00364B70; ...` (0x1CF860).
- *Per-loop init order in an unrolled loop*: with `FxRel *e; u32 i;` the first loop needs
  `for (e = ..., i = 0; i < 9; e++, i++)`, the two call loops `i++, e++` (0x1D2130).
- *Inline arm order*: `if (n != 0) return RAND_SP() % n; return 0;` lays the zero arm after the
  roll; `if (n == 0) return 0;` first gives `bnez; b; daddu` (0x1CB040).

**effect (batch 44; docs/notes/batch44.md)**
- *Call arguments left unset by some switch arms* (the original passes whatever a1 / a2 hold at
  entry, i.e. the parameters): uninitialised locals, set only in the arms that set them, are
  coalesced into the argument registers (0x1CE920, MATCH in 1 run):
  `int f; int id2; int s; switch (id) { case 4: case 0x55: case 0x56: f = 0; s = 1; break;
  ... case 3: id2 = 4; s = 1; break; } r = func_001CD830(id, f, id2, o);`
- *Constant vector stores before the arithmetic of the same arm*: `ax.x = 0.0f; ax.y = 0.0f;
  ax.z = 1.0f; ax.w = 0.0f; k *= a->fC; c = &a->v70;` gives the original `sw 0; sw 1.0; sw 0;
  sw 0`; written after `k` / `c`, the 1.0f store (it needs a `lui`) is scheduled last (0x1C9020).
- *Product operand order through a local*: `X * n->f0` in one expression puts the loaded field
  first (`mul.s f1, f1(t), f2`); `f32 a = (f32)(c * 2) * (dt * dt); n->fC += a * n->f0 / dt;`
  keeps `mul.s f1, f2(a), f1(t)` (0x1CB250).
- *Inline predicate with a preset flag, on the record pointer*: `static inline int
  fx_l_fading(FxLists *e) { int t = 1; if (!(e->f34 & 0x400) && !(e->f34 & 0x800)) t = 0;
  return t; }` keeps the branches (`li 1` hoisted out of the loop, `daddu t0, a2` in the first
  delay slot); the same body on a `u32 f` parameter, and `return a || b`, give `sltu` (0x1CD5A0).
- *A 16-qword DMA/GS packet through inline returns*: `pk_w4(p, a, b, c, d)` (4 words, `return
  p + 4`) and `pk_ad(q, d, a)` per qword - every store folds to `off(s5)` of the base while the
  returned pointer is a chain of 16 `addiu +0x10`; GS words as plain `(u64)i << 32 | (u64)j << 48`
  (int: `dsll32; dsra32`), `(u64)u` of a u32 (`dsrl32`) - 0x1D2700, MATCH in 1 run.
- *Struct sizes from the pools*: FxSub has a Mat at 0x320 (FxNodeA 0x380 = the Fx55F3A0 record,
  FxNodeB 0x390 = Fx526730); FxGrp = FxN1 + FxN2 + FxLists fake nodes (0 / 0x110 / 0x230) + tails.
- *Park on sight (new)*: an init loop the original unrolls 5x with a `mult` per copy (index
  `i + k` multiplied in each copy, no strength reduction): our forms stay rolled with pointer IVs,
  or (struct view with the fake nodes as members) unroll 5x but strength-reduced, also under
  `opt_strength_reduction off` / the loop trio (0x1C6870, 6 runs, best 42.3%).

**ModelSugo6 (batches 41, 43, 46; docs/notes/batch41.md, batch43.md, batch46.md)**
- *abs.s with a matching constraint*: `mov.s f0, f12; abs.s f0, f0` while the input stays live,
  in place (`abs.s f12, f12`) once it is dead = `"abs.s %0, %0" : "=f"(r) : "0"(x)`
  (`static inline f32 fabsf_m(f32 x)`); StgTexture's `"abs.s %0, %1"` gives `abs.s f0, f12`.
- *Table-slot address computed before an allocation call* (`addu s1, base, i*4` before
  `jal func_00102D80`, then `sw v0, 0(s1)`): store, then reload, `D.a[i] = alloc(..); p = D.a[i];`
  (`p = D.a[i] = alloc()` computes the address after the call).
- *Base register for the later accesses only* (first reads folded `lw %lo(D+off)`, the stores
  after a call through `s0 = &D`): declare `SgBlk *const b = &D_005C5C30;` first, write the
  early reads as `D_005C5C30.x`, the rest as `b->x` (0x2E9080).
- *Table right after a header kept as its own pointer* (`addiu a0, t, 0x10` once, then `addu
  v0, a0, k*8; lw 0(v0)`): `SgTexEnt *e = (SgTexEnt *)(t + 1);` - `t->ent[k]` folds the 0x10.
- *The alias model also orders the schedule*: an incomplete `extern T X[]` load lets an
  earlier pointer store move above it; a sized `extern T X[7]` keeps both loads above (0x2E7080).
- *`slt at` for a loop test against a computed bound: write the bound first*:
  `for (i = 0; (D_005C127F[0] == 1 ? 0x50 : 0x39) > i; i++)` (`i < (...)` gives `slt v1`).
- *Constant-arm ternary in a loop bound = `opt_rebuildconditionals off`*: the pragma adds the
  padding nops (`bne; nop; b J; li 0x50; nop; L: li 0x39; nop; J:`). Pragma scope = the state at
  the END of the function (an inline defined under it gets nothing; in-body on/off pairs act as
  the last state). 0x2E9140 was parked because its colour select also got nops under it (solved
  without the pragma by an enum-typed target, select study; applied in batch 55); in
  0x2E72F0 (batch 46) only the select inside the loop condition got them, its if/else
  assignments and if-else-if chains came out like the original.
- *Base-register sharing between a pointer IV and a lookup into the same symbol*: in 0x2E9140 the
  u8-index form `D_005BE140[0x2E73 + k * 0x30]` keeps the original's rematerialised `lui/addiu`
  (not `SG_GAME->pl[k].f23`); but in 0x2E72F0 the cast-base member `SG_GAME->pl[k].f14` was right
  (offset kept in `lbu 0x2E64(a3)`), the byte form folded 0x2E64 into `%lo`. Try both.
- *Constant arm first*: `if (k >= 4) c = 4; else c = tbl[k];` for `slti v0; bnez v0, Lload; nop;
  b J; li a3, 4` (`k < 4 ? tbl[k] : 4` gives `slti at; beqz at`).
- *Pass-through float parameter*: a caller's `mov.s f12, f20` before `jal` of a function that
  never writes f12 and calls on = that function takes a float and passes it on.
- *1-bit unsigned bitfield tested with `!= 0`* keeps the redundant `sltu`: `dsll32 27; dsrl32 31;
  sltu v1, zero, v1` = `f = pl->f24.b4 != 0;` (bits from the low end).
- *Call result plus a parameter, result first* (`add.s f12, f0, f20`): `r = f(p); r += t;`
  (also `r = r + t` / `r = t + r`); `r = f(p) + t` and `t + f(p)` both give `add.s f12, f20, f0`
  (0x2E7D30, batch 46).
- *A constant store beside the stores of a computed value*: the original's `lui 1.0; sw m[1].y`
  between the madd constants and the `swc1`s came from writing it AFTER the arithmetic
  (`m[2].z = m[0].x = 0.6f - 0.1f * vu0Micro00(x); m[1].y = 1.0f;`); written before the
  arithmetic it is scheduled above the VU0 block (9 bad; 0x2E88B0, batch 46). Same mechanism as
  effect 0x1C9020 above, the other way round.
- *Select of two u8 table loads compared with an int*: `(int)` on both arms drops the `andi
  0xFF` after the join (`i == (f == 1 ? (int)T[a] : (int)T[b])`; 0x2E72F0, batch 46).
- *The order of initialisers picks a `lui` temp*: `int found = 0; int f = D_005C127F[0];` gave
  the original `lui a3` + `lbu t0`; `f` initialised before `found` gives `lui v1` (4 bad; any
  order with the `found = 0` first matches; 0x2E72F0, batch 46).
- *`addiu` vs `daddiu` for a local's constants*: `int` locals got `addiu`, a `u8` local `daddiu`
  (and an `andi 0xFF` where it is copied into an int: `b = c;`) - 0x2E72F0, batch 46; the same
  rule as the switched-on `u8` parameter below.

**cmnparts (batch 50; docs/notes/batch50.md)**
- *Stack parameters pin widths*: a `u8` parameter that arrives on the stack (9th or later) is
  read with `lbu` from its slot; `lw` = `int` (1300 / 1360 / 18F0: the alpha passed along a chain
  of wrappers). A `u8` register parameter passed on to an `int` parameter gets an `andi 0xFF` at
  the call, so a wrapper chain with no `andi` anywhere has ONE width throughout - pin it at the
  end that loads it. A caller's `andi` alone is ambiguous: `int` -> `u8` parameter and `u8`
  variable -> `int` parameter give the same mask (BriefingCmnParts: `u8 h` -> int alpha).
- *i * const and &e[i] recomputed in every iteration (no IVs), nothing else odd*:
  `#pragma opt_strength_reduction off` alone around the function (0x1AE940, MATCH; the trio was
  4 bad; since batch 90 `(u32)i` in both accesses instead - §6 "Loop pragmas as plain C" (B)). A
  store to the work block before the loop written to the global directly (`D.tex.buf
  = alloc()` gives `%lo(D+0xAC)`), the loop through the plain `CpTex *w = &D.tex;` (`lw 0x1C(s1)`).
- *Address-taken locals filled by a call, then stored through a pointer*: read them into plain
  locals in the original's load order before the stores (`b = hh; a = ww; w->f80 = 0xC; ...
  w->f84 = a; w->f86 = b;`); used directly, each `lw` is ordered after the preceding store
  through `w` (0x1B29D0).
- *`addiu v0, zero, -1; pcpyld v0, zero, v0` before `bne`*: just `u64 t = D; if (t == -1)` (0x1B0150).

**cmnparts (batch 52; docs/notes/batch52.md)**
- *Init block of several records, stores scheduled into a jumble*: look for field GROUPS in the
  original's store order, not single stores. 0x1B2660 (48 stores, 4 interpolators): the first
  stores were `cur[0..3], time, a0` of records 0, 2, 1, 3, the rest `tgt[0..3], a1, len` - writing
  "FROM part of 0, 2, 1, 3, then TO part of 0, 2, 1, 3" matched (natural record order 6%, FROM
  0213 + TO 0123 75%, + TO 0213 MATCH); 0x1B2840 the same with the fifth record's cur/tgt PAIRS
  (`cur[k] = tgt[k] = v`, k = 0, 1, 3, 2) between them. One `--variants` run per idea.
- *A value picked from globals in several branches, each branch with its own `lui/ld` and `b` to
  a join, two failing branches sharing one tail load*: an inline helper with early `return`s and
  one final `return D2;` (`if (c & F) { if (i < 0x191) return D1; } else { if (D2 == -1) return
  D1; if (c < n) return D1; } return D2;`, 0x1AF990 - the function parked for colouring, but this
  block came out exact); the same as an if / else-if chain assigning a local gave another branch
  layout (the D2 loads not shared).

**SceneTitle (batch 54; docs/notes/batch54.md)**
- *A const table read through a register base, last element first* (`lui t2; addiu t2, %lo(D)`
  as the 2nd/4th instructions, then `lh 6(t2)`, `lh 4(t2)`, `lh 2(t2)`, `lh 0(t2)`): a `const T
  *const t` declared in an inner block AFTER the first stores, and the four values passed to an
  inline as value arguments (they are loaded last to first); a plain `t` folds every load into
  `%lo(D+k)`, `t` at function scope puts its `lui` first (7 bad), 72 store orders never matched
  (0x2A6020):
  ```c
  D.f171 = 0; D.lerp[5].a1 = 0; D.lerp[5].len = 0xF;
  { const s16 *const t = D_0038D518; st_lerp_to(&D.lerp[7], t[0], t[1], t[2], t[3], 0x80, 0x1E); }
  ```
- *`daddu v1, zero, zero; sb v1, off(base)` in the else arm, the `sb` duplicated into both arms* =
  one ternary assignment from an `int` copy of a u8 field: `int n = w->f18A; w->f18B = n ?
  st_rand() % n : 0;` (`u8 n` adds an `andi 0xFF`; an if/else stores `sb zero`; 0x29DAD0).
- *A byte list walked by index with the member offset in the load* (`addu v0, base, i; lbu
  0x7E(v0)`, the store's address `addiu a1, v0, 0x7E` CSE'd, ONE `lui/addiu` of the block at
  entry for both loops): a plain local struct pointer, `StFlags *t = &D_005C19F0; ... t->c[i]`;
  the global `D_005C19F0.c[i]` strength-reduces each loop into a pointer IV with its own `lui`
  (no pragma needed with the pointer; 0x2A8900 / 0x2A8980 / 0x2A8A20 / 0x2A8AA0).
- *`slti at` in the exit test of a constant-bound loop with a call in the body*: `for (i = 0x305;
  i <= 0x31E; i++)` (`i < 0x31F` gives `slti v0`; 0x2A6D50) - the bound-spelling rule below.

**SceneTitle (batch 56; docs/notes/batch56.md)**
- *A big scheduled block of record set-ups (40-70 interleaved `sh`/`sb`, one `lui` per store,
  each table through its own register base)* = a sequence of small inline "commands" with VALUE
  arguments, each table pointer `const s16 *const t` in its own block (macros `ST_TO` / `ST_PUT`
  / `ST_AT` in src/SceneTitle.c; 11 phase set-ups 0x2A44A0..0x2A5D50 matched). Two things decide
  the schedule: (1) the inline bodies, written in plain field order (`tgt[0..3], a1, len`;
  `cur[0..3], tgt[0..3], len, time, a0, a1`; `cur[0..3], time, a0`) - a "from-to" record is two
  commands (`ST_AT` then `ST_TO`), not one inline with both rects; (2) the statement order: sort
  the records by the position of their LAST store in the original (not the first), then move a
  12-store "put" one or two places earlier and a lone constant store (`D.f171 = 0;`) to the end.
  Generate 6-8 orders per `--variants` run with a small script; decoding the original's stores
  into `lerp[k].field = table[i]` lines (and ours from `--keep` + objdump) shows where the orders
  part (docs/notes/batch56.md, "Method").
  **Tool (batch 58): `tools/store_decode.py`** does the decoding for any function. `store_decode.py
  0x2A3A10` prints the original's stores in order (`sh W.lerp[3].tgt[0] = D_0038D528[0]`, `call`
  lines), the records by LAST store (the order to write the commands in) and by first store, and
  each record's stores; `--src src/<unit>.c` compiles the unit and prints ours side by side (`|` =
  differs); `--variants v.c` gives one line per variant (`stores 189/189 set ok  same-place N
  in-order M`: same stores in any order, equal at the same index, longest common subsequence -
  rank orders by in-order, then read `--side NAME`). Work blocks are named with `--base
  W=0x5C1860,0x190` / `--rec W.lerp=0x5C1868,0x14,18,lerp`; SceneTitle's (O / W / F, StLerp fields)
  are applied by themselves. Other names come from the last link (`build/SLUS_214.62.elf`).
- *Stores folded `%lo(D+off)` before a branch, `off(reg)` through one base register after it*:
  `StWork *const w = &D;` at function scope, the first block written through the global
  (`&D.lerp[k]`), everything after the `if` through `w` (`&w->lerp[k]`); 0x2A4E50 / 0x2A5630.
- *Second early-return test kept as `slti at; bnez at, body; nop; b epilogue+4; ld ra`*: ONE
  condition `if (D.phase < 6 || w->phase > 0xC) return;` - two `if (..) return;` merge the second
  into `beqz at, epilogue` (13 other forms - nesting, else, goto, do/while, pragmas - did not;
  0x2A37B0 / 0x2A38E0).
- *`andi v0, v1, 0x80` scheduled before `andi s2, v1, 0x7F`* (the 0x7F value CSE'd into an
  s-register for two calls): the flag as `(v & 0x80) ? 1 : 0`; `(v & 0x80) != 0`, `!!`, locals in
  any order all put the s2 `andi` first (0x2A8B20; its sibling 0x2A8CB0 without the CSE matched
  with `!= 0`).
- *`slti at, n, 0; beqz at` on a u8 field passed to an `int` inline parameter* (an impossible test
  MWCC keeps) = `if (n <= -1)`; `n < 0` gives `bgez` (0x2A64F0).
- *Each table load ordered after the store before it* (`lh r[1]` only after `sh tgt[0]`): the
  table passed to the inline as a POINTER and read in the body (`l->tgt[1] = r[1]`); value
  arguments are all loaded first (0x2A64F0's `st_lerp_go`).
- *A global's `lw` scheduled right after the first store of a store run, its `sltu`/`sb` at the
  end*: write `w->f170 = D_005F4200[0] != 0;` as the SECOND statement (0x2A6910; as a local read
  first, or as the last statement, the load moves).

**SceneTitle (batch 58; docs/notes/batch58.md)**
- *`MATCH*` on a store blast = two stores swapped*: the harness masks the relocated offsets, so
  two records (or two globals) in the wrong order still look equal; `tools/store_decode.py
  --variants` shows it (`same-place 204` of 228). 0x2A3A10 (228 stores, reset of all 19
  interpolators): the last-store order AND the first-store order were both `MATCH*`; the
  natural record order (with 5 and 6 last, as the original lists them) was MATCH - put the
  natural order into every `--variants` run, not only the orders read off the schedule.
- *One temp in v1 instead of v0 in a void function, all calls on its paths to the exit are to
  same-unit functions* = every one of those callees is a `static` function defined above that
  never writes v0 (the "v0 is live at the exit" rule, transitively). 0x2A6680 (the phase
  switch) needed the 14 set-ups, func_002A3A10, func_0029DB30 AND func_0029DB30's callee
  func_0029DAD0 static. Test it cheaply before decompiling the callees: replace the calls by
  calls of static leaves that are already C (`MATCH*` = only the targets differ).
- *A byte re-read right after it was stored* (`sb a0, phase` then `lbu v1, phase` with its own
  `lui`): `switch (*(volatile u8 *)&D_005C1860.phase)`; plain C forwards the stored a0.
- *`sltiu at, v0, 3` for a u8 field*: `if (w->f7 < 3U)` (`< 3` gives `slti`; 0x2A6680).
- *A pointer parameter's NULL test kept although the caller passes `&local`*: write the test
  `if (p != NULL)` (or `!= 0`, `(int)p`) in the inline; a bare `if (p)` is folded away and the
  locals go to registers (0x29FB00's frames -> minutes / seconds / ms inline; an array, a macro
  with pointer locals and `opt_propagation off` did not keep the tests).
- *GS sprites / 3 x 3 frames*: PartsSugo6.c's `PF_SPRITE` / `PS_FRAME` shape matched at once
  (`ST_SPRITE` / `ST_FRAME`, 0x2A7790 / 0x2A7F90 0x800 each); the operand order of a summed
  y can differ between two sprites of one function (`ST_SY(h) + ST_SY(y)` in one, `y + h` in
  the other: 0x2A0C60, the addu operands).
- *rodata order inside a function (verified with a scratch compile)*: a function's literals come
  first, in order of first use, then its jump table; functions in source order. So a range
  holding asm jump tables, C literals and C jump tables in the original order builds once
  every literal user is C (SceneTitle 0x38D680-0x38D7C0: the asm jump tables of
  func_0029DB30 / func_002A6680 migrated, the build was OK before those two were C).

**SceneTitle (batch 63; docs/notes/batch63.md)**
- *An inline's result multiplied by a table value whose select (byte load, `lui` pair) comes
  AFTER the inline's code*: give the inline its own statement, `v = st_fmax(0.0f, v - 1.0f); out[1]
  = v * ST_V3(i)->y;` - in one expression `st_fmax(...) * ST_V3(i)->y` the select is hoisted above
  the `max.s` (25 bad; the swapped product 26 bad; 0x2A0180, MATCH in 2 runs).
- *A difference re-loaded in each arm* (`ST_V3(i)->x - ST_V3(k)->x` loaded for the test, then
  again in every branch): write the expression in the test and in each arm, no local; the
  `adda.s 0, a; madd.s s, d` of `out = a + s * d` follows from plain `ST_V3(k)->x + s * (...)`.
- *A variable set on two of three paths* (`if (f6 == 1) m = n - 1; else if (f6 == 2) m = 0;` and
  then `if (m == k)`): the original leaves it uninitialised on the third path - write it so, no
  default (0x2A0180).

**StateShop (batch 57; docs/notes/batch57.md; promoted in batch 60)**
- *Three global stores scheduled in reverse* (the original loads two .sbss words, then stores
  18C5, FA8, FC4): `D_004E2FA8[0] = D_0039C748; D_004E2FC4[0] = D_0039C74D; D_004E18C5[0] = 1;` -
  the constant store written LAST is scheduled first; 1 of 12 permutations matched, locals for the
  two loads did not (0x2DD4F0).
- *Record address with the base offset added after the index* (`addu v1, base, i*34; addiu t4,
  v1, 0x1E60`): a struct view of the table, `&((ShopTblSt *)D_00378680)->st[i]` (`ShopTblSt` = pad
  0x1E60 + `ShopSt st[]`); `(ShopSt *)(D_00378680 + 0x1E60) + i` folds 0x1E60 into `%lo`.
- *`(u32)i` on a cast-view index* (`GS->f4318[(u32)i]`) stops an `i*4` pointer IV where the
  original recomputes `sll; addu` per use; a `u32 i` loop counter does not (0x2DD4F0).
- *Two hoisted `lbu`s of one flag byte, no `andi 0xFF`*: read each bitfield through a cast,
  `((ShopBits *)D_004E18C9)->b4` / `->b5` (even to the same type, `extern ShopBits D_004E18C9[]`);
  `D_004E18C9[0].b4` / `D_004E18C9->b4` load the byte once and add an `andi 0xFF` per bit (0x2E35F0).
- *Pad words left uninitialised on a "neither player" path*: `int trig, rep` (not `u16`); u16
  locals add an `andi 0xFFFF` at the merge and move both to other registers (0x2E4510, 0x2E2110,
  0x2E4700; the uninitialised path coalesces them with a0 / a1).
- *Indexed pad test through one base*: `ShopPad *pd = &D_0043FA00[k]; if (pd->f64 & 1) return
  (pd->f65 & 1) == 1; return 0;` keeps `lbu 0x64(a2)` / `lbu 0x65(a2)`; trig / rep as
  `D_0043FA00[k].trig` (folded `%lo(+0x4C)`, as the original). The inlines `padn_ok` / `padn_trig`
  / `padn_rep` (StateShop.c, StateBattle.c).
- *`slti at` for a count test*: `else if (D.n62F > 1)` (`>= 2`, `!(< 2)`, `2 <=` give `slti v1`;
  0x2E2110). In the insertion loops every compare written bound-first (`lv > x`, `id > e2`) gave
  `slt at` instead of `slt v0`.
- *Fall-through zero store* (`slt v1, a, b; bnez v1, Lcompute; ...; b join; sw zero`) = `if (a >=
  b) p = 0; else p = ...;` (`!(a < b)` the same; `a < b` first or a ternary differ; 0x2DFEB0).
- *A loop bound read once before a loop with pointer stores* = a local (`lim = SGS->..; for (...;
  n <= lim; ...)`); the expression in the condition is reloaded every iteration (0x2DE520).
- *Set a bit once* (`and; bnez; or; sb`, the mask's `andi` after the address): an inline on the
  byte pointer with a `u8` mask, `static inline void shop_bset(u8 *p, u8 m) { if (!(*p & m)) *p
  |= m; }` called as `shop_bset(&f[n >> 3], 1 << (n % 8))` (computing the mask in the helper puts
  the `andi` before the address and swaps registers; 0x2E3720).
- *First compare from a register, later ones reloaded through hoisted addresses* (sorted
  insertion loops): a block-local copy inside the loop guard, `k = n; if (k > 0) { int lv =
  T12->r[id].f0; do { ... if (lv > T12->r[e2].f0) break; if (T12->r[id].f0 == T12->r[e2].f0) ...
  } while (k > 0); }` with the table as a struct cast view; the same expression in all compares
  is CSE'd, a local before the `for` is loaded before the guard (parked 0x2E3720, block exact).
- *`u32` for a long-lived id* (with `(int)id` where the original compares or divides signed)
  gave the original's register for it (a3 vs a2; 0x2E3720).
- *Member copies, not struct assignment*: `lbu/sb 4, lw/sw 0, lw/sw 8` (12-byte record) = `a->id
  = b->id; a->price = b->price; a->f8 = b->f8;` in that order; a 19-byte align-1 struct assignment
  is MWCC's `lb/sb` count loop (0x2DFD20, 0x2E03D0).
- *A 17-word jump table where only the last case does something*: `switch (m) { case 0: ...
  case 15: break; case 16: X; break; }` keeps the table (0x2DE5C0).

**StateBattle (batch 59; docs/notes/batch59.md; promoted in batch 60)**
- *A global stored, then the mode block stepped, with the original reloading it* (0x1DAD20 /
  0x1DAFD0: `sw 0x19, next; lw cur; sw cur, req`, the else arm reloads `next`): a plain
  `D_0039C894.next = 0x19;` is forwarded into `mode_step()`'s else arm and dead-store-eliminated
  in the then arm (4 instructions short). `*(volatile int *)&D_0039C894.next = 0x19;` keeps the
  store and the reload (MATCH); so does a second symbol, `extern int D_0039C89C[];
  D_0039C89C[0] = 0x19;`. `req = cur` stays plain: the original forwards it (`beq a1, a1`).
- *Read-modify-write chains on one flag word*: separate statements, `D_004E2F70[0] |= 0x10000;
  D_004E2F70[0] &= ~0x20000; D_004E2F70[0] &= ~0x40000;`, compile to ONE `lw` / `sw` with each
  constant built and applied (`or; and 0xFFFDFFFF; and 0xFFFBFFFF`); the single expression `(x |
  0x10000) & ~0x20000 & ~0x40000` folds the masks into 0xFFF9FFFF (0x1D9090, 0x1DB2E0, 0x1DABD0).
  The intermediate stores vanish only inside one block: a store followed by a branch stays.
- *A `&&` chain of bit tests with negations in an inline returning int is materialised*
  (`sltu; xori 1; beqz` per term): `return (f & A) && !(f & B) && !(f & C);`. The same chain as a
  macro inside the `if` keeps plain `beqz` / `bnez` (`F70_22(f)`, 0x1D9300 / 0x1DA460) - unlike
  the plain `return a && b;` rule under "Booleans" below.
- *The `stg_cur()` + 0x54 / 0x55 stage lookup as one inline* (`stg_f2()` in src/StateBattle.c)
  matched in four functions once the two mode compares read `D_004DEAB0.f4310` (§6 "Re-reads");
  the other way round, a `switch (D_004DEAB0.f4310)` before a later `stg_cur()` gives the
  original's reload of D_004E2DC0 after the switch (0x1DABD0).
- *A pointer store and a constant store to two .sbss words* (`D_0039C4C0 = cam; D_0039C650 =
  k;`): for k = 1 the order `D_0039C4C0 = &cam[1]; D_0039C650 = 1;` gave the original's v1 /
  v0, the k = 0 blocks (a `sw zero`) needed `D_0039C650 = 0; D_0039C4C0 = &cam[0];` (0x1DA510 /
  0x1DA680, one run with all blocks flipped).
- *Two walking pointers plus a counter in a 2-iteration loop*: `Chara *c = D_00484350; int i;
  for (i = 0; i < 2; i++, c++)` (pointer initialised at its declaration, declared first) gave
  the original's s3 / s2; `for (i = 0, c = D_00484350; ...)` 4 bad, `int i` first 21-25 bad
  (0x1D8F20; the other IVs are made by MWCC).
- *A float parameter passed on after a static leaf*: `func_001D8970(dt); func_001D8B50(dt);`
  gives the original's `jal func_001D8B50; nop` (no `mov.s f12, f20`) only with func_001D8970
  `static` and defined above (it reads but never writes f12) - the "static callee keeps
  registers" rule for FPRs. The first call of each jump-table case of 0x1DA050 gets `dt` from
  f12 the same way.
- *`u16` inline result into an `int` local*: `int t0 = padn_trig(k);` masks once at the inline's
  join; `u16 t0` adds a second `andi 0xFFFF` before `& 0x800` (0x1D9DE0; same mechanism as
  StateShop's `int trig, rep`).

**ScenePreBattle (batches 61, 62; docs/notes/batch61.md, batch62.md; promoted in batch 63)**
- *u8 alpha into a GS colour word with `andi; dsll32; dsra32; dsll 24`*: `SCE_GS_SET_RGBAQ(0x80,
  0x80, 0x80, (int)alpha, 0x3F800000)` with a `u8 alpha` parameter; the plain u8 gives only `dsll
  24` (known zero-extended). `int alpha` + `alpha & 0xFF` also matches, but the callers pass the u8
  unmasked, so the parameter is u8 (0x2CFE10, the 0x2D2660 family).
- *`done = !r || done` with the `!` in its own variable*: `int d = !func_001B4EF0(...); W.done = d
  || W.done;` keeps `sltu; xori 1; sltu` (`W.done = !f() || W.done` drops the second `sltu`);
  `W.done = d;` for the first of a run (0x2DA280 / 0x2DA820 / 0x2D9B60 / 0x2DA3F0 / 0x2DB390).
- *A counter read once, then re-read for its increment* (`lw cnt; ...; if (cnt < 0x12) { lw cnt;
  sw done; addiu; sw cnt }`): a `volatile u32 cnt` member, `c = W.cnt;` for the tests and `W.cnt++;
  W.done = 1;` in that order (the non-volatile store is scheduled above the volatile one). Where the
  original reuses the first load, write `W.cnt = c + 1` (0x2DA3F0).
- *Loop IV = the block base, the member offset added per use* (`lui/addiu s3, %lo(D)` before the
  loop, `addiu a0, s3, 0x118` per call, `addiu s3, 0x14`): the walked records as their own member
  array, `&W.list[i]`; `&W.lerp[14 + i]` in one big array gives an offset IV (0x2DA3F0 / 0x2DA5F0).
- *x of a GS XYZ word computed before the division's zero-check branch* (`lw x; ...; div; addiu
  0x7000; dsll32; bnez; dsra32`): a `long` local, `{ long x = PB_X(b->x); p[4] = SCE_GS_SET_XYZ(x,
  PB_Y(0), 0xFFFE); }`; an `int` local is forward-substituted (x after the `break 7` block), `u32`
  zero-extends (`dsrl32`). The `or` operand order follows the source: for `or a1, a1(y), a2(x)`
  write `((u64)(PB_Y(0)) << 16) | (u64)(x) | ((u64)0xFFFE << 32)` (0x2D17C0).
- *Two locals read from one record before stores, registers by assignment order*: `th = ti->h - 1;
  tw = ti->w - 1;` (h first) gave the in-place `addiu a3, a3, -1` / `addiu t0, t0, -1`; the reads
  must be statements before the `p[4]` / `p[5]` stores (0x2D1EF0).
- *One arm recomputes an address CSE'd in the other*: `int k = t->f461[p4];` with `(u8)k` in the
  else call and index (`u32 k` the same); a `u8 k` reuses the then-arm address (0x2DA990).
- *Which branch to a shared `return 1` gets its delay slot filled*: the FIRST branch in layout
  order to the `li v0, 1` block takes it and is retargeted to the epilogue, the others stay `b L;
  nop`. Write the original's early path as the then-arm of an if/else falling into the final
  `return 1;` (with its own `return 1;` a later arm gets the fill; 0x2D7150).
- *`xor rd, id, word` for `id == word` (u8 load vs int word)*: through an inline with an int
  parameter, `static inline int pb_mine(int id, int pl) { return id == PGS->f43D0[pl].f0; }`;
  in place MWCC emits `xor rd, word, id` whatever the spelling (0x2DA5F0).
- *A byte global re-read inside a loop with pointer stores* (lui hoisted, `lbu %lo` in the loop):
  declare it SIZED over 8 bytes, `extern u8 D_004E2FC3[16];` (types.h) - an incomplete array is
  never killed by pointer stores, a sized one is (0x2CF860).
- *A record field loaded before outgoing stack-argument stores*: read it into a local before the
  global store that precedes the call, `d = !f(...); id = st->f4; W.done = d; func_001B1890(b, id,
  ...)` (as an argument expression it is loaded after the `sd`s; 0x2DAD00).
- *Declaration order with an initialiser*: `u8 n;` declared before `int ch = PGS->pl[p].chara;`
  swaps their s-registers into the original's (0x2D9B60 / 0x2DB390).
- *Unused parameters* = registers never saved (0x2DA820 never reads a1): declare them anyway.
- *cmnparts pack entry table hoisted* (`addiu v0, b, 0x10` once, then `addu v0, e, idx*8; lw
  0(v0)`): `#define PB_ENT(b) ((CpEnt *)((u8 *)(b) + 0x10))` and `(u8 *)b + b->size *
  PB_ENT(b)[i].idx`; `CP_IMG` folds the 0x10 into every load, a body-local `CpEnt *e = b->e;` gets
  a guarded block of its own. Shared by several images: a function-scope `CpEnt *e;` assigned
  after the loads, reassigned `e = PB_ENT(b);` right before the loop over the other pack (0x2CF960).
  Probably applies to other units that index a pack in a loop.
- *A loop guarded twice* (`blez n; sq n` then `blez n; nop`): `int i = 0; if (n > 0) { for (; i <
  n; i++) {...} }` (0x2D5160).
- *Row pointer + a second IV*: a body-local `PbPos *q = &t[i];`; `t[i].f` directly swaps the two
  IVs, `t++` pointer IVs are worse (0x2D5160).
- *`i + C` kept as an add before the scaling* (`addiu v0, ch, 0x67; sll 3; addu e`): pass the index
  to an inline with a **u32** parameter, `static inline void *pb_img(CpBuf *b, CpEnt *e, u32 i)`;
  an int parameter / local / plain expression folds C * 8 into the load offset (0x2CF960).
- *Base computed before a loop and used after it*: a function-scope local assigned before the loop
  (LICM puts an expression inside it after the guard, unavailable after the loop).
- *A u8 value kept unmasked, masked at each use*: `int m = c % 4;` with `(u8)m` in each use (`u8 m`
  is masked once into the s-register); `(u8)(c % 4)` at each use matches too (0x2DAF80).
- *Signed `% 4` of a loaded byte* (`lbu; bgez; andi 3; beqz; addiu -4`): `int c = it.id; c % 4`.
- *One variable per role*: reusing a local for a second value (round id, then texture id) rotated
  four s-registers; a block-local `int t` for the second matched at once (0x2D13E0).
- *Packet inputs read before the first packet store*: block locals in the original's load order,
  `int y = r[1]; int v = T.f4; int u = T.f0; int x = r[0];` (0x2D13E0).
- *Two IVs with the same value `i * w`* (two s-registers both `+= w`): two different expressions,
  `x + w * i` and `(i) * w + w + x`; `x + i * w` with `(i + 1) * w + x` is CSE'd into one IV.
- *A second loop starting where the first stopped*: `for (i = n; i < 8; i++)` after `for (i = 0;
  i < n; i++)`; an `if (n < 8)` around it adds a test (0x2D21C0).
- *Packet variable identity colours a loop*: the first loop's packet in a block-local `u64 *q`,
  the second's in the function-scope `p`; one variable for both rotated three s-registers.
- *Element-wise template copies of 5- / 7-word int arrays* (`lwc1/swc1` per word, each its own
  `lui`): `typedef struct { int v[7]; } PbI7;` and `PbI7 lb = *(PbI7 *)D_0036D490;`, several
  declared in stack order (first = highest address; 0x2D6170).
- *Record address as an integer sum* (`addu v1, off, base`, offset first):
  `*(PbItem *)(n * 0x13 + (u32)&PGS->chara[ch] + 0x2C)`; `c->f2C[n]` puts the base first.
- *`beq v0, 2` to the second arm* = `if (D_004E2DC0[0] != 2) { A } else { B }` (with `== 2` the arms
  are laid out the other way round).
- *A register argument left by the code before a call* (`lw a1, 0(s0)` for an index, `jal` with only
  a0 set) = the callee's second parameter: `func_0019D260(buf, q->f0)`.

**SceneMugenSel (batch 64; docs/notes/batch64.md; promoted in batch 65)**
- *Which strength-reduced IV gets the higher s-register follows the order of the expressions in the
  loop body*: in `for (i...) { if (n < i * 10) break; f(i * 10 + 1, ..., i * 0x22 + 0x97); }` the 10i
  IV took s4 and the 0x22i one s3 (the original the other way round); `int y = i * 0x22 + 0x97;` as
  the FIRST statement of the body (before the break test) swapped them. Argument order, operand
  order, explicit IV locals and `u32` / `u8` counters did not. `i <= 5` gave the original's `slti
  at` (`i < 6` gave `slti v1`; 0x3253A0).
- *Reads folded, loops on a base register* = a plain (non-const) pointer to the work block: `MsWork
  *w = &W; int old = W.top;` then `while (w->cur < w->top) w->top--;`: the guard's reads are folded
  `%lo` loads, the loops use the hoisted base `off(s1)`. `MsWork *const w` puts the guard reads in
  s1 too, plain `W.x` gives a `lui` per access inside the loops (0x3256E0).
- *A call argument `a && b` whose `b` operand is loaded before the branch* (`beqz at, L0; lbu a0,
  list(delay)`, then `xor; b J; sltiu` / `daddu a1, zero`): a local for the shared operand and a
  ternary, `int k = w->list[i + w->top]; f(k, w->cur < w->n ? w->list[w->cur] == k : 0, ...)`; the
  plain `&&` gives `bne; li 1` branches (0x3256E0).
- *Bound-first spellings for `slt at`* (the ModelSugo6 rule, two more cases): a select bound `(w->n >
  6 ? 6 : w->n) > i` (the select itself as `n > 6 ? 6 : n` gives `slti at, n, 7; beqz`), and `if
  (w->n > w->top + 6)` (also loads top before n). `w->list[i + w->top]` for `addu a1, s1, i; addu
  a0, a1, top` (`[w->top + i]` adds the other way).
- *Two increments of a `for`*: `y += 0x20, i++` emits y's `addiu` first; the init `y = 0x8E, i = 0`
  likewise.
- *`int k = w->n + 1;` before a modulo step* (`w->old = w->cur; w->cur = (w->cur + 1) % k;`) gave
  the original cur -> a0 / n -> a1; `% (w->n + 1)` in place swaps the two (0x325980 / 0x325A70).
- *Chained zero init keeps an inner loop's IV set-up unfolded*: `for (i = m = 0; i < cnt; i++) ...
  cand[i] ...` gives the original `sll v1, t0, 2; addu v1, v1, sp; addiu t2, v1, 0x100` (the pointer
  IV computed from the zero counter after the guard); `m = 0; for (i = 0; ...)` folds it to `addiu
  t2, sp, 0x100`. Counter first: `i = m = 0` matched, `m = i = 0` did not (0x325E50).
- *One counter variable for every loop of a function*: 0x325E50's eight loops all use `i`; separate
  `j` / `k` counters changed the t-register colouring of three loops (12-34 bad).
- *Static leaf callees keep argument registers too*: 0x325E50 passes two values in a0 / a1 to the
  static 0x325B50 and uses a0 / a1 right after the call, and keeps t2-t8 across the static 0x325CB0
  / 0x325C20 (all defined above; the "static callee keeps registers" rule).
- *Scratchpad LCG roll*: an inline with the zero arm last, `if (n != 0) return ms_rand() % n; return
  0;` (effect's form; 0x325B50); `u32 % 100 < 30 ? 2 : 3` gives the `divu` + `sltiu` (0x325E50).
- *Variant generators* for functions made of independent parts with 2-4 spellings each: one small
  dictionary per part, all combinations into one `--variants` file (both multi-part functions of the
  unit matched in 6-9 runs). Generic tool since batch 67: `tools/gen_variants.py` (§2 step 4), also
  for statement permutations (`//%%perm` parts).

**StateShop / StateBattle (batch 65; docs/notes/batch65.md)**
- *A byte field passed to an `int` parameter is loaded out of order*: with `int` parameters for the
  `lbu` arguments, MWCC loads them first (the conversion node is evaluated before the plain loads:
  `lw a0; lbu t0; lw a2; lw a1 ...`); with `u8` parameters every argument loads in source order, as
  the original (StateShop 0x2E5BD0, nine draw calls, 47 bad -> MATCH with only the prototypes
  changed). A callee entry `daddu sN, aN` (no `andi`) does not rule out `u8`: when a call's loads
  are scrambled and some arguments are byte fields, try `u8` for those parameters first.
- *Fixed-pad tests through folded labels* (`lbu %lo(D_0043FA64)`, `lhu %lo(D_0043FA4C)`, a `lui`
  per access) = types.h `pad_trig()` / `pad1_trig()`; `padn_trig(0)` / `padn_trig(4)` keep the pad
  record's address in a register (`addiu v1, %lo(D_0043FA00)+0x1A0; lbu 0x64(v1)`; 0x2E57C0).
- *Two switches in one function*: the C object puts the LATER switch's jump table first in
  `.rodata` (StateShop 0x2E5BD0: second switch jtbl_0038EF90, first jtbl_0038EFC0; build OK).
- *A flag-word read-modify-write with a constant store in the middle* (`lw F70; ... sw 1, C890; or;
  sw F70`): `D_004E2F70[0] |= 0x100000; D_0039C890[0] = 1;` - the constant store written second is
  scheduled between the load and the store (written first it lands before the `lw`; StateBattle
  0x1D9880; same rule as StateShop's "three global stores scheduled in reverse").
- *A `return 1;` per branch of a state function* (separate `li v0, 1; b epilogue` tails, one
  shared `li v0, 1` after the inner switch's `break`s): written so, both state functions matched at
  the first compile; v0 left at 1 by a `beq v1, v0(=1)` compare is reused for a `return 1;` by
  itself (0x2E57C0 case 0, 0x1D9880; not compared against other spellings).

**ScenePreBattle (batch 67; docs/notes/batch67.md)**
- *A template copy's `lui` temporaries in other registers than the original* (ours `lui v1` early
  for element 1 and `lwc1 f1, 4(v1)`, the original one `lui v0` per element, each just before its
  `lwc1`; also the `sll` temps of the next index): the order of the function's local declarations
  decides it. 0x2D6610: 24 of 120 orders of five declaration groups matched (`PbSel *s = (PbSel
  *)p5; PbItem it; PbPos t = *(PbPos *)D_0036D528; int ch = ...; int c, m, i;`), the natural order
  had 9 bad. Generate the orders with a `//%%perm` part of `tools/gen_variants.py` (one run).
- *A flag word read again in every iteration while its `lui` is hoisted* (`lui s5, %hi(D_004E2F70)`
  before the loop, `lw %lo(D_004E2F70)(s5)` inside after pointer stores): types.h's incomplete
  `D_004E2F70[]` is hoisted out of the loop; `*(volatile u32 *)D_004E2F70 & 0xC` gives the
  original (0x2CEF70; the read stays at its place, the address is still hoisted).
- *A count-down shift loop that the original unrolls 8x* (an `addiu -8` body of 8 copies with one
  pointer per copy, a remainder loop, and before them a block of flag tests with the constants 1 /
  0x80000000 / 0x80000001 hoisted into registers - MWCC's overflow checks for the unrolled
  count): the loop needs its init in the `for`, `for (n = t->f0[kind]; n > j; n--) { t->f180[kind][n]
  = t->f180[kind][n - 1]; ... }` (the checks re-read the init expression); `for (; n > j; n--)` with
  n set before stays rolled (0x2CEF70).
- *`i * 0x6C` recomputed per iteration (sll / addu / subu chain) where ours walks a pointer IV*:
  `&D_004E5BE0.grp[(u32)i]` (the `(u32)i` rule for struct-array addresses); the same `(u32)i` on
  `PGS->f4508[(u32)i]` kept a byte table indexed per iteration in a 3-iteration loop (0x2CEF70).
- *`sltu at` (not `sltu t7`) for an unsigned compare in a loop exit test*: the bound-first spelling,
  `if (kk != key && kk > key) break;` (`key < kk` gives `sltu t7`); `D_004E18C5[0] <= 1` gives `slti
  at` where `< 2` gives `slti v0` (0x2D9010).
- *A clamp to 1..8 with the lower bound evaluated twice* (`bgtz k` for the test value, then again
  `bgtz k; li k, 1` in the taken arm, `slti at, v, 8; beqz -> 8`): `MIN(PB_MAX1(k), 8)` with
  `#define PB_MAX1(a) ((a) < 1 ? 1 : (a))` and macros.h `MIN` (0x2D9010).
- *Pointer difference to a record index*: `(u32)(f - (PbUInfo *)D_004C7850[0]) < 0x26` gives the
  `mult 0x2E8BA2E9; sra 3` division by 44 and the unsigned compare; the local view PbUInfo must be
  0x2C bytes (sc_ubase.h UBaseRec's size).
- *Parameters spilled to the stack* (`sw a1, 0xFC(sp)` and reloads, all nine s-registers in use) and
  hoisted invariants spilled with `sq` came out by themselves once the C matched - not a sign of
  a different source (0x2D9010, 0x2CEF70).

**StateShop (batch 69; docs/notes/batch69.md)**
- *The v0 / v1 recipe confirmed on an argument temp*: `lui v1; jal func_002DE5C0; lw a0, %lo(D.f774)(v1)`
  where ours took `lui v0` = the callee never writes v0 (its asm has no `$v0`) -> make it `static`
  (defined above every caller): 0x2E49C0 4 bad -> MATCH; the unit's 27 other C functions matched
  unchanged with the static callee.
- *Each test its own `if` with `return 0;`* (`b end; daddu v0, zero` per arm, then a final
  `daddu v0, zero`): `if (rep & 0x1000) { ...; return 0; } if (rep & 0x4000) { ...; return 0; }
  return 0;` - an else-if chain with one `return 0;` is 9 bad (0x2E4DE0).
- *A byte of consecutive scalar members indexed by the player*: `(&D.f7AC)[p]` gives `addiu
  %lo(D+0x7AC); addu p; lbu 0` (a `u8 *c = &D.f7AC + p;` local adds instructions; 0x2E4DE0).

**Template double copy (batch 68 study; docs/notes/batch68.md; applied in batch 69)**
- *`lq/sq` of a `.data` template AND one or two `lwc1/swc1` copies of every word into the same
  stack slot* (then maybe field stores): the local is a **union**, copied from the template declared
  as an extern of the same union. MWCC copies a union member by member in declaration order: an
  array member -> `lq/sq`, a struct of floats -> element-wise (equal loads shared: one `lwc1`, two
  `swc1`). Two element copies:
  ```c
  typedef struct { f32 x, y, z, w; } FxV4u;
  typedef union { f32 a[4]; Vec q; FxV4u s; } FxVU;     /* array FIRST; 16-aligned via Vec */
  extern FxVU D_00368D70;                               /* the .data template */
  ...  FxVU v = D_00368D70;  v.q.x = x;  f(&v);  g(&v.q);
  ```
  One element copy: `union { f32 a[4]; QVec q; }`. A struct member before the array loses its
  stores (killed by the `sq`); a copy through a pointer or cast (`*(FxVU *)&D_x`) gives the `lq/sq`
  only; an initialiser (`FxVU v = {{...}};`) gives the same code but emits the template into the C
  object's `.data` - use the extern. A `static inline` with an initialised aggregate local emits its
  template into `.data` even when never called: never leave one in a unit. Matched: effect
  0x1D3110 / 0x1D3230, cmnparts 0x1B0250 / 0x1B0B10, tu_00151020 0x1589F0. The three-copy
  4 x 4 matrix is solved too: next block.

**Matrix template copy (batch 108 study; docs/notes/batch108.md; applied in batch 109)**
- *The rule.* MWCC treats every local and extern of 16 bytes or more as 16-aligned whatever its
  type; a member at offset 0 inherits that. What each union member produces for `U m = T;` (T an
  extern of the same union; also `m2 = m;` between two locals), members in declaration order:

  | member | copy |
  | --- | --- |
  | an array at offset 0 (`f32 m[4][4]`, `f32 v[4]`), or the first sub-member at offset 0 of a struct member | `lq/sq` (no `aligned(16)` needed). A later block copy of the same bytes only stores the register again (`sq a2` again) |
  | an array or array-only struct (`struct { f32 v[4]; }`) at offset 16 / 32 / 48 inside a struct member, type alignment 4 | **word copy**: `lui; lwc1; swc1` per word, fresh loads that are never CSE'd with element loads |
  | a struct of scalars (`struct { f32 x, y, z, w; }`, 16 floats, ...) | element copy `lwc1/swc1`; equal loads are shared with other *element* copies (one load, n stores) |
  | an array or array-only struct that covers the whole union (`struct { f32 v[16]; }`, `PbRow r[4]`) | `sq` of the block registers again, no word copy |

  Context effect: when `&m` goes straight into the only following statement, a call (`U m = T;
  f(&m);`), the **last** element view also comes out as `sq` re-stores; with anything in between it
  is element-copied. Not giving fresh loads: an extra array member between the element members,
  element copies through pointers / an inline, an empty `asm volatile` or a label, loops.
- *Shape A* (ScenePreBattle 0x2D48F0, MATCH): row 0 two `sq`; rows 1-3 one `sq` + one word copy;
  then all 16 words once more, element-wise, fresh loads, in row order:
  ```c
  typedef struct { f32 v[4]; } PbRow;                 /* a row as a 4-aligned array: word copy */
  typedef struct { f32 x, y, z, w; } PbV4u;           /* a row as scalars: element copy */
  typedef union {
      f32 m[4][4];
      struct { PbRow r0, r1, r2, r3; } r;
      struct { PbV4u x, y, z, w; } v;
  } PbMU;
  extern PbMU D_0036D450;   ...   PbMU m = D_0036D450;
  ```
  (Same code: rows `{ f32 r0[4]; PbRow r1, r2, r3; }`, or one 16-float struct instead of `v`.)
- *Shape B* (ScenePreBattle 0x2D3850, tu_002BBF00 0x2C04C0, tu_0034B300 0x34B680): row 0 two
  `sq` + three `swc1`; rows 1-3 one `sq` + four `swc1` = one word copy with its own loads + three
  element stores of one shared load; the third element store of every word is scheduled after
  everything else. The rows are a 4-aligned **vector union**:
  ```c
  typedef struct { f32 x, y, z, w; } XxV4u;
  typedef union { f32 v[4]; XxV4u a; XxV4u b; } XxVec;            /* 4-aligned, no attribute */
  typedef union {
      f32 m[4][4];
      struct { XxVec r0, r1, r2, r3; } r;   /* r0: sq + 2 element copies; r1-r3: word copy + 2 */
      struct { XxV4u x, y, z, w; } e;       /* (or 16 floats): the third element copy */
  } XxMat;
  extern XxMat D_0036D410;   ...   XxMat m = D_0036D410;
  ```
  A local-to-local copy `m2 = m;` gives the same shape.
- *Row stores.* The original's strictly serial `lwc1 f0; swc1 f0` per word are **four scalar
  assignments** (`a[i].v[3].x = s->v[i].x; ...y, z, w;`). A struct assignment of the row, a 4-step
  loop or a source pointer local issues the four loads first (92.8% on 0x2D48F0).
- *The vector shape is the same type.* `XxVec` as a vector local copied from its template gives
  batch 68's vector shape exactly (`lq/sq`, then two element copies with pairwise stores); effect.c
  with `typedef union { f32 a[4]; FxV4u q; FxV4u s; } FxVU;` (no `Vec`, no alignment) still
  matches all its functions. So the game's vector type is probably one plain union `{ f32 v[4];
  struct a; struct b; }`; batch 68's QVec-based spelling is equivalent.
- *Outside templates:* any copy of a 16-byte (or larger) 4-aligned struct as a whole object is
  `lq/sq`, while the same struct as a member at offset 16 / 32 / 48 is copied word by word with
  serial `lwc1/swc1` - a parked function with an unexplained row copy of either kind may be this.
- *Not solved:* the grouped vector copy (StgAmbient 0x21EB30, tu_00221B50 0x221C40: the second
  element copy's stores grouped after the first's); candidates in docs/notes/batch108.md.

**ScenePreBattle 0x2D3850 (batch 109; docs/notes/batch109.md): a large matrix function**
- *An escaped local keeps later loads behind its stores.* A local whose address goes to a **real
  function call** anywhere in the function (not only to asm or an inline) is escaped: stores into
  it are treated as possible stores through any pointer, so every later pointer load waits behind
  them (strictly serial `lwc1; swc1` pairs). Not escaped, the loads are hoisted into the copies
  and the FPR numbers change. 0x2D3850: the flag blocks pass the unturned m2 to func_00205BD0 -
  that one call fixed four copies (checked in a miniature: the same function with and without an
  added `h(&m2);`).
- *Asm helpers inside a static inline: as macros.* In a large function a static inline that calls
  another inline (vu0TransMatrix) gets the inner one **called** (depth 1). Write the inner asm as
  a statement macro (`#define PB_TRANS(d, m, v) __asm__ __volatile__(...)`) and
  `VU0_MICRO_ROT_ASM`; then the outer inline (`pb_rot`) is inlined whole.
- *`if (a || b) return;`*: the first operand's branch goes straight to the epilogue, the second's
  return block stays a `b` with `ld ra` in its delay slot (an inline helper returning 0 / 1 for
  each flag).
- *A u8 inline `return x != 0;`* keeps its `sltu` before the branch (an int inline folds it).
- *A pointer-parameter inline* `pb_gflag((PbGrpU *)&D_004E5BE0.grp[k])` keeps the `ori at, 0xCE20`
  base of the array unfolded (indexing the global directly folds it into the offset).
- *A local matrix in an array or struct breaks the copy:* a member at offset 0x40 is word-copied,
  not `lq/sq`, even with `aligned(16)` - keep each matrix a separate local.

**SceneStageSel (batch 66; docs/notes/batch66.md; promoted in batch 69)**
- *A global read before a nested call argument*: `f(D_004E2DC4[0], g(), &x, &y)` evaluates `g()`
  first and loads the global after it; the original's `lw s3, D` in the delay slot of `jal g` = the
  global read into a block local first, `{ int c = D_004E2DC4[0]; f(c, g(), &x, &y); }` (0x2B4E30).
- *The game's MIN / MAX spellings* (macros.h has the other compare): `#define SS_MIN(a, b) ((a) > (b)
  ? (b) : (a))` for `slt at, n-1, cur; beqz; b J; sb / daddu; sb` (`w->cur = SS_MIN(w->cur, w->n -
  1)`, 0x2B5B30 / 0x2B5C50); `#define SS_MAX(a, b) ((a) < (b) ? (b) : (a))` for the in-place `slt at,
  px, m; beqz at, skip; daddu px, m` (0x2B4E30). A constant clamp `MIN(px, 0x78)` matched with
  macros.h MIN.
- *s16 locals declared in the reverse order of their s-registers* (`s16 y; s16 x;` -> x = s1, y = s2);
  `x += (s16)(0x78 - MIN(px, 0x78));` gives the double `dsll32 / dsra32` per step (0x2B4E30).
- *A byte of a table record: index through a record pointer or a cast*: `Info64 *r =
  &D_004C7844[0][st]; return r->f04;` (or `((Info64 *)D_004C7844[0])[st].f04`) gives the original's
  `sll; addu a0, v1, a0; ...` chain for `st * 0x64`; the plain `D_004C7844[0][st].f04` multiplies in
  other registers (6 bad) - whether the byte is a scalar member or an array element does not matter
  (batch 69 corrected batch 66's "scalar member" reading; 0x2B0670).
- *Store blasts of 2-4 records with constant values*: SceneTitle's interpolator commands
  (`ss_at(l, x, y, w, h, a); ss_to(l, x, y, w, h, a, n);`) per record in the source's order of the
  set-ups (13, 15, 11, 12 - not sorted by last store) matched 48 interleaved stores at the first
  compile (0x2B5190, 0x2B5330).
- *Static callee keeps registers, transitively*: 0x2B5C50 keeps t1 / t2 across the static 0x2B5B30,
  which keeps a1-a3 / t0 across the static leaf 0x2B06D0 (all three `static`, defined above).
- *`andi v1, t0, 0xFF; bne v1, t0` after a search loop* = a compare of the byte the int came from:
  an inline with an `int id` ending `if ((u8)id == t[6]) return j; return -1;` (t[6] CSE'd with an
  earlier load; a `u8 id` parameter moves the `andi` above the loop; 0x2B5960, block exact).
- *One shared else block for two failing tests plus a value loaded before an inline*: `if (A && (p =
  e[0], ss_posc(t, s) <= p)) X; else Y;` - the `&&` gives the single `Y` block, the comma operator
  hoists the `e[0]` load above the inlined loop (0x2B5960).

**SceneStageSel (batch 73; docs/notes/batch73.md)**
- *Store blast with a call in the middle: order by the last NONZERO store.* Before a call MWCC
  sinks every `sh $zero` / `sb $zero` to the end of the block (they need no register), so the
  plain last-store order puts records with a zero field too late. Ordering the commands by each
  record's last store of a nonzero value matched 0x2B5D10's case 1 (10 `to` commands before a
  `func_001B1AF0` call) at once, where the plain order had 105 bad (`tools/case_stores.py
  --nonzero`). Blocks without a call still follow the plain last-store rule (its case 0: 22 `put`s,
  matched at the first compile).
- *A float parameter's position decides the jal delay slot.* A call evaluates its arguments in
  parameter order and the last one lands in the delay slot. The original's `mov.s f13, f12; daddu
  t0; jal; addiu t1, 4` (ours: `...; addiu t1; jal; mov.s f13`) = the callee's prototype has the
  floats BEFORE the trailing ints: `func_002B04E0(int i, int j, s16 *pt, int a, f32 sx, f32 sy, int
  c, int b)`, `func_002B0480(int i, s16 *pt, int a, f32 sx, f32 sy, int c, int b)` - the same code in
  the callee (the EE ABI puts floats in f12 / f13 either way), so reorder a C callee's parameters
  freely (0x2B0B50: 4 bad -> MATCH; 0x2B4460: -10).
- *A rect copied element by element when its values are also the next call's arguments*: `q.v[0] =
  r[0]; ... q.v[3] = r[3]; f(q.v[0], q.v[1], 0, q.v[2], q.v[3], a, 4);` gives the original's four
  `lh` shared by the stores and the call; a struct copy `q = *(SsRect *)r` loads r a second time for
  the call (0x2B49C0: 72 / 49 bad -> MATCH). Batch 70's struct copy is the case where the call
  comes before the copy.
- *An inline with pointer outputs called with `&local`*: MWCC keeps each `if (p != NULL)` as `addiu
  v1, sp, X; beqz v1` (the addresses of locals are not folded to non-null) - the original's
  `beqz` on a stack address is such an inline (`ss_hms(t, &ms, &s, &m)`, frames to time, 0x2B49C0).
- *Loop bound compare register*: `MIN(w->n, 3) > i` gives `slt at, s4, v1`, `i < MIN(w->n, 3)`
  `slt v0` (the guide's "spelling of a bound picks the compare register", for a loop test).
- *Index base order*: `((u8 *)w + 0x1DF)[w->cur]` gives `addu v0, s2, v0` (the base first),
  `w->list[w->cur]` `addu v0, v0, s2`; a message index `int j = i + 0x1DC; D_00388EC0[j]` keeps the
  `addiu; sll` unfolded (batch 71's rule again; 0x2B4460, parked for the scroll test's v0 / v1).
- *Rodata range with a literal and a later function's jump table*: "%d" (3 bytes, 0x38DD60) of
  0x2B49C0 and jtbl_0038DD70 of 0x2B5D10 as one range 0x38DD60-0x38DDA0 (ends at the 16-aligned
  "SceneStageSel.c" that stays an extern): `--data` OK for both, `ninja` OK at the first build.

**SceneCharaSel (batch 70; docs/notes/batch70.md; promoted in batch 73)**
- *A local byte array copied from a .data / .sdata template with MWCC's byte-pair loop* (`lb; lb;
  sb; sb`, count = size / 2, from `addiu a2, gp, %gp_rel(T)` or `lui/addiu`): a struct of the bytes
  copied through a **u8 pointer**, `typedef struct { u8 v[8]; } CsT8; extern u8 D_0039C1A0[8]; ...
  CsT8 xs = *(CsT8 *)D_0039C1A0;` (an 8-byte template sized 8 stays gp-relative; a 16-byte one
  `extern u8 D_0036CB50[];`). Copied from an extern of the struct type MWCC knows the alignment and
  uses `ld/sd` / `lq/sq` instead (0x2ABF20; batch 68's union idiom is the float-vector form).
- *A byte argument kept unmasked in its s-register and masked at each use*: an `int sel` parameter
  with `switch ((u8)sel)` and `e.v[(sel & 0xFF) * 2]`; `u8 sel` (or `(u8)sel` at the index) spills
  sel to its home slot instead (0x2ABF20).
- *Declaration order of initialised struct copies and ints*: generate it as a `//%%perm` part with
  the stack order fixed (0x2ABF20: 30 of 120 orders match; `four = 0;` as a statement never did).
- *A lone `to` command in a store blast of at + to pairs goes last* (0x2AD520 / 0x2AD730: lerp[10]'s
  only store late in `store_decode.py`'s output was the hint; 1 of 120 orders).
- *`n = 4` / `n = 3` on separate paths* (`b L; li a1, 4` / `L: li a1, 3`): `if (A && B && C) n = 4;
  else n = 3;` (`n = 3; if (..) n = 4;`, the ternary and the inverted `||` differ).
- *A compare constant reused as a call argument* (`phase == 7` -> `func_002ADEE0(7)` with a0 still 7)
  comes by itself from plain constants; a "missing" argument taken from a compare register = the
  callee has one more parameter (`func_002916A0(0x22, 0xAE, 3)` after `D_004E2DC0 == 3`).
- *`lbu` getters in asm whose callers use the value unmasked*: declare them `int` (u8 adds an `andi`
  per call; func_003271D0 / 0x3271E0).
- *u8 parameters passed unmasked to u8 parameters, masked for int ones* (`daddu s2, a1` at entry,
  `t1 = s2` to a u8 alpha, `andi a2, s2, 0xFF` for an int): the parameter is u8 (0x2ABF20).
- (The 26-case map inline with `case 0: s = 0; break;` is the StateShop / Switch rule below; three
  uses of one inline switch put the jump tables in the original order by themselves.)

**SceneMugenSel (batch 71; docs/notes/batch71.md)**
- *A parameter read from its argument register for the first computation and copied into an
  s-register later* (`sll v0, a3, 2` before `daddu s3, a3`; ours copied first, computed from the
  copy and swapped two parameters' s-registers): overwrite the parameter with the computed value
  after taking a copy, `int ty = y; ... y = MS_SY(y);` and `ty` for the later uses. A separate
  `int sy = MS_SY(y);` (120 declaration orders), a copy taken after it or an inline did not
  (0x324F80).
- *A value computed before a call into an s-register but used only after the call*: MWCC moves
  the computation of a single-assignment local below the call; ONE variable assigned twice keeps
  each computation at its assignment, `n = fl / 10; ms_dig(.., n, ..); n = fl % 10; ms_dig(.., n,
  ..);` (block locals per digit and inline value arguments gave the late division; 0x323DE0).
- *A u32 global passed to an `int` parameter is loaded before the other arguments* (the conversion
  node is evaluated first, as batch 65's byte fields): `lw t2, money` before `lw a0, W.buf` = an
  `int` parameter; with `u32` the loads follow the argument order (0x3246D0 / 0x323DE0).
- *Jump-table store blasts of constants*: per case, the interpolator commands (SceneTitle's
  `st_lerp_put` / `_at` / `_to` bodies) in the order of the case's LAST stores put all 522 stores
  of 0x326250 in place at the first compile; the register of a repeated constant (0x80 / 0x1E in
  a2 / a3) follows which constant the case's source uses first (a `w->timer = 0x1E;` before the
  first command with alpha 0x80). `store_decode.py` ignores branches: list the stores per jump
  target first (batch 71's `scratch_b71/cases.py` idea: split the funcasm output at the labels,
  track `addiu reg, zero, imm`).
- *A store blast through a work-block base kept in t9 across a call* = the callee is `static` and
  defined above (func_00325E50, the rule of "Static callee keeps registers").

**StateShop (batch 71; docs/notes/batch71.md)**
- *A switch on a value set just before it, with its own `b join; nop` block for case 0*: `t = 0;
  switch (j) { case 0: t = 0; break; ... }` keeps that block (`case 0: break;` points the table entry
  at the join). Written as a macro on the caller's `t`; as an inline returning its own local the
  result took the lower s-register (0x2DFF40).
- *A materialised bool with branches* (`beq f, 2, L1; ...; L1: b J; li 1; L0: li 0; J: beqz`) = an inline
  `if (f == 2 || f == 7) return 1; return 0;` (`return f == 2 || f == 7;` gives `xori; sltiu`; 0x2E3A40).
- *Delay-slot fill of the final return block*: the FIRST arm in layout that falls into the function's
  final `return 0;` takes the fill (`b epilogue; daddu v0, zero`), later arms keep `b L; nop`; arms
  with their own `return 0;` all show the filled form. So an early filled arm followed by unfilled
  later arms = the early arm has no own return, it is part of the else-if chain (0x2E3ED0's 0x10
  arm). The same inside a block: `if (u == 1) { if .. else if .. ; return 0; }` with ONE shared return
  gives the `b J; daddu v0` of an inner arm into that block (0x2E3A40 / 0x2E3ED0).
- *A u8 local passed to an `int` parameter gets a second `andi` at the call*; the original's `andi` at
  the assignment and plain `daddu a3, s0` at the call = `u8` local AND `u8` parameter (0x2E3A40, the
  local declared last of the scalars for its s-register).
- *An inline used before its definition compiles as an implicit extern call* (no error, a real
  `jal`): short-lived values all move into s-registers and the frame grows (0x2E1BE0's first run,
  65%). Define shared inlines above their first user.
- *A function kept in t0 across a call of a same-unit C function* = that callee `static` (func_002DE520
  for 0x2DFF40; the asm caller func_002E2980 links to the local symbol).
- *A test through a register base set at entry, the other reads of the same array folded*: one
  `ShopEnt *const e = D.e280;` (declared after `int u = 5;`) used only for that test, `D.e280[i]` for
  the rest (0x2E1BE0).

**StatePreBattle (batch 72; docs/notes/batch72.md; promoted in batch 75)**
- *A store the original makes twice* (`if (A && !B) X = 2;` then `X = 2;` unconditionally: `li; sw`
  in the if and again after it): plain C drops the first. Write the second as
  `*(volatile int *)D_00598B08 = 2;`, or the first through a second symbol for the address
  (`D_00598B00[2] = 2;`) - both MATCH (0x234160).
- *An empty `beqz a0` after a pad select* (`beqz a0, L; andi a1, v1, 0xFFFF` with L the next
  instruction): the residue of an unused `pad_rep()` after `pad_trig()` (pad_rep's first test reuses
  pad_ok's `f18 & 1` in a0, the rest is dropped): `t = pad_trig(); r = pad_rep();` with r unused
  (0x2319D0 / 0x231AD0; StateConfig 0x1EB250 shows the used form).
- *Two `return 1;` that join before a `b epilogue; ld ra`* (`b J; li v0, 1` / `li v0, 1` / `J: b end;
  ld ra`): an inline with the two returns called as `return spb_wait();`, then the `switch` with
  `return f();` arms and a final `return 1;` (0x234480).
- *Which branch to a shared `li v0, 1` takes the delay fill*: an inner switch case whose body is an
  `if` with a call must NOT have its own `return 1;` - then its branch is the first into the shared
  block and takes the fill; with the return a later case's `b` takes it (0x234160; it also fixed a
  whole-function register shift).
- *A mode word read again after each group of pointer stores* (one `lw` of D_004E2DC0 per pair of
  stage lookups): the stage inline reads the mode as `D_004DEAB0.f4310` (a struct member: killed by
  the stores through `s`); the two lookups of a group go into locals before the group's stores
  (`f32 y = T[dd()].y; f32 x = T[dd()].x;`). A 16-byte copy into two members with one `lq` and two
  `sq`: `s->f10 = s->f00 = T16[dd()];` (`s->f00 = s->f10 = ...` swaps the stores; 0x2336A0).
- *A count reached through a view of the unit's first .bss object, re-read after every loop*
  (`addiu s2, v1, 0x734` with v1 = `%lo(D_00598480) + p * 0x9A`, `lbu 0(s2)` before each loop): every
  read as the view expression `((SpbBss *)D_00598480)->pl[p].n` - MWCC CSE's the address into s2 but
  loads again; a `u8 *pn` pointer local merges the loads across the loops (0x231C50, 52.7% -> 89.6%).
- *A global read again with nothing in between*: a second symbol for the first read (`SPBV->f68C` for
  D_00598B0C) or a volatile read where the second use is a call argument (`t->f461[*(volatile u8
  *)D_00598C75]`, 0x231540).
- *A 5-statement store block whose temporaries come out swapped* (`lq a1` / `li a0, 1` vs `lq a0` /
  `li a1, 1`): a `//%%perm` of the block - 40 of 120 orders MATCH (0x231540).
- *Constant stores to separate lui-addressed globals come out in swapped pairs* (source a, b ->
  stores b, a): 0x233A60's original order 5BCE, B0C, 5BCC, B04, B00, C7D, B08 came from the natural
  source order 5BCE, 5BCC, B0C, B00, B04, B08, C7D. Batch 75 saw it again: StateShop 0x2DF5C0's
  `lbu 596; sw 598 = 1; sb 594; sw 59C` came from the source order 594 = 596, 598 = 1, 59C = 0.
- *A switch whose compare chain tests 3 before 2*: write `case 2:` before `case 3:` (the chain tests
  the cases in reverse source order; also batch 59 with 9 / 8, StateShop 0x2DF5C0 with 8, 7, 6, 5;
  0x233C50).
- *A global loaded before an inline that computes the next argument*: `int a = D_004E2DF0[0];
  func_00355010(a, spb_dd());` (as one expression the inline's loads come first; 0x233C50,
  StatePostBattle 0x22C6A0 too).
- *A compare constant reused for a store*: `if (D == 0) mode_req(3); else if (D == 1) mode_req(4);` -
  the 4 is the `v == 4` compare's register (`sw v1, next` with no `li`); reading the asm as
  `mode_req(3)` twice is the trap (0x234160).
- (batch 77) *The menu pages* (0x230F30, 0x232060 matched at the first compile as templates): the
  pad select `if (p == 0) k = 0; else if (p == 1) k = 4; trig = padn_trig(k); rep = padn_rep(k);`
  (or `pad_trig()` / `pad_rep()` and `pad1_trig()` / `pad1_rep()` per player), an else-if chain on
  the trigger bits, `switch (D_00598C72[0] + 0xC)` for a compare chain on `cursor + const` that
  tests the highest case first, a u8 count tested with `blez` = `if (D_00598C58[0] > 0)` (`!= 0`
  gives `beqz`), `(c + n - 1) % n` steps. A sound call with no `li a0` reuses the register of an
  earlier compare constant (`D_004E2DC0[0] == 2`, then `func_00244890(2, ..)`) - plain C does it.
- (batch 77) *A byte read again after stores into another array, but not after them in the
  original* (`lbu v0, 0(s0)` once, its value used after `D_004E18C2[i] &= ..` stores): read it as
  `D_00598C6C[p]` each time (a named object: the variable-index stores into D_004E18C2 do not kill
  it; MWCC still CSE's the address into s0). Through a `u8 *m = &D_00598C6C[p];` pointer it is
  reloaded after every such store (0x233120, parked for two colour swaps).
- (batch 77) *The player word through the view or the label changes far-away colours*: in
  0x233120 `int o = (SPBV->f68C + 1) % 2;` gave the pad block the original's registers (83.8%),
  `D_00598B0C[0]` there 71.5% - try both forms of a global read once in a whole-function variant.
- (batch 81) *More menu pages* (0x230900 MATCH in 2 runs, 0x232580 in 7): an arm whose last paths
  branch to the function's final `daddu v0, zero, zero` (after a call the other arm makes) = an if
  / else with ONE shared `return 0;` at the end - an early `return 0;` in the first arm gives it its
  own copy (8 bad). Re-tests of the mode word inside its own else arm (`if (D_004E2DC0[0] != 2)`
  with the loaded value reused, `beq a3, 2`) are the original's.
- (batch 81) *GameChara + 0xC5 + id with the base kept in s0 across a call* (`addiu a0, id, 0xC1;
  ... addiu s0, chara, 4; addu v1, a0, s0; lbu 0(v1)`): the view `((T *)((u8 *)&chara[c] +
  4))->cnt[id]` (StateShop's form, right when nothing is CSE'd) gives `addu v1, s0, id; lbu
  0xC1(v1)` here (47 bad); `(u32)((id) + 0xC1)` as the index keeps the `addiu` but puts s0 first in
  the `addu` (4 bad); an INTEGER sum with the index first gives the original: `*(u8 *)((u32)(id +
  0xC1) + (u32)view)` (SPB_CNTV, 0x232580). With a constant id use the view (`->cnt[0x28]`: folded
  `addiu s0, chara, 0xED`); the integer sum there splits the constant (+4, +0xE9).
- (batch 81) *`and v, -0x81; andi 0xFF; blez`* = `(u8)(v & ~0x80) > 0`; *`bnez v, L; b J; daddu v0,
  0 / L: andi 0x80; xor zero; sltiu 1`* = an inline `if (v == 0) return 0; return (v & 0x80) ==
  0;` (`if (v) return ..; return 0;` 20 more bad, `return v && ..` 18 more).

**StateShop (batch 75; docs/notes/batch75.md)**
- *`x[f - 1]` with the -1 NOT folded into the load offset* (`addu a1, base, f; addiu v1, f, -1;
  addu a0, base, v1; lbu 0(a1) .. lbu 0(a0)`): both addresses as block-local pointers, `u8 *a =
  &l[f]; u8 *b = &l[f - 1]; *a &= 0x7F; *b |= 0x80;` (or an inline taking the two pointers). As
  `l[f - 1] |= ..` MWCC folds the -1 into `lbu -1(..)` (a register base) or into `%lo(sym - 1)` (a
  symbol). The base register reused from an earlier `&l[i]` = a plain `u8 *l = D_004E18C2;` local
  (0x2E2310: 92.7% -> 98.3%).
- *A struct copy whose destination and source addresses both get the member offset added last*
  (`addiu a1, a1, 0x464` / `addiu a0, v0, 0x2C` after the index arithmetic) and whose index globals
  are NOT reloaded after the byte-copy loop: the destination is a direct member of a struct-typed
  global (a cast view `((T *)&G)->m[i] = ..` counts as a store through a pointer and kills the
  work block's members; a stand-in `extern T G_x;` removed the reloads, 0x2E04D0) and both sides are
  addresses (`*&dst = *&src` / an inline `cp(&dst, &src)`). The shop's GameChara item records
  need to be in types.h's GameChara for this (solved in batch 79: `GameChara.r[8]`, below).
- *ShopWork layout answer (batch 71's question)*: 0x7F0 holds the marks `int f7F0[3]` of the second
  sell list (a62C / n62F, state 15 func_002E2310); func_002E3ED0's remove loop shifts THAT array up to
  0x80C, past the block (a copy of 0x2E2310's loop in the game), not a second 8-entry array.

**StatePostBattle (batch 74; docs/notes/batch74.md; promoted in batch 77)**
- *A State unit's `.bss` is ONE struct*: the original reaches its per-player arrays from the first
  label (`%lo(D_00597C20)` + p * size + the member offset) and every other splat label of the range
  is a constant member (`%lo(D_00597C20 + off)`). `typedef struct {...} SpoWork; extern SpoWork
  D_00597C20; #define W D_00597C20` and only member accesses; a separate label for a member changes
  the schedule (0x22CC80 with `u8 *const q = D_00598464;` came out one instruction short; `W.f844`
  gives the original). A block that straddles a 0x10000 `%hi` boundary (members from 0x3E0 on have
  `%hi` 0x5A) is fine since batch 75's harness fix (§3); the three functions that showed `MATCH*`
  before it (0x22C6A0, 0x22CC80, 0x22F5D0) are byte-exact in the build.
- *`beq p, 1` before `beqz p`* for an if-chain on 0 / 1 = `switch (p) { case 0: ..; case 1: ..; }`
  (the compare chain tests the cases in reverse source order; 0x22B7D0).
- *Float upper clamp `c.le.s v, m; bc1t` to the v arm, the m arm `b J; trunc` falling through* =
  `v > m ? m : v` (`v <= m ? v : m` gives `bc1f`); `#define SPO_CLGT(v, m) ((v) > (m) ? (m) : (v))`
  (0x22B7D0, five clamps).
- *An int argument passed to a `u32` parameter is loaded before the others* (the conversion node is
  evaluated first; the mirror of batch 71's u32-global-to-int rule): func_002C2FA0's 5th parameter
  `u32 e` for the int W.f30 gave the original's `lw t0` first; `int` gave 6 bad (0x22F5D0).
- *Inner if-blocks that share the function's final `return 0`*: an else-if chain at the top level
  (`if (dd < 0xD) return ..; else if (dd == 0xD) { if (..) return 0x4B; if (..) return 0x4C; } else
  if ...` then `return 0;`); an own `return 0;` in each inner block adds a `b end; daddu v0, zero`
  stub per block (0x22CFA0).
- *Keep-min / keep-max with the store in both arms* (`sltu; beqz; b J; sw r / daddu; sw`, the field's
  address in its own register): `r->f4 = c->f80 > r->f4 ? c->f80 : r->f4;` - the record field as
  the RIGHT operand of the compare is loaded first, as the original; records indexed as
  `SPOGS->f2150[k].f0` with `int k = stg_cur();` (a record pointer folds the offsets). A u8 / u8
  compare done with `sltu`: `(u32)c->f94 > r->f9` (0x22D460).
- *Stores through one pointer from loads through another: permute whole statements, copy block
  included* - 0x22B580's 15 stores matched only with the order f04, f08, the 7-word copy, `f38 =
  f3C = d`, f28 (1 of 120 `//%%perm` orders).
- *Align-1 struct copies*: a 0x14-byte record (`SpoDrop r = SPOGS->f43E0[i];`) is a count loop of 10
  with two `lb` / two `sb` per pass, a 0x13-byte one one byte per pass (0x22BC20).
- *`(u8)(x & 0x80)` gives the double `andi 0x80; andi 0xFF`* before an `or` (0x22BE00, parked for
  colouring).
- 0x22BD20: the original computes `lv / 3` twice (compare and clamp arm); MATCH since batch 311: both
  arms of an if / else assign the divided variable (end of this file). 0x22BE00 - three temporaries coloured differently (85.0%;
  MATCH since batch 85 with batch 84's colour rule, block "Register colour of two live values").

**Scheduling order of independent chains (batch 76; docs/notes/batch76.md; applied in batch 77)**
- *Symptom*: a 95-99% function whose only miss is which of two independent load chains (two call
  arguments, the two operands of a compare, two table loads) comes first. MWCC forward-substitutes
  every single-definition local, inline value parameter and cast into its use, so statement order,
  locals in any order, declaration order, inlines taking the values either way, a non-variadic
  prototype, a 2-D / record-pointer view all give the same code. Within a block it then issues
  equal-priority instructions in the order of the substituted expression (call arguments left to
  right, the first-read operand of a compare first).
- *What keeps a statement in place*: (1) a volatile access in it, (2) its variable defined twice
  (also a dead first definition: `Atk *bq = 0; bq = b->f14;`). Recipe: read the FIRST load of the
  chain the original issues first into a local, in its own statement before the expression, through
  a volatile pointer - same instruction, the chain starts first and its values get the original's
  registers:
  ```c
  int kb = *(volatile u8 *)&t[0x77F];                    /* SceneCharaSel 0x2AB6A0: 3rd arg first */
  func_00120820(buf, D_0038D8E8, cs_nma(t[0x77E]), cs_nmb(kb));
  f32 x = *(volatile f32 *)&D_0036D7F8[k].x;             /* ModelSugo6 0x2E7080: x before z */
  f32 z = D_0036D7F8[k].z;
  ```
  Pin only the head load: pinning more of the chain moves the whole chain above the other one
  (0x2AB6A0: 18 bad). Both loads volatile share one address computation (0x2E7080: 16 instead of 19
  instructions).
- *The two-definition form instead*: `int d = W.top; d = W.cur - d;` (the load stays first AND d
  shares the top byte's register; SceneStageSel 0x2B4460, at the start and in its first loop). It
  did NOT work where only the head should be pinned (0x2AB6A0, 0x232CF0): volatile first, then this.
- *A volatile read is never CSE'd with plain reads of the same object*: a later plain read becomes a
  reload. Capture the value INSIDE the pinned expression and use the local where the original reuses
  the register: `int me; int m = SPGS->f43D0[me = *(volatile int *)D_00598B0C].f0;` then `if (item
  == m)` and `func_001A4800(me, ..)` (StatePreBattle 0x232CF0). A separate `int me = *(volatile int
  *)D;` before `int m = SPGS->f43D0[me].f0;` pins only the load, not m's chain; a volatile read in
  the middle of an expression is not pinned either.
- *Volatile is not a scheduling barrier*: plain loads of other objects still move above it; only the
  statement's position in the order is fixed. Once the order is pinned, the `bne` operand order
  follows the source (`if (item == m)` for `bne item, m`).
- *A pinned load before a branch goes into its delay slot* like any instruction before it
  (tu_00151020 0x156AF0: `beqz s0; lw v0, 0x14(s2)` from `Atk *bq = 0; bq = b->f14;` before `if (q
  && bq && ..)`). The reverse - the original has `beq; nop` and the load after the branch, ours in
  the slot - is NOT solved by this (SceneCharaSel 0x2AD970).
- Not this class (checked): a whole block's register pressure (ScenePreBattle 0x2D1A40), where a
  constant `daddu a3, zero, zero` lands (sc_ctrl 0x182810), plain colouring (Bullet 0x1B4B70).
- Minimal tests: `tools/od.sh scratch_x/m.c [func ...]` compiles a file with any `//@` tag and prints
  the objdump of its functions - one compile answers several "what does MWCC do with form X"
  questions.
- *(batch 79) An `or` whose operands / result register are swapped* (`or a0, a2, a0` in the
  original, ours `or a1, a2, a1`: the result takes the OTHER operand's register): a two-definition
  local that first holds the operand whose register the result keeps, then the `or` -
  `int v = D.a62C[i + 1]; v = v | (u8)(l[i] & 0xC0); l[i] = v;` (StateShop 0x2E2310 MATCH; the
  sibling 0x2E18F0 84.0% -> 91.4%). Every single-definition spelling (both operand orders, temps,
  `&=` then `|=`) gives the same code. Did NOT help RelayCamera 0x343710 (the GS XYZ `or`: there the
  operand order is tied to the schedule of the x / y chains; best still 96.6%).
- *See also the next block*: this block pins the ORDER of two chains; batch 84's rule decides which
  of two live values gets the LOWER register (definition order). Its four matches combine both: the
  value to rank first as a two-definition local, the other chain's head pinned after it.

**Register colour of two live values (batch 84; docs/notes/batch84.md; applied in batch 85)**
- *Symptom*: loads and order right, two values live at the same time with their registers swapped
  (ours a2 / a1, the original a1 / a2; also t-registers, CSE temporaries, s-registers).
- *Colour order = reverse definition order.* MWCC colours a function's values from the last-defined
  to the first-defined (IR order, i.e. after forward substitution), each taking the lowest free
  register (v0 / v1 / a0 / a1 / ...; v0 skipped where it is live at the exit of a void function). Of
  two values live together the LATER-defined one gets the LOWER register: `int x = A[0]; int y =
  B[0];` used together gives B the lower register, `y = B[0]; x = A[0];` gives A the lower one; in
  `A[0] - B[0]` the second load is lower. Each arm's web of a variable reassigned per arm is coloured
  on its own. A value that lives longer meets more coloured neighbours (t0 instead of a1).
- *The scheduler runs on top*: it hoists loads and chain heads and fills delay slots, so the final
  order is not the definition order. "X issued before Y, but X in the lower register" in the
  original = Y was defined first in the original's IR.
- *Recipe*: define first what the original keeps in the HIGHER register, in a form MWCC does not
  forward-substitute - a two-definition local whose FIRST definition is the load and whose second
  is real (`v = e->v; ... v = v | x;`), a variable used in two blocks, a pointer local - and pin the
  other chain right after it with a volatile head read when needed (previous block). The load still
  floats down to the original's place. Each piece alone (the pin alone, the two-definition local
  alone, the pin before the local) gave 3-7 bad. The four matches:
  ```c
  int v = e->v;                                   /* StatePostBattle 0x22BE00: e->v (t2) first, */
  int c = *(volatile int *)&SPOGS->pl[p].chara;   /* the chara index pinned after it,           */
  v = v | (u8)(SPOGS->chara[c].fC5[id] & 0x80);   /* the or in v                                */
  SPOGS->chara[c].fC5[id] = v;

  int ax = a.v[2];                                /* ScenePreBattle 0x2D6CB0: the operand whose */
  int bx = *(volatile int *)&b.v[1];              /* register the result keeps, defined first,  */
  ax = ax - 0x10;                                 /* the other argument pinned after it         */
  func_0031DC50(bx, ax, a.v[3] - hB, 0, k, 0x80);

  Mov *mv = &o->m;                                /* MotionManager 0x178240: mv (a2, computed   */
  Act *a = o->m.f30;                              /* late in a delay slot) defined before the   */
  ... mm_land(o, a, mv) ...                       /* Act pointer (a1), passed to the inline     */

  ActEnt *e = &D_0039C71C[i];                     /* ObjAction 0x2BB4A0 (opt_propagation off):  */
  if (oa_flipe(e)) ...                            /* the entry as a body-local pointer          */
  ```
- *Not substituted (keeps its definition point)*: a two-definition local with a real second
  definition; a variable used in two blocks; a volatile read (also pins the issue position). A DEAD
  first definition (`int v = 0; v = e->v;`) changed nothing here.
- *Biased colouring*: a value later moved into an argument register takes that register whatever
  its definition order (`x = A[0]; y = B[0]; P[0] = x - y; f1(x);` gives x a0).
- *Inline parameters that stay variables are assigned right to left*: `take(CUR[0], PL[0], &pk)`
  loads PL first, `take2(PL[0], CUR[0], &pk)` CUR first. Substituted parameters: order irrelevant.
- *No effect* (checked in miniature): declaration order or scope of the locals, the value's type
  (u8 / int / u32), the compare spelling, copies into other locals (propagated), an earlier read of
  the same global elsewhere, a variable shared by several arms. **Qualifier (batch 96):** that holds
  for forward-substituted values (what batch 84 tested). For real variables the declaration order
  (and block scope: a block-local is numbered at its place) DOES decide - next block.
- *Open (park without more runs)*: (a) the value the rule wants first feeds the block's own branch -
  the scheduler then issues it first and sinks the other load into the delay slot (StatePreBattle
  0x233120); (b) ~~a loop counter against a compiler-made pointer IV~~ - solved by batch 96 (a
  later web of a reused variable beats a compiler IV: Stage 0x194420 MATCH, StatePreBattle 0x231C50
  96.2%; next block); (c) a 0 / 1 flag preset `r = 1;` cleared on a compare (StgTexture 0x1FCB90);
  (d) a constant assignment (`t = 0`) in a switch block changes the schedule of its loads
  (StateTreasures 0x1EED10).

**Register numbering: declaration order and later webs (batch 96; docs/notes/batch96.md; applied
in batch 97)**
- *First* (batch 277): `tools/regwhatif.py` (section 2, item 4) says which virtual must be numbered
  where, or that no numbering can give the original - before any declaration-order sweep.
- *Symptom*: two values live at the same time in swapped registers (s-registers across calls, or
  a- / t-registers of one loop), loads and order right. Four parked functions matched with this
  block alone (StateShop 0x2E0BD0, Stage 0x194420, ScenePreBattle 0x2DAAA0, SeManager 0x245560).
- *Numbering*: MWCC numbers a function's values and colours them from the **highest number down**,
  each taking the lowest free register of its class (v0 v1 a0..a3 t0..t7 for values not live
  across a call, s0..s7 for values live across one). So **the value numbered later gets the lower
  register**. The order: (1) parameters, in parameter order; (2) real local variables in
  **declaration order** (a block-local one at its place in the text); (3) the optimiser's own
  values (strength-reduction pointer IVs, hoisted invariants, the `andi` of a u8); (4) **last,
  every later web of a reused variable**.
- *Later webs*: a variable assigned again after its first use is split into webs. Its first web
  in code order keeps the variable's number; every later web is renumbered after everything else
  (the compiler's IVs too). Among later webs, the variables come **in the order of each variable's
  FIRST web in the code** (not the order of the later webs). Reuse AFTER a loop does not change
  that loop's colours; reuse BEFORE it does.
- *Real web or not*: real = a call result (`x = g0();`), a load through a pointer or an absolute
  address (`x = SPR(int, 0x884);`), a counter / accumulator, two unfolded definitions, a value live
  across a call. Not real (forward-substituted; its declaration place does not count) = a plain gp
  global read used once (`x = D_x; f(x);`), a single-definition expression (`int w = A[0] + A[1];`
  ranks even below the parameters), copies into other locals.
- *No effect on the numbering*: the type (enum / int / u32; a u8 adds `andi` temps), the order
  inside a for-init (`for (z = 2, y = 1, x = 0; ...)` = `x, y, z`) - but the for-init order does
  move independent `daddu` / `lui` / `addiu` (scheduling: 0x2E0BD0's `for (k = 0, s2 = 0; ...)`,
  0x245560's `w = list` in the for-init after p).
- *Recipe for a swapped pair*: (1) which of the two does the original give the LOWER register? That
  one must be numbered LATER. (2) Real variables: declare it later, or make it a later web - reuse
  a variable that already had an earlier web (a call result or a pointer load is enough; a plain
  global read used once is not). (3) The later webs of two variables follow the order of their
  first webs. (4) A compiler IV is beaten only by a later web. A dedicated local per loop does the
  opposite (batch 91). Try this before any other spelling.
- *The four matches*:
  ```c
  int k; int m; int n; ShopSp i;        /* StateShop 0x2E0BD0: i declared after m (m s5, i s4)     */
  for (k = 0, s2 = 0; k < 3; k++)       /* ... and k's daddu first                                  */

  STG_RELOC(h, j);                      /* Stage 0x194420: ONE counter j for both relocation loops  */
  k = func_00196AA0((void *)d);         /* k gets an earlier web (a call result) after j's first   */
  func_00194080(k);                     /* web, so k's later web (the mode-2 loop) is numbered last */

  t = PGS->chara[i].f28 / 3;            /* ScenePreBattle 0x2DAAA0: the u8 t first holds the level, */
  lv = t > 6 ? 6 : t;                   /* then the row byte - t's later web, coloured first (s0)   */
  ... t = row[0x1551]; switch (t) ...

  for (k = 0; k < 15; k++) list[k] = 0x2B;                          /* SeManager 0x245560: one k */
  for (p = &D_004E5BE0.unit[4], w = list, k = 4; k < 0x184; k++, p++) /* for all three loops    */
  ```
- *Study 224's idioms (docs/notes/batch224.md; `//%%perm` sweeps over parked register-only
  functions, four matched, applied in batch 223)*:
  1. *Later webs in a later loop* (tu_003498E0 0x34A040): two variables reused in a second loop
     (s, ds) take their colours from the order of their FIRST definitions in the first loop - to
     swap them in loop 2, swap their definitions in loop 1 (`s = 0.0f; ds = ...; for (i = 0;
     ...)`; the second loop's own head form did not matter).
  2. *A counter against a compiler-made pointer IV* (tu_00250FD0 0x252270): reuse an earlier
     loop's counter for the loop whose counter must take the lower register - its later web is
     numbered after the IV (one `k` for the a[] and b[] loops; a counter per loop: 94.0%, 468
     versions). The class "loop counter against a compiler-made pointer IV" is not open any more.
  3. *Joint sweeps* (tu_001B5390 0x1B70C0): when a `//%%perm` part changes the score but does not
     match, sweep it together with the next part in one product run - an initialised `T *fs =
     &GLOBAL;` declared after the other initialised declarations (96.6% alone) together with `u`
     before `v` (MATCH; each alone gave nothing or a partial gain).
  Also from the study: the order of the first definitions at the head (a statement taken out of a
  for-init, `v = T1F2_UNIT;` placed after a struct copy) moved the last slot of tu_001F2180
  0x1F51C0 after its declaration order had fixed the colours; plain (uninitialised) declaration
  orders never moved five other members.
- *Study 232's idioms (docs/notes/batch232.md; applied in batch 231)*:
  1. *Block-local pointers in a loop's if-arms push the counter below the IV* (tu_001E2F60
     0x1E44D0, 88.0% -> MATCH): a loop body with two arms, each with its own block-local pointer
     live across calls, gives the counter the LOWER register and the compiler's IV the higher.
     Declare the arm pointers at the function head **before the counter** (one typed variable per
     arm - one shared variable did not match) and the other body values after it.
  2. *An inner loop's locals at the head* (tu_00348540 0x348540, 94.3% -> 97.8%): the inner loop's
     pointer / counter locals declared at the function head before the outer counter (`n, q, f, j`)
     fixed a j / n colour pair that block-locals and every for-init order left swapped.
  3. *The brief's pin on a compare* (tu_0033BE60 0x33D680, 98.7% -> MATCH): `int v = sq[i]; if (v ==
     *(volatile u8 *)&P->f11[k])` - the value the original keeps higher defined first, the other
     operand's load pinned; plain operand orders and loop-init forms did not move it.
  Never moved in that study: plain declaration orders in loops without calls, loop-init spellings
  (`for (i = 0; ...)` against `i = 0; for (; ...)`), hoisted compiler temps (a divisor, `&t`).
- *Open*: a parameter live through the whole function is sometimes coloured first against the rule
  (batch 96's miniatures f2 / f8 / k3); compiler-made temps of one loop preheader (StateShop
  0x2E3720, 88.4%) are not reached by declaration order or reuse.
- *Tool*: `tools/win.py DIS SYM N [skip] [gen.c]` groups the functions of an `od.sh` disassembly by
  the N instructions after their call to SYM and prints each distinct window with the functions
  (and a generator's `/* index ... */` spellings) - "which of 250 spellings gives the original's 7
  instructions" in one compile.

**Which locals keep declaration order; unnamed CSE values (batch 102 study; docs/notes/batch102.md;
applied in batch 103)**
- *Copied locals only*: the declaration-order rule of the block above holds only for a local that
  is **copied** - passed directly as a call argument (anywhere in the function) or returned. Every
  other local (only stored, used in arithmetic, passed inside an expression like `g(a + 1)`) is
  numbered at its **first definition in code order**, among the compiler values. A copied local
  always ranks above a non-copied one (higher register), whatever the declarations. So: to swap
  two non-copied locals, swap their DEFINITIONS; to swap two copied locals, swap their
  DECLARATIONS.
- *Unnamed CSE values*: numbered at their first occurrence in evaluation order - statements in
  order, inside an expression the **right operand of a binary operator first**, call arguments
  right to left (compares too; casts and the operand order inside the CSE'd expression itself do
  not count). Exception: a value whose **last** use is a direct call argument takes that call's
  order (leftmost argument = lowest register; the last such call decides). More register pressure
  does not change the order.
- *A named local ranks above every unnamed value*: naming one of two swapped values moves it up
  (MovieTelop 0x1F0E30: `int off = D_00582DD8[0];` declared first, used as `base + (off & ~3)` and
  written back as `D_00582DD8[0] = off + 8;` - off went from t1 to t3; naming the base too brings
  the swap back, both are then non-copied and numbered at their definitions).
- *`lui v0; ori v1, v0` for a float constant*: the compare is **returned as a value**,
  `return 0.0017453294f > 3.1415927f - t;` (c.le.s; bc1f with `li v0, 1` in the delay slot;
  ModelSugo6 0x2E64B0). Every preset-and-if form gives `lui v1; ori v1, v1`.
- *A clamp written back* (`x = MAX(x, o)`) is a later web of x (coloured first); the if-form
  `if (!(o < x)) x = o;` keeps one web but changes the branch shape (bne in place of beqz + b).
- *Operand order of a commutative operator*: the left operand is `rs` (`a | b` gives `or rd, a, b`),
  two plain global loads keep the source order; exception seen in RelayCamera 0x343800: a
  two-definition local in one operand is put first whatever the source order.
- *Parameter order of a same-unit callee decides which copy a caller's load reads* (batch 103,
  ModelSugo6 0x2E67E0, 1 bad -> MATCH): the caller copies p to a1 (kept across the static
  callees) and the original's first `lwc1 f12, 0x1C0(a1)` reads the copy; ours read a0. The callee
  `func_002E6540(f32 a, f32 *p)` became `(f32 *p, f32 a)` (same code in the callee, EE EABI assigns
  int and float registers separately): the pointer argument is now evaluated first into a0, so
  the float load has to use the copy. When a load reads the other one of two registers holding
  the same value next to a call, try the callee's parameter order first (batch 87's rule).

**Two loads that feed one inline; a load kept below a store (batch 200 study; docs/notes/batch200.md;
applied in batch 199)**
- *Rule 1 - a named local loads first, an inline's argument expression second*: two values that
  meet in one inline call (tu_00329680: the square k and the board size, `lw a0 k; lbu a1 size`,
  a nop in the size test's delay slot) come out in the original's order only when the value
  loaded first is a **named local** (a fresh block local or any reused variable) and the other is
  passed **directly as the inline's argument expression**:
  `int k = D_005C1570[0]; v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;`. An argument
  expression bound to an inline parameter is numbered before the caller's locals of the same
  statement (higher register, issued second). With both named, the size read inside the inline,
  or passed through an outer inline's parameter, the two swap registers or the size loads first
  with k in the delay slot (94.7-97.0%). Five functions matched (0x32B210 / 0x32ED80 /
  0x32FC60 / 0x32FFA0 / 0x3302E0). The other camera events of tu_00329680 / tu_0027C110 with
  the same tail (`if (x < 0x50) D_005C1570[0] = x;` then the cell block) take this form from
  the start.
- *Rule 2 - a load the original keeps below a store into another symbol*: MWCC's scheduler
  moves a load above a store when it can tell the objects apart (the size byte D_005C127A
  against stores into D_005BE140). Read the value **through the stored-to block** (a struct
  view or byte offset of the same symbol: `s = T329_GX->turn.size;` = D_005BE140 + 0x313F) and
  the load stays below the stores (0x330620, 96.7% -> MATCH). Only an unknown pointer
  parameter keeps it too; every store form based on the other symbol lets it move.
- Scan (batch 200): func_00199120, func_001BF3A0, func_002391A0 are other classes (two plain
  globals with no inline parameter; stores to separate font globals; a v0 / v1 swap) - unchanged.

**A reassigned parameter keeps its s-register only with two definitions (batch 199;
docs/notes/batch199.md)**
- *Symptom*: a parameter saved in an s-register for a call (`daddu s3, a2` in the prologue) is
  converted after the call and the result lands in the **same s-register** although no call
  follows; ours (`y = T1A9_Y(y);`, a new local, an inline, two statements) puts it in a temp
  and every register after it shifts (tu_001A9210 0x1A9DE0: 50.9%).
- *Rule*: a variable's later value that has **one** definition is renamed to a fresh value and
  coloured like a temp; a value with **two or more definitions** (a clamp `if (h < 0x10) h =
  0x10;`, `x += 0x10` / `x += 8` in the two arms of an if) stays in the variable's own register.
  func_001A9210's `h = T1A9_Y(h); if (h < 0x10) h = 0x10;` keeps h in s0 (without the clamp: t3).
- *When the original has no second definition to see*: a division by a power of two is MWCC's
  own `bgez v; sra r, v, 9 (slot); addiu v, v, 0x1FF; sra r, v, 9` - the same instructions come
  from `y = v >> 9; if (v < 0) y = (v + 0x1FF) >> 9;` (v = the value before `/ 512`), which gives
  y two definitions: 0x1A9DE0 98.8% (a real clamp, 4 extra instructions) -> MATCH. An if / else
  with both shifts gives a `b` over the else arm (98.8%).

**tu_00236970 (batch 103; docs/notes/batch103.md)**
- *A struct pointer field kept as an address in a register* (`addiu t, c, 4` once, then `lw x,
  0(t)` per pass): read the field as an array element, `((u8 **)c)[1]` (the unit's `TU_ENTS(c)`);
  `c->f4` folds the offset into every load (0x236B30 MATCH; 0x238780 65.5 -> 67.2%).
- *Declaration order of two plain locals still decides their registers*: `u32 i;` declared before
  `TuNode **tail;` gave i t6 / tail t5 as the original (0x236B30, neither copied nor named
  CSE - batch 102's "first definition" rule did not predict it).
- *Stack slots of small locals, read from the holes*: MWCC places them from the top down, smaller
  objects first (2-byte, then 4-byte, then 8-byte; 8-byte ones 8-aligned), and within one size
  the first-declared one highest. A hole in the original's frame tells the real size: a 2-byte
  hole above a `u16` = `u16 c[2]`; a 4-byte hole above an `int` = an 8-byte object (`int k[2]`,
  declared first) (0x2374F0: k 0xA0, c 0xA8, cells 0xAC as the original).
- *A local array reloaded after a call through a pointer register* (`addiu t1, sp, 0x98+i*4`,
  `lw` before the call, `lw a3, 0(t1)` after it; ours kept the value): the array's address
  escapes in the original. `int *dp = &d[i]; ... *dp = nd;` in another loop of the function made
  d escape and gave the reload (0x2374F0, 48 -> 31 bad).
- (batch 107; docs/notes/batch107.md) *An 8-byte struct copied to the stack just before a call
  that takes its address* (`ld` / `sd` next to the `jal`): spell the copy `*(u64 *)&t = *(u64
  *)e;`, not `t = *(XY8 *)e;` - the struct assignment moves the argument setup (a1 before a0,
  or the `sw` order of the TuRay fields after it) and costs 2-13 instructions (0x237100 98.0 ->
  100%, 0x236FA0 86.4 -> 94.3% with the first copy, MATCH with both).
- *A bit test as a branch*: `if ((v & 1) != 0)` gave `andi; beqz` as the original; a plain `v &
  1` in a `for (;;)` gave `sltu / xori / bnez` (0x238340, 0x2383B0).
- *`srl` / `srlv` on a byte index*: `u32 r = (u8)(c - base); bits[r >> 3] |= 1 << (r & 7);`
  gives the srl of the original (a `u8 r` gives sra); `(u32)bits[i] >> (n & 7)` gives srlv.
- *A divisor from the magic number*: `0x68DB8BAD` with `sra 11` is `/ 5000` (the cell size of
  tu_00236970; batch 103's `/ 2000` was wrong there).
- *Not every same-file callee may be static*: 0x2384D0 keeps h in s0 across the call of
  func_00238340, so that callee is global (a static one lets the caller keep caller-saved
  registers; batch 106's rule applies only where the original does that).
- *Hi clamp spelled with `>`*: `MIN(b, a) + 1 > 0x1F ? 0x1F : MIN(b, a) + 1` gave the
  original's `slt` operand order; `... < 0x20 ? ... : 0x1F` swapped them (0x2384D0 86.6 -> 97.1%).
- *Temp registers of the values loaded at a function's head follow the assignment order*
  (later = lower register): when only t3 / t4 / t5 or a0 / a1 are swapped, permute the head
  assignments with a gen_variants `//%%perm` part (0x236D20: 120 versions in one run, 91.1 ->
  97.5%). A struct written through a fresh `&p->e[n]` keeps the base `p + n*16` for the members
  stored first: store order `l, c, a, b` gave the original's two base registers (-> MATCH).
- *A loop-invariant field read before an inner loop* (`lwc1 f4, 8(t9)` ahead of the inner loop):
  a local `f32 nd = nb->d;` there; the inner node declared at function level gave the original's
  s2 for it (0x236D20).
- *A 2-byte value kept in an s-register across calls* (`lhu s0` once, then used after calls):
  the value of a local array whose address never escapes, read once into a local - `u16 tc =
  *(u16 *)ct;` (0x238E80, 57.0 -> 98.5%; the extra s-register also gives the 16 bytes more frame).
- *A `u16` out-parameter in a 4-byte slot* (other small locals at 4-byte steps): `u16 res[2]`
  (0x238E80 -> MATCH; a plain `u16 res` went into the 2-byte hole beside a `u8 [2]`).

**StateShop (batch 79; docs/notes/batch79.md)**
- *A direct member and a cast view of a global are different code*: `D_004DEAB0.m` is an access to
  the object (constant member offsets fold into `%lo`, a store does not kill what MWCC holds of
  other objects), `((T *)&D_004DEAB0)->m` - also `(GameState *)&D_004DEAB0`, the same type - is an
  access through a pointer (the offset stays in the load / store displacement, a store kills the
  values of other objects, which are then reloaded). The original mixes them in one function:
  0x2E04D0 copies a record into `D_004DEAB0.chara[c].r[k]` (no reload of the work block's indices
  after it; through SGS-> 91.0%) and pays through `GS->money = ...` (the work block's f780 IS
  reloaded after that store; `D_004E0BF8[0] = ...` keeps it, 95.5%). types.h GameState / GameChara
  have the members for both since batch 79 (`r[8]`, `fC4`, `fC5[]`, `money`, `l2E0A` / `l2E12`,
  `f2548`, `f43D0` / `f43E0` / `f4480`).
- *The money read decides where its load goes*: after a store into the game state, read the money
  through the same object (`D_004DEAB0.money` / `GS->money`) when the original loads it after the
  store; `D_004E0BF8[0]` is another object to MWCC and its load is hoisted above (0x2DF5C0).
- *`addiu id, 0xC1` + `lbu 4(base)` for GameChara + 0xC5 + id*: a byte pointer + 4 cast to a
  0xC1-offset view, used directly as the lvalue: `typedef struct { u8 padC1[0xC1]; u8 cnt[0x27]; }
  ShopCnt;` `((ShopCnt *)((u8 *)&D_004DEAB0.chara[c] + 4))->cnt[id]` (as `u8 *q = &...->cnt[id];
  *q` MWCC folds 0xC5 again; a named sub-struct, a direct or cast `.fC5[id]` give other forms -
  od.sh tests in batch 79's notes).
- *The volatile head pin on a load inside an index*: `int c = *(volatile int *)&GS->pl[D.f780].chara;`
  before the record copy put the player / chara chain first (0x2E04D0; batch 76's rule).
- *Open (0x2DEA60)*: two loops of one function keep a constant-init guard (`daddu t6, zero, zero;
  slti at, t6, 0x28; beqz`) and are not strength-reduced, the function's other loops are both
  folded and reduced; `#pragma opt_strength_reduction off` reproduces the main loop exactly but
  then nothing else is reduced. No plain form found yet (od.sh: for / while / comma init / chained
  zero init / u8 / s16 counters all fold the guard). **Found in batch 90**: enum-typed counters
  for exactly those two loops (92.8%, parked; §6 "Loop pragmas as plain C" (A)).
- *Float parameters of an asm callee placed between the ints* (cmnparts 0x1AFF60, batch 73's
  rule extended): `func_001AF990(p, id, pos, col, sx, sy, alpha, f)` instead of the natural order
  with the floats last moves the second call's delay slot to the original's (95.1% -> 97.5%); the
  EABI registers do not change with the order. Not applied (the batch 73 rule: only when the
  callee and all callers match); the first call's `mov.s f21, f13` in the delay slot is still open.

**StateTreasures (batch 78; docs/notes/batch78.md; promoted in batch 81)**
- *The unit's `.bss` as ONE struct, third confirmation* (after StatePostBattle 74 / StatePreBattle
  75): an indexed member reached from the first label (`%lo(D_00582A40)` + i + 0x108 = `W.cnt[i]`)
  and every other label of the range a constant member - matched in every function at the first
  compile.
- *Jump-table case bodies out of numeric order, the same in all four switches of a unit*: bodies
  laid out 0, 1, 2, 7, 3, 4, 5, 6 = `case 7:` written between `case 2:` and `case 3:` (the page id
  7 was probably added later in the game's source).
- *A compare chain 5, 2, 4, 3, 0 with cases 3 / 5 sharing the default's block*: source order `case
  0, 3, 4, 2, 5` (the reverse of the test order), the cases without code written as `case 3:
  break;` / `case 5: break;` - the chain still tests them (func_001F0490).
- *A word read again with nothing in between while its address is kept* (`lw t0, 0(t1)` ... `lw
  v0, 0(t1)`, t1 shared; plain C CSE's the second read into t0): the second read through a volatile
  pointer, `*(volatile int *)&l->id[W.f124]` - the address stays CSE'd, only the load is forced (12
  bad -> 3 bad). A read through another base (`W.list[0].id[..]` vs `l->id[..]`) reloads too but
  recomputes the address.
- *A switch-built value with `addiu` constants and an `andi 0xFF` at the join* = an `int` result
  used as `(u8)k` (a `u8 k` gives `daddiu` constants); a second use of the same switch passed to an
  `int` parameter has no `andi` at all (func_001EED10's category switches, StateShop's SHOP_CAT).
- *A `u8` local masked at its use after a join* (`andi a0, a2, 0xFF` before `n - 1`): the local is
  `u8` and its value crosses a join (two assignments / a switch in between); an `int` local gave 14
  more bad.
- *A GameChara item record copied to the stack* (`lb/sb` count loop of 0x13, then `lbu 0x10(sp)`):
  `GcItem it = D_004DEAB0.chara[i].r[j]; if (it.id < 0x7F)` - the align-1 struct copy. Batch 81
  replaced the unit's cast view (`TRGS->chara[i].it[j]`) by this direct member: same code here (the
  function has no store that the cast view's pointer semantics would turn into a reload).

**VU0 pilot (batch 80; docs/notes/batch80.md; applied in batch 81)**
- *`QVec v = {0};` is the original's NULL-tested byte clear loop* (`addiu v1, sp, X; beqz v1, L;
  li v0, 0x10; L1: sb zero, 0(v1); addiu v0, -1; addiu v1, 1; nop; nop; bnez v0, L1; nop; L:`):
  MWCC's own aggregate zero-fill, with no 8-alignment pad at its exit label. A hand-written `if (b)
  do { *b++ = 0; } while (--n);` gives the same loop but a padding `nop` at the exit and, as an
  inline, pointer / counter swapped (StateBattle 0x1D8B50). The same loop is in PartsSugo6
  0x29967C / 0x29B0B0 and tu_00332E20 0x33603C.
- *Two inline expansions that index one table with the same `k`: MWCC CSE's the address*; the
  original recomputes it for the second. Give the second call a differently typed index:
  `x = -(btl_lx(k) - 0x80); z = -(btl_ly((u32)k) - 0x80);` (0x1D8B50).
- `(u32)i` stops the strength-reduced IV of an indexed record (`D_004E5BE0.e[(u32)i]`): the
  original keeps only the IVs of the records it reaches with plain `[i]` (0x1D8B50).
- **A caller that keeps an argument register across a call to a function of its own unit** (it
  does not set a1 again before the next call) **matches only when that callee is a `static` C
  function defined above it**: ScenePreBattle 0x2D7320 / 0x2D78C0 pass `&q` to func_002D2CF0 (a
  leaf that only reads a1) and then to func_001914B0 without setting a1 again; they matched once
  func_002D2CF0 was static C (batch 81), with a pointer variable assigned in BOTH arms (`pp = q;`;
  a plain `&q` is rematerialised after the call). If the callee is still asm, the callee is the
  prerequisite - park the caller with that note.
- *`if (d || rec.b2) return;`* as one statement gives the test shape `beqz a0, cont; nop; b
  epilogue+4; ld ra` (two separate `if (...) return;` give `bnez a0, epilogue`).
- *Wrapper parameter order (the batch 73 rule)*: SceneTitle.c's func_002A76E0 is `(int i, s16 *pt,
  u8 *col, f32 sx, f32 sy, int c, int b)` since batch 81 (SceneTitle.h) - with the floats before
  the trailing ints the callers' jal delay slot holds the last int as the original's; the
  definition matches either way.
- Stack slots: within one alignment class the later-declared local gets the lower address
  (`char buf[0x80]; QVec t; QVec o;` -> o 0xC0, t 0xD0, buf 0xE0).
- A u8 field converted to float as `int` (no unsigned path): `1000.0f * (int)u->f46 + 500.0f`.
- A function inlined with its result unused keeps its volatile asm: func_002CEE80's body in
  0x2D7320 keeps the second `abs.s` but drops the compare - write it as `if (256.0f <
  fabsf_ee(..x..) || 112.0f < fabsf_ee(..y..)) { }`.

**ScenePreBattle (batch 81; docs/notes/batch81.md)**
- *Every `||` operand and join normalised with `sltu v0, zero, v0`* (a rectangle test inline
  materialises 0/1 per operand - `b J; li v0, 1` / `daddu v0, zero, zero` - then `sltu` after each
  operand and after each join before the `bnez` / `beqz`): the `||` chain is used as a VALUE,
  `if ((A || B || C) != 0)` (or `r = A || B || C; if (r)` with `int r` assigned in several places).
  A plain `if (A || B || C)` branches on each operand directly (func_002D2CF0: 47 bad -> MATCH). A
  single test `if (A != 0)` has no `sltu` (none in the original either).
- *A rectangle test inline in if-return form*: `if (p->x > r->x0 && p->x < r->x1 && p->y > r->y0
  && p->y < r->y1) return 1; return 0;` (`c.le.s x, r0; bc1t F` ... `b J; li 1`); `return a && b &&
  ...;` gives very different code (31-44%). The int corners are converted at each test (`lwc1;
  cvt.s.w` = `(f32)` of an int in memory). The first test of each case uses the point's registers,
  the later ones reload it from the stack (MWCC forwards stored values only within an extended
  basic block) - no source form needed for that.
- *A float pair copied with `ld` / `sd`*: `typedef struct { f32 x, y; } __attribute__((aligned(8)))
  PbPt;` and `*t = p;` (also sc_ctrl.c ScPt8, tu_00236970.c XY8).
- *A jump table whose low entries go to the default* (entries 0 and 4 and 7..21 = the after-switch
  block): write the empty cases `case 0: case 4: case 7: ... case 21: break;`.

**Weapon (batch 82; docs/notes/batch82.md; promoted in batch 83)**
- *Two spellings of one range test stop a CSE*: the original recomputes `k - 0x3C` in a second
  if-chain right after a first chain computed it; with one spelling in both chains MWCC reuses
  the first result (one instruction short, then a pad nop at the loop label: 93%). `(u32)(k - lo)
  <= hi - lo` (signed subtraction, cast; `WP_IN`) in the test chain and `k - (u32)lo <= hi - lo`
  (unsigned subtraction; `WP_INU`) in the count chain are not merged (func_0016D330 MATCH). `(u32)k
  - lo` also stops it but adds an `andi 0xFF` of the u8 member; an inline taking `k` does not stop
  it (the parameter is propagated first). `(u32)(k - 0x30) <= 7` gives `sltiu at`, `< 8` `sltiu v1`.
- *Two independent multi-use float locals: the LATER statement's chain is issued first*: `dx = b->x
  - a->x; dy = b->y - a->y;` gives the original's dy-first loads and registers (func_0016C420; the
  other order 81.8%). A volatile pin or a two-definition local did not help there - for such a
  pair try the swapped statement order first.
- *Float tests with one `return` at the end*: `int ret = 0;`, nested / `&&` tests setting `ret =
  1;` and one `return ret;` give the original's `bc1t end` straight to the shared `jr ra` (an early
  `return 0;` per test gave `bc1f; b end; daddu v0, 0` stubs, 16 instructions more); an assignment
  inside the test (`else if (0.0f == (dy = b->y - a->y))`) keeps the order. A repeated `r->x + r->z`
  expression instead of an `x2` local changed only the FPR colouring - and matched (func_0016C5B0).
- *A copy loop as a `static inline` forms its two addresses in the other order*: `static inline
  void keep(WpRec *r) { int i; for (..) vu0CopyVector(&r->old[i], &r->cur[i]); }` computes src
  before dst; the same loop in the body or as a block macro `#define WP_KEEP(r) { int k; for (k =
  0; k < 2; k++) vu0CopyVector(&(r)->old[k], &(r)->cur[k]); }` computes dst first, as the original
  (func_0016DCC0: seven loops at once).
- *A block-local pointer declared with an initializer fixed a swapped s-register pair*: in one loop
  the original's count was in s3 and the record pointer in s4, ours the other way with the
  function-scope `r`; `WpRec *q = w->r58[i];` declared in that loop body gave the original (the
  declaration order of the function's locals - 6 orders - changed nothing). Worth one try in the
  colouring class.
- *`p->m = a = f();`* (chained) stores the call result from v0 in the branch delay slot (`bnez s5;
  sw v0, ..`); `a = f(); p->m = a;` stores from the s-register copy.
- *Static callees confirmed again* (the batch 80 rule): func_0016D330 keeps t0 / t1 / a1 / v0
  across `jal func_0016C1B0`, func_0016DCC0 keeps v0 / a0 / f13 across `jal func_0016C250` (then
  `jal func_0016DB50; mov.s f12, f13` with no a0 set-up) - both callees `static`, defined above.
- *1-bit bitfields*: set to 0 = `andi rX, zero, 1; sll rX, n` (not folded), set to 1 = `daddiu rX,
  zero, 1` - plain `x.b = 0;` / `x.b = 1;`; an `int` parameter stored into an `s8 : 1` field is
  sign-extended (`dsll32 24; dsra32 24`) before the `andi 1`.
- *A shared prototype whose `u8` parameter changes another caller*: model.h's func_0014FBE0 (a
  bone matrix) needs `u8 k` for Weapon (the callee's `andi`; the callers mask `i + 2`), but with
  `u8` effect.c's func_001CCC00 moves its `lbu a1` out of the `jal` delay slot (97.8%), so each
  unit keeps its own local declaration (batch 83; the test of batch 77's func_0031DC50 rule came
  out the other way here).

**Batch 83 (real build; docs/notes/batch83.md)**
- *A local declared LAST fixed a swapped s-register pair* (SceneCharaSel 0x2AABA0: the u8 parameter
  `a` and `int id = W.list[W.cur]` were s2 / s3 instead of s3 / s2 with id declared first among
  the locals - 58 bad; declared after all other locals: the original's). `u8 id` also gave the
  right registers but re-masks id at every use after the branch (`andi`). Try the declaration
  position of an initialised local before other colouring ideas.
- *A pointer to the field kept in an s-register across calls* (`addiu s3, s0, 4` ... calls ...
  `lw a2, 0(s3)`): `u32 *pv = &ch->f04;` then `(f32)*pv / 320.0f` and `func(.., *pv)` (four value
  bars, one assignment of pv each; 0x2AABA0).
- *`(T + i * 0x20)[0x1551]` and `T[0x1551 + i * 0x20]` both fold the constant into `%lo(T)`*; the
  original's `lbu a0, 0x1551(v0)` (offset in the displacement) needs a cast row view:
  `((CsChRows *)D_00378680)->r[id].f1` with `typedef struct { u8 pad0[0x1550]; struct { u8 f0, f1;
  u8 pad2[0x1E]; } r[1]; } CsChRows;` (0x2AABA0; the same row table at 0x1553 in the parked
  StatePostBattle 0x22BEA0). Reading it after a struct copy instead of before moved the whole
  branch's schedule (81 bad -> 20 bad) - statement position matters for such loads.
- *A single-definition local for a converted operand pins the `addu` operand order*: `int x3 =
  (int)SPO_MAX(...); c->f8C = c->f90 = x3 + ((int)a + (int)b);` gave `addu a0, a1(x3), v1(a+b)`;
  the expression in place gave the operands swapped (StatePostBattle 0x22AF30; also the
  two-definition `int s = (int)X; s += ..` forms match). Unlike plain loads, a float->int
  conversion in an initialiser is not forward-substituted.
- *Initialised locals set the order of the function's set-up code*: 0x22AF30 computes `t =
  60.0f * (u32)D_004CA8AC[0][0x29]` first, then `u = D_004E2FAC[0] / 60.0f`, `c = &W.c[p]`,
  `sn = &D_004E235C` - declared in that order (1 of 6 orders: 1 bad; the others 15-20 bad).
  `(f32)(u32)byte` is the unsigned conversion path on an `lbu` (bltz / srl / or / add.s).
- *The game's MIN / MAX nested with the constant first*: `SPO_MAX(0.0f, SPO_MIN(1000.0f, x))` with
  `MIN(a, b) = ((a) > (b) ? (b) : (a))`, `MAX(a, b) = ((a) > (b) ? (a) : (b))` reproduces the
  recomputed inner arm (`c.le.s 1000, x; bc1t` / `c.le.s 0, M; bc1t` to the recompute); an int
  `SPO_MIN(500, v)` gives `slti at, v, 500; beqz` to the 500 arm (0x22AF30). Weapon 0x16C7B0 nests
  four values three deep (`WP_MIN(p0, WP_MIN(p1, WP_MIN(p2, p3)))`, 96 compares) and matched at the
  first compile.
- *A plain `if (f(..)) { ret = 1; ..; break; }` in a counted loop* compiles to `sltu v0, zero, v0;
  xori v0, 1; bnez v0, next` (MWCC materialises the exit test) - no special spelling needed; with
  `!= 0` or `!f()` + `continue` it changes (Weapon 0x16C7B0).
- *A search loop with the test at the top and `b` back* (`L: lw; slt; bnez next; ..; next: addiu;
  b L; addiu`): `for (j = 0;; j++) { id = X[j].id; if (!(id < g.id || (id >= 0x28 && id < 0x35)))
  break; }`; a `for` with that condition in its header is rotated (test at the bottom)
  (StatePostBattle 0x22BEA0).
- *A 0 / 1 value with BRANCHES (`bnez x, L1; nop; b J; daddu a1, zero, zero; L1: daddu a1,
  a2(=1)`) in a function that also needs rebuild-conditionals for a keep-max*: every int
  spelling is if-converted to `sltu` (`#pragma opt_rebuildconditionals off` gives branches but
  breaks the keep-max). **Solved in batch 97** with an enum (batch 90's rule: an enum value is
  not constant-propagated): `typedef enum { SPO_F0, SPO_F1 } SpoF5; SpoF5 f_ = (x) == 0 ? SPO_F0
  : SPO_F1; dst = f_;` gives the original's arms in its order (0x22BEA0 43.4% -> 46.7%; the rest
  of that function is the next point). Still open there: an 8x-unrolled shift loop whose writes use a
  pointer register and reads a W-based address with ONE IV each: a pointer-based write gives an
  IV per unrolled copy.
- *Confirmed again*: `QVec`/struct `= {0}` for the NULL-tested byte clear (PartsSugo6 0x29B0B0) and
  floats before the trailing int of a C wrapper for the caller's `jal` delay slot (func_0028CF00
  is now `(int i, s16 *r, s16 *q, u8 *a, int b, f32 sx, f32 sy, int c)`; its other caller is asm).
  MWCC's own aggregate templates of `PsBox r = {x + 0xE, y + 6, 0x88, 0x18};` are .sdata data of
  the unit (the range 0x39C148-0x39C188 now includes 0x39C178 / 0x39C180).

**SceneCharaSel phase switch (batch 85; docs/notes/batch85.md)**
- *0x2ADEE0 (0x1440, 21 cases, ~1100 stores) matched in 4 compile runs* from `tools/case_stores.py`'s
  draft (batch 83's command line, `--prefix cs`) with a 32-version template. Shape: `CsWork *const w
  = &W; StObj *const o = &D_005C1830; u8 old = W.phase; W.phase = k; switch (*(volatile u8
  *)&W.phase)` (the SceneStageSel 0x2B5D10 form), case bodies in the order of their blocks, a new
  `cs_put` (= ss_put). Misses of the first draft and what fixed them:
  - *Arms*: `beq old, 0xF, L_timer1` with the call arm falling through = `if (old != 0xF) { dir = 3;
    func_002AD970(0); } else { timer = 1; }` (the then-arm is the fall-through).
  - *One global, two forms in one case*: case 19 tests the mode word twice; the original hoists the
    first load above the stores and loads it AGAIN for the second test after more stores through
    `w`. First test `D_004E2DC0[0]` (incomplete array: never killed, hoisted), second test
    `D_004DEAB0.f4310` (a struct member: killed by the pointer stores, so reloaded) - the
    "Re-reads" rule, per access. Cases 0 / 7 / 20 test it once and keep `D_004E2DC0[0]`.
  - *A scalar store next to the commands*: `w->timer = 0xF;` before the title object's `cs_to`
    (case 6) and before `w->dir = 4;` (case 19) - by the last-store listing the timer store sits
    after them; 2 x 2 orders in the template.
  - *Command order is not issue order*: in case 20's tail the original issues the title object's
    stores first, yet the source has `cs_to(CS_L(19), ..)` BEFORE `cs_to(CS_OL, ..)` (the other
    order: 50 bad). The colouring (batch 84: reverse definition order) decides the registers of
    the shared constants, and their anti-dependences the schedule - so near a miss in a store
    blast, generate the orders of the 2-3 commands around it rather than trusting the listing.
- *case_stores.py limits seen*: a base register that is reused as a constant in other blocks (a2 =
  &D_005C1830 at entry, `li a2, 0x172` in case 0) is not followed - the title object's two `to`
  commands were missing from the draft (**fixed in batch 89**: a `--reg` base is followed per block
  from its label until the register is redefined there, and `addiu r, x, %lo(base)` re-makes it;
  0x2ADEE0's draft now has both `cs_to(&o->lerp, ..)`); and a value carried
  across a branch into a join block can be wrong (case 19's `len` showed 0x9A, really 0xF;
  **fixed in batch 105**: the values at a label are what all its predecessors agree on - the
  fall-through and every branch to it after its delay slot - so a case block that stores a
  compare-chain constant now shows that constant; SceneStageSel 0x2B5D10's `?v1` became the
  source's 0x1E, nothing else changed in its listing).

**SceneCharaSel / SceneStageSel VU0 draws (batch 85; docs/notes/batch85.md)**
- Two large VU0 functions (0x2A9CB0 0x7C0, 0x2B1360 0x9A0; one `vu0Micro00` each) matched in 5 and
  2 compile runs from m2c drafts written as templates; the VU0 part was never the miss.
- *A fresh `lui / addiu` of the work block in one statement, index first in the `addu`*, while the
  rest of the function uses the `CsWork *const w = &W;` kept in s0: a block-local const pointer,
  `{ CsWork *const v = &W; func_002A93A0(v->list[v->cur], r, a, 0, 0); }` (a non-const local, a
  byte-pointer form also match; the cast view `((CsWork *)&W)->` gives `%lo` on the cur load and
  base-first `addu`, `w->` reuses s0) (0x2A9CB0).
- *One float local for two uses keeps the callee-saved register for both*: the original's f20 holds
  the phase scale (used before any call) and later the random phase (used across calls); with two
  locals the scale took f1. One `f32 t;` assigned twice matched (0x2B1360).
- *Two dead stack stores of a pointer and pointer + 0x10* (`sw a0, 0x70(sp); sw v0, 0x74(sp)`,
  never read): a local struct `{ CpBuf *b; CpEnt *e; } pk; pk.b = w->buf; pk.e = pk.b->e;` - MWCC
  forwards the members from registers and keeps the stores (0x2B1360).
- *`w->n > i` for a loop test `slt at, s0, v0; bnez at`* (`i < w->n` gives `slt v0` - the SceneStageSel
  batch 73 rule, here in a plain for loop).
- *Floats before the trailing ints again*: func_002B0550 is `(int i, s16 *pt, u8 *col, f32 sx, f32 sy,
  int c, int b)` now (the caller's `mov.s f13, f12` early, `daddu t0, s3` before the delay slot); its
  definition matches either way and its other callers are asm.
- Stack slots followed the reverse declaration order across alignment classes at the first compile
  (`u8 a; int px; int py; u8 col[4]; s16 r[4]; s16 r3[4]; s16 r2[4]; SsPk pk;` -> a 0x9F ... pk 0x70).
- `int id` (not u8) for a list byte passed unmasked to an int parameter (u8 adds `andi 0xFF`).

**MiniMap (batch 86; docs/notes/batch86.md; promoted in batch 87)**
- *`lq / sq` copies of a vector argument are vu0CopyVector, and the escape matters*: the projection
  `mn_xyz(QVec *p) { QVec v; vu0CopyVector(&v, p); ... }` makes the caller's local escape through
  the asm operand, and only then does MWCC fuse `c - 500.0f * w` / `c + 500.0f * w` into `adda.s;
  msub.s / madd.s`; a struct copy or by-value parameter scalarises the local and CSEs the shared
  product into one `mul.s` + `sub.s` / `add.s` (func_0021A460).
- *Two nested static inlines with a vu0.h helper at depth 2 work in a small function* when the inner
  one takes a pointer (`mn_scr(QVec *s) { QVec b; vu0CopyVector(&b, s); ... vu0FTOI4Vector(&i, &b);
  ... }`); by-value parameters at depth 2 gave `jal vu0FTOI4Vector`. The stack layout tells the
  nesting: all depth-1 inline locals of every expansion lie above all depth-2 locals; a block `{}`
  inside one inline interleaves them per expansion.
- *`0.5f * (f32)(1.1666666f * v.y)`*: the cast only changes which of two hoisted constants is
  defined first (FPR order) (func_00218F10).
- *Loop test `n > i` gives `slt at, i, n`, `i < n` gives `slt <reg>`* (again; `!(i >= n)`, casts,
  `!=` do not) (func_00218C10).
- *A count the original reads again at the top of the loop body* (MWCC would reuse the loop test's
  load): `*(volatile u8 *)&m->n27E` there (func_00218C10, func_00219CD0; func_0021BF60's early-return
  test). Batch 86 suggests a study for a non-volatile spelling. **Found in batch 90**: one read
  through the global `MN[k].n27E`, the other through `m` (0x218C10, 0x21BF60; not 0x219CD0) - §6
  "Loop pragmas as plain C" (D).
- *A nested constant loop keeps an outer constant-count loop rolled*: `for (i < 12) { ...; for (j = 0;
  j < 3; j++) e[i].t[j] = 0; ... }` keeps the original's rolled 12- / 8-iteration loops (flat stores
  were unrolled 8x) - the effect of `#pragma opt_unroll_loops off` without a pragma (func_0021B180).
- *Two zero constants in two s-registers* (`daddu s1, zero, zero` / `daddu s2, zero, zero`, then
  `dsll32; dsrl32` before each use): function-scope `f32 s = 0.0f, t = 0.0f;` read through
  `MN_ST(s, t)` = `(u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32)` in a loop with calls; an inline
  taking 0.0f twice CSEs both into one register, int locals fold to `sd zero` (func_0021B220).
- *One pointer local reassigned gives explicit element bases*: `q = &p->q[0]; ...; q = &p->q[1];`
  gives `ori at, 0xB4B0; addu` / `ori at, 0xB500; addu`; direct `p->q[i].x` folds to `lui 1; sd
  -0x4B30(..)` (func_0021B000).
- *A local copied whole from a `.data` template with `lw / sw` pairs*: `T t = *(T *)D_x;` with `extern
  u32 D_x[21][2];` (a struct-typed extern is copied with `lq / sq`: MWCC assumes 16-byte alignment).
  The original was an initialised local array; this keeps `.data` in asm (func_0021C3B0).
- *Sized vs incomplete arrays; MWCC keeps the FIRST declaration*: a sized array (or struct member)
  load is redone after each pointer store in a loop and stays ordered against pointer stores; an
  incomplete `extern T X[];` load is hoisted out of the loop and scheduled after a following store
  (the "Re-reads" rule). A later `extern int X[4];` after a header's `extern int X[];` compiles but
  changes nothing. Batch 87 sized types.h's `D_004C7844[4]` / `D_004E2FA8[4]` for this (every unit
  and every parked score unchanged); before that the staging file renamed the header's declaration
  around the `#include` - still the way when a header declaration cannot change.
- *The game mode as `D_004DEAB0.f4310` when the original reloads it after stores* (func_0021BF60's
  switch, func_0021C720's mode block); `D_004E2DC0[0]` is not reloaded.
- *`f->b0 = on ? 1 : 0;`* (`(on != 0)` gives the same instructions with the bool and the flag in
  swapped registers) (func_00219AA0).
- *A flag byte kept as `m + 0x283` in its own register* = a pointer to the bitfield member, `MnFlags
  *f = &m->fl;` (the first access still folds to `0x283(m)`); two pointers (f, g) when two registers
  hold it (func_0021C720).
- *Early return vs if-block around the loops changes only the epilogue's restore order*: `if (!n)
  return; for ...` gave `ld ra; lwc1 f23; lq s6; lwc1 f22`, `if (n) { for ... }` gave `ld ra; lq s6;
  lwc1 f23` (func_0021BF60).
- *Repeated stores to two records*: `MN[0].f248 = X; MN[0].f24C = Y; MN[1].f248 = X; MN[1].f24C = Y;`
  with X / Y written out each time (CSE'd) gave the schedule; chained assignments and locals stored
  too early (func_0021C3B0).
- *`m = &MN[0]; if (MN[0].tex) { ... m->buf[i] ... }`*: the test folds into `ld %lo(D)` while `m` is
  formed in the delay slot; `if (m->tex)` loads through m (func_0021CBC0).
- *A block-local pointer to an array member* `int *n = m->f26C; n[b] = x;` recomputes `b*4 + m` for the
  store; `m->f26C[b] = x` reused the loop test's address (func_0021DAA0).
- A switch on cases 2 and 3 compiles `beq 3; beq 2; b default`, bodies in source order (the compare
  chain rule).

**Batch 87 (real build; docs/notes/batch87.md)**
- *ScenePreBattle 0x2D7E80 (0x1190, 36 calls) matched in 10 runs* from a template (83% at the first
  compile; the sibling 0x2D7320's pieces reused). What the misses were:
  - *Initialised local copies run in declaration order*: the `.data` word table (12 `lwc1/swc1`
    interleaved with the prologue) is copied before the two `.sdata` byte-pair loops, so it is
    declared first; declaring the byte rows first put the table copy after both loops.
  - *A flag loaded in the delay slot of the test before it* (`lui v0; beqz v1, L; lbu v0, flag`; the
    inline's 0 / 1 result in v1): `in = inline(p); fl = D_004E2FC3[0]; if (in && fl)` - with `if
    (inline(p) && D_004E2FC3[0])` the result took v0 and the flag load waited after the branch
    (`beqz v0; nop`). The batch 84 colouring rule: the flag is now defined later and gets the
    lower register. `!= 0`, a u8 inline, `r = 0 ... break` forms did not help.
  - *A static callee's arm*: `func_002D2CF0(u, q); pp = q;` (the original's `jal; addiu a1, sp, q`
    then `daddu s3, a1`) vs the sibling's `pp = q; func_002D2CF0(u, pp);` (q formed in s3 first).
  - *Packet sprites with table UVs*: the u / v loads come in the original's order per sprite only
    with block locals (`int v = tb.p[j].f4; int u = tb.p[j].f0;` - the 0x2D13E0 rule); 115 -> 2 bad
    with the order chosen per sprite (two of four sprites v first).
  - *A record offset kept across calls into both arms of a branch* (`sll s4, j*12` before the
    texture calls, `addu a0, s4, sp` in each arm) where a sibling sprite reloads its index byte in
    each arm: the texture written out twice, `func_00107040(D, tb.p[sb.v[i][1]].f8 + 0x3F53)` in
    both calls (no `tex` local) - the two reads in one block CSE the address (`addiu v1, v1, 0x1F1;
    lbu 0(v1)`, unfolded) and the arms reuse the value. A block-local `int j = sb.v[i][1];` kept
    j*12 too but folded the address (2 bad); pointer locals (`u8 *jp = &sb.v[i][1]`) grew the
    frame by a 16-byte slot.
  - `(u8)g` on an `int` stack parameter loads it with `lbu`. p3 became `u8` later in the batch
    (func_002345D0's call needs it, below): a `u8` parameter passed on unchanged to a `u8`
    parameter gets no mask in the caller (func_002DA990 stores it with `sd a3` as before), while
    `u8` passed to an `int` parameter added the `andi`.
- *StatePreBattle 0x2345D0 (0x7E0, two jump tables) matched in 11 runs*; the units.csv rodata
  range grew to 0x37C0A0-0x37C150 (jtbl_0037C0F0 / 0x37C120 from C; `tools/rodata_range.py` printed
  a range up to 0x389358 because of the folded message-table labels D_00389338.. - the known
  problem; end the range at the first SHARED item). What the misses were:
  - *Prototypes decide the caller's argument load order*: an `(int)` cast of a pointer argument
    (`(int)D_00598B14[0]`, `(int)D_00598C68`) is evaluated before the plain arguments - with
    `void *` / `u8 *` parameters in the prototype they load in source order; two byte arguments to
    `int` parameters both loaded first, with the third `u8` only the remaining `int` one (the
    batch 65 rule). The definitions (ScenePreBattle.c func_002D9B60 / 0x2DA820 / 0x2DA990) match
    either way, so the pointer / u8 types went into the definitions and ScenePreBattle.h.
  - *A compare whose right operand the original loads first, left operand first in `bne`*
    (`lw v1, item; lbu v0, list[i]; bne v0, v1`): `int m = *(volatile int *)&SPGS->f43D0[p].f0;
    if (D_00598C50[i] == m)`. Every plain spelling either evaluated the left operand first
    (`a == b`, casts, inlines with either argument order, `(long)`), or swapped the `bne` operands
    with the loads right (`b == a`, `(v = a) == b`, comma forms) - MWCC puts the first-evaluated
    operand first in the `bne`; only the volatile read as its own statement separates the two.
  - *A pass-through wrapper*: tu_002BBF00's func_002C0490 called func_002DA990 as `void (void)`;
    with the full prototype in ScenePreBattle.h it is now `(int p0, u8 p1, u8 p2, u8 p3, int p4,
    struct PbTeam *t)` calling `func_002DA990(p0, .., t)` - same 11 instructions (`int`
    parameters add masks).

**StgAmbient (batch 88; docs/notes/batch88.md; promoted in batch 89)**
- *The store target computed before the call* (0x2213B0): the original stores the call result
  with `sw v0, 0(s4)` in the delay slot of the `beqz` after the call, s4 = the slot address formed
  BEFORE the call (in the argument set-up), while a loop after it reaches the same word through
  another pointer. MWCC CSEs the two addresses, or (two symbols for the word, splat's `D_0058E1CC`
  vs `D_0058E1B0 + 0x1C`) recomputes the store address after the call; `T **const q`, inline
  wrappers and pre-declared locals are all propagated to the use. What works: **`#pragma
  opt_propagation off` around the function + `AmbFx **const q = &AMB_W7(c);` declared before the
  call + the other pointer through the other symbol**. Under propagation off a constant-count
  `for (n = 0; n < 2; n++)` keeps its init guard (`sltiu at, n, 2; beqz`): write `n = 0; do {...}
  while (++n < 2);`.
- *Two equality tests on adjacent constants stay two compares only as a switch*: `switch (s) {
  case 4: case 5: ...; default: ... }` (`if (s == 4 || s == 5)` becomes `addiu -4; sltiu 2`;
  0x21F550). The reverse holds too: an original `addiu -2; sltiu 2` is `x == 2 || x == 3`.
- *float -> u8 store*: `D_0058E370[0][k] = (int)(128.0f * x);` - without the `(int)` MWCC takes the
  unsigned path (`c.le.s 2^31`, `sub.s`, `or 0x80000000`, three times the code; 0x221330,
  0x21E410).
- *`bne c, K; b join`* (a fall-through into an unconditional branch to the join) = an inline with an
  early `return b;` for c == K (`amb_map`, 0x2211D0); if / else-if, switch, goto, ternary and
  `opt_rebuildconditionals off` all give `beq c, K, join`.
- *A u32 loop counter in an int sum*: `f(id + (int)i)` keeps `addu a1, s0, s2` per call; `id + i`
  with `u32 i` is strength-reduced into an incremented copy of id (0x21F700).
- *Loop shapes matched with per-function pragmas* (study 90's material): 0x21E350 (a loop with a
  call keeps its init guard `slti at, i(=0), 30`, no IV, its `lui` in the loop) = the ObjAction trio
  (strength reduction / loop invariants / propagation off); 0x221860 (a table index recomputed while
  explicit pointers are the IVs) = `opt_strength_reduction off` only; 0x220860 (parked) needs SR +
  propagation off. The rest of the unit matched without pragmas. **Superseded (batch 90, applied
  in batch 91)**: an `AmbSlot` enum counter in 0x21E350 / 0x220860 (now MATCH), `D_00369930[(int)j]`
  in 0x221860 - §6 "Loop pragmas as plain C".
- *Register choice through definitions* (the batch 84 rule): a call result through its own block
  local before the join (`QVec *q = func_001DF460(c); p = q;` - p gets s6, not fp; 0x221860); pointer
  IVs assigned in the for-init rather than as initialised block locals (0x221860); a second loop of
  a function with its own block-local counter (0x21F9B0); the declaration order of plain locals
  (`p, m, cam, cam2`, from a perm) mattered in 0x2213B0.
- *Slot set-up store order* progress / rate / busy (E2E0, E260, 0630): the source order decides each
  base's register (0x220DC0, 0x220F70, 0x220860). A jump table whose case bodies lie in block order
  0, 1-4, 9, 5-8, 10-14 / 20-24, 15-19 / 25-29 is written in that order (0x21E410, 455 insns at the
  first compile).
- Open (parked; see §8): 0x2210F0 (the filled `b` delay slot), 0x21F9B0 (99.6%: `lui; sw; mtc1` -
  the original issues the `mtc1` of the 1.0f constant after the integer store of the same GPR, ours
  before it).

**StatePreBattle 0x22FB10 and MiniMap 0x219F60 (batch 89; docs/notes/batch89.md)**
- *Region-wise templates for a big switch*: when the parts sit in separate cases, one
  `--variants` run can hold several small selections (each part varied alone, the rest at the
  best key) joined into one file, then one run that combines the best key of each part. 0x22FB10
  (0xCF0, 13 cases) went 92.9% -> 98.2% -> MATCH in 4 runs this way (the join script is a few
  lines of shell: one `gen_variants.py` call per selection, the `//==` blocks of all appended
  to the first output).
- *`MATCH*` on two byte stores to globals with one `%hi`*: `D_00598C76[0] = 0; D_00598C75[0] = 0;`
  came out C75 first; the harness masked the `%lo` (MATCH*), the sha1 check failed on that word.
  Swapping the two statements gave MATCH. Treat a `MATCH*` that names two neighbouring globals as
  two swapped stores, not as a wrong extern.
- *A per-byte loop that the original runs on the struct pointer itself*: `ch` (chara pointer)
  incremented in the loop with the index as a separate counter came out with `ch` in the SPGS base
  register only as `u8 *ch = (u8 *)&...; i = 0; while (i < 0x28) { ... i++; ch++; }` (a `for`
  with a separate `u8 *q = (u8 *)ch` gave the two registers swapped).
- *A list count read through a cast view*: `l[8]` of a `u8 *l = D_00598C50` folds to
  `%lo(D_00598C50 + 8)`; the original's `lbu a0, 8(a1)` from the base register needs a struct view
  (`SpbList *l = (SpbList *)D_00598C50; l->n`, = ScenePreBattle.c PbList). The compare
  `bne loaded, it` came out with swapped operands for `l->id[i] == it` and `it == l->id[i]`; a
  block local `int c = l->id[i]; if (c == it)` fixed it.
- *A store pair in the other order*: `C74 = ...; C73 = 0xFF;` (the original loads B0C before the
  C73 store) and `s->f60 = ...` before `s->f88 = 0xF` - one perm or two keys per such pair.
- *A callee that never writes v0 lets the caller avoid v0 entirely*: MiniMap 0x219F60 has no `$v0`
  anywhere; with its two callees (func_00218C10 / func_00218F10, only called inside MiniMap) made
  `static` (prototype and definition) the first compile went from 254 bad to 53. Check whether a
  function's asm uses v0 at all before the first run.
- *Two float chains, the original's order*: the fl.b4 arm reads the bits of both `s` values (one
  stack slot, `swc1; lwu` each) before it computes `t` from m->f264; ours hoisted the f264 load
  and its `div.s` to the top. A volatile read of the first `s` bits and of the first m->f264
  (`*(volatile f32 *)&m->f264`) pinned it; then a local defined twice (`x = m->f260 - 32000.0f;
  x = x / 500.0f;`) gave the colouring (f260 in f3, not in x's f4). The same pin fixed a scissor
  word of 0x2191D0 (`*(volatile f32 *)&v.z` in the y0 term: the original computes that term
  first).

**Loop pragmas as plain C (batch 90 study, applied in batch 91; docs/notes/batch90.md)**
What decides a loop's shape is the **type of its counter (or of the index / test expression)**,
not the loop's form. Every loop pragma of the matched C units is replaced by these (11 functions,
39 pragma lines; StgAmbient 0x220860 matched with (A) after being parked at 97.9% with pragmas).
- **(A) An enum-typed counter = `opt_propagation off` + `opt_strength_reduction off` for that one
  loop**: `typedef enum { X0 } T; T i; for (i = 0; i < 30; i++) if (A[i]) g(i);` keeps the
  constant-init guard (`daddu sN, zero, zero; slti at, sN, 30; beqz at`), recomputes every access
  indexed by i (`lui; sll; addu`, no pointer IV) and is never unrolled; the same loop with `int i`
  folds the guard, strength-reduces and unrolls. It holds for `for` / `while` / count-down / start
  at 1 / a bound from memory, a parameter or a u32 global (`j < D_0039C740`); in nested loops only
  the enum loop is affected; an enum used only as an index (an int drives the test) leaves its
  accesses un-reduced without a guard. An **enum local is never constant-propagated**: `T m =
  0x100000;` stays a register value (ObjAction 0x2BA650's early `lui` mask). Not for u8 / u16
  counters (an enum has no `andi 0xFF`). One enum type per unit, with its types (`AmbSlot`,
  `FldJ`, `StgSlot`, `OaIdx`); the names are ours - the original's cannot be told.
  *The bottom test's register* (batch 109, Field 0x18DE30): an enum loop written `k < 11` puts
  its bottom compare in a GPR (`slti v0, s0, 0xB; bnez v0`, as in 0x18DD90 / 0x190350); written
  `k <= 10` it is `slti at, s0, 0xB; bnez at` - same guard (`slti at`), same everything else. A
  guarded, un-reduced loop whose bottom test uses `at`: write the bound with `<=`.
- **(B) An index with a signedness conversion = `opt_strength_reduction off` for that one
  access**: `A[(int)j]` for a u32 j, `A[(u32)i]` / `(u32)i * 0x1600` for an int i (or an inline
  whose parameter has the other signedness) - that access is recomputed each iteration, the others
  are reduced, the loop unrolled / folded as usual (StgAmbient 0x221860, cmnparts 0x1AE940).
- **(C) A loop test with a signedness conversion = `opt_unroll_loops off` for that loop**: `int i;
  for (i = 0; i < 0x23000u; i++)` (or `(int)u < K` for a u32 u) is not unrolled; guard folded, SR
  as usual (saveload 0x31FC90). `u32 i; i < 0x23000` IS unrolled - the conversion matters.
- **(D) A count read twice** without volatile: a read through the pointer local (`m->n27E`) and
  one through the global (`MN[k].n27E`) are two `lbu` - MWCC does not merge them (MiniMap
  0x218C10, 0x21BF60; 0x219CD0 keeps its volatile: (D) gives 65.9% there).
- **Reading an old pragma'd function**: `opt_propagation off` for a loop guard -> (A);
  `opt_strength_reduction off` for a whole loop -> (A), for one access -> (B); `opt_unroll_loops
  off` -> (C). Propagation off for something that is not a loop stays a pragma (StgAmbient
  0x2213B0's store target). The hand-written folds of the old "full form" (if + do-while for a
  folded guard, a table load after the guard) are not needed with (A): write plain `for` loops.
- **Does not matter** (minimal tests): `#pragma optimization_level`, empty asm statements, the
  counter as a parameter, const globals / enum constants as the bound, goto / `while (1)` loops,
  loops in inlines; u8 / u16 / long long counters stop SR but add masks / 64-bit ops.
- A loop of an asm function with a constant-init guard is a candidate for (A) when it is
  written: **`tools/dk.sh python3 tools/loop_guards.py [--unit Field.c]`** (batch 90's scanner,
  in `tools/` since batch 91; ~10 s) lists the 32 MWCC functions with such a guard and their C /
  asm state (e.g. sc_ctrl 0x187F60, Field 0x18CF00 / 0x18DE30, StgAmbient 0x21FE00, tu_00236970
  0x2374F0); run it on a unit before drafting its loops.
  Parked with (A) applied, still open: Field 0x18E410 (95.3%, prologue scheduling), StateShop
  0x2DEA60 (92.8%, a `b` to the next instruction with the increment in its delay slot).
  Since batch 93 the scanner also finds a guard whose `beqz` lies up to 40 instructions after
  its `slti` (no other branch or `$at` write between; StateShop 0x2E0BD0's main loop is 10
  apart): 34 functions, StateShop 0x2E0BD0 / 0x2E2980 added.
  Batch 97 wrote the small asm ones as templates: tu_00196E60 0x197070 and Field 0x18CF00 match
  with (A); sc_ctrl 0x187F60's hit is not a loop guard (`k = 15` on one path before an `if (k <
  0x1A4 ...)`) and matched as plain C; tu_00304880 0x304AB0 matches with (A) only standalone
  (batch 97 block below: a callee of another unit kept a1 live).

**Loop unrolling and register webs (StateShop 0x2E0BD0, batch 91; docs/notes/batch91.md)**
- *A `for` without an init statement is never unrolled*; with an init it is unrolled 8x, and
  for a count from memory with the safety checks (the `0x7FFFFFFF` / `0x80000001` tests and an
  8-step body plus a 1-step remainder loop). A shift loop `for (m = cnt[row]; m > k; m--)
  l[m] = l[m - 1];` is the original's 8x form; `m = cnt[row]; for (; m > k; m--)` stays rolled.
- *Reading a constant count from an unrolled loop*: the bottom test of the 8x body is `slti x, N
  - 8` (counter + 8 each pass) and the remainder after it is N % 8 single steps; the 26-chara sum
  is `slti a0, v1, 0x12` + 2 steps, not 18. MWCC picks other factors for other counts (6 for
  18, 5 + 1 for 11).
- *A nested constant loop keeps the outer loop rolled* and unrolls the inner fully: the
  original's `for (k = 0; k < 6; k++) for (m = 0; m < 2; m++) list[k][m] = 0x10;` over `int
  list[3][2]` (6 rows: it writes past the array into the next local, cnt, which is then cleared).
- *The unroller re-evaluates the for-init expression in its checks*: where the original reads a
  global (here SPR 0x15C) again inside the unroll checks, the init is a macro (a comma
  expression) - an inline call there is evaluated once into a register.
- *A variable reused in several loops has a later register web than a variable used only once*:
  each reuse is split into its own web (a new, later node), and later nodes are coloured first
  (lower register; block "Register colour of two live values (batch 84)"). The original's second
  sum (k a2, pointer a3, sum t0) needed a local used only for that sum; the reused `sum` (or any
  other reused local) gave k a3, pointer t0, sum a2. Try a dedicated local when one loop's
  values come out rotated. **Batch 96:** a later web is numbered after the compiler's IVs too, and
  the order among later webs follows each variable's FIRST web in the code (block "Register
  numbering" above). Batch 91's note "the declaration order of i changed nothing" (0x2E0BD0) is
  wrong: i declared after m is half of the fix (12 of the 24 orders of `k, m, n, i` give 99.9%).
- Smaller ones: `for (k = 0, n = 0; k < 3; k++)` puts n's `daddu` first (`n = 0;` before the
  loop puts k's first); `int *l = list[row];` defined before `lv = d->f1;` gives lv the lower
  register; a record pointer `d = &T2->r[i];` gives the original's `+ 0x1D06` address.

**StateShop 0x2E2980 (batch 93; docs/notes/batch93.md)** - the sibling of parked 0x2E0BD0, 0xC70,
MATCH in 7 runs (84.8% at the first compile) with region-wise templates (batch 89's join of one
`gen_variants.py` selection per region; script in the notes).
- *Stack order of local arrays is not the declaration order*: `int buf[7]; int list[11][7]; int
  cnt[11];` came out cnt, list, buf (lowest first); declared `cnt, list, buf` they came out buf,
  list, cnt as in the original. Batch 91's 0x2E0BD0 (`list, cnt` -> list lowest) shows it is not
  simply reversed either: put the arrays into a `//%%perm` part and let one run decide.
- *An unrolled loop's remainder folds a direct member's offset into `%lo`*: the 26-chara sum
  `D_004DEAB0.chara[k].f28` gave the original's unrolled body (IV = `&D_004DEAB0`, `lbu 0x28(iv)`)
  but a remainder with `%lo(D_004DEAB0 + 0x28)` and `0(v1)` / `0xEC(v1)`; the cast view
  `GS->chara[k].f28` gave the remainder right (`0x28(v1)`) but CSE'd the body's base with the next
  loop's (a copy `daddu a0, a1, zero` as the IV). **`((ShopHead *)&D_004DEAB0.chara[k])->f28`** -
  the element address of the direct member, the field read through another struct (here the
  0x2C head that the 54 officer records share) - gives both (also `*((u8 *)&D.chara[k] + 0x28)`).
- *The batch 91 web rule, both ways*: the stage-id loop after the call needed the **reused** counter
  `k` (its web split off late, so it is coloured before the compiler's pointer IV: k a2, pointer
  a3), while the three 8-entry "already listed" searches needed **dedicated** block locals
  (`{ int q; int f; f = 0; for (q = 0; q < 8; q++) ... }`: pointer a0, f a1, q a2) - the shared
  `found` / `k` gave the pointer the highest register. Read which value the original colours
  first: a value coloured before the compiler's IV is a split (reused) web, one coloured after it
  a single (dedicated) one.
- `f = 0; for (q = 0; ...)` and `for (f = 0, q = 0; ...)` put f's `daddu` first; `for (q = 0, f = 0;
  ...)` put q's first (the opposite of batch 91's `for (k = 0, n = 0;` - decide with a variant).
- *A switch whose case 0 is a `b` with an empty delay slot*: `a = 0; switch (ch) { case 0: a = 0;
  break; case 1: a = 1; break; ... }` - the `a = 0` before the switch lands in the range check's
  delay slot, `case 0: break;` (no statement) points the table entry at the join instead. Case
  bodies that only differ in a constant reuse a compare constant already in a register (`daddu a0,
  a1, zero` for `a = 6` after `ch != 6`).
- `list[row][cnt[row]] = id; cnt[row]++;` forms `&cnt[row]` once (`addiu a3, a0, 0x1A0`, then
  `0(a3)`); `list[row][cnt[row]++] = id;` indexes `cnt` from the row offset each time.
- A static C callee above (func_002DE520) lets the caller keep six values in t1..t6 across the
  `jal` (no s-register except for the 8x shift loop): check the original's registers around the
  call before deciding that a function needs s-registers.

**StgAmbient 0x21FE00 (batch 93; docs/notes/batch93.md)** - the per-frame ambience update, 0x9E0,
MATCH in 12 runs (84.8% at the first compile; region-wise templates with `tools/join_variants.sh`).
- *Which f-register an operand gets follows the statement that reads it*: in the original the
  first operand of `c + D` / `D62C * D0DC` sits in the LOWER register. The plain expression gives
  it the higher one (and `D + c` / `D0DC * D62C` give the same code: the order is canonicalised).
  Read the second operand into a local in an earlier statement: `g = D_0039C0DC;
  ... wrap_h(D_0039C62C * g)` (the loads swap, operand order kept).
- *An inline's argument is substituted into the body when it has no memory read*: `a = D;
  D = wrap_h(c + a);` evaluates the body's `pi < (c + a)` first (pi built before the step constant
  c); with a global read in the argument it is computed first. To get "old value first, then c,
  then pi": `a = D; b = c + a; D = wrap_h(b);` (one phase matched with `a = D; D = wrap_h(c + a);`,
  the other only with the extra statement - try both).
- *A 0 / 1 index with branches* (`bne i, 10, L1; nop; b J; daddu v1, zero, zero; L1: daddu v1,
  s2(=1), zero`): every `int m` spelling (if / else, ternary, inline with returns, the reused
  counter) is if-converted to `xori; sltu`; **an enum-typed `m`** (`AmbSlot m; if (i == 10) m = 0;
  else m = 1;`) keeps the branches (rule (A)'s "an enum local is never constant-propagated";
  untested on parked StatePostBattle 0x22BEA0, whose "not solved" 0 / 1 value has this shape).
- *A dead `nop` before a block's first instruction* (after `bne i, 20, skip; nop`) is the removed
  jump into an inline function's body: the toggle block as `static inline void amb_toggle(AmbSlot
  i)` called from `if (i == 10 || i == 20)` gives it; the same code written inline does not.
- *The madd of `4.0f + C * (f32)r` and the LCG order*: the modulo inside a second inline (`u32
  amb_rnd(void) { return amb_rand() % 0xFFFF; }`) builds the 0xFFFF divisor before the seed is
  read; the cast and the multiply stay in the caller (`4.0f + (12.0f / 65535.0f) *
  (f32)amb_rnd()`) or the `adda/madd` pair becomes `mul; add`. The store `D_0039C62C = 0.0f` written
  after the madd statement lands after the u32 -> float diamond as in the original.
- `t = c ? x : 0` as a branchy value: `fl = 0; if (i < 10) fl = D_0058E1A0[i]; if (fl)` (the `0` in
  the `beqz` delay slot; the ternary and `&&` give a `b` around the load).
- *An address register that is neither operand of its `addu`* (`addu a1, v1, a0` where v1 dies):
  the value is an argument of the next call - here `func_0021EB30(s, &D_00484350[s])`, whose
  asm reads `a1` in its prologue. Check the callee's first instructions for argument registers
  before trying spellings of the access (six spellings of the bit-field read all gave `v1`).
- `1.0f - x * x` inside `amb_min(1.0f, ...)` from direct reads of the global
  (`1.0f - D * D`) gave the original's `mul.s; sub.s`; with a local copy it became `adda / msub`.

**ItemModel (batch 92; docs/notes/batch92.md; promoted in batch 93)**
- *A function that only its own unit calls is not automatically `static`*: if the callers keep
  their temps in **s-registers** across the call, the callee is global (func_00254FD0: as a
  `static` C function above 0x255030 / 0x2550A0, MWCC used its register use and kept the
  callers' values in caller-saved registers). The other direction is batch 88's 0x221290 /
  batches 80, 81, 83: callers that keep an argument or temp in a caller-saved register across
  the call need the callee `static` and defined above them. Read the callers' registers
  around the `jal` before deciding linkage.
- *for-init order decides the order of the IV set-up* (`daddu sN, zero, zero` against the
  `lui` / `addiu` of the array): `for (p = D_005A2450, i = 0; ...)` and `for (i = 0, p =
  D_005A2450; ...)` both occur in one unit - try both when those two instructions are swapped.
- *Declaration order of the locals colours the s-registers* when several IVs are live (0x2550A0:
  `int i; int j; ImItem *p; Chara *c;`, one of seven orders matched).
- *An early int -> float conversion into its own f32* stays in an FPR until its late use
  (0x2558C0: `c = p->inst.f164;` at the top, `a = c / 128.0f` after the colour; converting at
  the use moves the `cvt.s.w` down).
- *An end pointer computed before an inline-asm copy* (`n = q + 16; vu0CopyMatrix(q, m); PKT_SP =
  n;`) gives the original's `addiu` before the `lqc2` / `sqc2` block.
- *The E80 gauge clamp* (gauges at +0x80 of a `D_004E5BE0.e[]` record, tu_00151020.c's `E80`):
  the pointer `s = r->data + 0x80` taken before the flag test, the sum MIN'd into an `s16 n`,
  clamp and store in an inline that takes the **record** (`im_set82(r, n)`) and forms +0x80
  itself (its first read folds into `0x80(rec)`, the rest go through a second register).
- *vu0ApplyMatrix with a camera global*: a block-local `ImCam *c = IM_CAM;` per call gives the
  original's argument registers (camera load in a0, destination in a1); the global written in
  the call fills them the other way round.
- *`x > a ? a : x` is not `MIN(a, x)` for u8*: the ternary in that order puts the `andi 0xFF` on
  the alpha, as the original; `MIN(p->alpha, x)` leaves it unmasked.
- *f32 operand order*: a self-update `fh = 20.0f * fh` is canonicalised to `mul.s fh, const`; a
  new variable `v = 20.0f * fh` keeps `mul.s const, fh` (and a new f32 variable instead of a
  reused one also swaps the f-register order).
- *An enum side variable* (rule (A)'s "an enum local is never constant-propagated" in another
  use): with `enum ImSide pl`, the constants 0 / 1 / 2 set in an if-chain are not folded into
  `IM_GS->pl[pl]` - the index is computed in each branch, as in the original.
- *A cast view keeps the field offset in the load*: `((GameState *)&D_004DEAB0)->chara[ch].fC5[0x1E]`
  gives `lbu x, 0xE3(base)`; the direct member folds it into the `%lo`.
- *Equality chains become range tests*: `k == 5 || k == 6` -> `addiu -5; sltiu 2`; in `k == 0 ||
  .. || k == 3 || k == 5 || k == 6` the 0..3 part stays four compares and 5 / 6 the range test.
- *Byte externs the original reaches with `lui` / `%lo` are arrays* (`extern u8 D_0037A30F[];`);
  a scalar `extern u8` is small data and goes `%gp_rel`.
- `(f32)(u32)(u8 * u8)` gives the unsigned int -> float sequence; without the `u32` cast it is
  the signed `cvt.s.w`.
- Repeated switch cases (func_002561A0, 23 cases, 0x10E0): macros (`IM_HEAL`, `IM_MUSOU`, ...)
  matched where inlines did not.

**font / tu_0021DBE0 (batch 94; docs/notes/batch94.md; promoted in batch 95)**
- *A switch's compare chain comes out in reverse source order*: the original's chain 0x5D, 0x5B,
  9, 0xA is the source order `case '\n'`, `case '\t'`, `case '['`, `case ']'` (func_001474C0).
- *A local pointer to a global keeps base + displacement and does not merge with direct member
  loads*: `FontState *s = &G; if (G.cb) s->cb(c, s);` gives the original's two loads; the cast
  view `((T *)&G)->m` merges them (func_001462D0).
- *A range test `c <= 0x9F`* (not `c < 0xA0`) keeps the compare in `$at`; with `<` it lands in a
  value register (FN_SJIS).
- *`x = MAX(x, max)` (macros.h)* gives the `slt at` if/else with an empty then-block; a plain
  `if (max < x) {} else x = max;` gives a value compare.
- *`code = (u8)c;` with int `code` and int `c`* gives one `andi` at the assignment and `addiu` for
  a constant; a u8 local or parameter moves or doubles the andi.
- *Operand order of `mul.s` with a conversion*: `t = (f32)(int expr); x += (int)(t * fw / 20.0f);`
  gives `mul.s f1, f0(conv), f20(fw)`; written inline it is `mul.s f20, f0` whatever the source
  order.
- *Arguments converted to the parameter type are loaded before the plain ones*: the icon draws'
  prototypes `(int x, int y, int z, int a, int pri, u32 w, u32 h)` (int values passed as u32)
  matched func_001463B0 (batch 87's prototype rule in another form).
- *A struct member read through the member, not a local copy*: `c.rec = D_00361E40; cw =
  c.rec->cw * ...;` stores `c.rec` before the `lhu`; `c.rec = rec = ...; rec->cw` sinks the store
  into a delay slot (func_00146630).
- *Char loop on an int local*: `while ((k = *s) != 0) switch (k)` with `code = (u8)k`; `switch
  (*s)` colours the char differently.
- *float -> u16 into an int local*: `int cw = (u16)(rec->cw * fw / 20.0f);` - one andi; a `u16`
  local is re-masked in the loop preheader.
- *Two-digit parse*: `s++; i = (*s - '0') * 10; s++; i += *s - '0';` gives `lbu 1(s)`, `addiu s,
  2`, `lbu 0(s)` and an unfolded `-0x30`; `s += 2; ... s[-1] ... s[0]` folds `-'0'` into the
  offset.
- *Load order of `a += b` on int members*: `c.x += (u32)c.w;` loads w first; `c.x += c.w` and
  `c.x = c.w + c.x` load x first.
- *Plain declarations (no initialiser) declared first get the higher s-register* (func_00146630:
  `int x0;` before `u8 *s = buf;` gave s = s4, x0 = s5; func_0021DBE0: `s16 n;` right after `u8
  i;` gave the original's s5..s0, 81% -> 97.6%).
- *Two stores to a global struct before a call*: `q.a = *c; q.f0 = 0;` puts `sw zero` into the jal
  delay slot; f0 first stores it first.
- *A global flag reloaded every loop pass* (lw inside the loop, lui hoisted) =
  `*(volatile int *)D_004E2F7C`; MWCC hoists the plain read even across byte stores through a
  pointer.
- *A full `lw` of an int table added into a byte*: `pos[0] = pos[0] + dx;` keeps the `lw`; `pos[0]
  += dx` narrows it to `lbu`.
- *`sltiu` on an enum counter whose own loop compare is `slti`*: `(u32)k < 2`; a switch `case 0:
  case 1:` is 4 instructions longer.
- *A constant in a loop guard's delay slot* (`beqz at, exit; addiu a1, zero, 8`) is a variable set
  before the loop and overwritten in it: `d = 8; for (k = 0; k < 4; k++) { d = k * 2; if (...)
  break; }`.
- *Booleans as values*: `c1 = (x & m) == 0;` gives `xor / sltiu`; `c1 = !(x & m);` gives `sltu /
  xori`.
- The stage cell types `FldQ` / `FldBits` / `FldInfo` / `FldCell` and the inlines `fld_cell` /
  `fld_rec` are in `Field.h` since batch 95 (Field.c, tu_0021DBE0.c).

**MiniMap 0x21B470 / 0x218550 / 0x21CC70 (batch 95; docs/notes/batch95.md)**

- *Values spilled to the stack before a loop and reloaded in it* (`sq` / `sd` to 0xA0.. in the
  prologue area, `ld` inside the loop) are loop-invariant expressions written *inside* the loop:
  MWCC hoists them to the preheader and keeps them on the stack. Computing them before the loop
  into locals put them in the wrong place (MiniMap 0x21B470: the colour word of f9E60 from three
  `.rodata` bytes and the XYZ words of the two corner quads; 85.8% -> MATCH).
- *A 64-bit ST word built from two float constants with `lui; dsll32; dsrl32` per half* (not one
  folded 64-bit constant): go through two function-scope `f32` locals,
  `#define MN_ST2(a, b) (s = (a), t = (b), MN_ST(s, t))`; an inline taking two floats gave 57%.
- *`andi rX, zero, 1; sll rX, rX, 7` and an `sb` into byte 1 of a GIF tag*: a 1-bit bitfield
  store `= 0` (`typedef struct { u8 b0; u8 nloop : 7; u8 eop : 1; } MnTagB;
  ((MnTagB *)tag)->eop = 0`); the constant is not folded.
- *Store order of a quad*: the original stores rgbaq, uv0, uv1, then the two XYZ words (zero
  stores sink to their source position); uv0, xyz0, uv1, xyz1 gave 97.0%.
- *A struct member at a big offset reached as `ori at, ...; addu` once, then small offsets*: take
  a pointer to the sub-struct (`MnStrip *r = &p->fB3F0;`); the direct `p->fB3F0.x` folds each
  offset into its own `lui` / `addu`.
- *A store whose pointer is taken after two calls*: compute the value into a local first (`v =
  SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1); a = p->fB470[3]; a[0] =
  v;`).
- *`lui` byte reads of three neighbouring `.rodata` labels* (`D_0037BD6C` / `6D` / `6E`, each
  splat-labelled): three `extern const u8 D_X[];` arrays; one array indexed 0..2 gives
  "inconsistent".
- *A `MnMap` field at a constant index* (`MN[0].f282`) folds into `%lo(D_0058DBA0 + off)` as the
  original's splat label (`D_0058DE22`) - no direct `MnMap D_0058DBA0[2]` declaration needed.
- 0x218550 (60.9% then): the original computes a pointer copy of the map (`daddu a1, s0`) for
  the draw, recomputes the GameState chara address after an inline test of the same byte, and
  tests `50 / f244` straight into `bc1t`; it matches since batch 311 (the last idioms of this file).
- *A materialised bit test `bnez v0, L1; nop; b J; li v0, 0; L1: li v0, 1; J: bnez/beqz v0`* (the
  0 on the fall-through path) = an inline `if (!MN[k].fl.bX) { return 0; } return 1;`; `if (x)
  return 1; return 0;` and `x ? 1 : 0` put the 1 on the fall-through (`beqz`). The same
  early-return shape for chains of such inlines: `if (!mn_pb(n)) return 0; if ((b & 1) == 1)
  return 1; return 0;` gives `li a2, 1; bne a0, a2, L; b J; nop; L: li a2, 0` (`return (b & 1) ==
  1;` gives `xori; sltiu`), and the caller `if (!mn_pok(n)) return 0; return trig;` (MiniMap
  0x21CC70, the pad test of a pad index).
- *`bnez k, L; nop; b J; li v0, 0; L: li v0, 4`* = `k == 0 ? 0 : 4` (`k ? 4 : 0` gives `beqz`).
- *`lbu 0x64(a0)` after `addiu a0, %lo(D_0043FA00)` + index (offset not folded into `%lo`)*: a
  cast view `((Pad68 *)(u8 *)D_0043FA00)[n].f64`; the direct `D_0043FA00[n].f64` folds the 0x64
  into `%lo`. The same for `((Unit88 *)&D_004E5BE0)[k].flags` (`lw 0x80(a0)`).
- *An inline function holding vu0 inlines, called twice in a large function, compiled its vu0
  helpers as `jal vu0UnitMatrix` etc.* (MWCC's inline budget): write the block as a macro with
  the locals passed in, or put the asm in the inline itself (MiniMap 0x21CC70's arrow; both
  forms give the same code).
- *An inline's arguments loaded before its first test* (`lwc1 f0, 0x104(sp); lwc1 f8; lwc1 f5`
  before the branches): in a macro, copy the arguments into locals at the top (`f32 aa = (ANG),
  az = (Z), ax = (X);` - the original's load order is the reverse of the argument order).
- *s2 / s3 swapped between two variables*: the declaration order decides it - 0x21CC70 needs
  `int i; int on; int tg = 0;` (tg declared first took s3).

**Batch 97 (docs/notes/batch97.md)**
- *A `b` over an empty arm before a return*: `r = r >= n ? 8 : r; return r;` (the reversed
  ternary) gives the original's `slt; bnez; b; li 8` (font 0x146370); `if (r >= n) r = 8;` has no
  `b`.
- *A member test read through the register copy and not merged with the later reads of the same
  member* (the original's `lw v0, 0x18(s4)`): read it through a volatile-qualified pointer cast,
  `((FontRec *volatile)rec)->wtab == NULL` (font 0x1471D0; `rec->wtab` was CSE'd with the later
  reads, the global form `D_00361E40[0].wtab` used the global's address).
- *v0 / v1 temps that are all one register off in a function with many same-unit calls*: make
  every callee of the unit `static` (defined above) when none of them writes v0 - one non-static
  callee on a path keeps the temps out of v0 ("v0 is live at the exit"). MiniMap 0x21CC70 60.2%
  -> 95.7% with func_00219CD0 / 0x219F60 / 0x21A460 / 0x21B000 / 0x21B120 static (the unit
  still matches 20 / 20); its last ~10 bad need func_0021A820 / 0x21ABF0 (asm, no `$v0`, no
  calls) as static C too.
- *An argument register kept across a `jal` to a function of ANOTHER unit*
  (`daddu a1, a0; jal f; lbu a0, 0xB(a0)` and `a1` used as the parameter after the call): f is
  defined earlier in the SAME source file, so our unit split cuts one file in two. tu_00304880
  0x304AB0 MATCHES when func_003024E0 (tu_00302200) is pasted in front of it as a static C
  function. **Done in batch 101**: the map's tu_00302200 / tu_00304700 / tu_00304880 are one C
  unit `src/tu_00302200.c` (0x302200-0x305AE0; since batch 107 part of `src/tu_00300360.c`,
  0x300360-0x30B0B0; one `units.csv` row, the three `file_map.csv`
  `.text` rows joined, the `.bss` row renamed, `functions.csv` tu_name updated; sha1 OK at the
  first build), func_003024E0 is static C there and 0x304AB0 matches. Merging two map units
  into one C file is just that: the INCLUDE_ASM lines in address order, `git mv` of the C file.
- *A 0 / 1 store that reuses a constant 1 of an earlier store* (`li a0, 1; sw a0, 0x14C(s0);
  ... bnez v0, L; daddu a0, zero, zero; L: sw a0, 0x118(s0)`): one variable for both, `one = 1;
  s->f14C = one; ... if (p[2] == 0) one = 0; s->f118 = one;` (sc_ctrl 0x187F60).
- *A loop with a pointer IV and a separate counter*: the order of the two initialisers decides
  where `daddu t2, zero, zero` is scheduled - `for (u = D.unit, j = 0; ...; j++, u++)` matched
  where `j = 0, u = D.unit` and `&D.unit[j]` were 2 bad (sc_ctrl 0x187F60).
- *An index into a table pointer loaded after the index math* (`sll; addu; ...; lui; lw table`):
  a cast view of the loaded pointer, `((UBaseRec *)D_004C7850[0])[k].f06`; the plain
  `D_004C7850[0][k]` loads the pointer first (sc_ctrl 0x187F60).
- *A pointer to a global set in the prologue where the original sets it late*: drop the
  `T *const s = &G;` at the top and assign `s = (T *)&G;` where the original's `lui; addiu` is.
- *A u16 copied to the stack and read as two bytes in 4-byte slots* (`sh a2, 0x58(sp); lbu
  0x58(sp); lbu 0x59(sp)`, the slots 4 apart): `u32 a; *(u16 *)&a = info->f4; ((u8 *)&a)[0]`;
  u16 locals are packed 2 apart and moved above the other locals (Field 0x18CF00).
- *The enum counter of (A) with pointer IVs*: an enum `i` keeps the constant-init guard while
  `a++, b++` pointers in the same `for` stay pointer IVs (tu_00196E60 0x197070, Field 0x18CF00's
  `for (j = 1; j < 2; j++)` with the table write through a member view `((FldHdrT *)h)->tbl[j]`
  - FLD_TBL's cast `((u16 **)&h->f8)[j]` swaps the `addu` operands).
- *Register numbering (batch 96) does not reach temps*: RelayCamera 0x343800's CSE'd sums `x +
  w` / `y + h`, tu_00332E20 0x335220's `k` / `q` and Stage 0x194F50's temps did not move with
  declaration order (4 runs each); later-web forms move some registers but not to the original's.

**tu_00257480 (batch 98; docs/notes/batch98.md; promoted in batch 99)**
- *A 4-byte stack home at the top of its 16-byte area where the original has a 16-byte slot at
  +0* (research1 §8, still open for parameters): a single named variable spilled across calls
  gets its own 4-byte home (homes are laid out top-down next to the other locals); a value that
  **merges two named variables at a join** gets a 16-byte allocator slot at +0, like the `sq`
  spills. func_00257A50's pl moved from 0xCC to 0xC0 with `int p = f(o); ... if (c) pl = f(x);
  else pl = p;` and nothing else changed (the copy after the if/else is propagated away; after
  the inner if it adds a block). The parameter pb of the same function stays at 0xEC (parked
  99.4%; `register`, a function-scope copy, `pa = pb` reuse did not move it). Probably the same
  shape for func_001FDAA0's spilled return value.
  **Batch 103: confirmed on StgTexture 0x1FDAA0 (96.7% since batch 6 -> MATCH, 1 run).** Its
  return value was `ret = p;` / `ret = NULL;` on the two arms (home at 0xDC); a **block-local**
  that takes the two values on the two arms and is copied into the function-scope result after
  the if/else gives the slot at 0xD0:
  ```c
  for (j = 0; j < n; j++, k += 0x20) {
      void *r;
      ...
      if (q[j] == 4 && sel == 0xFFFF) { sel = func_001FD490(...); r = p; }
      else                            { func_001FD490(...);       r = NULL; }
      ret = r;
  }
  ```
  (here the copy after the if/else is NOT propagated away: r is block-local, ret is loop-carried).
  **Parameters stay open**: ObjAction 0x2B9B40's spilled a0 (0xBC, original 0xB0) did not move
  with copies of a0 in both arms, `int g = a0` at function / loop scope, a K&R definition or an
  inline (2 runs, 8 forms) - a merge needs two different definitions, a parameter has one.
- *A record byte reached as `lui; addiu base; lb off(base)` at its use* (offset not folded into
  `%lo`): a block-local pointer to the record, declared in the **innermost** block that holds the
  test (`Chara *c1 = &D_00484350[1]; if (c1->b198_1)`); declared one level further out, the
  `lui / addiu` is hoisted above the tests; the direct member and a cast view fold the offset.
- *vu0ApplyMatrix with a constant matrix address and a0 = matrix, v1 = &t*: pass the matrix
  through a block-local pointer (`{ QVec *cm = ((HxCam *)D_004C4130)[i].mC0; vu0ApplyMatrix(&t,
  cm, pos); }`) - ItemModel's camera rule in another form; the direct argument swaps them.
- *`flags | CONST | table[i]` with the table address set up before the constant*: load the table
  word into a block-local first (`u32 f = D_0038A1A0[id].a; ... fl | 0x20000000 | f`); all 11
  orders / groupings of the plain three-term OR give one of two wrong forms.
- *A cull inline that itself calls an inline is not expanded at depth 2* (it became `jal
  hx_clip_out`, 62%): write the test in the function as a materialised flag, `if (hx_clip_out(&t)
  && !(n->f34 & 0x20)) c = 1; else c = 0;` (func_00257650).
- *An lq / lbu register swap in the prologue*: declare and initialise the byte read first as a
  real local (`int g = s->grp;` before the union copy `HxVU up = D_0036C6C0;`); the `.data` up
  vector is batch 68's 3-member union, not a matrix.
- *int, not u8, for byte-table values passed to calls* (kind / grp / lv of func_00257A50): a u8
  local is re-masked with `andi 0xFF` after each call.
- *A static C function whose only caller is asm* (func_00257520, called only by the parked asm
  0x257A50): MWCC still emits the unreferenced static, and the build links the asm `jal` to it
  (sha1 OK at the first build of batch 99).
- `include/tu_00257480.h` (batch 99): the five functions effect.c calls; `func_00258710(u32 k)`
  (effect.c had `int k`; the definition tests with `sltiu`, effect.c still matches).

**font glyph draws (batch 99; docs/notes/batch99.md)** - five sprite-packet functions
(func_00144340 / 0x144830 / 0x144C30 / 0x145060 / 0x145C30) with one inline `fn_tex` and one
macro `FN_GLYPH_UV` shared by all.
- *A texture choice whose two loads are one shared block*: an inline with early returns of the
  first handle and one `return rec->clut;` at the end (`fn_tex`); an if/else chain assigning a
  local gives one load per arm.
- *A product computed twice where the loads are shared*: CSE of expressions runs before load
  CSE / copy propagation, so `n = c->rec->cols * c->rec->rows;` is not merged with the same
  product through the local `rec` (0x144C30 / 0x145060 / 0x145C30); through `rec` it is merged
  (0x144340 / 0x144830).
- *Locals re-read after a call where the original has no s-register for them*: assign them again
  after the call (`code = c->code; rec = c->rec;`, 0x144340). Without it MWCC keeps them in
  s-registers or reloads `c->rec` per branch and picks `div` over `divu`.
- *u32 vs int UV locals*: u32 when the UV words are zero-extended (`dsrl32`, 0x144340); int in
  the other four.
- *`w + x` with x loaded first* (the register of x below that of w): read the operand loaded
  first through a volatile view, `c->w + *(volatile int *)&c->x` (0x144340) or
  `*(volatile int *)&c->w + (c->x + 1)` (0x145C30: w loaded first). The generic rule is
  "Scheduling order of independent chains" above.
- *A UV word after a loop that re-uses the loop's hoisted stack copy* (the original computes it
  again): spell it differently, `(int)(((u32)u << 4) | 8)`. The loop-invariant packed word was
  hoisted and spilled (`sq` / `lq`) because no s-register was free (0x145060 / 0x145C30).
- *A colour product times the loop counter, alpha sign-extended like the products*:
  `(int)c->col[0].a` (0x144C30).
- *Loop locals x / y in s1 / s0*: assign x before y in the body (0x144C30 / 0x145060).
- *Pointer and counter of one loop*: `for (i = 0, o = D_00361EA0; i < 8; i++, o++)` - the init
  order sets the order of the two moves (0x145C30, `.data` table of 8 `{ int x, y; }` offsets).
- *A packet word stored twice in a row*: write both stores; MWCC keeps a dead store to memory
  (0x145060's p[4], first with colour 1's own alpha, then with 0x40).

**tu_00234E40 packet steps (batch 100; docs/notes/batch100.md; promoted in batch 101)** - the
screen flash / fade effect; packet builders with `u32 *p` word steps and `u64 *q` A+D steps
(`sf_w4` / `sf_ad` / `sf_adv` inlines in `src/tu_00234E40.c`).
- *A float word stored from a GPR copy of zero (`daddu rX, zero, zero; sw rX`) and a frame 0x10
  larger than the saves need*: address-taken f32 locals, `{ f32 s = 0.0f; f32 t = 0.0f; p[0] =
  *(u32 *)&s; p[1] = *(u32 *)&t; }` (a union `s.f = 0.0f; p[0] = s.i;` gives the same code). The
  locals keep their unused frame slot. Plain `((f32 *)p)[0] = 0.0f` or f32 locals stored as
  floats give `sw $zero`; 1.0f stays a plain `((f32 *)p)[2] = 1.0f` (0x235E60).
- *A block of direct stores followed by more packet steps keeps its own pointer add only as its
  own statement from the block's base pointer*: `p = (u32 *)(q + n);`. `p += n` and passing
  `(u32 *)(q + n)` straight into the next inline both fold the two adds into one (`addiu 0x48`
  where the original has `0x40` + `0x8`; 0x235E60, 0x236320, 0x236560).
- *A value with calls computed between two packet steps*: compute it into a local after the
  stores before it, then `q = sf_adv(q); q = sf_ad(q, v, 0x40);` (0x235530, 0x235E60; effect.c
  func_001D01A0's form).
- *An OR of two terms that each hold a call, the right-hand call first in the original*: write the
  plain expression, `SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() / 2 - 1)`.
  MWCC evaluates the heavier term (the signed `/ 2`) first and keeps it across the other call; the
  `or` keeps source order. All 14 spellings with the y1 term in a temporary first swap the `or`
  operands (0x236560).

**Large functions of batch 101 (docs/notes/batch101.md): StateShop 0x2DD770, SceneCharaSel
0x2A9410, ScenePreBattle 0x2D0070**
- *A ready test whose byte is reused without `andi` in a later case*: an inline that reads the
  byte twice, `if (D_004E5BCE[0] == 0 || D_004E5BCE[0] == 0xFF) return 0; return 1;`; types.h
  `ready_4E5BCE()` (with a `u8 x` local) adds `andi v1, a0, 0xFF` (StateShop 0x2DD770).
- *Call first, then the global in a compare*: `func_00323850(a, b) > D_004E0BF8[0]`;
  `D_004E0BF8[0] < func_00323850(a, b)` loads the global first and keeps it in an s-register.
- *Pad words without `andi 0xFFFF` before each bit test*: `int rep = pad_rep(); int trig =
  pad_trig();` (u16 locals re-mask; same as 0x1D9DE0's `int t0 = padn_trig(k)`).
- *Money update `lwu; dsubu; dsll32; dsra32`*: `D_004E0BF8[0] = MAX((u64)D_004E0BF8[0],
  (u64)price) - price;` (as StateShop 0x2E04D0).
- *`(i + 1) << 3` recomputed in a case where ours keeps `i * 8` and folds `+ 8` into the load*:
  `i++;` / `i += 2;` inside the case, then `e[i].idx` (SceneCharaSel 0x2A9410). ScenePreBattle's
  `pb_img(b, e, u32 i)` (an inline with an unsigned index) is the other known fix; for 0x2A9410 a
  plain `int` inline helper changed nothing. The pack's entry table as its own local (`CpEnt *e
  = b->e;`) where the original keeps `b + 0x10` in a register.
- *A UV constant (`lui 8`) materialised early and reused*: write `SCE_GS_SET_UV(uu, 8)` at each
  use; a `u64 uv` local holding it schedules the constant late (34 bad in one block; 0x2A9410).
- *Uninitialised locals read from the frame at entry* (`lw s1, 0xD4(sp)` before anything is
  stored there): a small `int w[3]` array whose elements are set only on some paths; MWCC keeps
  the elements in registers and loads their start values from the array's slots (ScenePreBattle
  0x2D0070).
- *An x word computed before the y division's zero check* (`dsll32 fp, ...` above `bnez`): a
  `long` local assigned between the two XYZ stores (`xm = PB_X(w[0] + (x + 0xE)); p[8] =
  SCE_GS_SET_XYZ(xm, ...)`), as batch 62's 0x2D17C0; where the x is computed right after the
  packet call, before the colour word, assign the long first (0x2D0070's xr).
- *A sum `w + (x + C)` with the CSE'd `x + C` second* (`addu s0, s0(w), v0(x + C)`): write
  `w[0] + (x + 0xE)`; `x + 0xE + w[0]` puts the operands the other way round.
- *Draw loop counter and pointer IV swapped (s0 / s1)*: a fresh counter `int j` for the loop
  instead of reusing the earlier loop's `i` (0x2D0070).

**tu_00302200 front (batch 104; docs/notes/batch104.md; merged into the unit in batch 105)** -
the stage-object action handlers (sound slots, spawner groups, the "move" parameter blocks).
- *Switch compare order is the reverse of the source case order*: cases 0,1,2,3 -> compares
  3,2,1,0 (0x302D10); ObjAction's act_on 0,2,1,3 -> 3,1,2,0. Read the case order backwards.
- *`a >= b` on floats* gives `c.lt.s; bc1f; v0 = 1; else v0 = 0`; `!(a < b)` gives bc1t + xori.
- *A named local for one of two masks of the same byte* takes the higher register: `b = k & 0x40;
  s += k & 0x3F;` gave the original's v0 for the unnamed `k & 0x3F` (0x3026B0).
- *`switch (on) { case 0: i = 1; break; default: i = 0; }`* keeps a branchy 0 / 1 select where
  `on ? 0 : 1` and if / else become sltu / xori (0x304200, 0x303E20).
- *`r = (cond) ? r : NULL;`* gives the empty then-arm (`b` over `r = NULL`); an if / else in
  place of `?:` for the next value stops MWCC hoisting the later `r != NULL` test above it
  (0x303550).
- *`u32 span = (u16)(a - b);`* masks once, before the next store (0x3031A0).
- *Count loops*: `int n = 32; while (--n)` = a computed count with guard; `u32 n; for (n = 15; n
  != 0; n--)` = the 5x unrolled bnez count-down (0x302410, 0x303010).
- *A second pointer name keeps the parameter's register for the other uses* (`QVec *mm = (QVec
  *)o;` in the vu0 calls, 0x302350).
- *Shared "return 0" blocks after an arm = `if (x) { ... } else { return 0; }`*: an early
  `if (!x) return 0;` gives an inverted branch over an inline return (0x3037D0).
- *A dead local array cleared with the NULL-tested byte loop*: `int ids[2] = {0};` (8 bytes,
  never read; the original stores into it in its own loop). Its initializer runs where it is
  declared: the call before the clear (`ActSlot *s = func_002BA840(o);`) is declared first
  (0x303E20).
- *Loop variable order*: `u16 *e; u32 i;` (i declared after e) gave i s4 / e s5 as in the
  original; `u32 i; u16 *e;` swapped them. `e = func_002082B0(e), i++` keeps the increment after
  the call (0x303E20).
- *`u32 b = o->f5A; if (b < 0xFF)`* gives `sltiu` and `addu a0, s0, s4` with no `andi`; a u8
  local gives `slti` and an `andi 0xFF` before the add (0x303E20).
- *A stack array element read inside a vu0 asm operand keeps the frame offset in its own
  `addiu`* (parked 0x3037D0, 98.2%) - unsolved.

**tu_00302200 back (batch 105; docs/notes/batch105.md)** - 18 functions, 15 at the first or
second compile; the rest:
- *An empty `bltz x, next; nop` before a u8 -> float diamond, and the vu0 operand addresses
  computed again after it*: the float argument in its own block-scoped local, `{ f32 fk = k;
  vu0DivVector(&p->pos, &v, fk); }`, and the same for the int conversions (`{ f32 f1 = k - 1;
  vu0ScaleVector(...); }`). Passed directly, the conversion has one diamond and the addresses
  stay CSE'd in other registers (0x304BE0, 80.5% -> MATCH).
- *A call result stored and tested from a copy* (`daddu a0, v0; ... beq a0; sw v0, 4(s0)`):
  `p->h = f(); if (p->h != 0x107) g(p->h, ...);`; `h = f(); p->h = h;` stores the copy (0x304880).
- *An arm's `return 0` placed after the switch's other arms*: `break;` out of the case to the
  function's final `return 0` (0x3053F0); `if (s) {...; return 1;} return 0;` inside the case puts
  it right after the arm.
- *`dsll32; dsra32; sltiu` on a count* = the count compared with `sizeof(a) / sizeof(a[0])`
  (size_t is 64-bit unsigned): `D_0039C7BC < sizeof(D_005EBF80) / sizeof(D_005EBF80[0])` (0x3050A0).
- *A sum of two quotients whose registers / addends come out swapped*: name both in the inline
  (`f32 rise = h / up; f32 fall = h / down; return rise + fall;`) and take the inline's result in
  a local in the caller (`f32 t = t302_total(); s->f4 -= t;`, `f32 tt = ...; f(tt + t)`; 0x3059A0,
  0x305610). The plain expression matched only where its value went straight into a compare.
- *An address kept in a0 across a static callee* (0x3057F0: `addiu a0, a2, 0x40` before the test,
  reused as the next call's a2): a pointer local assigned before the `&&` test, `QVec *pos =
  OBJ_POS40(o); ... if (near && func_003025D0(pos, r)) h = func_002EACD0(.., pos);` - works
  because func_003025D0 is static C above.
- *A parameter that the original keeps in the lowest s-register*: copy it to a local declared
  last (`u8 *p = data;`, batch 102's "copied locals keep declaration order"; 0x3050A0).
- *`d = on ? d : -d;`* gives `beqz on -> neg.s` with the load in the delay slot and a `b` over;
  `if (!on) d = -d;` gives `bnez` over the neg (0x305220).
- *Only the delay-slot choice wrong after the registers are right* (an `andi` where the original
  has the `addu`): keep the declarations in register order without initialisers and permute the
  assignment statements in one `gen_variants.py` `//%%perm` run (120 versions; 0x305220 matched
  with `bits, ent, v, i, b8`). Declaration order decides the registers, statement order the
  scheduling ties.

**ScenePreBattle 0x2CDBF0 (batch 105; docs/notes/batch105.md)** - the 0x1290-byte phase switch
(16 cases, compare chain, 39 interpolators) matched in 5 compile runs from `case_stores.py`'s draft.

- *A case block's store of a register it never sets is a compare-chain constant*: `li a3, 0x10;
  beq a0, a3, ..` early in the chain, later `sh a3` in case 3 / case 0 = the value 0x10 (also
  0x16, 0xE, 8, 0x1A, 0x18, 0xA here). Before batch 105 `case_stores.py` printed the value of the
  block above instead (0x118 for 0x10; first run 75.7%, 96.6% once corrected). If a listing
  looks odd, list each block's live-in registers (read before written) and take their values
  from the chain. The shared constants' colouring then comes out right by itself.
- *Rows written in a loop*: `pb_put(&W.list[i], -0xF0, i * 0x18 + 0x50, ..)` with the
  expression spelled out in each call (MWCC strength-reduces it). A `y += 0x18` counter, a
  `y = i * 0x18 + 0x50;` local or `y` set before the loop gives the same instructions with the
  counter and y registers swapped (96-98%); `s16 y` adds `dsll32 / dsra32`.
- `func_0030C190(void *o, f32 t, u8 a, u8 b, u8 c, int n)` (tu_0030C0C0, asm: the blink
  object's parameters; the float goes to f12 whatever its place) and `func_0030C160(void *o)`.

**tu_00300360 = 0x300360-0x30B0B0, action type 15 at 0x305AE0 (batch 106 staging, promoted in
batch 107; docs/notes/batch106.md, batch107.md)** - batch 107 merged the file map's 24 units
tu_00300360 ... tu_0030AAD0 (three of them C units) into one C unit: sha1 OK at the first
build (guide §9: a wide merge works when the `INCLUDE_ASM` lines stay in address order).
- *A same-file callee keeps the caller's registers only when it is `static`* (confirmed directly):
  C copies of func_00300360 / func_00302500 above their callers changed nothing while global;
  `static`, 0x305AE0 went 63.8% -> MATCH, 0x306540 89.7% -> MATCH and 0x3065E0 kept t in t1.
  So when an original keeps a1..t1 / f-registers across a `jal` into another map unit, that
  callee is static in the same file - and every caller of it is in that file too (the evidence
  for the merge: func_00300360's callers reach to 0x30AAD0).
- *Reverse `.bss` / `.sbss` order = one file*: from 0x302200 to 0x30B0B0 the units' data lie in
  reverse text order (MWCC emits a file's .bss / .sbss in reverse declaration order); the
  neighbours on both sides are in forward order.
- *`T304Idx` (enum) counter = loop entered with `b test`, no strength reduction*: the addresses
  derived from the index are recomputed each pass (0x306D20 player records, 0x306F50 part
  records). With `int` / `u32` MWCC rotates the loop and adds pointer IVs.
- *The second for-init expression lands after the counter*: `for (i = 0, e = h->e; ...)` puts e's
  init after `i = 0` / in the guard's delay slot; a separate `e = h->e;` before the loop goes
  first (0x306070); 0x307250 also needed `n = h->f4` inside the for.
- *Loop constants in f20 / f21*: locals assigned once before the loop, at the right statement
  position (0x306F50: before `en = ...`; after it the constant's lui goes to v0, not v1).
- *A `u16` parameter in the prototype avoids a re-extension*: with `int id` MWCC emitted `andi a0,
  s2, 0xFFFF` before the second call although s2 was already zero-extended (func_0024F8B0 /
  func_0024F9B0).
- *A switch without `default`* gives the out-of-range path `b epilogue` with `v0 = 0` in the
  delay slot and lets the case bodies fall into the shared return (0x3074B0); `default: return
  0;` gives the bodies their own return stubs (+4 insns).
- *Box pointer `T305Box *b = &h->box`* gives `addiu a0, v0, 0x10; addiu v0, a0, 0x10` (one base,
  second address from the first); `&h->box.b` / `&h->box.a` give two addiu from v0.
- *Linked-list init as a loop*: three `w[k].next = &w[k + 1]` statements fold each offset into
  `%lo(D + k * size)`; `for (i = 0; i < 3; i++) w[i].next = &w[i + 1];` keeps one base (0x305F50).
- Declaration-order permutations of 4-5 block locals in one `gen_variants.py` run (20 / 120
  versions, `-j 8`) settled 0x3069D0 / 0x306F50 in one run each.
- Open: func_00306150 (94.3%): the original divides the size parameter in a1 directly, ours
  copies a1 to s2 first (`nonmatching/tu_00300360/func_00306150.c`).

**tu_00300360 0x3077F0-0x309350, action types 16-21 (batch 110 staging, merged in batch 111;
docs/notes/batch110.md)** - 48 functions, 34 at the first compile of the whole file.
- *Two bit arrays updated together, the second load scheduled above the first store*: they are
  one object. Here types.h's `D_0058DBA0[0x278 + (k >> 3)]` and `[0x508 + (k >> 3)]` (Field.c's
  spelling); with two externs (0x58DE18 / 0x58E0A8) MWCC knows they do not alias and loads both
  bytes first; pointer locals do not change that. Write the mask in each statement,
  `|= (u8)(1 << (k % 8))` / `&= ~(u8)(1 << (k % 8))`: an `m` local swaps the mask and address
  registers (0x307C60).
- *`k + i` strength-reduced into an extra register although the int-conversion trick is used*:
  make both `u32` (`u32 k = o->f5A; u32 i;`). With a `u8` k, or an `int` k or i, MWCC adds a
  pointer IV (0x3081E0 / 0x308030; 24 type pairs x 4 prototypes tried, only u32 / u32 matched).
- *A `default: return 0;` makes MWCC fold `if (call()) return 1;` into `sltu`*: leave the default
  out, `break` from the case and put one `return 0` after the switch; the branch to it gets the
  `daddu v0, zero, zero` in its delay slot (0x308650; compare the switch note of 0x3074B0 above).
- *`sltu v0, zero, v0; xori v0, v0, 1; beqz` on a masked byte*: `if ((o->f69 & 7) ? 0 : 1)`.
  `== 0` and `!` give a plain `bnez`, a `(u8)` cast gives `xor / sltiu` (0x308910).
- *A byte written through `((u8 *)o)[0x67]` gets its address in an s-register*: use a struct
  member (types.h `Obj70.f67`, was `pad67`; 0x308910).
- *`vu0Sqrt` as an argument of `vu0DivVector`, or inside a static inline, is a `jal`* (vu0.h
  says so): write the normalize in the function, `vu0MulVector(&sq, q, q); len = vu0Sqrt(sq.x +
  sq.y + sq.z + sq.w); vu0DivVector(q, q, len);`. The extra s-register and the 0x10 bigger frame
  were symptoms of the `jal` (0x308B80).
- *`lq a2, 0(rA); sq a2, 0(rB)` (plus a `nop`) in a function that uses COP2* is
  `vu0CopyVector(dst, src)`; a plain struct assignment gives `lq v0 / sq v0` (0x308D80).
- *For-init order decides what goes into the guard's delay slot*: `for (i = 0, n = h->f4, e =
  h->e; ...)` matched; `n` before the for, or `e` first, put e's `addiu` above the guard
  (0x308D80; the note on 0x307250 above).
- *Two float members stored in the original's load order*: the original loads 0x18 before 0x14,
  so the source stores `c.f124` before `c.f120`; in the wrong order the harness reports
  "inconsistent: D_005E8B10" (0x308B80).
- *A result the caller masks itself*: 0x308180 has `andi 0xFF` after `jal func_00303D10` -
  the callee is declared `int` (its own `lbu` matches either way), the caller returns `u8`.
- *A `u8 k` passed to an `int` parameter keeps an `andi 0xFF`*: `int k = func_002081B0(id,
  10);` where the original has none (0x307B10).
- A same-file static whose address is passed (func_001907E0's callback) before its definition:
  a forward `static` declaration matched, no reordering needed (0x307830 / 0x307A20 / 0x307E00).

**SceneCharaSel 0x2AC6E0 / tu_00236970 0x238A50 (batch 111; docs/notes/batch111.md; both
parked, 68.5% / 86.5%)**
- *A counter initialised to 0 that the original keeps in an s-register* (`andi a0, s0, 0xF`,
  `sll v1, s0, 3` where ours has `andi a2, zero, 0xF`): `int k = 0` is copy-propagated; the
  chained `k = tail = 0;` (with `head = 0;` as its own statement, so the loop guard still folds
  to `beqz tail`) keeps it (0x238A50: 38% -> 41%).
- *A u8 local that the original keeps in fp is spilled to a byte home in ours* (`sb / lbu 0xE0`,
  frame 0x10 bigger): make it `int` and write the `(u8)` at the assignment, `m = (u8)((e -
  base) / 16);` (0x238A50: 41% -> 45%; the same mechanism as the `u8 sel` note of 0x2ABF20).
- *A .rodata table load hoisted out of an outer loop that contains a call* (`lbu s0,
  %lo(D_x)` before the loop): the extern must be `const`. Ours reloaded it each outer pass
  (hoisted only out of the inner loop, into a t-register) and the s-registers shifted by one.
  A `(const u8 *)` cast at the use does nothing; change the unit's extern and run the whole
  unit (0x238A50: 45% -> 57%; with the next point 82%).
- *A cell-entry base loaded once before an inner loop and spilled with `sq`* (`lw a3, 4(n);
  addu v1, a3, m * 16; sq v1, 0xA0`): `ne = (TuEnt *)n->f4 + m;` (block-local, assigned before
  the loop) and `&ne->fl[j]` inside. The `TU_ENTS(n)` array-index macro reloads `n->f4` in each
  pass (the opposite of 0x236B30, where that reload is the original's).
- *A vu0 call written inside a static inline is a `jal`* (vu0.h says so; 0x2AC6E0's Bezier
  `vu0ApplyMatrix` again): write it in the function body; `m2 = m;` (a by-value 4-row copy, lq/sq
  x 4) declared last gives the original's frame.

**tu_001DB650, the battle unit groups (batch 112 in staging, promoted in batch 113;
docs/notes/batch112.md)**
- *A member count with no guard but an unfolded pointer set-up* (`daddu i, 0; ...; sll v0, i, 2;
  addu a0, g, v0; nop; loop:`, no `sltiu` guard): an inline do-while with a chained zero init,
  `u32 i; int n; i = n = 0; do { if (g->u[i]) n++; } while (++i < 13); return n;`. The `for`
  with `i = n = 0` keeps a guard; plain inits fold the set-up; `int n` declared before `u32 i`
  swaps their registers (0x1DB650, 0x1DCC30, 0x1DBC10).
- *`b END; nop; nop; else: li 7; nop`* (a dead nop after the branch, one after the else): an
  inline `if (f) return MIN(f->fF * 6 / 5, 9); return 7;`. The if / else written in place gives a
  select without the nops. Other parked functions with a stray nop before a loop or after a `b`
  may be inline helpers of the original.
- *`n - 1` in the delay slot of the next branch* (not sunk into both arms): `n = count(g) - 1;`
  - a separate `n--;` is duplicated into each use.
- *`return g` placed after the else arm* (`b RET` from the then arm, `b CONT; sw; nop` in the
  else arm): `if (A) { if (n >= lim) continue; *out = ...; } else { ...; continue; } return g;`.
- *A loop's element variable in the lowest register*: reuse a local that is dead by then (the
  leader `l` of the start: `l = g->u[k];`). Its later web is coloured first; a fresh `Unit *m`
  came out one register higher than the original's (0x1DBC10).
- *`sltiu at` (branch) vs `sltiu v1` (value) for a clamp to zero*: `n > 2 ? n - 2 : 0` gives the
  branch form, `n >= 3 ? n - 2 : 0` the value form.
- *An enum-typed flag keeps if / else arms* (`beqz; b; li 0 / li 1`, as with
  `opt_rebuildconditionals off`): `TdbBool k; if (fl & 0x80) k = 0; else k = 1;` - a u8 or int
  local is if-converted. The same enum local holding a test, `TdbBool has = p != NULL; if (has)`,
  gives the original's materialised `sltu v, zero, p; beqz v`.
- *An entry's pointer member for a variable index*: pass the record pointer into an inline
  (`tdb_epos(TDB_E(k))`), else the two offsets (0xFD60 + 0x14) fold into one constant; for a
  constant index the direct member `*(Chara **)&D_004E5BE0.e[0].data[0x14]` folds into %lo as
  the original does.
- *A (x, z) byte pair copied with `lhu / sh`*: a 2-byte struct copy gives `lh`, so the cell is a
  union with `u16 w` (types.h `UnitCell`) and the copies use `.w`.
- *Promotion (batch 113)*: the private views became types.h's own types without a code change -
  `Unit88` got the members (and a `u64 f38`, which makes it 8-aligned: no unit moved), `Rec6C`
  the group layout; the unit keeps `typedef Unit88 TdbUnit; typedef Rec6C TdbGrp;`. A pointer
  difference against another record type at the same address (`Unit88.info` is `UnitInfo *`,
  the unit subtracts `D_004C7850[0]`, a `UBaseRec`) is written with a cast at the use, as
  ScenePreBattle.c does (same code).

**tu_00236970 0x239920 and StatePostBattle 0x22DAF0 (batch 113)**

- *`|x| < eps` materialised*: `static inline int near(f32 x) { return !(0.0001f <= fabs_bits(x)); }`
  gives the original's `bc1t; daddu v1, s1` 0 / 1 and its `xori 1`; a `!far(x)` form (far returning
  the plain compare) was 3-11 insns worse.
- *An inline used twice gets its own stack slots per use* (0x239920's cell check: 0xD8 / 0xDC, then
  0xD0 / 0xD4). A reload in the inline of a member the caller tested just before (nothing in
  between) needs a volatile read there (see "Re-reads").
- *Block locals take stack slots in declaration order* (the first declared gets the highest
  address): `XY8 w` before `XY8 p`, `TuRoute tmp` before the three Vecs gave 0x239920's frame.
- *The order of pointer assignments at the top can decide the s-registers* when the declaration
  order changes nothing: 0x22DAF0's `b = ...; pl = ...; a = ...; sel = W.f844;` (sel last) gave
  the original's pl s0 / a s1 / trig s2, the declaration order of pl / a / trig had no effect.
- *A one-of-two test materialised before the branch*: `li 1` / `daddu 0` then `beqz v0` is an inline
  `if (x == 1 || x == 8) return 1; return 0;` (0x22DAF0 f0C case 6).
- *A cast view vs the direct member of D_004DEAB0*: `SPOGS->pl[W.p].chara` gives `lw 0x4340(base + p
  * 0x48)`; the types.h GameState member `D_004DEAB0.pl[W.p].chara` folds 0x4340 into the `%lo`.
- Open (parked 0x22DAF0): the original recomputes a bit array's address and `(u8)(1 << (id % 8))`
  for the store after the test (13 insns); plain, `1U <<`, a test inline, a store inline with its
  own parameter - MWCC reused them every time. And after a 0x13-byte struct copy onto the stack
  the original reloads a cast-view member (`SPOGS->pl[p].chara`) it read just before the copy.

**tu_00300360 0x309350-0x30B0B0, action types 6 / 7, 9, 10, 22, 26-29 (batch 114 staging,
merged in batch 115; docs/notes/batch114.md)** - 39 of 42, 31 at the first compile.
- *One saved register too many, holding a base + offset that two calls take* (`addiu s3, s1,
  0x30` once, then `daddu a2, s3` at both calls; frame +0x10): the callee's parameter is a
  **pointer** and the prototype says `int`. The cast argument `(int)&r->dir` is CSE'd across
  the call; a pointer argument is recomputed after each call like the `void *` next to it.
  effect.h's func_001CEB30 / func_001CECA0 take `void *b` since batch 115 (0x309590: 63% ->
  MATCH; 0x30AC80). `(int)(void *)&r->dir` also breaks the CSE but loads in another order.
- *A list walked from a checked table pointer reloads the element in the body*: `int *r = T[k];
  if (r == NULL) return ..; for (q = r; *q < 0x1E; q++) { .. *q .. }` - the walker in a1, a
  second `lw` in the body. Walking the checked pointer itself reuses the test's load; an index
  `q[j]` keeps the reload but swaps the registers (0x30A0A0, 0x309F50).
- *A time window on indexed rows*: `T *r = &D[i]; f32 t = r->t; f32 e = t + r->len; if (t < s->f4
  && s->f4 <= e)` loads t, len, then s->f4 and puts the `add.s` in the first `bc1f`'s delay slot;
  `r->t + r->len` inline loads s->f4 first. An index (`sll i, 6` per row) keeps the table set-up
  after the `n == 0` guard; pointer increments put it before (0x309420).
- *`G = &arr[0]; G->next = NULL;`* stores through the register just stored (`sw v1, G; sw zero,
  4(v1)`); `arr[0].next = NULL` folds to a gp-relative store (0x30A330).
- *A call result compared with a byte the callee could change*: `u8 c = call(); if (c == p[0])`
  loads p[0] after the call into a temporary; `call() == p[0]` loads it before, into a saved
  register (0x30A3F0).
- *A sum two calls in a loop take*: `u32 j = k + i;` gets its own s-register (computed in a delay
  slot); `k + i` written twice is recomputed per call (0x309B30).
- *Bit test with an `srl` index and the signed `% 8` sequence*: `int k; u8 m = bits[(u32)k >> 3];
  return (m & (1 << (k % 8))) != 0;` (`k >> 3` or a u8 k gives `sra`, a u32 k loses the signed `%`).
- Confirmed: the enum rule (batch 90 / 97) for a materialised 0 / 1 index with branches (`beqz;
  nop; b; li 1; li 0`): `T309Side k = (D_004E2F70[0] & 0x100000) ? T309_P2 : T309_P1;` (int / u8
  / inline spellings fold to `sltu`; 0x309C20). Batch 96's numbering: `int cnt = 0;` declared
  before `Obj70 *o` swaps their s-registers (0x30A3F0); two QVec locals swapped on the stack:
  swap their declarations (0x30AC80).
- Open (parked): operand order of a `bne` / `and` whose other spellings move a load (0x30A990,
  1 bad; 0x309C20 matched: an enum); 0x30AFA0 (3 bad): with the cell in one `int n` (if / else, the matched
  twin 0x303550's form) the block order is right but o / st / r take s1 / s0 / s2 instead of s2 /
  s1 / s0; with a separate k or the inline the registers are right and the `r != NULL` test
  moves above the cell (batch 115, 13 forms).

**tu_00236970 0x237EE0 / 0x237A90 (batch 115; docs/notes/batch115.md)** - both 0x440+, 3 and 7 runs.
- *A stack variable whose address a callee gets, reloaded at every use with no store or call in
  between* (`lw a2, 0xA0(sp)` again in the else arm where a plain `int k` is CSE'd): declare it
  `volatile` (`volatile int k[2]`, passed as `(int *)k`). 0x237A90: 90.9% -> 98.9%; the parked
  sibling 0x2374F0 with the same "one k reload" miss: 91.6% -> 96.1% at the first try (then
  96.9% with `n > 0xFF` and the operand order below).
- *A list walk whose `i = 0` sits after the `beqz e` guard, not in its delay slot*: `e = head; if
  (e != NULL) { i = 0; do { .. e = e->next; i++; } while (e != NULL); }` - every for / while form
  put `i = 0` into the delay slot (2 insns short; 0x237EE0).
- *`addu idx, base` for a byte array member*: `(e + (u8 *)cur)[0x18]`; `cur->f18[e]` and
  `e[cur->f18]` both give `addu base, idx` (0x237A90).
- *Two values in v0 / v1 swapped with the instruction order already exact*: read the value the
  original gives the higher register into a named `int` local first (`int fa = r->fA;`), then the
  chain the original keeps in v0 (`q.a = start[0] = cur->cell;`), then store the local
  (`q.f0 = fa;`) - batch 96's numbering again (0x237A90).
- *A byte store into a `u16` member hoisted as `&r->cell + 1` into a saved register* (frame
  +0x10): give the struct a `u8 c[2]` view of the member (anonymous union) and store `r->c[1]`
  (0x237EE0). A bit-field insert of a constant (`andi v1, zero, 1; and -2; or`) into a member
  declared `u8`: an anonymous union with a one-bit struct view (`r->f18b.b0 = 0`).
- Bounds whose compare lands in `at`: `n > 4` / `i > 0x80` (`>= 5` / `>= 0x81` give `sltiu v0`),
  as the 0x244210 note above.
- 0x238A50 (parked, 91.4%): `head = k = tail = 0;` moves an IV start below the loop guard but makes
  the guard `beq head, tail`; a named `TuBlk *cb = &blk[k][m];` gives that address the original's
  register.
- *Swapped pairs the numbering levers do not move* (batch 115, 0x2D0970 / 0x2391A0): a pointer
  local set once to a constant address (`PbFont *f = &D_00361E70;`) keeps its colour whatever its
  declaration place, a later web of it whose first web is also a constant address, or the other
  value's local (ScenePreBattle 0x2D0970, 34 versions); four v0 / v1 loads of one block keep theirs
  with later webs of reused variables (0x2391A0). When the value the original gives the lower
  register is a constant address or a parameter, look for a type / source question instead.

**tu_001D5740, the characters' battle helpers (batch 116 staging, promoted in batch 117;
docs/notes/batch116.md)** - 17 of 20; the promotion needed no code change (sha1 OK at the
first build).
- *One early return that is not a direct branch to the epilogue* (`sltiu at; beqz at, next; nop;
  b epilogue; ld ra` in the middle of the early returns): the **last operand of an `||` chain**,
  `if (!o->f11C || o->f181 || (u32)(o->f118 - 0x3D) < 3) return;` - the earlier operands branch
  straight to the epilogue, the last one skips the then-arm. A 3-case switch gives a `beq` chain, a
  separate `if` gives `bnez at, epilogue` (0x1D71F0 / 0x1D7060; ~10 runs before it was found).
- *A load in the delay slot of a return branch* (`bnez a2, epi; lbu a3, 0x7C(a0)`): write the load
  before the test, `lv = u->f7C; if (e->fB8 & 0x180) return; if (lv == 0) return;` (0x1D7A10).
- *A 0 / 1 return kept as branches* (`bnez v0, L; nop; b RET; daddu v0, zero; L: li v0, 1`): an
  enum local, `T57Bool r; if (!(rnd % 100 < k)) r = T57_FALSE; else r = T57_TRUE; return r;` -
  `if (hit) return 1; return 0;` gives `sltu v0, zero, v0` (0x1D76B0 / 0x1D7820).
- *Branch vs value compare*: `n > 30` gives `slti at` + branch, `n >= 0x1F` gives `slti v1` (batch
  112's `n > 2` / `n >= 3` again; 0x1D72F0).
- *A member pointer kept in an s-register across a call*: use it twice (`T57Life *l = &e->f80;
  l->f8 = l->f6; call(e); e->f78 = l->f8;`); used once, it is folded into `e + offset` (0x1D7FF0).
- *`beqz has, else; nop; b common; <first insn of common>`* (an empty-looking then-arm): the
  then-arm reloads the pointer, `if (has) { e = *slot; } else { ... }`; an empty arm or `if (!has)`
  gives a direct `bnez` (0x1D7BE0).
- *A float threshold computed before the rand*: `th = (... / 3.0f); if (rnd() % 100 < th)`; written
  in place, the rand update is scheduled first (0x1D7A10).
- *Reload after pointer stores*: a struct-typed global (`extern T57Flags D_004FC4AC;` with a
  `flag[2]` member) is read again after a store through a pointer, an incomplete `extern T *X[]` is
  not (0x1D5740's drops; ScenePreBattle's `PbFlag *D_004FC4AC[]` reads match in both forms).
- *A chained bit-field store* (`andi v0, zero, 1` shared by two stores): an inline with an `int v`
  parameter, `t57_unlock(o, 0) { o->b19C_3 = v; o->b19C_2 = v; }` (0x1D8280).
- *Inline arguments are evaluated right to left*: compute them into locals first to fix the order
  (0x1D7B50).
- Parked: 0x1D5740 (95.7%, `b->fB8 |= bit;` and the slot store scheduled in the other order),
  0x1D5B10 (83.3% with `(&D_00368D90[0][k])[kind * 2]`, the table address summed in another order).

**tu_002BBF00 0x2C04C0, the pre-battle message window (batch 117, parked 98.9%;
docs/notes/batch117.md, `nonmatching/tu_002BBF00/func_002C04C0.c`)**
- *A shape B matrix copy in the original's issue order*: give the other locals no initializer
  (`int ok; ... T2CMB m = D_0036CE50; ...; ok = 1;` as the first statement). With `int ok = 1;`
  declared first the copy's `lui` temps all come out in v0 and the parameter spills move up
  (95.5% -> 98.9%).
- *`addiu -1; sll 2; addu; lw 0x50` (the -1 not folded into the load offset)*: index with an
  unsigned `- 1u` (`r->f50[r->m - 1u]`); `- 1` and `(u32)(r->m - 1)` give `lw 0x4C`.
- *A pointer select whose join stays a `b; nop` block* (not threaded to the next test): the
  select as an inline returning the pointer (`if (u->flags & 0x20000) return u->f30; return
  u->f28;`); a macro / if-else assigning in place threads the jump.
- *`addiu a1, v0, 8` in the `bc1f` delay slot of `x > 0 || y > 0`, then `lwc1 4(a1)`*: a pointer
  local, `f32 *q = l->pt; if (q[0] > 0.0f || q[1] > 0.0f) f(&pos, q);`.
- *`b test; daddu s0, 0` loop entry with `addiu s0, 1; nop; slti v0; bnez; nop`*: only the goto
  form with an enum counter (`i = 0; goto t; b: ...; i++; t: if (i < 2) goto b;`); `for`, `while`,
  `continue` forms and an int counter give a guard instead.
- *Nops before an in-loop join move with the code above*: they are the 8-align pads of the label
  rule (start of §6), not a structure; fix the first real difference and they follow.
- *A goto loop in the middle arm of `if / else if / else` closed with `slti at; beqz join; nop;
  b body; <body's first load>`* (the original: `slti v0; bnez body; nop; b join; nop`): written in
  place it inverts in the full function (not in miniatures); the arm's loops in an inline do not
  invert, but then the remaining single-web counter elsewhere numbers one register higher. Open.

**tu_00300360 0x300360-0x302200, the rigid-body front (batch 118 staging, merged in batch 119;
docs/notes/batch118.md)** - 22 of 23 (quaternion / matrix helpers, the physics body T305Phys);
the merge needed no code change (195/195 in the harness, sha1 OK at the first build).
- *A straight-line quaternion -> matrix block is a short loop MWCC unrolls*: `for (i = 0; i < 3;
  i++) { t2[i] = 2.0f * (&q->x)[i] * (&q->x)[i]; t1[i] = 2.0f * q->w * (&q->x)[i]; t0[i] = 2.0f *
  (&q->x)[i] * (&q->x)[(i + 1) % 3]; }` (u32 i). Written straight-line the block matched but the
  next loop's integer registers were rotated by one (its counter got the first register); with
  the unrolled loop the counter is a later web (0x300590 / 0x3006E0). Over a local array whose
  address goes into VU0 asm the same loop stays a loop (0x301FC0).
- *Separate arrays instead of a 2-D array*: `f32 t2[4]; f32 t1[4]; f32 t0[4];` (declared in this
  order, t0 lowest) where the original reads `t2[j]` / `t1[j]` at 0x40 / 0x30(sp + j*4) and builds
  `&t0[k]` separately; `f32 t[3][4]` makes MWCC build `&t[0][j]` (`addiu tX, tY, 0x20`) first.
- *A loop invariant left to the compiler is numbered last*: `t1[i] = 2.0f * q[3] * q[i];` instead
  of a named `w2 = 2.0f * q[3];` before the loop - the hoisted value takes the lowest free FPR
  (0x301FC0, 9 -> 2 bad).
- *Reuse a variable for an intermediate* (batch 96's later web): `len = sq.x + sq.y + sq.z +
  sq.w; len = vu0Sqrt(len);` (0x3013E0), `s = vu0Sqrt(t); s = 0.5f / s;` (0x300980).
- *Check float literals by their bits*: `33.51032f` is 0x42060A91, the original's 0x42060A92 is
  `33.510323f` (32/3 * pi in f32; 0x301EA0).
- *vu0Micro20 as a statement macro*: through the `vu0.h` inline the two outputs (sin in vf1.x,
  cos in vf2.x) come back in each other's FPR; the unit's macro `T301_MICRO20(x, s, c)` (the same
  asm with `"=f"(s), "=f"(c) : "f"(x)`) matched 0x3008A0 and 0x301FC0.
- Declaration order still moves FPR pairs: `f32 im;` before `f32 one = 1.0f;` (0x300B80), `fn`
  before `idt` (0x300F80). The `||` chain of early returns (batch 116) again: `if (D_0039C4A4 != 0
  || !func_0024FA50()) return;` (0x3003E0).
- Parked: 0x301530 (92.0%, FPR numbering only: the parameter copy dt and the inline
  vu0InnerProduct result vn keep their FPRs whatever the declaration order).

**tu_001D5740 0x1D5B60, the step sounds and dust of a character (batch 119;
docs/notes/batch119.md)** - 0x1500 bytes, 60 frame tests; a template matched in 5 runs (94.6% at
the first).
- *A frame-window test* (`c.lt.s x, t; bc1t F; add.s s, t, dt; c.le.s s, x; bc1t F; b J; li 1; F:
  li 0; J: beqz`): an inline in if-return form, `if (x >= t && t + dt > x) return 1; return 0;`
  (`t <= x && x < t + dt` 75.8%, `if (x < t || t + dt <= x) return 0;` 80.4%). A chain of such
  tests reuses one `lwc1 t`; after a call or a join it is loaded again (no source form needed).
- *A `||` value whose operands are materialised* (`xori v1, a, 5; sltiu v1, 1; bnez v1, J; xori
  v1, a, 11; sltiu v1, 1; J: beqz v1`): `soft = a == 5; if (!soft) soft = a == 11; k = soft ? 4 :
  0;` (an enum local; an inline with `int r` the same way matches too). `(a == 5 || a == 11) !=
  0`, an inline returning the `||`, or the `||` stored into an enum all branch on each compare.
- *A pass-through callee's byte parameter*: func_00169350 hands a1 to func_0014FBE0, which masks
  it - declared `u8 k` (was `int`), the caller passes its `u8 n` as `daddu a1, s3` instead of
  reusing the `andi` copy of the `n < 0x16` test (which then also takes v1, not a1). Every unit
  and parked score unchanged.
- *An int-to-float conversion in its own variable*: `fc = c; if (cross(mv->f3C, dt, fc))` gives
  the loaded t the original's f0 (with `(f32)c` in place, in any argument order, t got f2). The
  argument order of the inline, or reading `m->f3C` inside it, changed nothing.
- *A byte loaded into an `int` local is used unmasked* (`sll v1, s5, 1; addu` for `kind * 3`); a
  `u8` local is masked again (`andi`) before the arithmetic. A byte converted to float wants an
  `int` local (`cvt.s.w`); a `u8` gets the unsigned conversion path.
- Declaration order fixed the s1 / s2 pair of id / fx (id declared first gets the higher one).

**Deferred values: why a parameter takes the lowest register (batch 120 study, applied in batch
121; docs/notes/batch120.md)**
- *Model*: MWCC removes values from the interference graph in number order (batch 96's
  numbering), but only a value whose degree (the values it overlaps that are not yet removed)
  is under a limit; the others wait for a later pass. Colouring runs in reverse removal order,
  lowest free register first. So a value removed in a later pass is coloured before all values
  removed earlier: it gets the LOWEST register of its group, whatever its number. For values
  that live across a call the limit is about 6 overlapping values (a parameter used after a loop
  with x, y, z: `*n = y + z` keeps n in s3, `*n = x + y + z` moves it to s0).
- *Parameters* are reached first, with their full degree: a parameter that lives through a busy
  function is deferred and takes s0 / s1 (0x1DD0D0, 0x301530's dt, batch 96's "open" f2 / f8 / k3).
  Its type, K&R, `register`, `const`, copies and extra parameters change nothing.
- *A local escapes deferral* when the low-degree values it overlaps (loop counter, short locals)
  are numbered before it: declare it after them (copied locals) or define it after them (the
  others). tu_001DB650 0x1DD0D0: `u32 i; TdbUnit *t; ... int n = 0; int sum = 0;` - i before
  n / sum gives the original's n s3 / sum s2 / g s1 / l s0 (29 bad -> MATCH; all 60 orders with
  i before n / sum match, none of the others).
- *Recipe*: the original gives a parameter (or another early value) the lowest register of a
  group of s-registers and ours gives it the highest -> declare the group's locals after the
  loop counters / short locals. The reverse (ours gives the parameter the lowest) -> declare
  the locals before them, so that they are deferred with it.
- *Large groups*: when every value of a group is over the limit (8+ values across calls in the
  miniatures), the least-used one is taken first and gets the HIGHEST register (a loop bound
  parameter: s7 / fp). Declaration order does not reach those.

**tu_002488C0, a character's attack-element effects (batch 122 staging, promoted in batch 121;
docs/notes/batch122.md)** - 20 functions, all matched in the harness.
- *Spill homes and spill slots are laid out top-down in DECLARATION order* - the 4-byte homes of
  singly defined locals and the 16-byte allocator slots of multiply defined locals alike; memory
  locals (a QVec whose address is taken) take the top of the frame first. Declaration order also
  decides which locals get the s-registers and which are spilled. When the instructions match
  but the sp offsets of the spills differ, permute the declarations of the spilled locals
  (`//%%perm` over the declaration lines, 24-120 variants): it fixed 0x249090, 0x2493A0 and
  0x2496C0. A lever for parked functions whose only diff is spill offsets.
- *Flag words set in both arms*: `if (func_0016B230(c)) { flA = 0x200; flB = 0x200; flC = 0x200; }
  else { flA = 0; flB = 0; flC = 0; }` gives the original's copies and stores inside each arm; a
  chained ternary (`flA = flB = flC = x ? 0x200 : 0`) gives the copies after the join. One
  variable: `if (x) fl[i] = 0x200; else fl[i] = 0;` (0x248C30); 0x248900's single fl matched
  with the plain ternary.
- *A sparse switch's compare chain comes out in REVERSE source order of the case labels* (the
  case bodies in source order): the original compares 0xF, 0x11, 6, 5, so the source is
  `case 5: case 6: case 0x11: ... case 0xF:`. Read the labels off the compare chain backwards.
- *Materialised `&&`*: `t = a == NULL && b == NULL; if (!t) h = 0;` gives `xor; sltiu 1` (a
  value); `if (!(a == NULL && b == NULL))` branches.
- *Result variable*: `int ret = 0; if (...) { ...; ret = 1; } else if (...) { ...; ret = 1; }
  return ret;` gives `li v0, 0` at the top; early `return 1`s put the 0 in the epilogue.
- *Address forms*: `(T24Fx **)((u8 *)r->f1C + slot * 4)` gives the original's `sll; addu v1, v1,
  a1` operand order (five other forms, `&r->f1C[slot]` among them, gave `addu v1, a1, v1`). With
  a u32 counter, the table read `D_0036C340[(int)i]` is not strength-reduced into a walking
  pointer; `u32 n, i;` with n first gives i the lower register.
- *Statement position*: `ok = 1;` as the first statement of case 2 lets `two` be stored from
  ok's register (without it, the two merged into one 16-byte slot); in 0x2493A0 `kA = 0x14;`
  last and `id0 = ...` after `idB = ...` moved the scheduling of stack stores.
- *Pass-through u8 parameter* (as in batch 119): func_00223040's k and func_0025CBC0's two
  arguments are `u8` in the prototype; the caller passes its raw u8 parameter without an `andi`.

**tu_002BBF00's small functions, the pre-battle windows (batch 121; docs/notes/batch121.md)** -
13 functions (0x30-0x3A0) directly in the unit, 7 at the first compile, all in 15 runs.
- *A clamp that feeds a u8 argument*: `u8 m = MIN((n >> 1) + 1, 2); ... func(tbl, m, a, 0);` gives
  the original's `sltiu at; beqz at, L; ...; b J; ...; L: li v0, 2; J: ... andi a1` (the andi in
  the delay slot after the join); a `u32` / `int` m (MIN, ternary, if / else) gives `bnez; nop;
  li` and the andi at the call (0x2C1A70, 0x2C1FA0).
- *A u8 parameter is masked where it meets an int, not at entry*: func_002C1E50's `u8 alpha` (t3)
  is copied to s0 unmasked, passed as it is to func_0031DC50 (`u8 alpha`) and with `andi` to
  func_0030DBC0 (`int alpha`); an `int alpha` parameter put an andi at both calls. 0x2C1AE0's u8
  parameter does get `andi s0, t2` at entry: there the masked copy serves three int-typed uses.
- *A flag kept as a materialised `||`*: `v = !f(...); v = v != 0; if (!v) v = D_005C4D40[0] != 0;
  D_005C4D40[0] = v;` gives `sltu; xori; sltu v1; bnez v1; nop; lw; sltu v1; J: sw v1` (three
  times in 0x2C1FA0); `D = !f(...) || D;` (or `== 0 ||`) branches and is 3 instructions short.
- *A counter's load before an unrelated store*: `D_005C4D30[0]++; D_005C4D40[0] = 1;` loads the
  counter first and puts the flag store between its load and store (the original); the other
  statement order loads the counter after the flag store.
- *Two loads in the original's order*: `v = uv.e[j].v; u = uv.e[j].u;` (the original reads v
  first although the packet uses u first; 29 bad -> MATCH in 0x2BD6C0). A record pointer or the
  members inside the macros were worse.
- *A byte loaded early, masked late*: the original `lbu a0, 0x1551(a0)` in a delay slot before
  the second clamp and `andi s0, a0, 0xFF` after it = an `int c = T->r[ch].f1;` between the two
  clamps and `kind = c;` (u8) after them; a direct u8 assignment loads into s0 after the clamps.
- *Declaration order of the s-register locals* (batch 96): 0x2C0190's original p s5, t s4, a s3,
  b s2, ch s1, kind s0 = `int t; u8 a; u8 b; int ch; u8 kind;` with `ch` assigned by a statement
  (it is used first but declared fourth); the loop's pointer IV and counter then followed by
  themselves (`for (i = 0; i < 4; i++, pos++)` with `pos = D_0036CBC0[t];` before the loop).
- *Cast view, record pointer, base form* (batch 79): the game state as `((GameState
  *)&D_004DEAB0)` keeps 0x4340 / 0x28 / 0xED in the displacement (the direct member folds them into
  `%lo`); the snapshot D_004E235C through `TbChara *s = &D_004E235C.c[p];` declared first (its
  address is computed first; `D_004E235C.c[p].fC5[k]` reassociates k into the base); a count
  byte `((u8 *)&TB_GS->chara[ch].f04)[0xC1 + k]` (= GameChara + 4 + 0xC1 + k: `addiu a3, a1,
  0xC1` and `lbu 4`); a D_00378680 chara row `((TbChTbl *)D_00378680)->r[ch].f1` (`lbu 0x1551`).
- *Template copies*: `TbI10 sel = *(TbI10 *)D_0036CD40;` (`struct { int v[10]; }`: ten
  `lwc1/swc1`) and `TbUV7 uv = *(TbUV7 *)D_0036CD70;` (`struct { struct { int u, v; } e[7]; }`:
  MWCC's 7-pass `lw/sw` pair loop), declared in that order (sel at the higher address).
- *A colour word stored twice*: the sprite part stores `p[4] = RGBAQ(.., alpha & 0xFF, ..)` and the
  caller overwrites it after the corners; the first value is one CSE'd s-register for both
  sprites of 0x2BF6C0, the last `(u8)alpha` (zero-extended, no `dsll32 / dsra32`) is recomputed.

**tu_001F6F20, the battle-map unit library (batch 124 staging, merged in batch 123;
docs/notes/batch124.md)** - 39 functions; the merge needed no code change except the three id
tables (§5 "INCLUDE_RODATA for a table the C reads").
- *A float read twice, once in a test and once in a conversion* (0x1F7C30: `lwc1 x` reloaded
  after `c.eq.s`, both loads before the two conversions): `T1F6Bool go = u->f38.x != 0.0f; if
  (go) { T1F6XZ *p = &u->f38; c.x = (s32)p->x / 1000; ... }`. The local pointer to the member
  breaks the CSE with the test's load; `q = p` (a copy of a parameter), `&p[0]`, `&p->x` locals,
  an inline taking the pointer, a by-value struct inline (ld / sd) do not.
- *A 16-byte copy as `lq $a2 / sq $a2` before a call* is vu0CopyVector (vu0.h), not a struct copy
  or a by-value argument (0x1F6F20). One reassigned entry pointer (`e = T1F6_E(a->f14);
  vu0CopyVector(&pa, &e->f14->f90); e = T1F6_E(b->f14); ...`) keeps `ori at, 0xFD60; addu; lw
  0x14` unfolded; the member written directly folds 0xFD60 + 0x14 into `lw -0x28C`.
- *Five `lwc1 / swc1` pairs from consecutive .data labels into a local array* (0x1F89F0,
  D_00369110..D_00369120): `typedef struct { f32 a, b, c, d, e; } T1F6D5; T1F6D5 d = *(T1F6D5
  *)D_00369110;` with `extern f32 D_00369110[];`, read as `((f32 *)&d)[i >> 1]`. Five separate
  externs give the same instructions in another schedule (98.4%).
- *VU0 locals' stack order*: the first declared local gets the highest stack address (0x1F89F0:
  declared c1, c2, xz, p, a, dir, b, side, d for d 0x60 ... c1 0xDC).
- *`(i & 1) == 0 ? 500.0f : 1000.0f`* gives `bnez` with 500 on the fall-through; `(i & 1) ? 1000 :
  500`, `!(i & 1) ? 500 : 1000` and `i % 2 ? ...` give `beqz` (0x1F89F0).
- *An enum-typed 0 / 1 index keeps the branches* (rule (A), again on 0x1F9410): `T1F6Bool k; if
  (e->fB8 & 0x20) k = T1F6_FALSE; else k = T1F6_TRUE;` - an int k is if-converted to `sltu; xori`.
  `slt v0; beqz v0` after a MIN: the compare stored in an enum local first (`T1F6Bool low = o->f2
  < MIN(o->f0 / 4, 50); if (low && ...)`).
- *A u8 field read before a select and used as an index without a mask* (0x1F96F0): `int b =
  e->f7B;` declared after `T1F6Bool has = e->f0C != NULL;`; a `u8 b` adds `andi 0xFF`.
- *A loop-invariant `c + 1` in an s-register* (0x1F9970: `addiu s0, s4, 1` before the loop): `u8
  *cz = c + 1;` after the other locals, `*cz` in the loop; `c[1]` folds into `lbu 1(s3)`.
- *Two `if (x) return v;` delay-slot forms around a single epilogue* (0x1F7D70): a result variable
  `int r = 0x17;` returned once at the end, the `flags & 8` block and the switch in if / else (not
  early returns); the two table loops share function-level `u32 v, i` (block locals swap the
  pointer / counter registers of the second loop).
- *A two-value select through a switch* (0x1F6F20: `beq 4; beq 3; b; andi s6, v0, 0xFFFF; daddiu
  s6, 1`): `switch (a->f7B) { case 3: case 4: lim = 1; break; default: lim = 3; }` with `u16 lim`;
  `== 4 || == 3` is range-folded to `addiu -3; sltiu 2`.
- *The stage word with the != 2 path first* (0x1F8580, `beq 2; lw D_004E2DDC` fall-through): `if
  (D_004E2DC0[0] != 2) return D_004E2DDC[0]; return D_004E2DDC[D_004E2FA8[0] % 5];` in an inline
  (types.h stg_cur's order gives `bne`).

**tu_001F6F20's last three and tu_001DDC50 (batch 123; docs/notes/batch123.md)**
- *A by-value struct temp above an array, another below it* (0x1F7160: `sd` of f38 to 0x60 above
  `f32 r[3]` at 0x50, the other path's copy at 0x48): the first is a declared block local `{
  T1F6XZ p = a->f38; ca.x = (s32)p.x / 5000; ... }`, the second the temp of a by-value inline
  (`t1f6_c5000v(&ca, *sel)`). Inline temps go below every declared local; with the inline on both
  paths all instructions were right and only the frame (0x70 for 0x80) and the slots differed.
- *A u8 kind tested, then a u16 limit rewritten from it in the same s-register* (0x1F75A0: `andi
  s0, s1, 0xFF` once, `bne s0, 3`, then `daddiu s0, 4` / `andi s0, a0, 0xFFFF` / `daddiu s0, 8`):
  `u8 kind = a->f7B; u16 n; ... n = kind; if (n == 3 || n == 4) {...} ... if (n == 3) n = 4;
  else if (n == 4) n = flags ? 3 : 1; else n = 8;`. Tests on kind itself put kind in s0 and n in
  s3; a switch for the chain gives a jump table (41%).
- *A callee's u8 parameter decides an `andi 0xFF` at the call*: func_001F90B0 was `int (int x)`
  with `switch ((u8)x)`; as `int (u8 x)` with `switch (x)` its own code is the same and callers
  pass a u8 local without the mask (0x1F75A0).
- *A materialised `!= 0` inside an && test* (0x1F75A0: `lw 8(a0); sltu v0, zero, v0; beqz`): an
  inline returning the enum (`static inline T1F6Bool t1f6_e08(T1F6E *e) { return e->f08 != 0; }`);
  an int return, `e->f08 != 0` in the && and `int z = !(e->f08 == 0)` branch on the word.
- *Two paths ending in one shared `li v0, 1`* (0x1F75A0): `if (a) { ... if (d > lim && dist > rr *
  rr) return 0; } else { if (x > y) return 0; } return 1;` - a `return 1` in each arm compiles two.
- *Ten .rodata tables picked by a switch, copied byte by byte* (0x1F8220): `extern const u8
  D_X[];` per table (INCLUDE_RODATA, §5), `a = (const T1F6Pair *)D_X;` in each case; the copy of
  an 8-byte row as eight `p[i] = q[i]` through `u8 *p = (u8 *)&out[k]; const u8 *q = (const u8
  *)&b[i];` (a struct copy or four 2-byte copies use lh / sh); `n = 2;` before a / b in the last
  two cases (the original's order); locals i, k, a, b declared in that order for the s-registers.
- *`<= 5` and `< 6` pick different compare registers* (0x1F8220): `x <= 5` gives `slti at, v0,
  6`, `x < 6` gives `slti v0, v0, 6`; the original has the first form in the first test and the
  second form in the second.
- *A store that must not let MWCC keep a global block's words* (0x1DE780: the mode words loaded
  after `f38 |= 8`): the store through a cast view of the other global (`TDC_FX->f38 |= 8` with
  `#define TDC_FX ((TdcFx *)D_00581C80)`); with a plain `extern u32 D_00581CB8[]` the loads were
  hoisted above the store (44%).
- *`sw 0x4C(v1)` into an array of records, not 0x4C folded into %lo* (0x1DDD50): the element
  through a cast view `((TdcSide *)D_00581DA0)[k].f4C = v;`; the direct member folds, a pointer
  local moves the address computation.
- *Two field clears of one record through one address* (0x1DDC50): `TdcEv *e = &D_00582340[k];
  e->f20 = 0; e->f64 = 0;`; two `D_00582340[k].fXX = 0` compute the address twice.
- *A pad byte's address kept in s0 across calls* (0x1DE0A0): `u8 *b1 = &D_0043FBEC.f18;` as the
  first local and an inline taking it (`tdc_pad1_trig(b1)`).
- *`c.lt.s 30, x; bc1f`* is `30.0f < x` (0x1DE640); `x > 30.0f` gives `c.le.s; bc1t`.

**tu_0020ABD0 group A, the battle entries' per-mode updates (batch 126 staging, merged in batch
125; docs/notes/batch126.md)** - 40 functions; the merge needed no code change (promote.py after
turning src back into its 57-line skeleton: it refuses a src with `//@` tags).
- *A struct member loaded before an inline LCG* (0x20C1A0: `lbu t0, 0x7B` first, a signed `div`):
  write the LCG out with the member in a u8 local declared first - `u8 b = e->f7B; u32 x =
  SPR(u32, 0x15C) * 0x41C64E6D + 0x3039; SPR(u32, 0x15C) = x; e->f78 = (int)((x >> 16 & 0xFFFF) %
  20 * 5 + 80) / (b + 1);`. With the inline `t20a_rand()` the member is loaded after the `divu`
  and the division is unsigned. The same trick for a **global** (0x20B750, D_004E18C5) does not
  move it: the load is sunk to its use (parked 78.3%).
- *A struct copy into a stack local whose address is passed* (0x20EE40: `addiu a1, sp, k` at the
  call, not before the copy): copy through a u64 scalar - `u64 p; p = *(u64 *)src; f(e, (T20AXZ
  *)&p);`, and compare as `u64 cur = *(u64 *)&e->f18; if (cur != *(u64 *)&old)`; a local that
  must stay in memory (read back with `ld`) keeps the struct type.
- *Registers of vu0 inline operands* (0x20B260, 0x20F9B0): when the two source pointers come out
  in swapped registers, give them pointer locals in a block and permute their declarations - `{
  QVec *pb = &c->f90; QVec *pa = &tc->f90; QVec *pd = &d; vu0SubVector(pd, pa, pb); }` (the
  second operand declared first).
- *A square computed at run time* (0x20F9B0: `lui; mtc1; mul.s f0, f0, f0` after a two-way
  choice): `if (c) lim = 800.0f; else lim = 400.0f; lim *= lim;` (the mul is tail-duplicated into
  the first arm's delay slot); an inline `x * x` folds to the constant.
- *`beq 4` then `beq 3` on the same byte* (0x20DC40): `switch (u->f7B) { case 4: case 3: ... }`;
  the `||` form is range-folded (`addiu -3; sltiu 2`).
- *Materialised compares* (0x20C350, 0x20DFD0: `slt v0; bnez` where the plain test gives `slt
  at`): `if (!((T20ABool)(p->fC > 0)))` with the unit's enum; with a MIN operand
  `!((T20ABool)(l->f2 < MIN(l->f0 / 4, 50)))` evaluates the MIN first (lh duplicated in both arms).
- *Float conversions in source order* (0x20DEB0): `f32 cur, max` assigned inside the `if (k ==
  0x10)` arm (`cur = e->f80.f2; max = e->f80.f0;`); the tail `if (v > 0) return v; return 0;`
  gives `blez; nop; b; nop; v = 0`.
- *One shared `return 0` that every early exit branches to* (0x210120): nested ifs (`if (!(a)) {
  if (!(b)) { if (c) { ...; return 1; } } } return 0;`).
- *Pointer before counter in a for init* (0x20F140: `lui; addiu` before `li 4`): `for (p =
  &D_004F5940[4], i = 4; i < 143; i++, p++)`.
- *Declaration-order permutations first for a register-only miss*: one `//%%perm` run of a
  gen_variants template fixed five functions of this group (0x20D600, 0x20DC40, 0x20F140,
  0x20B260; 0x20F690 75.5% -> 94.2%).

**tu_0020ABD0 group B and tu_0023C8C0's small functions (batch 125; docs/notes/batch125.md)**
- *A bool byte stored through a member pointer the original keeps* (`addiu v1, s1, 0x98` before
  the constant's `lwc1`, then `sb v0, 0x11(v1)` after a `bc1f`; ours folded it to `0xA9(s1)`;
  0x20CFF0): a block-local pointer and a **conditional expression**, `{ T20A98 *p = &e->f98;
  p->f11 = d > SPR(f32, 0x170) ? 1 : 0; }`. The plain compare, `!(d <= x)`, an if / else with two
  stores, a `const` pointer, an identity inline (`vp`), a cast `(T20A98 *)((u8 *)e + 0x98)` and
  an inline setter taking the pointer all fold it.
- *The `.data` offset template read back as int pairs* (0x20FBB0): copy it whole as a struct of
  ten floats through a cast (`o = *(T20AOff10 *)D_00369160;`, element `lwc1 / swc1`; as
  0x1F89F0) and index it as `((T20AOff *)&o)[k]` through a block-local pointer.
- *Stack slots follow the declaration order in reverse among same-class locals*: `QVec v;` before
  the 40-byte template put the template at the lower slot; the four 2-byte cells declared `a, b, d,
  c` gave `c` the lowest slot (0x20FBB0, from 52% to 86% in one run).
- *u8 to float*: a bare `u8` member converts as unsigned (`bltz` + the `srl / andi / or` path);
  `(int)c.x * 1000.0f + 500.0f` gives the plain `cvt.s.w` (and the `adda.s / madd.s` pair).
- *Float-to-int casts written out at every use* (`a.x = (int)xz.x / 5000; ... d.x = (int)xz.x /
  1000;`): MWCC shares the `trunc.w.s`; `int x = xz.x;` locals gave the same code with other
  temporaries (0x20FBB0).
- *`n <= 6` instead of `n < 7`* for `slti at` (the `lv > 1` rule of batch 123 from the other
  side; 0x20FBB0).
- *A second random bit after a `t20a_rand() % 100`*: `t20a_rand() & 1` keeps the first call's
  0xFFFF in a register (`and v0, v1`); a helper without the mask (`t20a_rand16()`, `return x >>
  16;`) gives `srl; andi 1` (0x20B440).
- *`ptr == NULL ? 0xFFFF : ptr->id`* when the 0xFFFF arm falls through (`bnez v0` to the `lhu`);
  `ptr ? ptr->id : 0xFFFF` gives `beqz` (0x20B440, the previous action's id).
- *An if / else whose else-arm is laid out after the function's other code*: the condition as
  written in the original is the fall-through arm; `>= 0.0f` (fall through to the then-arm)
  gives `c.lt.s; bc1t else` (0x20B440).
- *`u32 st = e->f7D;`* for a state byte kept in an s-register and compared unsigned (`sltiu`; a
  `u8` local adds `andi 0xFF` and uses `slti`); a life block field compared and decremented
  through `T20ALife *l = &e->f80;` with the decremented member read first (`l->f4 > l->f2`;
  0x20D2C0).
- *Two definitions of one value to pin the evaluation order* (0x20B8A0): `u32 k = ...; u32 n =
  ...;` defined in the order of the original's loads, not as one expression.
- *An inline helper changes the register webs* (0x20BF40): the random `5 - r / 20` block as
  `t20a_rnd5(r)` matched where the same code written in place did not.
- *A block pointer stored to a global array of two pointers* (tu_0023C8C0 0x23C8C0): `T23Ptrs
  *const p = &D_0059AA44[0]; p->hist = ...; p->ents = ...;` (one `lui / addiu`, two `sw`).
- *The camera-focus store after a call* (0x23F180 / 0x23F220): `SpbObj *const o = &D_005F3C70;
  SpbCam *const s = &D_005F3BB0;` at the top, the stores through them after the call.
- *A pad branch with an empty arm* (0x23E660 / 0x23EF90): `if (p == 0) { trig = pad_trig(); rep
  = pad_rep(); } else if (p == 1) { trig = pad1_trig(); }` - the unused `rep` read is in the
  original.
- *A two-case switch on a byte laid out case 1 first* (0x23F220): write the cases in that order
  (`case 1: ... break; case 0: ...`); an index local `int i = e->m - 1;` keeps the `-1` as its
  own instruction before the indexed load.

**tu_00161620, the battle camera (batch 127; docs/notes/batch127.md)**
- *A constant through a local keeps its `neg.s`* (0x162C90): the inline `t161_decay(&r->f14, s)`
  tests `-s > *p`; with a literal argument MWCC folds `-5.0f` to `lui 0xC0A0`, with `s = 5.0f;
  t161_decay(&r->f14, s);` the original's `neg.s` stays.
- *Swapped vu0 operand registers* (0x1645D0): one function-level `QVec *v;` assigned right
  before each helper call (`v = &r->shake.v20; vu0SubVector(&r->cam->eye, &r->cam->eye, v);`)
  gave the original's register order where the plain `&r->shake.v20` argument did not.
- *A wrapped angle in a new block variable* (0x1631E0): the second `-pi .. pi` wrap of a call's
  result minus a kept value matched only as `{ f32 a = t - yaw; if (a > PI) a -= 2PI; else if (a
  < -PI) a += 2PI; vu0Micro70(m, (void *)0x70000000, a); }` - reusing `t` gave another FPR order
  (88.6%). The declaration order of the function's other floats did not matter.
- *Loads of three record members in source order* (0x163D30): `T161Cam *cam = r->cam; Chara *c =
  r->c; Chara *o = r->f2C;` at the top gave the original's `lw` order and registers; the same
  members read inside the expressions, or other declaration orders, did not.
- *Clamp against `h - 50` with one call result* (0x163D30): `h = func_002DBDE0(&eye, 1); if
  (eye.y > h - 50.0f) eye.y = h - 50.0f;` (the subtraction is shared); `h = ... - 50.0f; if
  (eye.y > h)` gave the constant and `eye.y` swapped FPRs.
- *`abs.s` in the branch's delay slot* (0x1631E0): the volatile `abs.s` helper stays first in its
  block, so the delay-slot filler copies it into both arms; the non-volatile one was scheduled
  after the next constant's `lui`.
- *An unsigned count to float* (0x164090): `(f32)(r->f28->keys->n - 1) < r->f30` with `u32 n`
  gives the `bltz` / `srl` / `or` / `add.s` conversion; the compare is `c.lt.s lim, t; bc1f`.
- *Stack order and the ray struct* (all): the first-declared local gets the highest address, so
  the original's stack offsets give the declaration order directly. func_001FB4C0's ray record
  (`T161Ray`, 0x40) has the hit point at +0x20 and the hit normal at +0x30 (0x1629D0 builds its
  outer products from the normal).
- *Early return on either of two pointers* (0x164400): `if (r->f20 == NULL || r->f24 == NULL)
  return;` gives `bnez; nop; b epilogue+4; ld ra` for the second test. *A preset store, then a
  clamp* (0x163BB0): `eye.y = pos.y - 200.0f; if (h - 50.0f < eye.y) eye.y = h - 50.0f;`.
- *A float constant*: write enough digits for the exact bits (`0.17453293f` = 0x3E32B8C3;
  `0.17453292f` rounds to 0x3E32B8C2).
- *A typed definition against a `void *` header prototype* (0x161FA0): `void *` parameters with
  typed local copies gave another s-register order (78.7-85.3%); the typed parameters match.
  Declare the record types as incomplete struct typedefs in the header and cast at the other
  units' calls (as with MmCam).

**tu_001E2F60 group A, the event scenes' command handlers (batch 130 staging, merged in batch
129; docs/notes/batch130.md)** - 41 functions; the merge needed no code change (the unit was
widened to 0x1EA370 first - the rows alone, sha1 OK - then promote.py on the skeleton).
- *`daddiu` for a call argument through store-to-load forwarding* (0x1E37F0): `o->f1C = 0x1C;
  o->f10 = func_00217780(o->f1C << 4);` gives `daddiu a0, zero, 0x1C0`; a literal 0x1C0, `0x1C *
  sizeof(QVec)`, casts, u8 / u16 / u64 locals and inline parameters all give `addiu`. When one
  constant argument is `daddiu`, look for a field written just before.
- *`int i = id;` for a u16 parameter used everywhere* (0x1E39D0): the original masks the
  parameter once into an s-register; the u16 parameter used directly keeps the raw value in s0
  and re-masks it at each use.
- *A result variable with if / else-if arms* (0x1E42A0: each arm `b end` with an `addiu` constant
  in the delay slot, the masked id as the default in v0): `int r = id; if (id == 1000) { if (D ==
  0) r = 0x41; else r = 0x42; } else if ... return r;` with an `int` return. Direct returns give a
  ternary shape; `u16` assignments give `daddiu`.
- *Record pointer local for the index-first order* (0x1E4310: `sll / addu / sll` of k * 0x2C
  before `lw D_004C7850`): `UBaseRec *r = &D_004C7850[0][k]; return r->f06;` (the direct
  `D_004C7850[0][k].f06` loads the table first).
- *No `andi 0xFF` on a u8 function's result* (0x1E8540): the original passes v0 unmasked to a u8
  parameter - declare the callee `int` in this file (HorseModel.c's `u8 func_002F3990`) and read
  it into an int local before the call.
- *A constant loop unrolled with record 0 through `%lo` and records 1 / 2 through base
  registers* (0x1E3230): the element pointer as a block local, `for (i = 0; i < 3; i++) { E2Link
  *p = &D_00582630[i]; p->f8 = 0; ... }`. `D_00582630[i].f8` folds every record into `%lo`; `p[i]`
  with an outer pointer and the pointer-increment loop stay rolled.
- *`(t = r->f00, t[k] != NULL)`* in a "model k exists" test (0x1E6F00): f00 loaded into the lower
  register (`addu v1, a0, v1`); `r->f00[k]`, `NULL != ...` and an int k give the swapped pair.
- *Statement order inside a loop with a local vector* (0x1E86F0): the stores of v's init before
  the f00 load (`v.x = ... v.w = 1.0f;` first, then `id = ...; m = ...;`), with function-level
  locals in the order `QVec v; E2Gnd g; E2Mi *m; u16 id; int i;`.
- *A static C callee above the caller is a prerequisite* (0x1E6A60 / 0x1E6640): the caller
  keeps v0 across the call only when the callee's C body is above it - when the callee must be
  parked, park the caller too (batch 80's rule, seen again).
- Range test `(u32)(id - 0x3D) < 3` (`addiu; sltiu 3`) - the "Unsigned range tests literally"
  rule below.

**tu_002BBF00's large functions, the pre-battle pages (batch 129; docs/notes/batch129.md)** -
0x2BCC40 (0x4B0), 0x2BDFE0 (0x480), 0x2C1570 (0x500), 0x2BDA50 (0x590), all MATCH in 2-4 runs
each; three are near copies of ScenePreBattle.c functions (PB_SLIDE, 0x2D9870, 0x2D13E0) - look
for the sibling in the neighbouring C unit first.
- *A `.rodata` table is `const`* (0x2C1570): with `extern const TbRect D_0038E440[2];` (and a
  `const TbRect *q`) MWCC loads the rectangle's fields before the packet stores and does not
  re-read them after a store (the original: u / v / h read before the RGBAQ store, u / v not
  re-read for the second corner; only the next basic block, after a divide check, reads h / w
  again). The non-const extern re-read every field after each packet store (76% -> 96%). A table
  indexed by a value loaded from writable memory (0x2BCC40's `D_0038E3A0[q->k]`) is re-read
  either way, so const or not matches there.
- *A second packet pointer variable* (0x2BCC40): `u64 *g = func_001051D0();` for the ALPHA packet
  before the loop and `u64 *p` for the sprites in the loop - with one `p` reused, the loop's p
  took s2 and the `i * 2` IV s3 (swapped; the reuse is a later web, the brief's numbering rule).
- *A difference kept in the first operand's register* (0x2BDFE0: `lh a1, r[0]; subu a1, a1, a2`
  with w / 2 in a2): `w = func_001471D0(buf, NULL, NULL) / 2; x = r[0]; x = x - w;` - the
  two-definition local of batch 79; `r[0] - w` as the argument put the result in w's register.
  The halving right after the call (`/ 2` on the call) put the `sra` where the original has it.
- *A materialised `||` flag whose operand is also an argument* (0x2C1570): `d = !f(...);
  D_005C4D40[0] = d || D_005C4D40[0]; g(..., d);` gives `sltu; xori a0; sltu v1, zero, a0; bnez
  v1` with d in a0; the `v = d != 0; if (!v) v = ...` form swapped the two registers. Without the
  extra use (0x2BDFE0, 0x2BDA50) `D = !f(...) || D;` gives `sltu; xori v1; bnez v1`.
- *A u8 parameter passed on through the stack* (0x2C1570): an asm callee's parameter that our
  prototype had as `int` made MWCC load that byte first and keep it in a register (`lbu` of the
  third saved byte before the others); `u8` in the prototype gives the original's `lbu; sd` per
  argument in order (the callee ignores it - any width is free there).
- *Locals read before the first packet store, in the original's load order* (0x2BDA50, as
  ScenePreBattle 0x2D13E0): `int y = r[1]; int v = T[c].y; int x = r[0]; int u = T[c].x;` - one
  `//%%perm` run over the four definitions found the order (0132 and 0312 match).
- *The game mode read twice* (0x2BDFE0): `st = stg_cur(); if (D_004DEAB0.f4310 == 2) st = 0x54;
  else if (D_004DEAB0.f4310 == 3) st = 0x55;` (DistantView's two-symbol rule) and the stage record
  through a block-local `Info64 *ri = &D_004C7844[0][st];` (the direct `D_004C7844[0][st].f04`
  computed the index in other registers).

**tu_00258A10 group 2, a character's aura effects (batch 132 staging, merged in batch 131;
docs/notes/batch132.md)** - 43 functions, the unit complete (88 / 88); the merge was a plain copy
plus the `.rodata` range of its five jump tables (sha1 OK at the first build).
- *A small nested switch compiled as a compare chain*: tests in reverse source order, bodies in
  source order, the default in the fall-through (0x25B760: `case 2: ...; case 1: ...; default:`
  gives the original's "test 1, test 2; default, body 2, body 1").
- *A sparse switch that the original compiles as a table from 0: list the empty cases*
  (0x25BDC0: 6 bodies over 12 of 0..23 came out as a compare chain until `case 0: case 2: ...
  break;` was added; a lone `case 0:` was not enough).
- *Case bodies of a jump-table switch are laid out in source order* - read the source order off
  the case labels' addresses (the table itself is in value order).
- *`(f32)(int)v` for a u8 parameter* (`andi; mtc1; cvt.s.w`), as for u8 members.
- *`k == 0 || k == 1` on a u8 gives `sltiu 2`; `k < 2` gives `slti 2`* (`(u32)k < 2` matches too).
- *A materialised `||` (`sltu; bnez; ...; sltu`, then one test) = an inline returning `a || b`*
  (0x25B410); a u16 view of an s16 member gives the `lhu`.
- *A field reloaded in every arm with nothing stored in between: read it through `volatile` in the
  test* (0x25C1A0: `if (*(volatile int *)&st->type != 0x18)`), the arms read it plainly.
- *`D[c->f14E] |= 1 << k` with index a2 / base a1 / mask a0* (0x25C020): only the volatile head
  read pinned it - `u8 j = *(volatile u8 *)&c->f14E; u32 *p = D; p += j; *p |= 1 << k;` (about
  30 plain spellings stayed at 90-95%).
- *Declaration order sets the s registers of loop pointers* (0x25C1A0; the batch 96 rule).
- *Two values read before a call: their assignment order decides their s registers* (0x25C780).
- *A pointer local to a member, assigned before an SPR store, keeps the member address in its own
  register* (0x25B560: `p = &st->f70; SPR(0xD60) = 0; ...`; written out it folds to `0x74(s0)`).
- *The double clear* (`t258_clr(c, st->type); T258_END(c, st);`): MWCC keeps the mask when `st`
  points into the global array, reloads the type when `st` is a parameter - same source, both match.

**tu_00196E60, the stage object tables (batch 131; docs/notes/batch131.md)** - 29 functions in one
draft compile (24 at once, the rest in 1-2 runs); the unit is complete (33 / 33).
- *The unit's `.bss` is one 0xAF0-byte struct* (`T196Mats D_004DDFC0`, cleared by
  `func_00118BC0(&D, 0xAF0)`): the asm labels D_004DE9F0 / DEA00 / DEA10 / DEA90 / DEAA8 are the
  folded `%lo(D + off)` of its members; 0x1972D0's loop reading `0xA30(v1)` from the base
  D_004DDFC0 is the evidence. The batch 97 functions kept their code with the widened struct.
- *Static getters keep the caller's argument registers* (0x196EE0): `f(E60(i), E80(i), EA0(i),
  EC0(i))` - a0 is not set again after the static E60, a1 (E80's result) stays in a1 across the
  static EA0 / EC0, and a0 is set again after E80, which is global (it has an outside caller).
  The reload pattern tells which callees are static (batch 80 rule).
- *`lw v0; addiu a0, v0, 1; sw a0` = `return D.f++;`* with an int return (0x196F80 / 0x196FB0 /
  0x197010; StgTexture.c returns one of them), even where every caller ignores the result.
- *A member through a cast view and a pointer local* (0x197210: `swc1 0xAD0(a0)`, then `addiu a1,
  a0, 0xAD0` for the other two stores): `f32 *r = ((T196Mats *)&D)->fAD0[k]; r[0] = ...;
  r[1] = ...;` - the direct member folds 0xAD0 into `%lo` (80% with the cast view and no pointer,
  35% direct).
- *`srav; andi 1` is written as a shift*: `(0x18 >> mode) & 1`; `mode == 3 || mode == 4` and a
  switch gave compare chains (46% / 38%).
- *A pointer difference divided by `sizeof`*: `(o - base) / sizeof(Obj70)` gives the original's
  double division (signed / 0x70 with the magic 0x92492493, then unsigned / 0x70 with 0x24924925)
  - the original's own slip, written literally.
- *`o->f6B < 0x8FU` gives `sltiu` on a u8 member*; `< 0x8F` gives `slti`.
- *An early `return` in the first arm filled its `b end` delay slot from the epilogue*
  (`b end; ld ra`); the original's `b end; nop` came with `if (A) { ... } else { loop }`.
- *Loop pointer and counter* (0x197400, 0x197690, 0x197790): in all three the object pointer has
  the lower register, so `u32 i;` is declared before `Obj70 *o;` (the brief's numbering rule).
- MWCC unrolled `for (i = 0; i < n; i++, o++) *p++ = o->f69;` by 8 by itself; the zero fill after
  it, `for (; i < 0x2800; i++)`, has no init statement and stays rolled, as in the original.

**tu_002BBF00 0x2BD0F0 / 0x2BFA60: two loop pragmas (batch 131; docs/notes/batch131.md)**
- *The same move at the end of both arms of an if / else* (`andi s6, v1, 0xFF` of a u8 `a =
  128.0f * s;` in each arm, one in the `b join` delay slot): plain C sinks the two identical moves
  into the join block (7 bad after 7 runs of C forms). **`#pragma opt_dead_assignments off`** on
  the function (push / pop) keeps them in the arms: MATCH (0x2BD0F0). Try it on any residual
  where the original repeats an arm-end assignment that ours merges.
- *An inner loop that recomputes values invariant in it* (`sll v1, s2, 4; addiu 0x7000` and
  `addiu a0, s2, -0xD` from the outer IV x in every inner iteration; ours hoisted three of them
  and spilled p / j*10 / the base): **`#pragma opt_loop_invariants off`** on the function (67.5%
  -> 91%). Then write by hand what the original still hoists: the base pointer `t =
  &TB_GS->chara[ch]` and the outer IV `k += 10` (j*10) in the for-init / increment.
- *The for-init order schedules the preheader*: `for (j = 0, t = ..., k = 0, x = 0x14; ...; j++,
  k += 10, x += 0x78)` gave the original's interleaving (6 orders tried: 1-10 bad).
  `for (i = 0, y = 0x90; ...; y += 0x14, i++)`: the increment order sets the latch's order.
  `func(p, i + k)` vs `k + i` = the operand order of the `addu`.
- *y * 640 recomputed in the inner loop* = rule (B) above with u32 IVs: `u32 x, y;` used as
  `TB_SY((int)y)` / `TB_X((int)x)` (int x / y: y * 640 strength-reduced into extra IVs).
- *One RGBAQ with a sign-extended alpha (`dsll32; dsra32` of the `lbu`), the next with `andi
  0xFF`* from the same u8 `a`: `SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, ...)` for the first (it
  also fixed the store order q[4], q[5], q[7]), a u8-parameter inline for the second.

**tu_00197AB0, the script conditions (batch 134 staging, promoted in batch 133;
docs/notes/batch134.md)** - 39 of 43 functions; the promotion was a plain `units.csv` row with
the `.rodata` range of its 7 C jump tables (promote.py, sha1 OK at the first build). Its own
file: no call, data or kept register crosses either border.
- *Range test with the lower bound on the left*: `lo <= x && x <= hi` gives two branch-form
  tests (`slt at, x, lo; bnez at`, `slt at, hi, x; bnez at`); `x >= lo` gives a materialised
  `slt v0, x, lo; bnez v0` for the lower test only (0x197AB0; also with `(s16)` bounds).
- *Range guard before a switch as an early return* (0x19A0F0): `if (t < 0xE || t >= 0x1A)
  return;` then the switch (`sltiu; bnez end; sltiu; bnez body; b end`); the `if (in range) {
  switch }` form is two instructions shorter.
- *Dispatchers returning u8 keep a `u8 r`*: `switch (..) { case X: r = f(n->a); break; ...
  default: r = 0; break; } return r;` gives the `andi v0, v0, 0xFF` in the delay slot; switch
  cases in the order of the original's compare chain (reverse source order of the tests).
- *`v -= x;` as its own statement* is not folded back into an argument expression: it moved the
  load order where every operand form of `v - x` inside the call gave the same code (0x199510).
- *Loop tail order is kept*: `c += k; sum += k;` and `sum += k; c += k;` schedule differently
  (0x19A2D0, 0x19A3C0).
- *A single `return r;`* (one `daddu v0, sN` exit) needs if / else arms that set r; early
  returns give separate exits (0x1995A0, 0x198C20, 0x198EC0, 0x198800).
- *An Obj4F5940 entry by its bytes*: `(T *)(D_004E5BE0.e[i].data + 0x80)` gives the original's
  `base + i * 0xC0 + 0xFDE0` (`ori at, 0xFDE0`, base shared with the unit address).
- The static-callee rule (batch 80) again: 0x198C20 keeps t4-t6 across the static 0x197C10 and
  matches only with it as static C above; both are parked together.

**tu_001E2F60's tail and group B (batch 133; docs/notes/batch133.md)** - 8 MATCH (the tail
0x1EA080 / 0x1EA2D0 / 0x1EA320; group B 0x1E9210, 0x1E5230, 0x1E5850, 0x1E3EE0, 0x1E7A80),
3 parked (0x1E44D0 88.0%, 0x1E8020 99.4%, 0x1E5D60 88.9%).
- *Side-record helpers as macros keep the loop's CSE*: `#define E2_VALID(k) ((k) < E2_SET->n ?
  E2_SET->f00[k] != NULL : 0)` / `#define E2_TBL(k) (&E2_SET->f28[E2_SET->f1C[k]][k])` - with no
  pointer local, MWCC reuses the record address, n, f1C and the table pointer that the loop test
  computed inside the body and across the back edge; the inlines with an `E2Set *r` local
  recompute them (0x1EA080 ~12 runs, 0x1E8020). Mixing works too: a macro for the first test and
  the inline for the second gives the original's "record kept, n reloaded" (0x1E5D60).
- *An `&&` inline with one `return 0`* (`if (A && B) return x != NULL; return 0;`) gives one shared
  zero block; an early `if (!A) return 0;` gives a branch over a branch (0x1E5230, 0x1EA080).
- *One early return over several tests*: `if (!A || p == NULL || !B) return;` - the first
  operands branch to the epilogue, the last gives `bnez; nop; b epilogue+4; ld ra` (0x1E5230,
  0x1E5D60; the batch 56 / 127 rule; a strong lead for the parked 0x1E6640).
- *A test that keeps its `sltu` before the `beqz`*: a u8 inline `return m->f8 != 0;` (int / plain
  tests fold it; 0x1E44D0).
- *A hidden 5th argument*: func_001E44D0 reads t0 (the selector E2_SET->f1C[k] that its caller
  func_001E4730 has loaded anyway) - prototype `(u16 k, E2Tbl *t, u16 id, E2Mi *m, u8 j)`.
- *`k * 8 + table` operand order* (`addu v1, fp, v1`): `&(k + r->f28[r->f1C[k]])->p[j]` in an inline
  with `E2Set *r` (0x1E44D0). The open case: a loop test whose guard copy wants the inline's
  `f1C[k] * 4 + record` and whose end copy wants `k * 8 + table` (0x1E8020 at 99.4%; the same pair
  is in 0x1E73A0 / 0x1E7D00 / 0x1E8290 - one answer fixes four).
- *Static callee kept a1 / a2* (batch 80 rule): 0x1E9210 matches only with func_001E2F60 `static`
  above it.
- *Per-model allocations*: `E2Set *r = E2_SET; r->f04 = func_00217780(r->n * 0x20); r = E2_SET;
  ...` - re-taking the record before each statement gives the original's address-before-call
  (0x1E3EE0, 2 runs).
- *The SPR 0x158 packet macros of StgTexture.c* (PKTDMA / PKT32 / PKT64, now also in this unit)
  matched a 3-block GS packet in one run once the constants were right (0x1E7A80; a 64-bit
  constant with a wrong digit count shows up as extra `addiu` / `dsll32`, not as a value diff).
- *Copy loops*: `vu0CopyVector` through a one-line inline wrapper computes dst before src as the
  original (the direct call, a block macro, `+ i` and a pointer local gave src first; 0x1E5D60).
- *Reading s->f0C into a local before the argument call* (`u8 *c = s->f0C; s->f0C =
  func_001DE8F0(dst, c, *a, *b);`) and *a call result in a block local before the outer call*
  swapped s0 / s1 to the original's (parameter s1, call result s0; 0x1E5D60 - declaration
  orders, a parameter copy and a macro e2_arg did nothing).

**tu_00147B30 group A, the model module (batch 136 staging, merged in batch 135;
docs/notes/batch136.md)** - 53 of 65 functions (51 new + the two that were C before, rewritten
on the unit's T147 views); 2 parked (0x147B90 45.1%, 0x14DBB0 78.6% - the same key-frame loop,
0x147B90 is it inlined with lo = hi = 0, t = 0.0f). The merge: `.rodata` 0x376D70-0x376D90 in
`units.csv` (jtbl_00376D70 of 0x147D80), src turned back into a 65-line `INCLUDE_ASM` skeleton
(promote.py refuses a src with `//@` tags), promote.py, sha1 OK at the first build.
- *A DMA tag as an inline when both words are loaded before the stores*: `static inline void
  t147_dma(u32 a, u32 b) { u32 *p = PKT_SP; p[0] = a; p[1] = b; PKT_SP = p + 2; }` - the
  arguments are evaluated before the body; the macro form loads the second word after the first
  store (0x148340, 0x148440, 0x148830, 0x1488B0). 0x14FD40 / 0x14FE20 want the macro `PKTDMA`.
- *`sub.s` against a register that holds zero = an inline called with a constant*: `t - prev`
  with t = 0.0f passed into an inline keeps `mtc1 zero; sub.s`, the literal `0.0f - prev` folds
  to `neg.s`; `lo <= idx && idx <= hi` with lo = hi = 0 folds to `bnez idx` (0x147B90).
- *Cubic term order*: `v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);` gives `mula
  s[2]*u2; madda s[1]*(u*u2); madd u*s[3]; add.s` - in `(P1 + P2) + P3` the `mula` takes the
  right product of the inner pair (0x147D80).
- *Key-stream loop*: `w = *p; ... q = (f32 *)(p + 1); ... p = (u32 *)q + n * cnt;` (not `w =
  *p++; ... p += n * cnt;`) decides whether q gets p's register; `type = (w >> 8) & 0x1F;`
  before `n` (0x147D80).
- *Two-step element pointer*: `e = p->f208; e += m->f28;` keeps the base load before the index
  scaling (`&p->f208[m->f28]` orders them the other way; 0x14D780, 0x14DA90).
- *Bitfields saved as int locals*: `int b1 = p->b1; ... p->b1 = b1;` gives the original's
  `dsll32 24 / dsra32 24` at the restoring stores (0x14D930).
- *Two adds of a count*: `b += m->f26; b += m->f26;` for two `addu` (0x1486C0).
- *Loop counter declared before a member pointer*: `u32 i;` above `T147Prim *r = m->fC;` swaps
  the two registers to the original's (0x148830, 0x1488B0, 0x148E80).
- *A pass-through argument's type comes from where it ends*: func_0014D930 / 0x14D760 pass their
  second argument unchanged to the asm func_00149B00, which masks it (`andi a1, 0xFF`) and tests
  it - a flag, not the anim pointer the draft guessed. Pointer or int makes no code difference in
  a pass-through, so read the final user before sharing a prototype (model.h's
  `func_0014D930(ModelInst2 *, int flag, int n)`, batch 135).

**tu_0020ABD0's large functions (batch 135; docs/notes/batch135.md)** - 0x20BBB0, 0x20F2E0,
0x20AC50 MATCH (all three from `gen_variants.py` templates; 5 / 5 / 10 runs).
- *A late operand load inside an inline goes through a block local*: `if (t) { f32 f = c->m.f3C;
  if (!((f32)t->f22 < f)) return 1; } return 0;` loads f3C after the NULL test and before the
  `lh` (the argument form loads it before the test, the direct operand after the `lh`; 0x20BBB0).
  The same for a multiply's operand registers: `{ f32 rate = e->f14->m.f6C; lim = 0.06981317f *
  rate; }` gave the load f1 and the constant f0 (0x20AC50; operand order and a two-definition
  `lim` did not).
- *A materialised percent test*: `static inline int chance(u32 n) { if (rand() % 100 < n) return
  1; return 0; }` gives `sltu at; beqz; nop; b; li 1` / `li 0`, then `beqz` (0x20BBB0).
- *A range test through the unit's enum* (`T20ABool b = k >= 8 && k < 12; return b;` in an inline)
  gives `slti a3; bnez` + `slti at; beqz` + the materialised 0 / 1; the plain `&&` in the `if`
  is 3 instructions shorter (0x20BBB0).
- *Reuse a float variable for the second web you want in the lower register*: 0x20F2E0's
  nearest-entry loop matched only when its best distance reused the variable that held player
  0's distance in another branch (`bd`): a later reuse is numbered last (f0). The same for the
  pointer: a separate `ppos` for the player branch kept `pos` of the loop in a2. Declaration
  order did nothing in either case.
- *Ternary branch sense*: MWCC emits `A >= B ? T : F` as `c.lt.s A, B; bc1t F` and `A > B ? T :
  F` as `c.le.s A, B; bc1t F`; `MIN` / `MAX` and `if` give `bc1f`. Read the original's
  `bc1t` target as the false arm: 0x20AC50's clamps are `X > v ? v : X` / `-X > v ? -X : v`, its
  sign step `if (x >= 0.0f) s = lim; else s = -lim;` (the `b; lwc1` in the fall-through arm is the
  shared load duplicated into both arms).
- *An angle-difference wrap as an inline* (`t20a_wrap`: `if (x > pi) x -= 2pi; else if (x < -pi)
  x += 2pi; return x;`): its result is numbered after the locals, which put x in f3 below lim (the
  same code written inline took f4).
- `(k & 1) == 0 ? k - 1 : k + 1` for `bnez` to the `k + 1` arm with `k - 1` in the fall-through;
  `j == q->f7F` (j first) for `bne a1(j), v1` (0x20F2E0). `u32 k` (not u8) for `sltiu k, 4`.

**tu_00161620's camera functions (batch 135; docs/notes/batch135.md)** - 0x162DC0 (1 run) and
0x1623E0 (3 runs) MATCH; the unit is 21 of 22 C (0x161920 left).
- *A cast stops FP contraction where a compound split does not*: 0x1623E0's `r->f14 = r->f14 -
  (f32)(D_0039C1F8 * vu0InnerProduct(&v40, &v30));` gives the original's `mul.s` + `sub.s`. The
  plain form gave `adda.s/msub.s`; `t = D; t *= ip; r->f14 = r->f14 - t;` and `r->f14 -= ip`
  forms kept the fusion; `ip *= D` through a block local was 1 instruction short. Try the cast
  first when the product is a call result (here the operand order of the cast did not matter).
- *Both functions are static* (all callers in the unit; they match static or global). A
  forward `static` declaration in the unit's list is fine for a caller above the definition
  (func_00161FA0 calls func_00162DC0).
- `func_002DBD20(QVec *v, f32 x, f32 y, f32 z)` (tu_002DBD20): moves each component of v
  towards 0 by x / y / z; 0x1623E0 calls it between the two `vu0Micro70` rotations.

**tu_00147B30's group B (batch 137; docs/notes/batch137.md)** - 0x1480E0, 0x148B60, 0x14F4B0,
0x14E390, 0x14E750 MATCH (4 / 2 / 2 / 3 / 6 runs); 0x14F880 parked at 81.2% (head registers).
- *A CSE'd narrow value is re-narrowed at its later use*: bitfield `b1` read once gives `lb;
  dsll32 30; dsra32 31`; read twice in one function (T147_MDL twice, or the model and the bones
  choice) the shared value gets an extra `dsll32 24; dsra32 24`. An `s16` field passed to an
  inline with an `s16` parameter does the same (`dsll32 16; dsra32 16`; 0x1480E0's
  `t147_tbw(s16 w) { return (w + 63) / 64; }`).
- *`lq a2 / sq a2` in plain C code is vu0CopyVector*: 0x14E750's `r->b = e->v00`, `u = r->a`,
  `w = u` (41% -> 72%), 0x14F880's `v = *n`. A C struct copy picks other registers and is split
  into field moves when the fields are read too.
- *A volatile asm between products and sum stops FP contraction*: `a = n->x * pt->x; b = ...;
  c = ...; vu0CopyVector(&v, n); v.w = c + (a + b);` gives three `mul.s` + two `add.s` (0x14F880);
  every one-expression form (casts, locals, `+=`, struct temps, `#pragma fp_contract off`) fused.
- *`wrap_h` inside loops too*: arms ending `b J; add.s` with no nop after it are `wrap_h`
  (0x14E750's five wraps; `wrap_pi` gave `b; op; nop` and 72%).
- *madd operand order through a local*: `t = wrap_h(d); x = w + t * s;` gives `madd f, t, s`;
  `w + wrap_h(d) * s` and `w + s * wrap_h(d)` both give `madd f, s, t`; `t *= s` loses the fusion.
- *A choice of pointer as an if/else inline* (`if (p->b1 && p->f1F4 != NULL) e = p->f1F4; else e =
  p->f1F0; return e;`) gives `beqz b1; lw; beqz; b; [next load in both arms]` (0x14E750).
- *Static callee (batch 80) again*: func_0014F720 static took its caller 0x14F880 from 64% to 81%;
  F720 matches either way, but goes back to global while its only caller is asm (an unused static
  function vanishes from the object).
- 0x14E390: `ea` / `eb` declared first and initialised to NULL, `acc` before `i`, the call's
  arguments evaluated into locals in the original's load order. 0x1480E0: an assignment inside
  the pointer expression, `q = (u64 *)((o->f04 = (u32)o->f00 + 0x20) + 0x30);`.

**tu_0023C8C0's large functions (batch 137; docs/notes/batch137.md)** - 0x23F910, 0x23DDD0,
0x23E200, 0x23EB00 MATCH (1 / 4 / 1 / 2 runs).
- *A macro the unit does not include compiles as a call*: `MIN(c, 11)` in a unit without
  `macros.h` is an implicitly declared function - no error, but the variables live across it
  move to s-registers and the count is one off. Check the includes when a draft has more saved
  registers than the original (0x23EB00).
- *Look for the sibling in another unit*: 0x23EB00 is StatePreBattle.c func_00231540 on this
  unit's own record (same volatile re-read, same three camera blocks); only the const pointer
  order (o, t, s here) differed.
- *A materialised `a && b`* (`sltu v0, zero, x; beqz v0; ...; sltu v0, zero, y; beqz v0`) is an
  inline returning `a && b`; in the `if` directly, or with `!= 0`, it branches (0x23DDD0).
- *`x > 2` gives `slti at, x, 3; bnez at`*, `x >= 3` gives `slti v0, x, 3; bnez v0` (0x23DDD0);
  `x >= 10` gave the `slti v1; bnez` form in 0x23F910 - read the register of the `slti`.
- *A switch on `cursor + 7`*: `addiu v1, v1, 7` then `beq` against 10, 9, 8, 7 is `switch (c + 7)`
  with cases 7..10 (0x23E200).

**The pragma sweep and `const` tables: the last try for a function one or two differences short
(batch 138 study, applied in batch 139; docs/notes/batch138.md)**
- *The sweep*: one `--variants` run with the best version once per optimizer pragma, each version
  wrapped `#pragma push` / `#pragma <name> <non-default value>` / the function / `#pragma pop`
  (58 settings: every `opt_*` the compiler accepts, `schedule`, `peephole` - the list is in
  batch 138's notes). It matched 5 of 122 parked functions where 4-12 runs of C spellings had
  not: StgTexture 0x1FE330 (`opt_dead_assignments off`: the FPR colouring of two `min.s`
  results), effect 0x1CF3D0 (`opt_rebuildconditionals off`: no empty `b; nop` default block),
  tu_001F6F20 0x1F6F20 (`opt_optimizecontrolflow off`: one `addu` operand order), tu_00300360
  0x30AFA0 (`opt_rebuildconditionals off`: a NULL test kept after an if / else), SceneCharaSel
  0x2AF680 (`opt_arithtransformation off`: one extra range-test instruction, plus `(int)a` in a
  call so that the u8 local is loaded first). 11 more parked files gained 2+ points (their
  `//== best` carries the pragma now, the old best is `nopragma`).
- *Per function only*: every pragma put over a whole unit breaks 15 to 1568 of the 2299 matched
  functions, so it is never the build's setting. A function matched with a pragma gets a comment
  line saying so (it may stand for a source spelling nobody found) - main-session decision.
- *Which names exist*: an unknown pragma is ignored without a word. Put `#pragma warn_illpragma
  on` and `#pragma warning_errors on` in front of a test file: an unknown name is then an error.
  `#pragma scheduling` does not exist (batch 131's "no effect" was that); `schedule off` does.
  `#if __option(name)` tells whether a setting is on at that point. Never `peephole off` (§7).
- *A `.rodata` table declared `const`*: MWCC moves a load from a const object above stores, even
  above the prologue's register saves (a store through sp could alias a plain extern). Field
  0x18E410 (95.3%: `w = D_003775D0[t]` loaded before the last `sq s0, 0(sp)`) matched with its
  two tables `extern const` and nothing else; 22 other parked functions with an extern
  `.rodata` table did not move. Try it once on a function whose miss is a table load scheduled
  too late. A `const` on a shared extern is kept only when every unit and parked score stays.
- *When*: after the C forms of a 95%+ function are used up, before parking - one run per
  function (~10-60 s); a large function below 70% gains nothing from it.

**tu_0027C110 group A, the board-game square events (batch 140 staging, merged in batch 139;
docs/notes/batch140.md)** - 72 of 97 functions; the merge was the promotion list as written:
src's one C function back to its `INCLUDE_ASM` line first (promote.py wants a bare skeleton),
the `.rodata` range 0x38C3A0-0x38C3D0 (one jump table; `rodata_range.py` printed a longer range
that runs over two externs - end it before the first item the C declares extern), sha1 OK at
the first build.
- *Bit-flag accessor families*: `u8 x : 1` fields are allocated from the low bit of each byte.
  Getter `return D.f != 0;` = `lbu; andi 1` (bit 0) or `dsll32 31-k; dsrl32 31` (bit k), then
  `sltu`; setter `D.f = on ? 1 : 0;` = `sltu; sll k; and ~(1 << k); or; sb`. One macro per
  family, the `//@` tag above each macro use.
- *A `u8` local is masked again before every call that takes it as `int`*: `u8 sq = pl[j].f17;`
  passed to nine calls gave `andi a0, a2, 0xFF` at each; `int sq` (the same `lbu`) did not.
- *An address the original computes twice*: inlines with **different parameter types** for the
  same index (`t27_trig(u8 j)` for the flag and pad, `t27_square(int j)` for the square) make two
  index values, so the second `D_005BE140 + j * 0x30` is not CSE'd with the first (0x285C70:
  55.6% with one u8 index, 94.1% with int, MATCH with the two inlines).
- *`if (p->f2 <= i)`* gave the original's `slt at; bnez at`; `if (i >= p->f2)` gave `slt v0`
  (0x288110) - the operand order of the source compare.
- *A load and an unrelated store*: `D_005BE12B[0] = D_005BE12A[0]; D_005BE128[0] = 30;` loads
  12A first and puts the 12B store in a delay slot; the other order stores 128 first.
- *Switch compare chains on a byte* test the cases in descending order and reuse the case
  constants as call arguments (`func_00288060(2, 1)` takes a0 / a1 from the compare registers).

**tu_0027C110's event steps (batch 139; docs/notes/batch139.md)** - 0x280D60, 0x2845C0, 0x286890,
0x286AE0, 0x286D40, then 0x285940, 0x284800, 0x284BE0 MATCH (80 of 97; 0x285670 parked).
- *A constant table offset kept in the load's displacement* (`addu v1, base, k*3; lbu v1,
  0x77E(v1)` where ours had `lui/addiu %lo(D_0038C9F0 + 0x77E)` and `lbu 0(v1)`): a **cast
  view** `((T27HomeTbl *)D_0038C9F0)->h[k].big` (struct `{ u8 pad[0x77E]; T27Home h[1]; }`)
  keeps it; `D[k * 3 + 0x77E]`, `(D + k * 3)[0x77E]`, `*(D + ... + 0x77E)`, `(u32)` indexes all
  fold it (0x2845C0). Inside a loop the base is hoisted and the plain index keeps it too.
- *`tools/pragma_variants.py V.c [NAME ...] -o OUT.c`* writes the named versions plain and
  under each of 57 pragmas for one `--variants` run (batch 138's sweep for one function). It
  matched 0x280D60 (8 runs of C forms stuck at one missing `nop` after an arm's `lbu`):
  `int h` assigned in an if / else under `opt_rebuildconditionals off` - ModelSugo6.c's sibling
  func_002E72F0 has the same pragma. Since batch 221 a version that does not finish compiling
  in `mwcc_try.py --timeout SEC` (default 120) is printed as one `TIMEOUT` line and the run
  goes on (batch 220's `--set all` run had stopped without a table); `--timeout 60` with
  `--set all`.
- *A `u8` result variable*: its constants are `daddiu`, and a constant already in a compare
  register is copied as `andi v0, a2, 0xFF` (`r = 2;` after `case 2`'s compare loaded 2); with a
  `u8` return type there is no `andi` at the return (an `int` return adds one).
- *`x == 0` of a bit into another bit*: `D.b1 = (p->f2C.b1 == 0);` = `dsll32; dsrl32; xor rX,
  rX, zero; sltiu 1; sll 1; or` into the byte.
- *`(u32)s16 / 5`* = `lh` + `multu 0xCCCCCCCD` + `srl 2` (an unsigned divide of a signed load).
  The clamp `MAX(MIN(m, 99999), -99999)` with the game's macros (`a > b ? b : a`) evaluates MIN
  again in the store arm, as the original does.
- *Four stores of one block in the wrong order*: a `//%%perm` run over the statements found
  the original's order (DF0, E38, E34, E32 in 0x286890); its sibling 0x286AE0 then matched at
  once with the same order.
- *A bit-field store written before a plain store comes out after it*: the plain `sh` is
  hoisted, the bit-field's `and / or` and `sb` stay late (often the delay slot of the next
  `jal`). `D.b2 = 1; T[0] = 0x168;` gave the original's `sh; and; or; jal; sb` (0x284800);
  the other order keeps the `sh` but moves the constant / base registers. 0x284BE0's four
  stores: bit-field, then the three plain ones (a 24-perm run).
- *A global read before a call and read again after it*: MWCC reuses the first load (kept in
  an s-register) when the callee is a function of the same file that writes no memory
  (func_00288170 returns a table field). The original loads it again: read it the second time
  through the byte's own label (`D_005C1281[0]`, the same address as `D_005C127A.f07`), a
  different object for MWCC (0x284BE0). Changing that callee's return type from `u16` to `int`
  (the callee's code is the same `lhu`) removed an `andi 0xFFFF` at the caller.
- *A loop over the five pads that recomputes `k * 0x68`*: types.h's `padn_trig(k)` in a loop
  walks a pointer IV (`addiu a0, 0x68`); a copy with `&D_0043FA00[(u32)k]` / `D_0043FA00[(u32)k]
  .trig` (t27_padok / t27_padtrig) recomputes it as the original does (0x284800, 0x284BE0; the
  `(u32)i` rule).
- *`bgtz x; ...; li 1` then `andi 0xFFFF` in both arms* = `(u16)T27_MIN(1, x)` (`1 > x ? x : 1`,
  the 1 taken from the case compare's register); `D[0] -= (u16)T27_MIN(1, D[0]);` counts a u16
  timer down to 0.
- *Reconfirmed*: `if (f(i)) { ...; break; }` in a counted loop materialises the test (`sltu;
  xori; bnez next`) while `if (f(i)) break;` with an empty body does not (0x284800, the Weapon
  rule); `for (i = 0; i <= 8; i++)` for `slti at, s0, 9` in a loop with calls; `if (k >= 4) c =
  4; else c = tbl[k];` for the constant arm first; `int j = T27_CUR;` with a `u8` inline and an
  `int` inline makes the caller compute the record address twice (0x285940, as 0x285C70).
- *`return 4;` right after an `== 4` compare* reuses the compare's register: `b epilogue + 4;
  ld ra` with v0 still 4, no special spelling (0x285940).
- *Float zero stores*: `p->v.x = 0.0f;` is `sw zero`; a local `f32 z = 0.0f;` stored four
  times is `mtc1 zero; swc1` x4 in order; a chained `a = b = c = d = 0.0f;` stores backwards
  (the parked 0x285670).

**tu_001E2F60's leads and group B, tu_0023C8C0 0x23F3F0 (batch 141; docs/notes/batch141.md)** -
0x1E8020, 0x1E8290, 0x1E7D00, 0x1E6640 (+ 0x1E6A60), 0x1E67B0, 0x1E3C20, 0x1E6080, 0x1E4920 and
0x23F3F0 MATCH; 0x1E3290 (94.7%) and 0x1E7040 (84.7%) parked, registers only.
- *A loop whose guard and end test have different operand orders* (the copy before the loop
  `table + k*8` / `f1C[k]*4 + record`, the bottom test the other way round): the original
  spelled the same count twice - `i = 0; if (i < e2_tblr(k)->n) do { ... i++; } while (i <
  E2_TBL(k)->n);` with the guard through an inline that keeps the record in a local and the end
  test through the macro. One answer matched 0x1E8020, 0x1E8290 and 0x1E7D00; 0x1E6640's
  `k / n` pair needed the same mix (flag / valid tests through the macros, the count through
  the inline).
- *A same-file callee that its callers keep temporaries across* (t3 / t4 live over the `jal`):
  the callee must be `static` C above them (0x1E67B0 45.9% with 0x1E6640 still asm; MATCH once
  it was static C).
- *`(T *)base + k` vs `base + k * sizeof(T)`*: the pointer arithmetic re-masks a u16 index
  (`andi 0xFFFF` before the shift), the byte arithmetic does not (0x1E6080's model pointer).
- *A later loop's counter*: reusing the earlier loop's variable or declaring a new one swaps
  two registers; 0x1E6080 needed the reuse of `i`, the parked 0x1E7040 a new counter. Try both.
- *A u16 local copied into `u32 xx = x;`* before its compare / multiply fixed a swapped
  register pair (0x1E67B0); a `u16 k` block local for a table index read from a struct fixed
  the head of 0x1E3290 (`n*0x38` / `k*4` registers).
- *`lq / sq $a2`* is `vu0CopyVector` also when the source is a global (`&D_00582660`) or a
  call's result: a C struct copy of a QVec global is four `lwc1 / swc1` (0x1E4920).
- *Float clamps / ternaries*: the original's `c.le.s x, c; bc1t` to a `mov.s` that moves the
  TRUE value into the register already holding the false value is `x > c ? c : x` (for 255)
  and `0.0f > s ? 0.0f : s` (for 0); `x <= c ? x : c`, `MIN`, `MAX`, `s < 0.0f ? 0.0f : s` give
  `bc1f` and the opposite move (0x1E4920: 28 bad -> 1).
- *A product as an argument with `mul.s` operands swapped*: compute part of it into a local
  first (`t = t * ratio; f(..., t * p->f24)`); the one-expression product gave `mul f20, f0,
  f1` for the original's `f1, f0` (0x1E4920).

**tu_00332E20's functions under 0x400 (batch 142 staging, merged in batch 143;
docs/notes/batch142.md)** - 44 of 56 functions C. The merge: src (6 C functions) moved away,
configure wrote a fresh skeleton, `promote.py`, no `.rodata` range (every `.rodata` item of the
unit stays an extern), sha1 OK at the first build.
- *Two inlines inside one float expression* (`1.0f + e->f40.y * vu0Micro00(a) * vu0Sqrt(..)`)
  give the original's `madd.s f0, f0, f3` operand order; the same through locals gave `f3, f0`
  (0x332F90).
- *The address of `r[1]` before `&d`*: `T33Vec *s = &r[1]; vu0SubVector(&d, s, r);` - `&r[1]`,
  `r + 1`, casts all computed `&d` first (0x332F90).
- *Three float temps take FPRs by statement order*, the first statement the highest register:
  0x3376F0's block matched only as `a.y = ..; a.z = ..; a.x = ..;` (a six-order `//%%perm` run).
- *A function-scope u16 id passed to an `int` parameter* is masked again (`andi`) when it lives
  across a float branch; with a `u16` parameter no mask (0x334DF0, func_002081D0, now types.h).
- *`vu0InnerProduct` as an argument of another vu0 inline* becomes a real call (the harness says
  "inconsistent: vu0InnerProduct"): give it a local first, as for vu0Sqrt.
- *vu0MulMatrix*: the loop pointer is the third argument; `lqc2 vf4..vf7` from m and the loop
  over u is `vu0MulMatrix(p, &m, &u)`.
- *Free-list init*: `p = D; n = 0x80; head = p; while (--n) { p->next = p + 1; p = p + 1; }
  p->next = NULL;` (all four inits of the unit). `b == NULL ? (u8 *)C : b + off` for the bnez
  layout; `x >= y` for `li 1; bc1f; li 0`; `u8 *f = &o->f69;` for a field address kept in s0.
- *Open*: 0x3376F0 / 0x3379F0 (97.9%) load an argument into v0 before the `jal` and copy it into
  a0 in the delay slot (`lhu v0, 0x54(a0); jal; daddu a0, v0`) - the only such shape in the
  game's asm; no C form found (locals, masks, inlines, K&R, pragmas).
- (batch 143) *A caller that keeps a1 / v1 / f2 across a `jal`* needs the callee as a `static` C
  function above it - also when the callee sits in **another map unit**: func_003372D0 keeps r
  (a1) and a length (f2) across func_00332310 (0x332310, just before the unit; 49.6% as an
  extern, 95.4% as a static above) - evidence that the file starts there (batch 143 notes, "Unit
  boundary"). The same rule matched 0x335A50 once func_003358B0 was `static` (62.9% global).
- (batch 143) *Two early `return 0`s that branch (`bc1t`) straight to return blocks at the end*:
  nested `if (!(t < 0.0f)) { ...; if (!(t < lim)) { ...; return 1; } return 0; } return 0;` -
  early `if (t < 0.0f) return 0;` gives `bc1f; b` (0x335A50).
- (batch 143) *`T x = {0};` (the byte clear loop) after pointer locals*: declared after
  `O33 *o = w->f14; T *p = w->f10; ... u16 id = o->f54;` the loop comes after their loads, as
  the original has it (0x3340F0); `c.f124 = 0.0f;` written before `c.f120 = a.f0->f0;` (no
  pointer local for `a.f0`) gave the original's store order.
- (batch 143) *A whole function's s-registers off, plus a `lui`/`lwc1 %lo` where ours reads
  through gp*: one lone `.rodata` float declared `extern f32 D_X;` (gp-relative, guide §2); as
  `extern f32 D_00399324[];` and `D_00399324[0]` everything fell into place, 85.4% -> 98.7%
  (0x3368A0). Fix such an access first, before any register work.
- (batch 143) *A 16-byte copy that stores through the register already holding `&v`* (`lq a2,
  0(src); sq a2, 0(a1)`, a1 = `&v` from the call before) is `vu0CopyVector(&v, src)`; `v =
  *(T33Vec *)src;` stores at the stack offset (0x3368A0). Two pointer locals kept on the stack
  (`sw 0xB0(sp)` / `0xB4(sp)` in a switch, no calls) = an array `f32 *p[2];` (0x3368A0).
- (batch 143) *An asm operand in a1 where ours has v1, with a call right after that sets only
  a0* (`addiu a1, sp, 0x2D0; ...ApplyMatrix...; jal func_00301D80; addiu a0, sp, 0x310`): the
  call takes the same address as its second argument, kept in a1 from the asm - read the
  callee's asm for a1 (`func_00301D80(&d, &r)`, tu_00300360's point-to-box distance). Pointer
  locals, casts and a hand-written asm statement changed nothing (0x333950).
- (batch 143) *A u16 call result one s-register above the id it was computed from* (id s0, k
  s1; ours the other way): `u16 k;` declared at function scope, `k = func_002081D0(id);` in
  the block, and the rest (from `T33A50 a = {0};` on) in an inner block - C89 allows no
  declaration after the assignment (0x333950).
- (batch 143) *`lwc1 a; abs.s; lwc1 b; abs.s` (the second load after the first abs.s)*: a
  `__volatile__` abs.s inline (`t33_fabs`); the non-volatile one hoists the second `lwc1`
  above the first `abs.s` (0x334550, 99.8% -> MATCH). The sibling of a matched function: copy
  its whole form first - 0x334550 (0x880) was 99.8% at the first compile from 0x333950's.
- (batch 145) *A 0 / 1 flag stored from a float compare with the branches kept* (`bc1t L1;
  b J; li 0; L1: li 1`, no preset `li v0, 1`): an **enum** local with the **negated** test
  first, `T33Bool f; if (!(d.y < d.z)) f = T33_NO; else f = T33_YES; p->f6 = f;` - a u8 /
  int local, a ternary or a 0 / 1 inline gives the preset `li` (92.3%), the enum with the
  positive test first 96.9% (0x3323D0).
- (batch 145) *The caller's `andi a2, a3, 0xFF` before a u8 parameter*: the value in an
  **int** local that holds a u8 (`int n = k; if (k < 2) n = (u8)(k + 1);`) - a u8 local
  passes it unmasked (0x332D30).
- (batch 145) *The last argument loaded in the `jal` delay slot*: read it through a
  volatile, `f(w->f14, p->f08, *(volatile u8 *)&p->f0D)` (every plain form loads a0 last,
  into the slot; 0x332DE0).
- (batch 145) *A loop-invariant address in an s-register* (fp: `o + 0x30` kept over the
  loop): a pointer local set before the loop, `pp = (T33Vec *)o + 3;` - the plain expression
  in the loop is rebuilt each time (0x335FE0).
- (batch 145) *A u16 parameter passed on without a mask to a callee that types.h declares
  with `int`*: the unit needs its own `u16` prototype - include/types.h's declaration of
  func_002081B0 is inside `#ifndef T_2081B0_U16`, tu_00332E20 defines the macro before its
  includes and declares `u8 func_002081B0(u16 id, int k);` (StgTexture.c passes an int and
  needs the int one). Use the same guard pattern for another shared prototype whose callers
  disagree.
- (batch 145) *An angle wrap whose compare constant is built before the angle is loaded*
  (`lui; lw a0 = pa[0]; ori v1, v0; lw v0 = pa[1]` - the inline gives the constant and the
  pointer the other registers): vu0.h's wrap_h as a **ternary macro**, `#define T33_WRAP(a)
  ((3.1415927f < (a)) ? (a) - 6.2831855f : ((-3.1415927f >= (a)) ? 6.2831855f + (a) : (a)))`
  (0x332500, 98.9% -> MATCH; every inline spelling, a volatile, a pointer local stayed 98.9%).
  In the same function: a product argument `p->f10 * (k * k) * (1 - p->fC / m->f14)` split
  into two locals `e` / `c` and passed as `e * c` (93.5% -> 97.3% -> MATCH with the rest).
- (batch 145, tu_001E2F60 0x1E73A0) *`max.s` and `min.s` back to back, the bound converted
  before the max* (`x` clamped to 0..n): **one** asm statement with both instructions,
  `__asm__("max.s %0, %1, %2
" "min.s %0, %0, %3" : "=f"(r) : "f"(x), "f"(0.0f), "f"(n));`
  - two one-instruction inlines put the max.s before the bound's conversion (88.9% -> 93.2%).
  **MWCC asm strings**: one string literal per instruction, each ending in `
` (vu0.h's
  form); a `
` or `
	` in the middle of one literal gives "illegal operand". The zero
  register is `zero` (`mtc1 zero, %0` compiles).
- (batch 145, tu_001E2F60 0x1E73A0) *A model pointer loaded before the valid test and kept
  in the higher s-register* (`lw s4 = f00[k]` before `k < n`, the later object s3): the test
  written out with the local, `(k < E2_SET->n ? m != NULL : 0)`; e2_valid / E2_VALID /
  e2_valid2 swap the two s-registers (93.2% -> 96.6%).
- (batch 145, tu_0027C110 0x280960 / 0x280520) *Two selections of the same record in a row*
  (`size == 1 ? big : small` for x, then again for z, `k * 14` computed afresh in all four
  arms): two inlines whose parameter types differ **without a mask** - `int` for the first,
  `u32` for the second (k an int from a byte load). One inline, or int + int, merges the arms
  (241 instead of 253 instructions); a `u8` parameter keeps them apart but adds an `andi`
  (the parked 0x285670 of batch 139 used u8 + int). The test after such a loop bound-first,
  `if (n <= i)`, for `sltu at` (`i >= n` and every other spelling: `sltu v0`).

**tu_001DEA00, the battle's event scripts (batch 144 staging, promoted in batch 143;
docs/notes/batch144.md)** - 77 of 80 functions C, `.rodata` 0x37AF50-0x37AFA0 (a jump table
and three format strings from C), sha1 OK at the first build; the four prototype conflicts were
settled with one shared declaration each (headers table: types.h, tu_00258A10.h, tu_001E2F60.h).
- *A search loop that returns the slot or NULL* (`beqz ..; daddu v0, a0, zero` and `daddu v0,
  zero, zero` in the latch): `int i; T *p = base; T *r; for (i = 0; i < 16; i++, p++) { r = p;
  if (found) break; r = NULL; } return r;` with `int i` declared first; `return p; .. return
  NULL;` is 38-55%.
- *Static evidence from kept registers*: a caller that keeps a0 / a1 / a3 across a `jal` to a
  same-unit function (no outside callers, no table entry) - the callee is `static` C above it.
- *Switch layout*: the compare chain runs in descending case order whatever the source; the case
  bodies are laid out in source order - list the cases in the order of the bodies.
- *A pointer read once before an if / else*: `f32 d = *dt;` above `if (x < 0.0f) x = 0.0f; else
  x += d;` puts the load in the `bc1f` delay slot in its own FPR.
- *Operand order of a nested index*: `c[c[6] + 7]` gives `addu v0, index, base`; `u8 *q = c +
  c[6]; q[7]` gives `addu v0, base, index`.
- *`andi` or not on a u16 offset*: `int off = *(u16 *)(q + 2)` added directly; a `u16 off`
  local passed as an argument is masked - one inline of each kind when the original has both.
- *Addresses off a hoisted base*: a block-local `QVec *q = D_00582310;` used only by the second
  step (`&q[2]`, `&q[1]`) gives one `lui / addiu` and `addiu` offsets; `&D_00582310[k]`
  everywhere gives a `lui` pair each.
- *A constant offset kept as its own `addiu`*: `&inl()->eye` with an inline returning
  `D_0058D380[0] + 1` (`lw; addiu 0x240; addiu 0x1C0`); `&D_0058D380[0][1].eye` folds to 0x400.
- *`beqz s1, end; bnez s0, body; b end+4`* is `if (m == NULL || p == NULL) return;`.
- *A modulo that keeps its divisor in a register*: the scratchpad LCG inline with the divisor as
  its parameter (`tde_randn(n)` = `.. return ((SPR >> 16) & 0xFFFF) % n;`).
- *Stack slots by declaration order*: the variable read last is declared first (u16 locals at
  0x8C, 0x8A, 0x8E); a struct's size shows in the frame (a 0x20 record: frame 0x70, not 0x60).
- *An unused parameter the caller passes*: a caller that sets a0 = s before the `jal` of a
  function whose code never reads a0 - give the callee the parameter (func_001E9210, func_001DF2F0).
- (batch 143) *A count kept as its own pointer register in a loop* (`t1 = rec; t0 = rec + 0x64;
  lw a1, 0(t0)`): `int *n = &r->f64; for (..) r->f24[(*n)++] = v;` - `r->f24[r->f64++]` keeps
  the 0x64 in the displacement (0x1E21E0; MWCC's unrolled copy, which stores the second
  value six more times, then comes out by itself).
- (batch 143) *Three nested 0 / 1 values* (`a3 = 1; a1 = 0; a2 = a3; ... if (!a1) { v0 = ..;
  if (!v0) a2 = 0; } if (!a2) { ..; if (!v0) a3 = 0; }`): nested inlines, each `return
  inner(..) || ..;` - `tde_setup(c, k) = tde_setup1(c, k) || tde_setup2(c)`, `tde_setup1 =
  tde_setup0(k) || tde_is(c, 3, 0)`, `tde_setup2 = tde_is(c, 4, 5) || tde_is(c, 4, 1)`,
  `tde_setup0 = k == 0 || k == 5 || k == 8` (the `sltiu 9; sllv; andi 0x121` bit test). One flat
  `||` chain or a local gave 63-69% (0x1E21E0).

**tu_0024EDC0, the object-class helpers (batch 146 staging, promoted in batch 147;
docs/notes/batch146.md, batch147.md)** - 54 of 56 functions C (0x24F6B0 92.6% and 0x250690
46.8% parked), unit 0x24E980-0x250FD0 (tu_0024E5C0's last 5 functions, tu_0024EDC0 and
tu_00250F30 joined), sha1 OK at both builds; the exported functions are declared once in
`include/tu_0024EDC0.h` (the class tables are byte arrays elsewhere: callers pass
`(T24Class *)D_00399xxx`).
- *`return r > 1 ? r : 1;`* (u32) gives `sltiu $at, r, 2; bnez $at`; `r >= 2 ? r : 1`,
  `if (r < 2) r = 1;` and `r < 2 ? 1 : r` give `sltiu $v1` / `beqz` forms.
- *Product then sum as two statements*: `d = C * F; d += 200.0f;` gives `mul.s; add.s`; one
  expression (or a local, or an inline) fuses to `adda.s / madd.s`. `m = 200.0f + E; m /=
  400.0f;` computes the quotient first, as the original does.
- *`if (x <= v)` for `slt $at, v, x; bnez $at`* (0x24EF60); `v >= x` and `!(v < x)` gave `slt $v0`.
- *Ternary with the call in the second arm*: `key = (fl & 0x8000) == 0 ? id : f(id);` gives
  `bnez` with the call after it and `b merge; daddu v0, id`; `(fl & 0x8000) ? f(id) : id` and
  the if / else statement give other layouts. One mask at the merge: `id = (u16)(.. ? id :
  f(id));` with an `int id` masks once (`andi s4, s4, 0xFFFF` in the next delay slot).
- *Matrix save / restore around a draw* = `vu0CopyMatrix` (`lq` / `sq` through a pointer); a C
  struct copy of the 0x40 matrix goes to fixed stack slots.
- *Pointer locals before float math are loaded first*: `u8 *cam = D_0039C4C0; QVec *p = ..;`
  above `f32 s = ..` (0x24FCE0).
- *A `u8` index set to 0 in an inner block* (`u8 k = 0; .. t[k]`) gives `andi v1, zero, 0xFF`;
  `(u8)0` folds away.
- *The callee's parameter type decides the mask, per caller*: func_002081F0 / func_002081D0
  keep `u16 id` in types.h (a plain `int` there moved 0x333310, 0x3337C0, 0x333950, 0x3340F0,
  tu_00300360 and the parked 0x3355B0 / 0x3372D0); tu_0024EDC0 sees them as `(int id)`
  through a rename around the include (`#define func_002081F0 t24_func_002081F0_u16` before,
  `#undef` + its own prototype after). The same per-caller rule kept func_0024F8B0 / 9B0
  (`u16 id`) and func_0024F2C0 (`u8 k`) local in tu_00300360 / tu_00332E20.
- *2-bit field loops*: `u8 *b = &part[n * 8]; int sh = s % 8; x = (b[s >> 3] >> sh) & 3;`
  (base first, shift second, index at the use).
- *Declaration order picks the saved registers*: `int key; int id = o->f54;` then `key =
  (u16)f(id);` as a statement gave id = s0, key = s1 (0x2502B0).
- *`u32` for a byte compared unsigned and passed on* (`u32 b = o->f5A; if (b < 0xFF)`): no
  `andi 0xFF`, `sltiu`.

**tu_0027C110's event steps, part 3 (batch 147; docs/notes/batch147.md)** - 0x280FB0 and
0x27F780 matched, 0x285670 76.9% -> 89.0%, 0x284FB0 parked at 88.6%.
- *A pad test with no `andi 0xFF` after the shared bit test*: the inline with a `u32` player
  parameter (`t27_trigw(u32 j)`: `if (!SG_GAME->pl[j].f24.b1) return 0; return
  padn_trig(..)`); the `u8` one (t27_trig) masks the index.
- *A sum of two calls and a field*: `m = f(j); m += g(j); m += pl[j].f00;` - one expression
  hoists the field's address above the calls.
- *`lbu 0x28(v0)` instead of a `%lo` fold*: the cast view `(*(GameState *)&D_004DEAB0)
  .chara[c].f28` keeps the offset in the displacement.
- *Two bits set together with one `andi v1, v0, 1`*: an inline with an `int on` parameter
  (`t27_b43(1)` = `b4 = on; b3 = on;`); two constant stores fold to `daddiu 2`.
- *Store order of a step counter and a timer*: `D_005BE12C[0]++; D_005BE128[0] = 0x78;`
  matched the original's schedule (the counter's `lbu` above `sb 0x78`, its `sb` last); the
  other source order loaded the counter after the timer store. Try both orders.
- *An address CSE'd across a call where the original recomputes it*: index one of the reads
  with `(u32)j` (`SG_GAME->pl[(u32)j].f14` while the read before the call uses `pl[j]`) - a
  different index type is a different expression for MWCC's CSE (0x284FB0, 80% -> 82.5%).
- *One size-byte load shared by two board-square selections*: both read the label
  `D_005C127F` but spelled differently (`1 == D_005C127F[0]` in a `u32` inline for x,
  `D_005C127F[0] == 1` in an `int` inline for z); the `D_005C127A.size` member form is
  loaded through another relocation (0x284FB0: 82.5% -> 85.6%). Lead for 0x285670 / 0x280960.
- *`% 4` of a `u32` field without the sign fix-up*: the original's `bgez; andi 3; beqz;
  addiu -4` needs `(int)p->f00 % 4`.

**Booleans, conditions, branches**
- `x != 0` as a value -> `sltu rd, $zero, rs`; `x == y` -> `xor`+`sltiu`; `!(x & 8)` ->
  `sltu`+`xori`; `x == 1` -> `xori; sltiu 1`. `xor rX, rX, $zero; sltiu 1` is a written-out
  `x == 0` (`(w->f20 == 0)`), with `xori 1` after it `!(x == 0)` (saveload 0x321A10; `x != 0`,
  `!!x`, `x ? 1 : 0` all give `sltu`).
- *Boolean result declared first*: `int r = 0; if (x >= 0x28 && x < 0x42) r = 1;
  return r;` keeps branches; `r` declared second, or the body in an inline function with x
  as a parameter, is if-converted to `slti/xori`. An inline helper *without* parameters
  keeps the materialised 0/1 inside the caller.
- *`return a && b;` in an inline helper* gives branches; when the original materialises
  0/1 first, write `if (a) return b == 1; return 0;`.
- *Ternary vs if/else*: `t = c ? 0.0f : a / b;` avoids two padding nops after
  `div.s` that the if/else gets; `out = (a && b) ? X : -1` materialises the `&&` first.
  `flag = x ? 1 : 0;` vs `flag = x != 0;` swaps load registers in a bitfield store.
- *One compare-and-branch, then two arms loading 0 and 1* (`bne; nop; b join; li 0` / `li 1`):
  default MWCC never emits it (it if-converts to `xor+sltu`). Wrap that one function in
  `#pragma push` / `#pragma opt_rebuildconditionals off` / ... / `#pragma pop` and write the
  plain if/else (SecretsScene 0x1FA5E0). Never on the command line: 10 matched functions
  elsewhere need the if-conversion (docs/notes/research1.md, pattern 6).
- *Switch join with `andi` in a delay slot*: default arm `b join; nop` and the join block
  `b next; andi rX,rY,0xFF` = a redundant default that re-narrows the int value:
  ```c
  u8 k = a1; switch (k) { case 0: k = 1; break; ... default: k = a1; break; }
  ```
  (ObjAction 0x2BB340, 0x2B9890 via an inline `u8 flip_dir(int a)`; research1 pattern 2).
  And a `u8` parameter makes every caller mask the argument in the `jal` delay slot: if the
  callers do not mask, the parameter is `int` (switch on `(u8)a1` inside).
- *`x |= A; x |= B;`* keeps two `lui`+`or`; `x |= A | B` folds to one constant.
- *`x != 0` on a `u8` variable re-masks it* (`andi v0, s1, 0xFF; bnez v0`); a bare
  `if (a)` / `a ||` tests the register. Likewise a `u8 r = 0;` written after the last call
  lands in a delay slot (`if (e == 2) return r;`), before it it needs an s-register.
- *Materialised booleans tested later*: `sltu; xori 1; beqz` comes from
  `int a = !((0xC >> mode) & 1); if (a)` (an `&&` gives a plain branch); a flag set as
  `r = 1; if (x < 1.0f) r = 0;` inside an inline gives `li 1; c.lt.s; bc1f; li 0`.
- *Empty cases make the jump table*: the original's 10-entry table for cases 5/6/7/9 of
  0..9 needs `case 0: case 1: case 2: case 3: case 4: case 8: break;` (without them MWCC
  emits a compare chain). A `u8` parameter switched on is masked at the switch, not at
  entry, and constants assigned to it are `daddiu` (an `int` gives `addiu`).
- *`&&` grouping*: `a && (b && c)` sends every failing test to the return;
  `a && b && c` sends the first to the second test.
- *Unsigned range tests literally*: `(u32)(i - 14) < 3` gives `addiu -14; sltiu 3`;
  `i >= 14 && i <= 16` and a switch do not.
- *`x == 0 || x == 1` is merged into `sltiu 2`*; a `beq 1; beqz` chain is
  `switch (x) { case 0: case 1: ... }` (no `break` needed).
- *`a = c ? a : !a;`* gives `beqz; b over; ... sltu; xori`; `if (!c) a = !a;` drops the `b over`.
- *Shared return tails*: one `v0 = 0` block for several failing tests = nested ifs with a
  single `return 0` at the end; a duplicated `daddu v0,s1` tail =
  `if (ok) { return r; } else { r = 0; return r; }` (`if (!ok) r = 0; return r;` gives `bnez`).
- *Byte scan*: `for (; buf[k] != 0; k++) if (buf[k] == '\n') ...` with an `int k`; `while (*p)`
  or pointer forms add an `andi 0xFF` on the reused `u8` load.
- *The spelling of a bound picks the compare register* (`at` vs `v0`/`v1`), no simple rule:
  ```c
  if (id >= 0x5AB) return 0;   /* slti v0,a0,0x5AB; bnez v0 */
  if (id > 0x5AA)  return 0;   /* slti at,a0,0x5AB; bnez at  <- original 0x244210 */
  ```
  When only the compare register differs, try the other spelling (`a < 0x3F` / `a <= 0x3E`).
- *`lbu` then `bltz`* on the loaded byte: a `u8` passed to an inline helper with an `int`
  parameter that tests `if (c < 0 || c >= 0x2B)` - MWCC keeps the impossible test.
- *Float compares*: write the operand order of the `c.cond.s`: `c.lt.s 188,t; bc1f`
  needs `188.0f < t` (`t > 188.0f` gives `c.le.s t,188; bc1t`); `xori 1` after
  `c.le.s a,b` is `return !(a <= b);`.
- *One `return` at the end* instead of an early return can be needed for the branch
  layout; an if/else-if chain with a shared fall-through `return 1` is natural.
- *Switch*: compare chains (<= 5 cases, no dense range; also 14 sparse cases 1..0xED in three
  groups, effect 0x1CE920, batch 44) test the case labels in reverse source order - the chain
  gives the case order back, the case bodies follow in source order; bigger dense switches become
  jump tables (section 5). `st = 0; switch (a) { case 0: st = 0; break; ... }` gives the
  `v1 = 0` in the bounds-check delay slot plus a `b join` stub for case 0.

**Floating point (batch 10)**
- *`mula.s` takes the RIGHT product*: `x*x + z*z` compiles as `mula.s z,z; madd.s x,x`
  (DistantView 0x23ABD0: the original `mula` on z needed `d.x * d.x + d.z * d.z`).
- *Which FPR an madd operand gets follows the loads*: table values read into locals in a
  fixed order (`f32 ta = A60[dir]; f32 tb = A90[dir];` then `s * tb + c * ta`) gave the
  original registers where the inline reads did not (sc_ubase 0x19A780).
- *`x *= c` keeps the variable first*: `mul.s f0, f2(x), f0(45.0)` came from `s *= 45.0f;`;
  both `s * 45.0f` and `45.0f * s` put the constant first (MotionManager 0x171860).
- *Integer clamp spelling*: `(v) > 0x63F ? 0x63F : (v)` gives `slti at, v, 0x640; bnez`
  (`MIN(v, 0x63F)` gave `slti 0x63F; beqz`) - sc_ubase 0x19A780; the game's MIN is
  `((a) > (b) ? (b) : (a))` for floats too (`SL_MIN(1.0f, t)` -> `c.le.s 1,t; bc1t`, 0x3542E0).
- *Angle wrap into -pi..pi* (docs/notes/wrap_study.md) - two inline forms:
  - **straight-line code: `wrap_h`** (an if-return, then a ternary), recognised as
    `c.lt.s -pi,a; bc1t J` ... `mtc1; b J; add.s a,2pi,a` with J right after that delay slot:
    ```c
    static inline f32 wrap_h(f32 a) { if (3.1415927f < a) { return a - 6.2831855f; }
        return (-3.1415927f >= a) ? 6.2831855f + a : a; }      /* tu_00151020 0x152DA0 */
    ```
  - **in-loop form where every arm ends in `b J; op; nop`: `wrap_pi`** (all if-returns):
    ```c
    static inline f32 wrap_pi(f32 a) { if (3.1415927f < a) return a - 6.2831855f;
        if (!(-3.1415927f < a)) return 6.2831855f + a; return a; }   /* 0x1C4330 */
    ```
  - Spelling of the second test: `-PI >= a` -> `c.lt.s -pi,a; bc1t`; `a <= -PI` -> `c.le.s
    a,-pi; bc1f`. Fallback: the full ternary `(PI < a) ? a - 2PI : (-PI >= a) ? 2PI + a : a`.
  - `wrap_h` lives in `include/vu0.h` (batch 26; tu_00151020.c and MotionManager.c dropped their
    copies and still match). Never define a local `wrap_h` in a unit that includes vu0.h: "object
    redefined"; `wrap_pi` is still local to ModelManager.c.
- *One-ulp constants*: 0x3C23D70B = `0.1f * 0.1f` (squared-distance threshold, Field
  0x18D8E0), 0x3B03126E = `0.02f / 10.0f` (StgTexture 0x1FE330).

**Control flow / registers (batch 10)**
- *An early `return` in one arm of an if/else got its own epilogue copy*; the original's
  `b end` with the store in the delay slot = write the plain if/else (SecretsScene 0x1FAA80).
- *A local copy of a parameter changes the s-registers*: `SecHit *o = a;` swapped s0/s1
  against using the parameter `SecHit *o` directly (StgTexture 0x1FACE0).
- *Loop that reads `vt[i - 2]` and writes `vt[i]`*: the original walked the store with a
  pointer IV and kept the read indexed: `for (i = 2, p = &vt[2]; i < 18; i++, p++) p->x =
  16.0f + vt[i - 2].x;` (0x23B120); `pk->v[k].f` indexed keeps the IV on the packet base with
  the member offsets folded (0x23ADC0).

**Types, conversions, calls**
- `u8` parameter -> `andi 0xff` in the callee; if the original compares a raw `a0`, the
  parameter is `int`. Return type shows in the callee only: `u16` adds `andi 0xFFFF` before
  `jr`; no mask = `int`, even if every caller stores a byte.
- `(f32)u32`/`(f32)u8` give the unsigned sequence (`bltz; srl; andi; or; cvt.s.w; add.s`)
  and `(u8)f` the 2^31-compare sequence by themselves: write the plain cast.
- A float constant one ulp off (0x3E4CCCCC = 0.19999999f) is a compile-time expression
  such as `1.0f - 0.8f`. `mula.s`/`madd.s` come from `a*b + c*d`.
- *FP contraction is on*: `a - b*c` becomes `adda.s/msub.s` even across statements. When
  the original has `mul.s` + `sub.s`, split with a compound assignment:
  `t *= x; r = 255.0f - t;` (a cast `(float)(t*x)` also blocks it but swaps the mul operands).
- *Float clamps*: `X > Y ? A : B` gives `c.le.s X,Y; bc1t -> B` with the result preset to A;
  `MAX(0.0f, a)` and `(255.0f > r) ? r : 255.0f` matched, `macros.h` `MIN(r, 255.0f)` did not.
  **Settled (batch 100): the game's MIN is `((a) > (b) ? (b) : (a))`**, for floats too -
  tu_00234E40 0x235670's `x = (48.0f > x) ? x : 48.0f` (= MIN(48.0f, x)); `macros.h`'s
  `((a) < (b) ? (a) : (b))` and three other spellings give the wrong branch layout.
- *Inline helper parameter types change sharing*: a helper with a `u32` index does not
  share the index scaling with the caller's `int`-indexed `&D[i]` (the original recomputed
  `sll` after the calls); a `u8` return keeps the materialised `sltu v1,zero,v1; beqz`:
  ```c
  static inline u8 mdl_ready(u32 i) { return D_00515060[i].f8 != 0; }
  if (slot_ready(i) || mdl_ready(i)) return 1;
  ```
  Where the original does share the scaling, the same helper takes `int` (ModelManager).
- *A byte view of an int field*: MWCC C accepts an anonymous union, `union { int f118; u8 b118; };`
  (types.h Chara, batch 40): `o->b118` gives `lbu 0x118`, every `o->f118` user compiles unchanged.
- Bitfields: `s8 used : 1` gives `lb; and -2; or; sb`; reading a signed 1-bit field gives
  `dsll32 31; dsra32 31`. 1-bit fields and globals > 8 bytes need the right struct size.
- Signed bit-array test `flags[n >> 3] & (u8)(1 << (n % 8))` gives the
  `bgez/andi/beqz/addiu -8/sllv/andi 0xFF` sequence.
- *`1U << k` changes the evaluation order* of a bit test: `b = bits[n / 8]; return ((1U <<
  (n % 8)) & b) != 0;` loads the byte first (`and v0,mask,byte`); with `1 << ...` everything
  was rescheduled (19 bad).
- *The value range of a `u8` local reaches inlines*: `u8 n = f(); helper(n)` with `n / 8` in
  the helper gives `srl`; `int n = f()` (f returns u8, the caller still masks) or passing
  `f()` directly keeps the signed `bgez; addiu 7; sra` division. One file had both forms.
- *Argument masking follows the callee prototype*: a `u8` variable passed to an `int`
  parameter gets `andi 0xFF` at the call, to a `u8` parameter nothing. An `int` parameter
  that the body uses as `u8` is masked at every use (`andi s0,s0,0xFF` before each one).
- *Callee parameter widths set the argument load order* (pin them before tuning a caller):
  an `int` argument is loaded early, a `u8` one late - after the first argument is built, so
  through the s-register copy of the pointer once a0 is overwritten (sc_ctrl 0x182090:
  `void func_0018A5A0(u16 *p, u8 a1, int a2);` gave `lbu a1, 1(s0)`; the other caller
  0x185EE0 then needed `u8 a = p[1];` instead of `u32`; reg_study). `func_00190B60(u8 *, u8 *,
  u8 c, int)` moved the `lbu a2` of `(u8)p[1]` above a clamp (parked 0x1894D0, batch 36).
  `u16` / `u32` / `short` parameters and casts on the argument changed nothing.
- Stack arguments 9+ are stored with `sd`, even for `int`.
- 16-byte copies with one `lq`/`sq` need `typedef struct {...} __attribute__((aligned(16))) T;`
  (attribute before the name).
- GS packet words: Sony's 64-bit macros from `macros.h` (`SCE_GS_SET_XYZ` ...).
- `MIN(a, b)` from `macros.h` for `bgtz ... andi` patterns; `min.s`/`max.s` come from
  tiny inline asm: `__asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));` (see
  `fminf_ee` in `src/SecretsScene.c`).
- A small helper the original inlined: declare it `inline` in the C file. Duplicated
  tests of the same global (`if (DC0 == 2) … else { if (DC0 == 2) …` ) are a sign of one.
- *Operand order of `addu`*: `a * 2 + b` swaps the operands (`addu a0, a1, v1`),
  `(a << 1) + b` keeps them. For pointer + offset the pointer goes first unless the add
  is integer: `t->ofs[0] + (u32)t` gives `addu v0, ofs, t` (`(u8 *)t + ofs` does not).
  A constant offset is folded into the load (`t->e[i - 1]` -> `lbu 1(...)`); a separate
  `k = i - 1; t->e[k]` keeps `addiu -1` + `lbu 2`. `>> 4 << 4` survives only inside one
  expression; as separate statements MWCC folds it to `& -16`.
- *Record pointer for a table element*: `Info64 *r = &D_004C7844[0][k]; idx = r->f2;`
  gave the original's register reuse where `D_004C7844[0][k].f2` did not.
- *Scratchpad words*: `#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))` (in `macros.h` since
  batch 35) gives `lui 0x7000; lw ofs`; an address `(void *)(0x70000000 + ofs)` gives `lui; ori`.
  Packet writes through the SPR 0x158 pointer: `*PKT_SP++ = v` for 32-bit words (each
  store forces a reload of the pointer), a `u64 *_q = SPR; _q[0] = a; _q[1] = b;
  SPR = _q + 2` macro for qwords (no reload) - see `PKT32`/`PKT64` in `src/StgTexture.c`.

**tu_001A1EB0 and tu_002413E0 (batches 148 / 150 staging, promoted in batch 149;
docs/notes/batch148.md, batch150.md, batch149.md)** - the game-state helpers of the board game
(view `T1AGs` = `GS`, a cast of &D_004DEAB0; `T1ATbl` = `TBL`, a cast of D_00378680) and the
unit-AI rolls.
- *A max-keeping helper that reads the stored field back* (`q->f08 = v; if (q->f0C < q->f08)
  q->f0C = q->f08;`) keeps the original's reload and stray `nop`; `< v` folds the test away.
- *lw / sw groups for an 8-word copy* = an element loop (a struct copy gives lwc1 / swc1). A first
  store through the pointer that went to the memset = that word written through the pointer, the
  loop from k = 1 (0x1A6840).
- *Bitfield stores with a lui per access* = members of the symbol (`D_004E18F0.b0 = 0`, types.h
  Flags4E18F0 has every field since batch 149); a cast view keeps one address register. The
  store order picks the schedule (0x1A6E30: b0, b1, b2, f3, f5, then the next byte's g0).
- *A loop with two exits to different places* = an inline search returning i / -1 (0x1A4250).
- *Direct members fold constant offsets into `%lo`, a lui per access* (`D_004DEAB0.flags[f]`,
  `D_004DEAB0.f2548[k][3]`); the cast view `GS->x` keeps them in the displacement. 0x1A6900 needed
  the direct members for the game-state bytes, the cast view for `GS->r2150[c].f8`, and ONE local
  `c` reused for all seven stages (a later web gets the lower register).
- *v0 used only by a returning function*: in this unit a flag kept in v0 to the end means an `int`
  return (`return ok;`, 0x1A3FA0, was declared void).
- *A local record for stack layout*: two locals put a byte at 0x8C, one record `{ pads; bits; }`
  at 0x84 as the original (0x1A52A0).
- *Byte-copy loops into GS*: the source pointer GS-based (`&GS->bd.buf`) keeps loads and stores
  strictly alternating; a pointer from another symbol lets MWCC batch three loads first
  (0x1A6FD0 / 0x1A72A0, parked: the remainders and the player loop's k are still open).
- *A saved `c << 5` that only a later table read uses* (0x1A63F0): read that table as bytes
  `D_00378680[0x1554 + c * 0x20 + k]`; `TBL->crow[c]` is CSE'd with the earlier row pointer and
  the saved register goes.
- *Two rolls in a row* (`chance(a) || chance(b)`, func_002413E0): the LCG in tu_001D5740.c's form
  (`SPR = SPR * 0x41C64E6D + 12345; return (SPR >> 16) & 0xFFFF;`) - the second roll multiplies
  the value still in a register; the `u32 x` form reloads the seed. With `t241_chance(u32 n)` (n
  computed before the seed is read) it took four functions from 51-58% to MATCH.
- *`(int)(p[k] * f)` with a u8 p* converts unsigned (`bltz` / `srl; or`); the original converts as
  int: `(int)((int)p[k] * f)`.
- *A static callee lets the caller keep a temp register across the call* (func_00242640 keeps e
  in t1 across `jal func_002425A0`, no s0): define the callee `static` above it.
- *Pointer arguments set up before a ternary*: a comma expression in the `||` with pointer locals,
  `(e->fB8 & 0x10200) || (p = &e->f14->f40, g = &e->f20, func_00173EB0(p, g, 100.0f) < (b ? 10 : 7))`.
- *`ori at, 0xCE20; addu` for D_004E5BE0.grp[i]*: take the address first (`Rec6C *g =
  &D_004E5BE0.grp[i];`); the direct member folds 0xCE20 into the relocation.
- *`MIN(x / 2, 100)` with the compared value read in both arms*: the MIN in a local first, then
  `if (!(s->f2 < m))`.
- *A nested ternary keeps an unthreaded `b` -> `b` chain*; an if / else in its place threads it.
- *`z = a && b` materialised by branches* (`beqz; ...; b; li 1; li 0`): an if / else setting z, or
  an inline `if (..) return 1; return 0;`; `z = a && b` gives `sltu` (also tu_0023C8C0's
  0x240230: `x == 1 || x == 8` as that inline, batch 149).
- *Flags read through the struct twice* (CSE'd to one load), not a u32 local, keep the test shape.
- *A constant shared with the first call's argument* (0x240230: `li a0, 5` in the first delay slot,
  reused by `func_00322ED0(5)`): `int p = 5;` as the first declaration.

**tu_001F2180 (batch 151 staging, promoted in batch 152) and tu_001A1EB0's batch 152 functions
(docs/notes/batch151.md, batch152.md)** - the battle-map units (`Unit88` in types.h; the owner
works on its own view `T1F2U` of the same 0x88-byte slot) and three more game-state helpers.
- *Load order of `global - field`* (func_001F2CA0): `int now = D_004E2FAC[0]; int dt = now -
  u->f6C; f32 step = dt * u->f24;` loads the field first and keeps the `subu` / `mul.s` operand
  order; the one-expression form swaps both.
- *A product that ends in a factor from much earlier*: `dmg = k * f54 / f56; dmg *= r;` (one
  expression gives the swapped `mul.s`); a max.s from a one-instruction inline (`t1f2_fmax`, as
  SceneTitle.c's `st_fmax`) with the `8.0f *` in its own `f32 k` statement (func_001F2780).
- *`v = side >= n ? 0 : tbl[side];`* gives `sltu v0; bnez; b; daddu s3, zero` (the `<` form
  gives `sltu at; beqz`); `int side` for a kept `lbu` byte (`u8` adds an `andi`).
- *`z = !(res != 0);`* gives `sltu v0, zero, s3; xori s0, v0, 1` (`res == 0` gives `xor; sltiu`).
- *A field reloaded right after a materialised bool*: `T1F2Bool on = *(volatile u8 *)&u->f48.x !=
  0;` with plain reads after it (func_001F2FE0).
- *A function declared in another header with `Unit88 *`*: write the body on `Unit88 *u` directly
  (a `T1F2U *u = (T1F2U *)arg;` local swaps the s registers, a `#define` view adds 3 insns;
  func_001F42B0).
- *Stack order*: locals declared earlier get higher addresses; a block-local temp is declared
  first to get the top slot (func_001F4C80).
- *Loop init order*: `for (v = &T1F2_UNIT[4], i = 4; ...)` puts the `addiu t1, 4` after the other
  set-up; loop-invariant fields go into locals before the loop in the original's register order
  (func_001F4F70).
- *A prototype's parameter type changes the caller* (batch 152): func_001F4A20's `u32 k` in
  include/tu_001F2180.h is what tu_00197AB0's func_00197E20 needs (an `int k` moved it to 95.2%).
  The owner unit does not include its own header (its view T1F2U is not Unit88).
- *One local reused for a later value* (0x1A60E0): `k = TBL->stg[k][0];` after k's own use gives
  the original's register (a second local `s` took a2 for a1).
- *An `int` return kept in v0 through a loop of calls* (0x1A3C40): `r = func_001A60E0(..)` in
  every arm and `return r;` keeps r in v0 and the guard's delay slot `daddu v0, zero, zero` (the
  calls' compare chain then avoids v0); without it that delay slot was the one bad insn.
- *A sparse switch on the loop counter* (0x1A3C40): the compare chain tests the cases in reverse
  source order, the bodies are laid out in source order; an enum-typed counter (`T1AStg k`) keeps
  the constant-init guard that an `int` drops.
- *Two pointer locals for two records* put the second base in a new register (t1); ONE pointer
  reused (`g = &T1A_BE(0)->g; ..; g = &T1A_BE(2)->g;`) gives the original's a3 (0x1A4460, 96.6% ->
  MATCH). A global read twice after `++g == N` reset: read it once into a local (`n =
  D_004E2FA8[0];`) for both the MIN and the `% 5` (90.5% -> 96.1%).
- *Not a lead any more* (batch 152, tu_0027C110): 0x284FB0's one-size-load form (x through a u32
  inline `1 == D_005C127F[0]`, z through an int inline `D_005C127F[0] == 1`) gives the shared load
  in 0x280960 / 0x285670 too, but there the scheduler moves the load (before ord[turn]) or a store
  (into the `bne` delay slot): 93.7% / 81.7%, below their 95.3% / 89.0%.

**tu_001A1EB0's large functions (batch 153; docs/notes/batch153.md)** - 0x1A32C0 and 0x1A2830
MATCH, 0x1A7580 / 0x1A2C50 parked, the save-copy siblings 0x1A6FD0 / 0x1A72A0 raised to 92.9% /
95.1%.
- *A copy into another part of the same object*: a destination that is a member of the same cast
  view (`T1ASnap *s = &GS->sn2;`) gives the original's strict load / store alternation in byte
  loops; a separate extern for it lets MWCC batch the loads (0x1A7580: 49% -> 70%).
- *Two loops over one constant-base view share the base*: the second loop's IV becomes a `daddu`
  copy. A direct member (`D_004DEAB0.pad2648[0x2DCF - 0x2648 + i]`) for one of them avoids it
  (0x1A7580: 70% -> 95.3%).
- *Not solved: `addu v1, GS, i; lbu 0x25AA(v1)` in an unrolled loop's remainder*: with an address
  constant base MWCC always puts the member offset into the index (`addiu a0, i, 0x25AA; addu
  a0, GS, a0`); only a pointer variable keeps it in the displacement, but stays a register. Three
  parked functions (0x1A6FD0 / 0x1A72A0 / 0x1A7580) wait on this one form.
- *Two flags set at the top, the later one numbered first*: `int st; int skip; ... skip = 0; st =
  0;` (statements, not initialisers) gave the original's a1 / a2 (0x1A32C0; every order with
  initialisers was 2 bad).
- *An array of one-int structs moved with `lwc1 / swc1`*: `typedef struct { int v; } K; K key[9];
  key[j + 1] = key[j];` (an int array: `lw / sw`); a `long` holder gives `dsll32 / dsra32`; an
  array one longer than used gives the larger frame (0x1A2830).
- *GcItem's kinds and values as two arrays*: `it->v[i]` / `it->v[8 + i]` compiled to other code
  (15%); a local view with `k[8]` / `v[8]` matched (0x1A2830).
- *The LCG: inline vs macro decides what comes before the seed store*: the seed update as an
  expression macro, a term written as an inline function call is computed before it, the same
  term as a macro or written out after it (0x1A2C50: 34% -> 76%). `n ? RAND % n : 0` for the
  zero test before a variable modulus.
- *An incomplete extern array reloaded every pass*: types.h's `int D_004E2F98[]` is hoisted out of
  a loop with pointer stores; read it through a sized view `(*(int (*)[4])D_004E2F98)[0]` (or
  `*(volatile int *)`) into a local to get the original's in-loop `lw %lo(D)` with the `lui`
  hoisted - no types.h change (0x1A2C50).
- *`v[i - 1 < 0 ? 0 : i - 1]`* gives `bgez t; ...; daddu t, zero, zero`; `MAX(i - 1, 0)` gives
  `blez; b` (0x1A2C50).

**tu_002E9440 and tu_00212E40 (batches 154 / 156 staging, promoted in batch 155;
docs/notes/batch154.md, batch156.md, batch155.md)** - the 3D sound layer above SeManager.c
(`Se3Work D_005C5E20`, one struct for the whole `.bss`) and the stage-object hit tests of a
moving point (`T212Hit` = types.h SecHit).
- *Counter read-modify-write through a base register while the test before it is folded*:
  `w = &D_005C5E20; if (D_005C5E20.voiceCur > 0) w->voiceCur--;` - the guard reads the global
  directly, the update goes through `w` (0x2E9440, 0x2E9ED0); allocators declare `Se3Work *w =
  &D_005C5E20;` and use `w` for everything except the guard (0x2E98B0, 0x2EA000).
- *Three floats out of a QVec in f0 / f1 / f2*: `z = v.z; y = v.y; x = v.x; o->px = x; o->py = y;
  o->pz = z;` (f32 locals); member-to-member copies colour them f2 / f1 / f0 (0x2E9C40).
- *Small switches compare in reverse case-label order, the bodies stay in source order*: `case
  0x403: ..; case 0x600: .. case 0x606:` gives 0x606 .. 0x600, 0x403 (0x2EA130); an if-chain
  inverts only the last compare.
- *The same inline in two variable orders*: a remap written k-first (`k = se & 0xFF; b = se >> 8`)
  and b-first swaps a1 / a0 - the unit has both (0x2EA880 vs 0x2EB560).
- *A cast view keeps the base in a register*: `q = (Se3Queue *)&D_0059AAB8;` for a load and a store
  of one member (`q = &D_0059AAB8` folds the load, 0x2EADC0).
- *`ok = 1; m = 1 << k; f = q->f28; if (f & m) ok = 0; else q->f28 = f | m;`* shares the constant
  1 between ok and the shift (0x2EADC0).
- *Byte at a fixed offset of a loop-invariant `u16 *`* gets a hoisted `addiu sN, sN, 8`: make the
  parameter a struct pointer (`T212Ent *e; e->f8`) and the load stays `lbu 8(s0)` (0x214090).
- *`addu` order of `q[i] + o->f5B + e->f8` where q[i] was tested before*: a `u8 k = q[i];` local
  (0x214090 / 0x2150D0). The same sum without the test (0x213E20, 92.2% after ~60 versions in batch
  156) matched in batch 155 with **two int locals of two definitions each**, loads first: `s =
  q[i]; m = e->f8; s = s + o->f5B; m = m + s; f(m % 4)` - k numbered first (a0), e->f8 next (v1),
  the f5B temp last (v0), and the separate statements stop MWCC from adding the two loads first
  (one expression `e->f8 + (s + o->f5B)` is reassociated to `(e8 + f5B) + s`; a once-assigned
  `m = e->f8` is folded and numbered as a temp). Single-definition locals never move colours.
- *Masked truth test of a u8 result* (`andi v1, v0, 0xFF; beqz`): `if (func_002081B0(id, 1) &
  0xFF)`; `(u8)` / a u8 local are folded away. *An unmasked compare / store of an asm callee's
  byte result*: declare the callee `int` locally, and cast where the unit masks (`(u8)f(..) == 2`).
- *A function-pointer table entry loaded above scratchpad stores* = a `const` table: `extern int
  (*const D_00399520[])(T212Hit *h);` (0x2133F0). `D[(u32)(i * 2)]` keeps `sll` + the full
  address per iteration (no pointer IV) where an `int` index strength-reduces (0x213630).
- *`bne; nop; b <epilogue + 4>; ld ra` for one return among direct `beq <epilogue>` returns*: that
  test is the last term of an `||` chain that returns (`if (!ok || .. || o->f66 == 0) return;`,
  0x215FC0).
- *Spill-slot and s-register order of uninitialised locals follow their declaration order*
  (`u8 k0; u8 k1;` → `sb 0xC0` / `0xD0`; `Eff *f; void *a;`; the cell scan `T212Cell *c; ObjNode
  *n; u8 i;`, 0x2166E0).
- *`beqz a0, T; ..; bnez a0, F; nop; T: b J; li t0, 1; F: li t0, 0`* (two branches on one value
  for a 0 / 1 flag) = `if (obj == 0 || obj == 0) first = 1; else first = 0;` - MWCC does not merge
  the repeated test; `switch (obj)` gives one branch, `first = (obj == 0 || ..)` other code
  (0x2EA910, batch 155).
- *`b J+4` with J's first instruction (`li a3, 1`) in the delay slot, for a switch's default*: the
  default does not have its own `ok = 1`; it shares the tail that another case reaches by `goto`
  (`case 2: ..; default: set: ok = 1; break;` with case 1 ending `goto set;`). A separate `default:
  ok = 1;` was dropped as redundant (a3 already held the compare constant 1) and left a `nop`
  (0x2EA910: 85.1% -> MATCH). The same shape may explain other "delay slot filled from the target"
  misses (§8).
- *A hoisted constant address takes the highest s-register* (0x2E94F0, batch 155: 48.5% ->
  MATCH): `Chara *c1 = &D_00484350[1];` (or an inline on `&D_00484350[1]`) is hoisted out of the
  loop and coloured above every function-level local, whatever the declaration order; the
  original had the loop's record pointer above it (`o` s3, c1 s2). Declaring `o` **block-local in
  the loop body** (`for (..) { Se3Obj *o; ..`) gave the original's s3 / s2. A pointer to the bit
  byte (`Se3B19C *c1 = (Se3B19C *)((u8 *)&D_00484350[1] + 0x19C); c1->b1`) gives `lb 0(s2)`
  with 0x7CC in the hoisted address (`Chara *` keeps `lb 0x19C`), and setting it in the for-init
  after i / v (`for (i = 0, v = .., c1 = ..; ..)`) put its `addiu` after v's `lui`.
- *A field the original loads twice with no store between*: read it the second time through a
  volatile (`switch (*(volatile int *)&v->se)`); a second access path
  (`D_005C5E20.voice[i].se`) makes a second IV instead (0x2E94F0).
- *Statement order decides colours of independent temporaries*: `p += o->f5C;` before `x = x *
  o->f60 / 100; y = ..` gave the original's a2 / t0 for f60 / f5C (the temp numbered later gets the
  lower register), and a global read at its two uses (`D_004E2F70[0] & 8`, `& 2`) instead of a
  `u32 f` local swapped f / v->f14 into the original's a3 / t0 (0x2E94F0).
- *tu_001A1EB0 0x1A2C50 (92.2% -> MATCH, batch 155), three levers*: (1) the 0 / 1 side select
  `bnez p, T; ..; b J; li k, 0; T: li k, 1` = an **enum** local set by if / else (`T1ASide s; if
  (p == 0) s = T1A_S0; else s = T1A_S1; be = &e[s];`) - an int / u8 / u32 is if-converted to
  `sltu`, a switch puts the default first; (2) **a fresh counter per loop** where the original's
  counter is above the loop's pointer IV: a reused `i` is a later web (numbered after the IV,
  lower register); `n` for one loop and `c` (declared before the flag `fl`) for the next gave
  the original's a3 / a2 and t0 / a2 / a3; (3) `addu t3, t3, t6` (draw + v) via a u32 local with
  two definitions: `t = rnd(..); t = t + v; x = (t + 4) / 2;` (one expression puts v first).
- *A callee's `u8` parameter costs the caller an `andi` that moves its scheduling even when the
  value is already a byte* (batch 155): tu_001D5740's parked func_001D5B10 (77.8%, batch 116) matched
  as written once func_002EB0E0 took the definition's `u32 obj` (include/tu_002E9440.h) instead of
  the local `u8 side`. When a parked caller's miss sits around an argument, check the callee's
  real parameter width first.
- *tu_0023C8C0 0x240230 (82.2% -> MATCH, batch 155): the shared-tail form for switches whose
  default does what the other cases' join does*. The original's `default:` sets the return value
  in a branch delay slot and joins the shared return (`b R; li v0, 1`): write `default: goto
  ret;` with `ret: return 1;` right after the switch (a `default: return 1;` copies a CSE'd 1 and
  adds a block). Two more levers of the same function: an empty `case 1: break;` where the
  original compares 1 before 0 (without it the case vanishes and the compare order shifts), and
  an if / else-if / else chain ending in `break` instead of an early `return 1` in the first arm
  (the early return made a later arm's `b` copy the return's `li v0, 1` into its delay slot and
  retarget past it - the original's `b; nop`). Then the bodies as before: 83.5% -> 91.1% ->
  99.3% -> MATCH in 7 runs.
- *A sibling unit's matched function is the template* (0x2406E0, batch 155, MATCH at the first
  run): the pre-battle draw is StatePreBattle.c's func_002345D0 with this menu's objects - the
  initialised address locals (`u8 *l = D_0059AA64;`, kept in s1 / s0 across the calls), the GS
  packet constants and store order, `x = f() || x;`, the two switches with the source case order
  of the jump table. The callees' prototypes are copied from their definitions (tu_002BBF00.c:
  u8 parameters fix the argument load order), the help-string pointers declared as StateConfig.c
  does (`extern char *const D_00389334[];`, used as `[0]`).
- *The same lever again: tu_0023C8C0 0x23C9A0 (0xD00, MATCH at the second run, batch 157)* is
  StatePreBattle.c's func_0022FB10 (the camera at each page) with this menu's page word and page
  call. Two things the twin did not carry over: **the case bodies come out in source order**, so
  the jump table tells nothing about it - here case 6 is written before case 5 (the original's
  body order, read off the asm); and a **store-order swap of two byte globals shows as MATCH\***
  with `inconsistent: D_0059AA77, D_0059AA78` - writing the 0x78 store first gave MATCH. The
  shared stage tables moved to types.h so both units read one declaration.
- *Small C units from a sibling's note go straight into the build* (batch 157): the rows
  tu_00241190 and tu_00243DB0 (two functions each: a class-0 routine and its dispatcher) matched
  first time from docs/notes/batch158.md's C, with the officer-kind macros (`t24xx_rand` /
  `t24xx_chance`) local to each unit. One constant register per value: a dispatcher's
  `func_00243600(e, 1)` reuses the a1 of the case compare, as in batch 158.

**tu_00211C00 and tu_002EC250 (batch 159 staging, promoted in batch 161; docs/notes/batch159.md,
batch161.md)** - the floor-height probes of a point (T211Hit = SecretsScene.c's HitObj; the box
and entry types shared with tu_00212E40.c through `include/tu_00212E40.h`) and a posed character
figure (T2ecObj, 0x270, the head of ModelSugo6.c's SgObjB).
- *A ternary inside an inline is not if / return*: `return t211_on(p, b) ? b->a.y : 0.0f;`
  materialised the flag differently; `if (t211_on(p, b)) return b->a.y; return 0.0f;` matched
  (0x2126F0 / 0x212BE0).
- *`(u8)m == 0` on a u8 built with `|=`* gives the original's `andi s0` copy (0x211EC0).
- *`q = f(x); k = q[j];` and `k = f(x)[j];` put the `addu` operands in opposite orders*
  (0x211EC0).
- *Inlines nested more than two deep become calls*: a box-loop inline that called `t211_flat`
  inside a scan made `t211_flat` a real `jal`; write that loop in place.
- *A static callee defined above its callers lets them keep a3 / v1 live across the call*
  (func_00211C00; as a global both callers drop to 53-59%) - the batch-80 rule again.
- *`x > 0x1A` and `x >= 0x1B` on a u8 in an `if`*: `>` gives `slti at; bnez at`, `>=` gives
  `slti v0; bnez v0` (0x2EC600).
- *`0.0f - prev` folds to `neg.s`*: pass the 0 as an inline parameter (the call gives `0.0f`) to
  keep the original's `sub.s f, f7, prev` with a shared `mtc1 zero, f7`.
- *An address the original computes again* (`ch * 0x150` twice): `D_0051F8A0[ch].o10` after
  `Model *md = &D_0051F8A0[ch].m[0]` is CSE'd onto md's index; a one-line inline returning the
  address keeps the second computation (0x2EC2D0).
- *For-increment order*: `for (i = 0, e = r->e[0]; i < 4; e++, i++)` puts `addiu i` before the
  `slti` and the pointer step in the delay slot; `i++, e++` reverses them.
- *A copied decoder in the style of its model*: 0x2EC600's key loop written like tu_00147B30's
  func_00147D80 (all locals at the top of the inline, u32 counter) moved it from 54% to 83%.
- `T *const a = (T *)D_u8array;` as a block local also works for a u8[] extern used through a
  cast: the `lui / addiu / lw 0` of the original.
- *The remainder of an unrolled byte loop over a cast view* (tu_001A1EB0's save-copy family,
  batch 161): the original's remainder is `addu a0, GS, i; lbu 0x25AA(a0)`, while `GS->f25AA[i]`,
  `((u8 *)GS + i)[0x25AA]`, `((u8 *)GS)[i + 0x25AA]` and every other expression on the constant
  base give `addiu a1, i, 0x25AA; addu a1, GS, a1; lbu 0(a1)` (MWCC puts the constant offset
  into the index when the base is an address constant; an inline copy loop taking `T1AGs *g` does
  the same - the argument is substituted first). **A pointer local per pass** keeps `GS + i` as
  one value: `p = (u8 *)GS + i; b->a[i] = p[0x25AA];` (or `t1a_p(i)[0x25AA]` with an inline
  returning `(u8 *)GS + i`) gives the original's shape and keeps the 8x unrolled IV; three parked
  functions went from 92.9-96.1% to 97.8-98.4%. Integer arithmetic (`*(u8 *)((u32)GS + i +
  0x25AA)`) and a two-definition `p` kill the IV (13%). Still open: one register swap in that
  remainder (the GS + i value takes the other one of two registers; no dest-local, inline or
  statement order moved it - notes of batch 161).
- *Two `return 1;` arms are not one `return 1;` after an if / else*: MWCC merges the shared return
  into one `li v0, 1` block (one instruction more, every later branch offset off by one); the
  original had `b <epilogue>; li v0, 1` in each arm (0x23D6A0, batch 161: 95.8% -> MATCH).
- *The other main page of tu_0023C8C0* (0x23D6A0, MATCH at the second run, batch 161) is the unit's
  own func_0023DDD0 without the two-pad wait: a matched sibling **in the same unit** is the
  template as much as a twin in another one. Its leave test `(*c == 6 && D_004E2F7C[0] != 1) ||
  (*c == 5 && D_004E2F7C[0] == 1)` is written out; as an inline returning the `||` it
  materialises a 0 / 1 flag (85%).

**tu_002F3C20 / tu_002F75C0 promoted, HorseModel.c's tail (batch 163; docs/notes/batch163.md)**
- *A table load the original schedules above an unrelated store* (the rand seed store
  `sw 0x15C` into the scratchpad before `lbu row[n]`): declare the table **const**
  (`extern const u8 D_00397FE0[][7];`) and read through a `const u8 *row = D[k];` local. MWCC
  may move a load of a const object across any store; a plain `u8` table keeps it after the
  store (0x2F8FC0: 97.1% with every spelling of the index -> MATCH). See also "Loads hoisted
  out of a loop ... need a const table" above. The declaring units may differ (tu_0020ABD0.c
  keeps `u8`): it is a per-unit view of .rodata.
- *The percent limit in a local before the roll*: `u32 n = row[1]; if (!(rand() % 100 < n))`
  (or an inline taking `n`); the limit read inside the comparison shifts the roll's temporaries
  by one register (0x2F7E80).
- *One tail for two arms that work on different entries* (cross-jumped `e->fBC |= ...;
  e->f78 = ...` after an officer arm on `t` and an else arm on `e`): reuse the parameter - walk
  the list with `for (e = e->f04; e; e = e->f04)` and set `e = t;` after it, so both arms end
  in the same statements on `e` (0x2F9430: 58% -> 96.9%; the rest was the QVec declaration
  order for the stack slots).
- *Look for a twin first*: 0x2F8220 / 0x2F8B30 (0x470 / 0x490 of VU0 and FPU code) are
  tu_0020ABD0.c's turn code with a sideways aim offset; with its clamp spelling
  (`c->m.f60 = 0.5235988f > c->m.f60 ? c->m.f60 : 0.5235988f;`) both matched in four runs.
  The 2-degree constant needs nine digits (`0.034906585f`; `0.03490658f` is one ulp lower).
- *A loop over a `T **m` parameter*: the indexed form `if (m[i]) f(m[i]);` gives the original's
  registers (counter s1, pointer IV s0); `m++` (or a pointer copy declared first) swaps s0 / s1
  (HorseModel.c 0x2F3AD0 / 0x2F3BC0).

**tu_00245B90 promoted, func_00247240 / func_002F5690 (batch 164; docs/notes/batch164.md;
the first five from batch 162's notes)**
- *A short literal the original keeps 8-aligned*: MWCC gives a `""` (any literal of 1-4 bytes) a
  4-aligned section; where the original's literal sits on an 8- / 16-aligned address right after
  an item that ends on a 4-byte boundary (here jtbl_00389BF0 ending 0x389C1C, `""` at 0x389C20),
  the build comes out 16 bytes short although `--data` says OK. A function-local `static const
  char s[16] = "";` (16-aligned, 16 zero bytes - splat's D_00389C20 was 16 bytes long) gives the
  original layout (func_002481A0; `[8]` would do too). `--data` lists it as `s$NNN`.
- *Nested `if`s that all end in the epilogue are one `||` chain*: `if (g->flags & 1) { u = ..;
  if (u != NULL) { if (!ok(u)) return; ...` gave `beqz ok, epilogue`; the original's
  `bnez ok, L; nop; b epilogue+4; ld ra` is the last operand of `if (!(g->flags & 1) || (u =
  g->u[0]) == NULL || !ok(u)) return;` (the assignment inside the chain is fine). With it the
  switch's `default: return;` also got the original's unfilled `b epilogue; nop` by itself
  (0x247240: 95.9% -> MATCH; batch 162's `goto out` forms were 92.4%). The batch 56 / 127 rule
  again - look for it whenever a nested early exit differs.
- *Arguments evaluated into locals in load order* (0x246080): when the original loads a call's
  arguments in an order the expression does not give, put each in its own local in that order;
  an `int` local passed to a `u8` parameter gives the caller's `andi 0xFF` in the jal delay slot.
- *A bool helper with one exit evaluates its arguments first*: `if (flag) r = 0; else { call;
  r = 1; } return r;` computes the call's argument (a roll) before the flag test; with two
  `return`s it moves into the else branch (`t245_say`, six callers).
- *A compare assigned to an enum bool stays a value*: `T245Bool h = x != 0x184; if (h !=
  T245_FALSE)` gives `xori; sltu; beqz` (an int local is folded into a `beq`); set by if / else
  it gives the branchy 0 / 1 (the test's sense picks the fall-through value).
- *u8 to float through `(int)`*: `5000.0f * (int)c.x` gives `mtc1; cvt.s.w`; the bare u8 is
  converted as unsigned (`bltz` fix-up, 25 more instructions).
- *Case order = layout order*: the jump table does not show the source order of the cases, the
  layout of the case bodies does (0x247760: 7/8, 0xB..0xE, 9/0xA, 0xF..0x11).
- *Packet steps as inlines whose arguments are evaluated before the stores* (0x2F5690, 0x5B0
  VU0, MATCH at the sixth run): a GS / VIF packet written word by word shows `*p++` (one
  `addiu` per word in a chain, the stores on the base) - but where the original computes a
  stored value **before** the first store of its group (`&s->f50[k]` before the 0x30000014 tag
  word; the 64-bit GIF tag's `dsll32` right after the shared `lui 0x1000`) the group is an
  inline `t2f3_ref(p, tag, addr) { *p++ = tag; *p++ = addr; *p++ = 0; *p++ = 0; return p; }` /
  `t2f3_ad(u64 *q, u64 d, u64 a) { *q++ = d; *q++ = a; return q; }`. The u64 pairs only matched
  as `p = (u32 *)t2f3_ad((u64 *)p, d, a);` on the one u32 pointer (a separate `u64 *q`
  variable put the pointer of the header in s1 instead of s2: 92.6%). A `.data` u64 read with
  `lui / ld %lo` needs `extern u64 D_X[];` (a scalar u64 extern is gp-relative).
- *Three vector copies into the packet with the stores on the walking pointer* (`addiu v1;
  sq a2, 0(v1); addiu a1, v1, 0x10; sq a2, 0(a1)`): `v = (QVec *)p; vu0CopyVector(v++, a);
  vu0CopyVector(v++, &D_00377170); vu0CopyVector(v++, b); p = (u32 *)v;` - a struct copy or
  `*(QVec *)p = *a; p += 4;` puts the stores at s2 offsets (vu0.h: an `lq / sq $a2` pair is always
  vu0CopyVector).
- *A float field the original reads with the member offset in the `lwc1`*
  (`D_005E0B80[s->f5C].f28[c]`: `lwc1 0x28(a0)`): the cast view
  `((T2F3Rec *)&D_005E0B80)[s->f5C].f28[c]` (the direct index folds 0x28 into `%lo`).
- *Float values stored from integer registers, a float local in stack memory* (`lw s4, 0x5C(sp);
  sw s4, 0x40(t9)` next to `lwc1 / add.s / swc1 0x5C(sp)`; constants as `lui; dsll32; dsra32`
  or `sw $zero`): integer copies of scalar f32 locals, `*(int *)&s->v[0].p[0] = *(int *)&x0;`.
  Taking the address keeps x0 in memory, the local that is never changed is forwarded as an int
  constant (the sign extension), and `*(int *)&dst = 0x3F800000;` gives `sw a0` for a 1.0 that
  the float form takes from an FPU register. A local array or union of the floats is promoted to
  FPU registers instead (0x2F4000: 22.8% -> 90.0%, parked on the colouring of two hoisted float
  constants - the same left-over as 0x2F3C20).

**Hoisted float constants, the scalar-assignment order, later webs (batch 165;
docs/notes/batch165.md)**
- *Hoisted float constants are numbered in evaluation order* (Sethi-Ullman: the operand that
  needs more registers first), and the later-numbered value takes the lower FPR. For
  `128 * (b + (a - x / 100))` that is 100, a, b, 128; the original had 128 before b because the
  random part was a real variable: `r = a - (f32)(int)(rand % 25) / 100.0f; c = (int)(128.0f *
  (b + r));` - with `r` assigned **twice or more** (three times in a row, or once per switch
  arm). A local assigned once is folded back (a block-local `f32 r = ...`, an inline returning
  it: no change). tu_002F3C20 0x2F3C20 81.6% / 0x2F4000 90.0% -> MATCH.
- *A divisor and powers in the original's FPRs* (a key interpolation `(t - prev) / (s[0] -
  prev)` then a cubic): write the divisor first in its own local (`d = s[0] - prev; u = (t -
  prev) / d;`) and the powers as expressions (`s[1] * (u * (u * u)) + s[2] * (u * u)`), not as a
  `u2 = u * u` local (0x2EC600: 83.2% -> 88.8%, every FPR right). func_00147D80, the matched
  twin, has the u2 local - a twin is a hint, not the form.
- *The record pointer as a local first* (0x2F8690, 93.9% -> MATCH): where the original loads
  `e->f68` before the table row's address (`lw t0, 0x68(s0)` before `lui / addiu` of the
  table), `UBaseRec *u = e->f68; const u8 *row = D_X[e->f7B]; ... if (u - D_REC[0] == 0x22F)`.
  The index as an `int` local first, a ternary or a switch are 85-91%.
- *A scalar assignment numbers the right side before the left side's address*: `b[i] = GS[i]`
  always gives the byte's load the higher number. Where the original has the destination
  address first (in the higher register - tu_001A1EB0 0x1A6FD0 / 0x1A72A0 / 0x1A7580, the
  remainder of a byte loop unrolled by 4), a 1-byte struct or union copy (`*(S1 *)&b[i] = *(S1
  *)&GS[i]`) numbers the left side first and gives that remainder exactly - but it also changes
  which pointer the unrolled main loop strength-reduces (81-87 instructions for the original's
  67). Solved in batch 326: the members themselves are arrays of a 1-byte struct (last entries of this file).
- *A later web through reusing a pointer variable* (0x2EC2D0, 93.0% -> MATCH): the weapon
  loop's entry pointer must be numbered after everything (it took the lower register of a
  pair). `e = (T2ecWe *)&D_0051F8A0[ch].m[0]; func_001499F0(.., (Model *)e, 0);` - the same
  variable used before the loop for a value live across a call - then `for (i = 0, e = r->e[0];
  i < 4; i++, e++)`: the loop's `e` is a second web, numbered late. A separate block local for
  the first value keeps one web per variable and the old colouring.

**Promotions, a jump-table check, fade divisions, flag rereads (batch 167;
docs/notes/batch167.md)**
- *A switch's case bodies are laid out in source order*, and the jump table holds their
  addresses. A switch written in another case order can give the same instructions and
  still a wrong `.rodata` table (tu_00204B00 0x207F70: the harness said MATCH, the full build
  failed at jtbl_0037BBB0 + 4). Write the cases in the order of the bodies in the asm (here 7,
  1..6, 9). `mwcc_try.py --data` now checks the code pointers in data against the tagged
  functions and prints `data DIFF ... code pointer(s) aim elsewhere (jump table: case bodies
  in another order?)`.
- *`nop; nop` in front of a `div.s` that is a branch target* (0x206E40 94.0%, 0x2070E0 95.8%
  -> MATCH): one float local through the whole fade, `a = d / lim; a = 1.0f - a; a =
  t204_fmin(1.0f, 4.0f * a);`. `a = t204_fmin(1.0f, 4.0f * (1.0f - d / lim))`, a separate
  temporary, `a = 1 - d / lim` (two statements; enough at 0x206E40, not at 0x2070E0) and the
  pragma sweep do not give the two nops.
- *A flag the original reads twice*: `if (*(volatile u32 *)D_004E2F70 & 2)` for the second
  test (0x2513E0): the reread, and the copies after it read the slots back from memory, as
  the original does. The first test stays a plain read.
- *A load order pinned inside a macro argument*: `SCE_GS_SET_XYZ(p.x, *(volatile int *)&p.y,
  p.z)` gave the original's y-first loads (0x2526C0 / 0x252AB0 / 0x252D60, one class, 88% ->
  MATCH).
- *An argument's type picks the register*: `func_001FCA30(id, SPR(u32, 0x88C))` for a u32
  parameter (0x2073E0, v0 / v1 swap -> MATCH).
- *Locals in the reverse order of the original's registers* (the brief's numbering rule,
  first try right): 0x2513E0's `int i; int j; int best; int n;` for t4 / t3 / t2 / t1, and
  `if (n <= i)` for `slt at; bnez at` (`i >= n` gives `slt a3`).
- *A global block through its member, not a pointer local* (0x253AD0 77.8% -> MATCH): the
  original recomputes `lui / addiu D_00583100` in the loop: `D_00583100.buf[SPR(int,
  0x150)]`; and a per-iteration pointer as `&D_004C4130[i]`, not a walking `pc++` (which took
  the loop's last delay slot).
- *One object for two views stops a load moving above a store* (0x254940, 91.8% -> 98.0%):
  `typedef struct { T250Hud h; T250St st; } T250HudSt; T250St *const s = &((T250HudSt
  *)&D_00583100)->st;` - the state (D_005833E8) and the HUD block then alias.
- *promote.py knows only the `/* func: asm */` and `asm -- PARKED` placeholders*: a staging
  file with `/* func: asm -- not tried (...) */` is refused; write the reason on its own
  comment line first.

**Large functions of tu_002F9D10, prototype warnings (batch 169; docs/notes/batch169.md)**
- *A twin elsewhere in src/ first*: 0x2FDD20 is ScenePreBattle.c func_002DAAA0's kind switch,
  0x2FB0F0 is tu_002BBF00.c func_002BCC40's slide (`s = (i == sel) ? 1.0f : 0.45f; a = 128.0f
  * s; v = X0 + (q->x - X0) / 10.0f * (f32)(frame - i * 2); v = (q->x > v) ? v : q->x;`). Here
  the original subtracts the negative start (`sub.s` with -296.0f: `q->x - -296.0f`, not
  `296.0f + q->x`, which gives `add.s`).
- *A byte of an int element, read through a cast* (0x2FD460: the list length in the low byte
  of `l[26]`): `*(u8 *)&l[26]` keeps the offset in the `lbu`; a struct member or
  `((u8 *)l)[0x68]` hoists `l + 0x68` into a register (91.8%).
- *A constant written as a block local changes the schedule*: `int y0 = 0xBD;` and
  `T2F9_SY(y0)` / `T2F9_SY(ti->h + y0)` instead of the literal (0x2FB0F0, 91.6% -> MATCH: with
  the literal the y half of the XYZ word was scheduled first and the registers of the RGBAQ /
  UV words moved). The same local in a sprite macro (`int y0 = y;`) swapped the operands of
  the XYZ `or`s back (0x2FE570, 96.7% -> 98.8%).
- *An expression written inline gets its own register; a named local takes another's*
  (0x2FBC70: the bottom row's `sy + h - 8` / `sy + h` written out; a local for it took sy's
  register, 97.8%).
- *A u8 alpha that the original sign-extends* (`dsll32 / dsra32` before the `<< 24`): pass
  `(int)a` to SCE_GS_SET_RGBAQ (0x2FE570, 78.9% -> 96.7%).
- *A second loop counter for a later loop*: 0x2FE570's last loop as `for (j = 0; j < 4; j++)`
  with its own `int j` (with the shared `i` the counter and the y IV swap s0 / s1).
- *The loop guarded twice* (batch 62's form) and *the pack's entry table hoisted* (PB_ENT,
  here `T2F9_ENT(b)`) together in 0x2FB0F0; a body-local `CpEnt *e = b->e` hoisted it before
  the other invariant (`sel`), the cast form after it, as in the original.
- *A packet pointer kept in a register*: 0x2FDD20's second sprite through `q = p[1]; q[4] =
  ...` (the original keeps p[1] in a register; `p[1][k]` reloads it from the stack, 88.3%);
  the locals declared `a, r, tt, p` give the original's 0x100 frame (another order 0xF0).
- *Calls without a prototype* (`tools/mwcc_try.py`, batch 169): each compile also runs once
  with `-requireprotos` (the code does not change on any of the 93 units) and prints
  `WARNING: call without a prototype (MWCC -requireprotos): line N name, ...`; and
  `WARNING: undefined symbol(s) no game symbol has ...`
  for an undefined name that no game symbol in config/symbol_addrs.txt has (a typo). Warnings
  never change the exit code; `tools/harness_all.py` lists them as `WARN <file> ...`,
  `tools/verify.sh` shows the first five. `MWCC_TRY_NOPROTO=1` skips the extra compile. The
  seven implicit calls it found got prototypes (StgTexture.h `func_001FD2A0`, sc_ctrl.h
  `func_00185E20`, SecretsScene.h `func_001FA580` / `func_001FA5D0`, tu_0020ABD0.c, Stage.c,
  SceneCharaSel.c, tu_0023C8C0.c through tu_001D5740.h); nothing moved.

**tu_002ED2E0 promoted, the large functions of tu_00250FD0 (batch 171; docs/notes/batch171.md)**
- *A u16 table word converted to float*: `(f32)(int)r[0]` gives the plain `mtc1; cvt.s.w`; a
  bare `(f32)` of the u16 gives the unsigned-conversion branch (0x2515F0 / 0x251A80).
- *A loaded value times a constant, the two registers swapped* (`lwc1 $f1, h; lui 0.3 ->
  $f0; mul.s $f12, $f0, $f1`; ours had the load in $f0): read the value into a float local
  first, `f32 hy = c->f114->f80.y; f32 base = 0.3f * hy;` (0x251A80 MATCH, 0x252FC0 94.8 ->
  97.0%). `y * 0.3f`, a statement instead of an initialiser or a local declared before the
  buffer pointer did not do it.
- *A float constant used twice in another register* (0x252FC0 case 1: the original's 1.0 of
  `r = 1.0f - k; sc = 1.0f + r;` in $f3, ours $f1): it interferes with the 30.0 of
  `h = base - 30.0f * r` only when h is computed before `sc = 1.0f + r` (order k, r, h, al,
  sc: MATCH).
- *A static callee keeps FPU registers live too*: 0x251A80 keeps x, y and five constants in
  $f0..$f12 across its two calls of func_00251560; with the callee global they went to
  $f20..$f24 with spills (29 -> 48% from `static` alone). The rule of batch 80 / 81 holds for
  float registers.
- *An address with a constant member offset*: write `&b->item[i].c[j]` in full - a local
  `it = &b->item[i]` folds the member offset into the base (0x2515F0, 74.8%); in an else
  branch's clearing loop take `q = &b->item[i].c[j]` too (a direct member store recomputes and
  spills the base).
- *The rgbaq inside the loop, not a `col` local before it*: a hoisted invariant is numbered
  after the loop counter (0x251A80: col in t7, j in t6 only with the expression in the loop).
- *A `y` volatile read for the first XYZ word* (the original loads y, z, x there; the last word
  plain z, y, x): `SCE_GS_SET_XYZ(p.x, *(volatile int *)&p.y, p.z)` (0x252FC0, 78 -> 89.8%).
- *An update after the FTOI4*: `x0 = x0 + 64.0f * sc;` written after `vu0FTOI4Vector`; before
  it MWCC CSEs the two `64 * sc` (mul.s + add.s where the original has two madd.s).
- *The camera ApplyMatrix with `tp = &t`* (0x205150): with `&t` MWCC forms the matrix pointer
  first (a0) and &t in v1; a pointer local assigned just before gives the original's order.
- *A product in steps*: `col = t.z - cam.y; col = col * cam.x;` keeps the difference as the
  first operand of the `mul.s`; one expression gives it swapped (either source order).
- *Packet fields read into locals before the first store* (0x2FF940, the chosen button: four
  `%hi/%lo` bases, all four loads before the RGBAQ store): `int h = e.h; int v = e.v; int x =
  e.x; int y = e.y;` then the stores, y scaled at the XYZ words. A u8 index (`s[0]`) read once
  after the packet call (`k = s[0]` in the macro); with `D_0038F9E0[s[0]].f` each field
  rereads s[0] after the u64 stores.
- Parked with these leads: 0x205150 96.2% (three float registers in another order), 0x2FF940
  83.1% (the field read order of its loop's packets).

**tu_00343F40 / tu_00342260 promoted (batch 173; their idioms from batch 174,
docs/notes/batch174.md and batch173.md)**
- *Per-function position tables are initialised local arrays*: `f32 tx[9] = {...}; int tk[9]
  = {...};` give the original's per-element `lwc1 / swc1` (`lw / sw`) copies from a `.data`
  template; an extern struct copy gives `lq / sq`, explicit element copies schedule otherwise.
  The C object then emits the templates (MWCC names them `@NNN`, 16-aligned: 0x24-byte
  templates 0x30 apart, as in the original), so the unit needs the `.data` column - and every
  user of the row must be C. tu_00343F40's whole row 0x36F610-0x36FA90 comes from C this way;
  sha1 OK at the first build.
- *A reload after pointer stores*: `*(volatile u32 *)D_004E2F70 & 2` (the plain read is
  CSE'd; ScenePreBattle.c does the same).
- *`addu base, index` instead of `addu index, base`*: `t[i].x` gives index-first; a
  pointer-returning accessor inline `static inline T343XZ *t343_pt(T343XZ *t, u32 j) { return
  &t[j]; }` gives the original's base-first (`(t + i)->x` and `i[t]` stay index-first).
- *A clamp inside the call argument*: `f(i, (u32)n < lim - v ? n : lim - v);` gives `subu;
  sltu at; beqz` + `b`; the if-form clamp before the call gives `sltu v0; bnez`.
- *A two-step array index*: `row = (cz - 0x1F) * 3; col = ...; row += col; m->g[p].a[row] =
  1;` (one expression schedules the add and the 1 differently, 87.7%).
- *Two global stores at a function's end in reverse*: the original stores `D_004E2F80 = 4`
  before `D_004E2F70 |= ...`; the source writes the `|=` first.
- *Callee arguments read off the caller's registers*: a byte loaded into $a0 just before a
  `jal` to an asm function is its argument; a parameter left in $a0 over a test is passed on
  too - confirm with the callee's entry (`daddu s2, a0`).
- *Early-return range guard*: `if (k >= 0xA7 || k < 0) return;` gives `slti; beqz exit; bgez
  body; b exit` (the `&&` body form gives `bltz`).
- *A struct global's address kept in a register*: the cast view `(T *)(u8 *)&G` keeps `lui;
  addiu a0; lw 0(a0); lw 4(a0)` (a plain `&G` pointer local folds both into `%lo`).
- *`tools/rodata_range.py` stops when `asm/` lacks a tagged function* (batch 173): its "no
  .rodata" for staging/tu_00343F40.c in batch 174 came from a run while another agent's
  configure.py was rewriting `asm/`; the tool now says so instead of answering.
- *Locals take frame slots from the top down* (batch 173, func_003423D0): MWCC gives the first
  declared local the highest stack address; declare the arrays / vectors in the order of the
  original's frame offsets, highest first.
- *A two-definition local pins an address's evaluation* (func_00342260): `p = (u8
  *)&D_004C4130[side]; p += 0x1C0; vu0CopyVector(&e, p);` let `&e` take $a0 for the copy and
  the call after it (one expression: 93.4%).
- *`!(x <= w)` for `c.le.s; bc1t`*: a clip test `x < -w || !(x <= w)` (`w < x` gives `c.lt.s;
  bc1f`).
- *A pointer step copied into both arms*: `p += 12` written in both branches of an if / else
  (after the if MWCC does not duplicate it, the original has it in both).
- *Pointer locals for strength reduction*: `vq = quad[j]; tp = tbl[0];` stepped at the end of
  the inner loop where the `&quad[j][k]` index form was not reduced; their declaration order
  (after the other locals) sets their registers.
- *An inline's flag parameter tested after its initialised locals* (func_00344C00): the
  original sets up a call's pointers / counters before testing a flag that came from the
  caller (`t343_mark(1, x, D_004E2F70[0] & 2)` with `if (on)` inside).
- *`a[(int)i]` keeps one array out of strength reduction*: with `u32 i` the cast recomputes
  i * 0x48 each pass while the other array indexed by i stays a pointer IV.
- *Packet words in groups* (func_002EF6A0, 0x670): a 3-part gradient bar matched with the
  four RGBAQ, then the four UV, then the four XYZ of each sprite packet written in groups
  (per vertex: 20%), as func_002EF1D0's grouped order.
- *`m = n > 8 ? 8 : n`* (func_002F2AC0): `n < 9 ? n : 8` swaps the arms of `slti; bnez`.

**tu_0025CDA0 promoted (batch 175; its idioms from batch 176, docs/notes/batch176.md)**
- *rand without the `& 0xFFFF`* (0x25D2A0): `(rand() & 0x1F) + 1` with an LCG inline that
  returns `SPR >> 16` gives the single `andi 0x1F`; a rand returning `(x >> 16) & 0xFFFF` keeps
  both `andi`s (the "LCG bit without the 0xFFFF mask" rule above, for a mask other than 1).
- *A float min with `c.le.s` + `bc1t`*: `m = (h0 > h) ? h : h0;` and `if (m > h) m = h;` give
  the original's compare and branch sense; `<=` / `!(m <= h)` give `c.lt.s` / `bc1f` with the
  arms swapped.
- *Two pointer fields of a stack record stored in reverse*: `ray.b = b; ray.a = a;` (against
  the field order) put the `sw` of a after the rand's `addiu` - the last 4 bad of 117.
- *An 8-byte `.data` value read with `lui` / `ld`*: declare it as an array (`extern u64
  D_00368C18[]`, read `[0]`); a `u64` scalar extern is read through `$gp`.
- *An index read back from a field just stored* (0x25ED70): `s->f04 = 0; f(&s->e[0],
  &D_0036C750[s->f04], ...); s->f04 = 1; ...` gives `daddu v1, zero, zero; sll` for 0 and
  `daddiu a1, zero, 0x10` for 1 - the forwarded constant stays an unfolded register (extends the
  0x1E37F0 `daddiu` rule above).
- *Open*: MWCC unrolls a 2-trip loop with 4 float copies in its body but keeps it rolled with
  8 (int / u32 / u8 / s16 counters, for / do, an inline or written out, the pragma sweep); the
  original's 8-copy camera save in func_0025ED70 is unrolled.
- *A static C callee also changes the code before the call* (batch 175, func_0025E710): the
  caller's eight float copies right before `jal func_0025CDC0` kept out of `$v0` in the original
  and used it here (51.6%, 5 spellings and the pragma sweep in batch 176); making the callee
  `static` (C, defined above) matched the plain form at once. When a caller's temporaries avoid
  a register for no visible reason and its callee is a C function of the unit, make the callee
  static first (check it has no caller outside the unit: `tools/users.py`).
- *A vector copy through the previous call's argument register* (func_0025E8B0): `daddu v0, a3;
  lq a2, 0(v0); sq a2, 0(v1)` after a call whose 4th argument was `&c->f40` is `vu0CopyVector(&pos,
  &c->f40)` with that callee static (the address survives in `$a3`); `pos = c->f40` gives `lq
  0x40(s2)`.
- *A store pushed into a branch's delay slot behind a load*: `e = D_00378000[ch]; SPR(int, 0xD60)
  = 0; if (e)` - the flag read as its own statement before the store (a plain local was enough
  here; a volatile read gave the same).
- *A struct copy in one arm and member copies in the other* (func_0025E8B0's key pick): `if (k)
  key = *k; else t25c_kcpy(&key, &D_005BDC00);` - the arm from a pointer groups the loads 4 / 4,
  the arm from the global interleaves them; a struct copy from the global gives `ld` / `sd`.
- *`p ? p->f1C : 0x3E` repeated in an `||` chain* (`lw; beqz; b; lbu` then `andi 0xFF` per test,
  func_0025D680): an inline with an if/else into a `u8` local and `return k;` - the ternary form
  keeps an extra register copy (94.6%).
- *Six loads from a `.bss` key through one `addiu` base* (func_0025D680's fallback): a block-local
  cast view `T25CKey *k = (T25CKey *)(u8 *)&D_005BDC20;` (or `f32 *`); `&D_005BDC20[0]` passed to
  an inline folds into six `lui` / `%lo` pairs (95.8%). Same rule as the struct-global entry above.
- *Open: the s-register numbering of func_0025E070* (parked 81.2%): the four s-registers of
  s / k / fl / c permuted; c = s->p28 is numbered last whatever the declaration order, and c left
  unassigned (an invalid probe) gives the original's order. See docs/notes/batch175.md.
  **Solved in batch 177**: see the next block.

**Static callees in bulk, a pointer local defined late (batch 177; docs/notes/batch177.md)**
- *Static same-unit callees, all units at once*: `tools/static_scan.py [UNIT ...]` lists the
  global C functions no other unit references (asm callers incl. asm/matchings, a `.word` in any
  data file, a use in another src/ or staging/ file); `tools/make_static.py src/<Unit>.c func_X
  ...` makes them static (definition + same-file prototypes). 630 of 650 candidates in 51 units
  became static with every matched function unchanged; tu_0024EDC0 func_00250690 (46.8%, "the
  original never uses $v0 outside the call") matched from that alone. Check each unit with
  `mwcc_try.py --data` and `tools/check_parked.py nonmatching/<unit>`; a matched caller or a
  parked function that gets worse means the callee stays global (16 cases: StateBattle
  func_001D8950 / func_001DAA90, cmnparts func_001B2600 / 2820, tu_00147B30 func_00147FB0 / 8000 /
  8080 / 8830 / 88B0, tu_001A1EB0 func_001A1EB0 / 2790 / 27E0 / 4990 / 4A30, tu_001DB650
  func_001DBBF0, tu_00236970 func_00238340). A function a shared header declares is left global.
  Definitions are never moved (address order): a static callee only helps callers below it.
- *A pointer local defined after a test that reads the same field* (func_0025E070, 81.2% ->
  MATCH): `side = s->p28->f14E; if (side == 0) fl = 0x40; else fl = 0x80; c = s->p28;` (or `c`
  assigned twice: before and after the test) gives the original's s-registers (s = s0, k = s1,
  fl = s2, c = s3). With `c = s->p28; side = c->f14E;` first, the four were permuted; declaration
  order (all 24), volatile, `register`, inlines and the pragma sweep had not moved it. Try this
  when a parked function's only miss is a permutation of s-registers and it starts with `p =
  s->field`.
- *Two values stored through pointer parameters of an inline* (tu_001E2F60 func_001E4C10, 99.7%
  -> MATCH): the original forms `&e->fF4[k]` index-first (`addu a0, k*2, e`) and loads the
  second value after it. An accessor inline returning the address gives base-first; the direct
  `e->fF4[k] = a` loses the u16 re-mask. `static inline void f(E2Ev *e, u16 k, u16 *pa, u16 *pb)
  { e->fF4[k] = *pa; e->f134[k] = *pb; }` called as `f(e, k, &a, &b)` (or with `a` by value,
  `&b`) gives both.
- *`mula` order of a two-product sum*: MWCC puts the second product into `mula` first - write
  `v * (1.0f - w) + v1 * w` for the original's `mula v1, w; madd v, 1-w` (func_0014DDB0, parked).
- *A clamp that reuses one saved register* (func_001E9A80, parked 85.2%): an int `a =
  E2_SET->f18[k]; ...; fr = fr < lim ? fr : lim` (ternary into the call's result) keeps one s
  register as the original; `if (fr >= lim) fr = lim` with a u16 `a` takes two (+11 points).
- *A probe struct's field passed as a separate pointer*: a stack argument at `sp + 0xB0` inside a
  0x40 local at `sp + 0x80` is a field of that local (E2Gnd.f30, the ground normal), not a third
  local - the frame size and the extra local's place tell.

**tu_00346AD0 / tu_00348540 promoted (batch 179; their idioms from batch 178, docs/notes/batch178.md)**
- *`% 0xFFFF` of a rand in a loop gives `and` with a register and the divide check* (`bnez;
  divu; break 7` - only 0x346AF0 / 0x348540 in the game): `(seed >> 16) & 0xFFFF` then
  `% 0xFFFF` inside the loop; MWCC keeps 0xFFFF in one register for both and loses the "divisor
  is not zero" fact. A single roll in a small function gives `andi` and no check.
- *A pointer increment in a vu0 copy's argument vs as a statement*: `vu0CopyVector(v++, src)` =
  "old pointer copied to another register, pointer stepped, then lq / sq" (func_00349060 /
  func_00349260); an `addiu` of the pointer after the copy = `m++;` as its own statement
  (func_00347D90; MotionManager.c has the in-argument form).
- *A block-local pointer for a loop's table entry* (`QVec *o = &D_0039C818[i]; vu0ScaleVector(&t,
  o, f);`) fixed which of a0 / a1 hold the stack addresses and the loop registers (func_00347E30).
- *An inline's arguments are computed before its body*: a DMA-tag inline `t346_dma(w0, w1)` puts
  the address computation (with its SPR 0x150 read) before the SPR 0x158 read; the PKTDMA macro
  reads 0x158 first (func_00347E30, func_003492C0).
- *A field of a fixed global record read in a loop*: `((T *)D_004C4130)->eye.y` hoists the whole
  address (`lui` + `addiu`); the original hoists only the `lui` and loads `%lo(D_004C42F4)` -
  declare the asm's own label `extern f32 D_004C42F4[]` (parked func_00348540).
- *A 0x30-stride packet array is not strength-reduced as `q->e[i]`* (sll / addu per store); a
  record pointer stepped per iteration gives the original's IV (func_00348540).
- *Float constants of a roll*: `(r / 65535.0f) * (rand() % 0xFFFF) - 0.5f * r` inline and the
  pre-folded `(1000.0f / 65535.0f) * ... - 500.0f` are the same source shape.
- *Callee headers of a promoted pair*: the four entry points of each weather system went from
  tu_00342260.c's and StgAmbient.c's local lists into `include/tu_00346AD0.h` /
  `include/tu_00348540.h`; func_003433F0 returns `f32` (`return func_001FA700(p);` - the same
  code as the `void` form, its callers use `$f0`).
- *Wrap bounds from a loop-invariant vector* (batch 179, func_00347600 / func_00348A30, the
  snow / rain step): `if (p->a.x < x0) p->a.x += r; else if (!(p->a.x <= x1)) p->a.x -= r;` with
  `x0 = d.x - h; x1 = d.x + h; z0 = ...; z1 = ...` assigned as locals before the loop gives the
  original's FPRs (f4 / f3 / f2 / f1 with the hoisted `y - 1200.0f` above them in f6); the
  bounds written inline are hoisted by MWCC too but numbered after the other invariants (77%).
- *A clamp stored twice* (`sw` before the test in the delay slot, `sw` again at the join after
  `li` / `mov.s`): `x = (x > k) ? k : x;` (`sltiu 0x79; bnez` for k = 120, `c.le.s x, k; bc1t`
  for floats); `MIN(x, k)` gives `sltiu 0x78; beqz`. A float test `c.le.s 50, d; bc1t` is
  `if (50.0f > d)`. Two int fields compared with the second loaded first: `p->f28 > p->f2C`.
- *Solved (an `if (0)` block, end of this file): a loop's entry `b` filled from its target* (func_00346ED0): the original
  copies the loop test (`slti t3, s0, 8`) into the delay slot of the `b` to the bottom test;
  ours leaves a `nop`. `#pragma opt_returnloopdepthinstatementvalue on` (function-level; the only
  sweep setting that moves it) fills both such slots but drops the `nop` the original keeps
  before another loop's test label.
- *A static callee changes the caller's registers* (batch 179): MWCC knows which caller-saved
  registers a static function defined earlier in the file uses, so the code after a call to it
  may pick another temporary (tu_001DEA00 func_001DF190: v1 instead of v0 after the call to
  func_001DEA00 - 88.6% -> MATCH by the `static` alone). The other way round too: func_001F9580
  static breaks its caller func_001F9680 (tu_001F6F20), func_00343B00 static breaks
  func_00343BA0 (RelayCamera). So: run `tools/static_scan.py` before working a unit, and when a
  parked diff is a temporary register right after a call, check the callee's linkage first.
- *Two values whose s-registers are swapped and nothing else* (k in t0 against the result
  local, tu_00161620 func_00161920): `#pragma push` / `#pragma opt_returnloopdepthinstatementvalue
  on` / ... / `#pragma pop` around the function swapped them (no spelling did); with it the
  epilogue's f20 restore moved one slot, fixed by one `return` at the end instead of an early
  `return` (the epilogue then a block of its own).

**tu_0033BE60 finished to 19 of 23 (batch 181; docs/notes/batch181.md)**
- *A route / list loop the original indexes afresh* (`lui; addiu; addu k` inside the loop, no
  pointer IV): an `int` counter with a cast index, `T33_GAME->f30EA[(u32)k]`, keeps MWCC from
  strength-reducing it (func_0033D680 74.5% -> 90.4%; a block-local `u32 r` with `[(int)r]`
  works too but takes its own register). The guide's older `a[(int)i]` with `u32 i` (line ~5101)
  is the same effect.
- *An early `if (x < p) return 1; return 0;` becomes `sltu v0`* (if-converted, 3 insns short): the
  original's branch jumps to the function's last `return 0`, so the source falls through to it -
  `if (k >= 4) { ...; if (x < p) return 1; } else { ...rest...; if (y >= p) return 1; } return 0;`
  (func_0033E6E0, MATCH).
- *A division the original computes again at each use* (as 0x22BD20 did): MWCC merges two
  spellings of the same tree. `(u32)price / 3`, a `u32` / `s16` parameter inline and a second
  `int`-parameter inline are all one value; `t33_p3i(int x) { return (u32)x / 3; }` and the cast
  form are two, `(u32)(int)(u32)price / 3` a third (func_0033DA40, MATCH since batch 303). `long` is
  64-bit here (`__udivdi3`).
- *A local numbered after a hoisted invariant*: a distance kept in the same variable as another
  part's `best` got the wrong s-register; its own local declared last in the list gave the
  original's (func_0033D680 93.3% -> 98.7%).
- *A camera / target vector built on the stack then copied*: `QVec v; v.x = ...;
  vu0CopyVector(&D_005C1550, &v);` - as member stores MWCC keeps v in registers, and after the
  copy's inline asm it recomputes the later addresses as the original does (func_0033EB00,
  59% -> 86.7%).
- *An extern struct of 8 bytes or less goes gp-relative*: give it its full size (`u8
  pad08[0x1F0 - 8]`) or the access becomes `lw x, %gp_rel(...)` (func_0033EB00, D_005C5C30).
- *Two counters as members of the unit's block, not their own labels* (`D_005F2B30.f114` for the
  label D_005F2C44): a store to them keeps a later load of `D_005F2B30.pl[j].next` below it (the
  same object); with separate externs MWCC moved the load up (func_0033EB00).
- *Two inline parameters in a0 / a1 the other way round*: the board size passed as the inline's
  last parameter after the square (`t33_pos(&v, *q, size)`) gave the original's registers; before
  the square, or read inside the inline, the two swapped (func_0033EB00, the last 12 lines).
- *A local array initializer emits `.data`*: `f32 tbl[5] = {6.0f, ...}` is a 0x14-byte `.data`
  block - give the unit the file map's `.data` row in the `data` column of `config/units.csv`
  (func_0033E6E0: `0x36E7E0-0x36E800`, padding included; the build refuses the unit without it).

**tu_001AABA0 / tu_0033F050 promoted (batch 184; their idioms from batch 183, docs/notes/batch183.md)**
- *A sibling family as body macros*: twelve filler / wrapper pairs and two one-body functions
  (tu_001AABA0) are three macros (`T1AA_FILL`, `T1AA_DRAW`, `T1AA_SPRITE`) - all 26 matched at the
  first compile of the family form. The sprite's second corner is `T1AA_Y(h) + T1AA_Y(y)` (each
  scaled 640/480 * 448/512 on its own), where cmnparts.c scales `h + y` as a whole.
- *A pointer read through the scratchpad macro in each expression, not a local* (tu_0033F050, all
  twelve side tests): `p->x - SPR(T212Box *, 0x71C)->b.x` loads b.x into the higher FPR as the
  original; with `T212Box *g = SPR(T212Box *, 0x71C);` p->x got it (3 bad). With the macro form
  the order of the pointer locals no longer matters. Cheap to try on parked FPR / GPR swaps where
  the original keeps scratchpad pointers.
- *A constant multiply keeps its operand order only as its own statement* (func_0033F1B0):
  `m = x / y; m = m * 1.2f;` gives `mul.s f0, f2(m), f0(1.2)`; `x / y * 1.2f` and `1.2f * m` put
  the constant first. `(f32)1.2` changes nothing, `1.2` (double) calls dpmul.
- *Clamp with both bounds first*: `lo = min(a, b); hi = max(a, b); v = min(max(v, lo), hi);` -
  nested calls or an inline evaluate them in another order (8 bad).
- `vu0InterVectorXYZ` is SOLVED (vu0.h; exact in all twelve tests).
- *A caller's int argument through a `u32` parameter is loaded first* (font.c func_001463B0 with
  the new tu_001AABA0.h): the brief's rule "a converted argument is evaluated before the plain
  ones" holds for int -> u32 too. When a shared header's parameter type is decided by a caller
  that matched with a local prototype, keep the caller's type and let the definition copy the
  parameter into a local of the type its own code needs (`int w = uw;` - same code).

**tu_002081B0 / tu_002ECBE0 / tu_001F5F00 (promoted in batches 181 / 184; idioms of batch 182,
docs/notes/batch182.md "New idioms")**
- *An address the original computes twice* (`addiu v1, a1, 0x30` again before the second use):
  MWCC merges `(u8 *)m + 0x30`, `(QVec *)m + 3` and `&((QVec *)m)[3]` into one value; spell one
  of the two uses through an integer, `(void *)((u32)m + 0x30)` (func_002ECDB0).
- *u8 to float with a plain `cvt.s.w`*: `(int)t->n` - a bare u8 member gets the unsigned fix-up
  (func_002ECEE0).
- *"Return v unless ..." with v in v0*: `u8 r = v; if (v == 3) r = f(...); return r;`
  (func_002082E0 / 8310 / 8340).
- *A u16 at the end of a byte record*: `*(u16 *)&tab[id].b[0xE]` gives `addu v0, base, off`; a
  member gives the operands the other way round (func_002081D0).
- *A clamp whose low test branches to the value* (`bgtz k, take_k`, 1 on the fall-through):
  `k <= 0 ? 1 : k`; macros.h `MAX(k, 1)` branches the other way (func_002ECC40).
- *A loop counter increment in the delay slot of the body's last call*: `i++; e = next(e);` in
  a `while` loop (func_002084D0).
- *A setter declared on the shared type but written on a unit view*: copying the `Unit88 *`
  parameter into a `T1F5U *` local, or reading it through `((T1F5U *)arg)`, swapped the unit's
  and the value's registers (func_001F5F00 / 5FA0: 48.8% / 65.9%); a parameter of the view type
  matched, and so did types.h's own type once Unit88 had the two members the functions touch
  (batch 184: `f78`, `f7F`) - prefer adding members to the shared struct over renaming its
  prototypes away.
- *Two arrays the original treats as one* (a store of the count stays above the load of the
  maximum, the two bases built apart): one array with an offset index,
  `D_004FC4C0[(a & 0xFF) + 3]` next to `D_004FC4C0[a & 0xFF]` (func_001F5FA0; separate externs
  move the store into a delay slot, a struct or 2-D array builds one base).
- *`x == 4 || x == 3` as two `beq`*: a switch with `case 3: case 4:` (the compare chain runs in
  reverse source order); an if becomes a range test (func_001F6240).
- *A clamped s16 used twice with the sign extension redone*: `int n = MAX(MIN(1000, x), 0); u->f4C
  = MAX(MIN(1000, (s16)n), 0); u->f4E = MAX(MIN(u->f4C, (s16)n), 0);` - an `s16` local is extended
  once and kept (func_001F6760). A first clamp whose bound is not a constant wants its input on a
  line of its own (`n = cur + max * a / 100; v = MAX(MIN(max, n), 1);`).

**Two old parked functions moved (batch 184; docs/notes/batch184.md step 4)**
- *A running index that the original keeps in the lowest register*: a fresh `u8 n` is a real
  local, numbered before the later webs of the loop counters, so it got the highest register;
  **reusing a dead u8 local of the same block** (`sum`, dead after the roll that used it),
  initialised in the loop head `for (j = 0, sum = 0; ...)`, made it a later web and gave the
  original's registers (StateShop func_002DEA60 93.0% -> 99.8%; `sum = 0;` as a statement before
  the loop 99.5%; own counters jj / kk 91.1%). The same rule moved a last loop's inner counter:
  `j` (reused) instead of a fresh `i` (tu_001E2F60 func_001E8BE0, +2.7 points).
- *`b next; addiu t4, zero, 4` (a branch to the following instruction with an assignment in its
  slot)* came from an if / else whose else reads what the then-part replaces: `if (cnt[row] >= 5)
  { k = roll % 6; ...; k = 4; } else { k = cnt[row]; }` (func_002DEA60); `k = cnt[row]; if (k >=
  5) {...}` leaves a nop, an empty `else {}` or a `goto` change nothing.
- *A global the original keeps in a register across a store into another global array*: the
  store went through the unit's cast view (`(&((E2Ev *)D_00582340)[side])->fF0 |= m`), which makes
  MWCC reload the side index after it. Type the extern (`extern E2Ev D_00582340[];` instead of
  `u8 []`) and read the array directly in that one function (`&D_00582340[D_0039C5C0]`, a
  function-local macro) while every other function keeps the cast macro - the unit stayed 61/61
  (func_001E8BE0 75.9% -> 91.0%). A read whose constant offset the original keeps in the
  displacement stays a cast view (the direct form folds it into `%lo`).

**tu_00167600 to 27 of 30 (batch 185; docs/notes/batch185.md)** - the three parked functions
matched with the register-numbering rules of "Register numbering" above, in 1-2 runs each:
- *An address the original computes into a fresh register late* (`addiu a1, s3, 0x1E0` in a
  delay slot, then `0xA0(a1)` / `0xA4(a1)`; ours kept `0x280(s3)`): **reuse a pointer local that
  is dead by then** - `mv = &p->m;` where `mv` held `&o->m` earlier (func_00169A70 97.3% ->
  MATCH). A pointer local of its own (an s-register at the top, or 96.4% in the inner block) and
  an inline taking `Mov *` did not.
- *A last loop whose counter and blade must be later webs in a given order* (counter s0, blade
  s1, the compiler's IV s2): reuse both (`i` of the first loop, `p` of the other branch) **and
  give the blade variable its first web before the counter's first web** in code order - here by
  reading the test of the first branch into it, `p = w->r50[1]; if (p != NULL && ...) { for (i
  ...` (func_001676C0 95.5% -> MATCH; with the test written on `w->r50[1]` p's first web came
  after i's and the pair swapped, 94.2%). Rule (3) of the recipe: later webs follow the order of
  the variables' FIRST webs.
- *Pointer locals into a record taken before a call-like inline* (`t = &e->f80; q = &e->f98;`
  before `r = rand() % 100`, func_0016A420): after it, every register of the function moved
  (64.9%); before it 92.2%. The rest was a **clamp maximum read into a real local** (`mx =
  t->f0; n = t->f2 + 50; n = MIN(n, mx); t->f2 = MAX(MIN(mx, n), 0);`): with `t->f0` read in
  each macro the maximum (a CSE value) and n swapped registers; as a load into a declared local it
  is numbered before n (MATCH).
- *Float operand registers of `0.5f * x`* (func_0016A910 / 0x16AA40: the constant in f0, the load
  in f1, the product in f1): `h = 0.5f * c->f80.y` swapped the constant / load registers, `h =
  c->f80.y; h = 0.5f * h` swapped the `mul.s` operands; **a block local for the load**, `{ f32 y =
  c->f80.y; h = 0.5f * y; }`, with `s = r + c->f80.z;` written before it, matched.
- *A float argument loaded before the one in front of it* (`lwc1 f13` before `lwc1 f12`,
  func_0016A740): read the last argument into a local before the call (`rad = c->f80.z; f(...,
  c->f80.y, rad);`); a `volatile` read of it matches too.
- *`abs.s` before an independent sum* (`abs.s f4, f0; add.s f0, f1, f12; c.le.s f0, f4`): the
  abs.s helper as `__asm__ __volatile__` (the plain asm let the sum move above it), and the compare
  written constant / sum first: `if (h + r > fabs(d.y))`, `if (10.0f > fabs(r - hr))`.
- *A compare used as a value inside a chain of early returns* (`slt v0` + `beqz v0`): the u8 flag
  of batch 183 again, `u8 lo; if ((lo = t->f2 < MIN(t->f0 / 4, 50))) return 1;` (func_00169580);
  `p->f1BA > 4` where `>= 5` became a value (`slti v0`) in the second operand of `&&`.
- *`ch = pl[0].chara` with the 0x48 multiply kept* (`daddu a3, zero, zero; sll a0, a3, 3 ...`):
  the side is an **enum** variable (ItemModel.c's ImSide; an enum blocks the constant folding),
  and its default (`pl = P2; ch = 0x1A;`) is assigned before the if chain, not in an else
  (func_0016A1A0, a copy of ItemModel.c's item 0).
- *A predicate inline that is a value in one place and branches in another*: `t167_boss()`
  written with `if (...) return 1; return 0;` (the `||` as a returned value gave 93.2%), and the
  `c->m.fA4 != NULL ? c->m.f95 < 0xFF : 0` inline as a value (func_0016ABA0).
- *An int parameter masked at a call* (`andi a1, a2, 0xFF` before `jal`): the parameter is `int`
  and the callee's is `u8` (func_001692B0).

**tu_00341060 / tu_0033BAB0 / tu_003498E0 promoted (batch 187; their idioms from batch 186,
docs/notes/batch186.md)**
- *`.rodata` order decides a boundary* (scratch experiment of batch 186): MWCC emits a file's
  **file-scope** const data in declaration order at the start of the object's `.rodata`, and a
  **function-local static const** right before its function. `.rodata` items lying in the
  **reverse** of their users' text order therefore cannot come from separate files linked in
  text order: they are file-scope consts of one file (the four rows 0x341060-0x342260 became one
  unit on this evidence - row change alone: sha1 OK, same progress number).
- *`if (a < 0.0f || a * a < k) return;`* as one condition gives the original's `bc1t epilogue;
  ... bc1f body; nop; b epilogue`; two separate `if`s branch twice to the epilogue (92.8%).
- *A sum of products in the order MWCC moves it*: the original's `mula (1-fz),p; madda fz,q;
  madda fx,r; madd (1-fx),s` came from `fz * q + (1 - fz) * p + fx * r + (1 - fx) * s` (written
  as the asm reads it: 73.6%) - MWCC swaps the first product pair.
- *u8 to float*: `(f32)u8` (or `k * u8`) is the unsigned conversion (`bltz`, `srl/andi/or`,
  doubling); the original's plain `mtc1; cvt.s.w` is `(int)u8` first.
- *Float constants loaded early* (0x34A040, parked 98.3%): a literal is loaded at its use;
  assigned to f32 locals right after the statement the original loads them behind (`k = -120.0f;
  mul = 1.8f; lim = 200.0f;`), the loads stay there (89.5% -> 98.3%).
- *A 64-bit GIF tag in a `static inline`* (0x349C10, parked 97.4%): `q[0] = n * 2 |
  0x2026400000008000` in the body numbers the constant early and moves every header register
  (23 bad); inside `static inline void t349Gif(int n)` it is numbered late (7 bad).
- *`&m->r[3]` vs `(u8 *)m + 0x30`*: the same address, the matrix-member form is numbered later
  (0x34A040: 90.7% -> 97.1%).
- *A max with a double evaluation*: `(0.0f > (x) ? 0.0f : (x))` around a vu0.h distance gives
  the original's two VU0 evaluations with the false path first.
- New vu0.h helpers (SOLVED in func_00342130): `vu0MinMaxVector` (box {min, max} of two points),
  `vu0GrowRectXZ` (a rectangle in one vector grown by f: `vsubx.xz` / `vaddx.yw`),
  `vu0FTOI0Vector`. The transpose (sceVu0TransposeMatrix, `lq` / `pextlw` / `pextuw` / `pcpyld` /
  `pcpyud` / `sq`) is still a local helper in nonmatching/tu_003498E0/func_00349C10.c.

**tu_00167600 func_00169C30 matched, func_00168AD0 parked (batch 187; docs/notes/batch187.md)**
- *A `bne` chain on a call result is an if chain, not a switch*: `t = f(); if (t == 1) ... else
  if (t == 2) ...` gives the original's `bne v0, a1` chain in source order (the constant 1 then
  stays in a1 and becomes the next call's argument); a `switch` with four cases compiles to a
  `beq` tree from the highest case down (88.7% -> 98.9%, func_00169C30).
- *`sltu v1, zero, x; bnez v1, L; ...; sltu v1, zero, y; L: beqz v1`* is an `||` kept as a value:
  an **int** flag, `if ((il = o->f157 != 0 || CH_F194(o) != 0))` (a u8 flag or the plain `||`
  in the condition: 95-96%).
- *Bytes passed as stack arguments* (`lbu a3 / lbu t0` then `sd t0, 0(sp); sd a3, 8(sp)`): int
  locals (u8 ones add an `andi` before each `sd`), and the delay-slot fill follows the source
  order of the two loads (`x = p->f17E; y = p->f17F;` - written the other way: 98.9%).
- *An extern the original reaches with `lui / lw %lo`* while ours is gp-relative: declare it
  as an incomplete array (`extern Chara *D_004C3F70[];`, read `[0]`) - a scalar of 4 bytes goes
  to the small-data area.
- *An empty `bltz x, next`*: a float conversion of an unsigned byte whose result is dead (here
  `f = (f32)nb;` overwritten later); the original then converts the same local again at its
  real use (`bltz` with both paths) - so the byte is a u8 local read once.
- *An empty `bne x, 1, next` at a function's entry* (the branch goes to the next instruction;
  batch 199, tu_00329680 func_0032AD30): an inline whose two returns differ by the test, called
  for a local that is never read (`c = t329_cell(j);`) - its branch stays, the arms go. A bare
  `t329_cell(j);`, an empty `if`, a dead store in one arm or `if / else` of two constants into
  a dead local lose the branch (93.6%) or keep a store (99.7%).
- *`mult rd, v0(call), v1` - the call's result first* (batch 199, func_0032F1C0): `d =
  func(0); add = d * ((lv + 10) * 5);`; the call inside the product (either side, any
  parenthesising) gives `mult v1, v0` (2 bad).
- *`xor v0, v1, zero; sltiu v0, v0, 1; beqz v0` - an `== 0` made a value, then tested*
  (batch 199, func_0032A530): the comparison into a local first, `even = func(0) % 2 == 0; if
  (even)`; written in the if (`!(x % 2)`, `x % 2 == 0`, `== 0) != 0`, an inline `a == b` or
  `a % 2 == 0`, a zero in a variable) it is `bnez v1` (96.9%).
- *A byte parameter passed on unmasked but masked in a GS colour word* (batch 199, tu_00315390
  func_00315AF0): declare it `int a` and write `(u8)a` in SCE_GS_SET_RGBAQ; as `u8 a` MWCC
  keeps a masked copy for the calls (another s-register, 96.7%). The callers' prototypes may
  still say u8.
- *GS x corner `(v << 4) + 0x7000` against `v * 16 + 0x7000`*: the same `sll`, but with `* 16`
  the `or` of the x and y halves of SCE_GS_SET_XYZ takes its operands the other way round where
  the x value is a CSE'd sum (func_00315AF0: 4 of 12 corner words; func_001A9210's T1A9_PX).
- *A sized .sdata extern reached with lui / addiu in one function and gp-relative in later ones
  of the same file* (tu_00315390: func_00315430 against func_003165C0 / 0x3171F0 / 0x317C40):
  `extern u8 D_0039C298[];` first and `[4]` later keeps lui / addiu for all of them, and a
  block-scope unsized extern is a redeclaration error. Open (func_00315430 parked); maybe the
  original defined the bytes in that file after the first function.
- *GIF words through `*g++` with an if / else in the middle*: MWCC materialises `g + k` in both
  arms before the join (`addiu a0, a2, 0x18` twice in the original); indexed `g[k]` stores keep
  one base (8 instructions off).
- *A Chara-relative array indexed in a loop with the original's IV = the Chara pointer*
  (displacements 0x2D8 / 0x2DC, `addiu a0, s0, 0x290` per call): a view of the whole object
  with the array as a member, `&((T167ChW *)o)->w[i]` written at each use (a macro); a slot
  pointer local or `(T *)o->pad290` gives an IV at o + 0x290.
- Open (func_00168AD0, parked 84.8%): a byte range test the original writes as `andi v1, a0,
  0xFF; sltiu v0, v1, 2; xori v0, v0, 1; beqz; sltiu v0, v1, 4` (a value, the byte masked again
  after an earlier `slti a0, 2` on it). An inline with a u8 parameter and unsigned constants
  (`c >= 2u && c < 4u`) gives the `sltiu`s but neither the mask nor the `xori` value; signed
  constants or a u32 parameter reuse the earlier `slti` (CSE).

**tu_002C2160 promoted, the post-battle result pages (batch 189; its idioms from batch 188,
docs/notes/batch188.md)**
- *A table index in its own block-local* (func_002C7EC0): `D[id + 0xD4]` folds the constant into
  `%lo(D + 0x350)`; the original's `addiu; sll; addu` per use is `{ int j = id + 0xD4; ... D[j]
  ... }` - one block-local per use, declared inside the branch so that it is computed after a
  call of the same statement (a function-level `j` is computed before the call and lives in a
  saved register across it: 97.1%).
- *A `.data` template read as words but copied with `lwc1` / `swc1`* (func_002C4DA0, parked): the
  local is a union of a struct of floats (the element copy) and an int array (the reads
  `t.v[i]`), copied through the struct member only (`t.s = D.s`). A cast `((int *)&t)[i]` keeps
  `&t` in its own saved register (62.4%); copying the whole union: 74.3%.
- *A static callee changes the caller's temps*: a same-unit callee that is `static` and defined
  above its caller makes MWCC use v1 instead of v0 for the temps of a void caller (the four
  0x40-byte page resets, 61.5% -> MATCH).
- *A row index `u32 j`* keeps the scaled `j * 12` alive across the calls (int j: 73.8%); *a
  counter that is not folded* (`n = 0; ... n++; ... n++; ... n += f(v)`) for `x + w * n`
  arguments (one expression: 83.6%); `int d = (u8)(n / 10)` (a u8 local adds an `andi`);
  `v = X / 30 + 1; f(..., v <= 0 ? 1 : v)` is the `bgtz` form (an `if`: 90%); a switch whose
  case blocks run 8, 9, 0..7 is written in that order (both jump tables `data OK`).
- *A static C function whose only caller is asm in the same unit* is kept by MWCC and links
  (func_002C7EC0, called by the asm func_002C8EA0: static in batch 189, sha1 OK) - asm callers
  of the same unit do not keep a function global.
- *One shared prototype for callers that pass different widths*: func_0031B090 (asm) is `u8 lv`
  for ScenePreBattle.c and tu_002ED2E0.c and `int lv` here (passed on unmasked); one
  declaration breaks two of the three units, so each keeps its own (a u8 `c` of
  func_002C2810 in StatePostBattle.c gave the same code as int: that one is shared,
  `include/tu_002C2160.h`).
- *Its large functions (batch 189, step 2: nine matched, one parked)*:
  - *A u64 local passed on is loaded with `ld`* only when the callee's parameter is `u64`
    (func_002C3610: with `void *` / `int` parameters the original's `ld` becomes `lw`).
  - *The value form of `||` / `&&` needs a first operand that is a variable*: `done = f() ? 0 :
    1; W.f38C = done || W.f38C;` (in one expression the `||` is branchy); `x ? 0 : 1` is
    `sltu; xori`. `sel = (i == row) && (g == 3)` came out only as `sel = i == row; if (sel) sel =
    g == 3;`, and MWCC pads that statement's join label (two nops: func_002C7B50 parked 97.3%;
    labels inside an expression are not padded).
  - *A loop-exit block reads the table again by index*: `for (...) if (b < T[i]) { if (a >= T[i])
    f = 1; break; }` - the block after the inner test leaves the loop, so it is not strength-
    reduced (func_002CD120); a test that continues the loop uses the induction pointer.
  - *A value loaded before a `?:` argument* is a local assigned in front of the call (`m = M[k];
    f(out, c ? A : B, buf, m)`: the original's `lw` comes before the test).
  - *Declaration order sets registers and spill slots*: a later declaration gets the lower saved
    register and the lower stack slot (func_002CA5A0: 95.7% -> MATCH by the order alone).
  - *A sum hoisted out of a loop is a statement*: the original's `(y + dy) + j * dy` with y + dy
    in a saved register is `y = R.y + R.dy;` in front of the loop; written in the call MWCC
    factors it to `(j + 1) * dy` (func_002CAA70).
  - *Pointer re-reads after packet stores*: `g[0][k] = ...` re-reads g[0] from the stack after
    each 64-bit store; a local `pk = g[1]` does not (func_002CD5D0 does both).
  - *A cast view keeps a member offset in the load*: `((GameChara *)&D_004E235C)[p].f28` is
    `lbu 0x28(base + p * 0xEC)`; `D_004E235C[p].f28` on an array declaration folds 0x28 into
    `%lo`.
  - *Interpolator set-ups* (func_002C8410 / 0x2C8960, 0x550 bytes of stores) matched at once
    with the unit's `t2c_at` / `t2c_to` inlines in record order, the flags first.
- *Batch 193 (its large functions, part 3)*:
  - *A page dispatcher whose jump table lies in front of the unit's range* (func_002C2160,
    jtbl_0038E860): the range grows to 0x38E860-0x38E900 and the `"%d"` that sits between this
    table and the next one (func_002C3610's, an extern until then) becomes a C literal - MWCC
    emits each function's data in function order, so table, literal, tables land in place
    (`--data` OK, sha1 OK at the first build). Two cases with equal bodies (6 and 7) are two
    copies in the original: write both cases out. The store blasts matched at the first run with
    the unit's inlines in record order and a new `t2c_put` (start = target, pb_put's form) for
    the loop of three record pairs (`i * 0x16` in the arguments; `x += 0x16` locals: 89%).
  - *Twelve stores that are a put + a to, not an at + a to* (func_002CC9B0): copying an
    interpolated rectangle back into a record (`r[]` from func_001B4EF0) as `t2c_at(...)` +
    `t2c_to(...)` (12 stores) gave the right stores in the wrong load order (91.8%); `t2c_put`
    + `t2c_to` (18 stores in C) matched: **MWCC drops a store to a global that a later store of
    the same statement run overwrites** (no load between), and the dropped stores still decide
    the load / store schedule. When an at + to block of a set-up misses only on its order, try
    put + to (and the other way round).
  - *A hand-written sprite next to an inline of the same sprite* (func_002C9DE0's glow, two
    0x3F7C sprites): the unit has no inline for it, and the matched form writes the packet out
    (an inline gave 94.1%). In func_002CAFD0 the 0x3F7D frame sprite is drawn by hand with a
    global y: **`(y - 2) + 0x18` not folded** - the original keeps `t = row.y - 2` in a register
    and adds 0x18 to it; C `int t; ... g[3] = ...; t = row.y - 2;` (assigned after g[3], so the
    load lands there) with `SY(t)` / `SY(t + 0x18)` matched; `SY(y - 2)` / `SY(y + 0x16)` 94.2%,
    t assigned before the packet call 85-90%, an inline 60% (it pulls the whole function's
    registers). The same counter-page form as func_002CA5A0 / 0x2CAA70 otherwise (a third
    member, rows 12-15, u8 limit tables): first run 72% only from the declaration order of
    `v, i, x, y, g` - a `//%%perm` over the locals found `i, x, y, g, v` (94.2%).
  - *Parked at 99.0% (func_002C7350, the experience page)*: the compares as the original's
    branch form (`> 2`, `n > 0x6F`, `t > 99999`: `slti / sltu at`; `>= 3` gives `slti v0`), and
    a third loop with its own counter (`i` reused: three registers rotated) took it from 92% to
    99%; two scheduling residuals remain (nonmatching/tu_002C2160/func_002C7350.c).

**tu_00329680 promoted, the board game's special squares (batch 191; its idioms from batch 190,
docs/notes/batch190.md)**
- *A `.rodata` row split moved by one item*: the string "%s" at 0x398EA0 (only func_00329C00
  uses it) went from tu_00327170's row to this unit's (file map rows 0x398E70-0x398EA0 /
  0x398EA0-0x398FD0); the row change alone built with the same progress number, then the C
  object took 0x398EA0-0x398FD0 (the C literal, four jump tables of asm functions moved into
  their INCLUDE_ASM files, the dispatcher's C table) - sha1 OK at the first build.
- *A loop over a record array inside a big block, the block offset kept in every load*
  (0x331550 / 0x331750: `lw 0x2E48(v1)` with v1 stepped by 0x30): a pointer to the whole block,
  stepped one record at a time and read as `g->pl[0]` - `for (k = 0, g = BLK; k < 4; k++, g =
  (Blk *)((u8 *)g + sizeof(Rec))) { ... g->pl[0].money ... }` (`int k; Blk *g;` in that order).
  The index form swaps counter and IV (70.3%); a `Rec *` IV folds 0x2E48 into the start address.
- *A callee's parameter count from the caller's delay slot*: `jal f; addiu a1, zero, 4` means
  two parameters; a guessed `(int k)` puts the 4 in a0 and moves the caller's registers (91.7%).
- *A product of a call result*: `d = call(); add = d * (expr);` keeps the original's `mult`
  operand order (the call inside the product swaps them); for a sum of two calls the calls go
  inside the product. The cap `add < 1000 ? add : 1000` is `slti; beqz` (MIN's `a > b ? b : a`
  is not).
- *A dispatcher whose case 0 `b` fills its delay slot from the target (`b; ld ra`) while the
  others have `b; nop`*, plus `daddu v0, zero, zero` in the range check's slot: `int r = 0;
  switch (k) { case 0: r = f(j); break; ... } return r;` (`return f()` per case: 75.0%). This
  is the open class of §8 ("an unconditional `b` whose delay slot the original fills from the
  target") for the dispatcher shape.
- *A bit setter with a constant 1 that reuses the compare's register* (`addiu v1, zero, 1; bne
  s1, v1; andi v0, v1, 1`): an if / else-if chain on k, not a switch.
- *`c.lt.s const, x; bc1t skip`* is `if (!(3600.0f < x))` (`!(x > 3600.0f)` gives `c.le.s x,
  const; bc1f`).
- *A record address computed again for each read although the index is read once* (two cell
  reads of one square, x and z): two inlines that differ only in the index type (`int sq` /
  `u32 sq`); with one inline MWCC shares the address (81-89% -> 97%, func_0032B210). Three
  lookups need three types - `u32`, `int`, an enum (`typedef enum { E0 } E;`, called as
  `f((E)j)`): same code, a different expression to the CSE; `long` adds `dsll32 / dsra32`
  (func_00330620). The same for a load and a store of one member: `sq[(u32)k]` read, `sq[k]`
  written.
- *`sltiu` for a byte compare*: `kind < 3U`.
- *A call argument loaded before another value* (`lw a2, 0(s2)` of `ord[k]` above the money
  load): assign it to a local first, twice-assigned - `int t; t = ord[k]; m = pl[j].money;
  t = pl[t].kind; f(..., m / 10, g(name, t));` (inside the argument it loads after: 97.5% ->
  MATCH, func_0032F7F0). `m + m / -10` is `mult 0x99999999` (`m - m / 10` is `0x66666667;
  subu`).
- Linkage: all 17 C functions are static (every caller is the unit's dispatcher, itself called
  only by the parked asm entry func_00332030; func_0032F7F0 added in step 4).

**tu_001B5390 (the message windows) and tu_001A9210 (their frame pieces) promoted (batch 191;
their idioms from batch 192, docs/notes/batch192.md)**
- *A unit's `.bss` block that types.h already declares as `u8 []`*: types.h now declares it as an
  incomplete struct (`struct T1B5Work; extern struct T1B5Work D_004E3090;`, the other units'
  macro casts `&D_004E3090`), and the owner completes the type (`typedef struct T1B5Work {...}
  T1B5Work;`) - no rename around the include; every unit and parked score unchanged.
- *A static struct's member through a base register* (`lw a0, 0x0(s2)` after `addiu s2,
  %lo(D)`): declare the object `extern u8 D[]` and read it through a typed view `T *m = (T *)D;`
  (an `extern T D[]` folds every member offset into `%lo`). The same for a record of an array:
  `T1B5Ent *e = &W.e[i]; e->x = x;` (direct `W.e[i].x` folds 0x2574 into `%lo`: 22%).
- *Two packets cleared through one pointer*: `a = &W.a[0]; a->...; a = &W.a[1]; a->...` (one
  re-aimed local) gives the original's base registers; two locals or direct members do not
  (func_001B5C00, func_001B62C0: 65.3% -> MATCH).
- *An unmasked byte store of an int parameter that is compared as u8*: `f[0] = (s8)m;` stores
  `a0` itself; `f[0] = m` next to a `(u8)m == 4` test stores the `andi` result (func_001BF590).
- *A min-clamp with `slti; bnez; nop; b; nop` then the constant*: `w = (w > K) ? w : K;` (every
  if / else form gives the short branch: 98.7%, func_001AA7E0).
- *A value loaded once per arm*: assign the local in each arm (`h = ...; w = e->w;`) - one
  `e->w` after the if / else is CSE'd into one load (func_001BABD0).
- *A packet init through its parameter* (func_001B5E40: `sd ..., 0x220(s3)` for a single quad,
  the parameter itself stepped as the last loop's IV): single records as members through the
  parameter (`b->e.uv0 = ...`; `q = &b->e; q->uv0` keeps b + 0x200 in a register: 80.8%), a
  quad pointer only in the loops; `T1B5Quad *q;` declared before `int k;` puts b / k / IV in
  s3 / s1 / s0 (the other order: 97.2%). The screen's top-left corner as an xyz is
  `SCE_GS_SET_XYZ(0x7000, -0xE00 / *(int *)0x70000154 + 0x8000, 0xFFFE)` (SceneLoading.c).
- *Locals with an initialiser are computed at the declaration* when used more than once (a
  division, a table address): assign them right before the first use for the original's order
  (func_001A9A20: 22% -> MATCH).
- *Two loops over parts of one packet*: when the original walks one pointer IV for `d->q[k]` and
  `d->q[k + 2]`, give the packet separate arrays (`d->a[k]`, `d->b[k]`) (func_001B6460).
- *A static callee keeps the caller's loop counter in a temp across the call*: func_001BF1E0
  matched only once func_001B5C00 was a static C function above it (guide brief, batch 80).
- *Batch 193 (func_001BAF20 matched, func_001B70C0 parked)*:
  - *A field reloaded at a join although every arm loaded it*: the store `s->f2 = 0` (through
    another pointer) kills `e->w` / `e->h` for MWCC; the original has it as the LAST statement of
    its arm (the scheduler still lifts the `sb` up to just after the arm's last load), so the join
    reloads `e->w` / `e->h` and the other arm loads `e->h` straight into the FPU (`lwc1`). With
    the store first in the arm the join reuses the arm's registers (86% -> 92%).
  - *The order of three independent float statements decides the temp registers* (the 96.0f
    constant and the two field loads): a `//%%perm` per arm (216 versions) found `w, h, a` in
    all three arms.
  - *`bltz; mtc1; cvt.s.w` / `srl; andi; or; cvt.s.w; add.s`* = a u32 converted to float:
    `(f32)(u32)e->time` of a u8 field.
  - *A glyph callback with VU0 coordinates* (func_001B70C0, parked 92.5%): the copy and the
    D_0039C3C8 test in the body, the screen part (copy, + offsets, `65534 - z`, vftoi4, `z >>= 4`)
    as one static inline with its own locals - a nested inline holding the test leaves the
    vu0.h helper (or the inner inline, with the asm written in it) as a `jal`; a macro gives
    the other stack order. `1.1666667f` is 0x3F955556 (`1.1666666f` is 0x3F955555). Residual:
    the once-used `&D_0047C0A0` pointer is numbered first in the original (s3), last in ours.
  - *An inline's own local is numbered after the caller's locals* (func_001BB4A0): `s =
    t1b5_sub(i)` (the inline's `T1B5Sub *s = NULL` + switch) gave s a2 / pk a3, the original
    a3 / a2; the same switch written out in the body with `s` declared before `pk` fixed it
    (89.7% -> 97.3%). Declaration order alone (s / pk swapped) did nothing.
  - *A global byte read twice, the original reloads it after stores the compiler can see
    through* (D_004E5BD8 after the q1[3] stores to the W block): MWCC keeps the first read in a
    register and every temp moves (76.6%); the second read as `*(volatile u8 *)D_004E5BD8`
    gives the reload (font.c uses the same volatile-view trick for an early load).
  - *A screen y used in two XYZ words without a local* (`SY(y) * 8 + 0x7900` and `(SY(h) +
    SY(y)) * 8 + 0x7900`, PartsSugo6's PS_SPR form without `_sy`): a local `sy` gave the other
    operand order of the sum and another schedule (97.3% -> 100%).

**tu_00327170 (the board game's main scene), tu_0016B1C0 (character helpers) and tu_001652F0
(character set-up and motion) promoted (batch 195; their idioms from batch 196,
docs/notes/batch196.md)**
- *A zero word after the unit's last jump table* (tu_00327170: jtbl_00398E70 0x2C bytes ends at
  0x398E9C, splat's label runs on to 0x398EA0 over a zero word that no code reads; the next unit's
  `"%s"` sits at 0x398EA0): with the range 0x398E70-0x398EA0 the build was 16 bytes short (the
  C object's table is 0x2C, the next unit's 4-aligned literal moved up to 0x398E9C and its jump
  table with it). End the range where the C's last item ends (0x398E9C): configure makes the zero
  word an asm gap chunk `rodata_00398E9C` - sha1 OK. Same as ObjAction's D_0038E37C (§5); batch
  164's `""` at 0x389C20 after a 0x2C jump table may be the same thing seen from the other side.
  So when a build is 16 bytes short right after a promotion, look for an item ending on a 4-mod-16
  address followed by a zero word in the original before changing any C.
- *Square table records of the board game*: `D_0038C9F0 + i * 14` (and `+ 0x460` for the small
  board) through a small inline returning a record pointer - the same spelling as ModelSugo6.c; a
  typed array view (`&((T *)D_0038C9F0)[i]`) is 37%.
- *One struct-typed global, two views per function*: with `extern T327Game D_005BE140;`
  `G->pl[i].f04` folds the member offset into `%lo` (`lui; sb 0x2E4C+lo`); where the original keeps
  `addiu base; sb 0x2E4C(base)` the cast view `((T327Game *)&D_005BE140)->...` does it. Both in one
  file (`G` and `GC` macros). (sugoroku.h declares D_005BE140 with another type; tu_00327170.c
  does not include it.)
- *Bytes declared as a separate extern that are members of a block* (D_005C127A = D_005BE140 +
  0x313A: `ord[4]`, turn, size): declared as members of the block, the compiler stops hoisting
  their loads above stores into the block (func_003283A0).
- *A random index in a call argument*: `GC->pl[t327_rand() & 3].f15` (cast view) where the
  struct view loads the base too early (func_00328670, which also needs `#pragma
  opt_rebuildconditionals off` - the same home table and pragma as ModelSugo6.c's func_002E72F0).
- *Declaration order inside a case*: `int i;` before `u32 m = 0;` gives m the lower register
  (func_00328F10).
- *`r = r * 16.0f` as its own statement* keeps the operand order of `mul.s` (in one expression MWCC
  puts the constant first) (func_0016B370).
- *A byte past the types.h members must be a direct member*: types.h Chara now has `u8 f1BC`
  (0x1BC, the musou fraction); a cast view or a local view pointer keeps the byte's address in a
  register (87-89%).
- *`(u32)x <= 3`* for `sltiu` where `< 4` (and `< 4u`) give `slti` (func_00167390).
- types.h gained `int func_0016B260(Chara *)` and `int func_0016B370(Chara *, f32)` (the local
  copies in seven units and four parked files are gone; three of them said `void`); every unit
  and parked score unchanged.
- *A compare kept as a value before its branch* (`slt v0, a, b` + `beqz v0` after a MIN's
  join; plain `a < b` duplicates `slt at` into both arms of the MIN): `(u8)(a < b) && ...`
  (func_00165DC0; the pragma sweep's `opt_arithtransformation off` + `(a < b) != 0` does the same).
- *Float clamp `c.le.s K, v` + `bc1t` to the K arm*: `v = (K > v) ? v : K;` (MIN gives `c.lt.s
  v, K` + `bc1f`); one float `v` for both arms, converted at the join (func_00165DC0).
- *Integer clamp whose K arm is empty* (the result coalesced with a register that already holds
  K, e.g. a switch's case constant): `(x + 1 > K) ? K : x + 1`, not MIN or an if (func_00327EA0).
- *Two arms falling to the same `return k`, the first compiled `b epilogue; li v0, k`, the
  second `b L_return; nop`*: no explicit `return` in either - the delay-slot filler copies only
  the first one's target; an explicit return gives the filled form to both (func_00327EA0).
- *`sltu v0, zero, v0; xori v0, 1; bnez`* in a loop test: `if ((x != 0) ^ 1) continue;` - `!x`,
  `!(u8)(x != 0)`, `(u8)!(...)` and a bool inline give `xor; sltiu 1` (func_00165450).
- *`lq a2 / sq a2` with the destination's `addiu` before it* = vu0CopyVector again (a 16-byte
  colour picked from one of four `.data` tables by kind, each table its own `QVec [4]` extern:
  one `[4][4]` array was `inconsistent`) (func_00165450).
- *One global read two ways in a function* (`lui; lbu %lo(D_005C1CD6)` / `addiu %lo(D_005C1CDC)`
  outside a loop, `addiu D_005C1B00; addu cur; lbu 0x1DC(v0)` for the loop-hoisted copy): the
  owner's work block as a struct global (`CSW.list[CSW.cur]`); extern byte arrays give only the
  first form (func_00327840).
- *Three stores at the end of a path in the original's slot order* (one `sb` between the `lui`s):
  try the store orders - here `f590 = x; f591 = 0; f589 = 0;` (func_00327840). The `slt`
  operands follow the load order: `D_0039C7D1 > D_0039C7D2` where `D_0039C7D2 < D_0039C7D1`
  swapped them.
- *Two byte-pair copies of one stack table, straight into two stack slots* (`ld / sd` of the
  .sdata template into the lowest slot, then `lb; lb; sb; sb` x 4 from it into each copy):
  `T327N n = D_0039C2A8;` (struct-typed extern) and `*(T327N *)a = n;` / `*(T327N *)b = n;`
  into `u8 a[8], b[8]` declared before n. A struct local, an inline's by-value parameter or a
  struct-returning inline copies through one temporary that the second copy reuses; a value
  read before the copies must be kept in a local (the cast store kills it) (func_00328850).
- *The first pad as `%lo(D_0043FA64)` / `%lo(D_0043FA65)` / `%lo(D_0043FA4E)` loads*: types.h's
  `pad_rep()` / `pad_trig()`, not `padn_rep(0)` (which keeps `addiu D_0043FA00` + `lbu 0x65`)
  (func_00328850, func_003271F0).

**tu_00315390 (the item / character panels) promoted (batch 197; its idioms from batch 194,
docs/notes/batch194.md)**
- *Two stores of one value to two symbols that share a `%hi` swap invisibly*: in func_0031A8D0
  `D_0047C0C0[0] = 16.0f; D_0047C0C4[0] = 16.0f;` and the reverse order both say MATCH (equal
  words, only the two `%lo` relocations trade places). Check such pairs with `--diff` (the
  relocation column); the sha1 gate catches it too.
- *A sized `.sdata` extern changes the whole function*: `extern u8 D_0039C298[];` gives `lui /
  addiu` for its address and another register allocation (func_003171F0 77.9%); `[4]` gives the
  `addiu t1, gp, %gp_rel(...)` of the original. Per unit, as the original compiled it
  (tu_002C2160.c and tu_002ED2E0.c match with `[]`).
- *A caller that passes an int alpha unmasked to a callee types.h declares `u8`*
  (func_0031DC50): the unit renames the types.h prototype around the include (`#define
  func_0031DC50 t315_func_0031DC50_u8` before `types.h`, `#undef` + its own `int alpha`
  prototype after the includes). `int alpha` in types.h itself breaks SceneCharaSel's
  func_002AB6A0 (97.5%) and tu_002BBF00's func_002C1E50 (72.0%) - checked in batch 197.
- *A u8 parameter with an `int` copy*: func_00317F30 masks `id` once at entry for the record
  address, the level test and the name table, but passes the raw register to a `u8` callee and
  re-masks after a join: `int n = id;` (declared after the template copy) for the int uses, `id`
  itself for the u8 callee and for `t + id`.
- *Spill slots follow declaration order* (func_00318DB0): four ints set in an if / else, all
  spilled, had to be declared in the original's slot order (first declared = highest slot); a
  reused local for two row y's left one in the wrong slot - two locals (`int cy2; int cy;`).
- *The item-count flag inline*: `static inline int t315_on(u8 v) { if (v == 0) return 0;
  return (v & 0x80) == 0; }` with `(t315_on(v) == 1) ? 0x80 : 0x4A` gives the materialised
  `bnez; b; daddu v1, zero; andi 0x80; xor zero; sltiu 1` then `li 1; bne` (StatePreBattle.c's
  spb_on); a plain `&&` folds into branches.
- (batch 197, the level-gauge pages func_00319220 / func_00319710, twins of tu_002C2160.c's
  func_002CAA70 / func_002CAFD0) *`addu a3, v1(y + row.y), v0(row.dy)` where in-place C gives
  `addu a3, v0, v1`*: `y + D[11].y + D[11].dy` in place (and every reordering / parenthesising,
  `1 *`, casts) puts the dy load first; the same sum through an inline with the row as a
  parameter, `static inline int t315_gy(int y, int r) { return y + D[r].y + D[r].dy; }`, gives
  the original's operand order (an inline taking a row pointer does not).
- *`cx2 = cx + 0x16` in the higher register*: reuse an earlier variable (`cy = cx + 0x16;`, a
  later web) instead of a dedicated `cx2` - the later web is numbered last and gets the lower
  register (func_00319220).
- *Two spilled row y's in swapped stack slots* (`sw 0xD0` / `0xE0`): declare the one in the higher
  slot first (`int cy2;` above `int i, cx, cy`; func_00319710).
- *Double arithmetic*: `(u8)(a / pow(10.0, i - 1))` and `a % (int)pow(10.0, i - 1)` compile to
  `jal litodp` / `pow` / `dpdiv` / `dptoul` / `dptoli` - MWCC's own runtime names, now in
  `config/symbol_addrs.txt` (0x1256F8 / 0x125448 / 0x1258D8 / 0x1257B0; like `__fixunssfdi`).
  `pow` itself is the stub func_00137068 (declare `double func_00137068(double, double);`).
  `tools/od.sh` on a two-line test shows which helper a form calls (func_0031AA60, parked 97.6%).
- *A u8 byte sign-extended before a GS field shift* (`lbu; daddu; dsll32; dsra32; dsll 24` for
  the RGBAQ alpha): the original converts to int first - `SCE_GS_SET_RGBAQ(..., (int)alpha, ...)`
  (plain `alpha` gives `lbu; dsll 24`, `(u32)alpha` is worse) (func_0031AA60).

**tu_001BF8E0 (the battle's unit / entry pool) promoted (batch 197; its idioms from batch 198,
docs/notes/batch198.md)**
- *The disassembler's `lui reg, (0x12000 >> 16)` is 0x10000*: the annotation shows the full
  constant of a later `ori ... (0x12000 & 0xFFFF)` elsewhere in the function, but this `lui`
  stands alone and ORs 0x10000 (func_001C1470: `f |= 0x10000`; the 0x2000 / 0x800 `ori`s further
  down are separate flags). Read the immediate, not the comment.
- *A later web beats the compiler's pointer IV, also for a loop's element pointer*
  (func_001C1470): the soldiers loop has `i` (s2), the list pointer IV (s3) and the entry `e`
  (s1); `e` declared inside the loop got s3. One function-scope `T1BFE *e` assigned in the first
  loop (`e = func_00181970()`) and again in the second (`e = list[i]`) makes the second a later
  web ("Register numbering", rule 4) - 66.9% -> 76.8%, then the match with the slot order.
- *Two per-player arrays 8 bytes apart, stored one after the other with one `sll` and one base*
  (func_001C0060: D_004FC4E0[side] and D_004FC4D8[side]): write both through the lower array -
  `D_004FC4D8[side + 2] = ...; D_004FC4D8[side] = ...;` (two arrays compute the index twice: 12
  bad). The same shape as tu_001F5F00.c's counter `++D_004FC4C0[side + 3]`.
- *Clearing two words of each list element with one `lw`*: `e = list[j]; e->fBC = 0; e->fB8 =
  0;` (`list[j]->...` twice loads twice).
- *An s16 select with a fallback*: `if (sol > 0) a = x / sol; else a = b;` - the `?:` form
  extends the fallback twice (96.5% -> 100%).
- *Values read before the first store* (func_001C0380, parked): the original loads three record
  fields and forms two products before its first store - locals assigned there.
- *A store through `0x20(v1)` in both arms, `v1 = s3 + 0x38` in the branch's delay slot*
  (func_001C0930, batch 201): a block-local pointer to the sub-block, `{ T1BFMv *p = &e->f38;
  ... if (0.0f == f) p->f20 = 0.0f; else p->f20 = 1.0f / f; }`. An inline taking `&e->f38` as
  its parameter folds the address into `0x58(s3)`.
- *A struct member's offset kept in the load displacement* (`addu base, idx; lbu 0x780(base)`,
  `lbu 0x28(v0)`): read through a cast view (`((GameState *)&D_004DEAB0)->chara[i].f28`; for a
  table, a struct with the leading pad and the row array, `((T1BFSq *)D_0038C9F0)->r[i][0]`). The
  direct `D_004DEAB0.chara[i].f28` / `D_0038C9F0[i * 3 + 0x780]` fold the offset into `%lo`.
- *A call result as the first operand of an add* (`jal; ...; addu a1, v0, v1`): name it,
  `u32 n = func_00190F40(); func_00190F10(&pos, n + (q - 2));` - every one-expression spelling
  (`f() + (q - 2)`, `(q - 2) + f()`, casts, an inline) gives `addu a1, v1, v0`.
- *The batch-200 enum rule again* (func_001C0930's flag side): `T1BFBool q = (e->fB8 & 4) ?
  T1BF_FALSE : T1BF_TRUE;` keeps `beqz; b; daddu s0, zero / addiu s0, 1`; the int (also the
  enum with if / else, 12 bad) is if-converted to `sltu; xori`. Try the ternary and the if / else.
- *An enum index against a kept record address* (tu_00329680 func_0032C910, batch 201): after
  `T329_GAME->pl[j].last = ...; .sq = ...;` (address in s0) the original computes
  `D_005BE140 + j * 0x30` again for the next read: `T329_GAME->pl[(T329E)j].sq` (an int or u32
  index reuses s0). The same enum index in a 4-player loop (`t329_homese(s, (T329E)i)`) stops
  the pointer IV (`t0 += 0x30`) - the address is computed in each arm (func_0032D360).
- *A case that falls into `default`* (`case 1: f |= 0x1000; default: x = 0;`): the compare
  chain ends with `b join; sb zero, ...` (the default's first instruction copied into the delay
  slot) and case 1's body runs into the join without a `b`.
- *A missing jump table moves every register* (tu_002C2160 func_002C69E0, batch 201): the
  original's 9-entry table (entries 0 and 5..8 = the after-switch block) needs `case 0: break;`
  besides cases 1..4 (and an empty `case 8:`); without it MWCC builds a compare chain, and the
  whole function's s-register allocation shifts too (76.1% -> 96.4%). When a diff shows every
  register off and a switch near the end, check the switch first.

**tu_00313FD0 (the rows tu_00313FD0 / tu_00314CC0 / tu_00315070 / tu_00315390 as one unit;
batch 203, its idioms from batch 202, docs/notes/batch202.md / batch203.md)**
- *A parked function matched by the merge alone* (func_0031AA60, parked at 97.6% in batch 197:
  registers only, the digit count in a1 where the original has a2): it matched as it was written
  once the unit began at 0x313FD0. The cause is two functions above it in the same file,
  func_00314660 / func_00314810, which also call `pow(10.0, ...)` - with those two as
  `INCLUDE_ASM` lines it is 97.6% again (the other 16 front functions do not matter). MWCC
  carries file-level state from one function to the next (here very probably the double
  constant 10.0 already pooled), and that state moves a later function's register numbering. So:
  a register-only parked function in a unit whose **earlier** functions in the same source file
  are still asm (or in another row of the file map) may need them as C; re-run the unit's parked
  files after every promotion or merge (`tools/check_parked.sh nonmatching/<unit>`).
- *A sized table extern keeps a load before the stores* (func_0031A050, batch 202's 81.0% -> MATCH
  in one run): the page rows `extern T315Rank D_0036DFE0[16];` (`{ int y; int h; }`) - each
  sprite reads the row's y and h before its GS stores, as the original. The same source with
  `extern T315Rank D_0036DFE0[];` reads h after the stores (69.9%; batch 202 tried two-definition
  locals and by-value records against that). When a load of an extern table comes out after
  stores, try the extern **sized** (the `.sdata` size rule of the tu_00315390 block is another
  face of it). The table's shape came from the code: `int n = t * 4;` then `D[n + i]` is
  `sll 2` early and `sll 3` later (8-byte rows, four per page); `D[t * 4 + 2].y` in another
  function still gives its `sll 5` + `%lo(D_0036DFF0)`.
- *A second GS packet through a pointer local* (func_003183B0): `q = p[1]; q[4] = ...;` - with
  `p[1][n]` MWCC reloads p[1] from the stack for each word (81.1%).
- *A `const` table extern decides which filler the scheduler takes* (func_00315170 / 0x3151F0):
  the only miss was the order of the fillers around a table read (the stack stores `sd ra` /
  `sd zero, 0x28(sp)` first, the argument moves after); 25 C forms and the pragma sweep did
  nothing, `extern const T315Def D_00379F10[];` matched - the "`.rodata` table declared `const`"
  rule seen as a filler choice. The unit's other user of the table still matches with it.
- *A glyph record read as four locals, v first, `w + u` / `h + v`* (func_00313FD0; the table
  const too): `v = D[k].v; u = D[k].u; w = D[k].w; h = D[k].h;` and the far corner `(w + u)`.
- *A far corner from a converted height*: `sy = SY(y); ... h = SY(h); PY(h + sy)` gives `addu a0,
  a0(h), v1(sy)` (func_00314080 / 0x3142B0); `SY(h) + sy` or a separate local swaps the operands.
- *A time split from a float* (`t315_time`): `(int)t` in each of the three `p != NULL` blocks
  (SceneTitle.c's st_time with `f32 t`).
- *An integer power of ten as a plain loop*: `static inline int t313_pow10(int e) { int r = 1;
  for (; e > 0; e--) r *= 10; return r; }` is MWCC's unrolled `* 100000000` loop behind the
  0x80000001 range test (func_00314660: `v %= t313_pow10(i - 1)` after the double division).
- *A digit count through a float compare*: `d = 1; for (v = n / 10; (f32)v >= 1.0f; v /= 10)
  d++;` (`c.lt.s; bc1t` before the loop, `bc1f loop` with `d++` in the delay slot).
- *1-4 byte strings stay externs* ("'", "\"", "0", "%d" sit 8 bytes apart; MWCC gives such
  literals 4-aligned sections): the unit's `.rodata` column is only func_00315240's jump table
  0x398670-0x3986B0 (`rodata_range.py` proposes 0x3985F4: the splat labels inside the extern
  glyph table D_003985F0 - drop them, §5).

**tu_001FEBA0 (the battle HUD's frame set-up and draw) promoted (batch 205; its idioms from
batch 204, docs/notes/batch204.md / batch205.md)** - 9 of 16 C at the promotion, sha1 OK at the
first build; `.rodata` 0x37BB40-0x37BB80 (func_00204350's two jump tables) from the C object,
`.data` 0x369130-0x369150 and the `.bss` extern. The file map's `.bss` split StgTexture.c /
tu_001FEBA0 moved from 0x583498 to 0x583100: the HUD block D_00583100 (0x470 bytes, read by 8
units, never by StgTexture.c) is this unit's by position.
- *A block reached both as a base and through its buffer words*: `T1FEHud *const h =
  &D_00583100;` declared first keeps one base register (`lw 0x2E0(h)`); a plain pointer local is
  propagated back to `lui` pairs, the direct global gives one `lui` per use (five functions).
- *The order of two pointer locals into one global picks the multiply's registers*
  (func_00203970): `g = &G.g[k];` declared before `h = &G;` gives the original's `sll v0, k, 2`
  (the other order: k * 5 in v1, 98.7%).
- *A clamp whose difference stays in its register*: `x = 12 - d; r = MAX(0, MIN(x, 24));` - the
  difference in a local first (inside the MIN one register swap, 97.0%).
- *`opt_rebuildconditionals off` as the fix of three saved registers* (func_00203E20, 93.7% ->
  MATCH with the sweep; no declaration order, if / else form or inline moved them): run the
  pragma sweep before trying many declaration orders. Kept with `#pragma push / pop` around
  the function (the tag line above the push).
- *A static same-unit callee can lower a parked caller*: func_00202090 static took the parked
  func_00202100 from 89.4% to 83.2% - it stays global
  (`tools/static_scan.py`'s list is a candidate list; `tools/check_parked.sh` decides).

**tu_00260250 (a player's part of the battle HUD frame) promoted (batch 205; its idioms from
batch 206, docs/notes/batch206.md / batch205.md)** - 11 of 16 C at the promotion, sha1 OK at the
first build, 9 of them static. No `.rodata` column: the three s16 tables 0x38BC40-0x38BC80 stay
`extern const` (`rodata_range.py` prints 0x38BC42-0x38BC80 for the splat labels inside them -
ignore it). The `.bss` pair D_005BE0E0 / D_005BE100 is this unit's (the only writer), extern.
- *Table values read into locals at the top of the inner loop body* (`tx = x + T[i][0];` with `T`
  an `extern const s16 [4][2]`) are hoisted to the outer loop as in the original; locals set
  before the inner loop schedule the j-init and the loads differently (95.6%), and a non-const
  table is not hoisted past the calls (37%).
- *A struct with a nested array* (`T260Quad f050[4][2]`) gives the original's pointer IVs for
  `&q->f050[i][j]`; a flat array indexed `i * 2 + j` does not.
- *A constant times a sum with the operands in the original's order*: write the sum first, then
  `s = 16.0f * (f32)s;` - `16.0f * s`, `s * 16.0f` and `s *= 16.0f` swap the `mul.s` operands
  (func_00262240, both branches).
- *Position before the pointer*: the quad pointer assigned after the vector's x / y (and v.z /
  v.w after x / y) fixed the head's registers of func_00262240 (61% -> 92%) and lifted
  func_00261DB0 from 94.7% to 97.8%.
- *Two `lui`s for `T[i][0]` and `T[i][1]`* (split labels D_0038BC50 / D_0038BC52) come from the
  plain `T[i][0]` / `T[i][1]` in a loop with calls - no special spelling.

**Batch 209 (docs/notes/batch209.md)** - tu_00260250 func_00261DB0, the tu_001B5390 font
callbacks func_001BA1F0 / 97C0 / BDA90, tu_00329680 func_0032B650 (parked 99.9%):
- *A constant and a converted int in swapped FPRs*: the constant gets the lower FPR when the
  conversion appears first in the source; a local for the int (`m = r->f19 - 1; 14.0f *
  (f32)m`) or an earlier use of the constant turns it round - write the conversion inline.
- *`(u8)(x != NULL)` as an if condition* keeps a materialised `sltu v0, zero, v1; beqz v0`
  (`!= NULL`, `== 1`, `> 0` give a plain `beqz v1`).
- *`else { return; }` before one shared call*: arms that all end in the same call give the
  original's `b` to one `jal` with the call written once after the chain.
- *u32 texture coordinates* zero-extend in the GS UV word (`dsll32; dsrl32`); declared u first.
- *Clamp as a ternary* `t = t < -w ? -w : t;` where the `if` form changes the delay slot.
- *Range test of a u8 state*: `(u32)(st - 4) < 3` gives `addiu; sltiu at` in place.
- *Doubling as `<< 1` decides an `addu` operand order*: `x * 2 + y` puts the load y in `rs` in
  every source order (also through a two-definition local or an inline); `(x << 1) + y` keeps
  the shift first.
- *A store through the block's own cast view kills a load from the block*: after
  `T329_GX->turn.f0E = q->owner` the owner is read again (an `extern u8 []` label store does not
  kill it, a volatile re-read is scheduled before the store).
- *A pad read per case*: when m2c shows the inlined pad read in several cases, write
  `trig = t329_trig(...)` at the top of each of them (once at the top: 150 instructions short).
- *Float parameters in a prototype*: their place changes the scheduling of the argument set-up
  (func_001AFF60: the two f32 scales stand after alpha in the definition; include/cmnparts.h
  still has the old order, its callers pass zeros in the trailing ints and match either way).

**tu_001C3350 joined into tu_001BF8E0; tu_0016B6D0 / tu_0016B970 promoted (batch 211; their
idioms from batch 210, docs/notes/batch210.md / batch211.md)** - the old row tu_001C3350
(4 functions) is tu_001BF8E0's tail: the merge alone first (one `units.csv` row, the `.text`
and `.bss` rows of the file map joined, four `INCLUDE_ASM` lines; sha1 OK, the same progress),
then its staging functions on the unit's own types (21 of 24 C). The view types of a staging
file are dropped for the unit's at a join: where a member's pointer type differs from the other
operand (`T1BFE.f10` is `T1BFU *`, a subtraction from `D_004E5BE0.unit`), a cast at the seam
(`(Unit88 *)e->f10 - D_004E5BE0.unit`) compiles to the same code. tu_0016B6D0 (2 C, its
same-unit callee func_0016B6D0 static) and tu_0016B970 (3 C) are units of their own; types.h's
Mov got its f32 `f68` (0x248).
- *A pointer set in several statements colours differently from one nested-call expression*
  (func_001C3350): `p = f(2); p = g(p); p = h(p);` gives the variable several definitions and
  its register is picked later; the nested form kept the parameter in s1 and the pointer in s0
  (original s0 / s3) - 83.7% -> 98.1% with nothing else changed. Try it whenever a chain of calls
  feeds one local and the s registers are shifted by one.
- *A narrow local set before a test* (`u8 v = k - 0x23C;` above `if (r->f28 & 0x80000000)
  r->f08 = v;`) moves the subtraction and its `andi 0xFF` above the branch / into its delay
  slot; the same expression inside the arm is computed after the branch.
- *Bit 31 as a word flag, not a bitfield*: `|= 0x80000000` / `& 0x80000000` / `&= ~0x80000000`
  on a u32 member gives `lui 0x8000; or; and` on the word; a `u32 : 1` bitfield gives byte
  access (`lbu 0x2B`, `dsll32 / dsrl32`).
- *An s16 zero in a clamp* (func_0016B6D0): in the `v <= 0` arm `v = 0; s->f8 = MAX(MIN(s->f6,
  v), 0);` with an s16 v keeps the re-extension of v that a literal 0 drops (83.7% -> MATCH).
- *`opt_rebuildconditionals off` around one function* (func_001C3DB0, a switch compiled as a
  compare chain plus an inline search loop): register-only 95.0% -> MATCH, found by
  `tools/pragma_variants.py`, not by hand (again: run the sweep before declaration orders).
- *`(Enum)(e != NULL)` as a loop's test* (func_001C39D0) materialises `sltu; beqz` (the
  T1BFBool rule of batch 198); `(int)i` in the index of a `u32 i` counter stops the strength
  reduction where the original computes the address in each pass.
- *Three vectors copied with `vu0CopyVector`* (func_0016B9E0): its fixed a2 explains a
  parameter moved to t2 at the entry and `addiu a0, v1, 0x10` before each `lq / sq`.
- *A negated operand kept in `rs` of an `addu`* (tu_00329680 func_0032B650, batch 211, the last
  instruction of a 0x12C0 function): the original `negu v1; sll v1, 1; addu v1, v1, v0(money)`
  came from `m = -price * 2 - -money;`. Every `-price * 2 + money` / `money + price * -2` /
  `(-price << 1) + money` spelling (casts, two-definition locals too) puts the money load in
  `rs`; `money - price * 2` is a `subu`. MWCC folds `a - -b` into `addu a, b` with a first. The
  sibling rule of batch 209 (`(x << 1) + y` keeps the shift first) did not carry over to the
  negated product.
- *A parked file's header score is its first "best N%"* (`tools/check_parked.sh`): write the
  score against the unit first; a draft's score from another context after it, without "best"
  (func_003283A0's 94.4% was an older draft's and looked like a fall).

**tu_00310490: the rows 0x310490-0x313FD0 join tu_00313FD0's unit (batch 213;
docs/notes/batch213.md)** - the merge alone first (one `units.csv` row renamed and widened, the
file map's `.text` / `.rodata` rows joined, `src/tu_00313FD0.c` renamed by `git mv`, 27
`INCLUDE_ASM` lines; sha1 OK, the same progress), then batch 212's 27 staging functions pasted in
front of the old ones: 76 of 78 C, sha1 OK at the first build.
- *One `.rodata` column across tables and strings*: the merged unit's C emits 0x398410-0x3986B0:
  ten jump tables, the glyph table D_003985F0 and four 1-4 byte strings (defined in C between
  the front's last function and func_00313FD0, see section 5 "Short strings spaced 8 apart"),
  func_00315240's jump table. Data sections keep source order, so a definition placed between
  two functions lands between their tables.
- *An `.sdata` column of one initialiser template* (func_003126C0's `T310Col col = {{0x80, 0x80,
  0x80}, a};`, 0x39C294-0x39C298) next to `.sdata` items that stay asm (D_0039C290 before it,
  D_0039C298 after it): built at the first try.
- *`tools/static_scan.py` counts a staging file's calls*: delete the promoted staging file
  before the scan (with it 0 candidates, without it 4; func_003108B0 / 0x311390 / 0x312720 are
  static now, func_00312030 stays global - batch 212: static gives func_00312670 84.2%).
- *A shared declaration for callers with their own views of one record*: an incomplete
  `typedef struct T310Pl T310Pl;` in the owner's header and `(T310Pl *)&W.pl[0]` at the
  callers' calls (func_00311E40; the tu_00197AB0.h pattern) - no code change in any unit.

**tu_0030BFF0: the rows 0x30BFF0-0x310490 join tu_00310490's unit (batch 219; idioms from batch
218, docs/notes/batch218.md, batch219.md)** - the same two steps as batch 213 (the merge alone:
`units.csv` row renamed and widened, the file map's ten `.text` rows joined, `git mv` of the C
file, the header `include/tu_00310490.h` -> `tu_0030BFF0.h` and the parked directory; sha1 OK, the
same progress), then batch 218's 31 staging functions over their `INCLUDE_ASM` lines: 107 of 109
C, sha1 OK at the first build.
- *A run of GS sprites through a `static inline` helper* (tbf_sl / tbf_slc / tbf_g4, one copy in
  the unit): written out, the last slice's position word had its `or` operands swapped (99.6%, no
  spelling of the expression fixed it); the stores of one slice in an inline with `PX(w + x)` /
  `PY(h + y)` in its body matched all six frame functions and the nine-slice ones at once. Give the
  helper what the stores compute (a quad's edges x0, y0, x1, y1, not x, y, w, h: 99.3% -> MATCH),
  and read a colour through a pointer in the helper's body when the original reloads it per slice.
- *Scale a parameter in place*: `h = SY(h);` keeps the value in the parameter's s-register; a new
  local rotates the parameters' registers (80.9% -> 99.6%).
- *A sweep pragma accepted*: func_0030C330 matches only with `#pragma opt_dead_assignments off`
  (push / pop around it, said in its comment; plain C 99.2%, only two `or`s reversed).
- *A K&R definition keeps calls without a prototype legal*: func_0030D170 is defined
  `void func_0030D170(x, y, z, w, h, a, k) int x, ...;` above two callers that pass seven and
  eight arguments - the old `void func_0030D170();` declaration could go.
- *`.data` and `.sdata` from C beside asm data of the same rows*: the units.csv columns
  0x36E160-0x36E1A0 (a table of eight function pointers and one of eight `char *` to labels of
  another unit's `.rodata`, defined in address order) and 0x39C290-0x39C298 (`u8 D_0039C290[4] =
  {...}` at the head, then func_003126C0's initialiser template): the rest of the `.data` row
  stays asm (func_0031B3D0 / 0x315430 are asm). sha1 OK at the first build.

**Field / effect untried functions (batch 219, docs/notes/batch219.md)**
- *An inline's return value is numbered at its expansion, after the declared locals*: Field's
  func_0018FF00 had every s-register rotated with two `fld_cell` lookups and no declaration
  order (120 tried) moved them; the lookups written out (`if (c == NULL || ..) a = NULL; else
  a = ((FldCell **)h->f4)[..];`) let the declaration order act: `a, b, h, ia, ib` matched.
- *A stack word read byte by byte inside a loop with calls is hoisted only as a union member*:
  `union { u16 w; u8 b[2]; } t; t.w = *(u16 *)c; .. e->f8 == t.b[0]` gives the original's
  `lbu s5 / s6` in the preheader; `u8 t[2]` or `((u8 *)&t)[0]` of a `u16` re-reads it in every
  iteration (func_0018E700, 84.4% -> 91.7%).
- *One `and` with its operands swapped in every operand order*: one operand through a
  block-local `u8 v = ..;` (func_0018F590).
- *Packet words through an inline that returns `p + 4`* keep the original's unfolded `addiu
  v1, a0, 0x10; addiu s0, v1, 0x10`; `p += 4` folds the two adds (effect func_001D3350, the
  pk_ad rule for 32-bit words).

**tu_0027B5C0 (+ the row tu_0027C0C0) and tu_00278E50 promoted (batch 221; idioms from batch 220,
docs/notes/batch220.md)** - the one-function row tu_0027C0C0 joined tu_0027B5C0 (its handler
table D_0036C990 holds 0x27B910-0x27BE90): the row change alone first (sha1 OK, the same
progress), then `tools/promote.py`; tu_00278E50 a unit of its own with `.rodata`
0x38C260-0x38C320 (two C jump tables and one of the asm func_0027A620 between them). Both sha1
OK at the first build. The twelve state handlers of tu_00278E50 are words of another unit's
state table without relocations (plain data): static, as StateShop.c's.
- *Two member loads as call arguments in the wrong order (a1 first in the original)*: check
  the members' types before pinning a chain. `func_00244840(p->se, p->h)` (both parameters
  `int`) loaded a0 first while `se` was `int` and `h` `u32`; with `u32 se` the original's
  order came out (func_0027BE90; every other user of the field still matched).
- *A call argument equal to a constant just stored* (`addiu a1, 0x107; sw a1, 0x14(s0)` and
  a1 still set at the `jal`): pass the constant, not the member - the member is reloaded after
  the other stores (func_0027BDE0).
- *A `u16` parameter used in two branches*: MWCC puts the `andi 0xFFFF` at each use, not at
  the entry (func_0027B860); a single use at the top gives the entry `andi` (func_0027B6A0).
- Known forms that applied at once: the search loop (`r = p; if (found) break; r = NULL;`,
  batch 143), `lq / sq a2` = vu0CopyVector, the event-script argument inline (`tde_arg`),
  tu_001E2F60's class handler (`op < 8`, table word, NULL test, call).

**sc_ctrl's untried functions under 0x400 (batch 221, docs/notes/batch221.md)** - 14 of 16
match (0x1C10 bytes), 0x183A20 (91.0%) and 0x188660 (93.7%) parked:
- *A switch's compare chain is the case labels in reverse source order*, also inside a group of
  labels: the chain `9, 0x10, 0xE, 0xC, 0, 0x11, 0xF, 0x12, 0x13, 7` is `case 7: case 0x13:
  ... case 0: case 0xC: case 0xE: ... case 9:` (0x1836C0, 0x184840's 56-label chain); an
  if / else-if chain gives `bne` per test instead (0x183A20's five fixed cases).
- *`beq` to the `== 2` arm with the else arm's load folded (`lw 0x2DDC(v1)`)*: write the test
  negated, `if (D_004E2DC0[0] != 2) m = D_004E2DDC[0]; else m = D_004E2DDC[...]` (0x1836C0;
  `==` / a ternary / an inline give `bne` and an unfolded `%lo`).
- *"inconsistent: D_004C9528" on a byte read-modify-write*: the original addresses the byte
  through another symbol's base, `((u8 *)&D_004C7840)[0x1CE8] &= 0xC7;` (0x184CF0; the plain
  `D_004C9528[0]`, a volatile, an inline or a local pointer stay at 91.1%).
- *A recomputed address per access in a loop that MWCC would strength-reduce*: `(u32)` on every
  index (`D_004C7850[0][(u32)(i + 0x24E)]`, `unit[(u32)i]`) - §6 "Loop pragmas as plain C"
  (B) for all four accesses at once (0x183D70: 33.6% -> MATCH).
- *A cell range test*: `x0 <= c.x && c.x <= x1 && z0 <= c.z && c.z <= z1` keeps the compares in
  `at` (0x186C50 / 0x186F00, 0x188660's first loop); `c.x >= x0 && x1 >= c.x && ...` puts them
  in a GPR (`sltu v1; bnez v1`, 0x188660's second loop).
- *`lw 0x8(v0)` after `&unit[i]` (the `+8` not folded into `%lo`)*: a block-local `Unit88 *u =
  &D_004E5BE0.unit[i]; n = u->info;` (0x187C30 / 0x188120). Two 0x100 buffers at sp 0x50 /
  0x150: declared in the reverse order (`name` first gives it 0x150).
- *The order of independent statements decides register numbers* (0x1868B0, 23 -> 0 bad):
  `x = pt->x; c5.x = x / 5000; z = pt->y; c5.z = z / 5000; c1.x = ...; c1.z = ...;` then the two
  `ld / sd` copies, then `u->f40 = c5; u->f46 = c1;` - the cell stores last let the copies'
  loads move up, and z defined after the first division takes the lower register.
- *`opt_rebuildconditionals off` around a function* (0x1876E0, as func_00186880): keeps a
  branchy `if (f & 0x10) w = 0; else w = 1;` and the value form `live = (fl & 1) && !(fl &
  0xC40002); if (live)` (`sltu; xori; beqz`); without it 93.7%. Byte arguments read into `int`
  locals before both float products (`int cx = (u8)p[2];`): both loads come before the first
  store.
- *A u8 member times a float without a cast* converts as unsigned (`srl; andi; or; cvt.s.w;
  add.s` around a branch): write `1000.0f * (int)c.x` (0x188660, 0x189F80).
- *A frame 0x10 larger than ours* with the same code: a local record is larger than its used
  fields (0x1876E0's ScSlot is 0x20).
- *`int m` against `u32 i` in a loop test*: `i < m - 4` (a conversion) is hoisted into s7 by
  MWCC's loop-invariant motion; `u32 m` keeps it in the loop like the original (0x183A20).
  `#pragma opt_loop_invariants off` does the same but un-hoists every other invariant.
- *Two record arrays indexed beside a pointer loop* (MotionManager 0x177750): when the
  original's increments come in an order the indexed form does not give, walk them with
  explicit pointers and copy the original's init / step order into the `for`
  (`for (h = .., a = .., i = 0, b = ..; ..; i++, h++, b++, a++)`).

**tu_001AD1A0 (three map rows as one unit) and tu_00268030 promoted, study 216's fix files
applied to tu_002C2160 (batch 215; idioms from batches 214 / 216, docs/notes/batch214.md,
batch216.md, batch215.md)** - the file map's rows tu_001AD1A0 / tu_001AD7E0 / tu_001ADFD0 joined
into one row and one C unit 0x1AD1A0-0x1AE940 (the row change alone first: sha1 OK, the same
progress; `config/functions.csv`'s tu_name set for the old rows), then `tools/promote.py`: 9 of
10 C. tu_00268030 (4 of 5 C) is a unit of its own. tu_002C2160: the three fix files applied with
`tools/apply_variant.py`, their heads' declarations moved to the unit's lists by a small script;
the `.rodata` column widened to 0x38E860-0x38E978 for the two new C jump tables
(`tools/rodata_range.py` proposed 0x38E634-0x38E978: its start is a splat label inside an extern
table - dropped, as §5 says; the end is the next extern item). sha1 OK at the first build.
- *A `.rodata` table read as a call argument: declare it `const`* (study 216 rule 1): in a call
  with a stack argument (`sd zero, 0(sp)` for the ninth word) whose x / y come from a `.rodata`
  position table, the original issues the table's `lui` before the `sd` when the first argument
  is a pointer load; `extern int T[][2]` puts the `sd` first, `extern const int T[][2]` gives the
  original (func_002C69E0 / 0x2C7350 / 0x2C5FC0 MATCH; the twins func_002C44C0 / 0x2C4840
  94.6% -> 97.3%, MATCH since batch 322, with `extern const T2C2Pos D_0038E800[8];`). Arms whose first argument is a
  global keep the `sd` first either way. A `.data` template copied as a whole stays non-const
  (const makes the copy `lq / sq`). The same family as "A `const` table extern decides which
  filler the scheduler takes" above.
- *An argument read volatile, a pin* (study 216 rule 2; accepted like func_001F8580's volatile
  parameter, the functions' comments say so): in `f(b, ID[i], X[i][0] - 2, X[i][1] - 2, 0, 0,
  0x80)` inside a loop the original sets the last register argument (t2 = 0x80) before `a2 = x -
  2`; only `*(volatile int *)&ID[i]` inside the argument list gives it with every register exact
  (offset index: `((volatile int *)ID)[i + 2]` - `&ID[i + 2]` loses the strength reduction). As a
  statement before the call it swaps the loop's pointer IVs. No plain spelling found
  (docs/notes/batch216.md section 2 lists the ruled-out ones).
- *A product used twice is assigned twice* (func_001AD7E0, batch 214): `fh = 16.0f * s;` before
  its first use and again (same value) before the third packet; with one definition MWCC folds it
  and the product lands in f0, the original has f1. The same for an int: `l = (f32)w * v2; ...
  GX(l + x)` then `l = (f32)w * v;` for the next bar gives `addu v1, v1, s4` (length first);
  `(int)(...) + x` written inline always gave the operands the other way round.
- *`T *const r = &global` in every function of a small unit* (tu_00268030): one base register
  for all accesses; the plain pointer folds the first read into `%lo(D+2)` (func_002691A0 72.7%
  -> MATCH, func_00268030 21.7% -> MATCH).
- *An inline used inside a loop and once after it* (func_00268130): cmnparts.c's texture choice
  (`if (t == -1) t = tex; else if (n != 0) t = tex;`) gives the right code after the loop, but
  inside the loop the original keeps a redundant `b` to the join after the second arm; the arms
  written as early returns (`if (t == -1) return tex; if (n != 0) return tex; return t;`) match
  both places.
- *Store order moves the loads* (func_002690B0): the original loads e->f84 before e->f82 and the
  cap e->f80 after the mult - the source order of the record's stores f0, f2 (the index), f4,
  f6, f8 with the base record read into a local first; other orders 70-93%.
- *A shared prototype whose parameter order changes*: change the header, the parked definition
  and every parked caller in one step (func_001AFF60: two parked files, scores unchanged); a
  parked staging file of the other lane that calls it blocks the change until it moves
  (batch 211).

Later in batch 215, two large functions of tu_002C2160 from scratch as templates (func_002C5390
0xAC0 in 6 runs, func_002C8EA0 0xD90 in 3 runs; docs/notes/batch215.md):
- *A callee that must stay global* (func_002C5390): with its static callee func_002C3AD0 defined
  above, MWCC knows the callee's registers and keeps `W.f340++` (stored in the jal's delay slot)
  in a0; global, the original's v1. The opposite of the usual "static callee" rule - the
  definition carries a comment, and `tools/static_scan.py` lists it as a candidate: leave it.
- *A clamp inside the call argument* (func_002C5390): `func(T2C2_MAX7(c->f74 + m), ...)` puts
  the stack argument's `sd zero, 0(sp)` into the clamp branch's delay slot; a separate
  `if (m > 9999999)` statement does not. `m = c->f78;` before the call loads f78 first and keeps
  f74 the first operand of the addu.
- *An `if / else` instead of an early return* when both paths end in the same store: the
  original's shared tail is one `b` to the join.
- *Groups of interpolators indexed by a row* (func_002C8EA0): `(&W.lerp[g])[k]` gives the
  original's `%lo(&W.lerp[g].member) + k * 0x14`; `W.lerp[g + k]` computes `(g + k) * 0x14` and
  keeps &W in a register (62.6% -> 95.0%).
- *A pointer into an int array of a struct by index*: `(int *)&W.f34C + k` keeps the folded
  symbol (`%lo(D_005C509C)`, then `addu k * 4`); `&(&W.f34C)[k]` or `&W.f34C + k` without the cast
  gives `&W + 0x34C` (95.0% -> MATCH).
- *A u8 parameter passed through without an andi* (func_002C8EA0 -> func_002C7EC0 ->
  func_0031B090): every function of the chain takes the value as u8; one int in the chain puts
  an andi at every use (and changes the s-register order) or, with the outer one int, moves the
  caller's lbu of the argument.
- *An interpolator re-aimed from where it is drawn* (func_002C8EA0, the parked func_002CBBD0):
  `t2c_put` (cur and tgt, len / time 0, both alphas) then `t2c_to` - the original's 12 stores
  interleave cur and tgt with time and len before a0 / a1. `t2c_at + t2c_to` and 140 store
  orders stayed at 94.9%; the put + to pair gave 99.9% at once. Look at whether the first group
  of stores already writes tgt.

**tu_0034D1E0 promoted (batch 223; idioms from batch 222, docs/notes/batch222.md)** - the
treasures state's page drawing, 21 of 25 C, a unit of its own (the file map's text row). The
`.rodata` row was cut first (the row change alone: sha1 OK, the same progress): tu_0034D1E0
0x399F50-0x39A270, tu_003524F0 0x39A270-0x39A2D0, `unknown_0039A2D0` up to 0x39B568. units.csv
holds one range per section, so of the two C stretches only 0x39A190-0x39A270 (two strings and
the two C jump tables) came from C at first. **Since batch 233 the C file's `.rodata` starts at
0x399F50** (the whole 0x399F50-0x39A270): the tables D_00399FC0 / D_0039A000 / D_0039A0B0 /
D_0039A140 are const objects of the C file in address order and "%d" is a literal; the folded
labels other code uses (D_0039A001, D_0039A0A9, D_00399FC8 ..) became `base + offset` through
`config/reloc_addrs.txt` (§6 "A table with folded labels as a C const object").
`INCLUDE_RODATA` cannot place them (mwccgap's `const u8 X[n]` is 16-aligned from 16 bytes on;
D_00399FD4 and D_0039A14C are not). `.data` / `.sdata`: the two initialiser templates. sha1 OK
at the first build. `tools/static_scan.py` listed nine: eight are static, func_0034F9B0 stays
global (static, its only caller func_0034FA70 keeps `cur` in a1 across the call: 33.3%).
- *A switch that maps a value with an empty case 0 and `a0 = 0` in the range test's delay slot*:
  an inline with an int result set to the default first, `int m = 0; switch (k) { case 0: m =
  0; break; ... } return m;` (returns in the cases: 77.7%; func_00350730, func_0034FAA0).
- *One value tested before the jump table* (`bne s0, 0x1A` ahead of `sltiu`): test it in the
  caller outside the inline, `if (k == 0x1A) n = 0x18; else n = t34d_chr(k);` (a ternary
  97.6%).
- *A constant-bound loop guarded twice* (`slti at, i, 0x36; beqz` before and after the second
  IV's init): the enum counter of rule (A) with `i = 0; cbp = 0x2540; if (i < 0x36) { for (; i <
  0x36; i++) ...` (func_00350B30; the plain for 76.4%, an int counter 40-44%). The same double
  guard with a variable bound: `i = 0; if (cnt > 0) { for (; i < cnt; i++)` (func_0034E960).
- *A u8 parameter masked again at a call* (`andi t2, s0, 0xFF` after the argument moves): an
  int copy after the first call, `n = cur;`, the bit test on n, `(u8)n` as the argument
  (func_00351C30, 97.3% -> MATCH).
- *A u8 parameter and a later value in swapped s7 / fp*: an int copy declared FIRST and assigned
  right after the later value, `int al; ... tex = func_00107000(..); al = alpha;` (func_00351E80).
- **A table with folded labels as a C const object** (batch 233): asm elsewhere that reads
  `D_0039A0A9` (a label inside the table D_0039A000) cannot link to a C definition, which has only
  its base symbol. Give every such hi / lo pair a splat override in `config/reloc_addrs.txt`,
  `rom:0x<vram - 0xFF800> reloc:MIPS_HI16 symbol:D_0039A000 addend:0xA9` (and the same with
  `MIPS_LO16` for the lo instruction); splat then writes `%hi(D_0039A000 + 0xA9)` and the inner
  label disappears. Then the tables become `const` definitions in address order between the
  functions whose `.rodata` sits around them (data keeps source order; MWCC 16-aligns arrays of
  16 bytes or more, a 3-byte string literal is 4-aligned). A `const` table changes the code of
  its readers (the loads leave loops): a parked reader may need a non-const view, `#define
  D_00399FC0 ((T34DFrame *)D_00399FC0)` (func_0034DEF0 15.4% -> 16.3%).
- *Store blasts of an interpolator from `tools/case_stores.py`*: the stores of one `lerp[k]` came
  out right only as cur[0..3], tgt[0..3], time, a0, a1, len in one inline (`t34d_from`); the
  draft's at / to order (time between) gave 98.4% (func_0034D1E0, 24 cases, MATCH in 2 runs).
- **A no-op cast stops the reuse of a bit test's index math** (batch 233): the original
  recomputes `i % 8` / `i >> 3` in the arms after `if (own[i >> 3] & (u8)(1 << (i % 8)))`; plain
  C, `n = i` copies, inline helpers for the test or the positions, `continue` / else forms all let
  MWCC reuse them (76.6%, 36 instructions short). Writing the arms' positions as `x + (s32)i % 8
  * 0x1E`, `y + (s32)i / 8 * 0x24` (the test unchanged) gave the original's recomputation and
  length (90.1%, 779 of 779); loop 4's positions and u / v as locals then 97.0% (func_00351000,
  parked; only loop 2's register numbers left). On the open 0x22DAF0 item (StatePostBattle) the
  store `D_004E188E[(s32)id >> 3] |= (u8)(1 << ((s32)id % 8));` after a plain test brought back
  39 of its 51 missing instructions (74.4% -> 74.6%).
- *A grid of IVs*: `py = y; for (i = 0, base = 0; i < 5; i++) { px = x; for (j = 0; j < 3; j++)
  { .. px += 0x48; } base += 3; py += 0x36; }` with `ids[base + j]` (85.1% with `i * 3 + j`).
- *A float clamp with the trunc in both arms* (`c.le.s; bc1t; b; trunc` / `mov.s; trunc`): `fx =
  18.0f > fx ? fx : 18.0f; x = fx;` (`MIN(fx, 18.0f)` 99.4%, `if` forms 97.2%).
- *`srl` / `sltiu` on a counter and the unsigned int-to-float path*: the `.bss` field is `u32`.
- *The text buffer of sprintf / func_001471D0*: `u8 buf[0x108]`; `int tw; int th;` in that order
  gives the original's stack slots.

**The open units' leftovers (batch 225, docs/notes/batch225.md)** - nine functions MATCH in
Field, effect, SceneTitle and sc_ctrl, most in one or two runs.
- *An `||` chain of compares that keeps every `sltu`* (`xor; sltu; sltu` per term, the result
  normalised before the next test): a boolean inline that returns **u32** (s16, u64 and long
  do the same), `static inline u32 fx_neu(int a, int b) { return a != b; }`, then `ok =
  fx_neu(..) || fx_neu(..); ok = ok || fx_neu(..);`. An int return folds the extra `sltu`
  (effect func_001D1480).
- *An int view of a function whose file-scope prototype returns u64*: a block-scope
  prototype inside the one function, `int func_001072F0(void *);` (a second file-scope
  prototype is "redeclared"; func_001D1480).
- *Rule (B) of "Loop pragmas as plain C" on a call argument*: `&D_0057E7D0[(int)i]` with
  `u32 i` keeps the index multiply in the loop instead of a pointer IV (func_001D1740, 96.6% ->
  MATCH).
- *A UV / XYZ word written through a NULL-tested pointer* (`addiu v0, s3, 0x28; beqz v0`
  before the `sd`): an inline taking the destination and a POINTER to the two ints,
  `st_uvp(&p[5], &iv[0])` with `if (d != NULL) *d = SCE_GS_SET_UV(v[0], v[1]);` (two int
  values instead of the pointer: 93.6%). With it, the pack and its entry table as a local
  struct that is stored and never read (`StPk { CpBuf *b; CpEnt *e; }`, SceneStageSel's
  SsPk) gives the original's extra frame slots (SceneTitle func_002A7270).
- *A compare-chain switch that starts at 0xFF*: the cases in source order 0 .. 0x2E, then
  an empty `case 0xFF: break;` last (batch 221's reverse-order rule; without the 0xFF case
  the compiler makes a jump table; sc_ctrl func_0018A5A0).
- *A pointer argument sign-extended (`dsll32; dsra32`) where the original only moves it*: pass
  the local the pointer came from, not the global it was just stored to (`buf`, not
  `D_0039C588`; effect func_001CDD10). The same function: a table record through a block
  pointer `Info64 *r = &D_004C7844[0][k]; k = r->f2;` loads the table after the index.
- *Field func_0018E700*: the union local declared before the byte array (stack slots) and
  the copy `t.w = *(u16 *)m` in the else arm.
- *A complete unit's `.rodata` from C*: four `const QVec` tables in address order with a
  units.csv range (tu_003498E0 0x3996B0-0x399710); `tools/rodata_range.py` lists items that
  the C file declares `extern` as "keep it an extern" - that only means the file does not
  define them yet; when the unit has no other user, define them.

**The KO panels of tu_002691D0 (batch 226, harness; copied in batch 227, docs/notes/batch226.md)**
- *A variable assigned twice in a loop body is not hoisted*: `y = off + 0x99` assigned again
  before the inner loop keeps its scaling inside the player loop as the original does (one
  assignment: MWCC hoists the whole `T26A_SY(..)` out, 66% -> 96.5%; func_0026A520).
- *A division in both arms of an if inside a loop*: an int local `y = (int)py;` assigned in
  each arm keeps the `/ 480` per arm; the same expression written in both arms is hoisted out
  of both loops (func_00277A00).
- *A static callee keeps FPU temps too*: with func_00276980 static and above its caller, MWCC
  keeps a count in t6 and `36 * (n - 1)` in f3 across the call (global: s7 / f20, a bigger frame).
- *Lerp constants are folded differences*: 0x3E999998 is `(3.5f - 3.2f)`, not `0.3f`
  (0x3E99999A); 0x40C33334 = `(9.6f - 3.5f)`, 0xC119999A = `(3.2f - 12.8f)` (func_00276CA0).

**The board-game rule units tu_002889A0 .. tu_00289F90 (batch 228, harness; copied in batch 227,
docs/notes/batch228.md)**
- *Rule (B) in three more shapes* (an index with a signedness conversion is not strength-reduced):
  `path[(u32)i]` in an unrolled init loop (each copy adds `i + k`), `path[(u32)(depth + r)]` in a
  recursive loop (no hoisted `base + depth`), and an inline with a **u32** parameter
  (`t28a_home(u32 k)`: `k * 0x30` computed in each arm). The same inline with u32 broke another
  function of the next unit (43.9%): the parameter type is per call site, not a house style.
- *A chain whose branches join at a `b` to the epilogue before the else arm*: end the arm with
  `return;` - `if (t) { if .. else if .. else ..; return; } switch (..) {..}` (func_0028A5F0).
- *A materialized `t = (k < 4)` with the 0 in the delay slot* (`slti; beqz at, L; daddu v1, zero;
  addiu v1, 1; L: beqz v1`): `int t = 0; if (k < 4) t = 1; if (t)`.
- *The load order of a compare's operands*: `else if (D_004E2DF4 > D_004E2E3C)` loads E3C first;
  written `E3C < DF4` it loads DF4 first.
- *A struct view of a small block must be over 8 bytes* or MWCC addresses it through gp; an
  incomplete-array view of one byte of it is hoisted out of a loop where the original reloads it
  (func_002889A0).
- *A value read before a call*: `v = price; price = v + f(sq);` loads before the `jal` as the
  original; `price += f(sq)` loads after it.

**Promotions (batch 227, docs/notes/batch227.md)**
- *A caller that passes an argument already in a0*: an asm caller with no `move a0` before the
  `jal` may still pass its own parameter, which a0 holds untouched since the entry. Read the
  callee's entry before giving it a `(void)` prototype: tu_001A1EB0's parked func_001A36D0 rose
  60.0% -> 80.0% once `func_00270420(p)` replaced `func_00270420()`.

**tu_00277F50, tu_003524F0, tu_00352680, tu_00352ED0 (batch 230, harness; copied in batch 229,
docs/notes/batch230.md "New idioms")**
- *A struct copy the original does as a `lw/lw/sw/sw` loop* (8 bytes a turn, a count in a3,
  `bgtz`): copy through a cast of an `extern int D[]`, `T pm = *(T *)D;` - an extern of the
  struct type itself is 16-aligned and gives an unrolled `lq/sq` copy (func_003537D0, 0x48 bytes).
- *A table view macro at each use instead of a pointer local*: `#define T6(k) ((Row6
  *)D_006145B0[k])` in every access gave the original's registers and `k * 3` order where a
  `Row6 *t = ...;` local did not (func_00353370, func_00353520, func_003537D0).
- *A constant address the original keeps in a saved register over a loop (LICM)*: a pointer
  local set in the for-init after the counter, `for (i = 0, m1 = D_004C4470; ...)` (the order
  `m1, i` 97.1%; `m1 = ...;` before the loop puts the `lui / addiu` together; func_00352BB0).
- *A second phase that reuses the registers of earlier locals*: declare all of them at the
  function head and permute the declarations (func_00352BB0: one of 24 orders matched the
  s2..s5 reuse; block-scope locals gave the reverse order).
- *Stack layout*: locals declared later get the lower stack addresses (func_00352740: v, w, m,
  m2 -> m2 at sp+0xB0, m 0xF0, w 0x130, v 0x140).

**tu_00278E50's state steps (batch 229, docs/notes/batch229.md)**
- *`x == 1 || x == 2` that the original keeps as two compares* (`beq 1; bne 2` on one load):
  MWCC fuses the plain spelling into a range test `addiu -1; sltiu 2`; reading the byte through
  two spellings of one symbol, `D_005C1CDA[0] == 1 || *(u8 *)D_005C1CDA == 2`, keeps the two
  compares and one load (func_0027A620).
- *A stage id read after a store to a GameState record* (`sb` first, then `lw` of the mode word):
  stg_cur() through the member `D_004DEAB0.f4310` (the record store may alias it, so the load
  stays after it); the mode test right after through `D_004E2DC0[0]` (a second symbol: loaded
  again, as in the original). types.h's stg_cur() lets the scheduler lift the load above the
  store (func_00278FD0 case 11).
- *A switch's default `t = 0` before the load of the switch value* (a macro without its own
  `t = 0`): changes the colouring of the load's index / base temporaries (func_00278FD0 case 6).
- *The stage-row search (t1bf_find form) that calls stg_cur() itself with the row as its
  argument*, `t278_pos(D_004E2DC4[0])`: the row id is loaded once (delay slot of the mode test)
  and kept in v1 across the loop, the row pointer recomputed after it; the row pointer then
  assigned before the id read (func_00278FD0 case 13).
- *Three induction registers of a loop over two tables*: the value read first in the loop body
  takes the first one (t3): `int id = T278_TBL->st[k].last;` before the record test gave the
  original's t3 = row / t2 = records / t1 = searched row (func_00278FD0 case 3).
- *Several jump tables in one function*: MWCC emits them in .rodata in reverse source order
  (the last switch at the lowest address).

**sc_ctrl's 0x182BE0 and 0x188EC0 (batch 231, docs/notes/batch231.md)**
- *A parameter the function never reads itself still keeps a0 busy*: the original's first a0 use
  is the argument of a call (`func_00203690(a)` at the end); without the parameter MWCC uses a0
  as a temporary everywhere (0x182BE0: 48.7% -> 89.7% from that alone).
- *A `daddu rN, zero, zero` for a counter set before a loop scheduled too early*: put the `n = 0`
  into the loop's for-init, between the pointer and the index, `for (g = grp, n = 0, i = 0; ...)`
  (0x182BE0; no order of the five statements before the loop moved it; `g, i, n` 99.7%).
- *Two stores of one value to separate labels come out in REVERSE source order* (`D_004E2F8C[0]
  = 450; D_004E2F90[0] = 450;` gives the 0x2F90 store first). **mwcc_try masks the labels and
  says MATCH for both orders**: only the build's sha1 shows it (`word at 0x182DFC: built ...2f8c
  original ...2f90`). Since batch 235 mwcc_try prints a `LABELS:` line under such a function (§3).
- *A callee's u8 return used without `andi`*: declare it `int` locally (the definition keeps its
  u8 on its own unit's view) - with u8 the caller masks v0 (0x182BE0's func_001F9030).
- *A loop whose invariant addresses stay inside the body, but one address sits in an s-register
  from the guard on*: `#pragma opt_loop_invariants off` around the function and that address a
  local set inside the guard, `i = 0; if (n != 0) { fl = &D_0058E0B3; do {...} while (i < n);
  }` (0x188EC0; with LICM on, MWCC hoists the map bases into s1 / s3 instead: 72% -> MATCH).
- *`lq a2, 0(v0); sq a2, 0(a1)` with a1 = &local set first* is vu0CopyVector(&pos, f(i)), as in
  §6 "A 16-byte copy" (a struct assignment copies through v0 with the address after the call).

**sc_ctrl's 0x1851C0 (batch 233, docs/notes/batch233.md; MATCH in 9 runs)**
- *An 8x-unrolled loop with an unsigned test (`sltiu .., 0x79` after `+ 8`) but signed `% 8` /
  `>> 3` in the body*: ONE `u32 i` counter (the same one an earlier `sltu` loop uses) and the body
  as an inline with an `int` parameter, `for (i = 0; i < 0x81; i++) sc_bclr(i);` (an `int` counter
  gives `slti` and 13 instructions more, a `u32` one in the body `srl` / `andi`). The count is
  the `sltiu` constant + 8: the remainder after the loop does the last one.
- *The remainder of an unrolled loop addresses `D_004E186E` (offset folded) while the body uses
  `0x2DBE(&D_004DEAB0 + ..)`*: the direct GameState member, `D_004DEAB0.pad2648[0x2DBE - 0x2648 +
  (n >> 3)]`; a cast view keeps 0x2DBE in the remainder's offset too.
- *A record read as `addu a1, s1, i; lbu 8(a1)` in an unrolled copy*: `(b + i)[8]` (`b[8 + i]`
  97.5%; `(&r->f08)[i]` through a second pointer variable moved the head's registers).
- *Stores of 0 to many separate labels*: the masked harness says MATCH for any order; the build
  showed MWCC emits them in lui PAIRS with each pair after the first swapped against the source
  (source B4, B0, C8, C9, CA, .. gave B4, C8, B0, CA, C9, ..). mwcc_try's `LABELS:` line (batch
  235) names the first wrong one; `mwcc_try -f F --diff` (`<lo D_..>` names) shows the order; a chained
  float store `A = B = f()` stores B first (`D_004E2FA4[0] = D_004E2FA0[0] = f()` for FA0, FA4).
- *A static callee's u8 result stored unmasked by its caller*: declare the definition `int`
  (`static int func_00184840`, `return p[1];` / constants - its own code unchanged).

**The engine's front: mode loop, CD read queue, display / DMA (batch 234, harness; copied in
batch 235, docs/notes/batch234.md)**
- *Words shared with an interrupt handler are `volatile`* (tu_00100DE0's D_0039C3A8 / 3AC / 3B0 /
  3F0 / D_0039C384): the original keeps every store in place and reloads a word right after
  storing it. Other units may keep a plain `int` view.
- *An A+D packet on the stack, the pointer advanced before the stores*: `static inline u64
  *t100_ad(u64 *p, u64 v, u64 r) { p += 2; p[-2] = v; p[-1] = r; return p; }` over a `T100Ad
  buf[N]` (a struct of two u64) gives the original's `addiu v0, v0, 0x10` chain; `p[0] = v;
  p[1] = r; return p + 2;` is one qword ahead (69.9%), plain stores fold into sp offsets (20%).
- *libgraph's register structs (sceGsDBuffDc: PMODE, DISPFB, DISPLAY, FRAME, ZBUF) are u32
  bitfields* (lbu / sb, lhu / sh, lw / sw); u64 fields give ld / sd and a sign extension.
- *A 2-iteration loop over `disp[i]` is unrolled* with one base register for disp[1] and a
  whole-byte field stored directly; straight-line `disp[1].x` uses `%lo(sym)+0x28` at every access.
- *0x3991A2B5 is `(1.0f / 60.0f) * (1.0f / 60.0f)`* (`1.0f / 3600.0f` is ...B4).
- *The operand order of a compare decides the load order*: `D_0039C384 > D_0039C390` (the
  volatile word loaded last) where `D_0039C390 < D_0039C384` did not match.
- *A local pointer set just before a group of uses* (`b = &D_0039EC20;`) keeps the address in an
  s-register across the next call; the same pointer set at its declaration gave 76%.
- *CD queue*: an `||` early return gives `bnez; nop; b epilogue+4`; a global count incremented
  after the member stores (not `k = n++`); a pointer bubble sort compares `a > b`.
- *A pragma sweep before parking a large function at 95%+*: func_00100FC0's last 4 instructions
  (a giftag stored sp-relative instead of through the packet pointer) went with
  `opt_dead_assignments off` around it, found by one `tools/pragma_variants.py --set all` run.

**The stage draw rows and the timed reactions (batch 236, harness; copied in batch 235,
docs/notes/batch236.md)**
- *An unaligned u64 store (`sdr` / `sdl` at +4)*: a struct with a u64 at offset 4 under
  `#pragma pack(4)` (tu_00208EC0's 0x2090C0 / 0x2093D0; a load from an aligned u64 table stays `ld`).
- *An LCG draw whose stored seed stays in a register for the next draw* (no reload of SPR 0x15C,
  the store in a branch delay slot): the draw as one comma expression, `(SPR = SPR * K + C, (SPR
  >> 16) & 0xFFFF)` (tu_0020A1F0.c's `T20A_RAND`), not an inline that stores and returns
  (func_0020A5E0).
- *A branchy 0 / 1 that must stay branches* (`beqz; b; li 0 / li 1`, not `sltu` / `xori`): an
  **enum-typed local set in an if / else**, `T20ABool p; if (e->fB8 & 0x20) { p = T20A_FALSE; }
  else { p = T20A_TRUE; } t = T20A_E(p);` - no pragma (batch 240's lead, func_0020CFF0's form;
  it matched func_0020A1F0, parked at 93.2% under `#pragma opt_rebuildconditionals off`, in
  batch 235's first run). An `int` local, `?:` or an inline's return give `sltu` / `xori`.
- *`(u32)u8 >> 1` gives `srl`* where the u8 alone (promoted to int) gives `sra`.
- *An SPR read that must stay before a gp load of a global pointer*: read it through a volatile
  pointer, `*(volatile int *)0x70000888` (func_00208F90).

**PartsSugo6's 0x2922D0, 0x297CC0, 0x298590 (batch 235, docs/notes/batch235.md)**
- *The single-branch 0 / 1* (`slti v0; bnez v0, +2; li s, 1 (delay); move s, 0`): an enum local
  **set TRUE, then cleared in an if** - `on = PS_TRUE; if (k1 >= 4) on = PS_FALSE;`
  (func_00297CC0). The if / else form of batch 240 gives `slti $at; beqz; ...; b` here; an int
  local or `?:` gives the `slti` straight into the register.
- *A work block's base kept in a register before a branch* (`addiu a3, &D` in a delay slot, the
  member offset in the load): a pointer local initialised first, `PsWork *w0 = &D_005C1290;`, and
  `w0->img[k]` (func_002922D0). With one use and no index the pointer still folds into `%lo`.
- *A table value used in several MIN / MAX*: write the table read in each (`MAX(0, T[c].dy)`,
  `MIN(0, T[c].dy)`) when the original reloads / recomputes per use; a local shares it.
- *Two arrays filled for one call* (`s16 r[4], q[4]` of func_0028CDE0): the store order decides
  the schedule - try q[] before r[] (func_00298590: 86.6% -> 96.6%).
- *A one-byte bitfield global read as `lbu`, lui-addressed*: declare it an incomplete array
  (`extern PsFontB D_0047C0CF[];`, `D_0047C0CF[0].b1`); a scalar struct of 1 byte goes `$gp`.

**The unit-name / placement rows 0x19AD10-0x19E2E0 (batch 238, harness; copied in batch 237,
docs/notes/batch238.md)**
- *A field offset that must stay in the load's immediate* (`lbu 0x28(v1)`, `lhu 2(a0)` after
  `addiu a0, 0x1A4`, `lbu 0x1B18(v1)`): compute base + index first and take the member
  afterwards - a pointer local (`GameChara *c = &D_004DEAB0.chara[ch]; c->f28`, `T19DRec *r =
  T19D_REC(i + 0x1A4); return r->f02;`) or a struct view with a pad (`((T19DBon
  *)D_00378680)->b[id]`). The direct expression folds the constant into `%lo` or the index product
  (five functions of tu_0019CBE0 / tu_0019D020).
- *A parameter overwritten by a mode-dependent constant stays unmasked in its register*: `char
  *f(char *buf, int i) { if (mode == 2) i = 0x54; ... }` (func_0019D410 / 0x19D4B0); a `u8`
  parameter or a separate `int k = i;` masks and moves it.
- *Initialised local int arrays* give the `lwc1` / `swc1` template copies from anonymous `.data` /
  `.sdata` (tu_0019AD10's fillers; the unit's `.data` / `.sdata` ranges come from C, `--data`
  checks them); an extern struct copy gives `ld` / `sd`.
- *`if (c <= n)` gives `sltu at`, `if (n >= c)` `sltu v0`* (func_0019BC50).
- *A ternary or if / else whose first arm is the `i == 0` case* keeps the original's `bnez`
  layout (`rec[n + (i == 0 ? -4 : -3)]`, `if (!i) f |= 0x10; else f |= 0x20;`, func_0019C8B0).
- *The mode word read again after `stg_cur()`* needs the block member `D_004DEAB0.f4310`; the alias
  `D_004E2DC0[0]` is not reloaded (func_0019CDF0).
- *`(f32)(u32)u8value`* gives the unsigned conversion path (`bltz` / `srl` / `or`, func_0019CEC0).
- *One string pool per object*: two file-map rows whose functions share the literals of one
  `.rodata` row are one source file (tu_0019D020 + tu_0019D310, joined in batch 237).

**func_0019DA50, PartsSugo6 func_00290F20 / func_00291D20 (batch 237, docs/notes/batch237.md)**
- *A clamp to 1 .. n* is `MAX(MIN(n, v), 1)` (macros.h): `MIN(n, v)` gives `slti v, n + 1`,
  the outer MAX `slti 2` with the store in both arms (func_0019DA50's eight stats).
- *A 0 / 1 index from a parameter with branches* (no `sltu`): an enum-typed local set in an
  if / else (`T19DBool k; if (a == 0) k = FALSE; else k = TRUE;`), as batch 240's form.
- *One load off a second register of the same record* (`addiu a1, s6, 4` in a delay slot, then
  `lbu 0xC2(a1)`): a second view pointer of the record (`p = (T19DChr *)&c->f04;`) **set after
  the division** that precedes that read; set earlier it is scheduled first.
- *`addu base, idx` operand order for a record in an array*: byte arithmetic
  `*(GcItem *)((u8 *)c + c->fC4 * 19 + 0x2C)`; the indexed forms give `addu idx, base`.
- *`MAX(w + 0x10, 0x98)` for an address-taken w*: the sum stays in a register up to one store;
  `w += 0x10; if (w < 0x99) w = 0x98;` stores twice and branches the other way (0x290F20).
- *The scaled y in the register of its sum*: `PS_SY(y)` written out in both vertices
  (PartsSugo6.c's `PS_SPR_I`) instead of a `_sy` local, which takes its own register and swaps
  the xyz block's registers (0x290F20: 76.5% -> MATCH).
- *A ternary on `!f` used twice* materialises `sltu / xori` once and branches on it; `f == 0 ?`
  and the swapped `f ? b : a` branch on f itself (0x290F20).
- *A "lerp running" test* as a 0 / 1 value then `bnez`: an inline with two `return 0` ifs and
  `return 1` (`ps_busy`, tu_00327170's t327_busy) (0x291D20, parked at 99.4%: only the place of
  `mov.s f13, f12` in two func_0028CF00 calls is left).

**The officers' fight routines of kinds 12-17, 0x2B6E30-0x2B9890 (batch 240, harness; copied in
batch 239, docs/notes/batch240.md)**
- *A branchy 0 / 1 side index* (`beqz; b; daddu rX, zero` / `li rX, 1`): an enum-typed local
  set in an if / else (`T k; if (e->fB8 & 0x20) k = T_FALSE; else k = T_TRUE;`), five times
  here; no `opt_rebuildconditionals` pragma needed (an `int` gives `sltu / xori`).
- *A stored compare* (`slt v1, a, b; beqz v1`, not `slt at`): assign the test to an enum local
  first (`low = a < MIN(...); if (low)`); where the original takes the address again for a
  second test (`addiu a1, s0, 0x80` twice), write `l = &o->f80;` again (0x2B79A0).
- *`if (u32_array[i])` in a loop with an early return* gives `sltu; xori; bnez`; `!= 0` written
  out gives the original's `beqz` (0x2B79A0).
- *A half chance in its own registers* (`lbu a3; srl v1, a3, 1`): `u32 n = p[9]; chance(n >> 1)`;
  `(u32)p[9] >> 1` as the argument keeps one register.
- *The LCG roll before the chance's n* (`mult` before the float formula): write the compare
  without the chance inline, `if (!(rand() % 100 < (int)(f * n)))` (0x2B8110).
- *An else-target chosen by the last test* (the tests branch to the first call, the last one
  `bnez` to the second): `if (!a || !b || !c || !d) X; else Y;` (0x2B7E10).
- *Which of two loaded pointers gets v0 / v1* before a VU0 helper: pointer locals in
  declaration order (`Chara *c = e->f14; Chara *t = e->f08->f14;`, 0x2B82D0).
- *Choose the entry, then load its member* when the original loads `lw 0x14` in both branches
  and does not fold the entry address with 0x14 (`if (has) o = e->f08; else o = E(s);` then
  `&o->f14->f40`, 0x2B8450).
- *A position copy as `vu0CopyVector`* where a struct copy loses the frame slot and the
  `addiu; lq; sq` form (0x2B7310); `n = (n > 50) ? 50 : n;` (the game's MIN) where an if gives
  one branch less (0x2B8AF0).

**PartsSugo6 func_00295CA0 / func_00291D20 / func_0029A830 (batch 239, docs/notes/batch239.md)**
- *`mov.s f13, f12` placed before an int argument's load in the original, after it in ours*: the
  callee takes its floats **before** those ints (batch 73's rule again): func_0028CF00 is `(i, r,
  q, a, f32 sx, f32 sy, int b, int c)`, func_0028D020 `(i, j, r, a, b, f32 sx, f32 sy, int c)`.
  It finished the parked func_00291D20 (99.4%) with no other change; a static callee's own code
  is the same either way. Check this first on any "only a mov.s is misplaced" residual.
- *A read-modify of a rect member issued first* (`lh r[0]` before the row's other loads): write
  `r[0] += dx;` before the row's other stores (0x295CA0: 82.5% -> 95.5%).
- *Two packet stores through `addiu a2, v0, 0x10`*: a pointer of their own, `a = p + 2; a[0] = ..;
  a[1] = ..;` (`p[2] =` writes `sd 0x10(v0)`).
- *A per-player pad (b1 test and pad byte off one record address, no `andi 0xFF`)*: an
  int-returning inline taking the record pointer, `if (p->f2C.b1 == 0) return 0; return
  padn_trig(p->f04);`, the record seen from 0x2E48 (PartsSugo6.c's PsPl48 = tu_00327170.c's
  T327Pl); a u16 return puts the `andi 0xFFFF` after the join (0x29A830).
- *A cast view `PS_SUBT(s)->f` of a base held in a register* keeps member addresses in registers
  (`addiu a0, s1, 0x509; sb 0(a0)`) and changes the s-register numbering; a pointer **typed**
  as the full view (`PsSubX *s = (PsSubX *)&D_005C1290.s;`) gives `sb 0x509(s0)` (77.7% -> 90.6%).
- *A first test on the global, the next ones through the pointer* (`lbu %lo(D_005C15E6)`, then
  `lbu 0x2D7(s0)` / `0x2D6(s0)` with the len reloaded): the test written out, `if
  (D_005C1290.s.lerp[3].len == 0) busy = 0; else if (s->lerp[3].time == s->lerp[3].len) ...`.
- *A `default: return 0;` before a final `return 0`* adds a return block of its own; leave the
  default out (90.6% -> 98.0%). `x > 1` gave `slti at` where `x >= 2` / `2 <= x` gave `slti v0`.

**The board game's end, neighbours and events, tu_0027C110 (batch 241, docs/notes/batch241.md)**
- *Two selections of the same table entry with different squares* (`D + e * 14` CSE-d across
  both into s0, a frame the original does not have): two inlines, one taking an `int` square,
  the other a `u32` one (`t27_cell` / `t27_cellu`) - MWCC does not merge the two address
  expressions (0x288190: 14.2% -> 94.4%).
- *A counter cleared after a test* (`n = 0` not in the branch's delay slot): write `n = 0;` after
  the `if`, not at the declaration (0x288190).
- *Two stores of one array value* (`out[a] = list[k]; out[b] = list[k];` reloads list[k] after
  the first store): a block local `{ int e_ = list[k]; out[a] = e_; c++; out[b] = e_; }`; one
  function-scope `e` for every loop renumbers the loop registers (47.6%) (0x288190).
- *A bitfield test in a search loop with `break`* gives `sltu / xori / bnez`; `.b1 != 0` written
  out gives the original's `beqz` (0x286110; batch 240 found the same for a u32 array).
- *Register order of a pad loop* (`trig |= pad(k)` over 5 pads): its own counter `k` declared
  before `trig`, `trig` declared last, gives the original's numbering (0x286110: 98.5% -> MATCH).
- *Flag bits set with a player index between them* (`lbu` of the flag byte before the index
  store, the second bit in the call's delay slot): first bit, then the index, then the second
  bit (`D_005C1287[0].b4 = 1; D_005C1289[0] = j; D_005C1287[0].b1 = 1;`) - other orders 90-95%;
  the labels D_005C1287 / D_005C1289 inside the turn block D_005C127A as their own externs, like
  D_005C1281 / D_005C1282 (0x283830).
- *Two callee-saved registers for a short-lived value*: one `s` for three cases cannot share s1
  with `j` when one case keeps j live across a call; a block with its own `int t` can (0x283830).
- *A GS sprite's packet words in the original's store order* (cmnparts 0x1AF330 / 0x1AEAF0: the
  two constant UV words `sd` before the computed XYZ words): write RGBAQ, UV, UV, then XYZ,
  XYZ (`o->f120[4], [5], f158, f150, f160`); in packet order p[4..8] the second UV is stored
  after the first XYZ (83.6% -> MATCH). A `u64 *p = o->f120` pointer or a `y0` local for the
  scaled y breaks it (20% / 65%).
- *A copy loop `lb / sb / bgtz` from a `%gp_rel` table in two places of one function, one
  table address*: an inline helper with the initialized local array (`ps_badge`, section 5);
  its `int i` parameter also drops the `andi 0xFF` a `t[u8_global]` index gets (0x2962F0).
- *The work block's address in an s-register* (`lui s1; addiu s1` in the prologue, `lw
  0x6C(s1)` twice): `PsWork *w = &D_005C1290;` and `w->f6C` (0x2962F0).

**The allocator and the pads, tu_00102A50 / tu_00103060 (batch 244, harness; promoted in batch
243, docs/notes/batch244.md)**
- *A unit's `.bss` words as one struct*, not one incomplete array per word: MWCC reloads a struct
  member after a store through a pointer, but kept the mode word of an `extern int D[]` in a
  register across such stores (func_00102BA0 / func_00102E90: the allocator's 0x3C bytes are
  one `T102Arena D_0043F4A0`, every word a member).
- *One address kept in a register for three stores* (`addiu` once, then `sw 0/4/8(rX)`):
  `T102Heap *const hb = &D_0043F4A0.h[1];` - without the const pointer each store gets its own
  `%lo(sym+0x18)` (func_00102AB0).
- *Constant reassociation*: `size += align - 1;` as its own statement keeps the `+0x2F` apart
  (func_00102D80); `u32 n = 0x2000000 - ((u32)D_615000 + 0x1000);` (integer arithmetic on the
  symbol into a local) keeps `+0x1000` out of the `%lo` (func_00102F90).
- *Flag bits through a pointer to the flag byte* (`addiu sX, p, 0x64` then `lbu / sb 0(sX)`):
  `T103Flags *f = &p->fl;` - `p->fl.x` each time folds 0x64 into every access (func_001036C0,
  func_00103DD0, func_00103EE0). There, `int slot, port;` declared before the pointers gave the
  original's saved-register order (pointer s0 / s1, slot s2).
- *A downward loop that keeps its guard* (`li s0, 4; bltz s0`): an enum counter with a -1
  member, `typedef enum { T103_NONE = -1, T103_K0 } T103Idx;` (the -1 makes it signed, so
  `for (k = 4; k >= 0; k--)` keeps the test); an int counter dropped both (21.4%).
- *`if (i == 1) .. else if (i == 0) ..` compiled with the arms swapped*: a `switch (i)` with case 0
  before case 1 matched (func_00103630).
- *An inline that answers 0 first* (`if (!open) return 0; ... return 1; return 0;`) gives the
  original's `bnez; nop; b end; li v1, 0`; `if (open) { ... } return 0;` gives a `beqz` and one
  more branch (the analog test of func_001038F0).
- *`xori 0xFFFF` for "not held last frame"*: `p->btn & (p->old ^ 0xFFFF)`; `~p->old` gives `not`.
- *A record that two views share* (batch 243): the pad unit's full record went into its own
  header (`include/tu_00103060.h`) and types.h's `Pad68` became `typedef T103Pad Pad68;`; the
  byte names the readers use (`f64` / `f65`) stay as anonymous unions over the bitfields
  (`union { T103Flags fl; u8 f64; };`, an anonymous struct of bitfields inside the second) -
  MWCC accepts both, and every unit and parked score stayed the same.

**The character helpers and item effects after tu_002488C0, 0x24A2C0-0x24E980 (batch 242,
harness; promoted in batch 243, docs/notes/batch242.md)**
- *Byte fields passed to `u32` parameters, loaded before the call*: `u8` locals give an `andi
  0xFF` per argument, `u32` locals declared first the wrong registers; `u32` locals declared
  **after** all the other locals (assigned at the top in the original's order) matched
  (func_0024E5C0, s1 / s6 / s7).
- *A u8 kind tested against a list and a range*: `id == 0x1C || ... || (u32)(id - 0x36) < 4`; a
  `switch` and the `>= && <=` form give other compare trees (func_0024DFE0).
- *Booleans materialised in two steps* (`int on1 = 1; ... if (!a && !b) on1 = 0;`): enum-typed
  locals, the enum-boolean rule again (func_0024E820).
- *The saved u8 / f32 values of a save / restore pair* are loaded in the order they are assigned
  (s15A before s15B fixed func_0024E240's f160 load).
- *Stack slots in reverse declaration order*, a record pointer through an inline `&t[k]`, and a
  vector built as x, z, then `y = 0; w = 0; y -= 400.0f;` (func_0024D480 / func_0024D7D0).
- *A table value the original loads before the player word* (func_0024DB00 cases 0-2, parked):
  no statement order or inline moved it (forward substitution); `#pragma opt_propagation off`
  around the function with the value read into a local first matched those cases.
- *A `void` definition whose v0 a caller uses* (batch 243, effect.c func_001CEF70: the asm
  `jal func_001CD5A0` leaves the effect in v0, tu_0024A2C0's func_0024A440 tests it):
  `int f(..) { if (o != NULL) { return g(..); } }` - falling off the end on the other path -
  compiles to the same 11 instructions as the `void` form, so the header can carry the `int`
  return (every unit and parked score unchanged).

**MotionManager's per-frame driver and hit pass (batch 243; notes in `docs/notes/batch243.md`)**
- *A matched function's body inlined into a later one* (func_00178440 calls nothing at 0x178440
  where func_00178240's code sits in its loop): a plain call to the global function is not
  inlined (268 of 407 instructions); a `static inline` copy of it was inlined, but its own
  inline `mm_land` stayed a `jal` (a second inline level is not expanded, 73.5%); the copy as
  a macro (`#define MM_GROUND(o) do { .. } while (0)`, mm_land one level down) matched. The
  float / mask constants of the inlined code (400.0f, 50.0f, 0x40000020, 0x400A0, 0xFFFF) are
  then hoisted out of the character loop into saved registers, as in the original.
- *Pairs of dead `lw $x, 0($lui 0x1000)` loads between the phases* = reads of the EE timer 0
  count (a profiler): `((void)*(volatile u32 *)0x10000000)` per load, two per phase boundary,
  one at the end.
- *Qword copies through computed addresses* (`addiu a0, a1, 0xB0; addiu v1, a1, 0x90; lq; sq`)
  = `vu0CopyVector(&c->fB0, &c->f90)`; a struct assignment `c->fB0 = c->f90` folds the offsets
  into the `lq` / `sq` (96.3%).
- *A reverse loop from the array's last element* (`for (i = 142, c = &D_00484350[142]; i >= 0;
  i--, c--)`) gives the original's `lui %hi(D_004BB1F0)` in the first loop and the
  CSE'd `D_00484350 + 0x36EA0` in the second; the index form `c = &D_00484350[i]` was worse.
- *func_00172DD0 (parked here at 74.4%, matched in batch 314)*: the front end hoists the start of
  an inner pointer loop (c + 0x450) out of the outer list loop and spills it; the fix is the
  two-step pointer assignment ("The start of an inner loop's pointer" near the end of this file).

**The battle event glue and special objects before saveload.c, 0x31D9C0-0x31FC30 (batch 246,
harness; promoted in batch 245, docs/notes/batch246.md)**
- *ev_config.c's state as one struct, not its splat labels*: after `D_0058D360.f323[D_0058D360.f325]
  = v;` the original reads f325 again (the store may alias it); with separate `extern u8
  D_0058D683[], D_0058D685[];` MWCC keeps f325 in a register. A local view of EvConfig (`TddEv`)
  fixed func_0031DFC0 / 0x31E600 / 0x31E7F0 / 0x31E9A0; the harness accepts `%lo(D_0058D360 +
  0x325)` against the original's label D_0058D685.
- *Two forms of one inline in a file*: the side setter with `if (pos != NULL)` for a Chara position
  (the original tests it) and without for a position on the stack (no test: MWCC does not fold a
  local's address to non-null).
- *An entry address kept as a `lui / addiu` base with small offsets* (`addiu v0, 0x5940; lw
  0x68(v0); lw 0x14(v0)`): `T *const e = &D_004F5940[k];` inside an inline taking the index k (a
  non-const pointer folds entry 0 into `%lo(sym + 0x68)`). `int *const ev = D_004CA838;` gave the
  original's s0 base in func_0031DFC0; in func_0031E100 it had to be declared **in a block** that
  starts where the original's `lui s0` sits (after the a / b loads), else it came first and took s2.
- *The game-mode word read twice in one function*: stg_cur() reads `D_004E2DC0[0]`, the cases of
  func_0031E250 read it again as `D_004DEAB0.f4310` (a second symbol, so it is loaded again); with
  `D_004E2DC0[0]` in the cases MWCC reused stg_cur's load (84.2% -> MATCH).
- **Switch layout**: MWCC's compare chain tests the cases in **reverse source order** and lays the
  bodies out in source order. Read the chain backwards for the source order of the case labels
  (func_0031E250: 25.6% -> 84.2%; the same rule gave func_0031E600, func_0031F930 and
  func_0031FB00 at once).
- *A table lookup whose pointer load comes before an unrelated byte store*: an inline `tdd_kind(u32
  p) { u8 *t = D_004CA8AC[0]; u32 n = p; if (p >= 0x1D) n = 0x1C; return t[n + 0x42]; }`
  (func_0031E600); the same lines in the function stayed at 94.3% (the two loads' registers swapped).
- *Two halfwords copied through locals* (`x = r->f00; y = r->f02; D.f31C = x; D.f31E = y;`) give the
  original's two loads before the two stores (func_0031E7F0); member-to-member copies load the
  second after the first store; a 4-byte struct copy is worse.
- *A u16 array in a sub-struct reached through a pointer member*: `TddFI *f = (TddFI *)r->f0; return
  f->ids[k];` is the original's `sll k, 1; addu k2, f; lhu 0x20` (without the local the addu
  operands swap). In a loop a view struct (not a cast of a pad member) gave the `lhu 0x20(a1)` with
  the pointer stepping by 2 (func_0031DDD0).
- *Early returns*: `if (a) { if (b) return 0x21; return 0x22; } return 0x21;` is the original's `b
  join; li` (func_0031F5B0); one result variable merged the arms.
- *A Chara flag bit types.h does not name* (byte 0x198 bit 5): a bitfield view through `(u8 *)c +
  0x198` matched (func_0031F640, func_0031F930).
- *Angle wraps*: `if (d > pi) d -= 2pi; else if (d < -pi) d += 2pi;` is `c.le.s d, pi; bc1t`; the
  second wrap of func_0031EF00 is vu0.h's wrap_h; `abs.s` through a volatile asm inline keeps the
  following `lui` after it.
- *Header widths from the callers* (batch 245): a definition whose return comes from `lhu` can be
  declared `int` (same code; a `u16` return makes the callers mask it), and a parameter it only
  stores with `sb` can be `u8` (same code; the callers that pass an `int` local then mask it) - pick
  the width the C callers need (tu_0031DDD0.h).
- *Two random records of one table* (batch 245, func_0031F0A0): the original keeps one table base
  and reads `.z` with `lwc1 4(v0)` - a direct `D_00398BC0[n].z` folds the +4 into a second `%lo`,
  the cast view `((const TefPt *)(const u8 *)D_00398BC0)[n].z` keeps it in the displacement; and
  it computes the second LCG seed from the first one's register before the stack store of the
  first value - `f32 x = T(rand() % 10).x; xz.z = T(rand() % 10).z; xz.x = x;` (storing x first
  makes MWCC reload the seed: the store may alias the SPR word).

**The weapon trails, the walker's last step and the Field cell grid, 0x190780-0x191540 /
0x210220 / 0x210B60-0x211A80 (batch 248, staging; promoted in batch 247, docs/notes/batch248.md
and docs/notes/batch247.md)**

- *Entry pointers as locals set late, at the original's first use* (func_00210220): `t, d, n`
  declared in that order (for s3 / s0 / s1) and assigned where the original computes them (`n =
  &e->f38;` before the call, `d = &e->f18;` after it, `t = &e->f30;` before the test); the walk
  point stored as `e->f30 = p`, not `*t = p` (99.6% -> MATCH).
- *A QVec copy with the source address first*: `{ QVec *s = &e->f20; vu0CopyVector(&g, s); }`
  ("a pointer local gave src first", used on purpose).
- *Packet word pairs through an inline* `t211_w2b(p, a, b) { p[0] = a; p[1] = b; return p + 2; }`
  keeps the original's `addiu 8` chain and constants first (func_00210D60: 41.7% -> MATCH); the
  `p += 2; p[-2] = a` form (batch 100's t100_ad) was worse here (65.3%).
- *A bitfield set through an inline called with 0* leaves `andi v1, zero, 1; sll` (the original's
  unfolded constant; func_002111B0 80.0% -> MATCH); called with 1 it folds to `daddiu a0, zero,
  0x20` (func_00211110).
- *Catmull-Rom weights*: each component as a cubic-first polynomial `c3 * t3 + c2 * t2 + c1 * t +
  c0` gives the original's `mula / madda / madd` order and constant registers.
- *A same-file callee made global* fixed its wrapper's temp register (func_001912E0 /
  func_001914E0); the caller-keeps-registers rule for statics still held for the others.
- *A 0 / 1 flag built with branches from two `&&` tests* (func_002118E0, batch 247): `T211Bool
  skip; if (A && B) skip = T211_TRUE; else if (C && D) skip = T211_TRUE; else skip = T211_FALSE;
  if (!skip) call;` (batch 240's enum flag; an `int` flag and the `||` form 87.6% / 47.2%), and the
  loop's counter declared before the record pointer with the pointer first in the for-init
  (`u32 i; T211Trail *t; for (t = D_x, i = 0; ...)`) for the original's register pair.
- *A 0x670 VU0 function in four runs* (func_00211270, batch 247: 63.9% -> 85.9% -> 97.1% ->
  MATCH). (1) Every `lq / sq $a2` is `vu0CopyVector` - the C struct copies were the bulk of the
  first 64 bad lines. (2) Loops that the original keeps rolled with the index recomputed
  (`sll; addu; sll 4; addu base; addiu 0x40` each pass) take a **u32 counter with an `(int)`
  test** (`for (i = 2; (int)i < 10; i++)`, rule (C) of "Loop pragmas as plain C"); the loops the
  original unrolls (the 10 bit sets) or walks with a pointer step (`addiu 0x40` per pass) take a
  plain `int` counter. (3) `j = (int)i % 2;` as its own statement before the copy call (the
  `andi / beqz / addiu -2` parity before the address arithmetic; inline in the argument it came
  after). (4) The two early-out tests `beqz t, end; beqz m, end` with `f20` restored after `lq
  s1` in the epilogue are ONE if-block around the body (`if (t != NULL && m != NULL) { ... }`,
  or two nested ifs - same code); two `if (...) return;` give the same branches but restore
  `f20` before `lq s1` (2 bad lines).

**The DMA packet library, the engine start-up, the TIM2 textures and the message log,
0x104290-0x107928 / 0x30B0B0-0x30BFF0 (batches 250 / 252, staging; promoted in batch 249,
docs/notes/batch250.md, docs/notes/batch252.md, docs/notes/batch249.md)**

- *An alloc inline that reads the half before the store* (`t104_get`, include/tu_00104290.h):
  `p = &D_0043FC10[SPR(int, 0x150)][used]; D_0046FC10.used = end; return p;` - storing first
  moves the registers; the rounding as a statement on the parameter (`size = (size + 15) &
  ~15;`) keeps func_00104290's second `and` in place. The same inline matches tu_00106300's
  ordering-table set-up (batch 252 had a second form, `(u8 *)(o + (u32)b)`, now dropped).
- *Layer clamp*: `j = (k + 1 > 9) ? 9 : k + 1;` gives `slti $at, 10` + `addiu v1, 9`
  (`k++; if (k >= 10) k = 9;` puts the slti into v1, 82.6%). Where the original computes k + 1
  once for two links (func_00104720), write the first link out with `k1 = k + 1;` after the node
  stores and pass k1 to an inline for the second.
- *A DMA tag as an inline*, `t104_dma(w0, w1) { u32 *p = SP; p[0] = w0; p[1] = w1; SP = p + 2;
  }`: the arguments are read before the stores (a macro reads them in between, 76%).
- *Two-call wrappers: declare the result first* - `u64 r; T *p; p = f(); r = g(p, ..);` gives
  the original's s1 / s0 (the initialised declarations swap them, 76%); `u64 prim, regs;` (not
  `regs, prim`) in the textured headers; declaration order picks the s-registers (func_00104E20:
  a 120-way `//%%perm` of five declarations got 93.5%, `i` first and the pointer after the ints
  did the rest).
- *`switch` with case 4 before case 5* (the TIM2 image type): the blocks come out 4, 5, default
  although the tests run 5 then 4 (the compare chain tests in reverse source order).
- *A local for an inner pointer* (`t = p->tag2; f(t); t[2] = 0;`) keeps the original's `addiu`;
  `p += 12; f(p); p[2] = 0;` folds 0x60 into the stores.
- *Static vs global from the callers' registers*: a caller keeps $a3 / $t1 across the call only
  when the callee is static and above it (func_00104450 / func_001044B0 static); callers that
  save across a same-file callee in $s0 need it global (func_00105BE0 / func_00105EE0: static
  gives 12.8% / 73.7%). The same register test said nothing about the border 0x106300 (no value
  is live across func_00106300's calls).
- *64-bit constants with bit 63 set* (`0x8400000000008001`) as plain u64 literals: MWCC builds
  them with `pcpyld` as the original does. *Inserting a field into a u64* without the `pcpyld`:
  a u64 bitfield store (`((T106Tex0 *)&tex)->CBP = cbp;`); every `&` / `|` form added one.
- *A .bss word re-read after pointer stores, lui-addressed*: the words as members of one struct
  (`T104Fill D_0046FC10 {used; ot; pad[8]}`) - incomplete arrays are never reloaded (29.9%),
  4-byte scalars become gp-relative (7.8%).
- *A local array initializer* (`T106Mod mods[9] = {...}`) is the original's anonymous `.data`
  template copied with `lw / lw / sw / sw`; the template is the unit's `.data` (units.csv data
  column; a struct copy of an extern gave `lq / sq`, 78.8%). If that range ends at an address
  that is not 16-aligned, configure.py's batch 249 fixups are what make it link (docs/build.md).
- *Sign extensions of arguments right before a call* (`dsll32 / dsra32 16` of a1..t3) belong to
  the callee's prototype (`short` params of sceGsSetDefLoadImage); the function's own params
  stay `int` (60.0% -> MATCH).
- *A flag bit saved / restored with `sltu x, zero, bit` on both sides*: `int old = F[0].b1 ? 1 :
  0; F[0].b1 = 1; ... F[0].b1 = old ? 1 : 0;` (`!= 0` and plain assignment left one `sltu` out).
- *A global struct kept in s0 across a call*: `T30BLog *log = (T30BLog *)D_004C9730.msg;` -
  with `&D_004C9730` MWCC folds the loads into `%lo(D_004C9730 + 0x1104)` (80.6%).
- *`if (n <= m)` vs `if (m >= n)`*: only `n <= m` gave the original's `slt at, m, n; bnez at`.
  An if / else-if chain over trig / rep masks with one shared `return 0` (92.5% -> 98.4%); pad
  words into **int** locals (u16 locals were masked again).
- *Two saved floats*: `f32 h, w;` (w second) and w assigned first gave `lwc1 f20, f21` in the
  original's order.
- *Prototype widths that only the callers see* (batch 249's header step): types.h's
  `func_00104B00` / `func_00104E20` return `u64` and `func_00107000` takes two `u64` (TEX0 words);
  the callers that kept the results in `int` locals needed `u64` locals to stay the same
  (SceneChapterTitle.c, SceneCharaSel.c, cmnparts.c, PartsSugo6.c). effect.c keeps its own `u64`
  view of func_001072F0 (the definition returns `int`; with `int` its func_001D2970 falls to
  93.9%).

**The battle camera helpers, the IPU picture player, the special-move tests and the model
packets, 0x2DB8E0-0x2DD390 / 0x143B80-0x144340 / 0x29D080-0x29DAD0 / 0x14FF00-0x151020
(batches 254 / 256, staging; promoted in batch 251, docs/notes/batch254.md,
docs/notes/batch256.md, docs/notes/batch251.md)**

- *A static callee changes the caller's argument registers* (func_002DBC30, 61.1% -> MATCH
  with no other change when its spring func_002DB8E0 became `static`: the original used t1 / v1
  / t0 as if it knew the callee's registers). Wrappers whose callees are in the same file: try
  `static` before register spellings.
- *An LCG result into a u32 local before the expression* (func_002DC6A0): `n = rand_sp() %
  0xFFFF; p.y = (50.0f + d.y) - (100.0f / 65535.0f) * n;` loads the constant before the seed
  store and fuses `msub`; the call inside the expression (or a comma macro, or an inline taking
  the constant) leaves it late (77-81%). A statement the original schedules into the conversion
  goes after the expression in the source (`n = rand; p.y = ...; p.x += 100.0f;` - `p.x += 100`
  first: 92%).
- *The loop step in the for header* (`for (i = 0; i < 4; i++, ang += 0.7853982f)`): the step in
  the body left two padding nops (97.7%).
- *Float compares by operator* (func_00150660 / func_00150980, all 14 range tests; func_002DC6A0):
  `x < y` = `c.lt.s x, y; bc1f`, `x <= y` = `c.le.s x, y; bc1f`, `x > y` = `c.le.s x, y; bc1t`,
  `x >= y` = `c.lt.s x, y; bc1t` (the branch skips the body) - the operands are never swapped,
  so the asm shows on which side the constant was written (`-2.7576203f < a && -1.9896754f >=
  a`).
- *A range test with the width as a parameter* (func_002DC500): `inline int in(f32 t, f32 lo,
  f32 d) { if (t >= lo && lo + d > t) return 1; return 0; }` - computing `lo + d` outside left
  two FP registers swapped (89%).
- *A jump table needs every case listed* (func_002DCFC0): cases 1 and 3 do work, the table has 6
  entries -> `case 0: case 2: case 4: case 5: break;` (with `case 5:` alone MWCC made a compare
  chain).
- *u16 types fix `andi`s*: a function that returns a u16 member (func_0024D1D0; `int` adds an
  `andi` at the end), a u16 parameter (func_0024C7F0; `int` adds an `andi` before every call).
- *An unfolded zero* (func_00150660 / func_00150980): a second accumulator that stays 0
  (`daddu v1, zero, zero` at the top, `or a3, v1, a3` at the end) - `u32 z = 0;` alone is folded
  away; a second definition `} else { z = 0; }` on the other branch keeps it (no constant
  propagation over two definitions).
- *An empty `while` gives MWCC's short-loop padding* (func_00143EA0): `while (x.cur != -1) {}` is
  `lw; nop x4; bne` - the nops are the compiler's R5900 short-loop fix (explicit asm nops gave a
  top-test loop, 50%).
- *A `.bss` state read in an interrupt handler: one struct with volatile members* (func_00143D60 /
  func_00143DF0): `typedef struct { T *q[4]; volatile int cur; volatile int cnt; int id; int bp;
  } T143Dec;` - separate volatile / plain externs gave the wrong load order (77.8%) or moved a
  reload above a queue store. The queue index through a local (`int i = cur + cnt + 1; q[i] =
  o;`), else the +1 folds into `%lo + 4`. The handler ends `__asm__ __volatile__("sync");
  __asm__ __volatile__("ei"); return ch;` (as tu_00100DE0.c).
- *A table after a header not folded into the displacements*: `T *e = (T *)((u32)h + 0x10) + k;`
  (`&h->tbl[k]` folds 0x10 into each `lw`, 86%).
- *A return value masked once*: `u32 v = (REG >> 24) & 0xFF; return v;` (a u8 return matched
  there but broke the caller's `srl`). `(u32)addr & 0x0FFFFFFF` = `dsll32 4 / dsrl32 4`; a u16
  member `/ 16` = `srl` (`>> 4` on the promoted int = `sra`).
- *Boolean tests*: `return !(x & M)` = `sltu / xori`, `(x & M) == 0` = `xor / sltiu`; `if (!(v &
  A) || !(v & B)) return 0; return 1;` gives the original's `beqz A; bnez B`; an `==` chain
  joined by `||` became a range check (`addiu -0x10; sltiu 3`), a `!=` chain joined by `&&` with
  `return 0` keeps the compares; `t->f05 > n` (bound first) = `slt at; bnez at`.
- *A DMA ref tag's qword count*: `(((u32)(e - s) + 15) >> 4) | 0x30000000` with the pointer
  difference first (the end is loaded first); `(u32)e - (u32)s` loads the start first.
- *Declaration order picks the saved registers* (func_00150DE0: `int i;` between the two pointer
  locals gave the original s2 / s3; func_002DC210: a `//%%perm` of the locals put `hit` before
  `i`, `j`; func_002DC6A0: the first declared local gets the highest stack address).
- *The game state through a cast view for one base register* (the 0x24BF70 pickers):
  `((GameState *)&D_004DEAB0)` gives one base for `pl[side].chara` and `chara[..].f28`; `u32 side
  = c->f14E` gives the `sltiu`.
- *A const vector next to a jump table from C* (batch 251, tu_002DC670): `const QVec D_0038EC20 =
  {0, 0, 1, 0};` at file scope and func_002DCFC0's switch give the original's `.rodata` order
  (the object first, then the table) - the unit's column is the whole row 0x38EC20-0x38EC50.

**The memory-card layer, the message window, the stage-clear tune, the search grid, the unit
pool and the battle entries, 0x23A040-0x23C8C0 / 0x17C2F0-0x17DAE0 / 0x180FF0-0x181EC0
(batches 258 / 260, staging; promoted in batch 253, docs/notes/batch258.md,
docs/notes/batch260.md, docs/notes/batch253.md)**

- *Offset kept in the displacement of an indexed global* (five functions of tu_0023A040:
  `addiu %lo(D); addu; lw 0x10(v0)`): a pointer local, `McInfo *c = &D_00599220[port]; return
  c->sel;` - the direct `D_00599220[port].sel` folds 0x10 into `%lo`.
- *A table count, then the offsets after the header* (`addiu a2, t, 4` once; func_0023BDB0 /
  0x23BE00): `u32 *o = t->off;` then `o[k]` - `t->off[k]` folds the 4 into the load.
- *`int r = -1;` declared before the other locals* gave r a1 and the case constants a0 in a
  nested switch (func_0023A4B0).
- *A "busy" flag materialised as `daddu a1, zero, zero` in a delay slot after four compares*
  (func_0023BE50): `if (st == 0 || st == 1 || st == 8 || st == 3) busy = F; else busy = T;`
  with an enum flag - the initialised `busy = T; if (..) busy = F;` and a switch were 80-90%.
- *Store then reload of a sub-record byte through a base register* (`addiu v0, %lo(D); sb a0,
  1(v0); lbu v0, 1(v0)`): inside the inline, `T *const s = D_x; s->f1 = v; if (s->f1 == 0)` -
  a pointer passed as the inline's argument is folded (`%lo(D+1)` both times). An inline called
  from an inline is not expanded.
- *A constant set after a call in the source lands in the branch's delay slot* (func_0023C070,
  parked): `int h; func(..); h = 0x1C; if (..)`; `int h = 0x1C;` above the call puts the load
  before the call.
- *A scan loop that re-reads the byte at the top of the body* (`lbu v0, 0(a0)` twice per
  iteration): an index loop `for (i = 0; buf[i] != 0; i++) if (buf[i] == '\n')`; the pointer
  loop and the while loop load once.
- *A nested child loop keeps the outer loop rolled* (func_0017CEA0): `for (j = 0; j < 4; j++)
  n->c[j] = NULL;` inside the 0xA0 node loop; the four stores written out unroll the outer loop
  (19.3%).
- *A load hoisted above a count test = an inline's argument* (func_0017D0C0): `t17_add(l,
  n->item)` with `static inline void t17_add(T17List *l, void *it)` reads the item before `l->n
  < 160`; written in the body it is read after (98.4%).
- *A pointer local to a cast view keeps the bare symbol in s0* (func_00180FF0 / 0x1811C0): `T180Sc
  *sc = (T180Sc *)&D_004C794C;` then `sc->w` gives `lw 4(s0)`; the cast view written each time
  hoists `&D + 4` (99.1%), a direct member is not hoisted at all (69.9%).
- *Two-value store as a ternary* (func_00181420): `SPR(int, 0x160) = c ? 0x48 : 0x76;` - the if /
  else with two stores gives two `sw` (77.3%).
- *A materialised `sltu; xori; beqz` + `li 1` = an `&&` value* (func_00181A80): `int ok = (f & 1)
  && !(f & 0xC40002); if (ok)` (nested ifs 93.2%, a ternary 89.8%).
- *Unrolled-remainder store order* (func_00181CD0): the store of the pointer to the other array
  first, then the member store through the pointer local.
- *Officer arm of an else-if chain* (func_0017D360): `if (pl && rank < 4) {...} else if (t->flags
  & 0x30) {...} else if (rank < 5)` - both `beqz fp` and `slti; beqz` branch to the second test;
  `else if (!pl && ...)` arms made pl a coloured-first web (84.9%), a nested `if (pl) { if (rank
  < 4) } else if` the wrong branch target (90.0%).
- *A 64-bit sum with a clamp* (func_0017D360): `u64 s = (u64)(u32)n + *c; if (s > 9999) s =
  9999; *c = s;` (`lwu`, `dsll32 / dsrl32`, `daddu`, `sltiu at` + `bnez`).
- *A call argument's address formed before a ternary argument* (func_0017D360): `T *tg =
  GRP(t->f10); func(tg, dead ? .. : .., 1);` (inline in the call, the ternary is evaluated
  first); *a load in the delay slot of the test that guards it*: the load written before the
  `if`.
- *A big switch with if-chains written from the asm by a script* (func_0017C2F0, 0xBA8): regular
  code (per case `li; bne a2`, then `bnez a0` / `li; bne a0`, the result in the `b`'s delay slot)
  - a 60-line parser wrote the C, MATCH at the first compile with `data OK` for the jump table.
- *Tail-merged join block = an early `return` after the first if's body* (func_00181470, parked):
  `if (A) { mark(e); return; } if (B) { ... }` (an else-if chain without the return threads the
  jump straight to the epilogue).
- *A `""` after a jump table, again* (batch 253, tu_0023A040 func_0023A710): the original's `""`
  D_0037C510 sits 8-aligned after jtbl_0037C4F0 (ends 0x37C50C); a plain `""` came out at
  0x37C50C and the sha1 failed although `--data` said OK - `static const char s[8] = "";` in
  the function (`return (char *)s;`) gives the original layout (batch 164's rule). A staging
  file's `--data` OK does not prove the spacing of a short literal: check the next item's address.
  (Since batch 255 the `layout` line of `--data` shows it: section 2, step 3.)

**The swing trails, the title-screen state, the event-mode routines and the battle helpers,
0x221B50-0x223270 / 0x15FFD0-0x161110 / 0x339C10-0x33BAB0 / 0x1D34B0-0x1D5280 (batches 262 /
264, staging; promoted in batch 255, docs/notes/batch262.md, docs/notes/batch264.md,
docs/notes/batch255.md)**

- *The packet pointer advanced before each block copy* (func_00222810): the original computes
  the next pointer before each `lq / sq` block of vu0CopyMatrix / vu0CopyVector, and the words
  after the last copy are stored on the new base: `{ u32 *q = p; p += 16; vu0CopyMatrix(q, src);
  }` - `vu0CopyMatrix(p, src); p += 16;` folds the offsets into the next stores (98.5%).
- *An adjacent `lq $a2 / sq $a2` pair is vu0CopyVector*, also for a plain struct copy into a
  slot field: `vu0CopyVector(&f->pos, pos)` (`f->pos = *pos` shifts every later register:
  92.0%, func_00221C40).
- *Two byte tables multiplied*: the register order of the two table bases follows the order of
  two int locals (`int r = D_00378140[k]; int c = D_003781B0[k]; ... c * r`), not the operand
  order - try both orders (func_002222B0 one, func_00222810 the other).
- *A clamp to zero with the branch over the store*: `a = a < 0 ? 0 : a;` gives `bgez; b; li 0`;
  `a >= 0 ? a : 0` gives `bltz` (93.3%), `if (a < 0) a = 0;` is if-converted (78.0%).
- *`T *r = NULL; if (cond) { ... r = ...; } return r;`* for a `daddu v0, zero, zero` in the delay
  slot of the first test and one epilogue (func_00221B50, 0x222FF0, 0x223040); an early `return
  NULL` is 82.4%.
- *A loop searching a global index* (`for (; D_x < 4; D_x++) if (tbl[D_x].on == 0) break;`): MWCC
  walks it with a pointer of its own; a pointer IV in the C is 93.8%.
- *`x > 0.0f || x < 0.0f`* gives the original's `c.le.s; bc1f; c.lt.s; bc1f` pair.
- *Float words stored as words*: `pk->v[i].st[0] = *(u32 *)&s;` keeps s / t in stack slots
  (`swc1` then `lw`).
- *A u8 compare of an int field*: `(u8)f->kind == 0x2E` (and passing it to a `u8` parameter)
  reads the field with one `lbu`.
- *An array member read and written directly vs through a pointer local* (func_00339CF0): `cur =
  m->cur[side]; ... m->cur[side] = cur;` gives the index-first `sll; addu a1, v1, s0`; a `u32 *p =
  &m->cur[side]` gives base-first `addu a1, s0, v1`.
- *`i = n = 0;` then `for (; i < 8; i++)`*: i's zero comes first and the strength-reduced pointer
  starts as `addu s3, s1, s5`; `n = 0; for (i = 0; ...)` gives `daddu s3, s1, zero` after n's zero.
- *A ?: operand is evaluated first*: `x = A + (c ? B : C)` emits the branch before A; `x = A; x
  += (c ? B : C);` keeps A first.
- *A pointer local for the second address of an inline asm call*: `g = &e->f20;` before
  `vu0Distance2XZ(&e->f14->f40, g)` puts the `addiu` before the character's load.
- *`if (!(d <= K)) A(); else B();`* gives `c.le.s; bc1t B` with A falling through.
- *The test value read first* (func_00339C10): `u8 c = e->f68->f07; u32 r = rand() % 100;` puts
  the kind's loads above the `divu`; `c == 9 || c == 7 || c == 15 || c == 16` gives the compares
  9, 7 and one range test for 15..16 (`addiu -15; sltiu 2`).
- *Declaration order picks the saved registers* (func_001D34B0, parked): `T *t;` declared before
  `T *e = ...` gave e = s1, t = s2 as in the original.
- *`v = a; v -= b;`* loads b first (`v = a - b` loads a first).
- *Branch sense of a range test*: `if (c >= 10 && c < 15) return 0; return 1;`; `for (i = -1; i
  <= 1; i++)` for `slti at` (`< 2` gives `slti v0`); `(int)u8 * 1000.0f` avoids the unsigned
  conversion; the first declared local gets the highest stack slot (func_0033B430); an arm with
  its own `return` keeps the last store out of the jump's delay slot (func_0033B190).
- *A title-screen update from 92.9% to MATCH by template* (func_00160800, 0x8E0): `u32 rep =
  pad_rep()` / `trig` as locals, the clamp `x > 1 ? 1 : x`, `tt_pad_btn() != 0` over `pad_ok()`.
- *An `andi rX, s0, 0xFF` before storing a u8 local that is already a u8*
  (func_002DCC40, tu_002DC670, 99.1% to MATCH in batch 255): pass the store through an
  inline that takes an int and returns the u8 - `static inline u8 t2de_u8(int v) { return v; }`,
  `c->f17E = t2de_u8(def);` - at **every** store of that branch (only one of the two: still
  99.1%). A plain `def`, `(u8)(def & 0xFF)`, `(int)def`, an int copy and `(int)def & 0xFF` all
  drop the `andi`; the same wrapper did not help a register-allocation diff (func_002DD150).

**Character helpers, a small state, the model set-up, sc_ctrl.c's unit groups, Stage.c's blocks,
the motion accessors and the event script's argument readers, 0x15FB70-0x16E9E0 /
0x18BC80-0x18C480 / 0x1961E0-0x196E60 / 0x1C5DE0 / 0x1DD9B0-0x1DEA00 (batches 266 / 268,
staging; promoted in batch 259, docs/notes/batch266.md, docs/notes/batch268.md,
docs/notes/batch259.md)**

- *`<= 3u` against `< 4u`* (func_00164850): an unsigned compare with an immediate written `<= 3u`
  gives `sltiu at` (a branch only), `< 4u` gives `sltiu v0`; signed the same: `id > 0x23E` gives
  `slti at, 0x23F`, `id >= 0x23F` `slti v0` (func_0018BDA0, func_00164F30's `f138 > 5`).
- *A pointer to a field pair defined before the test* (func_00164F30): `f32 *p = &q->f210; if
  (q->f214 > 0.0f) { p[0] = 0; p[1] = 0; }` gives `addiu v0, v1, 0x210` and stores at 0 / 4;
  defined inside the `if`, the offset folds into the stores.
- *A global indexed directly beside a pointer to the same element* (func_00164F30): the tests
  read `D_0051F8A0[kind].fE0.f8` (the folded label + index), `res = &D_0051F8A0[kind]` serves the
  rest; one pointer for both loses the separate s0.
- *u8 to float* (func_0018BC80): `(f32)` of a u8 converts through the unsigned path (`bltz`,
  `srl / andi / or`, `add.s`); `(int)u->f40.x` gives one `cvt.s.w`.
- *An empty if-arm that assigns the initial value again* (func_0018BDE0): `T *g = D_x; if (a <
  0x1F) { g = D_x; } else if (a >= 0x1F && a < 0x3F) { g++; } else return;` keeps the original's
  two evaluations of `a < 0x1F`.
- *An array index added in its own local* (func_0018BDE0): `id = a + 0x168; m = D_00388EC0[id];`
  keeps `addiu; sll; addu base`; written inline, MWCC folds 0x168 * 4 into the `%lo`.
- *Two sweep pragmas that matched* (`tools/pragma_variants.py`, push / pop around the function):
  `opt_dead_assignments off` (func_0016BBE0, a load order / register swap at the entry) and
  `opt_propagation off` (func_0018C280, a constant address kept in s0 across a call instead of
  rebuilt).
- *A callee's narrow parameter types fix the caller's argument loads* (batch 268 /
  batch 259): func_001DE990 matched only once func_001DE8F0 took `u8 a, u8 b` (53.3% with int,
  whatever the caller looked like); in batch 259 the same `u8` in four callers' prototypes
  matched the parked func_0027BC30 (tu_0027B5C0, 92.0% for one register: the record pointer in a3,
  not a2) with no change of its own. **A parked caller whose only miss is the register of a value
  around a call: check the callee's parameter widths in its prototype first** (the brief's
  batch 65 / 87 rule, now with a parked match by it alone).
- *`p++` as a call argument* puts the pointer increment into the `jal` delay slot
  (func_001961E0: `func_00118E30(p++, ...)` with a 0x70-byte record type).
- *`(int)i < 5` on a u32 i keeps a short loop rolled* where an int i unrolls it (func_00196250).
- *VU0 inline asm: the operand list order is the register order* (func_00196DB0: `"r"(d),
  "r"(m), "r"(c), "r"((u8 *)d + 0x10)`; 83.3% in the natural order).
- *A twin with other constants* (func_001A8A00 = tu_001A9210.c's func_001A9210 with another
  texture and UVs): look for a same-size function that calls the same helpers before drafting a
  large GS-packet writer.
- *Two stores of one expression* (func_001A7B50): write `PS_SY(h) + PS_SY(y)` out again at the
  second store; a `sy` local swaps the `addu` operands.
- *Linkage at the promotion* (batch 259): `tools/static_scan.py` lists a same-unit callee whose
  only caller is C, but a callee MWCC inlines when it is static breaks its caller (func_00196D40:
  func_00196DB0 57.1%; func_0018BDA0: func_0018BDE0 66.7%) - such callees stay global, with the
  reason at their definition. A C function that an `INCLUDE_ASM` function of its own unit calls
  (`jal` in the asm) stays global (func_00196390).
- *A GS packet head as inlines that return the advanced pointer* (func_00221AA0, StgAmbient,
  81.0% to MATCH in batch 259): `p = sa_w4(p, w0, w1, w2, w3); p = sa_d2(p, tag, 0xE); p =
  sa_d2(p, col, 0x3D); SPR(u32 *, 0x158) = p;` with `static inline u32 *sa_w4(u32 *p, ...) {
  p[0] = a; ... return p + 4; }` and a u64 pair `sa_d2` returning `p + 4` gives the original's
  chain of three `addiu 0x10` with every store on the base; the words written out with one
  pointer (u32 or u64) fold two steps into one `addiu 0x20` (tu_00221B50.c's t221_w4 / t221_w2
  form; nesting the three calls in one expression: 61.9%).


**Rules of thumb from the agent brief (its section 5 before batch 275, moved here unchanged in batch 275)** - the brief keeps the working habits; these are forms and their symptoms. Each has a line in `docs/guide/index.md`. "guide §6" in them = this file.

- **Prototypes decide the order in which a caller loads its arguments** (batch 87): a
  pointer passed through an `(int)` cast is evaluated before the plain arguments — give
  the callee a real pointer parameter; a byte passed through wants a `u8` parameter.
  When a call's argument loads come out in the wrong order, fix the prototype (in the
  owner's header, re-checking the owner and the other callers) before trying spellings.
- A loop that keeps an unfolded constant-init guard or is not strength-reduced where
  your C is: the per-function pragmas of the guide (ObjAction, batch 39; StgAmbient,
  batch 88) matched three functions — try them in one `--variants` run before parking
  (batch 90 studies what they stand for).
- Decide linkage (static / global) early: check callers outside the unit and tables in
  `.rodata` / `.data` that hold the function's address. A function with neither is
  probably `static` in the original, and it matters for its **callers**: three large
  callers matched only once their same-unit callee was a static C function above them
  (batches 81, 83).
- **An order residual gets a `//%%perm` sweep before anything else** (batch 207: three
  of the four forms that closed func_001BE520 and func_00201470 were orders). When what
  is left is the order of a block of independent stores, or two registers swapped, put
  those statements / declarations into a `//%%perm` part and run it once (120 versions
  ~10 s, 1260 versions ~2 min with `-j 8`); leave out orders that break a
  load-before-store dependency.
- **Two cheap checks before parking a register / load-order miss** (batch 203): (1) the
  function reads an unsized extern table (`extern T X[];`) after stores — declare it
  sized (func_0031A050: 69.9% → MATCH); (2) after a merge or a promotion, run
  `tools/check_parked.sh` and look at the unit's parked scores — earlier functions of
  the same file becoming C can match a parked one with no code change (func_0031AA60).
  A `MATCH*` or "inconsistent:" on a parked function is worth one look at its symbols
  (batch 208: a wrong pad helper was hidden behind it).
- A local vector copied from a `.data` template with one `lq/sq` plus element copies is
  the 3-member union idiom of batch 68 (guide §6; details `docs/notes/batch68.md`) — no
  longer "park on sight". The 4 × 4 matrix shape is solved too (batch 108: a union
  copied member by member plus MWCC's 16-alignment rule; `docs/notes/batch108.md`
  "The forms", guide §6).
- **Two independent load chains issued in the wrong order** (a 95–99% function whose
  only miss is which of two loads / computations comes first): MWCC folds every local
  that is assigned once into its use, so statement order, locals, inlines and casts do
  not move it. What pins a chain: read the **first load** of the chain the original
  issues first through a `volatile` pointer as its own statement, or give that value a
  local that is **assigned twice** (batch 76; guide §6 "Scheduling order of independent
  chains"). Try this before anything else on such a miss — one `--variants` run with the
  head of each chain pinned. The same two-definition local fixes an `or` / `addu` whose
  result lands in the other operand's register: `int v = a; v = v | b; x = v;` keeps the
  result in `a`'s register (batch 79).
- **Two values live at the same time with their registers swapped** (loads and order
  right; ours a2 / a1, the original a1 / a2): MWCC gives the **lower** register to the
  value **defined later**; the scheduler reorders the instructions afterwards. So define
  first the value the original keeps in the **higher** register, in a form MWCC does not
  fold into its use (a two-definition local whose first definition is the load, a
  pointer local, a variable used in two blocks), and pin the other chain right after it
  with a volatile head read when needed (batch 84; guide §6 "Register colour of two live
  values", details `docs/notes/batch84.md`). Declaration
  order, scope and type of the locals do not matter. Park without more runs when the
  value that should come first feeds the block's own branch — that is open. A loop
  counter against a compiler-made pointer IV: where the original has the counter in
  the **lower** register, reuse one counter for two loops (a later web; guide §6
  "Register numbering", study 224); where it has the counter in the **higher**
  register, look for block-local pointers in the loop body's if-arms that live across
  calls: declare them at the function head **before the counter**, one typed variable per
  arm (func_001E44D0, study 232); without such locals (func_00168AD0) no form is known —
  park. Where the original recomputes `i * stride` and ours makes a pointer IV, convert
  the index's signedness at that one access (`u32 i`, `&T[(int)i]`; guide §6 rule (B),
  batches 225 / 228).
- **A 0 / 1 value the original builds with branches** (ours `sltu` / `xori`): an
  **enum-typed** local set in an if / else (batch 240; five functions, later 0x20A1F0 and
  0x19DA50); for the single-branch shape set it to TRUE and clear it in an `if` (batch 235).
  No pragma needed. **Index math the original recomputes** after a bit test: a no-op
  `(s32)i` in the second use (batch 233).
- The `.bss` of a State unit is **one struct** in the original (batches 72, 74): declare
  the unit's whole `.bss` range as one struct extern and make every access a member.
- The game state `D_004DEAB0`: a **direct member** (`D_004DEAB0.chara[c].r[k]`) and a
  **cast view** (`((T *)&D_004DEAB0)->…`, even to the same type) compile to different
  code, and the original uses both, sometimes in one function (batch 79). Direct: constant
  offsets fold into `%lo`, and a store through it does not force other values to be
  reloaded. Cast view: offsets stay in the displacement, and a store through it makes
  later reads of other objects reload. Start with the direct members of types.h
  (`GameState` / `GameChara` have the item records `GcItem r[8]`, `money`, the lists and
  the status block since batch 79); when a function misses on a reload after a store or
  on where an offset sits, switch **that access** to the other form. Never replace a
  unit's view everywhere as a clean-up — only per function, while it still matches.
- VU0 (batch 80): the `vu0.h` forms assemble exactly in every unit; a VU0 function is
  ordinary large-function work. Write the `vu0.h` call in the function body (or through a
  `#define`) — inside an inline of a large function it becomes a real `jal`. Add
  `#include "vu0.h"` where the unit lacks it. `QVec v = {0};` is the original's
  NULL-tested byte clear loop (a hand-written loop gets a padding `nop`).
- A caller that keeps an argument register alive across a call to a function **of its own
  unit** (it does not set a1 again before the next call) matches only when that callee is
  a `static` C function defined above it (batch 80). If the callee is still asm, the
  callee is the prerequisite: park the caller with that note instead of spending runs.
- A C wrapper that takes floats and ints: its callers' `jal` delay slot depends on the
  parameter order — floats before the trailing ints matched where the natural order did
  not (batch 73). Change a wrapper's parameter order only if it and all callers match.
- Template trap (batch 71): an inline function **used before its definition** compiles
  silently as a real call — define inlines above their first user. (`gen_variants.py`
  expands `@{NAME}` in the template head too since batch 73; `mwcc_try.py` accepts a
  staging file's placeholder comment as the insertion point — no scratch stub needed.)
  `tools/apply_variant.py` puts a chosen variant back into the unit file.
- A phase-switch "store blast" (hundreds of stores setting up interpolators): write the
  interpolator commands in the order of each case's **last nonzero** store — MWCC moves
  the zero stores down to the next call (`tools/store_decode.py`,
  `tools/case_stores.py`; batches 71 and 73 placed 500+ stores at the first compile).
- A same-unit C callee that no other unit calls: try it `static` (defined above its
  callers) when a caller misses on registers or on what is reloaded around the call —
  MWCC then knows which registers the callee uses, and the caller's code changes on
  both sides of the call (batch 175: two functions matched that way). Keep it only if
  the whole unit still matches.
- A GS packet function (a row of stores into a packet buffer): write it in the form
  of the nearest matched sibling first and vary only the store grouping — three large
  ones matched at the first compile that way (batch 173).
- When a caller sets up a1 / a2 before a call whose prototype has fewer parameters, the
  prototype is wrong, not the caller (batch 71: sc_ctrl's `func_00183090`). Fix the
  prototype in the owner's header and re-check the owner.
- Byte fields passed to a callee whose prototype says `int` can be loaded out of order:
  try `u8` parameters in the prototype even when the callee's entry code has no `andi`
  (batch 65).
- Set parameter widths from the callee's entry code (`sb` / `andi` = u8, `sw` = int).
- For runs of field stores use `tools/store_decode.py`; `MATCH*` there means two stores
  are swapped. Always include the natural source order among the variants.
- Loops (batches 90 / 91, guide §6 "Loop pragmas as plain C" and "Loop unrolling and
  register webs"): never write a loop pragma or a volatile re-read of a count first. Run
  `tools/dk.sh python3 tools/loop_guards.py --unit <Unit>` when you open a unit: a loop
  that keeps its constant-init guard has an enum-typed counter; an index or a loop test
  with an int / u32 conversion stops strength reduction / unrolling for that one place;
  a `for` without an init statement is never unrolled.
- Two values in swapped registers and nothing else wrong (batch 96, guide §6 "Register
  numbering", `docs/notes/batch96.md`): the value the original gives the **lower**
  register must be numbered **later**. Parameters come first, then real locals in
  declaration order, then the compiler's own values, and last every later reuse of a
  variable that was already used. So: declare that variable later, or make it a later
  web (reuse a variable that already held a call result or a pointer load); a dedicated
  local per loop does the opposite (batch 91). Try this before any other spelling.
- When the last mismatch of a caller is an argument register, read the callee's entry
  code: an asm callee can take more arguments than its C callers pass (batch 93,
  func_0021EB30 reads `a1`).
- A unit whose original writes `GS->arr[i].x` everywhere has no local record pointer:
  when a small function misses on an extra address register, drop the pointer first
  (batch 148: seven functions).
- A register-only miss: sweep the order of the **first definitions** (the first
  assignments at the head, a statement moved into or out of a for-init, the
  definitions inside an earlier loop) before the order of declarations — three of
  study 224's four matches; when one `//%%perm` part changes the score without
  matching, sweep it jointly with the next part (`docs/notes/batch224.md`).
- A `.rodata` table that still has an `INCLUDE_RODATA` line in its unit is declared
  `extern const u8 X[]` and read through a cast: a typed `extern const f32 X[2]`
  matches in the harness and stops the real build (batch 217).
- A table load that ours keeps inside a loop with calls (the original loads it once
  before the loop): declare the extern `.rodata` table `const`. A stepped value the
  original builds as its own induction variable: write `x + i * step` in the body
  instead of a `d += step` variable of our own (batch 223, func_0034FF80).
- A value returned by an inline is numbered where the inline expands, after the
  declared locals: when only that value's s-register is wrong, write the inline's
  body out in the function (batch 219, func_0018FF00).
- **A harness MATCH with a `LABELS:` line under it is not a match.** The score masks the
  label names, so stores to separate labels "match" in any order (two stores of one value
  come out in reverse source order; batches 231, 233). Since batch 235 `mwcc_try.py`
  prints `LABELS: …` with the first wrong reference: fix the order before you commit or
  promote (guide §3). A function
  that never reads `a0` but keeps it free has a parameter it only passes on.

**Forms from the Persona 4 project's notes (study 286, `docs/notes/batch286.md` steps 2-3; our own summaries, moved here in batch 275)** - candidate forms for register / order misses, each as *symptom* -> form. Items (2) / (3) matched func_00335220 (with `tools/regwhatif.py`'s model); the others are untried on our parked files. The model behind them: `tools/regwhatif.py` (core, the tools of section 2).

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
- (1) *The mechanism of the numbering* (theirs, measured in the compiler): every `local = expr` is
  a temporary plus a copy; `propagatecopyinstructions` folds a single-definition local into
  that temporary (its number becomes a late codegen number) **unless the local has a copy
  use**: passed as a call argument, copied into a conversion / CSE temporary, a struct-copy
  cursor or another local, or not available at a later use (assigned under a condition and
  used under it later; assigned in a loop and used after it). Our batch 102 "copied locals"
  rule is the first case; the other cases are new levers.
- (2) *A value numbered as a temporary must be a declared local* -> **give it a second name**
  read in a later block (`r = q;` then use `r`; `cursor = (s8 *)weights;`), then place the
  declaration. (Matched func_00335220 here, step 3.)
- (3) *The same* -> **repeat one conversion of it** (`(s32)x` / `(u32)x` at two uses, the first in a
  later block than the assignment): the CSE copy is a copy use (`(u8)` does not work - andi).
- (4) *The same* -> **make the defining copy a conversion** (the field typed `u32` while the local
  is `s32`; a parameter typed `void *` copied into a typed pointer).
- (5) *A read placed early / late against the original* -> a local with **one** definition is
  substituted into its use (`IRO_ExpressionPropagation`); with a second definition anywhere it
  stays where it is written - split or merge locals by site.
- (6) *An address `addiu t, b, K; lw x, 0(t)` where ours folds `lw x, K(b)`* -> the same field read
  twice (the CSE address temporary stays).
- (7) *Retail recomputes an expression before each call, ours computes it once* -> **assign one of
  its inputs again before each call** (`y = ofs.y + pos.y;`): each new definition ends the
  availability of the common expression (per-call copies do not: copy propagation runs first).
- (8) *A reload the original keeps after a copy* -> copy through **one-element aggregates**
  (`*(f32 (*)[1])&pos[0] = *(f32 (*)[1])src;`).
- (9) *`c.lt.s` + `nop` with no branch* -> the dead `if (a < 0) a += 360;` under
  `opt_dead_assignments off` (our pragma sweep has the pragma, not the symptom).
- (10) *Retail keeps `addiu sN, sN, 8` and a copy for an advanced pointer argument* ->
  `f(..., (T *)(entry += 8))`.
- (11) *A global loaded after index arithmetic, retail first* -> a block-scoped `u8 *base = g;` at
  the top of the loop body.
- (12) *`daddu s2, s1` at the top of each case, calls through s2* -> the copy survives only while its
  source is still live: keep using the source after the switch.
- (13) *Which of two equal values is spilled* -> an exact spill-score / degree tie goes to the
  virtual scanned later.
- (14) *`move v1, s2` where s2 already holds `a + i` (and a, i stay in s1 / s0)* -> the
  post-colouring CSE: write the later address expressions with conversions so the frontend
  does not merge them (`(u32)a + i`, `a + (u32)i`).
- (15) *Retail tests v0 before copying the call result to an s-register* -> the assignment inside
  the condition: `if ((t = f()) != 0)`.
- (16) *`add.s` with the conversion first* -> the product in its own named local.
- (17) *Index-first `addu`* -> `s32 off = i * 12; p = (u8 *)(off + (s32)base);` (base-first:
  byte-offset form `*(T *)((int)base + i * 4 + off)`).
- (18) *A struct-returning call's hidden slot misplaced in the frame* -> name the result in a
  function-scope local declared at the slot's place; *frame copies of structs* -> a
  `static inline` helper taking them by value (its parameter order sets the slots).
- (19) *The callee's prologue copy order* is its parameter order (int and float parameters can be
  reordered freely against each other - EE registers are separate).
- (20) *Kit S01*: a field read before a callback and narrowed after it -> a `u32` snapshot before,
  a separate `u8` conversion after. *S03*: an `addu` operand residual on a table index -> the
  table's real record type (two-halfword records) instead of a flat array.
- (21) *Kit S07*: a narrow decimal cursor -> `u16 n; ... n /= 10U;` (compound, unsigned).
  *S08*: a merged boolean -> fallback-first `act = act == 0 ? (count > 0) : act;`.
- (22) *Kit R04*: allocation result / header cursor rotating v0 / v1 / a0 -> derive the advancing
  cursor from the result first, then the stable alias. *R14*: a collapsed join block -> assign
  the arms' pointer in each arm and the continuing base once after the join. *R15 / S09*: a
  float operand orientation -> the new value into a different dead float local.

**Batch 261 (matches of batch 277 / study 286 applied)**

- *A loop's close inverted around the body's first load* (ours `slti at; beqz join; nop; b body;
  lw a2`, the original `slti v0; bnez body; nop; b join; nop`, the 8-align pads shifted after it):
  `#pragma opt_optimizecontrolflow off` (push / pop) around the whole function - func_002C04C0
  (0x10B0 bytes) matched with no other change after 12 runs of spellings; the pragma sweep found it.

**Batch 261 Part B (the prototype sweep, `tools/proto_sweep.py`)**

- *Which caller prototypes take the definition's narrow width*: a `u8` / `u16` parameter mostly
  carries over to the callers' prototypes (25 of 29 caller copies kept it, their units MATCH; the four
  that fell keep `int`: effect.c's func_0014FBE0, tu_00167600.c's func_0016E910, tu_0024EDC0.c's
  func_002081D0 / func_002081F0), a `u8` **return** never did (0 of 8 copies: the callers of
  func_001F9030, func_00208310, func_00208340, func_002105B0, func_002BA640, func_00309B10 fell to
  88-99% - they use v0 without an `andi` or mask it themselves): a caller's prototype of a function
  that returns `u8` says `int`. No parked score moved with any of the 25 callees.
- *A constant added to a reused sum is folded into it* (the original `addiu t, a0, 2` on the
  kept `l + (y + 0x12)`, ours `addiu t0, s3, 0x14; addu`, one instruction more): a named local
  for the sum, assigned **right before the store that first uses it** (`b = l + (y + 0x12);
  p[38] = ...(b)...; ... b + 2`) - assigned one statement block earlier it is computed early
  ([order], 94.8%); the sum written out three times, `2 + (...)` or `(...) + 2` all fold
  (batch 261, func_001A7EA0 0x1A7EA0, the sprite macro unrolled for that one sprite).
- *A byte field kept in an s-register and passed with `andi aN, sX, 0xFF` to a `u8` parameter*:
  the local is an `int` (`int n = u->f74;`); a `u8` local passes it without the mask and also
  takes another s-register (batch 261, func_001D5310 0x1D5310: with `int n` the e / n
  registers came right as well).
- *Two loops of one function reuse the counters; only one loop's pair is swapped* (s1 / s2): the
  counters are copied locals (call arguments), so swap their **declarations** (`int x; int z;`)
  - each loop's pair is its own web, the declaration order numbers them all (batch 261,
  func_00196450 0x196450, 97.5% -> MATCH; `tools/regwhatif.py` named the two webs).
- *A call-until-true loop tested at the top* (`jal f; nop; bnez v0, out; nop; jal g; nop; b top`):
  `for (;;) { if (f()) break; g(); }`; `while (!f()) g();` is rotated (test at the bottom,
  71.4%) (batch 270, main 0x1029F0).
- *Two stack locals in swapped slots, every instruction else the same* (only the `sp` offsets
  differ): the declaration order decides the slots - in func_00217D00 the input vector `QVec v`
  is declared before the vftoi4 result (83.7% the other way; batch 270, 0x217D00). One run.
- *`x == 0 || x == 1` on a u8 field that the original keeps as two branches* (`beqz; li 1; bne`
  on one `lbu`): the plain spelling becomes `sltiu 2`, `!x || x == 1` adds an `andi 0xFF`;
  `(k = o->f15A) == 0 || k == 1` with an `int k` keeps the two compares (batch 263, 0x2AF950).

**Batch 272 (tu_00114ED0, the CD / GS / sound service; put into the guide by batch 265)**

- *A caller stuck near 98% with a same-file callee: try the callee `static` before a pragma
  sweep* - func_001171B0 (0x1171B0) matched only once func_00117000, its only caller's callee,
  was `static` (as a global: 97.8% after a 120-order sweep, the argument set-up scheduled around
  the `jal` differently). Check every function whose only caller is in the file.
- *The sound command macro*: `WaitSema(sema); if (pos > 0x3F2) { flush(3, pos, buf); pos = 0; }
  n = cmd(&buf[pos], ...); if (n > 0) pos += n; SignalSema(sema);` - eleven functions share it (a
  `#define SND_LOCK()`); `> 0x3F2` gives the original's `slti at` (`>= 0x3F3` gives `slti v0`).
- *An int store written before a byte store comes out after it*: `D_0039C470 += n;
  D_00472280[i].vol = v;` gives the original's `sb` then `sw` (the other source order loads the
  position after the address arithmetic) - func_001179E0, func_00117C70.
- *A loop-invariant byte argument hoisted out of the loop* (`andi s0` before it): `f(..., v &
  0xFF)` with an `int` parameter on the callee; a `u8` parameter re-masks inside the loop
  (func_00117C70).
- *A search-retry loop with `sltu; xori; bnez`*: `for (;;) { if (f()) break; }`; `while (!f())`
  becomes `beqz` (func_00115E10).
- *A clamp `sltiu at, n, 0x401; bnez; daddu k, n (slot); li k, 0x400`*: `k = n; if (k > 0x400)
  k = 0x400;` (the `?:` form adds a branch).
- *A frame 0x10 smaller than the original's around `sceCdlFILE`*: the struct is 0x24 bytes (with
  the `flag` word); the 0x20 version gives the smaller frame.
- *A 31-bit pointer field* (`dsll32 x, w, 1; dsrl32 x, x, 1`): `((T *)&w)->addr` with `u32 addr :
  31; u32 isname : 1;` (func_00115F80's request words).
- *libgraph PMODE / FRAME / ZBUF fields as u32 bitfields* again: func_00117340 (0x1F0) matched
  first try with tu_00100DE0's field order, the PMODE fields in a `for (i = 0; i < 2; i++)` over
  `disp[i].pmode` as EN1, EN2, MMOD, SLBG, ALP (other orders 75-81%).

**Study 288 (the register leads of `tools/regwhatif.py`, Parts A-C; put into the guide by batch 265)**

The common rule: regwhatif's "number X after Y" becomes statement order **once the value lives in
a variable the compiler does not forward-substitute** - a second definition, a reused variable
(a later web), a named local passed straight to a call, a declared constant local, an asm
output. Single-definition locals, inline parameters and pointer locals are substituted and never
moved the numbering.

- *[regs] A constant stored through a reloaded index has the other register of the two* (an
  assignment numbers its right side first): load the index into a variable that **already has a
  definition**, then store - `id = T->st[k].last; G->r2150[id].f8 = 2;` (func_00278FD0); a new
  single-definition local, a `(u8)` cast or store inlines change nothing.
- *The same with a loop counter at hand*: the index into the **reused counter** for the first
  store only - `i = SB.cur; GC->pl[i].f04 = 5; GC->pl[SB.cur].f15 = ...;` (func_00327EA0,
  func_003283A0 with `k = G->ord[1]; GC->pl[k].f2B = 1;`).
- *A hoisted loop invariant (a divisor constant) numbered after `&local`*: its expression in its
  own statement into a **two-definition** variable that also holds the loop's earlier value - `r =
  rand() % 0xFFFF; ... r = rand() % 0xF4; vu0ScaleVector(&t, &e->d, 4.5f * r);` (func_00348540).
- *Two s-registers swapped: a pointer call result and a call result passed straight into the next
  call*: **name the intermediate result** (`u64 g;` declared after the local it must follow) -
  `g = func_00104B00(img, 0x1D00, k); p = func_00105980(func_00107000(g, ...), 0);`
  (func_002C2AA0, func_00351000; `g = ...` inside the argument list: no change).
- (partial) *A stack address `&v` argument of a vu0 inline in a loop, the hoisted pair swapped*:
  `&v` through a **reused** pointer assigned in the for-init, `for (k = 0, q = &v; k < 4; k++)`
  - registers right, one schedule left (func_0034AB30, 99.4%).
- *[regs] FPR: the result of an inline nested in another inline (fabs_bits inside a test inline)
  numbered after a top-level inline's value*: write the nested asm as a **statement into a
  declared local** - a macro `T33_FABS(ab, len)` (`"=f"(ab) : "f"(len)`), then `if (t33_w(ab))`
  (func_003355B0, func_003372D0). Nested inlines expand after all top-level ones; a wrapper inline
  around them becomes a call (inline depth).
- *[regs] FPR: int -> float times a float field, the field's FPR one off*: a two-definition local
  holding the **field first**, `y = eo->f9C; y = eo->f8C * y;`; a two-definition local put first
  in a commutative `mul.s` where the original keeps it second: **`#pragma opt_arithtransformation
  off`** around the function (func_00152B30; found by the pragma sweep).
- *[regs] A hoisted loop-invariant float constant numbered after the inline values of the body*:
  a **declared local assigned the constant as the loop body's first statement**, used everywhere
  the constant is - `zero = 0.0f; if (zero < *fp) ... t204_clamp(col, zero, lim)`
  (func_00205150; assigned before the loop: `mtc1` before the guard, [order] 96.2%).
- *[regs] A plain swap verdict between two multi-definition locals*: **swap their declarations**
  (func_001BFC90) - re-run a declaration sweep after adding a local (an old 720-order sweep
  predated it).
- *[regs] Two loads of one comparison in swapped registers*: the right side's load (or its index)
  into a **reused** local first - `top = G->pl[ord[1]].money; if (G->pl[j].money < top * 3 / 2)`
  (func_0028A820) or `top = ord[1]; if (G->pl[j].money < G->pl[top].money * 3 / 2)`
  (func_0028A960, where the money form gives [order]).
- *[referent] A member offset folded into the base (`sb 0x0`, orig `sb 0x2E73`)*: store through
  the unit's **cast view** (func_003283A0).
- *[regs] FPR: a quotient numbered before an independent cvt*: **interleave the statements** with
  a two-definition local whose second definition follows the quotient - `m = 200.0f + E; a =
  (f32)A; m /= 400.0f; a = a + 5.0f; r = 250.0f * a * m / k;` (func_0024F6B0).
- *[regs] Two strength-reduced IVs swapped (s + i*16 / i*16)*: the IV that must come first as a
  **two-definition local before the other use** - `e = s->c->f4; e += i * 16; p = &s->n[i];`
  (func_00236C40).
- *[regs] The constant of a compare numbered after an address chain*: the constant in a **declared
  local** - `int k = 1; Chara *c = CH(o->f15B); if (o->f15A == k)` (func_00159190; k assigned
  after c: no change).
- *[regs] FPR: a value coalesced with a VU0 inline's parameter numbered late*: the other inline as
  the **same asm as a statement macro into a declared local** (`T33_M30(t, u, s); return t;`),
  so the value keeps its declared number (func_00335830).
- *[regs] `or` of a GS XYZ word with the y term as rs (orig the x term)*: the **y word in an s64
  local already shifted**, the **x word in an int local** - `y0 = (u64)(...) << 16; a = (int)x *
  16 + 0x7000; p[6] = (u64)a | y0 | ((u64)z << 32);` (func_002970C0, func_00343710).
- *[order] Two register copies before a loop (e = p / i = 0), the second loop's pair swapped*:
  the first loop `for (e = p, i = 0; ...)`, the **second loop with its own counter** `int l`
  (reusing i: its later web is numbered after e's) (func_00346AF0).
- *[order] `&d` computed before the other two addresses of a vu0 inline*: the inline as an **asm
  statement with the operand list reordered** (`"r"(b), "r"(a), "r"(d)`): an asm statement's
  operand list order is evaluation order; inline parameter orders never move it (func_0020D840).

**Study 284 (two stores the original keeps in source order; put into the guide by batch 265 Part B)**

- *A store (or load) of a separate label inside a big block keeps source order after a store
  into the block* (ours `b J; nop` where the original has `b J+4; sw`, or the label's `lui`
  scheduled before the block store - `[code] ours has more: nop; ours lacks: sw` at a join, or
  `[order] (sh / ours lui)`): read and write the label **as a byte offset of the block's own
  symbol**, e.g. `*(u16 *)(D_005BE140 + 0x30E8)` for D_005C1228, or `((T28DTurn *)(D_005BE140
  + 0x313A))->size` for D_005C127F. The two accesses are then one object and may alias, so
  MWCC keeps their order. A struct member of a view of the block (`((View *)D_005BE140)->kept`)
  does not work: the block's base is kept in a register (92.8%). Fixed func_00338910 /
  func_00339300 (99.5%) and func_00288DB0 / func_00288F40 (99.0%). This is "Rule 2" (a load the
  original keeps below a store) for stores as well as loads.

**Batch 274 (the rows around tu_00114ED0: listener / voice library, stream wrapper, C runtime,
VU0 start-up, sort and memory utilities; put into the guide by batch 265 Part B)**

- *`sqrt.s` from C* (`c1 0x...` in objdump: EE sqrt.s): `sqrtf(x)` gives sqrt.s, but this
  library has it as a **volatile asm** `static inline f32 s114Sqrt(f32 x) { f32 r; __asm__
  __volatile__("sqrt.s %0, %1\n" : "=f"(r) : "f"(x)); return r; }`: it keeps a root whose result
  is never used (sqrtf drops it) and schedules the code around it as the original (func_00114C80
  87.6% -> 93.1%, then MATCH). `__builtin_sqrtf` is a real call.
- *Sony libvu0 text in reorder mode* (no `.set noreorder`): helpers on vf4..vf9 (qmfc2.ni + mtc1
  for InnerProduct) without the noreorder brackets fold member addresses into the operands
  (`lqc2 $vf4, 0x60($a0)`) while local arrays stay `addiu vX, sp, n` - func_00114650
  (sceVu0CameraMatrix inlined) matched at the first compile with local `s114*` helpers;
  include/vu0.h's vu0ApplyMatrixSony is the noreorder variant.
- *A 128-bit integer type*: `typedef int T __attribute__((mode(TI)));` works in MWCC (lq / sq,
  `sq $zero` for `= 0`) - the quadword fill / copy loops of tu_00118670.
- *A float product's operand order*: `x = 16383.0f * x;` (result into an operand variable) gives
  `mul.s d, x, k`; `(int)(16383.0f * x * v->f00)` in one expression keeps `k, x` (so does a
  product into a new variable).
- *An empty else-if arm* gives `bc1t next; nop; b join; nop`: `else if (d >= o->f44) { g = 0.0f; }`
  with g already 0.
- *Loops*: an int counter against `16u` stays rolled (func_00118950's byte loop); reusing the
  earlier counter `i` gave the original's registers where a fresh `k` swapped them. A
  quicksort's push tests are `i - lo > 10` (not `>= 11`), its partition test `i - lo > hi - j`
  (`hi - j < i - lo` swaps the subtraction registers).
- *A clamp by ternary* `k = (k < nq) ? k : nq;` (func_00118E30; the if-form schedules otherwise).
- *Call arguments sharing one `lui`*: `func_00143270((void *)0x70000040, (void *)0x70000000, f)`
  - a1 is the second pointer argument, not a temp.
- *A runtime file built without `-flag no_branch_likely`*: func_00118220's `bnel` needs
  `#pragma no_branch_likely off` at the top of the file (the C runtime, tu_001181C0).
- *Four linker symbols at one address*: func_001181C0 passes 0x39BE80 four times, each with its
  own `lui / addiu`; one symbol gives one `lui` and three copies. Four distinct externs match
  (`config/symbol_addrs.txt` names the three extra ones).

### Batch 276 (tu_0017DAE0, tu_0017B170) and study 290 Part A (put in by batch 267)

- *A range test `lo <= c && c <= hi`* (the bound on the left in the low test) gives `slt at, c,
  lo; bnez at` like the high test; `c >= lo` gives `slt v1` for the low test (func_00180290,
  72.2% -> 94.0%).
- *Byte cells from repeated casts*: `c5[0] = (int)p.x / 5000; c5[1] = (int)p.z / 5000; c1[0] =
  (int)p.x / 1000; ...` - MWCC CSEs the two cvt.w.s and gets the original's registers; int
  locals x / z rotate the magic-number register (97.8%). Where the values are reused across a
  call (func_001808D0) the int locals are the original's form - try both.
- *vu0CopyVector with the source operand first* (`"lq $6, 0(%0)" "sq $6, 0(%1)" : : "r"(s),
  "r"(d)`) sets up the source address (`lui; addiu v1`) before the destination (`addiu v0, sp`);
  the vu0.h order is the other way round (func_001808D0).
- *A float flag set by a compare whose true path is placed second*: `if (!(x < y)) { clear }
  else { set }` gives `c.lt.s; bc1t <set>`; a following `else if (!(x < y)) return 0; return 1;`
  shares the `return 1` label (func_00180290's tail).
- *Insertion sort*: `for (k = i; k != 0; k--) { if (!(a[k] < a[k - 1])) break; swap }` - the
  `&&` in the for condition gives another loop shape (func_001808D0).
- *Set-up instructions after a div*: list pointers set in the for initialiser `for (u = .., i = 4,
  pl = list, pd = dist; ...)` come after the `div` of the statement before; set before the loop
  they come first (func_001808D0).
- *An unsigned compare against a constant*: `n > 0x1E` gives `sltiu at, a0, 0x1F; bnez at`,
  `n >= 0x1F` gives `sltiu v0` (func_0017BB80).
- *Three ids skipping a call*: a switch with the cases ascending (0x48, 0x4A, 0x4D) gives the
  original's beq chain; the `||` chain (97.2%) or descending cases (98.9%) do not (func_0017BD10).
- *A packet-alloc inline that reads the buffer index once for both paths*: initialise the index
  local at its declaration, before the used / end loads (`int h = D_0039C4DC;`); without it
  each path loads it (func_0017B170, 67.1% -> 74.4%).
- *[regs] A GS scissor word whose last `or` takes the yh << 48 term as rs* (the original: the
  accumulated x | xw << 16 | y << 32): the first three terms in one s64 local and the last term
  shifted into a second, `f = (u64)x | ((u64)xw << 16) | ((u64)y << 32); e = (u64)yh << 48;
  s[2] = f | e;` (func_00343800). The macro or the four terms in one expression keep the swap.
- *[regs] / [order] Two loop-invariant arguments of a vu0 inline in a loop hoisted in swapped
  registers* (or one preheader slot off): the inline as an asm statement macro with the same
  operand list `"r"(d), "r"(m), "r"(v)` and `&v` written in the call (func_0034AB30; the lists
  with m before d do not match).
- *[regs] The float constants of a call to a same-file function take v0 / v1, the original's
  a0 / v1 (regwhatif: "no renumbering, the interference graph differs")*: make the callee
  `static`, defined above the caller - MWCC then keeps physical v0 live across the call and the
  temps start at v1 (func_001B3410 calling func_001B2E80). Linkage changes a caller's registers.
- *[regs] Two temps of an indexed byte address swapped (regwhatif: number the index load
  before base + kind)*: load the index into a dead parameter reused (its later web) right
  before the test and write base + kind in place, `k = GS->pl[pl].chara; if (((u8 (*)[0xEC])
  ((u8 *)&D + kind))[k][0xC5] ...)` (func_001A1CA0; a fresh local or an inline: 92-93%).
- *[order] / [regs] Loop invariants hoisted in the wrong order (their spill slots swapped, two
  padding nops missing)*: write the invariant in the loop at its use, `ya = (s64)T26A_Y8(
  T26A_SY(ofs + 0x10)) << 16;` inside the arm, so MWCC hoists it in first-use order after its
  own hoists (k * 0x1740); a variable set before the loop is computed first (func_002691D0,
  77.2% -> 89.3%, batch 267).
- *[code] MAX's double evaluation should re-read a member just stored* (ours re-uses the
  register both times): write the member in the expression, `r->dang = k; n = MAX(count(
  r->dang), a);` - the first evaluation takes the stored register, the second reads r->dang
  back as the original; `MAX(count(k), a)` gives 10 bad (func_0034BB30, batch 278).
- *[regs] madd.s / mul.s with its two operands swapped in a lerp*: the difference as its own
  statement, `dx = b - a; x = a + dx * t;` gives `madd.s d, dx, t` (`a + (b - a) * t` gives
  `madd.s d, t, dx`); for a plain product `a = hi - lo; a = a * t;` (`(hi - lo) * t` and
  `t * (hi - lo)` both swap); two block locals `a0 = lo; b = hi;` read in that order give the
  pair's load order (func_0034CB00, func_0034B300, batch 278).
- *[code] Frame 0x10 bytes too small with an unused vector local*: an unused local whose address
  is taken keeps its slot, `QVec v; QVec *p = &v;` (a plain unused local is dropped; `*(f32 *)&a`
  on a float in use changes the code) (func_0034B680, batch 278).
- *[code] A global word not reloaded after a vector copy (ours keeps it in a register)*:
  `vu0CopyVector(&d, &src[k])` instead of the struct assignment `d = src[k];` - the asm helper is
  a memory clobber, so the next inline that reads the mode word loads it again as the original
  (func_0034BED0, batch 278).
- *[flow] A clip test as a `c.lt.s; bc1t; c.le.s; bc1t` ladder*: an inline with one if-return
  per axis, `if (x < -w || x > w) return 1;` ...; one `return a || b || ...` expression does not
  give the ladder (func_0034AB30, batch 278).
- *[order] An index load the original does above a packet's first store*: read it first in the
  source, `T34APkt *pk = &s->p[SPR(int, 0x150)];` at the top of the loop body; `&ss->p[..]`
  through a sub-struct pointer local gives the original's `addu` operand order (func_0034AB30,
  batch 278).
- *[calls] `jal fptodp; jal _dpfle` (a float compared as a double, the double constant in a1)*:
  `(double)fabs_asm(x) <= (double)0.7853982f` - abs.s, then MWCC's runtime calls; the unit then
  needs `fptodp` (0x124CC8) and the linker-only `_dpfle` (0x143B50) in config/symbol_addrs.txt
  (func_0034C150, batch 278 / 269).
- *[referent] A struct member's offset folded into a table symbol (`%lo(D_X + 0x4)`, load at 0)
  where ours adds it to the load*: MWCC folds it only for a struct-typed array symbol - declare
  the table `extern QVec D_X[];` and read `D_X[k].y`; no cast of a `u8 [][16]` table does it
  (func_0034CC10, 94.9% -> 96.0%, batch 269: D_00399710 / D_00399860 in types.h).
- *[order] A record's address computed before a call whose result is added to a member*: put
  the call's result into a local first, `add = func(); m = add + rec->money;` - written inline
  (`m = func() + rec->money`) MWCC computes the record's address before the call (85% against
  99.5%; func_00339300, batch 280).
- *[order] Two independent stores whose address work the original interleaves*: the source
  order of the two stores still counts - the original's `sh price; sb step` came from
  price-then-step in the source (the other order: 97.9%; func_00337ED0, batch 280).
- *[regs] A bool stored into a bitfield, its `sltu` in another register*: `fl->b3 = v ? 1 : 0`
  gives the original's register where `fl->b3 = v != 0` does not (97.0%); for `!bit` into a
  bitfield `0 == bit` gives `xor; sltiu` (func_00337D30, func_00337ED0, batch 280).
- *[code] An extra `andi 0xFFFF` before the tests of pad values*: values from padn_trig() go
  into `int` locals (u16 locals add the mask); when two cases of a switch use them, block-scoped
  locals per case take the original's registers (function-scoped: 98.6%; func_00338910 case 4,
  batch 280).
- *[referent] A small struct extern reached with `lui` / `%lo` against the original's
  `%gp_rel` (or the other way round)*: a struct extern of 8 bytes or less is addressed through
  $gp, so the declared size of a view decides it - tu_00329680.c's turn block view must stay
  0x14 bytes (T337Turn) (batch 280).
- *[code] A clamped u16 or u32 add with `daddu` / `daddiu`*: widen to u64 first and clamp the
  wide sum, `u64 g = (u16)add; g += T337_KEPT; T337_KEPT = MIN(g, 0xFFFF);` (the same for the
  battle count D_004E2FD8 + 1: `daddiu`; func_00338910 / func_00339300) and `u64 e = (u64)exp +
  n; if (e > 99999) e = 99999;` with n `u32` (`e >= 100000`: 73.3%; func_001A1B40, batch 280).
- *[regs] An argument register the original never sets before a call*: it is the function's
  own parameter still in that register - pass the parameter (`k`: func_00280960's second
  argument in steps 5 / 8 of func_00337ED0, batch 280).
- *[order] A product added to a value with the `addu` operands swapped*: the product into a
  local first, `u32 m = byte * rate; m += v;`; and a call result kept in an `s16 v` local
  (func_0019E2E0, 95.9% -> 99.7% -> MATCH, batch 280).

### Study 290 Parts B and D, study 292 Part B (put in by batch 269 Part C)

- *[order] A load from a big block that the original keeps below a bit-field store to a label
  inside the block* (`T27_GAME->pl[j].f00` = D_005BE140 + 0x2E48 + j * 0x30 against
  D_005C1287 = D_005BE140 + 0x3147): write the label's bit-field store as a byte offset of the
  block, `((SgBits *)(D_005BE140 + 0x3147))->b1 = 0;` - study 284's rule (a separate label
  inside a big block) holds for read-modify-write bit-field stores too (func_00283830, 99.3% ->
  MATCH; both such stores of the function had to change, one alone gave 99.9%).
- *[order] One instruction one slot off that the compiler makes itself* (a hoisted float
  constant's `mtc1`, a loop counter's `= 0`, an argument's sign extension, a loop index `subu`)
  against a plain instruction: no source form moved it in five functions (statement order,
  two-definition locals, volatile reads, block-scoped pointers, for-init orders, the pragma
  sweep) - one form, then park (func_002CBBD0, func_0021F9B0, func_002AD970, func_0018D8E0,
  study 292; the fifth, func_00288190, was a table without `const`, study 318).
- *[order] A GS scissor word whose y1 << 48 term the original computes first*: the y1 term as an
  s64 local assigned before the word, the other three terms in the expression with `| e` last -
  y1's chain moves up (func_002191D0, 93.6 -> 96.3%, not a match: y0 still first).
- *[order] / graph-differs XYZ words of a vertex macro, x / y temps in swapped registers*: the y
  term shifted into an s64 local, x in place - the middle vertices became exact (func_003542E0,
  89.2 -> 91.8%).
- *[order] XYZ words whose x term the original computes before the y division*: x in an int
  local assigned first, then the y term shifted into an s64 local (func_00202CA0, 58.1 ->
  67.0%). The GS-word forms fix an `or`'s operands only where the word's schedule is otherwise
  right; where the miss is a load order around the stores (func_0031D9C0, func_0017B170) they
  make it worse.
- *[regs] regwhatif "graph differs: rN needs v1, but v0 comes first ... another value is live in
  v0" in a function whose next call on that path goes to a same-unit asm function defined
  above*: that callee was a `static` C function that never writes v0 - test it with an **empty
  static stub** in a unit copy (one run); a MATCH means the callee (and its callees) must become
  matching static C first (func_0018B130 / func_0018ADD0, study 290). A static same-unit callee
  made global changed none of five other "graph differs" callers: there linkage is not the lever.
- *An fmod angle wrap that calls `func_00137098` again in every test and arm* (`jal; c.lt.s pi,
  f0; bc1f` / `jal; b J; sub.s` / `jal; c.lt.s -pi, f0; bc1t` / `jal; b J; add.s` / `jal`): a
  macro around the call, `(PI < FM(x)) ? FM(x) - 2PI : ((-PI >= FM(x)) ? 2PI + FM(x) : FM(x))`
  with `FM(x) = func_00137098((x), 2PI)` (tu_00151020 func_00156450, nine sites; the three
  constants are hoisted into f20-f22 by the compiler before each loop).
- *A member address kept as `addiu a0, s5, 0x290` (in the delay slot of a bit test that folds to
  `lb 0x2DC(s5)`), then `lw a0, 0x44(a0)`*: a real pointer local assigned in the test's block,
  `w = &WSL(o)[0]; if (w->b4C_2) { ... w->f44 ... }` - the use in the next block goes through the
  register. The same access through an inline's parameter or `vp()` folds to `lw 0x2D4(s5)`
  (func_00156450; the same shape is in func_00156EB0 and func_0015DF70).
- *A loop counter in a higher s-register than the two pointers it walks with* (`i` s4, `src` s2,
  `dst` s3): declare the counter before the pointers, also inside an inline (func_00156450:
  61.6% -> 99.1% from the declaration order alone, in the function and in its inline).
- *A load chain split around a float store* (`lw p, 0x11C(o); lw p, 0x208(p)` before `sw $zero,
  0x10(d)`, the `lwc1 4(p)` after it): the pointer in a variable before the store, the field read
  after it (`src = MDL(o)->f208; d->v10.x = 0.0f; d->v10.y = src->v0.y;`); the value read into a
  local first puts the `lwc1` before the store, the direct expression puts the whole chain after
  it (func_00156450).

### Study 292 Part C, study 294 Part A (put in by batch 281 Part A)

- *[order] Argument loads in the wrong order where one argument is passed through a cast*
  (`(int)&r->m[1]`, a2 set before a1): give the callee's parameter the argument's real type (a
  pointer) in the shared prototype - the converted argument is evaluated first, a plain one in
  source order (func_001E39D0: `include/model.h` func_001499F0 `Model *m2`, 99.1% -> MATCH; the
  rule "Prototypes decide the order" again).
- *[order] A plain int argument the original loads LAST behind u8 values* (`lbu a3; andi a2; lw
  a1`): the caller's view of the callee with `int` for that parameter and u32 for the u8 ones - the
  converted u8 arguments go first (right to left), the plain one after them; an all-u32 or all-u8
  view loads the int first (func_0024E240: `func_00165450(Chara *, int kind, u32 chara, u32 d,
  ...)` as the unit's own declaration, 99.1% -> MATCH).
- *[order] A preset `best = NULL` one slot early among the loads of a block head*: declare the
  locals without initialisers and sweep the order of the head's plain assignments (one `//%%perm`
  sweep, 120 orders of five statements in one compile; six match - func_00182810, 98.1% -> MATCH).
- *[regs] A constant store and an indexed stack-array load swapped* (regwhatif: number the
  constant after the address): read the array element into a declared local before the
  constant's store, then store the local (`s = list[r]; pl[k].last = 0x50; pl[k].sq = s;`); a
  pointer local to the element does not do it (func_00331B60, 96.8% -> MATCH).
- *[regs] / [order] A record pointer `&h->r[k]` (a k * 0x2C chain) whose temps get other registers
  next to a flag test in the first block* (regwhatif: "the interference graph differs", the chain's
  temp against the flag's lui): take the pointer from the symbol itself BEFORE the base pointer,
  `T26ARec *r = &D_00583100.r[k]; T26AHud *const h = &D_00583100;` - the chain is emitted ahead of
  the la and the flag's lui is scheduled behind it; h first and r after it changes nothing
  (func_00270910, func_0026A520, func_002691D0, 94.8-99.0% -> MATCH; study 294 Part A).

### Batch 282 Part A, the head of Bullet.c (put in by batch 281 Part B)

- *[flow] A whole roll expression repeated in all three arms of an angle wrap* (3x the divu /
  cvt code): `wrap_h(a + x)` - MWCC substitutes an inline's unmodified argument expression into
  the body; assign first, `a = a + x; a = wrap_h(a);` (func_001B2E80).
- *[order] / [regs] A random float `lo + s * k` with the 0xFFFF divisor built before 65535.0f and
  `madd.s s, k`*: an inline `u32 k = rand % 0xFFFF; f32 s = (hi - lo) / 65535.0f; return lo + s *
  (f32)k;` - `(hi - lo) / 65535.0f * (f32)k` gives `madd.s k, s`, the roll inside the expression
  builds 65535.0f first (Bullet.c's blt_rnd, func_001B2E80).
- *[code] A u8 field to float as `mtc1; cvt.s.w` without the unsigned `bltz` path*: cast it,
  `(int)a->f3A` (a plain u8 converts as unsigned) - func_001B3320, func_001B3410.
- *[flow] An atan2 (vcallms 0x30) computed again in each arm of the angle wrap*: the wrap as a
  ternary macro around the call, `BLT_WRAP(vu0Micro30(x, z))` (tu_00332E20.c's T33_WRAP form) -
  func_001B2F90.
- *[regs] `lbu` of self->f before c->f but the `beq c, self` test first* (two loads swapped):
  `(k = self->f154, c->f154 != k)` with a u8 local inside the `&&` chain (func_001B2F90).
- *[flow] A bool from an inline as `beqz; b; li 1 / daddu 0`*: an int return `x ? 1 : 0` (a u8
  return or `!= 0` give `sltu`) - Bullet.c's blt_mdl_ready (func_001B3410).

### Study 290 Part C, the rows tu_0024BF70 / tu_0024C7F0 (put in by batch 281 Part C)

- *[regs] "graph differs": a value loaded in the first block shares no register with a float
  constant's `lui` / `ori` / `mtc1` in the original, ours loads it between the `ori` and the
  `mtc1`* -> reorder the initialised locals (`Act *a = c->m.f30;` before `ms = c->f110;`): MWCC
  schedules before register allocation and the schedule follows the order of the loads in the
  source; sweep the initialiser orders (`//%%perm`, one variants run of 120) - func_0024BF70,
  func_0024C7F0.
- *[regs] / [order] A loop preheader with a hoisted shift (`1 << (x + k)`) numbered before a
  hoisted large constant (`lui` / `ori`) that the original sets up first* -> the front end hoists
  the shift itself (a temporary before the loop, numbered first), the back end hoists the
  constant later; write the shift amount into the inline's own parameter (`x += k; ... 1 << x`)
  so the front end leaves it in the loop and the back end hoists both in loop order (the capture
  `--keep DIR` shows it: `000001-codegen_entry.pcode.txt` against
  `000004-after_loop_invariants.pcode.txt`) - func_0024BF70, func_0024C7F0.
- *[code] `andi v0, a1, 0xFFFF` before `return def` where the original has `daddu v0, a1, zero`*
  -> the return type is u16 (a u16 parameter returned through an int return is masked) -
  func_0024C7F0.

### Study 294 Parts B-D (put in by batch 285)

- *[order] The terms of a packet word computed in another order than the original, next to a
  term both words share* (the PCode shows the shared chain as temps at the top of the statement):
  every term in its own local with ONE definition, distinct locals per word (y1a / x0a for the
  first, y1b / x0b for the second, the shared y0 once) - a local's definition that a later
  definition kills is substituted into its use, a common subexpression goes to the top of the
  statement that uses it first, the last definition of a local stays where it is (MiniMap
  func_002191D0, 96.3 -> 98.8%).
- *[order] A run of stores to game-state words whose `lui`s pair differently* (original `lui a0;
  lui v1; sw; sw`, ours `lui a0; sw; lui a0; sw`, or the other way round): each word through its
  own symbol (`D_004E2FD4[0] = 0;`), not as a member or an offset of the D_004DEAB0 block
  (`GS->f4524`) - block-offset stores carry another PCode flag and keep their pre-allocation
  interleave after register allocation (func_001A4F70 MATCH, func_001A4E30's tail).
- *[order] Stores to struct fields written in the original's final order, some of which MWCC
  still moves*: write them in the natural order (all fields of one record, then the next) and let
  the scheduler make the original's interleave (func_001A4E30 MATCH; the original's order as
  source 93.2%). Volatile stores do not stop MWCC's scheduler from moving stores past each other.
- *[order] tool*: for an [order] miss the PCode stages of `tools/dk.sh --study python3
  tools/regwhatif.py ... --keep DIR` (codegen entry, before / after scheduling) show where an
  order is decided - the deciding tool in all three functions of study 294 Part B.
- *[code] `and aN, aN, vM; andi vM, aN, 0xFF` ... later `andi aN, aN, 0xFF`* (a masked value
  narrowed twice, ours narrows once and shares it): the second use as `(u32)(u8)b` (or
  `(u8)(u32)b`) - the front end does not CSE the two narrowings, the cleared value stays in b's
  own register (func_0019D730, 96.0 -> 98.0%).
- *A swapped `base + index` `addu` that is a plain load address*: no spelling moves it (array
  index, index-first `off + (s32)base`, base-first byte offset, an accessor inline all give one
  code - the front end canonicalises the sum); look for the schedule / the register of the result
  instead (study 294 Part C, three functions). The index-first form works only where the sum's
  index is a value kept in a local the original numbers first (func_002E18F0's record pointer:
  91.4 -> 92.0%) or the sum is a call argument (func_001E5D60, 88.9 -> 89.5%).
- *[code] A flag word re-read every pass in the original, hoisted (and the loop unswitched) in
  ours, next to stores through pointers*: read it as a member of the block it lives in
  (`D_004DEAB0.f44C0` for D_004E2F70), not through the incomplete-array symbol - a pointer store
  kills a member load, never an `extern T X[]` load (batch 42; func_0018AAF0, func_0018AC90).
- *[regs] / [referent] Two maps of one type cleared by one inline: ours folds each map's address
  into `%lo` of every access (three `lui` per map), the original keeps one base register per map*:
  the map pointers as locals assigned in the block before each call (`m0 = SC_MAP0; clr(m0, k);
  m1 = &D_0058DE30;`), not inline parameters given the address and not locals initialised at the
  top (that gives the second map the register of a later constant) - func_0018AAF0.
- *[code] `not; sltu; beqz` (a materialised `~k != 0` before its branch; ours `not; beqz` or
  `beq k, -1`) and `sltiu v1, v1, K; beqz v1` (ours `sltiu at`)*: the compare stored in a `u8`
  local first, `u8 ok = ~k != 0; if (ok)`, `u8 ok = x < 16; if (ok)` (an enum local works too
  but cost two nops; an int local or an inline is folded into the branch) - func_0018AAF0,
  func_0018ADD0.
- *[order] A load in the delay slot of a flag test in the original, ours `nop` there and the load
  after it*: write the load before the test in the source (`k = d->f1704[j]; if (flag & 2)
  clr(m1, k);`) - MWCC fills a delay slot only from the block before the branch (func_0018AAF0).
- *[referent] / [code] Two words of each record of an unrolled 3-step loop: the original keeps two
  bases (`ori at, 0x9EE0; addu` / `0x9EF0`, offsets 0 / 0x50 / 0xA0), ours one base (+0, +0x10,
  ...) or six bases (`lui 1` + negative offsets)*: two `u64 *` pointers to the two words, each
  stepped by the record size in the loop (`pa += 10; pb += 10;`) - func_0018AAF0.
- *[regs] A constant address the original computes separately (`lui; addiu` of `sym + 0x160`, an
  asm label of its own) where ours derives it from a base register (`addiu t5, a2, 0x160`) or
  numbers it first*: the byte-offset cast of the array symbol `(T *)(D_0058DBA0 + 0x160)`, not
  `((T *)D_0058DBA0)->member` (numbered before the loop variables: every t register one off) and
  not `m0->member` (no lui) - func_0018AC90.
- *[flow] `daddu iN, zero, zero` in the delay slot of an early-return `beqz` in the original (ours
  after the loop guard), and an empty block after a `b` that ours drops*: `i = 0;` before the
  early return and the loop as `for (; i < n; i++)` - func_0018AC90.
- *[regs] regwhatif "number j after q, before m" in the second of two search loops that reuse q /
  j / m*: the second loop with its own pointer and counter (`q2`, `j2`, declared after the first
  loop's k, q, j, m; m and k reused) - a reused variable's web is numbered by its first web
  (func_0018AC90).
- *[order] Constant stores of a switch case (or any block) where the original keeps each `lui`
  next to its own store in ONE register, while the function's other blocks are scheduled
  normally*: `#pragma push` / `#pragma opt_serializeassignments on` / the function / `#pragma
  pop`, the stores in the original's order. With the source order right, the PCode
  `before_scheduling` stage (`regwhatif.py --keep DIR`) already shows the original's final order;
  the pragma sweep finds the pragma (90.8 -> 96.1% in one run; func_00354B20, study 296 Part A).
- *[order] A run of stores to own symbols with luis paired or one ahead, where the original keeps
  `lui; sw` pairs in one register*: one `//%%perm` sweep of the stores' source order - the
  original's final order is not its source order (func_00298390: source A4, A8, AC, B0, B8, B4
  against the final A4, A8, B8, AC, B0, B4; six other orders were MATCH* with inconsistent labels,
  only one clean; study 296 Part A).
- *[regs] A tail of stores before a call whose luis take v0 / v1 where the original takes v1 / a0
  (and keeps `daddu a0` for the call last)*: the original keeps r2 (v0) live across the tail; a
  tail that ends the function gets that from `.end r2` by itself (func_001A4E30 / 4F70). Where two
  calls follow the tail: the callees are `static` (func_001A50E0, batch 326).
- *[code] An int constant held in a local folded into its float conversion (`lui 0x42C8; mtc1`)
  where the original converts the register (`mtc1 s0; cvt.s.w`), the local set at entry*: declare
  the local with an **enum type** (`typedef enum { X_BASE = 100 } XRate; XRate rate = 100;`) - the
  front end propagates an int / s16 / long / register local's constant, not an enum one
  (func_0019D730, study 296 Part B).
- *[regs] / [order] A GS packet word whose last `or` takes the last term as rs (`or v1, y1, acc`)
  where the original has `or v1, acc, y1`*: two locals - the last term `g = (u64)y1 << 48;` right
  after y1's own definition, `f` = the other terms, `word = f | g;`. MWCC puts the last term of any
  one-expression `|` chain first in the root `or`, whatever the source order (func_002191D0;
  RelayCamera.c func_00343800; study 296 Part B).
- *[referent] A record byte read as `%lo(D_X + 4) + k * size`, `lbu 4` (the member's offset in the
  symbol, the index in the load) where ours folds both into the load*: index a record view from
  the member's address, `((T34BRd *)D_0043FA00[0].rd)[k].rx` (T34BRd = the record seen from the
  member; func_0034CC10 96.0 -> 97.6%, study 296 Part B).
- *[flow] A select `bnez ok -> load; b; li 0x80` where ours has `beqz ok -> 0x80`*: `if (ok(k) ==
  0) { r = 0x80; } else { r = <load>; }` - `!ok(k)`, a ternary, an early return and the plain
  `if (ok(k))` all give `beqz` (func_0034CC10, study 296 Part B).
- *[regs] / [order] FPRs of a distance test `r * r <= dx * dx + dy * dy` (r = K / field) where the
  original gives the point's coordinates and both centre fields FPRs of their own (y highest) and
  computes both differences before `mula.s dy, dy; mul.s r, r; madd.s dx, dx`, ours reusing the
  constant's FPR for a field and putting the dx `sub.s` after `mul.s r, r`*: an inline that takes
  the point as float parameters, the differences first and the radius last - `static inline int
  mn_far(MnMap *m, f32 x, f32 y) { f32 dx = x - m->f260; f32 dy = y - m->f264; f32 r = 50.0f /
  m->f244; return r * r <= dx * dx + dy * dy; }`, called `if (m->fl.b0) { if (mn_far(m, e->x,
  e->y)) far = 1; }` (MiniMap func_0021A820 97.5% -> MATCH and func_0021ABF0, batch 257; ~45
  spellings in the function body, an inline on the record pointer and an inline with r first
  never gave it: the parameters and loads stay live across the division).
- *[flow] A bool from an inline as `bnez; nop; b; daddu 0 / li 1` (the 0 arm falls through,
  ours `beqz` with the 1 arm first)*: `return x == 0 ? 0 : 1;` (or `if (x == 0) return 0;
  return 1;`) with an int return; `x ? 1 : 0`, `x != 0 ? 1 : 0` give `beqz`, `!x ? 0 : 1` adds
  instructions, `!!x` gives `sltu` - PartsSugo6's ps_human (func_002916A0, batch 257: the
  inline on `SG_GAME->pl[i].f24.b1`, the record address recomputed at every call).
- *[code] / [regs] A loop whose two-instruction constants the original hoists into s-registers
  (and its float constant into f21) while ours rebuilds them in the body, next to a 0x40-byte
  copy `lq a2 / a3 / t0 / t1; sq` through a base register (`addiu v1, sp, 0xC0`)*: the copy is
  `vu0CopyMatrix(&c, (void *)0x70000000)` / `vu0CopyMatrix(q, &c)` (sceVu0CopyMatrix asm), not a
  struct assignment - with the assignment (sp-relative `sq`) MWCC hoisted nothing out of that
  loop and the frame came out 0x20 smaller (effect func_001D0F10, batch 257, parked 98.8%).
- *[regs] FPR: a call-crossing float local t in the original's lower FPR against a hoisted loop
  float constant*: give t an earlier web - `t = v.w;` as the bound of the clip test, passed to
  the clip inline as a parameter (`fx_clipw(&v, t)`) - so its value at the calls is a later web;
  the loop constant as a declared local assigned in the loop body where the original hoists it
  (`o = 500.0f;` after the first two packet stores: hoisted third, as the original); assigned
  before the loop it keeps the FPR but its `mtc1` goes first in the preheader (effect
  func_001D0F10, batch 257).

### Study 296 Part C, study 298 Parts A-C (put in by batch 257 Part E)

- *Method: an `[order]` miss read through the PCode stages of a miniature* - `tools/dk.sh
  --study python3 tools/regwhatif.py <miniature.c> <func> --keep DIR` works on any file with a
  `//@ <func> 0x<any image address>` tag (the comparison is junk, the stages are real). When the
  `after_register_allocation` stage already has the original's order, the miss is made by the
  post-allocation scheduler (not captured): look at the WAR edges the allocated registers add,
  not at the source order. This refines "One instruction one slot off that the compiler makes
  itself" (study 292): capture the stages first (study 296 Part C).
- *[order] A loop body's first `lh` of a copied record field one slot after an independent
  `subu` (the post-allocation scheduler; the pre-allocation order is already the original's)*:
  copy the record's four s16 fields as ONE struct assignment of a 2-byte-aligned 8-byte struct,
  `*(T2C2Rect *)r = *(T2C2Rect *)p->tgt;` with `typedef struct { s16 v[4]; } T2C2Rect;` (the
  same four lh / sh pairs, scheduled with other priorities) - func_002CBBD0 99.9% -> MATCH.
- *[regs] / [order] Two luis of one block `lui v0 (B); lui v1 (A); lbu v0, B; lbu a0, A` where
  ours has `lui v0; lbu a0, A; lui v0; lbu v0, B`, with a `k = 0` (or another cheap ALU op)
  between the two reads in code order*: keep A's read first and pin B's read in a two-definition
  local BEFORE the `k = 0` (`u8 c = W.f122; int p = W.f124; p = l->id[p];`): the pre-allocation
  scheduler then fills the slot after A's lui with B's lui, the two interfere and B's (numbered
  later) takes v0 - func_001EED10 99.5% -> MATCH. Pinning B before A swaps the two lui registers.
- *[regs] / [code] `mov.s f20, f12` before a `mul.s f20, f20, fX` at the top of a function with a
  float parameter*: reuse the parameter as the product (`dt *= mv->f54;`), not a new local
  `dt2 = k * mv->f54` (func_0015DF70, study 298 Part A).
- *[code] A field read through a cast struct view (`((V *)p)->f04`) keeps `p + 4` in an
  s-register across calls (`addiu s4, v1, 4`, loads at 0(s4)) where the original reads the field
  off p*: write it as a deref of the pad, `*(u16 *)&p->pad02[2]` - the same code as a real field.
  A cast view of a shared struct is not neutral in MWCC (address kept in a register, operand
  evaluated first); with a `%lo`-folded global it costs nothing (func_0015DF70, study 298 A / C).
- *[regs] FPR `c.le.s` with the two floats swapped on `(f32)n <= *(f32 *)&mv->pad70[4]`* (MWCC
  emits the pad deref before the conversion; a real field the other way): one block-local `f32
  fl;` assigned `fl = n;` before each compare (two separate block locals leave one compare
  swapped) - func_0015DF70.
- *[order] `lw t1, 0x110(s2)` before a test with `lw t0, 8(t1)` in its delay slot, where two other
  copies of the same lookup load them inside the else block*: an inline that reads the motion set
  and its table first (`ms = o->f110; tab = ms->f08; a = o->m.f30; t = a->f14;`) - func_0015DF70.
- *[order] The original loads the test pointer (`lw a1, 0x11C(a0)`) before an unrelated pointer
  (`lw s4, 0x210(a0)`) in the entry block*: read it into a local in its own statement before the
  other assignment (`m = MDL(o); a = o->m.f30; if (m) s = &m->s210;`) - func_0015DF70.
- *[regs] `addu v1, s2, v1` (base first) for a slot `o + idx * 0x70 + 0x290`*: `(WSlot *)(o->pad290
  + idx * 0x70)`; `&WSL(o)[idx]` gives `addu v1, v1, s2`. Where the original has `addu v1, s2, v0`,
  `lb 0x2DC(v1)` and `addiu a0, v1, 0x290` in the `jal`'s delay slot: the slot pointer written out
  in the test and in the argument, no local (a local puts the `addiu` before the test) -
  func_0015DF70, func_00156EB0.
- *[order] A bitfield write through an inline with a constant 0 (`andi a0, zero, 1; sll a1, a0, 5`)
  after two stores*: the stores in source order first, then the inline - the `lb` reuses the
  stores' base register (`set_b9C_5(mv, 0)`) - func_0015DF70.
- *[regs] A caller keeps values in t-registers across a `jal` to a same-unit callee where the
  original keeps them in s-registers, and `tools/static_scan.py` made that callee static while its
  only caller was asm*: the callee must be global (the reverse of "Static callee keeps
  registers"); check the callee's linkage whenever an asm caller becomes C (func_00156EB0 needs
  func_00156350 global, study 298 Part B).
- *[flow] The second test of an early return as `bne; nop; b epilogue+4; ld ra` with a record
  pointer computed between the two tests*: one condition with the assignment inside, `if (n <= id
  || (e = &ms->f08[id])->f02 == 0xFFFF) return;` (the bound on the left gives its load the higher
  register; two ifs merge into one `beq`) - func_00156EB0.
- *[order] `lhu idx` before the `lbu` of the table selector in `&D_X[set].tab[idx]` (ours: base
  first)*: the index into a block-local `int n = e->f02;` in that arm first - func_00156EB0.
- *[regs] regwhatif "number X (an inline's local) after r (the loop counter of a later inline)"*:
  make that counter one function-level local declared first and the loop a macro over it (passing
  X to the later inline did nothing) - func_00156EB0.
- *[flow] An if / else-if angle wrap in one arm of an if / else whose `+= 2 pi` arm falls into a
  separate `b join; lw ...` block*: the wrap as an inline returning the value (`ang = wrap(x)`);
  the ternary wrap gives `b +1` after the `2 pi + x` arm - func_00156EB0.
- *[flow] `c.lt.s const, d; bc1f`* -> `0.0001f < d`; *`c.le.s y, g; bc1t <y store>` with the g
  store falling through* -> `if (y > g) f = g; else f = y;` - func_00156EB0.
- *[referent] `lbu a1, 0x4382(v0)` (the member offset kept in the load) where ours folds it into
  `%lo`*: the game state through a cast view, `((GameState *)&D_004DEAB0)->pl[k].f42` -
  func_00156EB0.
- *[order] / [code] A store blast of interpolator records (a switch of set-up steps)*: an all-zero
  record (both rects zero) is one `from` command (cur, tgt, time, a0, a1, len), a record with any
  nonzero coordinate at + to - even when its target rect is zero too; draft with
  `tools/case_stores.py ADDR --rec ... --draft` and a template of the from / at + to choice per
  record (func_002F9D10 matched at the first compile in its twin func_0034D1E0's form, study 298
  Part C).
- *[code] A record that another unit's function works on (a blink: `lbu +6; sb +4`) while the
  unit's struct has `s16` at +4 / +6*: a cast view of the global's address,
  `((T2F9Bk *)&D_005E7100.cur[i])->a = ...->lo` - free with a `%lo`-folded global
  (func_002F9D10).
### Study 298 Part D (put in by batch 257 Part F)

- *[flow] A materialised `sltiu; xori 1; beqz` (`x >= K` as a value) as the second operand of
  `||`; ours folds it into the branch (plain) or adds `andi 0xFF` (a `(u8)` cast)* -> the
  ternary `e->f3 || (++d->f1728 >= 120 ? 1 : 0)` - func_0018B1B0 (sc_ctrl, parked 92.8%).
- *[code] One test written in both arms of an if inside a loop: the original hoists two separate
  loads of the flag word (two `lw D_004E2F70` in the preheader), ours one CSE'd load* -> read it
  as the member `D_004DEAB0.f44C0` in both arms (the array form `D_004E2F70[0]` is merged; mixed
  forms 73%); the stores in the loop go through another view, so the member loads still hoist -
  func_0018B1B0.
- *[code] `&map->ent[k]` (map a pointer IV, k invariant): ours strength-reduces it into a second
  IV (`addiu t1, 0x290`) shared by both arms, the original adds `map + k * 0x1C` in each arm* ->
  the byte-offset cast `(ScMapEnt *)((u8 *)map + k * 0x1C + 0x160)` - func_0018B1B0.
- *[regs] A pointer IV passed to a call (pt) that the original keeps in s0, below the inner
  loop's map / j* -> declare map and j at the function head; as block-locals of the loop body
  (after pt) they were numbered after pt (pt s2, map s1, j s0) - func_0018B1B0.
- *[code] An `andi 0xFF` hoisted into a t register for a byte stored as a word (`sw s1, 0x18`)* ->
  a local u32 (`u32 side = u->f79;`), not a u8 passed to a u32 parameter - func_0018B1B0.
- *[referent] The struct base in an s-register from the prologue (`lui s5; addiu s5`; first load
  `lw a0, 0x1724(s5)`), ours folds the first load into `%lo` and reloads* -> the cast view
  `(ScEnts *)&D_004C7970` (the rule at 1736-1745 again) - func_0018B1B0.
- *[order] `dy * dy + dx * dx` order (the `mula` of the first-loaded difference)*: write dx first
  and `dx * dx + dy * dy` (the original loads f264 / dy first: MWCC evaluates the right product
  first) - func_0018B1B0.
- (batch 287, cmnparts 0x1B1B30) *[code] One s-register too many (`sq s7` / `lq s7`) in a store
  blast that builds a computed colour (`c1 = SCE_GS_SET_RGBAQ(a, a, a, a, q)`) next to a constant
  one (`c0`); the original materialises q first, then `<< 8`, `<< 16`, `<< 24`* -> the store of the
  constant before the statement that computes the other (`p[4] = c0; c1 = ...; p[7] = c1;`) and a
  float-to-int `w = fw` after the second store: the prepass scheduler follows the statement order
  and the colouring follows the schedule (a parameter moved from s1 to s7; 49 bad -> 1).
- *[flow] Float range tests `c.le.s 0, t; bc1t` then `c.lt.s 1, t; bc1f`* -> `if (0.0f > t) ...
  else if (1.0f < t)`; `t < 0.0f` and `t > 1.0f` give the other compare / branch (batch 287).
- *[regs] `or` of a GS UV word in the other operand order (`or a1, a2, a1`: the `<< 16` term
  first) where u and v are both sums of two loads (`uv[2] + uv[0]`, `uv[3] + uv[1]`)* -> write the
  word with the v term first, `((u64)CP_UV(v) << 16) | (u64)CP_UV(u)`; SCE_GS_SET_UV gives the
  other order when the two operands weigh the same (batch 287).
- (study 300 Part A, tu_002ED2E0 0x2ED2E0) *[code] A slide-in loop whose x is `B - (i * K) / 10`:
  `mult` by 0x66666667, `sra 2`, the sign bit added, `subu` from a register holding B, the IV
  stepping by K* -> write `B - i * K / 10` with the folded constant K (`-0xFA - i * 0x204 / 10`):
  MWCC strength-reduces `i * K` itself; a length `i * 2 + 10` gives the second IV and the register
  copy of 10 that the stores after the loop reuse. A store-blast set-up with a matched twin:
  `tools/case_stores.py --draft` (`--base W:ADDR`, since batch 293, turns folded
  `%lo(D_X)` stores into records), the twin's inlines, the cases in the jump table's block order,
  the loops from m2c's draft - MATCH at the first compile.
- (study 300 Part B, tu_001B5390 0x1B8CB0) *[code] Sprite stores folded into `s1 + 0x2E8 ..` offsets
  but the two XYZ words through `addiu v0, s1, 0x2D0` made after the texture call; ours keeps the
  quad pointer across the call (43%)* -> `t = func_00107040(..); p = (u64 *)&pk->q[k]; p[3] = t;
  ...`: the pointer assigned after the call (copy propagation folds it in its own block, the
  later blocks after the divisions use the register); not `p[3] = func_00107040(..)` with p set
  first.
- *[flow] A u8 state test `beq st, 2; addiu v1, st, -4; sltiu at, v1, 4; beqz`* -> `st == 2 ||
  (u32)(st - 4) < 4`; `st >= 4 && st <= 7` gives one more branch (study 300 Part B).
- *[regs] A pointer local set in a switch at the top that the original numbers after two int
  locals first set later (regwhatif "number r33 (pk) after r35 (h)")* -> declare the ints first
  (`int w; int h; T1B5Win *pk;`, `pk = NULL;` as a statement); a `//%%perm` of the three
  declarations found it in 6 versions (study 300 Part B).
- *[code] A set-up switch compiled as a compare chain (sparse cases 0..20 tested from 20 down,
  the bodies ascending) that stores whole interpolator records and calls the blink / sound
  functions* -> the cases in ascending order, `tools/case_stores.py --draft` per case and the
  at / to inlines of the twin ScenePreBattle.c func_002CDBF0 (`pb_at` / `pb_to` as `tb_at` /
  `tb_to`): func_002BC070 (tu_002BBF00, 659 insns) matched at the first compile (batch 287 Part
  B). A `sw $zero` to an f32 global there is plain `= 0.0f` (an int-cast store gives the same).
- *[code] Four constant font-state stores (TB_COL(5) / PB_COL(5)) that the original repeats
  right before an identical set (an else arm's last TB_COL(5), then the TB_COL(5) before the
  next loop), ours without the first set* -> MWCC drops the stores a later identical store
  overwrites with no load or call between; the second set as volatile stores
  (`*(volatile int *)D_0047C0A4 = c;` ..., tu_002BBF00.c `TB_COLV`) keeps both (func_002BE460,
  batch 287 Part C; the same as StateBattle's `next` store).
- *[flow] A padding nop before the epilogue after a function-ending loop (the label at an
  address ending in 4 in the original, ours 8-aligned)* with the body in `if (f == 0) { ... }` ->
  the early return `if (f != 0) { return; }` and the body after it (func_002BE460, batch 287
  Part C).
- *[order] A spilled local's preset (`li v0, 0x10; sw v0, 0xC0(sp)`) one slot early in ours,
  before the `lw` of the entry's other chain* -> the preset in the for-init after the counter:
  `for (i = 0, sel = 0x10; i < 3; i++)`; a statement before the loop, `sel = 0x10, i = 0`, a
  declaration initialiser and `i = 0;` as its own statement all gave the early slot
  (func_002BE460, batch 287 Part C).
- *[regs] A key address `buf + buf->keys + chara * 0x140 + k * 0x20` whose product the
  original numbers after the sum `buf + keys`* (regwhatif: "number rX anywhere after rY", rX =
  the `sll 2; addu` of the product): the indexed load as its own statement, `int cb =
  ((GameState *)&D_004DEAB0)->pl[b->f14E].chara;`, and the product in the key expression; the
  load inside the expression or `base = ... * 0x140;` first give other numberings
  (func_0025F040, batch 287 Part D).
- *[regs] A trailing loop's object pointer and counter in swapped s-registers* (the original's
  pointer in s0, the counter in s1) -> declare `int i;` before `Chara *c;` (func_0025F040, batch
  287 Part D).
- *[regs] A u8 value mapped by a compare chain that the original copies first* (`andi v1, v0,
  0xFF`, then compares, subtracts and assigns the copy, `andi v0, v1, 0xFF` at the use) -> the
  chain as an inline with a `u8` parameter returning it (the parked file's `t25c_mk(u8 m)`);
  the chain written on the local itself subtracts from the unmasked value (func_0025F040, batch
  287 Part D, parked on one `daddiu` of the fallback constant).
- *[regs] A constant address `&T25C_CAM[0].eye` CSE'd into an s-register across a call where the
  original rematerialises `lui / addiu` of a mid-struct label (D_004C42F0) at each use* -> name
  the label: `extern QVec D_004C42F0;` and `&D_004C42F0` (splat's own symbol, links as it is)
  (func_0025F040, batch 287 Part D).
- *[regs] Two constant locals held in s7 / fp for the cases of a second switch while the first
  switch has them as immediates*: plain `int` locals assigned once before both switches - MWCC
  does this itself; the s-register order follows the declarations and the assignments (`int e2;
  int e1; ... e2 = 0x142; e1 = 0x161;` gave s7 = 0x142, fp = 0x161) (func_0025F040, batch 287
  Part D).
- *[regs] A comma condition costs a stack slot*: `if (e = TBL[ch], s->f45 = 1, e)` gave the
  original's v0 / v1 for a flag load and a store of 1 in the branch delay slot, but its value is
  a compiler temporary with a 16-byte stack home (frame 0xD0 against 0xC0); the same three
  statements as statements, or an inline returning `e`, keep the frame and swap the two
  registers (func_0025F040, batch 287 Part D; solved in study 306:
  the table is `const`, no comma; see the end of this file).
- *[calls] A block written three times in the original (vu0 normalize / scale, a lookup inline,
  calls) that an inline function turns into `jal vu0Normalize` / `jal mot_anm`*: write it as a
  block macro with its own copies at the top (`{ Mov *mv_ = &(o)->m; s16 hh = (h); ... }`) - the
  vu0 inlines and the lookup inline expand at depth one, and the copies give the original's
  `addiu s0, s5, 0x1E0` and `lh v0, 0xCE(sp); daddu s1, v0` at the block's entry (func_00154380,
  batch 289 Part B: 66% -> 86%).
- *[flow] A compare chain on one value in ascending source order (`addiu v1, 0x1A; bne v0, v1`,
  then 0x20, then 0x92) where ours tests the cases with `beq` in descending order*: an if /
  else-if chain, not a `switch` (three sparse cases of a switch become MWCC's descending `beq`
  chain) (func_00154380, batch 289 Part B).
- *[order] `ori v1, zero, 0xFD60; addu v1, v1, a0; lbu v1, 0xAB(v1)` where ours folds the member
  into `lui v1, 1; lbu v1, -0x1F5(v1)`*: the record address in a local pointer first
  (`Obj4F5940 *e = &D_004E5BE0.e[o->f178]; if (e->data[0xAB] > 0)`), not one expression (the
  unit's remap_id folds; remap_e keeps the add) (func_00154380, batch 289 Part B).
- *[code] A u8 local passed unmasked (`daddu a2, s2`) to a callee whose prototype says `int`
  (ours `andi a2, s2, 0xFF`) while the same local goes unmasked to u8 parameters too*: the callee's
  parameter is u8 - check that the matched callee still matches with `u8` (func_00153B50 did: its
  body masks at each use either way) (func_00154380, batch 289 Part B).
- *[regs] `lw v0, 0x110(s5); lhu v1, 0xC(s4)` (the table base in the lower register) for
  `o->f110->f08[p->f0C].f18`, ours the other way round*: the record through an inline,
  `mot_rec(o, p->f0C)->f18` with `inline Mot20 *mot_rec(Chara *o, u16 id) { return
  &o->f110->f08[id]; }` (func_00154380, batch 289 Part B).
- *[order] / [regs] A loop's index base `s * 3 + 0x89` set up after the hoisted constants in the
  original (the byte it reads keeps a later register, `lbu a2`), first in ours (the front end
  hoists it into the for-init block, `000001-codegen_entry`)*: the base written into an inline's
  own parameter, `inline Chara *side_ch(int s, int i) { s = s * 3 + 0x89; return &T[i + s]; }`
  (i first for `addu a2, v0, t0`) - no front-end hoist, no strength reduction, the back end hoists
  it in loop order; `(u32)i` in the index alone stops the reduction but keeps the front-end hoist
  (func_00154380, batch 289 Part B; the shift rule 7286-7292 in another shape).
- *[flow] `c.lt.s f0, f1; bc1t; addiu v0, 1` then `xori v1, v0, 1` for a flag "not in front"*:
  `k = !(0.0f < d);` - `!(d > 0.0f)` gives `c.le.s f1, f0; bc1f` (func_00154380, batch 289 Part B).
- *[referent] `lui; addiu %lo(D); ...; addu; lw v0, 0x8(v0)` (the member offset in the load) where
  ours folds it into `%lo(D + 8)` and `lw v0, 0x0(v0)`, for a member of a global record array
  indexed by a variable*: the record from an inline that returns its pointer,
  `elem_rec(s)->f08` with `static inline T151Elem *elem_rec(u8 s) { return &D_0059AB28[s]; }`;
  a pointer local (`T151Elem *e = &D[s];`) inside the `||` inline computes the address before
  the `||`'s first test instead (func_0015AEF0, batch 289 Part C).
- *[flow] `sltu v0, zero, s2; bnez v0; ...; lw; sltu v0, zero, v0; beqz v0` (an `||` as a value
  before the `&&`)*: an inline returning `fl != 0 || rec->f08 != 0` used as `if (due(fl, s) &&
  !o->b19C_7)`; the same `||` written in the `if` branches directly (func_0015AEF0, batch 289
  Part C).
- *[regs] `slti at, v0, K; bnez at` where ours has `slti v0, v0, K; bnez v0`*: the test is
  `x > K - 1` (`o->f17F > 1`, `(int)t > 0x1E`); `x >= K` gives the `v0` form - the original has
  both in one function (`o->f14E >= 2` matched as written) (func_0015AEF0, batch 289 Part C).
- *[flow] `c.le.s f0(0), f1; bc1t` for a clamp at zero where ours has `c.lt.s f1, f0`*:
  `x = (0.0f > x) ? 0.0f : x;` - `(x >= 0.0f) ? x : 0.0f` gives the other compare
  (func_0015AEF0, batch 289 Part C).
- *[regs] A bitfield of the Mov block read as `lb 0x27C(s4)` (through the Chara) where ours reads
  `lb 0x9C(s1)` (through `mv`)*: write it `o->m.b9C_2`; the stores of the same function use `mv`
  (func_0015AEF0, batch 289 Part C).
- *[regs] / [order] A product `K * (v - c)` of two float constants built with lui (v a register
  variable): the original builds c first (`lui c; mtc1; lui K; ori; mtc1`), ours K first; the
  constants then take each other's GPRs and the block schedules with an extra nop*: a cast on the
  variable, `K * ((f32)v - c)` - the cast node makes the subtree heavier than the constant, so
  MWCC evaluates it first. `(v - c) * K`, v assigned twice, an inline taking `v - c`, locals or a
  local array of the corners change nothing (func_0018B1B0, study 302 Part A, 92.8% -> 99.6%).
- *Correction to 4552-4558 "Hoisted float constants are numbered in evaluation order"*: before
  assuming which constant is numbered first, read `codegen_entry` (`regwhatif.py --keep`) - in
  func_0018B1B0 ours was already the "tie" order and the original's needed the heavier subtree
  (study 302 Part A).
- *[order] In a loop preheader the original has `daddu a0, zero, zero` (j = 0) and a hoisted
  `lwc1` before the `addiu` of a pointer set from a symbol (`map = (T *)D_X`), ours the addiu
  first*: set j before the pointer in code order, `for (j = 0, map = (T *)D_X; ...)` (also `j = 0;
  map = ...; for (; ...)`) - the post-allocation scheduler keeps the input order among
  equal-priority instructions; `for (map = ..., j = 0; ...)` does not (func_0018B1B0, study 302
  Part A, 99.6% -> MATCH).
- *[order] At a call the original has `mov.s f12, fX; jal; daddu aN, sY` (the int argument in the
  delay slot), ours `daddu aN; jal; mov.s f12` - the callee's float parameter comes after its
  ints*: the rule of 1185-1191 again - the float BEFORE the trailing ints in the callee's
  definition and every caller (the callee's code is the same). Matched callers are no evidence for
  the old order when their int argument is still in `v0` at the call (a direct call result): there
  the pre-allocation scheduler swaps the two copies by itself, so they match either way
  (func_001D0F10, study 302 Part B, 98.8% -> MATCH; callers func_00257650 / func_002F44C0 match
  with the new order too). func_002A7610 again (its caller func_0029ECB0: eleven spellings of the call moved nothing).
- *[order] An index chain (`sll; addu; sll; addu; sll` of k * 0x29) run alone, with the table base
  `lui` after it and `ori at, 0xB3F0` in the second slot, where ours pairs the base `la`, an SPR
  read and stack `lwc1` with the chain*: read the float locals first in code order (`f32 aa = ..,
  az = .., ax = ..;` before `T *am = &TBL[k]; ... *r = &am->buf[SPR]->f;`) - the pre-allocation
  scheduler then has nothing of the address part to pair with the chain (func_0021CC70, study 302
  Part C, 96.8% -> MATCH, both arrows of the macro MN_ARROW).
- *[code] `daddiu rX, zero, C` where ours has `addiu` for the constant arm of a two-arm if / else
  into one variable*: the original's select was not rebuilt into a conditional expression -
  `#pragma opt_rebuildconditionals off` around the function gives `daddiu` (a rebuilt `?:` arm is
  a temp: `addiu` + copy); a third arm, a switch or a preset also give `daddiu` but change the
  branches. Check the function's other selects first - the pragma changes all of them
  (func_0034CC10, study 302 Part C: the select exact, its stage-word selects 69.4%; matched since without it, 8042-8046).
  Method: `codegen_entry` (`regwhatif.py --keep`) tells the two apart - `addiu rT; dmove rV, rT`
  (rebuilt) against a constant written straight into the variable.
- *[code] `daddiu rX, zero, C` for the constant arm of one u8 select while other selects of the
  same function keep `addiu`*: `#pragma opt_rebuildconditionals off` around the function (push /
  pop) and the selects that must stay `addiu` written as a `?:` through an inline (`return c ? x :
  C;`) - a written conditional is a temp either way, so it keeps `addiu` under the pragma; the
  same select as an if / else inline turns `daddiu` too (func_0025F040, study 302 Part E, 99.7%
  -> 99.8%; still parked on its frame).
- *Method (the rebuild question)*: a function whose `codegen_entry` reads the same field twice
  in a select's test and arm and keeps a `zext` in each arm was compiled without the rebuild
  (func_0025D680, func_001589F0 match as written; their trigger is unknown); `daddiu` constant
  arms next to `addiu` ones in one function = the `addiu` ones were written as `?:`. Under the
  rebuild a u8 select's constant arm stays `addiu` with every other spelling tried (a masking
  redefinition, `(u8)C`, an enum, a static / const local, the arms swapped, an asm statement next
  to it) (study 302 Part E) - but one: the other arm through a u8 inline, 8042-8046.
- *[regs] A comma condition `if (e = X, s->f = 1, e)` gives the original's registers (X's address
  in v0, the 1 in v1, the load late) where three statements swap v0 / v1*: the value of the comma
  is the lvalue e, so e takes a stack round trip; the backend forwards the store and the load away
  but the frame keeps e's 16-byte home (0xD0 against 0xC0) (func_0025F040, study 302 Part E; the
  lead `u8 *ep = &X; s->f = 1; if (*ep)` gave 97.8%; solved in study 306: X is a `const` table).
- *Confirmation of 7655-7660*: `K * ((f32)v - c)` matched a second function, func_00181470 (the
  marker quad's Y corners, `1.1666666f * ((f32)sy - 6.0f)` / `1.1666666f * (6.0f + (f32)sy)`,
  89.6% -> MATCH; its "two nops fewer" `[code]` class came from the same constant order) - the
  cast sits on the variable inside the product with the constant; a header's "`(f32)` casts
  tried" that does not say where is no evidence against it (study 302 Part D).
- *Scope of 7655-7660 (no gain)*: the cast `K * ((f32)v - c)` fixes only the constant order -
  before trying it, look in `--diff` at the two `lui`s of the product: when ours already builds c
  before K as the original does, the cast changes nothing. Batch 291 Part B ran it on four parked
  files with the same 7/6 product (MiniMap func_00218550, tu_001AD1A0 func_001ADFD0, tu_002691D0
  func_00276CA0 / func_00277330): the same bad count each (MiniMap's `lui`s were already in the
  original's order); an int y (`K * (f32)(y + 4)`, the int add before the cvt) has its cast.
- *[regs] An inline's pointer local (`Mov *mv`) and the record it loads (`t = mv->f30->f14`) in
  swapped s-registers, regwhatif "number mv after t", no declaration order moves them*: a local
  that is copied (passed to an inline or call) is numbered above one that is not, so read one
  field of t through a small inline (`atk_f05(t)` = `(f32)(int)t->f05`, or `atk_fl(t, m)` = `t->f2C
  & m`); an inline that took the whole test moved the FPRs instead (func_0015EE50, batch 293 Part
  B, 98.8% -> MATCH).
- *[code] `addiu s2, s1, 0x1E0` in the delay slot of the test before a guarded call, ours a nop
  and the first load folded to `0x210(s1)`*: the guarded call belongs to the inline that owns the
  pointer (declare `mv` first, then `if (flag) f(o);`, then the load through mv) (func_0015EE50).
- *[code] `addiu a1, v0, 8` (the address of an output argument) computed before a wrap /
  ternary, ours folded into the store `swc1 f0, 8(v0)`*: a pointer local declared before the angle
  (`f32 *z = &v->z; f32 r = ..; r = PI_WRAP(r); vu0Micro20(r, &v->x, z);`); it also gives the add's
  FPRs. Declared after r it gives other registers (func_0015EE50).
- *[regs] Two f-registers both copied from f12 at the entry (`mov.s f20, f12; mov.s f21, f12`),
  ours the second from the first*: two locals initialised from the parameter, the parameter itself
  used for nothing else (`f32 dt = a; f32 d = a;`) (func_0015EE50).
- *[code] / [regs] `mul.s fd, const, y` with the constant first, and in `0.5f * (k * y)` the first
  product finished before 0.5f is loaded; ours swaps the operands*: a cast on the inner product,
  `(f32)(1.1666666f * q.y)`, also where the product is the whole right side; writing `y * k` gives
  the swapped form too (func_001B75D0, study 304 Part A).
- *[calls] vu0FTOI4Vector called instead of inlined*: one inline level too many (an inline around
  an inline that calls the vu0.h inlines): make the outer one a macro with block-local variables
  (func_001B75D0, 23.9% -> 96.0%, study 304 Part A).
- *[code] An int load in the delay slot of a u32 -> f32 conversion's `bltz`, its `cvt.s.w` after
  the conversion*: read the value into an int local before the statement with the conversion (`x =
  c->x; y = c->y + (int)((f32)(u32)c->h * k); pos.x = (f32)x;`) (func_001B75D0, 98.4% -> MATCH).
- *[code] `daddiu v0, zero, 0x80` for the default of a pad stick read, without the
  rebuildconditionals pragma*: a u8 inline that returns early (`if (!ok(n)) return 0x80; return
  ..;`), or its if / else into a u8 local, over the two-level pad test (mmp_on / mmp_ok), its
  result kept in an `int` local; the pragma on or off gives the same code (func_001769A0, study
  304 Part B; the lead for func_0034CC10 and PartsSugo6 func_00299650, not tested there).
- *[code] An extra `andi rX, 0xFF` at each use of a u8 inline's result*: the result is kept in a
  u8 local; make the local int (func_001769A0, 64.6% -> 93.5%).
- *[order] `andi v0, 0xFFFF` of a u16 inline's result right after the call's code (in the delay
  slot of the next inline's first branch), ours both masks at the end*: a u32 / int local for the
  result, not u16 (func_001769A0, 95.9% -> 99.3% with the own loop counter below).
- *[order] / [regs] A loop preheader with the hoisted constant 1 before the table address, ours
  after it*: declare the table pointer inside the loop body (`u8 *it = T->it[k]; int b = it[j];`) -
  MWCC hoists it itself, after j = 0. Set in the for-init 99.3%, before the loop 99.4%, no pointer
  98.1% (func_001769A0, study 304 Part B).
- *[regs] Two loops in one function, a loop's counter in the wrong register*: try both, one counter
  per loop and one shared counter. Own counters: func_001769A0, 97.7% -> 99.3%; shared (the counter
  is used again in a later loop): func_00178CC0, where a second counter gives 97.8% -> 93.6%.
- *[code] `addiu v0, zero, -0x3D; addu v0, a0, v0; sltiu`, ours `addiu v0, a0, -0x3D`*: the
  constant added as unsigned, `(u32)(x + -0x3Du) > 2`; `(u32)(x - 0x3D)` gives the folded form
  (func_00178CC0 has both, one per loop; study 304 Part C).
- *[code] / [flow] `c.le.s lim, z; bc1t`, ours `c.lt.s z, lim; bc1f`*: `if (!(lim <= z))`, not
  `z < lim` (func_00178CC0).
- *[regs] The two argument addresses of one call taken in the other order (`addiu a1` before the
  `jal`, `addiu a0` in its delay slot)*: the second argument in a block-local pointer set before
  the call; one block pointer for the shared base changes the code instead (func_00178CC0).
- *[regs] vu0ApplyMatrix with the matrix from a global pointer (original: the matrix in v1, the
  target in a0; ours a0 / v1)*: read the global into a block-local pointer first (func_00178CC0;
  ItemModel.c's func_002558C0 the same).
- *[flow] A test that only skips an else-if chain (`bne; ..; bne; nop; b END; nop`), ours one
  inverted branch to the end*: the arm is not empty: it stores the preset value again
  (`int hit = 0; f(..); if (x == 0xFF && y == 0xFF) { hit = 0; } else if ..`) - the store is
  dropped, its block stays (func_00159A80).
- *[order] `(int)(t - dt) != (int)t`: the original converts the difference first, ours converts t
  first, with either order of the operands*: two int locals, `int a = (int)(t - dt); int b =
  (int)t; if (a != b)` (func_00159A80).
- *[code] An s16 field passed as an argument is read with `lhu`, ours `lh`*: the static callee's
  parameter is u16, not s16 (its own code stays the same when it only stores it), and the field
  u16 (func_00159A80 -> func_00158460, MotionManager.h Eff.f94).
- *[regs] The two addresses of a VU0 distance block (original `addiu v1, o, 0x40` for the first,
  `addiu a1, e, 0x30` for the second, e in a0; ours a1 / v1, e's address chain in other registers
  too)*: both arguments in block-local pointers, the second one declared first (`void *b =
  &e->f30; void *a = &o->f40; VU0_DISTANCE2XZ(d, a, b);`); the first one declared first, or the
  vu0.h inline, gives no change (func_00159A80, 99.3% -> MATCH).
- *[regs] Pi times an s16 field over 180 (original: pi in f2, the converted field and the result
  in f1; ours swapped)*: the field in an `s16 n` local, then `3.1415927f * n / 180.0f`; an f32
  local or a degree-to-radian inline stays swapped (func_0015C640, 99.5% -> MATCH).
- *[code] `slti v1, v1, 0x3C; beqz v1` as a branch, ours `slti at`*: the test written with `>=`:
  an inline `return !(x >= 0x3C);`. `x < K`, inline or not, gives `slti at` (func_0015C640).
- *[flow] `b END; nop` after an arm of an f32 inline that only loads a constant, ours fills the
  slot with the first instruction of the join*: the inline's last returns as one nested ternary
  (`return a ? 20.0f : b ? k * v : v;`), not three returns (func_0015C640: walk_spd, four uses).
- *[order] `lw a0, 0x288(o); bnez a0; addiu v1, o, 0x1E0`: the block pointer formed in the delay
  slot of a test on one of its fields, the later reads through it (ours read through o)*: the
  tested field into a local first, `Chara *h = o->m.fA8; Mov *mv = &o->m; if (h == NULL)`
  (func_0015C640; the same as act_queued of func_0015C240).
- *[regs] The constant of `0.8f * e->f90` in the lower FPR, ours in the higher one*: an inline that
  takes both, `mul_k(e->f90, 0.8f)`. The same form with `v * (1.0f + k * n)`, n u32, loads v and k
  before a u8's unsigned conversion instead of after it (func_0015C640).
- *[regs] / [code] A fade or roll block of GS words at 40%, the original with more quad spill slots
  (`sq` of a value whose reload is folded away) and each float -> int conversion next to its first
  use, ours converting them all at the top*: no int locals for the offsets - write
  `(int)(12.0f * f * f)` out in every coordinate, both signs, and let the compiler share it
  (func_0026F750, 40.3% -> 79.8% in one run).
- *[flow] Two `blez n` guards in a row before a loop, the second with an invariant's first
  instruction in its delay slot*: the invariant is assigned inside the loop body (`for (..) { y =
  off + 0x9D; ..`), not before the loop (here it feeds a signed division, a `bgez` of its own; the
  sibling without one has a single guard) (func_0026F750).
- *[order] A block that starts with `t - 8`, its record pointer's address chain later*: the
  values the block computes first (`u`, `f`, `w`), then the pointer `s = &..[4 - j]` as the last
  statement before its stores (func_0026F750, 85.7% -> 98.3%).
- *[regs] One `or` of a UV word with its halves swapped, the other words of the block normal*: that
  one word with the high half first, `(u64)v << 16 | (u64)u` (func_0026F750, 99.9% -> MATCH; the
  same on a neighbour word breaks the block's order).

### Batch 295 Part B, a hit's damage (func_001D37B0; matched, see the end)

- *[code] / [flow] Two `slt` arms that sign-extend (`dsll32; dsra32`) again after a join while the subtraction
  uses the raw register, an s16 through an inline's pointer*: write the update as `v -= *dmg;` /
  `*dmg -= 1;`, not `v = v - *dmg;` (ours subtracts the extended copy; func_001D37B0, 91.3% -> 92.7%).
- *[code] A spilled `lbu` value as `sq` / `lq` where the original has `sw` / `lw`*: the local is u8, not
  int (func_001D37B0).
- *[code] A member loaded again although no store lies between (the flags word before `andi 4` in an
  index)*: that one read goes through another view of the record (`*(u32 *)(((Obj4F5940 *)e)->data +
  0xB8)`); the same member is shared (func_001D37B0).
- *[order] `b J; nop` at the end of an inline whose result is not used, ours fills the slot*: the dead
  result needs a place, `(void)hit(..)` or an unused local; a bare `hit(..);` fills it (func_001D37B0).
- *[regs] `mult v1, v1, a0` of a product with a loaded field, ours with the operands swapped in every
  spelling*: the product in an inline with both factors as int parameters (func_001D37B0).
- *[regs] A branchy 0 / 1 index under `opt_rebuildconditionals off`, right but coloured last where the original
  colours it first (its register v0, the neighbours shifted by one)*: the select was rebuilt in the original, so
  its value is a late backend temp, not an early IRO variable. Drop the pragma and make the local an enum: `Bool k
  = (x & 4) ? FALSE : TRUE;` keeps the branches (`codegen_entry`: `dmove r487` against `dmove r125`)
  (func_001D37B0, 96.6% -> 97.0%, all the rest the clamp below).
- *[code] A clamp whose MIN arms sign-extend again (`dsll32 v0, a0` / `dsll32 v0, v1`, then `dsll32 v1, v0`)
  without the rebuild pragma*: `l->f2 = min2(l->f0, m) > 0 ? min(l->f0, m, n) : 0`, with `int m = n` of the s16
  n, `s16 min2(int a, int b) { return a < b ? a : b; }` and `s16 min(int a, int b, s16 c) { if (a < b) return a;
  return (u32)c; }`: the early return keeps the arms' extensions, the (u32) of the s16 extends the raw register
  again, the int copy m gives the compare its own register (func_001D37B0, 97.0% -> MATCH).
- *[code] A run of sprites on shared rows at about 52%, `sll` / `addiu` / `lq` / `sq` missing*: the
  original keeps each row's GS y (`sy * 16 - 0xE00`) in a saved register, ours the screen y. Write
  the screen y out at every use (`T260_SY(y + 0x86)`), no `sy` local (func_00265BD0, 52.5% ->
  98.7%).
- *[order] A loop preheader whose hoisted `(y + K) * 640 / 480 ..` starts with the sum in a0 (the
  original v1) and lacks a `nop` before `mfhi`*: only the sum in a local, `ty = y + K;`, used in the
  loop and after it; used in the loop only 97.5%, the whole product in a local 99.4% (func_00265BD0,
  MATCH).
- *[regs] A loop counter and the block pointer beside it swapped (s1 / s2)*: the counter is declared
  before the pointer, `int i;` above `T260Strip *s;` (func_00265BD0, 98.7% -> 99.4%).
- *[code] Two `nop`s more, a constant byte store in front of a table load whose branch has a `nop`
  in the delay slot (the original has the store in the slot)*: declare the `.rodata` table `const`
  and write the store first, `s->f45 = 1; if (TBL[ch])`. With a const table the load may pass the
  byte store, and it is numbered after the 1. This closes the comma-condition entries of batch 287 /
  study 302: the comma was never in the source (func_0025F040, 98.3% -> MATCH).
- *[regs] Two callee-saved registers (or a1 / a2) swapped, `regwhatif.py` says "swap the numbers"
  and one of them is a local with a single definition*: declaration order cannot move it. Drop the
  local and write the expression, or an inline that returns it, at every use: the optimiser then
  makes the shared value itself and numbers it otherwise (func_0027EBA0: `t27_gb(j)` for `u8 *gb`,
  `D_005BE12A[0]` for `int n`).
- *[order] `D[0]++` of a global index beside a store to the array element it indexes, the index
  loaded again for the `++`*: a getter and a setter inline that both take the global as the
  argument, `k = get(j, D[0]); ... set(j, D[0], v); D[0]++;`. With `int n = D[0];` the counter's
  store lands before the element's address (func_0027EBA0).
- *[order] A size byte read through the block's byte offset (the alias rule "Rule 2") that then
  costs an extra `la`*: read it once into a local, before the other value the block needs, and pass
  the local to both calls; after that value a0 / a1 are swapped (func_0027EBA0).
- *An order miss that resists every spelling*: write down the original's order, find with a volatile
  probe which source order gives it in `before_scheduling`, then look for the plain form. Score the
  block alone (its mnemonics, registers dropped): the function's score did not show which form was
  nearest (func_0027EBA0, study 306 Part B).
- *[regs] A rotation of the s-registers whose first use is one shared index (`int j = CUR;`)*: a
  declared `j` is always numbered before the values made from it. Drop it, write the global
  expression at every use, and give every inline it goes to the same enum parameter type: each then
  computes the record address again (func_0027C110).
- *[regs] A value of a table lookup in v0 where the original has a0 / a1, the base and product temps
  shifted by one*: the value has 25 or 26 neighbours, one too many. Write the lookup's second arm as
  two assignments of the returned pointer, `c = T + i * n; c += K;`, not `T + i * n + K`: one value
  less (func_0027C110's t27_cellp).
- *[regs] Several stack vectors after the last declared array, each used by one arm*: they are the
  local of one inline that is expanded several times, not declared locals (func_0027C110's
  t27_look).
- *[regs] The operands of a `bne` / `beq` between a loaded word and a loaded byte swapped, no source
  order moves it*: read the byte through a small inline that returns int (func_0027C110's t27_f17 /
  t27_f18).
- *[regs] A compare's loaded operand used again in the guarded block, in another register*: assign
  it inside the condition, `if ((sq = ps->f260) == ...)` (func_0027C110).
- *`regwhatif.py` says "the interference graph differs" to the end*: the miss can still be plain
  numbering plus one value with one neighbour too many. Print the simplify loop pass by pass (which
  values are stuck at 25 or more neighbours, which are pushed): a value stuck in pass 1 is coloured
  among the first. The script is in `docs/notes/batch306.md`, Part C, "Method" (func_0027C110, 66.8%
  -> MATCH).
- *[regs] `sym + c * stride` computed again although `c * stride` is shared, or the reverse*: the
  product is shared only between accesses whose view has the same text. Write every access through
  one view macro (`GS->chr[c]`); a second view of the same record (`EX[c].s`) makes the shifts again
  (func_0019F230, 88.7% -> 94.6% with the next entry).
- *[order] A pointer made inside the first block of a function, after its stack tables are filled;
  ours makes it before the copy*: assign it after the array initialisers in that block, not in front
  of the block (func_0019F230: a statement parameter of the block's macro).
- *[offset] A byte table's `i + 12` added apart (`addiu v1, a1, 12; addu v1, v1, s7; lbu 0(v1)`),
  ours folds it into the load*: `((u8 (*)[1])row)[i + 12][0]`; a u32 cast of the index gives the
  same but for a register (func_0019F230).
- *[regs] A 64-bit limit `m < s ? m : s` with the registers swapped*: u64 locals, the limit assigned
  first, the sum second (func_0019F230's eight stats).
- *[order] `li v1, 3; lw v0, %lo(X)(v0); beq v0, v1` with a pointer's `addiu` in the delay slot,
  ours has the addiu early and the two registers swapped*: the word belongs to a big struct - read
  the member (`D_004DEAB0.f4310`), not the symbol that splat gave the address (`D_004E2DC0[0]`)
  (func_0019F230: 99.6% -> MATCH after about 1000 other spellings of the statement).
- *[regs] A late access takes a saved register's copy of a record address (`s2`), the original the
  address made again in a middle block (`v0`)*: the compiler keeps one temporary per written form of
  the address and a single late use takes the first one that is alive. Write the uses at the top
  through one view (`g->`, `D.chara[c].`) and those from the middle on through the other (`GS->chr[c]`)
  (func_0019F230; `tools/regwhatif.py --keep`, stage 000002, shows which `dmove` temporary it takes).
- *[code] `daddiu a0, zero, 1; or v1, a0, v1`, ours `ori v1, v1, 1`, in an inline called with 1*: the
  inline changes its own parameter: `n |= (u8)(*b & 0x80); *b = n;`, not `*b = n | ...`
  (func_0019F230).
- *[order] The loop preheader makes a hoisted division constant (`lui 0x6666 / ori 0x6667`, a `/ 5`
  or `/ 10`) before a float constant (`lui 0x4080 / mtc1`), ours the float first*: hoisted constants
  come in the order of the statements that use them. Swap the two statements in the loop body: the
  integer division first (`w = e / 5 * 48; f = (f32)(t - 8) / 4.0f;`) (func_0026EBA0: 99.6% -> MATCH).
- *[code] A record's address made again from the start (`lui D`, the shifts of the index) in a later
  block although its index is still in a register and ours reuses the first one; every other cast
  view of the record is shared too or folds the member's offset into the base*: index the same view
  with the index cast to an enum (or u32), `GS->off[(E)k]`. All accesses with the cast share one
  address, those without it another. Through an inline: an enum parameter
  (func_001A0B20: 36.8% -> 76% -> 85.2%, the instruction count exact).
- *[order] `andi t, 0xFF` (the index of a rate table) before `addiu lv - 1` in `(base + (lv - 1) *
  rate[t] - cur) / d`, ours the other way round and four registers rotated through the function*: the
  product in a float local of the inline first, `f32 up = (lv - 1) * rate; x = (up + base - cur) / d;`
  (func_001A0B20: 153 rows -> 6).
- *[regs] `mult t3, a1, t6` with the operands swapped, one of them a byte of a constant table;
  swapping them in the C changes nothing*: read the table's byte through a small inline that returns
  int or u8 (func_001A0B20).
- *[code] `sltu v0, zero, v0; beqz` after each bit of a flag chain (one `lbu`, `dsll32 / dsrl32` per
  bit); ours has no `sltu` with `!= 0`, an `andi 0xFF` through an inline that returns int or u8*:
  write each test as `(f.b4 ? 1 : 0) && (f.b5 ? 1 : 0) && ...` (func_0027DF30, three of them).
- *[regs] two s-registers swapped, the verdict puts a named local after the last inline value and before
  the first temporary*: a declared local is too low and an inline that returns the global directly
  too high. `static inline int cur(Blk *b) { int s = b->f; return s; }`, called with `&BLOCK`, lands
  between them; the same inline on the word's own label (`D[0]`, or `int *p`) does not
  (func_0027DF30: 97.9% -> MATCH).
- *[order] only the index shifts before a branch, the base and the `addu` after it; ours works out the
  whole record address before it (or after it with the member's offset folded into the base)*: the
  test in the branch goes through its own small inline on the flag byte's address, `if (!hum(&rec(j)
  ->flag)) return 0; return pad(GAME->pl[j].no);` with `u8 hum(Bits *f)`, both addresses written
  inside the outer inline, not passed to it (func_0027DF30: 95% -> 97.9%).
- *[code] A byte global loaded again after a pointer store (`lbu; bnez; ... sw 0x1D4(v1); lbu`), ours uses
  the first load; the unit declares it `extern u8 D[]`*: the reload model's sized array - `extern u8
  D[0x16];` (more than 8 bytes: still `lui`) for the whole unit; its 87 matched functions did not
  change (func_0027DF30).
- *[flow] a link loaded into the selected register, then `beqz s1, else; nop; b join; nop`; ours
  one `bnez s1, join`*: read the link twice,
  `if (o && o->f118 == 0x3C && o->m.fAC) p = o->m.fAC; else p = o;` (CSE leaves one load).
  `(p = o->m.fAC) != NULL` with an empty arm or `p = p;` in it gives the `bnez`; an inline with
  two returns also gives the branch (func_00173380, study 308).
- *[regs] two selected pointers p / q swapped (s0 / s1), each set by an if / else that reads its
  link twice*: declare p before q (q before p: 38 differences), or make the second select a
  ternary or an inline, then any order holds (func_00173380, study 308).
- *[regs] two values kept over the first calls of an inline swapped (the owner `lw s0`, the record
  `addiu s1`)*: the order of the inline's parameters - the owner before the record; or two block
  locals in that order before the call (func_00173380, study 308).
- *[code] an `andi rX, 0xFF` before a call that the original lacks while the callee's definition
  takes a u8*: the caller saw an `int` prototype; declare it so in the caller's unit
  (func_00173380: func_0016A1A0 / func_0016A420, 90.9% -> 91.6%).
- *[regs] a loop pointer and a later int swapped (c / r in s1 / s0), regwhatif says "number c
  after r" and no declaration order helps*: r is assigned in two separate blocks, so it is two
  webs, and only the first web keeps the declared number. Give the first block its own `int r;`
  and leave the function-level one to the other block (func_00174150, 86.2% -> 99.9%).
- *[calls] vu0ApplyMatrix and the clip test stay calls (`jal`) inside an inline that does a
  projection*: write the outer level as a `do { Vec t; ... } while (0)` macro, the clip test in it
  an inline (func_00174150, 51.8% -> 69.9%).
- *[flow] the clip ladder `c.lt.s; bc1t; c.le.s; bc1t` per axis*:
  `if (v->x < -v->w || !(v->x <= v->w)) return 1;` in an inline; the other order of the two tests
  (ModelSugo6.c's sg_clip_out) gives `c.le.s; bc1f` first (func_00174150, study 308).
- *[code] a flag byte read through a hoisted address (`lui / addiu s6` before the loop,
  `lb 0(s6)`), ours `lui; lb %lo` in the loop*: the symbol is a member of an array element the
  function uses, `(T *)((u8 *)&D_004C4130[1] + 0x230)`; the symbol of its own gives 75.6% / 90.2%
  (func_00174150, study 308).
- *[code] `sltiu at, v0, 3; bnez at` for one term of an `||` chain, ours `sltiu v0; bnez v0`*:
  `!((u32)(x + -0x3Du) > 2)`; as the first term of an `if (a && b)` the plain `< 3` gives `at`
  (func_00174150, study 308).
- *[order] a constant counter set between the `lui` and `addiu` of the loop pointer, one place too
  early*: the pointer before the counter in the for-init (func_00174150, 99.9% -> MATCH).
- *[regs] a float constant times a loaded value (`0.5f * p->y`): the constant in $f0 and the value
  in $f1, ours the other way round*, and the order of the operands in the C changes nothing: the
  product through an inline `f32 mul(f32 k, f32 v) { return k * v; }` (98.1% without; an inline
  that takes the object and holds the constant does not help; func_001718D0, study 308).
- *[regs] the values of three loops over the same table*: an inner loop's object pointer declared
  at function level, after the outer pointer and before the counters (c, o, i, n; 93.7% as a loop
  local; func_001718D0, study 308).
- *[code] a `nop` more after `bne kind` where the original has the next load in the delay slot*:
  the load belongs before the test, `a = c->m.fAC; if (o->f118 == 0x3C) { b = o->m.fAC; ...`
  (96.2% after it; func_001718D0, study 308).
- *[order] `addiu + 0x10` before the index is multiplied, ours after it*: the inline
  `T *fx(T *t, int i) { return t + i; }` of tu_00151020.c, also for a constant index (99.5% /
  99.9% without; func_001718D0, study 308).
- *[regs] `bne v1, a0` on two equal fields, ours with the operands swapped*: the second operand
  first into a local of its own type (`u8 a = o->f154; return t->f154 == a;`);
  `o->f154 == t->f154` leaves them swapped (99.3%; func_001718D0, study 308).
- *[code] `mtc1; mtc1; max.s; min.s` with no `nop` between, and the next block's load not mixed
  in*: one asm statement with both instructions between `VU0_NR` and `VU0_RE` of vu0.h (94.5% as
  the same statement without noreorder, 91.8% as two one-instruction inlines). `__volatile__`
  makes no difference; a `"+f"` in-out operand moves the store (98.1%; func_00299650, study 308).
- *[flow] `daddiu v0, zero, 0x80` as the stick default and the 0 / 1 built twice per pad test*:
  the two-level test of func_001769A0 (`ok` calls `on`, both return early, the reader returns u8);
  types.h's padn_ok gives 69.2% (func_00299650, study 308).
- *[code] the pad index computed again before each pad read*: the expression written at each use
  (a macro), not a local (81.7%; func_00299650, study 308).
- *[code] a block's address built again at the end (`lui a1; addiu a1`, then `addiu` offsets from
  it) while an earlier pointer to it is still in a saved register*: a new pointer local, in an
  inline or a block (`PsSub *c = &D_005C1290.s;`); the global's address as an inline argument
  gives one `lui` per member (97.8%; func_00299650, study 308).
- *[regs] a 0 / 1 flag in s1 below two ints in s2 / s3*: declare the ints before `int moved = 0;`
  (98.1% the other way round; func_00299650, study 308).
- *[calls] `jal` to one of our own small inlines (`t27_on`) in a large function*: the inlines are four
  deep; take the outermost one out and write its test in the function (`int j = CUR; if (!human(j))
  { trig = 0; } else { trig = oktrig(pl[j].f04); }`; as a ternary 99.8%; func_0027CBB0: 96.9% -> MATCH).
- *[flow] a float compare built as 0 / 1 (`c.lt.s; bc1t; nop; b; li v0, 1; daddu v0, zero`, then
  `beqz`)*: an int local set in if / else, `if (!(K < d)) { near = 1; } else { near = 0; }`; every
  ternary or inline form folds to `bc1; li; xori` (func_0027CBB0).
- *[code] an int constant in `x * 640 / 480` half folded (`addiu a0, zero, C; daddiu v1, zero, 4 * C;
  addu; sll 7`), ours folded (`lui; ori`) or unfolded (`sll; addu`)*: the constant in an `s16` local
  set just before the loop (`s16 ty; ... ty = 363;`); an int local at the same place folds the product
  (96.3%), set at the function's top it stays unfolded (79.0%), a `long` calls __divdi3 (func_00262770:
  96.3% -> MATCH).
- *A run of points on an arc where the angle counter goes up between the vertices (`addiu a3, s4, 1`)
  and each vertex has a stack vector of its own*: one macro per vertex (vu0Micro20 into two locals, the
  two texture floats, t260_xyz) with `n++;` between them, none after the last (func_00262770).
- *[code] An item byte tested through one address and read again in the branch through an address made
  from the start, then used in two products*: the test through the plain view, the read once into a `u8`
  local with the index cast to an enum, `u8 n = GS->chr[(E)c].bon[8] & ~0x80;`. The same read written
  twice, through an inline, swaps the operands of the first `mult` (func_0019E7D0: 95.7% -> 99.8% ->
  MATCH). Where the original makes the address again at several places, not all of them take the cast:
  the ones with it share one address (func_001A0580: the two tests only 88.9%, the product's byte too
  80.3%, none 70.8%).
- *[code] `daddiu rX, zero, C` for the constant arm of a u8 select (ours `addiu`) while the function's
  other selects stay as they are, without the pragma*: pass the other arm's byte by value through
  `static inline u8 byte(u8 v) { return v; }` inside the u8 inline with the default (func_0034CC10, study
  310 Part D: 99.5% -> MATCH). An inline that does the read itself (index, pointer or record as its
  parameter) gives 94.2%.
- *[regs] A clamp of an s16 where ours keeps the value in one register and the original also keeps its
  sign-extended copy, used in both MIN arms (`regwhatif.py`: "one value in ours but v0 at .. and v1 at
  ..")*: an inline `s16 clamp(s16 n, s16 max)` around `s16 lower(int a, int b)`, not the MIN / MAX macros
  (func_001D34B0, study 310 Part A: 95.1% -> MATCH; with int parameters on the clamp 93.7%). A sibling can
  want the other form: func_001D37B0 falls to 97.2% with it.
- *[regs] A pad test whose pad pointer and k * 0x68 are in each other's registers (`regwhatif.py`: the
  inline's pointer local numbered after the index temporary)*: no pointer local, read `((Pad68 *)(u8
  *)D_0043FA00)[k]` at each test; without the `(u8 *)` cast the address is not shared, 83% (func_0034CC10,
  study 310 Part B: 97.6% -> 99.5%).
- *[code] Under `opt_rebuildconditionals off` a constant loop bound has the right branches, but another select in the
  loop has a `nop` in its `b` and one padding `nop` before the join, its load after it*: drop the pragma and give the
  bound an inline with an enum-typed local set in if / else (ModelSugo6.c's sg_sq_count), written first in the test,
  `count() > i`. The pragma puts an alignment on every select of the function (func_00287030: 98.9% -> MATCH).
- *[code] Two table lookups with the same index, x and z of one cell: the original shares the cell's address (`addu t4`,
  then `daddu` / `addiu 0x460` in the arms), ours computes it twice*: both through the inline with the same index type;
  one with an int and one with a u32 parameter are never shared. Both forms can stand in one function (func_00287030:
  71% -> 81%).
- *[code] A global byte loaded again after stores to a named vector, whose address the original keeps in a register
  (`addiu a2, %lo`), ours stores through `%lo` and keeps the byte*: a pointer local, `QVec *p = &D_X; pos(p, sq);` - the
  address given straight to the inline is folded into each store (func_00287030: 93.1% -> MATCH).
- *[regs] `slt v1, v1, a0; beqz v1` for one `if (a < b)`, ours `slt at; beqz at`, with either operand order*: the test in
  an inline that returns u8 (`static inline u8 low(Life *l) { return l->cur < MIN(l->max / 4, 50); }`). The same inline
  with an int return has other code (2 instructions more). `sltu v0, zero, v1; beqz v0` for a pointer test is the same thing:
  `static inline u8 ride(E *e) { return e->fC != NULL; }` (func_00264A70: 94.2% -> 95.9% with the constants' order).
- *[code] The difference of two entries of one table, `exp[l + 1] - exp[l]`: the original makes the second entry's address
  first but loads the first entry first, ours loads in the order of the addresses (`LABELS:` / a load pair swapped)*: an
  inline that returns the entry's address, `static inline u32 *exp(u8 l) { return &T->exp[l]; }`, and
  `*exp(l + 1) - *exp(l)`. With the value returned, or plain indexings, 98.1% to 99.5% in about 30 spellings (func_00264A70: MATCH).
- *[regs] `bne v0, v1` with both operands loaded just before from one struct, ours `bne v1, v0`, and the loads change places
  when the operands do*: the operand that is loaded first into an int local, `int m = l->max; ... if (l->cur == m)`
  (func_00264A70).
- *[code] Three stores to one flag byte, bit A, bit B, bit A again, each with its own load, where ours drops the first store (two
  loads, two stores; `lbu` and `sb` missing)*: the first store through a byte offset past the end of a smaller struct, `((SgBits *)((u8
  *)&D_BLOCK + 0x505))->b4 = 1;`. The offset must lie outside the declared size: with the struct made long enough (a real member),
  or through a neighbouring label, the loads are kept but change their order. A volatile view does the same (func_00281FD0: 24 of
  47 differences; the other 23 are the entry's label).
- *[regs] A member's address held in an s register for a whole function (`addiu s5, s0, 0x2E48`, then `0(s5)`), other members of
  the record through s0*: a pointer local to that member, defined **after** the values the original computes before it; defined
  first, it pulls the record's address to the function's start (func_00281FD0: 91.5% -> 93.5%).
- *[code] A step byte's stores in the wrong place among other stores of a switch arm (`step++` against timer / flag stores), no
  `LABELS:` line*: one `//%%perm` sweep per arm, each arm on its own - the arms are independent and the best keys add up
  (func_00281FD0: 93.7% -> 99.9% in one combination).
- *[order] A packet's end x, `w + 0x10`, is added early, in the block of the store before it (`addiu v0, v0, 0x10` ahead of that
  store's `sd`), ours adds it after the y division*: `x = w + 0x10;` as a statement of its own, in the one local that holds
  the other bars' end x too. A second local used only for these (x2, two or three definitions) does not do it
  (func_00267350: 88.2% -> 98.2%).
- *[regs] An icon loop's x, its x * 16 and the icon pointer in each other's s registers, nothing else left*: the loop's x is a
  local of its own, not the one the code before the loop used (func_00267350: 98.2% -> MATCH; its twin func_00264A70 matches
  with one local for both).
- *[flow] / [regs] A value loaded once and tested twice, `sb` / `li` / `lbu` / `bne; nop`; ours puts the store of a flag byte
  before it into the `bne` delay slot, `regwhatif.py`: "the interference graph differs", the stored value and the loaded one
  both a2*: the load was moved above the store before the registers were given ("Rule 2" above). Load the value into a local
  through the stored-to block, `z = *(u8 *)(D_005BE140 + 0x313F);`, and give the local to both selections (`t27_cells(z, k)`,
  `t27_cellsu(z, k)`); the block's address inside each argument loads it twice (91.4%) (func_00280960, func_00280520:
  95.3% / 95.5% -> MATCH).
- *[regs] / [order] The board size read once, late (after the byte that gives the player's index), and tested twice, no store
  before it; ours loads it twice, or early*: the square goes into a local or an inline's parameter first, the size is written
  as the argument of each selection (`t27_cellpos(&v, sq)`: `t27_cellp(D_005C127A.size, sq)`, `t27_cellpu(...)`), not into a
  local: a local before the square 96.7%, after it 81.7% (func_00285670: 89.0% -> MATCH, func_00284FB0: 88.6% -> 98.8%). After
  a flag byte's store it is the other way round: the entry above.
- *[order] / [regs] `a % 4 == b % 4` with b loaded first but a's remainder made first*: `int b = p->f00;` as a statement, then
  `if (a % 4 == b % 4)`; both written in the test, or an inline that takes both, load a first or swap the registers
  (func_00284FB0: 98.8% -> MATCH).
- *[code] A constant x + width added at run time, `addiu v1, zero, 0x70; addiu v1, v1, 0xC8; sll 4`, ours has one folded
  constant*: `int x = 0xC8; int w = 0x70;`, the packet words written with x and w (func_002933F0: 88.1% -> 93.3%; s16 locals
  92.1%, u32 ones 99.8% against the matching version).
- *[referent] A constant x * 16 made with `daddiu`, `daddiu v1, zero, 0xC80; addiu v1, v1, 0x7000`*: `(int)((u32)x * 16) +
  0x7000` with an int x (`<< 4` too). `x * 16 + 0x7000` 99.5%, `(int)(x * 16)` and `x * 16u` 99.8%, an s64 product 96.3%
  (func_002933F0).
- *[order] An alpha made from a float product (`trunc.w.s`) is started before the position stores of the call that takes it*:
  the int result in a local defined before the stores, not the product in the call's arguments (func_002933F0: 93.3% ->
  99.8% with the entry above; a float local for the product 97.7%).
- *[order] Two s16 rectangles filled before a call (screen r, texels q) with their stores exchanged*: r before q (func_002933F0:
  94.0% the other way round). An else arm's 8-aligning `nop` that is missing next to it comes back by itself once the code
  before it has the right length: do not change the `if`.
- *[order] `lw a0; daddu a3, 0; sb; daddu t0, 0` before a `jal`, the zero argument loaded first in ours*: the callee's float
  parameters stand before its trailing ints (the func_0028CF00 rule); no spelling of the call or its stores moves it
  (func_0028D090 for func_0029B250: 99.2% -> MATCH; one int before the floats 99.6%).
- *[flow] `beqz v0` on the result of the call before a switch, while a case that falls through makes another call in between*:
  one local takes both results, `done = f(); switch (st) { case 0: done = g(j); case 1: if (done)`, g an `int` function
  that falls off its end (g = func_0029A5C0, a `void` one until then; func_0029B250).
- *[order] A template of four s16 copied as `lh 4; lh 0; lh 2; sh 4; lh 6`*: a struct of four s16 (`PsBox r = {...}`); an
  `s16 r[4] = {...}` loads 0, 2, 4, 6 (func_0029B250: 95.9% -> 99.2% with the entry below).
- *[regs] One of several look-alike loops has its counter and walking pointers in other s registers, or the counter and the
  pointer IV swapped; regwhatif: "the graph differs", one value in ours but two in the original*: a counter of its own for
  that loop, an `int i` in the case's block (func_0029B250: 95.9% -> 98.4%) or a second one, `j` (func_002952B0: 97.8% ->
  MATCH; three counters for its three loops 98.3%, the first two loops sharing one 96.1%).
- *[calls] A double product in a u8 colour: `jal dpmul; jal dptoul` (dpmul was func_001251C0) on the constants 0x40600000 /
  0x3FF00000 / 0x3FE00000 shifted up by 32*: `col = 128.0 * (i == k ? 1.0 : 0.5);` (func_0029B250).
- *[code] A record byte whose address is hoisted into an s register, ours `addiu s0, s2, 0x2F0A; lbu 0(s0)`, the original `lbu
  0x2F0A(s2)`*: `D_005BE140[0x2F0A + i * 6]`, not a member of a struct laid over `D_005BE140 + i * 6` (func_002952B0:
  93.9% -> 97.8%).
- *[order] `addu a3; sll 4; addiu a3, 0xE`: the offset of a small sprite, x + (cx - 3), added once for both corners*: cx - 3 and
  cy - 3 in block locals; as macro arguments, or the whole sum in a local, 88.7% (func_002952B0: -> 93.9%).
- *[flow] A two-way count as a loop test with its branches kept, `bne; nop; b; addiu 0x50; nop; addiu 0x39; nop; slt at; bnez
  at`*: an inline with an enum local set in both arms, on the left of the test, `ps_mapcount() > i` (func_002952B0;
  ModelSugo6.c's sg_sq_count).
- *[order] A drifting corner, `v.x -= a; v.y -= b;` between two uses of the vector, y stored first in the original*: x first in
  the source, the scheduler turns them (func_00293B70; y first 99.4%). The `lq; sq` of a stack vector, + 1792.0 / + 1936.0,
  65534.0 - z, `vftoi4`, z >> 4 is an inline that stands in four units: mn_scr (MiniMap.c), t260_scr, t1b5_scr, ps_scr.
- *[code] A member past the end of a struct view, read through a cast macro on each access, `addiu s0, s1, 0x50D; lbu 0(s0)`, the
  original `lbu 0x50D(s1)`*: one local of a struct type that has the member (`PsSubV *s = (PsSubV *)&D_005C1290.s;`)
  (func_0029C7A0: 83.7% -> 91.4%, with a piece pointer in a local).
- *[code] A lerp of two constants whose int results are arguments, `mula.s a, (1 - t); madd.s b, t`*: `int x = b * t + a * (1.0f -
  t);` in a local. The other term order swaps the products and adds two instructions (90.8%), the same order inside the
  call's arguments 94.0%, a float-returning inline 94.7 to 94.9% (func_0029C7A0).
- *[regs] / [order] A loop's record address `base + i * 0x30` with the whole member offset in the load (0x2E72), ours adds the
  array's 0x2E50 first or rotates three registers*: `SgGame *q = (SgGame *)(D_005BE140 + i * sizeof(SgPl)); q->pl[0].f22`,
  and the pointer it loads in a local of its own. No pointer 98.4%, `&SG_GAME->pl[i]` 98.8%, without the second local
  97.9% (func_0029C7A0: -> MATCH).
- *[code] A u8 local copied into another at once, `andi v1, s1, 0xFF; sq v1, 0xA0(sp)`, and taken back with `lq` after calls,
  ours has no copy and a frame 0x10 smaller*: the source local stays u8, the copy is a **u32** (`u32 l = lv;`). As u8 or int
  the copy is propagated, as an enum it is worse (func_001A0580: 91.1% -> 94.4%).
- *[regs] `MAX((u64)a, (u64)b) - b` with the two 64-bit conversions in the other order (b's `dsll32` first) or the pair v0 / v1
  swapped*: the MAX in an inline, `static inline u32 less(u64 a, u64 b) { return MAX(a, b) - b; }`, or a and b in two u64
  locals, a first; also `(b) < (a) ? (a) : (b)`. One of the two in a local changes nothing (func_001A0580, both places).
- *[regs] A u64 sum of two u32 values with the operands of `daddu` swapped, `(u64)*p + (u32)n` in either order*: two
  statements, `s = *p; s += (u32)n;`, or both terms in u64 locals (func_001A0580).
- *[code] / [regs] A clamp's `max.s` and `min.s` in two registers where the original uses one, or its zero bound in f1 for f0*
  (ours from two one-instruction asm statements): the one-statement clamp of "with no `nop` between, and the next"
  above. MWCC accepts an asm that names %0 twice (`max.s %0, %1, %2; min.s %0, %0, %3`); the bound as a literal operand or as an
  argument gives the same code (func_00223EB0: 90.4% -> MATCH, func_001E73A0: 96.6% -> MATCH).
- *[code] A negated pointer test, ours `bnez p`, the original `sltu v, zero, p; bnez v`*: an enum local holds the test,
  `Bool held = p != NULL; if (!held)`. The select `p ? TRUE : FALSE` misses (func_00188660, func_00188A20).
- *[regs] A branchy 0 / 1 index as an enum local, the if / else form gives other code than the `?:` form*: try both,
  without the pragma (func_00188660: `?:` MATCH, if / else 22 bad). What a parked file lists as "no change" under
  `opt_rebuildconditionals off` has to be tried again once the pragma goes.
- *[regs] A halfword compared all through a function has its register swapped with a loop counter, declaration orders do not
  help*: read it into an `int` local (not u16), then sweep the declaration orders again (func_00188A20: 85.2% -> MATCH).
- *[code] A selection sort's swap loads a[i] again after the inner loop, ours keeps the value from the loop top*:
  `t = *(volatile int *)&a[i];` in the swap, the cast on the element's address; `((volatile int *)a)[i]` keeps a second copy
  of the array address (func_0033DA40: 88.5% -> 96.0%).
- *[regs] `regwhatif.py`: "rN is one value in ours but X at one place and Y at another in the original", the local also
  serves an earlier loop*: a local of its own for the later loop, before any order sweep (func_0033DA40: 96.0% -> MATCH).
- *[regs] One block that computes a value for a later use has its registers swapped, "the interference graph differs", one
  value "v1 at one place / t3 at another"*: follow the value's later uses in the original back to their definition; they may
  read an older value still in the register, so the C has a wrong expression, not a colouring miss (func_002EE2A0: two
  slices start at y + 8, not y - 4 + h; 91.7% -> MATCH).
- *[code] A pointer copied at the top, `lw a1; daddu a0, a1`, and both registers used; ours one register with a move per call,
  or the member loaded each time*: two locals, `T *c = e->p; T *o = c;`, each used where the original uses its register
  (func_0031F300: 65.1 / 77.7% -> 97.1%).
- *[code] `addiu a3, v0, 0x38` in a branch's delay slot, ours a `nop` and the offset in the later load*: the member's address in
  a local set before the `if` (func_0031F300: 97.1% -> MATCH).
- *[code] The start of an inner loop's pointer, `addiu s0, s5, 0x450`, stays in the outer loop in the original, ours computes
  it once before that loop and spills it*: assign the pointer in two steps, `f = (T *)c; f = MM_FX(f);`. A copy of c, an
  inline, an integer cast, `&x[0]` or a block-local pointer do not help (func_00172DD0).
- *[code] A `nop` before the join of `if (o->f118 == 0x3C) o = o->link;` that the original lacks*: an if / else into a new
  variable, `if (...) q = o->link; else q = o;` - q gets o's register and the else arm vanishes. In this function the join of
  an if / else is not aligned, that of a plain `if` is (func_00172DD0).
- *[regs] Two passes over the same data, the later one's counters in s0 / s1 and a value set early in it in s5*: the counters and
  the loop pointers at function level, shared by both passes (a later web is numbered late), the early value a local of each
  pass; which counter each inner loop uses matters too (func_00172DD0: k then j 99.7%, k for both 87.5%).
- *[regs] / [order] A loop's preheader loads a flag word late (`lui; lw; andi` after the constants), ours first, most registers of
  the loop shifted*: the flag as a member of its block, `D_004DEAB0.f44C0 & 2`, not `D_004E2F70[0] & 2`. The word is hoisted
  in both, only its place differs (func_00174ED0: 87.0% with the array form).
- *[code] A member loaded a second time, `lwc1 f3, 0x118(c)` where ours has `mtc1` of the value a test loaded*: read it through
  another struct type, `((MmOrd *)c)->f118`, so that the two loads are not merged; the same for a second `lw` before a
  compare (func_00174ED0: 96.6% without it).
- *[order] An int loaded before a u8-to-float conversion's branch and converted after its join (`bltz` with the `lw` in the delay
  slot, `mtc1; cvt.s.w` later)*: the int in a local that has more than one assignment, `kind = o->f118; r = d + far * o->f1BA;
  return r + kind;`; a local set only once is put back into the expression (func_00174ED0: 92.3% without it).
- *[code] A clamp written back to its member, `c->x = d > c->x ? c->x : d`, keeps `&c->x` in a register in ours*: the member as an
  element of an array member, `*(f32 *)c->pad150`; a cast of the whole object does not do it (func_00174ED0).
- *[regs] The pointers of one of several loops swapped with its counter*: the pointers declared in that loop's block, the counter
  left at function level (func_00174ED0: 99.0% without it, 97 - 98% with the counter local too).
- *[order] A global counter zeroed before a loop that keeps it in a register, the `= 0` one place too early*: the assignment
  inside the for-init, after the pointers and before `i = 0` (func_00174ED0).
- *[regs] A search loop that sets its pointer after the loop's guard, ours before it*: index the array, `for (j = 0; ...)
  if (list[j].f4 == ...)`, no pointer in the for-init (func_00174ED0).
- *[order] / [regs] A rounded value stored to a rect that the same expression also reads (`lh x; ...; sh`, a constant's `lui` in
  v1, ours in a3)*: store the raw value first and read it back, `r[0] = x; r[1] = y; r[0] = r[0] * s + 256.0f * (1.0f - s);
  r[2] = -1; ...`. The place counts: after `r[1]`, before `r[2]` (after `r[3]` 97.5%) (func_0029E680).
- *[flow] `xori v1, a0, 1; sltiu v1, v1, 1; beqz v1` for `f == 1 ? 3 : 2`, ours a `bne`*: the test in an inline that returns
  u8, `return f == 1;`; with an int return it still folds (func_0029E680).
- *[flow] A range test or clamp whose `bc1t` skips the arm (`c.le.s 0, t; bc1t`, `c.lt.s 1, t; bc1t`), ours the operands turned
  round and `bc1f`*: the constant on the left, `if (0.0f > t)`, `if (1.0f >= t)`; `!(t >= 0.0f)`, `!(t > 1.0f)` and `t <= 1.0f`
  give the other form (func_0029E680). The clamp `if (1.0f > s) { s = 1.0f; }` the same way, not an fmax inline (func_002A11B0).
- *[regs] Two float locals computed one after the other hold each other's register (f1 / f2)*: declare them in the other order and
  assign them in the original's order, `f32 v; f32 s; ... s = ..; v = ..;`; it also gave back a missing `nop` (func_0029F470).
- *[code] One `nop` too many around the `mul.s; adda.s; madd.s` of `a + b * w * w` with `w = v - 1.0f`*: write `(v - 1.0f)` twice
  in the expression, not `v -= 1.0f` before it (func_0029F470).
- *[order] A rect with a constant x and a computed y, the stores scheduled in another order*: `r[1] = y;` before `r[0] = 0x100;`,
  then the two -1 (func_0029F470: 96.9%, `r[0]` first 95.4%). func_0029ECB0 has `r[0]` first: try both.
- *[code] A grey level written to four colour bytes with one conversion a byte*: one float local, `c[0] = v; ... c[3] = v;`.
  `64.0f - 64.0f * s * s` gives `adda.s; msub.s`; `64.0f + -64.0f * s * s` gives `madd.s` and three instructions more
  (func_0029ECB0).
- *[order] / [regs] A block of GS words with the alpha's conversion in the middle (the UV stores first, the four colour stores
  last, `trunc.w.s ... mfc1` among the UV words; ours one `nop` short)*: the alpha in an int local before the UV words, the
  colour word in a u64 local after them, then its stores (func_002A11B0: 96.0% with the conversion in the colour expression,
  93.3% with the colour before the UV words).
- *[code] `mtc1; nop` where the original loads an int local whose address was taken a second time with `lwc1`*: `w *= 2.0f;
  h *= 2.0f;`, not `w = (int)((f32)w * 2.0f)` (func_002A11B0).
- *[order] / [regs] A loop preheader that has the loop's hoisted constants first and then a `mul.s` of one of them, the quotient
  it reads still in f0*: a value used all through the loop is set in the for-init after the counter,
  `for (i = 0, size = 16.0f * t; ...)`; before `i = 0` 98.6%, as the first statement of the loop body 98.7%
  (func_002696A0).
- *[code] Four constant stores to the elements of an array member at the top of a loop, each address from its own `ori at; addu`,
  ours with the addresses copied through registers*: the block pointer in a local (`bb = h->buf[i];`), then an inner
  `for (j = 0; j < 4; j++) { q = &bb->part[k].f280[j]; q->rgbaq = ...; }` that MWCC unrolls; the four stores written out by
  hand gave 83 - 94% (func_002696A0).
- *[regs] from the first instruction on, a record pointer live through the whole function in t2 / t3 where the original has v1,
  and a derived value used in two parts*: the **value** assigned again before the second part, `c = id | 0x80000000; p[3] = tex(c);
  ...; c = id | 0x80000000; if (c & ...)`; the repeat folds away and costs no instruction (func_001B04F0: 66.4% -> 97.2%; then its
  sibling func_001AF990, 83.2% -> MATCH). The pointer assigned again leaves an extra `lui; addiu`.
- *[order] / [regs] `u = cell[i][0]; v = cell[i][1]` with the sum in a1 against v0, the `addu` operands swapped*: a local
  `u16 *g = (u16 *)((u8 *)fn->cell + i * 4);`, then `u = g[0]; v = g[1];`; `g = fn->cell[i]` does not do it (func_001B04F0).
- *[order] A screen word from `vftoi4`, `lw z; sra; sw` against `lw y; lw z; lw x`*: the conversion, `z >>= 4` and the XYZ word in
  one inline that returns the u64 (`cp_xyz` in cmnparts.c), its result vector a local of the inline; five spellings written in the
  function did not move it (func_001B04F0).
- *[order] Two callers of one static callee disagree on the place of the callee's float parameters*: the callee's own code is the
  same for every order, so compile all callers against each prototype in one round; a parked caller whose header blames an asm
  callee is worth one run as soon as that callee is static C (func_001AF990: static with the scales after col gives func_001AFF60,
  97.5% -> MATCH; with the scales between alpha and f both it and func_001B0150 match, batch 311).
- *[regs] A decoder loop whose counter and jump table address sit one register too low, its switch value one too high*: a second
  name for the switch value in a later block, `type = (w >> 8) & 0x1F;` at the start of the block, `ty = type; switch (ty)` at its
  end; `type` then stays a declared local with one neighbour more and is coloured before the counter (func_00166280: 32 of the last
  42 differences; `(int)type`, an `&=` in two steps and the declaration orders did nothing).
- *[regs] A record loaded before an `if` and the pointer an inline chooses inside it, swapped (a2 / a3)*: a second name for the
  record after the inline's result, `Act *a = m->f30; if (...) { b = bones(...); Act *c = a; ... c->f1C ... }`; the copy before
  the inline or a cast of `a` changes nothing (func_00166280).
- *[order] A helper inline's result as a call argument beside a reload of the pointer just tested, all temporaries one register
  up*: the result in its own local first, `x = t165_anm(o, m->f70); f(p, x, ...)` (func_00166280).
- *[order] `lbu` of a member, then the `lw %gp_rel` of a frame counter, before the sign fix of `% 2`; ours loads the counter after
  it*: the counter in a local first, `n = D_0039C4C8; if (o->f14E % 2 == (n & 1) ...)` (func_00166280).
- *Reading `regwhatif.py --passes`*: a value with 24 neighbours is one short of being coloured among the first. The tool prints only
  the stuck values; the counts of the others are in `m._deg0` and the first pass's pushed list in `print_passes` (func_00166280).
- *[regs] A loop's end test as `slt at, i, n; ...; bnez at`, ours in a colour register (`slt v1`), the temporaries of the `/ 10`
  steps around it shifted*: the test the other way round, `for (i = 0; n > i; i++)` (func_0026B840; the sibling func_0026EBA0 has
  `slt v1` and `j < n`).
- *[flow] / [regs] A sprite corner whose `trunc.w.s; mfc1` stands before the signed division of its y (`* 640 / 480 * 448 / 512`),
  ours after it, once per corner*: the float coordinates in float locals and the ints in int locals set in each arm after the UV
  stores, `x = fx; y = fy;`, then the corners; `(int)v.x` in the corners reloads the vector, `(int)fx` converts after the division
  (func_0026B840: 78.8% -> 95.6%, also every s register).
- *[regs] Two hoisted loop values with their spill slots swapped, nothing else*: the value the original numbers first gets its own
  statement early in the arm, and its later use redefines it in place, `f = (1.0f - p) * (1.0f - p); ... f = fmax(0.0f, f);`.
  Written at the use, or with the first statement or the redefinition alone moved, the slots stay swapped (func_0026B840).
- *[order] A preheader that sets the offset constants of two pointers (`ori t8, zero, 0xAF90`) after the first float constants, or
  the float constants of an arm in another order*: assign the arm's pointer directly before its first store through it, after the
  sizes and the position, or between the position and the sizes: its place decides where its constants fall (func_0026B840:
  60.7% -> 79.9% with the max.s inline, then the last 11 of 15 differences).
- *[order] A loop's preheader two instructions short, its hoisted `trunc.w.s` / `mfc1` chain of a sprite's y (with the `/ 512`
  constants' `sll 7; srl 31`) before the last arm's fade values, ours the other way round, two float constants (f21 / f22) swapped
  with it*: `x = fx; y = fy;` at the top of the arm, before the pointer and the fade `p`, not after the UV stores as in the sibling
  func_0026B840. `tools/order_sweep.py` found it (func_0026D1D0: 97.2% -> MATCH; 160 respellings of the expressions gave nothing).
- *[code] A `lb / sb / bgtz` loop of a few turns from a `%gp_rel` label into a stack array, ours `lwc1 / lh / lbu` copies*:
  a local array with its initialiser, `u8 tab[7] = {...};` (its bytes come from the C object: a `.sdata` range in
  `config/units.csv`); a struct copy from an extern gives the word copies (func_002A1970).
- *[flow] `xori; sltiu; beqz` in one table choice and a plain `bne` in another of the same function*: the first is a u8
  inline in a ternary of addresses, `(is1() ? &A[n] : &B[n])->x`, the second a macro that compares the member itself
  (`f170 == 1`) (func_002A1970).
- *[regs] Two loop variables in each other's s register (s3 / s4)*: their declarations swapped (`int i; int j;`)
  (func_002A1970).
- *[referent] Only stack offsets differ, a macro with matrix copies used several times (84.7%)*: scalars may stay locals of the
  macro's block, but the matrix copies lie below all the other locals, so the vectors and matrices are the function's locals,
  one numbered set per use (`q##N`, `m##N`), the copies `mc1..mc5` declared last. In an inline `vu0CopyMatrix` /
  `vu0ApplyMatrix` stay calls (32.4%) (func_002A1970).
- *[regs] A sprite loop's inner loop with every register shifted, its preheader hoists `j * 2` (the s16 tables) before `j * 0xA0`
  (the sprites)*: the sprite pointer is set after the lerps and before the alpha, `x = ..; y = ..; q = &b->spr[j][m]; c = ..;`:
  72.4% with it before the lerps, 49.7% after `c` (func_001FF360).
- *[code] `trunc.w.s` of a float constant and its whole `* 640 / 480 * 448 / 512` chain at run time, ours folded*: the constant in
  a local, `h = 67.0f;`, then `(int)h`; `(int)67.0f` is folded (42 instructions fewer) (func_001FF360).
- *[order] A loop preheader with the same hoisted constants in another order*: move the statements of the loop body that use them
  (`w` / `h` before the `rgbaq` store), not the declarations (func_001FF360).
- *[order] The constants of two straight-line float values (`a = (int)(..)`, `ang = ..`) in another order*: swap the two
  assignments (func_001FF360).
- *[regs] A decoder loop where `regwhatif.py` wants the switch value numbered first and `ty = type; switch (ty)` changes
  nothing*: give the second name **another type**, `u32 type; T147Ty ty;` (an enum): a copy of the same type is folded, and so is
  a cast in the switch. `int ty` is enough in func_002EC600, not in func_0014DBB0 or func_00147B90; the enum matched in all
  three; u8 / s8 / u16 / 64-bit names add instructions. `type` is set at the start of the block; the key's order there: idx,
  n, cnt, q.
- *[regs] `sltu t3, hi, idx; bnez t3` for an upper bound, ours `sltu at`*: `!(hi < idx)` or `hi >= idx` (`idx <= hi` gives
  `at`). The score fell (81.2% -> 48.2%) until the switch value was fixed as well: the temporary is one more neighbour, so the
  two residuals only close together (func_0014DBB0).
- *A form gives the right instructions but a lower score*: run `regwhatif.py` on **that** version before dropping it: it went from
  "no single move or swap" to one move (func_0014DBB0).
- *[code] / [regs] A loop whose constants (`1.0f`, `lui; ori` masks) the original hoists and ours rebuilds in the body, next to
  `addiu v1, a1, K; addiu v0, s2, K; lq a2, 0(v0); sq a2, 0(v1)`*: `vu0CopyVector(&d, &s)`, not a struct assignment - the
  one-vector case of the `vu0CopyMatrix` idiom (func_00177CB0: with the struct assignment put back 71.8%).
- *[code] `lb 0x198(s2)` for a bitfield, ours `addiu s0, s1, 0x198; lb 0(s0)`*: the struct's own bitfield (`c->b198_4`), not a cast
  view of the byte; test this again after the hoisting is right (func_00177CB0).
- *[flow] `xori; sltiu; bnez J; nop; xori; sltiu; J: bnez` with no pad nop before J (a rebuilt `||` value), ours the same code with J
  8-aligned*: `int k = (u8)KIND(c); int r = k == X; return r || k == Y;` instead of `if (!r) r = k == Y;`. The type of k decides:
  `u8 k` branches on each compare, `u32 k` with `u32 r` or an enum r adds a `sltu v0, zero, v0` (func_00177CB0).
- *[code] / [regs] Two addresses of one record live side by side, `lw 0x435C(v1)` + `addiu t0, v1, 0x435C` and `addiu v0, v1, 0x4340`
  with `0x28(v0)`*: two spellings in the C, the member at `v1` through the global view (`GS->pl[i].flags`), the member at `v0`
  through a pointer local (`q = &GS->pl[i]; q->cnt[k]`); everything through one of the two gives one address (func_001A0380).
- *[code] A second `lui; addiu %lo(SYM + K)` for a byte of a global, the original adds K in the load (`lbu 0xEB(a1)`)*: the byte
  through the same cast view as the other accesses, not through the symbol's own type (func_001A0380).
- *[regs] `bne v0(loaded byte), v1(value of a two-arm inline)`, ours swapped, and the byte's load moves above the arms when the
  C operands are swapped*: the inline's result in an **enum** local, the byte on the left of the test: `T309Kind c =
  t309_cell(o); if (D_0039C798[k] == c)`; every integer type and a cast in the test fail (func_00309C20).
- *[regs] The two `lui`s of a pair of byte stores in each other's register, the instruction order right*: store through the
  members of the enclosing block (`D_004E18F0.pad[3]`), not through the bytes' own symbols, the value the original loads first in
  a local; look for another unit that writes the same bytes (func_001EB700).
- *[order] A constant store that the original keeps above `k = 0` (`sw; blez; daddu k`), ours below it, in a block that starts with
  a load from a `.rodata` table*: declare the table `extern const` (and the local pointers to it): the store then does not wait for
  the load. A const cast at the access does not do it (func_00288190, D_0038C9F0).
- *[order] Is a store waiting for a load?* Probe: `__restrict` on the pointer the store goes through. If the block becomes right,
  look for what makes the two independent (a const table); restrict itself broke the loops (func_00288190).
- *[order] `sll; addu (v * 3); lui %hi(BLOCK)` of a member load `o = GAME->sq[v].owner;`, ours the `lui; addiu` first*: the flag's
  preset before the load, `ok = 0; o = GAME->sq[v].owner;` (five address forms and the pragma sweep had changed nothing;
  func_0033C5A0, func_0033C8C0). In general: a load's address out of order -> move the constant assignment beside it.
- *[flow] / [regs] A loop over a count whose shape only `#pragma opt_rotateloops off` brought near (87%), plain C at 50-59% with the
  long-lived values and the loop's own in each other's s / t registers, and `slt at, i, n; bnez at` at the end*: no pragma, and the
  test as `n > j`: MATCH at once (`j < n` 58.6%; under the pragma `n > j` is worse, 86.9%; func_00276CA0, func_00277330). A pragma
  that helps can hide the right form: try a new form without it too. The clear loop is `for (j = 0; j < 5; j++)` with the element's
  pointer set in the body, which MWCC unrolls without the pragma only.
- *[order] The tail of a digit loop: the `/ 10` of the count (`srl; lui 0x6666; mult`) mixed with the last stores in another order
  than ours, everything else equal*: the division in the loop head behind the counter, `for (i = 0; n > i; i++, a /= 10)`; as the last
  statement of the body, or before `i++`, it does not match (func_00270C00, two loops, 99.5% -> MATCH; loops with a call at their end
  match both ways).
- *[order] A vector filled member by member, then a call that takes `&b->part[k].x[4 - i]`: our address sums come after the member
  stores, the original mixes them (`li 4` first)*: the pointer assignment before the member assignments (func_00270C00).
- *[regs] `vu0Micro70(m, (void *)0x70000000, K * (1.0f - p))`: the matrix address one register off, the `lui 0x7000` before the
  `sub.s`*: the angle in a local set by its own statement before the call (func_00270C00).
- *[order] Two scales from one parameter, `1 + 3 * p * p` and `1 + p`: the constants' `lui` in swapped order*: the statement whose
  value needs more goes first, with the two products that use it (`z2 = ...; w2 = ...; h2 = ...; z = ...; w = ...; h = ...;`;
  func_00270C00). The same for `p * 2.0f` and `1.0f + p * p`: the second first, then `p = p * 2.0f;`.
- *[flow] `c.le.s 1.0, t; bc1t A; b J; A: mov.s t, 1.0` (a MIN with 1.0 whose `t` arm falls through), ours `c.lt.s t, 1.0; bc1f`
  (`MIN(t, 1.0f)`) or `c.le.s; bc1f`*: the ternary with the constant on the left, `1.0f > t ? t : 1.0f`; `!(1.0f <= t) ? t : 1.0f`
  materialises the bool (5 instructions more) (func_001B3A90).
- *[regs] Every use of the object pointer in s1 for s2, the owner / group values saved over a restart block in each other's
  registers*: the order of the block's locals - the two plain loads first, the record pointer (from an inline) last, `o = e->f88;
  g = e->f96; n = blt_rec(r->f43);`: 118 bad -> MATCH. Where they are declared (block or function) changes nothing (func_001B3A90).
- *[regs] `sll; addu; addiu base, base, 0x10; sll; addu` of a record in a loaded file, ours adds 0x10 last*: an inline with the
  table in its own pointer local, `T *t = (T *)((u8 *)FILE + 0x10); return &t[k];` (func_001B3A90).
- *[order] / [regs] `vu0Micro70(m, SPR, K * (x * dt) / 180.0f)`: the constants' `lui; ori` and the matrix address in other
  registers*: only the inner product in a local by its own statement, `w = x * dt;`; the whole angle in the local does nothing
  here (compare func_00270C00) (func_001B3A90).
- *[regs] Two consecutive GS packets, the UV pairs from a table row: from the last XYZ word on every register of the UV block one
  off (`dsll32 a2, v1, 0` for `dsll32 v1, v1, 0`)*: the table read written in each word, `SCE_GS_SET_UV((T[a].f0 + 1) << 4 | 8,
  (T4[a].f0 + 1) << 4 | 8)`, not int locals for u and v: 72 -> 7 bad (func_002D5580).
- *[code] One RGBAQ constant kept in an s register over a second packet's block (`sd s0` in both), the original builds it again
  (`ori 0x8080; dsll; ori; or`)*: a statement per store, not `q[4] = q[7] = q[10] = q[13] = C;`. The place of the four stores
  before or after the UV words may differ between the two packets (func_002D5580: after in the first, before in the second).
- *[regs] A loop over two packets, the texture number and the array pointer in each other's s registers*: the table read written
  as the argument in the loop (`func_00107040(D_004E3078[0], T[a].f8 + 0x3F53)`, twice), no local before it; MWCC hoists it.
  It also gives `lw 8(v0)` where the local before the loop folds the 8 into the symbol (func_002D5580).
- *[code] `lui; addiu %lo(D); lb 0x198(v1)` for a bitfield of one fixed record, ours folds it into `lb %lo(D + 0x198)`*: an
  inline that takes the index and reads the bit through a pointer local, `static inline int on(int k) { Chara *c = &D[k];
  return c->b198_1; }`. An inline that takes or returns the pointer, `D[k].b` in the inline and casts all fold (func_0021EB30).
- *[regs] `add.s f0, f2, f0` (the variable first, then the constant), ours `add.s f0, f0, f2`, as the argument of a min.s /
  max.s inline*: the sum as its own statement, `v += K; v = f_min(v, 1.0f);`; the order inside one expression changes nothing.
- *[regs] A constant in an s register from the prologue on (`li s6, 0x100`, used only as `sllv a1, s6, s2` in a loop)*: an
  int local set as the function's first statement; the literal in the loop gives 7 points less (func_0021EB30).
- *[referent] `addiu v0, %lo(D); addu v0, v0, v1; lw a1, 0x4348(v0)` for `D.pl[k].f08` of a global struct, ours adds the
  offset into the symbol and has `lw 0(v0)`*: an inline that returns the row's address, `static inline GsPlayer *pl(int k) {
  return &D.pl[k]; }`, read as `pl(k)->f08`. `(&D)->pl[k]`, a pointer local and an inline returning the value fold (func_0020E140).
- *[flow] `bc1t; lbu; slti v0, v0, 1; b; xori v0, v0, 1` + `daddu v0, zero`, then `beqz` (the second term of an AND as a value),
  ours `blez; nop; li 1`*: `return x > K ? n >= 1 : 0;` in the inline (or `if (x > K) { return n >= 1; } return 0;`), not
  `&&` (func_0020E140).
- *[code] The second element of a global array used once more after calls: `lui; addiu %lo(D+0x630); lbu 0x14E(v0)`, ours folds
  it into `lbu %lo(D+0x77E)`*: the pointer the block already has for element 0, given its second value, `Chara *c = D; if
  (f(c)) { id = T[c->k]; } else { c = &D[1]; id = T[c->k]; }`. `c++`, `(c = &D[1])->k`, a fresh block-local pointer and a
  cast base all fold (func_001D9530, 97.6% -> MATCH).
- *[regs] Two addresses in each other's v0 / v1 just before a call, stored into a local record*: the order of the two stores in
  the C, `h.f4 = &n; h.f0 = &a->f90;` (the higher member first); 21 bad -> MATCH (func_0025D480). *[code] `addiu v0, sp, 0x60`
  built again after a static callee, ours `daddu v0, a1, zero`*: the same, `p[0] = &w;` moved in front of `p[1] = &y;`
  (func_00204C50). Both looked like a callee / colouring question: sweep the order first, also in class code.
- *[regs] A byte the `if` compared (`p1[0] == p2[0]`) in a3 for v1 in its arms*: a constant assignment is not the first statement
  of an arm, and the else arm computes first what the condition did not load (`y` from `p1[1]` before `x0` from `p1[0]`):
  20 -> 2 bad (func_002B9B40).
- *[code] `lh` from an int local's stack slot (`lh a0, 0x4BC(sp); addiu -0x59; sh`), ours `lw`*: the point is stored into the
  rect first and corrected there, `r.v[0] = x; r.v[1] = y; r.v[2] = -1; r.v[3] = -1; r.v[0] -= 0x59; r.v[1] -= 0x41;` (the first
  stores vanish). `(s16)x - 0x59` gives the `lh` with two registers swapped; the `-1` pair before or after the other four moves
  the loads (func_002B1D00).
- *[regs] `slt at; bnez` on a `cond ? 3 : 1` argument, ours `slt v0`*: the bound first, `w->gn / 2 <= i ? 3 : 1`, not
  `i >= w->gn / 2` - the loop-test rule holds for a select too (func_002B1D00).
- *[regs] Two FPRs swapped all through a loop (f8 / f9 in 45 places; regwhatif: "swap the numbers of r34 and r35")*: the loop's
  float is a function-level local declared before the one that must get the lower register (`f32 t; f32 step;`), not a local of
  the loop (func_002B1D00).
- *[regs] That loop float used again for the calls after the loop: 89.7%*: a variable of its own in the later block, `f32 e`
  (func_002B1D00).
- *[order] `mula.s s, b; madd.s (1 - s), a`, ours `mula.s (1 - s), a; madd.s s, b`*: in a sum of two products the second one is
  the `mula`: `(1.0f - s) * a + s * b` (func_002B2F90).
- *[order] A call's `mov.s f12` before `t0` / `t1` with an int in the `jal` slot, ours the ints first*: the floats stand before
  the last ints in the callee's parameter list, `(int i, int j, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)`; the callee's
  own code is the same in both forms (func_002B05B0, called by func_002B2F90).
- *[referent] One table read as `lui %hi(D + 0)`, `(D + 4)`, `(D + 8)` with one index register*: one array read as `T[k]`,
  `T[k + 1]`, `T[k + 2]`; its first symbol is the array, the later ones are not objects of their own (D_0038DD1C, whose `T[8]` is
  D_0038DD3C; func_002B2F90).
- *[flow] A wrap's lower test `c.lt.s -PI, a; bc1t <end>`, ours `c.le.s a, -PI; bc1f`*: the constant on the left also inside a
  ternary, `PI < a ? a - 2PI : (-PI >= a ? 2PI + a : a)`; `a <= -PI`, `!(-PI < a)` and an if-return give another form
  (func_0014DDB0).
- *[order] A stream pointer read and stepped in one register (`lw t7, 0(t2); addiu t2, t2, 4`), ours `addiu t1, t0, 4` in a second
  one; regwhatif: "the interference graph differs"*: one variable, `w = *kp; ... kp++; ... kp += n * cnt;` with `(f32 *)kp` at
  the uses, no `q = (f32 *)(kp + 1)`. The loop next to it, which uses its values once, matched with the q form (func_0014DDB0).
- *[regs] Two loops in the two arms of an `if` that share their locals, the second one's registers permuted*: each arm declares
  its own locals, those that get the higher register first (`i, kp, type, n` for t3, t2, t1, t0). A block-local n alone gave
  94.4%, n last at the function head 89.8%, all four in the arm the match (func_0014DDB0).
- *[code] A product computed again after a float -> u8 cast (`mul.s f1, f3, f3` twice), ours reuses the first*: reassign the
  variable for the second use, `al = (u8)(128.0f * (1.0f - t * t * t)); ... t = t * t; d = 12.0f * t;`. A no-op cast, an inline
  and `d = t * t; d = 12.0f * d` do not stop the reuse (func_0017DAE0; one solved case of the open class "a duplicated
  expression the original does not CSE").
- *[order] A 4-byte colour struct's `lbu` / `sb` pairs mixed into the block before its first float constant; the original loads
  the constants first*: the struct copy stands after the statement with the floats, `TDA_QUAD(...); c = D_0037BD40[side + 1];`
  (func_0017DAE0).
- *[regs] A spilled flag as `sw`, the original `sq`*: the flag is an `int`, not the unit's enum (func_0017DAE0).
- *[regs] Two float weights in each other's registers*: the one that must get the lower number is declared and computed first,
  `f32 r; f32 p; r = 0.5f - t; p = 0.5f + t;` (func_0017DAE0).
- *[order] `addiu s2, a0, -1` with an `andi v1, s2, 0xFF` at every use, ours masks once at the definition (`andi s2`)*: an `int`
  local and a `(u8)` cast at each use, `int n = lv - 1; ... T[(u8)n]`, not a `u8` local (func_0031B3D0).
- *[order] One `lwc1` of an int table entry straight after a packet store and before the next statement's `andi`, ours the `andi`
  first, everything else exact*: the table loaded there is declared `const` (the neighbouring tables' `const` makes no
  difference). The rule of "A `.rodata` table declared const", with a float conversion of the entry (D_003988A0,
  func_0031B3D0).
- *[flow] / [code] No padding `nop` before the labels of one loop while another loop of the same function has them (or a `b`
  whose delay slot is filled from its target in that loop), and an unused 16-byte hole in the frame*: the unpadded loop held
  code that MWCC removes late, `if (0) { vu0CopyVector(&dbg, &pos); }` (a statement after `continue;` / `break;` does the
  same; `int off = 0; if (off)` does not). The dead block keeps its vector's stack slot. Without a pragma;
  `opt_returnloopdepthinstatementvalue on` takes the padding of every loop (func_0014EAC0; func_00346ED0, 98.8% -> MATCH).
- *[regs] / [order] A helper's three matrix operands, `dest->m[k]` and `parent->m[k]` loaded before `addiu + 0x20`, ours the
  `addiu` first*: the three as locals in that order, `Mat *to = ...; Mat *up = ...; Mat *own = &c->m20;` (func_0014EAC0).
- *[regs] An angle wrapped twice (`a - 2PI * (int)(a / 2PI)`, then into -PI..PI) that stays in one register, ours moves to
  another one at the second step*: the wrap as the one-expression inline (`return PI < a ? a - 2PI : (-PI >= a ? 2PI + a : a);`,
  tu_00147B30's t147_wrap), not vu0.h's `wrap_h` with its early return (func_0014EAC0).
- *[flow] A loop from a call's result to a small constant unrolled 8x with the `0x7FFFFFFF` / `0x80000000` checks, ours
  rolled*: the call into a local of its own, then the loop with an init from it, indexing the array:
  `j = func(..); for (k = j; k < 2; k++) pk->c[k].xyz0 = 0;`. With the call in the for-init it stays rolled (func_001BBBA0).
- *[code] `addiu v0, v1, 0x34; addiu a1, v0, 0x3EE3` (two constants added one after the other), ours one folded constant*: the
  first sum in an int local, `t = s->f2EE + 0x34; f(.., t + 0x3EE3)`. An inline with the second sum folds it too
  (func_001BBBA0).
- *[code] A digit's texel corners `(v + 0x30) << 4` and `(u + 0x28) << 4` computed from u, v, ours `(digit / 5 + 1) * 0x30` and
  a folded `0xF0`*: u and v as int locals (func_001BBBA0).
- *[referent] Two records of one array, the first one's flag byte by `%lo(D_0058DE23)`, the second's by `addiu; lbu 0`*: the
  first through its own symbol, the second as `MAP[1].fl`; both tests of the byte through the same expression (`m->fl` for the
  second one loads it again; func_001BBBA0, the two mini-maps).
- *[order] A call's `mov.s f13` before the `jal` with the last int in its slot, ours the other way round*: the floats stand
  before the last int in the callee's parameter list, `(.., int e, f32 sx, f32 sy, u32 *out)`; the callee's own code and its
  other callers are the same in both orders (func_001B04F0, called by func_001BBBA0).
- *[regs] Only the operands of one `mul.s` swapped where a value set above the `if` is scaled in an arm, and `a * t` / `t * a` /
  `a *= t` all give the same code*: write the value out again, `a = t * (step * i)`; the compiler shares the product and keeps
  the operand order (func_002AC6E0).
- *[order] Stores of constants mixed with an address load and a `lbu`, one register for all the constants, ours two*: the
  statement that loads stands before the stores in the C (func_002AC6E0: the character id read through a
  `CsWork *const v = &W` before the four stores of the rectangle).
- *[regs] A loop body in quite other registers, one instruction or two too many, and a float cast to int several times in a block
  (`(int)px` in four macros)*: the cast once into a local at the top of the block, `x = (int)px; y = (int)py;`
  (func_00277A00).
- *[referent] A float constant one bit off a round decimal (0x43E66667 against 460.8f)*: a product of two constants the function
  already uses, `36.0f * 12.8f` (func_00277A00).
- *[regs] Only the counters of two nested loops swapped*: swap their declarations (func_00277A00: the inner one's `i` before
  the outer one's `j`).
- *[flow] `b J+4` with J's first instruction in the delay slot, ours `b J; nop`, and the branch comes from a `return` of an inline
  called under an `if`*: the `if` into the inline (its exit block then is J), or the block written out with a second local for
  the result. Check in `codegen_entry` (`regwhatif.py --keep`): our `b` goes to an empty block (func_002210F0).
- *[order] Before an order sweep for one swapped pair*: look at `before_scheduling` in a form that has the pair in the original's
  order; when the scheduler swaps it back, a sweep is unlikely to help (func_0021F9B0, 3,600 versions, none matched).
- *Method: A form that was right in an old draft can score worse than a wrong one while another part of the function is wrong*:
  after a large step, try the plain form of the remaining part again before reading register numbers (func_002AC6E0: x and y
  read into locals looked better, then cost 8 `nop`s).
- *[calls] `jal vu0MulMatrixUnrolled` from inside a static inline that a large function expands many times (two copies are
  enough), its own body inlined*: the asm as a statement macro in the inline, `VU0_MULMATRIXUNROLLED(to, up, own);` (vu0.h;
  func_00149B00: 30 copies of t147_mtx, from 4.7% to 89.6% in one step; the whole block as a `#define` gave the same score).
- *[code] An array element on the stack loaded twice (`lw a2, 0(a2)` for the operands, `lw a2, 0x1240(t4)` again for a store after
  the asm), ours keeps it in a register*: no local for the element, `chain[n]` written out at each use. The same source keeps the
  register in the copies that stand in a loop, so one inline serves both forms (func_00149B00).
- *[order] `&p->f208[m->f2C]`: the index, the base and the product (`sll 3; subu; sll 4`) each one register off*: the base first in a
  statement of its own, `e = p->f208; e += m->f2C;` (`p->f208 + m->f2C` and an int index local change nothing; func_00149B00,
  as in func_0014D780).
- *[regs] A value that is only tested is loaded into a1 (a2, ...) where ours takes a0, and a call follows*: it is an argument of
  that call; compare the callee's prototype with its definition, the parked draft may have too few parameters (func_001B4B70:
  `func_0015E9D0(&id, q->f1A)` had been declared with one).
- *[order] The `mov.s` of float arguments stand between the integer ones (or after them) and two callers of one static callee want
  different prototypes*: try every place of the floats in the callee's prototype and check all callers at once; the places give
  different schedules with the same registers (func_001AF990: the two scales between alpha and f serve both func_001AFF60 and
  func_001B0150).
- *[regs] / [order] A parameter, a new record and an item in rotated registers, with `lq a2, 0(s1); sq a2, 0(s2)` in the original*:
  the copy is `vu0CopyVector(&n->pos, p)`, not `n->pos = *p`, also without a loop. Data register a2 with offset 0 on both
  sides is the helper: look at it before any order sweep (func_0017CFA0, 66.7% -> 92.8%).
- *[order] `sll v1, a1, 1; addiu v0, a1, 1` (the index computed before the raised count), ours the other way round*:
  `n = &g->node[g->n]; g->n++;`, not `g->node[g->n++]` (func_0017CFA0, 92.8% -> MATCH).
- *[flow] `bnez; b; a1 = 0; a1 = 1` for a 0 / 1 argument, ours `sltu`, and `opt_rebuildconditionals off` brings the branch back but
  leaves the rest out of order*: no pragma, the value in an enum local set in if / else (func_001EA8C0).
- *[order] A 0 / 1 int put into or compared with a bitfield, the flags' loads and the record's address in another order*:
  `a ? 1 : 0` (`(p->b1 ? 1 : 0)` in a compare), not `!= 0`, and the record indexed again at each use, no pointer local
  (func_001EA8C0, func_001EAAB0).
- *[regs] A loop that compares a word with a table byte: the `beq` operands and the two pointer steps swapped, no operand order
  helps*: both values in enum locals, the one loaded first declared first, the test `second != first` (func_001EAAB0).
- *[order] / [regs] A global read once before a loop, its `lui` in v1 and the loop constants before the next `lui`, ours v0*: the
  loop stores to a member of the same object. Declare the object as a struct (a cast view does not do it) and read the global
  inside the loop (func_0023FD00: `D_0059AA60.mark = 0x10;` next to `t23_mark(D_0059AA60.p, i)`).
- *[code] / [flow] A clamp `x / 3 > 6 ? 6 : x / 3` whose division the original computes again in the else arm, ours reuses the
  quotient*: if / else, not `?:`, and both arms assign the divided variable itself, `if (n / 3 > 6) n = 6; else n = n / 3;`
  with n an int (func_0022BD20; the second solved case of "a duplicated expression the original does not CSE", after
  func_0017DAE0's `t = t * t;`).
- *[order] The element copy of a `.data` template and the first statements after it interleaved another way, as `t = D;` and as
  `T t = D;`*: an initialiser through a cast, `T t = *(T *)&D;`; only initialiser and cast together match (func_002C44C0 and
  func_002C4840, 97.3% -> MATCH; the cast as an assignment 95.0%).
- *[code] One `nop` too many before the label after a clamp in a loop (`slti at; bnez at; nop; li`)*: the clamp as a select with
  the limit first, `c = x > 15 ? 15 : x;`, not `if (c > 15) c = 15;`. Look for this before
  `#pragma opt_returnloopdepthinstatementvalue on` and before an `if (0)` block (func_002C44C0: the pragma is not needed then).
- *[flow] A loop with an early exit whose labels the original pads and whose switch default `b` keeps its `nop`, ours drops the
  pads and fills the `b`*: the whole loop in an inline, the exit a `return` (func_00166C40, 83.7% -> 95.9%). The opposite
  direction of the `if (0)` idiom.
- *[regs] A compiler-made copy (`daddu v1, t2` of an s16 local at the first compare) must take the lower register, and
  `regwhatif.py` wants it numbered after a named value*: give each stuck value of `--passes` a local of its own in that branch,
  all at the same time; one alone may score lower (func_001F6A10: 71.9% / 86.1% alone, both MATCH).
- *[regs] A key curve with prev in f2 and `s[1]` loaded before `s[3]`*: `d = s[0] - prev; u = (t - prev) / d;` and `u * u` written
  out, no `u2` local (func_00166C40, 90.5% -> 95.9%; the form of tu_001652F0's t165_keys).
- *[order] / [regs] A sprite packet whose fields come from a `.rodata` table: the original loads some of them between the packet
  stores and one of them again for the last corner; no order of the reads in the C gives it*: declare the table `extern const`
  first, then sweep which fields are locals and in which order they are read (a field read once may stay `(e).y`, a field the
  original loads again is written `(e).h` at that place) - every sweep before the const is lost work (func_002FF940, 83.1% ->
  87.9% by the const alone, MATCH after five sweeps; `tools/const_tables.py --run` finds such tables).
- *[regs] `addu a1, a1, v0` of a sum of two scaled values, ours `addu a1, v0, a1`; swapping the operands changes nothing*: the
  scaled value computed last in an `int` local in a block of its own, `int sh = SY((e).h); ... SY(y) + sh` (func_002FF940, 99.8%
  -> MATCH).
- *[order] A run of like statements `*(T *)(TABLE[n] + c + base) = src[n]`, all instructions right, the base's `addiu` too early
  and the loads in another order*: the value and the offset in two locals that every statement sets again, `v = src[n];
  o = TABLE[n] + c; *(T *)(o + base) = v;`. A local of its own per statement does nothing, and no order sweep finds the form
  (func_0029A6F0, 51.3% -> MATCH; its twin func_001EA8C0 matches without the locals).
- *[code] A table element's address (`sll` / `subu` chain) computed again for a second read of the same index, ours shares it*: an
  unsigned index in one of the two reads, an inline's `u32` parameter is enough; with both unsigned it is shared again
  (func_00218550, 93.7% -> MATCH; the third solved case of "a duplicated expression the original does not CSE").
- *[code] A copy of a struct pointer (`daddu a0, s0`) before an inlined block and its members loaded again, ours uses the one
  pointer*: the object through its own symbol, a byte array with a cast (`(MnMap *)D_0058DE30`), in the caller and in the inline,
  not `&MN[1]` (func_00218550; the symbol in only one of the two places: 93.0%, declared as `MnMap []`: 95.4%).
- *[regs] A pointer picked just before an inlined loop and that loop's counter in swapped registers, no argument or declaration
  order changes it*: the inline picks the pointer itself from the object it is given, so that it is a local and not an argument;
  the loop written out in the body does it too (func_00166FC0, 97.1% -> MATCH).
- *[calls] Ours calls a small static inline that it inlines elsewhere*: its call stands in another inline's argument list, or inside
  another inline: give the result a local in the outer function first, or write that block out (func_00166FC0).
- *[regs] The first of two converted and clamped values takes the lower register from a later local (regwhatif: "swap" between that
  local and the first MAX's temp), no declaration order helps*: the first value's conversion is folded into its MAX, its result is
  then a late number; the second value, whose MAX is a block further on, keeps its local's number. The conversion in an inline
  (`static inline int cell(f32 p) { return (int)(k * p - 0.5f); }`) for both, the upper bound as `if (hi < x) { x = hi; }` and not
  `x = MIN(hi, x)`, then the locals declared in reverse register order (func_00194F50, 87.3% -> MATCH; with one of the three missing at most 88.1%).
- *[order] / [regs] A struct copy `chara[c].r[k] = *src` from a macro used several times: the original reads the index and forms the
  character's address before the source, ours the source first, and no order of block locals changes it*: the index and the
  source as locals of the FUNCTION, set again at each use in the wanted order (`c = ..; src = ..; copy`): a local with a second
  definition is not substituted into its use (func_0022DAF0, 98.8% -> 99.9%).
- *[code] An address computed three times from one index that stays in a register, ours shares it*: three spellings of the index,
  `[(u32)i]`, `[i]`, `[(s32)i]`; a cast used twice is merged again (func_0022DAF0: without the `(s32)` 89.4%, without the `(u32)` 95.2%).
- *[flow] One `b L; nop` of the original is `b L+4; li v0, 1` in ours, L the shared `return 1`*: the cause is not that branch but an
  EARLIER path, which has a `return 1` of its own in ours and falls to the end by `break` in the original: the first branch in layout
  order takes the fill (func_0022DAF0, 99.9% -> MATCH).
- *[code] A load of a global in the delay slot of a switch's range check, its value used in two cases, ours loads it in each case*:
  read it into a local before the switch (func_0022DAF0, page 8's floor `D_004E2FA8`).
- *[order] Bitfields copied one by one between a record and a global, the original loads each global byte only after the store before it,
  ours hoists all the loads to the top*: the copies in the fields' own order, byte by byte (b0, b1, b2, f3, f5, then g0 of the next byte), not
  the next byte's field in between (func_001A52A0, 77.5% -> MATCH; the frame also needs the saved record at its own size, 8 bytes not 0x10).
- *[regs] The s-registers rotated around a value used mostly outside the loops, and one loop of the original has no padding `nop`
  before its labels while the others have*: an `if (0) { f(x); }` block in that loop: its uses then weigh as straight code in the
  colouring too, not only for the padding (func_00167AD0, 69.7% -> 79.5%; 86.5% without it at the end).
- *[regs] One loop counter in different registers in look-alike inner loops, ours one register for all*: a counter variable for
  each loop (func_00167AD0, 88.9% -> 96.0%).
- *[regs] A flag kept in the argument register a3, the `&&` value computed in v1 and copied to it (`daddu a3, v1`), ours computes
  it in a3 itself*: `#pragma opt_propagation off` (func_00167AD0, 98.5% -> 99.6%; no plain form found).
- *[order] An address argument's `sll; subu; sll; addu` before a float compare that is another argument, its last `addiu` after
  it*: the record's base without the member offset in a local, then the compare in a local, `cw->w` in the call (func_00167AD0).
- *[order] A call's bitfield argument loaded after a float constant's `lui; mtc1`, both through v1*: the nested call's result and
  the constant in locals, the constant set after the nested call (func_00167AD0).
- *[order] `addu a0, a0, s0` for `o->w[i].f48`, every one-expression spelling gives `s0, a0`*: two statements on an int: `t = i *
  0x70; t += (int)o;` (func_00167AD0).
- *[regs] The remainder of an unrolled byte copy loop: the destination's address numbered before the byte*: the element is a
  1-byte struct, copied as a struct and declared so in the block's own type; a cast of the pointer or the array makes the
  destination a second loop pointer (func_001A6FD0 / 72A0 / 7580, 98% -> MATCH).
- *[code] An unrolled copy loop steps a second pointer for a side the original addresses as `base + i`*: look for a cast on that
  side (`((T *)b)->a[i]`, `((S *)b->a)[i]`) and change the member's type in the struct instead (func_001A6FD0).
- *[code] `addiu t, i, OFF; addu t, BASE, t; lbu 0(t)` for the original's `addu t, BASE, i; lbu OFF(t)`, BASE a global seen
  through a cast macro*: an inline that returns the element's address, `*get(i)` (func_001A6FD0's t1a_byte).
- *[order] The entry test reads the parameter register (`bnez a0`) with the copy `daddu s0, a0` in its delay slot, ours copies
  first and tests s0*: a `const` parameter (`T *const p`) copied into a local before the test: MWCC does not propagate copies of a
  const value. `#pragma opt_propagation off` with the same copy matches too, so where a function needs that pragma, try a const
  local or parameter (func_00236970, 96.9% -> MATCH).
- *[code] One `andi rX, rX, 0xFF` missing where a byte loaded in an earlier block (a loop test) is used again*: the later read as
  `(u8)(int)c[0]`; `(u8)c[0]`, `& 0xFF`, a u8 local or a u8 inline parameter do not give it (func_002384D0, 97.1% -> MATCH).
- *[regs] `slt at; bnez at` where ours is `slt a0; bnez a0` for `d >= pct`, and `pct <= d` computes the bound first*: `d` in ONE
  local of the function, set before each of its tests (several definitions: not propagated), then `pct <= d`; a local per block
  does not help (func_00203690, 96.7% -> MATCH).
- *[regs] A void function whose head never uses v0 while ours gives v0 to a base pointer*: the same-unit callee of its early exits
  never writes v0: make it `static` (the score fell first, 89.4% -> 83%, then the rest fell into place: func_00202100 /
  func_00202090).
- *[order] A tail of stores before the last calls whose luis avoid v0 (v1 / a0), the argument set last*: the callees behind the
  tail are `static` and never write v0, so v0 stays live to the end of the void function (func_001A50E0 with func_001A4990, 88.3%
  -> MATCH).
- *[regs] A constant address kept in a register, ours folds the first load into `%lo`*: `T *const d = &D_X;`, a plain `T *d` folds
  it (func_00202100, 95.7% without the const); it works only at the right place in the order of the initialisers.
- *[order] A vertex word's X sign-extended (`dsll32 / dsra32`) before the `div` of its Y, ours after the division*: X in a `long`
  local first: `xl = X; q->xyz0 = SCE_GS_SET_XYZ(xl, Y / d, z);`, or an inline with a long parameter; an `int` local is not enough
  (func_00202CA0, 67.0% -> MATCH together with the types).
- *[code] A value computed into `$t0`, copied with `daddu a3, t0` for one call and not used by the other call*: the other callee
  has a fifth parameter the draft misses (`$t0` = argument 5; func_001894D0, 95.7% -> MATCH).
- *[flow] One test in a row of early returns kept as `beqz v, next; nop; b epilogue+4`*: it is the last operand of an `||`
  condition; split the row after it, `if (a || b || c) return; if (d) return;` (func_001898D0, 90.8% -> MATCH).
- *[regs] A loop's base address loaded into the register the store then steps, ours loads the base elsewhere and copies it to the
  store pointer*: the store goes through a C pointer stepped with the count (`w[OFF] = v; i++; w++;`), the reads stay indexed on
  the symbol (func_00183A20).
- *[regs] A loop counter numbered after the loop's strength-reduced pointers*: it is a variable used earlier in the function (its
  later web is numbered last), not a local of the block (func_00183A20, 91.0% -> MATCH).
- *[regs] A value loaded after a test and the test's constant swapped, no order or local helps*: the plain form (the global
  written out at each use) with `#pragma opt_dead_assignments off` (func_002AD970); with it a call may load its float constant
  before the other arguments: then `opt_pulloutconstants off` as well (func_002AABA0).
- *[regs] A hoisted loop base and a pointer built from it in each other's registers, regwhatif: the pointer before the base*: the
  pointer must stay a real local: give it a second name through a same-type cast, `q = (u8 *)row;`, used later (without the cast
  it is folded); a search result that must be numbered before it: the inline written out in the caller, its result declared first
  (func_001A3FA0, 95.3% -> MATCH).
- *[code] A member's address formed (`addiu t, base, OFF; sw 0(t)`) where the original has `OFF(a1)`, a1 = GLOBAL + p * size*: a
  view struct `{ u8 pad[OFF0]; Rec r; }` at `(View *)((u8 *)GLOBAL + p * size)`, every access `g->r.f` (func_001A36D0).
- *[order] `x->hp + b * rate`: the original loads hp before the product*: `u32 n = x->hp; n += b * rate;`: two definitions pin the
  load, one is folded back (func_001A36D0).
- *[code] A record address kept over a call for some accesses and built again after it for others*: two pointer locals in two
  spellings: `(T *)&GLOBAL + i` before the call, `&GLOBAL.member[i]` as a statement where the second address is formed
  (func_001A63F0; that statement behind an unrolled copy's tail also fixes the copy's load order).
- *[regs] `x = value | (old & 0x80)` with the value loaded first*: `u8 v = value; v |= old & 0x80; x = v;` (func_001A63F0).
- *[regs] `daddu v0, zero, zero` before the first loop of a function whose last path does not set v0*: one result variable, `r =
  0;` set there, a single `return r;` at the end, every other arm assigns r (func_001A63F0).
- *[regs] A parameter kept across a call and a value loaded after it in swapped s-registers*: copy the parameter through its
  address after the load, `v = *(u32 *)&param;` (no stack home; `v = param` and plain `*&param` are propagated away;
  func_002374F0).
- *[regs] A loop's hoisted values numbered in the wrong order, `opt_optimizecontrolflow off` helps*: the loop as `while (ok)` with
  the constant table read in the body, no local before an `if (ok) { while (1)` (func_002374F0).
- *[order] A loop's preheader loads a table byte once, the loop reads it again through a hoisted address*: the table is a `const`
  struct OBJECT, `extern const Tbl T;` with `T.r[id].f0` in a plain `for`; a cast of an array, const or not, does not do it
  (func_002E18F0; the second name of the address is an `// ld:` line in config/symbol_addrs.txt).
- *[regs] A value loaded in a loop has a high t-register between the counter and the pointer IVs*: a variable (1) used before the
  counter's first use and (2) assigned twice in the loop, once on one path only (`v = a[k - 1];` again at the end of the inner if;
  func_002E3720, 88.9% -> MATCH).
- *[regs] A later loop nest has its counter in the highest of its registers, ours in the lowest*: the nest has its own counter
  variable, not the first loop's (func_0023ADC0).
- *[regs] A load hoisted out of a loop lies between the constants hoisted with it, ours beside the straight-line code's*: only the
  back end hoists it: read it through another type, `((struct { u64 v; } *)D)->v` (func_0023ADC0).
- *[code] A packet pointer's `addiu` chain (+0x10, +8, +8), the stores all off the old base*: each step is an inline that stores
  and returns the pointer moved on (`p[0..3] = ..; return p + 4;`), all on one `u32 *`; a macro folds the adds (func_0023B820,
  52.8% -> MATCH).
- *[regs] A whole block one register higher than the original, a global pointer loaded once instead of twice (`lui; lw` missing)*:
  read the pointer as another type in one of the two reads, `((View **)D_X)[0][k]` (func_00183F40).
- *[code] `daddiu v1, zero, 2 / 3 / 4` around a small switch, ours `addiu`*: the value is a `u8`: a local, or an inline returning
  u8 (func_00183F40).
- *[order] A stack parameter's `lbu` and its copy come before an address computation, ours after it*: the u8 parameter copied into
  an `int` local by a statement at that place, `al = alpha;` (func_0034FF80 as its twin func_00351E80).
- *[order] A coordinate computed after a `div`, just before its first use, ours in the head*: the local set between two packet
  words, right before the word that first uses it: MWCC does not sink an assignment (func_0034DEF0).
- *[regs] `addu t0, tmp, x1` / `or s2, v, u` with swapped operands that the source order does not change*: the lighter expression
  comes first: a local for the sum or load of the operand the original has first (func_0034DEF0).
- *[code] A clamp compares a value extended once more (`dsll32; dsra32`) and selects the register before that*: the value in an
  `int` local, `(s16)x < y ? x : y`; a member read by a second MIN set through that local, `l->f0 = max = a;` (func_001C0380).
- *[order] A spilled parameter's home at +0xC of its 16-byte stack area, the original at +0*: a local that takes the parameter in
  both arms of an early if / else (`q = pb;` twice) and is used in its place: two definitions get a 16-byte slot (func_00257A50,
  99.4% -> MATCH).
- *[code] `sltu v0, zero, v1; beqz v0` on a flag that is tested again later*: the test as an inline that returns 1 / 0 by `if`,
  not by `!= 0` (func_002AF950).
- *[regs] A loop's pointer, counter and flag in the lowest registers, the constants and the hoisted address terms above*: the
  address is computed INSIDE the loop through an inline accessor held in a pointer local of the body, `T *q = get(p);`, and
  hoisted by the compiler (func_001A1F20).
- *[regs] One saved register too many because a global's base is shared by two loops*: one loop through the cast view
  (`GS->pl[i]`), the other as a direct member (`D_X.f4480[i]`) (func_001A1F20).
- *[code] `addiu t, id, 0xC1; addu; lbu 4(t)`: a byte array in a block at +4 of a record*: the block through the address of the
  member at +4, `((Stat *)&chara[c].f04)->cnt[id]`, the index in a local of an ENUM type (func_002DF5C0, func_001A1F20).
- *[code] A count loaded again in a later loop, ours keeps the first load*: that one read through another type, `((FldInfo
  **)c)[0]->f1D`; only the read that is reloaded (func_00238780).
- *[order] One `and` with swapped operands, the byte loaded before the mask is built*: the mask first and the byte through a const
  pointer local: `u8 *const q = &bits[k]; m = *q; (1 << s) & m` (func_0030A990).
- *[code] A local array's element read with an `addiu` of its own (`addu; addiu; lw 0`) instead of `lw OFF`*: two nested inlines,
  one that returns the element and one that takes it as a value, `chr(pick(lst, n))` (func_003037D0).
- *[regs] Nested loops over `item[p][j][i]` with base, outer offset and inner pointer in three registers*: no element or row
  pointer, the element written out at every use (func_002DF380, 69.9% -> MATCH with the declaration order).
- *[order] A saved flag bit put back with `sltu a0, zero, saved; sll`, ours `andi saved, 1`*: `D.b1 = save ? 1 : 0;`, and the
  ternary at the save as well: with it a pointer local declared before keeps its `lui; addiu` (func_00298590, 96.6% -> MATCH).
- *[code] A table's row address computed again for the second field, ours reuses it*: two inlines, one with an `int` and one with
  a `u32` index; where the original copies the address the int one twice; an inner loop's outer rows through inlines with u32
  parameters (func_0029C020).
- *[code] `dsll32; dsra32` of an int or pointer that was stored just before*: it is the read-back of that memory, not a
  conversion: a global read through a cast, `p = *(T **)&D_X;`, a local whose address is taken as a plain int (func_0018C9A0,
  func_0018D8E0).
- *[regs] A packet pointer in ONE s-register across a call, ours in two*: `#pragma opt_propagation off` with every step an inline
  that returns the pointer (func_0023B120).
- *[order] A flag loaded gp-relative ABOVE the register saves*: the original's flag is a function-local `static`; until .sbss
  comes from C: `extern const int D_X __attribute__((section(".sbss")));`, its one write as `*(int *)&D_X = 1;` (func_00115580).
- *[code] One `ld` of a bitfield struct inserted field by field in registers, one `sd`*: a plain struct assignment whose
  destination is an element of a declared array at a constant index, no cast on either side, the fields u64 (func_001169D0, 25.2%
  -> MATCH).
- *[code] An 8-byte struct copied as `lw / lw / sw / sw`, ours `lwc1 / swc1`*: a word loop, `for (i = 0; i < 2; i++) d[i] = s[i];`
  (func_00116C10).
- *[regs] Two s-registers exchanged, one of them a parameter, no declaration order helps*: copy the parameter into a `T *const d =
  arg;` and declare the locals in the order of the original's registers, the highest first (func_001166C0).
- *[regs] A float constant and a float local in swapped FPRs*: the local is an earlier variable assigned again in one statement,
  `w = 0.8f * (4.0f + w);` (func_00254090).
- *[code] `andi; srl 1; dsll32; dsra32` of a u8, ours `sra`*: `al / 2`, not `al >> 1` (func_00254090).
- *[regs] Two values an inline takes in swapped registers, no single move or swap in regwhatif*: make the compared parameter an
  enum; then the parameter order gives the order of the loads (func_00233120).
- *[regs] A loop's preheader holds a member's address although the base is the loop's own pointer*: the store through a byte view,
  `((u8 *)gc)[0xC4] = i;` (func_00231C50).
- *[code] A vector copied twice from a global to a stack vector, the second time with loads of its own*: two assignments, the
  first through a cast, the second as a member of a global declared as the vector union: `*(V4 *)o = *(V4 *)&D_X; o->a = D_X.a;`
  (func_0034C1E0).
- *[order] A lerp of x, y, z, w: all four computed, stored at the end*: an inline per component, `o->a.x = lerp(D.b.x, D.a.x,
  t);`; the arguments are loaded last to first (func_0034C1E0).
- *[order] Only the first vertex word of a macro differs, its constant set before the `mult`*: the whole vertex as an inline that
  returns the u64 word and reads the point through pointers (func_003542E0).
- *[order] One `b epilogue` with `ld ra` in the delay slot after a search loop*: the found member leaves with a goto to the
  function's end, the loop's normal end has its own `return r;` (func_00197C10).
- *[regs] Look-alike loops: the first has two registers one way round, all later ones the other way*: ONE counter variable of the
  function for all of them, no pragma: only its first web keeps the declared number (func_002CF4C0, 78.0% -> MATCH; the opposite
  of a counter for each loop, func_00167AD0).
- *[code] A spilled `u8` parameter loaded again after a loop, the original keeps a copy in a register*: the parameter in an `int`
  local, a `u8` local is propagated away (func_002D9EA0).
- *[order] A sprite block with the right instructions, the record's loads in another order*: sweep the parameter order of its
  inline first: texels before the screen position (func_002D1A40, 33.9% -> MATCH).
- *[order] A sprite's texel fields loaded in two pairs around the RGBAQ store*: the fields in locals set in pairs right before the
  word that first needs each (func_0031D9C0, 84.7% -> MATCH).
- *[flow] An entry check that ends `bgtz next; nop; b end; ld ra`, ours one `blez end`*: two checks are one condition, `if ((A &&
  B <= 0) || (C && D <= 0)) return;` (func_00315430).
- *[code] `addu t, p, i; lbu 0(t)` with p = record + OFF kept, ours `addu; lbu OFF(t)`*: `p = rec->arr;` and the read as `*(p +
  (u32)i)` (func_00315430).
- *[order] A `nop` after `blez x` where the original loads the next tested byte*: that byte in an `int` local before the test; a
  u8 local adds an `andi` at a later u32 argument (func_0015EB70).
- *[regs] Values that live through a whole loop belong in the LAST registers, ours colours them first (`--passes`: stuck, 25
  neighbours or more)*: declare the short-lived locals before them (each one pushed takes a neighbour away), a counter as a
  variable of its own, and set the two as late as possible (func_002A8F10, 56.7% -> MATCH).
- *[order] `daddu s0, a0; lw a1, 4(s0); jal`, ours loads through a0 before the copy*: the field has not the callee's parameter
  type (int field, u32 parameter): give it that type; a cast at the call does not help (func_002A9360).
- *[regs] f20-f23 in an order no declaration gives*: a float live across calls is coloured first at 32 neighbours: the variable
  modified in place (`d -= dep`) as a new local (`push = d - dep`) is one neighbour more (func_00301530).
- *[code] One `daddu a0, s0` too many before each branch's first call*: a second local `T *c = p;`, the first call written with p,
  the later ones with c (func_00211A80).
- *[flow] A block written out twice, copy 0 folded into `%lo(sym)`, copy 1 through base registers*: an inline that takes the INDEX
  as an int parameter, called with 0 and with 1; `&T[i]` in an argument list folds, a `T *p = &T[i];` local keeps a base register
  (func_0025ED70).
- *[flow] `beqz flag, go; nop; b epilogue+4; ld ra` for `if (flag) return;`, ours `bnez flag, end`*: a switch on the flag, `switch
  (flag) { case 0: break; default: return; }` (func_0025FFA0).
- *[order] Constant stores to a stack struct in strict source order, ours pairs equal constants*: the local is `volatile`
  (func_0025FFA0).
- *[regs] A local used only in arithmetic takes a lower register than an inline's result, the original has it as a declared
  local*: a conversion of it in a later statement, `(int)(x + (u32)w)`, no code is added (func_0017B170).
- *[order] `lhu v0, N(a0); jal; daddu a0, v0`, ours `lhu a0, N(a0)` in the delay slot*: the argument read into a local, then the
  parameter copied to a second pointer, then the call (func_003376F0, func_003379F0).
- *[order] Two strength-reduced pointers stepped in the other order, all registers right*: the second array gets a counter of its
  own with the same start, `g++; k++;` (func_0019C3F0).
- *[code] A spilled parameter stored in the loop's pre-header, the original in the prologue*: the parameter has the callee's type:
  an `int m` passed to a u32 parameter makes a converted copy (func_0019C050, 82.8% -> MATCH).
- *[order] A load through a record pointer moved above a store into another global*: make one pointer's origin unknown: `T *t =
  &D_X.a[f]; o = *(T **)&t;` (func_00268A00).
- *[order] `addiu t1, 1` after the `mov.s f13, f12` of a call, ours before it*: the int parameter stands behind the floats in the
  prototype (func_001B04F0).
- *[code] A counter sign-extended before every use, the frame 16 bytes larger*: the counter is the member of a struct local,
  `struct { u32 no; } obj;` (func_00245190, 77.2% -> MATCH).
- *[regs] A chain of byte range tests with `slti at`, ours `slti a3`, all loop registers shifted*: the upper end inclusive, `c <=
  0x9F`, not `c < 0xA0` (func_001F1960, 66.7% -> MATCH).
- *[regs] A rotation of s-registers that no declaration order moves, regwhatif: number a case's local after the inline
  locals*: the local is reused: one variable for all cases, first set inside an earlier case's `if` (`if (play) { id =
  m->f110; f(id); }`) (func_0023C070).
- *[order] A run of member copies whose loads come out as 12E, 12C / 13C, 138*: the source goes in pairs, the higher member
  first; sweep the orders as blocks of pairs, not single statements (func_0023C070).
- *[regs] Two s-registers for one array in a loop, the walking pointer and the compiler's own `&D[k]`, swapped*: the register
  that gets the `lui; addiu` is the declared pointer, its `daddu` copy the indexed form: write each access in the form its
  register asks for (func_001038F0).
- *[order] A constant's `sw` and `mtc1` swapped at the end of a long store run with gp-relative `sw zero` between the `lui;
  sw` pairs*: write the gp stores as one group behind the constants; the scheduler pulls them up by itself (func_0021F9B0, the
  one-slot class of study 292).
- *[code] `dsll32; dsra32 16` of a value read earlier and kept over a join, ours uses the register as it is*: the earlier
  reads go through an inline whose parameter has another type (u32 or long for an s16) (func_0021DBE0).
- *[flow] One select in a loop whose join keeps its padding nop, ours rebuilds the select without it*: two assignments in one
  arm, `e = T + i * 14; e += 0x460;`, or an enum temporary; only in that select (func_00329370).
- *[code] A chain `addiu v0, a0, 0x20; addiu v1, v0, 0x10` with all stores still off a0*: one pointer local per packet part
  (`q = p + 8; .. r = q + 4;`), each set directly before its part (func_00210B60).
- *[order] A loop preheader sets counter, offset, address A, constant, address B; ours the addresses first*: form the address
  in the body through an inline that changes its own parameter, `half(void *t, int o) { t = (u8 *)t + o; return t; }`: only
  the back end hoists it then (func_00210E40). The same inline keeps a member's address out of a load that ours folds
  (func_00210120, func_0020F690).
- *[order] A global byte loaded before a scratchpad load, ours sinks it to its use*: read it as a member of the big record it
  lies in, not as an array of its own (func_0020B750).
- *[code] An expression computed twice, ours keeps it in a register over a call*: the second one through an inline with ONE
  `const` parameter (all three const, or none, do not) (func_001ADFD0).
- *[order] A run of `lui; sw` colour stores that comes out as `lui; lui; sw; sw`, ours `lui; sw; lui; sw`*: the block has one
  instruction more at its top before scheduling (quick test: `x = 0;` in front): a call's argument set before the stores in a
  variable that is set again later (func_003205E0).
- *[order] A block behind a clamp `if (t > MAX) t = MAX;` one step off*: `t = t > MAX ? MAX : t;` (func_003205E0).
- *[order] Divisions of h : m : s in the order minutes, hours, seconds, ours hours first*: divide in place: `hh = t / 216000;
  t %= 216000; mm = t / 3600; t %= 3600;` (func_003205E0).
- *[code] `srl 16; andi 1` for a coin, ours with an `andi 0xFFFF` between*: the random inline returns `x >> 16` without a
  mask; the extra `andi` also took a colouring neighbour and rotated half the function (func_0033A640).
- *[flow] `beqz v0, L; nop; b J; li s4, 1; L: move s4, zero` with the joins not padded, ours a `sltu` or padded joins*: two
  enum constants as the arms, `f = ok() ? T_ON : T_OFF;`; literals 1 / 0 do not (func_002C4DA0, func_00247FA0).
- *[flow] `a == b && c == d` kept as a value (`xor; sltiu; beqz`), ours branches with 1 / 0 arms*: the plain assignment into a
  local of an ENUM type (func_002C7B50).
- *[regs] Two values swapped, a mode tested again in a sub-block, regwhatif: number the mode before the base*: the mode passed
  to an inline, local and parameter of DIFFERENT types (`const int` into `int`) (func_001941E0).
- *[order] `lui at; ori at; addu v0, a0, at` for a returned element address, the stores to it with `lui` + offset each*: the
  returned index has another type than the stores', `tbl[(u32)i]` (func_00191570).
- *[regs] Long-lived floats in rotated f-registers and two nops too many before an `abs.s` compare*: the unit's `abs.s` inline
  must be `__volatile__` (func_001957B0, func_0024AAE0).
- *[code] An unrolled constant loop in which every copy computes its own index with a `mult`*: unrolled in the source:
  `init(i); init(i + 1); ..; i += 5;` in a do-while, an enum counter, the body an inline with a u32 parameter (func_001C6870).
- *[regs] Three pointers of a loop in rotated registers, their `addiu`s in the right order*: declare them without an
  initialiser and permute the declarations: declaration = register, assignment = place (func_001CB770).
- *[code] A table load and a float computation done before a store, ours substitutes them past it*: the computed value in a
  `const int` local, on the final value, not on the load (func_0024DB00; no `opt_propagation off` needed).
- *[order] `mtc1 zero` of a compare `h == 0.0f` above the loads and the root in ours*: the root's argument in a local of its
  own, `q = x * x + z * z; h = root(q);` (func_00114840).
- *[flow] A member loaded only after the first half of an `||` (`bc1t; nop; lwc1`) and kept*: assign it inside the condition,
  `r <= 0.0f || d < (n = o->f20)` (func_00114840).
- *[regs] Packet tags built by an inline, tag word and packet pointer swapped*: the `| 0x30000000` belongs inside the helper,
  `ref(cnt, addr)` (func_0014F880).
- *[flow] A padding nop in front of a label right after a loop's `return 0;` arm*: the loop tests the next element before the
  step: `for (b = first; ; b = b->next) { ..; if (b->next == 0) return 0; }` (func_00102BA0).
- *[order] `subu v0, v0, a0; jal f; daddu a1, v0`, ours `subu a1` in the delay slot*: the function returns that value, also
  when no caller looks at it (func_00102FF0).
- *[order] The `lui; ori` of a division's magic constant a slot early or late*: a flag's `x = 0` stands between the quotient
  and its test: set it before the quotient (func_001DBC10).
- *[order] `b->flags |= bit; GLOBAL = b;` with the global's store scheduled above the `or`*: b computed as `&TABLE[k]` is
  known to stay in TABLE: read it back from memory, `a->link = &TABLE[k]; b = a->link;` (func_001D5740).
- *[order] A call's `addiu a1, s1, K` two places after `addiu a0, s0, K2`, the original a1 first*: the second address added as
  an int, `(void *)((int)img + K)` (func_001AF1F0).
- *[regs] Every register one step down in the entry and the first loop*: the short locals declared before the pointers and the
  loaded bytes, then the entry's assignments permuted (func_002B5960).
- *[code] `daddu v1, zero, zero; sll a2, v1, 2; addu` for the start of a reduced pointer*: `i = sum = 0;`, the counter
  outermost (func_002B5960).
- *[order] Four stores of one value in one arm, the original loads the next call's pointer after them*: the value in an int
  local first AND the pointer read after the stores (func_001BF3A0).
- *[regs] A flag `li 1; bc1f; li 0`, then `sltu; xori; beqz`, swapped with the index of its compare*: `b = x >= C; b = !b;` in
  the same variable, the index loaded by a statement of its own (a volatile read) (func_001FCB90).
- *[code] A local array's element read as `addiu v1, a0, 0x70; lw v1, 0(v1)`, ours folds the offset*: the address as an
  integer, `*(u32 *)(u32)&idx[i]` (func_0033B6D0).
- *[order] A store into a `.bss` object that sinks below stores through unknown pointers*: the object is a function-local
  static: `extern const T D_X;` and the store through a cast (func_00150080).
- *[order] A table read's index scaled before a loop's start values, the original after them*: the loop's pointer assigned
  before the statement that reads the table, the record through a pointer local (func_001E4150).
- *[code] `addiu -N; sltiu at, M; beqz` for a range of ids*: a chain `== a || == b`; negated: the chain in an inline
  (func_001E4370, func_001E9A80).
- *[order] Template vector copies that match only with a later load hoisted above them*: a constant call argument in a local
  declared first, `int bone = 0x15;` (func_001E3580).
- *[regs] A loop counter above the compiler-made pointer of `o->w[i]`, call results kept across calls*: no locals for the
  results: nest the calls in the argument list, then declare the counter first (func_00168AD0).
- *[code] An unrolled struct copy `a[m] = a[m - 1]` that steps one pointer per copy, the original one or two*: each element
  through an inline that returns its address, `*get(p, m) = *get(p, m - 1)` (func_0022BEA0).
- *[code] Hundreds of `lui / lbu / lui / sb`, bit fields one at a time and small copy loops between two globals*: ONE struct
  assignment `A = B;` of two externs of the struct type; through a cast it is one block copy (func_0028AFD0, func_0028C210).
- *[calls] A call with no `a0` set although the callee takes the character*: the source calls it without an argument, `int
  f(); f()` (func_0024AAE0).
- *[code] `slti at, v0, 6; bnez at`, ours `slti v0, v0, 6; bnez v0`*: `x > 5`, not `x >= 6` (func_0024AAE0).
- *[code] A float constant's bits through `dsll32; dsra32` before the loop that stores them*: a float local with an
  initialiser stored through the read-back, `f32 s = 1.0f; w[0] = *(u32 *)&s;` (func_00217F50).
- *[regs] All registers of a function with two loops rotated by one, one value of ours is two in the original*: a second
  counter for the second loop (func_00217F50).
- *[regs] Two load temporaries of one block in v0 / v1 the other way round, every named local propagated away*: one variable
  with two definitions that reach a common later use, a dead test `if (v) { v = 0; }` behind the join and `#pragma
  opt_dead_assignments off`; the last resort (func_002391A0).
