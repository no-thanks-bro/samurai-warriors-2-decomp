/* func_0021CC70 (MiniMap, 0x21CC70, 0xDE0, 885 insns) - MATCH (study 302 Part C; was parked at
 * 96.8% as nonmatching/MiniMap/func_0021CC70.c, batches 95 / 97 / 257).
 * What it is: the per-frame update of map k: unless the map is locked (fl.b1) redo the packets
 * when fl.b5, toggle the map with the pad button of the chara's item 7 or when the timer f280
 * runs out, place the player arrow (map-scaled position when on, else the raw position), set
 * fl.b4 from the area, then refresh the icons, the fans and the pt[12] / ent[8] markers.
 * What made it match: in the arrow macro MN_ARROW the three float arguments are read FIRST
 * (`f32 aa = (ANG), az = (Z), ax = (X);` declared before `MnMap *am = &MN[K];` and the strip
 * address r). With am / r first, the pre-allocation scheduler paired the base `la` of D_0058DBA0
 * and the SPR 0x150 read with the k * 0x29 chain (ours: base lui second, `ori at, 0xB3F0` late);
 * with the stack lwc1s first in code order the chain runs alone, the base lui comes after
 * k * 0x29 and `ori at` fills the second slot, as the original (both arrows, 42 bad -> 0).
 * Declaring am / r / sx / sy first and assigning am / r after the floats matches too; am first,
 * then the floats, then r gives 98.6%.
 * Edits outside the function: none. No data of its own. Linkage: global as now (prototype at
 * the top of src/MiniMap.c; its only caller is the C func_0021DA50 in the same unit - a static
 * candidate for tools/static_scan.py after the promotion). Delete
 * nonmatching/MiniMap/func_0021CC70.c and the parked marker above its INCLUDE_ASM line when it
 * goes in; MiniMap then keeps 1 asm function (func_00218550, parked).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/MiniMap__func_0021CC70.c
 */
//@ func_0021CC70 0x21CC70
int func_00191070(u8 *c);                   /* tu_00190F10 (asm): the f9 of the cell's record */
void func_0021A820(int k, MnEnt *e, MnQuad *q);
void func_0021ABF0(int k, MnEnt *e, MnQuad *q);
/* the stage-item slots of the two players (GameState 0x2E1C, 18 bytes each) */
typedef struct { u8 pad0[0x2E1C]; u8 it[2][18]; } MnGsIt;
/* D_0043FA4C seen as the 0x68-byte pads of D_0043FA00 (the trig word at 0x4C) */
typedef struct { u16 trig; u8 pad2[0x66]; } MnPadT;
#define MN_PAD ((Pad68 *)(u8 *)D_0043FA00)
static inline int mn_b0(int k) { if (!MN[k].fl.b0) { return 0; } return 1; }
static inline int mn_b1(int k) { if (!MN[k].fl.b1) { return 0; } return 1; }
static inline int mn_b3(int k) { if (!MN[k].fl.b3) { return 0; } return 1; }
static inline int mn_b5(int k) { if (!MN[k].fl.b5) { return 0; } return 1; }
static inline int mn_pb(int n) { if (!(MN_PAD[n].f64 & 1)) { return 0; } return 1; }
static inline int mn_pok(int n) {
    if (!mn_pb(n)) {
        return 0;
    }
    if ((MN_PAD[n].f65 & 1) == 1) {
        return 1;
    }
    return 0;
}
static inline u16 mn_trig(int n) {
    if (!mn_pok(n)) {
        return 0;
    }
    return ((MnPadT *)&D_0043FA4C)[n].trig;
}
/* the player arrow: the strip fB3F0 turned by the chara's direction around its map position
   (a macro: as an inline function its vu0 helpers stay calls; an inline with the asm
   written in it gave 60.1%); the three float arguments are read FIRST, before the
   record pointer and the strip address (study 302 Part C) */
#define MN_ARROW(K, X, Z, ANG, V, MAT) { \
    f32 aa = (ANG), az = (Z), ax = (X); \
    MnMap *am = &MN[K]; \
    MnStrip *r = &am->buf[SPR(int, 0x150)]->fB3F0; \
    f32 sx, sy; \
    if ((D_004E2F70[0] & 2) || (K) != 1) { \
        if (!mn_b5(K)) { \
            (V).x = 6.0f; \
            (V).y = 0.0f; \
            am->f260 = ax; \
            (V).z = 6.0f; \
            am->f264 = az; \
            (V).w = 1.0f; \
            vu0UnitMatrix(MAT); \
            vu0Micro70(MAT, MAT, -aa); \
            vu0ApplyMatrix(&(V), MAT, &(V)); \
            sx = am->f250 + ax * am->f244; \
            sy = am->f254 - az * am->f244; \
            r->v[0][1] = SCE_GS_SET_XYZ((int)(sx - (V).x) * 16 + 0x7000, (int)(1.1666666f * (sy - (V).z)) * 8 + 0x7900, 0xFFFC); \
            r->v[1][1] = SCE_GS_SET_XYZ((int)(sx + (V).z) * 16 + 0x7000, (int)(1.1666666f * (sy - (V).x)) * 8 + 0x7900, 0xFFFC); \
            r->v[2][1] = SCE_GS_SET_XYZ((int)(sx - (V).z) * 16 + 0x7000, (int)(1.1666666f * (sy + (V).x)) * 8 + 0x7900, 0xFFFC); \
            r->v[3][1] = SCE_GS_SET_XYZ((int)(sx + (V).x) * 16 + 0x7000, (int)(1.1666666f * (sy + (V).z)) * 8 + 0x7900, 0xFFFC); \
        } \
    } \
}

