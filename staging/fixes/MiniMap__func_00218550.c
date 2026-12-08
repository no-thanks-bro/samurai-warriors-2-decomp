/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_00218550 (0x218550, MiniMap) -- NOT A MATCH. Parked attempt: nonmatching/MiniMap/func_00218550.c (variants form, best `best`), plain 60.9% (236 bad).
   opt_propagation off 73.9%, opt_dead_assignments off 68.8%; a second pragma on top of opt_propagation off changes nothing.
   Versions: `fix` = #pragma opt_propagation off; `dead` = #pragma opt_dead_assignments off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants staging/fixes/MiniMap__func_00218550.c
     -> fix   diff   140 bad  comp 433   73.9%  inconsistent: D_0058DBA0
     -> dead  diff   165 bad  comp 423   68.8%  inconsistent: D_004DEAB0,D_0058DBA0
     -> plain diff   236 bad  comp 423   60.9%  inconsistent: D_004DEAB0,D_0058DBA0
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_00218550 0x218550
u8 func_00191070(u8 *c);                    /* tu_00190F10 (asm): the f9 of the cell's record */
#define MN_GS ((GameState *)&D_004DEAB0)
static inline int mn_has(int pl) {
    GameChara *g = &D_004DEAB0.chara[pl];
    u8 x = g->fC5[0x27];
    if (x == 0) {
        return 0;
    }
    return (x & 0x80) == 0;
}
//== fix
#pragma push
#pragma opt_propagation off
void func_00218550(void *a)
{
    u8 c[2];
    f32 pos[2];
    QVec v;
    int n;
    f32 r;
    f32 t;
    f32 sx, sy;
    MnMap *m;
    MnBuf *p;
    MnQuad *q;
    if (mn_has(D_004E2DF0[0])) {
        n = (u8)(MN_GS->chara[D_004E2DF0[0]].fC5[0x27] & ~0x80);
        m = &MN[0];
        func_00191510(pos, a);
        c[0] = (int)pos[0] / 5000;
        c[1] = (int)pos[1] / 5000;
        if (MN[0].f282 == func_00191070(c)) {
            r = 1000.0f * (5.0f * (f32)n);
            r = r * r;
            v.x = m->f260 - pos[0];
            v.y = 0.0f;
            v.z = m->f264 - pos[1];
            v.w = 0.0f;
            if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                p = MN[0].buf[SPR(int, 0x150)];
                if (!MN[0].fl.b0 || (t = 50.0f / MN[0].f244, !(t * t <= (pos[1] - MN[0].f264) * (pos[1] - MN[0].f264) + (pos[0] - MN[0].f260) * (pos[0] - MN[0].f260)))) {
                    sx = m->f250 + pos[0] * m->f244;
                    sy = m->f254 - pos[1] * m->f244;
                    q = &p->f18F0[m->f27F];
                    q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 2.0f) * 16 + 0x7000,
                                             (int)(1.1666666f * (sy - 2.0f)) * 8 + 0x7900, 0xFFFB);
                    q->xyz1 = SCE_GS_SET_XYZ((int)(2.0f + sx) * 16 + 0x7000,
                                             (int)(1.1666666f * (2.0f + sy)) * 8 + 0x7900, 0xFFFB);
                    m->f27F++;
                    m->f27F &= 0x1F;
                }
            }
        }
    }
    if (D_004E2F70[0] & 2) {
        if (mn_has(D_004E2E38[0])) {
            n = (u8)(MN_GS->chara[D_004E2E38[0]].fC5[0x27] & ~0x80);
            m = &MN[1];
            func_00191510(pos, a);
            c[0] = (int)pos[0] / 5000;
            c[1] = (int)pos[1] / 5000;
            if (m->f282 == func_00191070(c)) {
                r = 1000.0f * (5.0f * (f32)n);
                r = r * r;
                v.x = m->f260 - pos[0];
                v.y = 0.0f;
                v.z = m->f264 - pos[1];
                v.w = 0.0f;
                if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                    p = m->buf[SPR(int, 0x150)];
                    if (D_004E2F70[0] & 2) {
                        if (!MN[1].fl.b0 || !((50.0f / m->f244) * (50.0f / m->f244) <= (pos[1] - m->f264) * (pos[1] - m->f264) + (pos[0] - m->f260) * (pos[0] - m->f260))) {
                            sx = m->f250 + pos[0] * m->f244;
                            sy = m->f254 - pos[1] * m->f244;
                            q = &p->f18F0[m->f27F];
                            q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 2.0f) * 16 + 0x7000,
                                                     (int)(1.1666666f * (sy - 2.0f)) * 8 + 0x7900, 0xFFFB);
                            q->xyz1 = SCE_GS_SET_XYZ((int)(2.0f + sx) * 16 + 0x7000,
                                                     (int)(1.1666666f * (2.0f + sy)) * 8 + 0x7900, 0xFFFB);
                            m->f27F++;
                            m->f27F &= 0x1F;
                        }
                    }
                }
            }
        }
    }
}
#pragma pop

