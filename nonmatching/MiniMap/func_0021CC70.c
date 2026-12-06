/* func_0021CC70 (0x21CC70, 0xDE0, MiniMap) -- PARKED, batch 95: best 60.2% (399 bad, comp 887
   vs orig 885 insns), 6 runs (template scratch_b95/tcc70.c). Diff class: register permutation -
   the structure, the calls, the constants and the order of almost every instruction are right.
   From the first func_00191070 call to the end the original never uses $v0 as a temporary (it
   takes v1 / a0 / a1 / a2 where ours takes v0 / v1 / a0 / a1): every arrow strip (m in v1, the
   strip pointer in a0), the D_004E5BE0 test, the fl.b4 stores and the clearing loops are shifted
   by one register. Same with the arrow as an inline function (asm written in it: 60.1%).
   Also left: the set-up of the 16-entry item loop (scheduling of the base GS + 18k + 0x2E1C).
   Found (keep): the flag tests are inlines `if (!MN[k].fl.bX) return 0; return 1;` (the
   original's materialised bool falls through to 0); the pad test is the same early-return
   chain (mn_pb / mn_pok / mn_trig; the trig word through D_0043FA4C as 0x68-byte records, the
   bytes 0x64 / 0x65 through a cast view of D_0043FA00 - Pad68 direct members fold into %lo);
   `k == 0 ? 0 : 4` for the pad index; `int i; int on; int tg = 0;` in this order (tg first gave
   the s2 / s3 swap); the Chara vectors copied with vu0CopyVector through a Chara pointer; the
   arrow's arguments read before its tests (locals aa / az / ax); the unit flags through a
   Unit88 cast view of D_004E5BE0.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MiniMap.c --variants nonmatching/MiniMap/func_0021CC70.c --short
   What it does (per frame, map k): unless the map is locked (fl.b1): redo the packets when
   fl.b5, then toggle the map with the pad button of the chara's item 7 (GameState 0x2E1C + 18k,
   16 slots; pad 0 / 4) or when the timer f280 runs out; on = fl.b0 xor toggle. Clear the arrow
   strip, take the chara's position / direction, store the cell's area in f282, place the arrow
   (map-scaled world position when on, else the raw position), call func_00219AA0 on a toggle,
   set fl.b4 from the area when the unit flag 0x4000000 is set, then refresh the icons
   (func_0021B000 / func_0021B120 / func_00219F60 or the scrolling map), the fans
   (func_00219CD0), clear the marker quads and redraw the pt[12] / ent[8] markers. */
//@ func_0021CC70 0x21CC70
void func_00191510(f32 *out, void *a);      /* tu_00191160 (asm): the world x / z of a */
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
   written in it gave 60.1%) */
#define MN_ARROW(K, X, Z, ANG, V, MAT) { \
    MnMap *am = &MN[K]; \
    MnStrip *r = &am->buf[SPR(int, 0x150)]->fB3F0; \
    f32 sx, sy; \
    f32 aa = (ANG), az = (Z), ax = (X); \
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

//== best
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
        it = ((MnGsIt *)&D_004DEAB0)->it[k];
        for (i = 0; i < 16; i++) {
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