//== fix
void func_0021CC70(int k, f32 dt)
{
    u8 c[2];
    f32 pos[2];
    QVec a;
    QVec b;
    QVec v0;
    QVec mat0[4];
    QVec v1;
    QVec mat1[4];
    MnMap *m = &MN[k];
    MnBuf *p = m->buf[SPR(int, 0x150)];
    int i;
        int on;
        int tg = 0;
    u32 bits;
    u8 *it;
    if (!mn_b1(k)) {
        if (mn_b5(k)) {
            func_002191D0(k, mn_b0(k), SPR(int, 0x150));
            MN[k].fl.b5 = 0;
        }
        bits = 0;
        for (i = 0, it = ((MnGsIt *)&D_004DEAB0)->it[k]; i < 16; i++) {
            if (it[i] == 7) {
                bits = 1 << i;
                break;
            }
        }
        if (bits & mn_trig(k == 0 ? 0 : 4)) {
            m->f280 = 0;
            tg = 1;
        } else if (m->f280 > 0) {
            m->f280--;
            if (m->f280 == 0 && !mn_b0(k)) {
                tg = 1;
            }
        }
    }
    if (mn_b0(k)) {
        on = !tg;
    } else {
        on = tg;
    }
    p->fB3F0.v[0][1] = 0;
    p->fB3F0.v[1][1] = 0;
    p->fB3F0.v[2][1] = 0;
    p->fB3F0.v[3][1] = 0;
    {
            Chara *ch = &D_00484350[k];
            vu0CopyVector(&a, &ch->f90);
            vu0CopyVector(&b, &ch->f50);
        }
    func_00191510(pos, &a);
    c[0] = (int)pos[0] / 5000;
    c[1] = (int)pos[1] / 5000;
    m->f282 = func_00191070(c);
    if (on) {
        MN_ARROW(k, pos[0], pos[1], b.y, v0, mat0)
    } else {
        MN_ARROW(k, a.x, a.z, b.y, v1, mat1)
    }
    if (tg) {
        func_00219AA0(k, on);
    }
    tg = 0;
    if (((Unit88 *)&D_004E5BE0)[k].flags & 0x4000000) {
        tg = 1;
        c[0] = (int)pos[0] / 5000;
        c[1] = (int)pos[1] / 5000;
        if ((m->f282 = func_00191070(c)) > 0) {
                    MN[k].fl.b4 = 1;
                } else {
                    MN[k].fl.b4 = 0;
                }
    } else {
        MN[k].fl.b4 = 0;
        m->f282 = 0;
    }
    if (on) {
        if (tg) {
            func_0021B000(k, m->f282, SPR(int, 0x150));
        } else {
            func_0021B120(k, SPR(int, 0x150));
        }
        func_00219F60(k);
    } else {
        func_0021B120(k, SPR(int, 0x150));
        if (mn_b3(k)) {
            func_0021A460(k, 1);
            func_00218C10(k, SPR(int, 0x150));
        }
    }
    func_00219CD0(k, SPR(int, 0x150));
    p->f9E60.xyz0 = 0;
    p->f9E60.xyz1 = 0;
    p->f9E10.xyz0 = 0;
    p->f9E10.xyz1 = 0;
    for (i = 0; i < 32; i++) {
        p->f18F0[i].xyz0 = 0;
        p->f18F0[i].xyz1 = 0;
    }
    for (i = 0; i < 8; i++) {
        p->fA630[i].xyz0 = 0;
        p->fA630[i].xyz1 = 0;
    }
    for (i = 0; i < 6; i++) {
        p->f9C30[i].xyz0 = 0;
        p->f9C30[i].xyz1 = 0;
    }
    for (i = 0; i < 12; i++) {
        if (m->pt[i].n > 0) {
            func_0021A820(k, &m->pt[i], p->pt[i]);
        }
    }
    for (i = 0; i < 8; i++) {
        if (m->ent[i].n > 0) {
            func_0021ABF0(k, &m->ent[i], p->ent[i]);
        }
    }
    m->f268 = 0;
    m->f27F = 0;
}
