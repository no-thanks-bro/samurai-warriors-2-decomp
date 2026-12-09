/* func_001E73A0 (0x1E73A0, 0x6E0) -- PARKED, batch 145: best 96.6% (18 bad, comp 438 vs orig 438).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E73A0.c --short
   Model k's animation step by t: the body animation (MdlObj20 at E2_SET->f04 + k * 0x20) to
   its time f10[k] + t, the blend tables (E2_SET->f08[k], three groups) to f14[k] + t, each
   clamped to 0..length - 1 (func_0014DD70 / func_0014E390); func_0014DA90; when bit 0x40 of
   f24[k] the block at f208 + 0x460 is cleared; bit 4 of the flags byte 0x20C; then every part
   of the current table that is set, has bit 1 of fF and is a ModelInst2 (fC) with an
   animation (f4) runs the same step from its own time f8.
   What decided it (12 runs + the pragma sweep):
   - the loop is batch 141's guard / end two-spelling loop (e2_tblr guard, E2_TBL end test)
     with e2_f2b, e2_fcm and `(e2_hase(k, i, e) ? e->fC : 0) ? e->f4 : 0` - it matched at once;
   - the clamp as ONE asm statement with both instructions (`max.s %0, %1, %2` +
     `min.s %0, %0, %3`, operands x, 0.0f, n): the 0..n bound is converted before the max.s
     (two one-instruction inlines put the max.s before the conversion: 88.9% -> 93.2%);
   - block 2's time into `x` before the call of func_00147FA0, then `x = e2_clamp(x, ...)`;
   - the first valid test written out with the model local, `(k < E2_SET->n ? m != NULL : 0)`
     (e2_valid / E2_VALID / e2_valid2 swap m and o between s4 and s3: 93.2% -> 96.6%).
   Residual (not looked at after the last run; at 93.2% it was): block 2's clamp - the
   original has `mtc1 $zero, $f1` right before the max.s with no nop and the bound in f0 (ours
   a nop, the bound in f1); the nop shifts the loop's 8-byte aligned labels by one word.
   Tried without effect: the zero by its own asm before the clamp (`mtc1 zero, %0` - still a
   nop), `__volatile__`, the operand order x, n, 0.0f, a zero local, an `int j` loop of the
   three func_0014E390 calls (worse), o declared first, every pragma of
   tools/pragma_variants.py.
   NOT tried yet (the next run): the zero INSIDE the one clamp asm, e.g.
   `"mtc1 zero, %1\n" "max.s %0, %2, %1\n" "min.s %0, %0, %3" : "=f"(r), "=f"(z) : "f"(x), "f"(n)`
   - three runs meant to test it failed with "illegal operand" only because their strings
   had a `\n` in the middle of one literal (MWCC's asm wants one literal per instruction, each
   ending in `\n`, as vu0.h writes them); `mtc1 zero, %0` compiles (`$zero` / `$0` were only
   tried inside such a string). */
typedef struct {
    u32 f0;             /* 0x00 */
    u32 f4;             /* 0x04 number of channels */
    u32 f8;             /* 0x08 length */
} E2KeyH;
typedef struct {
    E2KeyH *f0;         /* 0x00 */
    u8 pad04[0x1C];
} E2Anm;
void func_0014DD70(E2Mi *m, E2Anm *a, f32 t);                       /* tu_00147B30 */
void func_0014E390(E2Mi *m, void *a, E2O10 *o, int k, f32 t);       /* tu_00147B30 */
u32 func_00147FA0(E2O10 *o);                                        /* tu_00147B30 */
void func_0014DA90(E2Mi *m);                                        /* tu_00147B30 */
void func_0014D760(E2Mi *m, int flag);                              /* tu_00147B30 */
/* x clamped to 0..n: max.s and min.s in one asm statement */
static inline f32 e2_clamp(f32 x, f32 n) {
    f32 r;
    __asm__("max.s %0, %1, %2\n"
            "min.s %0, %0, %3" : "=f"(r) : "f"(x), "f"(0.0f), "f"(n));
    return r;
}
/* part j of model k is set and is a ModelInst2 (fC) */
static inline int e2_fcm(u16 k, u16 j) {
    return e2_hasm(k, j) ? E2_TBL(k)->p[j].fC : 0;
}
//@ func_001E73A0 0x1E73A0
//== best
void func_001E73A0(u16 k, f32 t) {
    E2Mi *m = E2_SET->f00[k];
    u16 i;
    if ((k < E2_SET->n ? m != NULL : 0) ? ((MdlObj20 *)E2_SET->f04)[k].f0 != 0 : 0) {
        func_0014DD70(m, &((E2Anm *)E2_SET->f04)[k], e2_clamp(t + E2_SET->f10[k], ((E2Anm *)E2_SET->f04)[k].f0->f8 - 1));
    }
    if (e2_valid(k) ? E2_SET->f08[k].f0 != 0 : 0) {
        f32 x = t + ((f32 *)E2_SET->f14)[k];
        E2O10 *o = &E2_SET->f08[k];
        x = e2_clamp(x, func_00147FA0(o) - 1);
        func_0014E390(m, (void *)E2_SET->f0C[k], o, 0, x);
        func_0014E390(m, (void *)E2_SET->f0C[k], o, 1, x);
        func_0014E390(m, (void *)E2_SET->f0C[k], o, 2, x);
    }
    func_0014DA90(m);
    if (E2_SET->f24[k] & 0x40) {
        u8 *q = (u8 *)m->f208 + 0x460;
        func_00118BC0(q + 0x20, 0x40);
        *(f32 *)(q + 0x5C) = 1.0f;
    }
    m->b4 = 1;
    func_0014D760(m, func_001E2F60(E2_SET->f18[k]));
    i = 0;
    if (i < e2_tblr(k)->n) {
        do {
            if (e2_f2b(k, i)) {
                if (e2_fcm(k, i)) {
                    E2TEnt *e = &E2_TBL(k)->p[i];
                    if ((e2_hase(k, i, e) ? e->fC : 0) ? e->f4 : 0) {
                        E2Anm *a = (E2Anm *)e->f4;
                        func_0014DD70(e->f0, a, e2_clamp(*(f32 *)&e->f8 + t, a->f0->f8 - 1));
                    }
                    func_0014DA90(e->f0);
                    func_0014D760(e->f0, 3);
                }
            }
            i++;
        } while (i < E2_TBL(k)->n);
    }
}
