/* func_001769A0 (0x1769A0, 0xD00): turns the pad input of player k into the movement of his character.
   The left stick (or the direction buttons when it is centred) gives a direction on the ground,
   turned by the heading of the current camera (D_0039C4C0); the buttons go through the player's
   button table (GameState + 0x2E1C, 18 bytes each): pressed = bit b, held = bit b + 15;
   func_00150660 gets both. The pressed direction buttons then set bits 0x800 .. 0x4000 of
   f13C, and the three characters 0x89 + 3 * k + i that have b198_1 set take over f1D0 and
   f13C (f15A == 1) or get the scratchpad vector 0x700000C0 and no flags.

   MATCH (batch 304, 829 / 829). What decided it:
   - the pad test in MiniMap.c's form (mn_pb / mn_pok, func_0021CC70): the flag as 0 / 1 through
     its own inline, the pads through a cast pointer;
   - the stick value in an int local, the u8 inline returning early: gives the `daddiu 0x80`
     without a pragma; a u8 local adds a mask at each use (64.6%);
   - the two button words in u32 locals (u16 locals mask them late: 95.9%);
   - the button loop: its own counter j (97.7% -> 99.3%) and the table pointer declared inside
     the loop body, so that MWCC hoists it after the constant 1 (99.3% -> MATCH).
   No edit outside the function: no data, linkage or prototype change. */

/* the pads, read through a pointer: each test loads the address again */
#define MMP_PAD ((Pad68 *)(u8 *)D_0043FA00)
typedef struct { u8 b[0x68]; } MmpRd;           /* a pad record seen from its rd (+4) */
typedef struct { u8 pad0[0x2E1C]; u8 it[2][18]; } MmpGs; /* the action of each button, per player */
/* a vector of the current camera (struct MmCam, defined further down: 0x1C0 eye, 0x1D0 at) */
#define MMP_CAM(o) ((QVec *)((u8 *)D_0039C4C0 + (o)))
static inline int mmp_on(int n) { if (!(MMP_PAD[n].f64 & 1)) { return 0; } return 1; }
static inline int mmp_ok(int n) {
    if (!mmp_on(n)) {
        return 0;
    }
    if ((MMP_PAD[n].f65 & 1) == 1) {
        return 1;
    }
    return 0;
}
static inline u16 mmp_trig(int n) {
    if (!mmp_ok(n)) {
        return 0;
    }
    return D_0043FA00[n].trig;
}
static inline u16 mmp_btn(int n) {
    if (!mmp_ok(n)) {
        return 0;
    }
    return D_0043FA00[n].btn;
}
/* the left stick (rd[6] / rd[7]); 0x80 = centre, also when the pad is not read */
static inline u8 mmp_lx(int n) {
    if (!mmp_ok(n)) {
        return 0x80;
    }
    return ((MmpRd *)D_0043FA00[0].rd)[n].b[6];
}
static inline u8 mmp_ly(int n) {
    if (!mmp_ok(n)) {
        return 0x80;
    }
    return ((MmpRd *)D_0043FA00[0].rd)[n].b[7];
}
//@ func_001769A0 0x1769a0
//== fix
void func_001769A0(int k) {
    QVec pos;
    QVec d;
    QVec mat[4];
    int n;
    u32 mask = 0;
    Chara *ch;
    Chara *c;
    u32 trig;
    u32 btn;
    int i;
    int j;          /* its own counter: with i the pointer / constant registers swap */
    int v;
    int w;
    f32 ang;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    pos.w = 0.0f;
    n = ((GameState *)&D_004DEAB0)->pl[k].f42;
    v = mmp_lx(n);
    if (v != 0x80) {
        pos.x = 128.0f - v;
    } else if (mmp_btn(n) & 0x8000) {
        pos.x = 127.0f;
    } else if (mmp_btn(n) & 0x2000) {
        pos.x = -128.0f;
    } else {
        pos.x = 0.0f;
    }
    w = mmp_ly(n);
    if (w != 0x80) {
        pos.z = 128.0f - w;
    } else if (mmp_btn(n) & 0x1000) {
        pos.z = 127.0f;
    } else if (mmp_btn(n) & 0x4000) {
        pos.z = -128.0f;
    } else {
        pos.z = 0.0f;
    }
    pos.z *= -1.0f;
    vu0SubVector(&d, MMP_CAM(0x1D0), MMP_CAM(0x1C0));
    vu0ScaleVector(&d, &d, -1.0f);
    vu0UnitMatrix(mat);
    ang = vu0Micro30(d.x, d.z);
    vu0Micro70(mat, mat, ang);
    vu0ApplyMatrix(&pos, mat, &pos);
    trig = mmp_trig(n);
    btn = mmp_btn(n);
    for (j = 0; j < 16; j++) {
        u8 *it = ((MmpGs *)&D_004DEAB0)->it[k];
        int b = it[j];
        if (b < 10) {
            if (trig & (1 << j)) {
                mask |= 1 << b;
            }
            if (btn & (1 << j)) {
                mask |= 1 << (b + 15);
            }
        }
    }
    ch = &D_00484350[k];
    func_00150660(ch, &pos, mask);
    if (mmp_trig(n) & 0x1000) {
        ch->f13C |= 0x800;
    }
    if (mmp_trig(n) & 0x4000) {
        ch->f13C |= 0x1000;
    }
    if (mmp_trig(n) & 0x2000) {
        ch->f13C |= 0x2000;
    }
    if (mmp_trig(n) & 0x8000) {
        ch->f13C |= 0x4000;
    }
    for (i = 0; i < 3; i++) {
        c = &D_00484350[k * 3 + 0x89 + i];
        if (c->b198_1) {
            if (c->f15A == 1) {
                vu0CopyVector(&c->f1D0, &ch->f1D0);
                c->f13C = ch->f13C;
            } else {
                c->f13C = 0;
                vu0CopyVector(&c->f1D0, (void *)0x700000C0);
            }
        }
    }
}
