# Batch 225 (real build): the open units' leftovers

## Summary

(in progress — the parts committed so far)

- **Field** func_0018E700 (0x370) MATCH — the two ideas of its parked header plus one
  statement order (3 runs); now `static`.
- **effect** func_001D1740 (0x330) MATCH — guide §6 "Loop pragmas as plain C" (B) on its last
  loop (1 run); now `static`.
- **effect** func_001D1480 (0x2C0, untried) MATCH in 6 runs; func_001CAC20 (0x310) and
  func_001C99C0 (0x370, VU0) MATCH at the first compile (written from their C twins
  func_001C9DC0 / func_001C9FE0); both now `static`.

## Per function

| function | size | runs | what made it match |
| --- | --- | --- | --- |
| Field func_0018E700 | 0x370 | 3 | header idea 1 (`t` declared before `m`: the stack slots), idea 2 (`if (a == NULL \|\| b == NULL) return;`), and in the `k >= 4` arm the load `t.w = *(u16 *)m;` written **before** `k = (k + 4) & 7;` (the two values had swapped registers) |
| effect func_001D1740 | 0x330 | 1 | last loop: `u32 i` with `&D_0057E7D0[(int)i]` — the index's signedness conversion stops strength reduction for that one access (rule (B)); the header had tried u32 / int / u16 / u8 counters, pointer and integer-address forms, inlines, but not the conversion |
| effect func_001D1480 | 0x2C0 | 6 | see below |
| effect func_001CAC20 | 0x310 | 1 | the FxNodeB step, written after func_001C9DC0 (the FxNodeA step): `r` left unset when neither 0x800000 nor 0x400000 is set (the original has no store either) |
| effect func_001C99C0 | 0x370 | 1 | the FxNodeA spawn, written after func_001C9FE0; the view matrix as `(Mat *)h->f50[SPR(int, 0x150)].m` (FX_VM is defined further down); `FxDef` got `int f0; u32 f4;` (were pad) |

### func_001D1480 (the D-list draw of an effect header)

Called by tu_00257480.c and tu_002F3C20.c (local prototypes `(u32 *, <own type> *, int, f32)`;
the definition is `u32 *func_001D1480(u32 *p, FxHdr *h, u32 a, f32 f)`). Three things decided it:

1. **The "next record differs" flag** is `ok = X || Y; ok = ok || Z;` where each operand is an
   inline `static inline u32 fx_neu(int a, int b) { return a != b; }`. The original normalises
   every operand twice (`xor; sltu; sltu; bnez`, and `sltu s0, zero, v0` at the join). With a
   plain `!=`, an `int`-returning inline, `(a != b) != 0`, an if/return inline or a
   two-definition local MWCC folds the second `sltu` (93.6%); an inline returning **u32, s16,
   u64 or long** keeps it (MATCH). New idiom (guide §6).
2. **The texture height goes to func_001D2700's `int h` unconverted** (`daddu t3, v0, zero`),
   while func_001D2970 (same file, later) sign-extends the same call's result (`dsll32; dsra32`
   — the file's `u64 func_001072F0(void *)`). A block-scope `int func_001072F0(void *);` inside
   func_001D1480 gives the first; the file-scope u64 prototype stays after it (MWCC accepts the
   two; a file-scope `int` copy is "redeclared"). Changing func_001D2700's `h` to `u64` instead
   breaks func_001D2700 (73.7%: h also goes to func_001D1FD0).
3. Registers: the loop-block declarations in the order `n, fl, t, ok` (ok = s0, t = s1, fl = s2
   as in the original — the later-declared gets the lower register); `int nf = n->f270;` as a
   local of the else-arm (the original loads it before the first compare).

## The const-table lever (item step 1, third part)

Grep of the parked headers (outside the study 232 members and the units 228 / 230 read) for a
table load inside a loop / hoisted: two candidates with a `.rodata` table extern —
PartsSugo6 func_0029C020 (D_0038C9F0) and tu_001A1EB0 func_001A63F0 (D_00378680). Both
tried with the table `const` in a scratch copy of `include/` (`mwcc_try.py -I`):
func_001A63F0 unchanged (71.5%); PartsSugo6.c does not compile with a const D_0038C9F0
(another function assigns it to a non-const pointer) — not pursued, both are ~72% with
structure residuals the const view cannot reach. No other header names such a load.