//== dead
#pragma push
#pragma opt_dead_assignments off
void func_00218550(void *a)
{
    u8 c[2];
    f32 pos[2];
    QVec v;
    int n;
    f32 r;
    f32 t;
    f32 sx, sy;
    MnMap *m;
    MnBuf *p;
    MnQuad *q;
    if (mn_has(D_004E2DF0[0])) {
        n = (u8)(MN_GS->chara[D_004E2DF0[0]].fC5[0x27] & ~0x80);
        m = &MN[0];
        func_00191510(pos, a);
        c[0] = (int)pos[0] / 5000;
        c[1] = (int)pos[1] / 5000;
        if (MN[0].f282 == func_00191070(c)) {
            r = 1000.0f * (5.0f * (f32)n);
            r = r * r;
            v.x = m->f260 - pos[0];
            v.y = 0.0f;
            v.z = m->f264 - pos[1];
            v.w = 0.0f;
            if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                p = MN[0].buf[SPR(int, 0x150)];
                if (!MN[0].fl.b0 || (t = 50.0f / MN[0].f244, !(t * t <= (pos[1] - MN[0].f264) * (pos[1] - MN[0].f264) + (pos[0] - MN[0].f260) * (pos[0] - MN[0].f260)))) {
                    sx = m->f250 + pos[0] * m->f244;
                    sy = m->f254 - pos[1] * m->f244;
                    q = &p->f18F0[m->f27F];
                    q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 2.0f) * 16 + 0x7000,
                                             (int)(1.1666666f * (sy - 2.0f)) * 8 + 0x7900, 0xFFFB);
                    q->xyz1 = SCE_GS_SET_XYZ((int)(2.0f + sx) * 16 + 0x7000,
                                             (int)(1.1666666f * (2.0f + sy)) * 8 + 0x7900, 0xFFFB);
                    m->f27F++;
                    m->f27F &= 0x1F;
                }
            }
        }
    }
    if (D_004E2F70[0] & 2) {
        if (mn_has(D_004E2E38[0])) {
            n = (u8)(MN_GS->chara[D_004E2E38[0]].fC5[0x27] & ~0x80);
            m = &MN[1];
            func_00191510(pos, a);
            c[0] = (int)pos[0] / 5000;
            c[1] = (int)pos[1] / 5000;
            if (m->f282 == func_00191070(c)) {
                r = 1000.0f * (5.0f * (f32)n);
                r = r * r;
                v.x = m->f260 - pos[0];
                v.y = 0.0f;
                v.z = m->f264 - pos[1];
                v.w = 0.0f;
                if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                    p = m->buf[SPR(int, 0x150)];
                    if (D_004E2F70[0] & 2) {
                        if (!MN[1].fl.b0 || !((50.0f / m->f244) * (50.0f / m->f244) <= (pos[1] - m->f264) * (pos[1] - m->f264) + (pos[0] - m->f260) * (pos[0] - m->f260))) {
                            sx = m->f250 + pos[0] * m->f244;
                            sy = m->f254 - pos[1] * m->f244;
                            q = &p->f18F0[m->f27F];
                            q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 2.0f) * 16 + 0x7000,
                                                     (int)(1.1666666f * (sy - 2.0f)) * 8 + 0x7900, 0xFFFB);
                            q->xyz1 = SCE_GS_SET_XYZ((int)(2.0f + sx) * 16 + 0x7000,
                                                     (int)(1.1666666f * (2.0f + sy)) * 8 + 0x7900, 0xFFFB);
                            m->f27F++;
                            m->f27F &= 0x1F;
                        }
                    }
                }
            }
        }
    }
}
#pragma pop

