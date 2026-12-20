/* Fix file (study 296 Part B): func_002191D0 (MiniMap, 0x2191D0, 0x8D0) MATCHES.
 * Unit: src/MiniMap.c; function: func_002191D0 (replaces its INCLUDE_ASM line and the
 * "NON-MATCHING ..." comment above it; nonmatching/MiniMap/func_002191D0.c goes).
 * Edits outside the function: none (no new extern, type or data; linkage as declared now).
 * What made it match (98.8% -> MATCH): on top of batch 294's b294_l (every fl.b3 term in its own
 * int local with one definition), each scissor word as two u64 locals - the y1 term
 * `ga = (u64)y1a << 48;` assigned RIGHT AFTER y1a, the other three terms accumulated in
 * `fa = (u64)x0a | ((u64)495 << 16) | ((u64)y0 << 32);`, then `p->f2E0 = fa | ga;` (the same
 * for f18E0 with y1b / fb / gb). MWCC puts the y1 << 48 term of the macro (or of any spelling of
 * the four terms in one expression) first in the last `or` (rs); with both operands locals it
 * keeps the written order (acc | y1), as the original. ga assigned after fa: two nops short
 * (95.9%); `fa | ((u64)y1a << 48)`: the same. y1a as s64 and fa / ga as s64 also match.
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/MiniMap__func_002191D0.c
 */
//@ func_002191D0 0x2191d0
//== fix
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
        u64 fa;
        u64 fb;
        u64 ga;
        u64 gb;
        int x0b;
        if (k == 1) {
            dy = 192.0f;
        }
        y1a = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        ga = (u64)y1a << 48;
        x0a = (int)(496.0f - 120.0f * m->f240);
        y0 = (int)(1.1666666f * (0.5f * (32.0f + dy)));
        fa = (u64)x0a | ((u64)495 << 16) | ((u64)y0 << 32);
        p->f2E0 = fa | ga;
        p->f2E8 = 0x41;
        y1b = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        gb = (u64)y1b << 48;
        x0b = (int)(496.0f - 120.0f * m->f240);
        fb = (u64)x0b | ((u64)495 << 16) | ((u64)y0 << 32);
        p->f18E0 = fb | gb;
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
//== i_u_g2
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
        u64 fa;
        u64 fb;
        u64 ga;
        u64 gb;
        int x0b;
        if (k == 1) {
            dy = 192.0f;
        }
        y1a = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        x0a = (int)(496.0f - 120.0f * m->f240);
        y0 = (int)(1.1666666f * (0.5f * (32.0f + dy)));
        fa = (u64)x0a | ((u64)495 << 16) | ((u64)y0 << 32);
        ga = (u64)y1a << 48;
        p->f2E0 = fa | ga;
        p->f2E8 = 0x41;
        y1b = (int)(1.1666666f * (0.5f * (32.0f + dy + 120.0f * m->f240) - 1.0f));
        x0b = (int)(496.0f - 120.0f * m->f240);
        fb = (u64)x0b | ((u64)495 << 16) | ((u64)y0 << 32);
        gb = (u64)y1b << 48;
        p->f18E0 = fb | gb;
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
