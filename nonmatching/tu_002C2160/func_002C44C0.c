/* func_002C44C0 (0x2C44C0, 0x380) -- PARKED, batch 188: best 97.3% against the unit since batch 215 (12 bad,
   221 insns, same count), was 94.6%: the unit declares `extern const T2C2Pos D_0038E800[8];` now
   (study 216 rule 1, docs/notes/batch216.md) - the call argument set-up residual (3) below is gone.
   Left (batch 215, 2 runs / 38 versions on func_002C44C0, nothing above 97.3%): (1) `daddu t1,
   zero, zero` (i = 0) one slot before `sq s4` (orig after it); (2) the template copy's word-3
   `lwc1` one slot before `lui %hi(D_0036D080)` and `addiu v1, sp, 0xA0` before `swc1 f1, 0xEC`
   (orig: the other way round) - scheduler ties. Tried in batch 215: the copy as `t = D`, `*(T *)&D`
   (95.0%), `*&D`, through a pointer local (88.2%); three declaration orders; one `f32 l` for the
   three divisions (18%, another loop); the first loop as do-while; a separate j for the second
   loop (88.2%); the template as a union with a u32 view. Same forms for func_002C4840.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - two need one colour: r119 and
   r120 both need v1; FPR r36 split too. */
/* (batch 188 header) func_002C44C0 (0x2C44C0, 0x380) -- PARKED, batch 188: best 94.6% (24 bad, 221 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants nonmatching/tu_002C2160/func_002C44C0.c --short
   Diff class: scheduling only (every instruction present; three places are ordered differently).
   The first of the two bar pages of the result screen (its twin func_002C4840 differs only in
   the template D_0036D0A0 and the y 0x9E of the total's bar): copies the nine-word .data template
   D_0036D070 (eight u32 limits) to the stack, then for the eight values r0 = a / limit, r1 =
   b / limit, r2 = (b - a) / limit (u32 -> float with the bltz / +2^32 fix-up), draws the total's
   bar (func_001ADFA0, b->f4 / 99999.0f), runs the blink func_0030C1B0(&W.b0) and draws the eight
   bars func_001AE8F0 at the .rodata positions D_0038E800 (12-byte rows) with colour rows
   min(i + 5, 9) and min(i + 11, 15).
   What decided the shape: the template as a struct of floats (element copy lwc1 / swc1; u32
   members give lw / sw, an array lq / sq), declared without an initialiser and assigned in
   front of the loop (with `T t = D;` the copy is interleaved differently, 90.0%);
   `#pragma opt_returnloopdepthinstatementvalue on` (frame 0x110 and s5 instead of 0x100 / s4:
   without it 69.7%); `c0 > 9` / `c1 > 15` (the slti 0xA / 0x10 forms, 91.9% -> 94.6% with the
   assignment).
   Residual: (1) the prologue puts `daddu t1, zero, zero` (i = 0) after `sq s4` in the original,
   before it here; (2) the template copy loads word 1 (D_0036D074) at once and stores it second,
   here word 3 is loaded early and word 1 waits; (3) the call's argument setup: the original
   interleaves lwc1 f12 / lw a0 / lwc1 f13 / lw a1 / lwc1 f14 and sets a2 / t1 / t2 / the stack
   word last, ours sets them between the float loads.
   Tried (8 runs + the pragma sweep, all at most 94.6%): u32 struct / union with array / casts
   for the template, `T t = D;`, the blink pointer as a const local or not, ternaries for the two
   minimums (68.8%), >= forms, four parameter orders of func_001AE8F0 (floats first: 91.4%),
   u8 for its last int parameters, the 57 settings of tools/pragma_variants.py (none better).
   Next: the template as a union of the float struct and a u32 view, the loop over a pointer to
   the template, or the three divisions through one local `f32 l = limit`. */
//@ func_002C44C0 0x2c44c0
//== best
#pragma push
#pragma opt_returnloopdepthinstatementvalue on
void func_002C44C0(T2C2Lv *a, T2C2Lv *b)
{
    T2C2T9 t;
    f32 r0[8];
    f32 r1[8];
    f32 r2[8];
    int i;
    T2C2Blink *const bl = &W.b0;
    t = D_0036D070;
    for (i = 0; i < 8; i++) {
        r0[i] = (f32)a->f8[i] / (f32)((u32 *)&t)[i];
        r1[i] = (f32)b->f8[i] / (f32)((u32 *)&t)[i];
        r2[i] = (f32)(b->f8[i] - a->f8[i]) / (f32)((u32 *)&t)[i];
    }
    func_001ADFA0(0x124, 0x86, 0, 4, 4, 0x60, 0, (f32)b->f4 / 99999.0f, 0.0f, 1.0f);
    func_0030C1B0(bl);
    for (i = 0; i < 8; i++) {
        int c0 = i + 5;
        int c1;
        if (c0 > 9) {
            c0 = 9;
        }
        c1 = i + 11;
        if (c1 > 15) {
            c1 = 15;
        }
        func_001AE8F0(D_0038E800[i].f0, D_0038E800[i].f4, 0, c0, c1, c1, 0x60, 0, 0x80, bl->f4,
                      r0[i], r2[i], r1[i], 1.0f);
    }
}
#pragma pop
