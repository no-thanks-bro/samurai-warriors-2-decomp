/* func_00181470 - NON-MATCHING (batch 260): best 88.1% (43 bad, orig 268 / compiled 265 insns)
 * against staging/tu_00181470.c (a --variants file: the version below replaces the
 * function's placeholder there). The player's mini-map marker (two map sides) and the
 * escort's map switch. Diff class: scheduling only - (1) the float constants of the marker
 * quad: the original loads 6.0f, then builds 1.1666666f late with `lui a0; ori a1, a0`
 * (ours: both early, `ori a0, a0`), two nops more per side; (2) the end of side 0 jumps to
 * side 1's closing `b` (a join block with `ld ra` in its delay slot), ours jumps straight to
 * the epilogue and side 1's `b` takes the last `sd` into its delay slot. Every load, store,
 * register and branch condition is the original's.
 * Tried (7 runs + the full pragma sweep, 88.1% or less): the whole body in the function
 * (77-87%), the sides / the escort part as inlines (no change), the x / z load orders (the
 * original's needs x, z assigned after func_00191510 and again, z first, in each side:
 * 86.6 -> 88.1%), dx / dz order and the sum order, the quad as locals x0..y1, `* 16` / `* 8`,
 * `(sy - 6.0f) * 1.1666666f`, a constant local k, `(f32)` casts, the z word as a u64 local.
 * Leads: the 0xFFFB / 1.1666666f pattern is also in sc_ctrl.c's func_0018B1B0 (asm) and
 * tu_0017DAE0 (0x17DF80, z 0xFFFA) - one shared macro or inline, matched there it would fix
 * this; the join block suggests the two sides end in one common statement (or a goto).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00181470.c --variants staging/nonmatching/tu_00181470/func_00181470.c --short
 */
//@ func_00181470 0x181470
//== best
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
                             ((int)(1.1666666f * (sy - 6.0f)) << 3) + 0x7900, 0xFFFB);
    q->xyz1 = SCE_GS_SET_XYZ(((int)(6.0f + sx) << 4) + 0x7000,
                             ((int)(1.1666666f * (6.0f + sy)) << 3) + 0x7900, 0xFFFB);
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

void func_00181470(T181E *e)
{
    if ((e->fB8 & 0x60000) && !(T181Bool)(e->f0C != NULL)) {
        t181_mark(e);
    } else if (e->fB8 & 0xC) {
                t181_esc(e);
    }
}
