/* func_001E5D60 (0x1E5D60, 0x2B0) -- PARKED, batch 133: best 89.5% (version b294c, batch 294 Part C: 21 bad, comp 171 vs
   orig 171); 88.9% `best` (batch 133: 22 bad).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E5D60.c --short
   Script command: takes a free link (func_001E31A0), reads its model id (fC) and a second id;
   when the second model exists with kind 0x3C and the link's model exists, binds the link to
   the second id's slot (f8 = func_001E2FB0(id)), marks it used, resets both models
   (func_001E73A0), joins the two link objects between bone 0x15 of the first model and bone
   0x11 of the second (func_0034A040) and copies each object's f10 vectors into f14.
   Decided (8 runs, the cap): the three tests as ONE early return `if (!A || p == NULL || !B)
   return;` (the last operand gives `bnez; nop; b epilogue+4; ld ra`, the others branch to the
   epilogue); A with the macro E2_VALID and B with the inline e2_valid2 (the original reloads n
   for B but keeps the record address - two inlines or two macros CSE n); the copy loops through
   an inline wrapper of vu0CopyVector (computes f14 before f10, as the original; the call in the
   body, a block macro, `+ i` and a pointer local compute f10 first); the first bone matrix in a
   block local before the func_0034A040 call (54 -> 35 bad) and e2_arg with s->f0C read into a
   local before the call (e2_arg3 below; 35 -> 22 bad): these two gave the original's s0 = p /
   s1 = s (ours were swapped in every other form - declaration orders, a parameter copy, a
   macro e2_arg changed nothing).
   Residual (22 bad, registers / scheduling inside expressions): in test A the table (f00, f18)
   takes a1 and the index v1 in the original, ours the other way (reversed subscripts
   `id[E2_SET->f00]` changed nothing); in the two E2_SET->f00[..] arguments of func_0014FBE0 the
   original puts the side base in v0 and the offset in a0 and forms the index (sll 2) after the
   record (ours a0 / v0, index before). Next: the two bone-matrix arguments through an inline
   (`e2_bone(k, b)`), or the test A as an inline with the u16 parameter (the `andi` of f18[id]).
   Batch 294 Part C (one run, 12 versions: the index-first / base-first `addu` forms of study
   286 on the three swapped sums): best 89.5% `b294c` - the two func_0014FBE0 arguments as
   base-first byte offsets `*(E2Mi **)((s32)E2_SET->f00 + p->fC * 4)` (the second the same with
   ((E2Slot *)p->f8)->id): the first argument's `addu v0, v0, v1` takes the original's operand
   order (the base / index registers are still swapped). Index-first spellings (`p->fC * 4 +
   (s32)...`, an `s32 off` local): 19 bad but 88.9%; test A's f00 / f18 reads in either byte form:
   87.1-89.5% with one block more ([flow] 21 / 22). The register pair of test A is untouched. */
//@ func_001E5D60 0x1E5D60
void *func_0014FBE0(E2Mi *m, u8 k);
void func_0034A040(E2Obj *a, E2Obj *b, void *m0, void *m1);
static inline void e2_cp(QVec *d, QVec *s) {
    vu0CopyVector(d, s);
}
static inline void e2_arg3(E2Scr *s, void *dst) {
    u8 *a = s->f10++;
    u8 *b = s->f14++;
    u8 *c = s->f0C;
    s->f0C = func_001DE8F0(dst, c, *a, *b);
}
//== b294c
void func_001E5D60(E2Scr *s) {
    int i;
    E2Link *p = func_001E31A0();
    u16 id;
    e2_arg3(s, &p->fC);
    e2_arg3(s, &id);
    if (!(E2_VALID(id) ? E2_SET->f18[id] == 0x3C : 0) || p == NULL || !e2_valid2(p->fC)) {
        return;
    }
    p->f8 = (int)func_001E2FB0(id);
    p->fE = 1;
    p->fF = 0;
    func_001E73A0(p->fC, 0.0f);
    func_001E73A0(((E2Slot *)p->f8)->id, 0.0f);
    {
        void *m0 = func_0014FBE0(*(E2Mi **)((s32)E2_SET->f00 + p->fC * 4), 0x15);
        func_0034A040(p->f0, p->f4, m0, func_0014FBE0(*(E2Mi **)((s32)E2_SET->f00 + ((E2Slot *)p->f8)->id * 4), 0x11));
    }
    for (i = 0; i < p->f0->f1C; i++) {
        e2_cp(&p->f0->f14[i], &p->f0->f10[i]);
    }
    for (i = 0; i < p->f4->f1C; i++) {
        e2_cp(&p->f4->f14[i], &p->f4->f10[i]);
    }
    func_001E3900();
}
//== best
void func_001E5D60(E2Scr *s) {
    int i;
    E2Link *p = func_001E31A0();
    u16 id;
    e2_arg3(s, &p->fC);
    e2_arg3(s, &id);
    if (!(E2_VALID(id) ? E2_SET->f18[id] == 0x3C : 0) || p == NULL || !e2_valid2(p->fC)) {
        return;
    }
    p->f8 = (int)func_001E2FB0(id);
    p->fE = 1;
    p->fF = 0;
    func_001E73A0(p->fC, 0.0f);
    func_001E73A0(((E2Slot *)p->f8)->id, 0.0f);
    {
        void *m0 = func_0014FBE0(E2_SET->f00[p->fC], 0x15);
        func_0034A040(p->f0, p->f4, m0, func_0014FBE0(E2_SET->f00[((E2Slot *)p->f8)->id], 0x11));
    }
    for (i = 0; i < p->f0->f1C; i++) {
        e2_cp(&p->f0->f14[i], &p->f0->f10[i]);
    }
    for (i = 0; i < p->f4->f1C; i++) {
        e2_cp(&p->f4->f14[i], &p->f4->f10[i]);
    }
    func_001E3900();
}
