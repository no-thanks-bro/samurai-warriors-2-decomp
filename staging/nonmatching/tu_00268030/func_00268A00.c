/* func_00268A00 (tu_00268030, 0x6B0, FPU): PARKED by batch 214 after 8 runs (+ one
   pragma_variants run, core set: nothing above 63.5%). A --variants file against
   staging/tu_00268030.c (later src/tu_00268030.c); the unit's other four functions match
   (docs/notes/batch214.md).

   Best: "best" 63.5% - the instruction stream is right but for 4 instructions (421 of 425) and
   the s-register colours. What is wrong:
   - the colours of the four values live across calls: the original has the record pointer in
     s0, the part p in s1, l (later x) in s2 and lw in s3; ours r s3, p s0, l s2, lw / x s1. By
     the guide's numbering rules (section 6, batch 97 / 102 blocks) the original numbers r LAST
     and p after l and lw: r is not a plain `T268Rec *const r` there (ours numbers that first);
     the global form (`D_00583488.x`, no r) folds every access into %lo (51%);
   - the unrolled clearing loop (x8, MWCC's own) keeps a second pointer (`addiu a0, a1, 0x280`
     early, `daddu a1, a0` in the delay slot) where ours adds in the delay slot.
   Tried (no change in colours): declaration orders, the float lines before / after the q[11]
   stores (before is right: the loads of f6 / f4 come before the stores), l / lw order, x as a
   separate variable or as l again, p / o defined after the float lines, const p.
   Leads: r as a later web (a second definition of the record pointer), p as a copied local
   (passed straight to func_001AA340 as `(u64 *)p`). */
//@ func_00268A00 0x268a00
//== best
void func_00268A00(void) {
    T268Rec *const r = &D_00583488;
    T268Part *p;
    CpObj *o;
    QVec v;
    u32 out;
    int f;
    int n;
    int i;
    int x;
    int l;
    int lw;
    f32 m;
    f32 sc;
    f32 w;
    f32 s;
    if (r->f0 == 0) {
        func_00268030();
        return;
    }
    f = SPR(int, 0x150);
    p = &D_005833E0[f]->part;
    o = &D_00583100.cp[f];
    if (r->f4 < r->f6) {
        r->f6--;
    }
    m = (f32)r->f8;
    sc = m / 1000.0f;
    w = 300.0f * sc;
    lw = (int)w;
    l = (int)(w * (f32)r->f6 / m);
    s = sc * ((f32)r->f4 / m);
    p->q[11].xyz0 = T268_XYZ(T268_X(0x11), T268_Y2(0x19));
    p->q[11].xyz1 = T268_XYZ(T268_X(0x49), T268_Y2(0x51));
    o->f150 = T268_XYZ(T268_X(0x13), T268_Y2(0x16));
    o->f160 = T268_XYZ(T268_X(0x40), T268_Y2(0x4F));

    func_001AF1F0(o, r->fF, 1);
    p->q[8].xyz0 = T268_XYZ(T268_X(0x2D), T268_Y2(0x23));
    p->q[8].xyz1 = T268_XYZ(T268_X(0x45), T268_Y2(0x31));
    p->q[9].xyz0 = T268_XYZ(T268_X(0x45), T268_Y2(0x23));
    p->q[9].xyz1 = T268_XYZ(T268_X(lw + 0x45), T268_Y2(0x31));
    p->q[10].xyz0 = T268_XYZ(T268_X(lw + 0x45), T268_Y2(0x23));
    p->q[10].xyz1 = T268_XYZ(T268_X(lw + 0x65), T268_Y2(0x31));
    p->q[5].xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    p->q[5].xyz1 = T268_XYZ(T268_X(lw + 0x43), T268_Y2(0x2E));
    p->q[7].xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    p->q[7].xyz1 = T268_XYZ(T268_X((int)(300.0f * s) + 0x43), T268_Y2(0x2E));
    if (r->fE == 1) {
        p->q[7].rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x4E, 0x3F800000);
    } else if (r->fE == 2) {
        p->q[7].rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0xC0, 0x4E, 0x4E, 0x3F800000);
    }
    p->q[6].xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    p->q[6].xyz1 = T268_XYZ(T268_X(l + 0x43), T268_Y2(0x2E));
    if (r->fE == 1) {
        p->q[6].rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x28, 0x3F800000);
    } else if (r->fE == 2) {
        p->q[6].rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0xC0, 0x4E, 0x28, 0x3F800000);
    }
    v.x = 72.0f;
    v.y = 46.0f;
    v.w = 0.0f;
    v.z = 0.0f;
    x = 0;
    n = func_001B04F0(p->q[2].hdr, D_004E2FBE[r->fE], &v, 5, 0x80, 1, &out, 16.0f, 16.0f);
    for (i = n; i < 1; i++) {
        p->q[i + 2].xyz0 = 0;
        p->q[i + 2].xyz1 = 0;
    }
    x += out + 0x10;
    v.x = (f32)(x + 0x48);
    n = func_001AFF60(p->q[3].hdr, r->fA, r->fC, &v.x, 5, 0x80, 1, &out, 16.0f, 16.0f);
    for (i = n; i < 2; i++) {
        p->q[i + 3].xyz0 = 0;
        p->q[i + 3].xyz1 = 0;
    }
    func_001AA340(p->q[0].hdr, 0x37, 0x2B, 0, x + out + 0x26, 0x18, 0x80, 1, 1);
    r->f0--;
}