//== plain
void func_00218550(void *a)
{
    u8 c[2];
    f32 pos[2];
    QVec v;
    int n;
    f32 r;
    f32 t;
    f32 sx, sy;
    MnMap *m;
    MnBuf *p;
    MnQuad *q;
    if (mn_has(D_004E2DF0[0])) {
        n = (u8)(MN_GS->chara[D_004E2DF0[0]].fC5[0x27] & ~0x80);
        m = &MN[0];
        func_00191510(pos, a);
        c[0] = (int)pos[0] / 5000;
        c[1] = (int)pos[1] / 5000;
        if (MN[0].f282 == func_00191070(c)) {
            r = 1000.0f * (5.0f * (f32)n);
            r = r * r;
            v.x = m->f260 - pos[0];
            v.y = 0.0f;
            v.z = m->f264 - pos[1];
            v.w = 0.0f;
            if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                p = MN[0].buf[SPR(int, 0x150)];
                if (!MN[0].fl.b0 || (t = 50.0f / MN[0].f244, !(t * t <= (pos[1] - MN[0].f264) * (pos[1] - MN[0].f264) + (pos[0] - MN[0].f260) * (pos[0] - MN[0].f260)))) {
                    sx = m->f250 + pos[0] * m->f244;
                    sy = m->f254 - pos[1] * m->f244;
                    q = &p->f18F0[m->f27F];
                    q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 2.0f) * 16 + 0x7000,
                                             (int)(1.1666666f * (sy - 2.0f)) * 8 + 0x7900, 0xFFFB);
                    q->xyz1 = SCE_GS_SET_XYZ((int)(2.0f + sx) * 16 + 0x7000,
                                             (int)(1.1666666f * (2.0f + sy)) * 8 + 0x7900, 0xFFFB);
                    m->f27F++;
                    m->f27F &= 0x1F;
                }
            }
        }
    }
    if (D_004E2F70[0] & 2) {
        if (mn_has(D_004E2E38[0])) {
            n = (u8)(MN_GS->chara[D_004E2E38[0]].fC5[0x27] & ~0x80);
            m = &MN[1];
            func_00191510(pos, a);
            c[0] = (int)pos[0] / 5000;
            c[1] = (int)pos[1] / 5000;
            if (m->f282 == func_00191070(c)) {
                r = 1000.0f * (5.0f * (f32)n);
                r = r * r;
                v.x = m->f260 - pos[0];
                v.y = 0.0f;
                v.z = m->f264 - pos[1];
                v.w = 0.0f;
                if (!(r < vu0Distance2XZ(&v, (void *)0x700000C0))) {
                    p = m->buf[SPR(int, 0x150)];
                    if (D_004E2F70[0] & 2) {
                        if (!MN[1].fl.b0 || !((50.0f / m->f244) * (50.0f / m->f244) <= (pos[1] - m->f264) * (pos[1] - m->f264) + (pos[0] - m->f260) * (pos[0] - m->f260))) {
                            sx = m->f250 + pos[0] * m->f244;
                            sy = m->f254 - pos[1] * m->f244;
                            q = &p->f18F0[m->f27F];
                            q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 2.0f) * 16 + 0x7000,
                                                     (int)(1.1666666f * (sy - 2.0f)) * 8 + 0x7900, 0xFFFB);
                            q->xyz1 = SCE_GS_SET_XYZ((int)(2.0f + sx) * 16 + 0x7000,
                                                     (int)(1.1666666f * (2.0f + sy)) * 8 + 0x7900, 0xFFFB);
                            m->f27F++;
                            m->f27F &= 0x1F;
                        }
                    }
                }
            }
        }
    }
}
