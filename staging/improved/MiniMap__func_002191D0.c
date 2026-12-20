/* func_002191D0 (0x2191D0, 0x8D0) -- PARKED, batch 89: best 98.8% (version b294_l, batch 294 Part B, [regs] 7 bad; 96.3% ein_s, batch 290 Part B; batch 89: 93.6%, 46 bad).
   Packet set-up of one buffer of a map (k, on, b): on -> the frame corners (p->f40 / f48, two
   mn_xyz of {396, 32} / {496, 132}, +192 in y for map 1) and the scissor {396, 496, 32, 132}
   (+1 / 0 in the y terms) into p->f2E0; off -> the map corners from f250 / f254 / f248 / f24C
   scaled by f240, the scissor of both packet halves (fl.b3: 496 - 120 * f240 .. 495 and
   32 (+192) .. + 120 * f240; else 0 .. func_00100F80() - 1, 0 .. func_00100F90() - 1), the
   map picture's ST words ((256 - f24C) / 256 and f248 / 256), its XYZ (z 7) and the fan /
   icon refresh (func_00218F10 with r = 0, func_00218C10).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants nonmatching/MiniMap/func_002191D0.c --short
   Exact: everything but the fl.b3 scissor (the on-arm scissor needed the v.z read volatile:
   the original computes its y0 term first).
   Left: the fl.b3 arm's first scissor word: the original computes the y1 term
   (0.5 * (y + 120 * f240) - 1) first, then x0 (496 - w), then y0 (0.5 * y) - which it keeps
   for the second word; ours computes y0 first and y1 last (same instructions, other order and
   FPRs). Tried (6 runs): y / w locals in both orders, no locals, x0 / y1 locals, the word
   written by hand in two orders, a float-argument inline (mn_sc), volatile reads of f240 in
   each term, dy as ?:.
   Batch 290 Part B (the GS-word form, 1 run of 16): best 96.3% [order], version ein_s (put in by
   batch 269 Part C) - both fl.b3 scissor words with the y1 term as an s64 local e assigned first
   and `| e` last in the word (the same two statements for f18E0; `s64 e;` in the block; u64 the
   same): y1's chain moves up, but y0 is still computed before it and the last or keeps e as rs
   (orig: accumulated | y1). e plus f = the other three terms (`f | e`): 96.3% [code], one nop
   short; f assigned before e: 92.3%; the form on the first word only: 93.4%. Lead: y1, x0, y0 into
   three locals in the original's order.
   Batch 294 Part B (3 forms, 37 versions; pcode dumps of tools/regwhatif.py --keep): best 98.8%
   [regs], version b294_l - every fl.b3 term in its own int local, ONE definition each and
   distinct locals per word (y1a, x0a, y0 for f2E0; y1b, x0b for f18E0, y0 shared), the words
   SCE_GS_SET_SCISSOR(x0a, 495, y0, y1a) / (x0b, 495, y0, y1b). Why: MWCC's IR substitutes a
   local's definition into its use when a later definition kills it (so the old y1 / x0 / e
   locals of word 1 moved into the word's tree), and it puts each common subexpression (y0's
   chain, shared by both words) as a temp at the top of the statement - so y0 came first. A
   definition that is the last one of its local stays in place: y1a, x0a, y0 are now computed
   in the original's order and the schedule is exact. Left (7 bad, regwhatif: the graph
   differs): the last or of both words takes y1 << 48 as rs (orig: accumulated | y1) and y0's
   sext / << 32 share a3 (orig a0 / a3). The same locals with the word written by hand: no
   change; the first three terms in an s64 / u64 local f (one or two, `f | (u64)y1a << 48`,
   `f | g` with g = y1a << 48, f from the macro with 0): 95.9% [code], two nops short; one
   y1 / x0 local per word reassigned (two definitions): 96.3% (the old order); pragma sweep:
   nothing better. Lead: the last or's operand order alone (an inline y1 term keeps it second
   but is then evaluated after x0). */
