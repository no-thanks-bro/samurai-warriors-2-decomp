/* func_00218550 (0x218550, 0x6C0, MiniMap) -- PARKED: best 74.2% against src/MiniMap.c as of
   batch 289 Part D (func_00191070 declared `int`, as item 4 below asked: the unit's own
   prototype since func_0021CC70 went in is `int`, the old `u8` clashed).
   Batch 95: then 60.9% (236 bad, comp 423
   73.9% (140 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_propagation off` around the
   function (staging/fixes/MiniMap__func_00218550.c, applied here); the version before it is kept as
   `nopragma`. If it matches one day, keep a comment saying the pragma matched it.
   vs orig 430 insns), 6 runs (template scratch_b95/t550.c, 46 versions). Diff class: CSE /
   register copies and the shape of half 0's distance test; the data flow, the constants, the
   VU0 block (vu0Distance2XZ) and the two XYZ words are right.
   What is left, in the order of size:
   1. Half 0: the original loads p = MN[0].buf[i] from the folded address D_0058DBA0+8
      (lui/addiu, then addu the index), tests MN[0].fl.b0 and does the distance test on folded
      MN[0].f264 / f260 / f244 (dz first, the div between), then goes straight to `bc1t skip`.
      Ours builds p from s0 (m) and the comma form `(t = 50.0f / f244, !(t*t <= ...))` turns into
      a materialised boolean (addiu 1 / daddu 0 / xori / beqz). The form without the comma (half
      1's, below) gave 37-39% in half 0 (the two divides are not merged with the folded MN[0]).
   2. Both halves: the draw block uses a copy of m (half 0: daddu a1,s0 in the delay slot of the
      fl.b0 branch; half 1: daddu a0,s0 before the D_004E2F70 test, and p / the test / the draw
      go through a0). That looks like an inline helper with a MnMap * parameter. Tried (run 6,
      55-58.6%): mn_mark(m or &MN[k], pos, k) with p, the D_004E2F70 & 2 test, the fl.b0 test
      and the draw inside, as `if (!b0 || ...)` or with early returns.
   3. The level byte n: the original recomputes the chara address (the *0xEC multiply) after
      mn_has; ours keeps the product in a1 (CSE). A volatile read, a GameChara * in mn_has,
      the direct / cast view for either read and an inline mn_lv(pl) all kept the CSE.
   4. func_00191070's return is compared without an andi in the original: it returns int, not
      u8 (int gave 60.5% vs 60.9% here: fix it anyway when this is taken up again).
   Half 1's distance test (no comma, via m) and its whole tail match.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants nonmatching/MiniMap/func_00218550.c --short
   What it does: for player 1 (D_004E2DF0[0]) and, in 2-player mode (D_004E2F70[0] & 2),
   player 2 (D_004E2E38[0]): if the chara's item-kind byte 0x27 is set without bit 7, take the
   world x / z of a (func_00191510); if a's map cell (5000 units) is in the map's area f282 and
   a is within 5000 * level of the map centre (f260 / f264), and (when fl.b0) nearer than
   50 / f244 from it, add a 4x4 marker quad at a's map position to the ring f18F0[f27F]
   (32 entries) of the current packet buffer.
   Batch 291 Part B (1 run): the `(f32)` cast on sy inside the 1.1666666f product of both quads' Y
   corners (`1.1666666f * ((f32)sy - 2.0f)` / `(2.0f + (f32)sy)`, the func_0018B1B0 / func_00181470
   cast form) - 74.2%, no change (same bad count); ours already builds 2.0f before 1.1666666f, as
   the original does. */
//@ func_00218550 0x218550
int func_00191070(u8 *c);                   /* tu_00190F10 (asm): the f9 of the cell's record */
#define MN_GS ((GameState *)&D_004DEAB0)
static inline int mn_has(int pl) {
    GameChara *g = &D_004DEAB0.chara[pl];
    u8 x = g->fC5[0x27];
    if (x == 0) {
        return 0;
    }
    return (x & 0x80) == 0;
}
//== best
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

//== nopragma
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
