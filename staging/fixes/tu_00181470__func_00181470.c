/* func_00181470 (tu_00181470, 0x181470, 0x430, 268 insns) - MATCH (study 302 Part D; was parked
 * at 89.6% as nonmatching/tu_00181470/func_00181470.c, batch 260).
 * What it is: the player's mini-map marker (two map sides) and the escort's map switch.
 * What made it match: the `(f32)` cast on the screen y inside the 1.1666666f product of the
 * marker quad's two Y corners, `1.1666666f * ((f32)sy - 6.0f)` / `1.1666666f * (6.0f + (f32)sy)`
 * (the cast node makes the subtree heavier than the constant, so MWCC builds 6.0f first and
 * 1.1666666f late, `lui a0; ori a1, a0`, as the original; study 302 Part A found it on
 * sc_ctrl's func_0018B1B0). The parked version unchanged otherwise (89.6% -> MATCH in one run).
 * Edits outside the function: none (the externs and the inlines t181_quad / t181_mark /
 * t181_esc above it are the parked file's). No data of its own (the float constants are built
 * with lui / ori). Linkage: global as now (prototype in src/tu_00181470.c; its only caller is
 * the C func_001818A0 of the same unit - a static candidate for tools/static_scan.py). Delete
 * nonmatching/tu_00181470/func_00181470.c and the parked marker above its INCLUDE_ASM line
 * when it goes in.
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00181470__func_00181470.c
 */
//@ func_00181470 0x181470
extern T181Buf *D_0058DBA8[];   /* = D_0058DBA0[0].buf */
extern f32 D_0058DDE4[];        /* = D_0058DBA0[0].f244 */
extern f32 D_0058DE00[];        /* = D_0058DBA0[0].f260 */
extern f32 D_0058DE04[];        /* = D_0058DBA0[0].f264 */
#define T181_FL0    ((T181Fl *)&D_0058DE23)

static inline void t181_quad(T181Map *m, T181Quad *q, f32 x, f32 z)
{
    f32 sx = m->f250 + x * m->f244;
    f32 sy = m->f254 - z * m->f244;

    q->xyz0 = SCE_GS_SET_XYZ(((int)(sx - 6.0f) << 4) + 0x7000,
                             ((int)(1.1666666f * ((f32)sy - 6.0f)) << 3) + 0x7900, 0xFFFB);
    q->xyz1 = SCE_GS_SET_XYZ(((int)(6.0f + sx) << 4) + 0x7000,
                             ((int)(1.1666666f * (6.0f + (f32)sy)) << 3) + 0x7900, 0xFFFB);
}

static inline void t181_mark(T181E *e)
{
    T181XZ xz;
    T181Map *m;
    T181Buf *b;
    T181Quad *q;
    T181Fl *fl;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 r;

    func_00191510(&xz, &e->f14->f40);
    x = xz.x;
    z = xz.z;
    if (e->fB8 & 0x20000) {
        m = T181_MAP;
        b = D_0058DBA8[SPR(int, 0x150)];
        z = xz.z;
        x = xz.x;
        if (T181_FL0->b5) {
            return;
        }
        q = &b->f9E10;
        if (T181_FL0->b0) {
            dx = x - D_0058DE00[0];
            dz = z - D_0058DE04[0];
            r = 50.0f / D_0058DDE4[0];
            if (r * r <= dx * dx + dz * dz) {
                return;
            }
        }
        t181_quad(m, q, x, z);
    } else if (e->fB8 & 0x40000) {
        m = &T181_MAP[1];
        b = m->buf[SPR(int, 0x150)];
        z = xz.z;
        x = xz.x;
        if (!(D_004E2F70[0] & 2)) {
            return;
        }
        fl = &T181_MAP[1].fl;
        if (fl->b5) {
            return;
        }
        q = &b->f9E10;
        if (fl->b0) {
            dx = x - m->f260;
            dz = z - m->f264;
            r = 50.0f / m->f244;
            if (r * r <= dx * dx + dz * dz) {
                return;
            }
        }
        t181_quad(m, q, x, z);
    }
}

static inline void t181_esc(T181E *e)
{
    T181Bool k;
    int *p;

    if (e->fB8 & 4) {
        k = T181_FALSE;
    } else {
        k = T181_TRUE;
    }
    if (e->f10->flags & 0x4000000) {
        p = &D_0039C4E0[k];
        if (*p == 0) {
            *p = 1;
            if (!T181_MAP[k].fl.b0) {
                func_00219AA0(k, 1);
            }
        }
    } else {
        D_0039C4E0[k] = 0;
    }
}

//== fix
void func_00181470(T181E *e)
{
    if ((e->fB8 & 0x60000) && !(T181Bool)(e->f0C != NULL)) {
        t181_mark(e);
        return;
    }
    if (e->fB8 & 0xC) {
        t181_esc(e);
    }
}