//@ func_002191D0 0x2191d0
//== b294_l
void func_002191D0(int k, int on, int b)
{
    MnMap *m = &MN[k];
    MnBuf *p;
    QVec v;
    f32 s;
    f32 t;
    if (on) {
        p = m->buf[b];
        v.x = 396.0f;
        v.y = 32.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f40 = mn_xyz(&v);
        v.x = 496.0f;
        v.y = 132.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f48 = mn_xyz(&v);
        v.x = 396.0f;
        v.y = 496.0f;
        v.z = 32.0f;
        v.w = 132.0f;
        if (k == 1) {
            v.z += 192.0f;
            v.w += 192.0f;
        }
        p->f2E0 = SCE_GS_SET_SCISSOR((int)v.x, (int)v.y - 1, (int)(1.1666666f * (1.0f + 0.5f * *(volatile f32 *)&v.z)),
                                     (int)(1.1666666f * (0.5f * v.w)));
        p->f2E8 = 0x41;
        return;
    }
    p = m->buf[b];
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f40 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f48 = mn_xyz(&v);
    if (m->fl.b3) {
        f32 dy = 0.0f;
        int y1a;
        int x0a;
        int y0;
        int y1b;
        int x0b;
        if (k == 1) {
            dy = 192.0f;
        }
        y1a = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        x0a = (int)(496.0f - 120.0f * m->f240);
        y0 = (int)(1.1666666f * (0.5f * (32.0f + dy)));
        p->f2E0 = SCE_GS_SET_SCISSOR(x0a, 495, y0, y1a);
        p->f2E8 = 0x41;
        y1b = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        x0b = (int)(496.0f - 120.0f * m->f240);
        p->f18E0 = SCE_GS_SET_SCISSOR(x0b, 495, y0, y1b);
        p->f18E8 = 0x41;
    } else {
        p->f2E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f2E8 = 0x41;
        p->f18E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f18E8 = 0x41;
    }
    s = 0.0f;
    t = (256.0f - m->f24C) / 256.0f;
    p->map.q.uv0 = MN_ST(s, t);
    t = 1.0f;
    s = m->f248 / 256.0f;
    p->map.q.uv1 = MN_ST(s, t);
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz0 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz1 = mn_xyz(&v);
    func_00218F10(k, &v, 0.0f);
    func_00218C10(k, b);
}
//== ein_s
void func_002191D0(int k, int on, int b)
{
    MnMap *m = &MN[k];
    MnBuf *p;
    QVec v;
    f32 s;
    f32 t;
    if (on) {
        p = m->buf[b];
        v.x = 396.0f;
        v.y = 32.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f40 = mn_xyz(&v);
        v.x = 496.0f;
        v.y = 132.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f48 = mn_xyz(&v);
        v.x = 396.0f;
        v.y = 496.0f;
        v.z = 32.0f;
        v.w = 132.0f;
        if (k == 1) {
            v.z += 192.0f;
            v.w += 192.0f;
        }
        p->f2E0 = SCE_GS_SET_SCISSOR((int)v.x, (int)v.y - 1, (int)(1.1666666f * (1.0f + 0.5f * *(volatile f32 *)&v.z)),
                                     (int)(1.1666666f * (0.5f * v.w)));
        p->f2E8 = 0x41;
        return;
    }
    p = m->buf[b];
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f40 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f48 = mn_xyz(&v);
    if (m->fl.b3) {
        f32 dy = 0.0f;
        s64 e;
        s64 f;
        s64 g;
        int a;
        if (k == 1) {
            dy = 192.0f;
        }
        e = (u64)(int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f)) << 48;
        p->f2E0 = (u64)(int)(496.0f - 120.0f * m->f240) | ((u64)495 << 16) | ((u64)(int)(1.1666666f * (0.5f * (32.0f + dy))) << 32) | e;
        p->f2E8 = 0x41;
        e = (u64)(int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f)) << 48;
        p->f18E0 = (u64)(int)(496.0f - 120.0f * m->f240) | ((u64)495 << 16) | ((u64)(int)(1.1666666f * (0.5f * (32.0f + dy))) << 32) | e;
        p->f18E8 = 0x41;
    } else {
        p->f2E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f2E8 = 0x41;
        p->f18E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f18E8 = 0x41;
    }
    s = 0.0f;
    t = (256.0f - m->f24C) / 256.0f;
    p->map.q.uv0 = MN_ST(s, t);
    t = 1.0f;
    s = m->f248 / 256.0f;
    p->map.q.uv1 = MN_ST(s, t);
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz0 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz1 = mn_xyz(&v);
    func_00218F10(k, &v, 0.0f);
    func_00218C10(k, b);
}
//== st_f_a_o6
void func_002191D0(int k, int on, int b)
{
    MnMap *m = &MN[k];
    MnBuf *p;
    QVec v;
    f32 s;
    f32 t;
    if (on) {
        p = m->buf[b];
        v.x = 396.0f;
        v.y = 32.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f40 = mn_xyz(&v);
        v.x = 496.0f;
        v.y = 132.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (k == 1) {
            v.y += 192.0f;
        }
        p->f48 = mn_xyz(&v);
        v.x = 396.0f;
        v.y = 496.0f;
        v.z = 32.0f;
        v.w = 132.0f;
        if (k == 1) {
            v.z += 192.0f;
            v.w += 192.0f;
        }
        p->f2E0 = SCE_GS_SET_SCISSOR((int)v.x, (int)v.y - 1, (int)(1.1666666f * (1.0f + 0.5f * *(volatile f32 *)&v.z)),
                                     (int)(1.1666666f * (0.5f * v.w)));
        p->f2E8 = 0x41;
        return;
    }
    p = m->buf[b];
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f40 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 8.0f;
    v.w = 0.0f;
    p->f48 = mn_xyz(&v);
    if (m->fl.b3) {
        f32 dy = 0.0f;
        if (k == 1) {
            dy = 192.0f;
        }
        p->f2E0 = SCE_GS_SET_SCISSOR((int)(496.0f - 120.0f * m->f240), 495, (int)(1.1666666f * (0.5f * (32.0f + dy))),
                                     (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f)));
        p->f2E8 = 0x41;
        p->f18E0 = SCE_GS_SET_SCISSOR((int)(496.0f - 120.0f * m->f240), 495, (int)(1.1666666f * (0.5f * (32.0f + dy))),
                                      (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f)));
        p->f18E8 = 0x41;
    } else {
        p->f2E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f2E8 = 0x41;
        p->f18E0 = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        p->f18E8 = 0x41;
    }
    s = 0.0f;
    t = (256.0f - m->f24C) / 256.0f;
    p->map.q.uv0 = MN_ST(s, t);
    t = 1.0f;
    s = m->f248 / 256.0f;
    p->map.q.uv1 = MN_ST(s, t);
    v.x = m->f250;
    v.y = m->f254 - m->f24C * m->f240;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz0 = mn_xyz(&v);
    v.x = m->f250 + m->f248 * m->f240;
    v.y = m->f254;
    v.z = 7.0f;
    v.w = 0.0f;
    p->map.q.xyz1 = mn_xyz(&v);
    func_00218F10(k, &v, 0.0f);
    func_00218C10(k, b);
}
