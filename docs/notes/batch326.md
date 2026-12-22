# Batch 326 - study: fast lane, 24 parked functions in 11 units (harness-only)

## Part A

**Summary.** The save-copy family of tu_001A1EB0, func_001A6FD0, func_001A72A0 and func_001A7580: all three **MATCH**
(2464 bytes; were 97.8 / 98.3 / 98.4%, open since batch 165). Three fix files, one small type edit outside the functions.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001A6FD0 | 0x1A6FD0 | 0x2D0 | 12 (about 350 versions, two pragma sweeps, one of them not finished) | the byte arrays are arrays of a 1-byte struct (in the types, not by a cast), the source through an inline |
| func_001A72A0 | 0x1A72A0 | 0x2D0 | 1 | the same, the inline on the left side |
| func_001A7580 | 0x1A7580 | 0x400 | 1 | the same |

### The type edit (once, before the fix files go in)

`T1ABuf.a` and `T1AGs.f25AA` (nothing in the unit uses them but these three functions) become `T1AByte [0x801]`, with
`typedef struct { u8 v; } T1AByte;` above `T1ABuf`. In Git Bash, from the repo root:

```sh
sed -i -e 's|^/\* the save copy at 0x3080|/* a byte that is copied as a record (func_001A6FD0) */\ntypedef struct {\n    u8 v;\n} T1AByte; /* 0x1 */\n\n&|' -e 's|    u8 a\[0x801\];        |    T1AByte a[0x801];   |' -e 's|    u8 f25AA\[0x801\];            |    T1AByte f25AA[0x801];       |' src/tu_001A1EB0.c
```

Without it the fix files do not compile (T1AByte is undefined).
Check: that command on a copy of the live unit (`scratch_b326/uT.c`), then
`tools/check_fixes.py --unit-file scratch_b326/uT.c staging/fixes/tu_001A1EB0__func_001A{6FD0,72A0,7580}.c` ->
`MATCH 180/180`, `MATCH 180/180`, `MATCH 255/255`, `unit tu_001A1EB0: 56/56 MATCH`, data as before.
With --apply the tool needs the edit in `src/` first. All three stay global (nothing about their linkage was looked at).

### How it was found

- The last difference was the numbering in the unrolled loop's one-element remainder: the original numbers the destination's
  address before the byte. Batch 165 saw that a 1-byte struct copy does that, but its main loop then steps a second pointer.
- That second pointer came from the **cast**, not from the struct copy: `((T *)b)->a[i]` and `((S1 *)b->a)[i]` step the destination
  even with a plain `s8` element, `b->a[i]` with the member's own type does not.
- The other half: `GS->f25AA[i]` directly gives `addiu t, i, 0x25AA; addu; lbu 0(t)` in the remainder (93.4%); through an inline
  that returns `&GS->f25AA[i]` (or a local `sp = (S1 *)GS + i`) it is the original's `addu t, GS, i; lbu 0x25AA(t)`.
- On func_001A6FD0: member access `.v` on both sides (a scalar copy) 97.8%; the inline on the destination too 99.4%.

### Idioms

- `[regs]` in the remainder of an unrolled byte loop (`b[i] = a[i]`), the destination's address numbered before the byte ->
  the element is a 1-byte struct, copied as a struct, declared so in the block's own type (closes batch 165's open class).
- `[code]` an unrolled copy loop steps a second pointer for a side the original addresses as `base + i` -> look for a cast on
  that side (`((T *)b)->a[i]`, `((S *)b->a)[i]`): change the member's type in the struct instead.
- `[code]` `addiu t, i, OFF; addu t, BASE, t; lbu 0(t)` for the original's `addu t, BASE, i; lbu OFF(t)`, BASE a global seen
  through a cast macro -> an inline that returns the element's address, `*get(i)`.

### Leads for others

- Any parked copy or compare loop whose residual is an extra stepped pointer: test the member's real type before the cast
  (cheap: a copy of the unit with the type changed, `mwcc_try.py <copy> --variants`).

### For the next review

- Nothing to decide. `docs/guide/idioms.md` (batch 165's entry) calls this class open: it is solved.

## Part B

**Summary.** tu_001A1EB0: func_001A50E0 **MATCH** (static func_001A4990), func_001A3FA0 **MATCH** (the search in the loop body). func_001A52A0 was matched by batch 311 before this part started.

| function | address | size | runs | what made it match |
| --- | --- | --- | --- | --- |
| func_001A50E0 | 0x1A50E0 | 0x180 | 1 | func_001A4990 (its last callee) static: it never writes v0 |
| func_001A4990 | 0x1A4990 | 0x60 | 1 | already C; only `static` (fix file goes in with func_001A50E0's) |
| func_001A3FA0 | 0x1A3FA0 | 0x2B0 | 6 (about 850 versions) | the search's result a real local declared before row; row kept a real local by `q = (u8 *)row` |

Check: `tools/check_fixes.py staging/fixes/tu_001A1EB0__func_001A50E0.c staging/fixes/tu_001A1EB0__func_001A4990.c` ->
MATCH 94/94, MATCH 22/22, `unit tu_001A1EB0: 57/57 MATCH, data OK` (with Part A's three functions in the unit).

### Idioms (Part B)

- `[order]` / `[regs]` a tail of stores **before a call** whose luis avoid v0 (v1 / a0) while the argument is set last -> the
  callees behind the tail are `static` and never write v0, so v0 stays live to the void function's end. Closes the open
  entry "A tail of stores before a call whose luis take v0 / v1".
- `[regs]` a loop-invariant base (`la` hoisted) and a pointer local built from it in each other's registers; regwhatif wants the
  pointer numbered before the base -> the pointer must stay a real local: give it a second name through a **same-type cast**,
  `q = (u8 *)row;`, used later. `q = row;` without the cast is folded (95.3%), an int / other pointer type for row does it too.
- After that the search result has to be numbered before the pointer: an inline's result is numbered after every local of the
  caller -> write the inline out in the caller with a result local declared first (`r = i; goto done;`; the arms' `b; nop` stay).
