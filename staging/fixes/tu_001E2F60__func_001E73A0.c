/* func_001E73A0 (tu_001E2F60, 0x6E0): moves model k's body animation, its three blend groups and
   the animations of its attached parts on by t, each time clamped to 0 .. length - 1.

   MATCH (batch 314 Part A, 438 / 438). What decided it: the clamp's max.s and min.s in one asm
   statement between VU0_NR and VU0_RE (psp_clamp's form, src/PartsSugo6.c); without noreorder
   96.6% (a nop after block 2's `mtc1 zero`, the bound in f1). Before that (batch 145): the
   guard / end two-spelling loop, block 2's time in `x` before the call of func_00147FA0, the first
   valid test written out with the model local.
   Linkage: global (as the unit declares it). */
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
/* x clamped to 0..n: max.s and min.s in one asm statement (noreorder, as vu0.h's blocks) */
static inline f32 e2_clamp(f32 x, f32 n) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(x), "f"(0.0f), "f"(n));
    return r;
}
/* part j of model k is set and is a ModelInst2 (fC) */
static inline int e2_fcm(u16 k, u16 j) {
    return e2_hasm(k, j) ? E2_TBL(k)->p[j].fC : 0;
}
//@ func_001E73A0 0x1E73A0
//== fix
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
