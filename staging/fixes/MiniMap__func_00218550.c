/* func_00218550 (MiniMap, 0x6C0, 430 instructions): MATCH (study 322 Part J; parked at 74.2% before).
 * What it is: Adds a small marker for a point to the map of each player whose officer has item kind 0x27, when the point is near enough.
 *   tools/dk.sh python3 tools/check_fixes.py staging/fixes/MiniMap__func_00218550.c
 * The marker block in the form of the matched func_00181470 (tu_00181470): an inline with one arm per map that
 * reads the first map through the symbols of its members (D_0058DBA8, D_0058DDE4, D_0058DE00, D_0058DE04) and
 * returns early, and a second inline for the quad. The second map through its own symbol D_0058DE30 in the
 * function and in the inline: as &MN[1] the inline's copy of the pointer is lost; declared as MnMap [] it is
 * 95.4%. The item count is read twice, once with an unsigned index (mn_has's parameter): with both int, MWCC
 * computes the character's address only once. The second read goes through the cast view MN_GS (without it
 * the offset goes into the symbol), and sy keeps its (f32) casts, as in func_00181470. No pragma. */
//@ func_00218550 0x218550
int func_00191070(u8 *c);                   /* tu_00190780.c: the f9 of the cell's record */
extern MnBuf *D_0058DBA8[];     /* = D_0058DBA0[0].buf */
extern f32 D_0058DDE4[];        /* = D_0058DBA0[0].f244 */
extern f32 D_0058DE00[];        /* = D_0058DBA0[0].f260 */
extern f32 D_0058DE04[];        /* = D_0058DBA0[0].f264 */
extern u8 D_0058DE30[];         /* = the second map, MN[1] (bytes, like D_0058DBA0) */
#define MN_GS ((GameState *)&D_004DEAB0)
#define MN_FL(d) ((MnFlags *)&(d))

/* the character has item kind 0x27 and its bit 7 is clear (the index is unsigned: func_00218550 then
   computes the character's address again for its own read) */
static inline int mn_has(u32 ch) {
    GameChara *g = &D_004DEAB0.chara[ch];
    u8 x = g->fC5[0x27];

    if (x == 0) {
        return 0;
    }
    return (x & 0x80) == 0;
}

/* a 4 x 4 marker quad at the world point (x, z) */
static inline void mn_quad(MnMap *m, MnQuad *q, f32 x, f32 z) {
    f32 sx = m->f250 + x * m->f244;
    f32 sy = m->f254 - z * m->f244;

    q->xyz0 = SCE_GS_SET_XYZ(((int)(sx - 2.0f) << 4) + 0x7000,
                             ((int)(1.1666666f * ((f32)sy - 2.0f)) << 3) + 0x7900, 0xFFFB);
    q->xyz1 = SCE_GS_SET_XYZ(((int)(2.0f + sx) << 4) + 0x7000,
                             ((int)(1.1666666f * (2.0f + (f32)sy)) << 3) + 0x7900, 0xFFFB);
}

/* puts the marker into map k's ring of 32 quads, unless the point is outside the map's circle */
static inline void mn_mark(int k, f32 *p) {
    MnMap *m;
    MnBuf *b;
    MnQuad *q;
    f32 x = p[0];
    f32 z = p[1];
    f32 dx, dz, r;

    if (k == 0) {
        m = MN;
        b = D_0058DBA8[SPR(int, 0x150)];
        if (MN_FL(D_0058DE23)->b0) {
            dx = x - D_0058DE00[0];
            dz = z - D_0058DE04[0];
            r = 50.0f / D_0058DDE4[0];
            if (r * r <= dx * dx + dz * dz) {
                return;
            }
        }
        q = &b->f18F0[m->f27F];
        mn_quad(m, q, x, z);
        m->f27F++;
        m->f27F &= 0x1F;
    } else {
        m = (MnMap *)D_0058DE30;
        b = m->buf[SPR(int, 0x150)];
        if (!(D_004E2F70[0] & 2)) {
            return;
        }
        if (MN_FL(D_0058E0B3)->b0) {
            dx = x - m->f260;
            dz = z - m->f264;
            r = 50.0f / m->f244;
            if (r * r <= dx * dx + dz * dz) {
                return;
            }
        }
        q = &b->f18F0[m->f27F];
        mn_quad(m, q, x, z);
        m->f27F++;
        m->f27F &= 0x1F;
    }
}

//== fix
void func_00218550(void *a)
{
    u8 c[2];
    f32 pos[2];
    QVec v;
    int n;
    f32 r;
    MnMap *m;

    if (mn_has(D_004E2DF0[0])) {
        n = (u8)(MN_GS->chara[D_004E2DF0[0]].fC5[0x27] & ~0x80);
        m = MN;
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
                mn_mark(0, pos);
            }
        }
    }
    if (D_004E2F70[0] & 2) {
        if (mn_has(D_004E2E38[0])) {
            n = (u8)(MN_GS->chara[D_004E2E38[0]].fC5[0x27] & ~0x80);
            m = (MnMap *)D_0058DE30;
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
                    mn_mark(1, pos);
                }
            }
        }
    }
}
