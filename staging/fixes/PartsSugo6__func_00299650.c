/* func_00299650 (0x299650, 0x5A0): moves the board camera with the current player's right stick.
   Returns 0 when the pad is not read or both axes are within 0x40 of the centre, else 1. The
   stick (-1 .. 1) is turned by the camera's heading, times 10 and added to the camera's target;
   the target stays inside the board (1320 .. 6600 / 0 .. 2640 on the small one, 0 .. 6930 /
   0 .. 3960 on the big one) and the eye follows at the fixed offset D_0038D300.

   MATCH (batch 308, 360 / 360). What decided it:
   - the two-level pad test of func_001769A0 (MotionManager.c) in u8 inlines that return early:
     `daddiu v0, zero, 0x80` without a pragma; the pad index written out at each call;
   - max.s and min.s in one noreorder asm block (without noreorder:
     extra nops, 94.5%; as two one-instruction inlines 91.8%);
   - x and y declared before moved (s2 / s3 against s1);
   - the new target stored through a pointer of its own to the camera block (psp_look): the
     block's address is built once more, `addiu a1` and offsets from it.
   Edits outside the function: none (no data range, linkage, prototype or #include). It stays
   global: tu_0027C110.c declares it `int func_00299650(void)`. */

//@ func_00299650 0x299650
/* the pads, read through a pointer: each test loads the address again */
#define PSP_PAD ((Pad68 *)(u8 *)D_0043FA00)
typedef struct { u8 b[0x68]; } PspRd;           /* a pad record seen from its rd (+4) */
static inline int psp_on(int n) { if (!(PSP_PAD[n].f64 & 1)) { return 0; } return 1; }
static inline int psp_ok(int n) {
    if (!psp_on(n)) {
        return 0;
    }
    if ((PSP_PAD[n].f65 & 1) == 1) {
        return 1;
    }
    return 0;
}
/* the right stick (rd[4] / rd[5]); 0x80 = centre, also when the pad is not read */
static inline u8 psp_rx(int n) {
    if (!psp_ok(n)) {
        return 0x80;
    }
    return ((PspRd *)D_0043FA00[0].rd)[n].b[4];
}
static inline u8 psp_ry(int n) {
    if (!psp_ok(n)) {
        return 0x80;
    }
    return ((PspRd *)D_0043FA00[0].rd)[n].b[5];
}
/* v kept inside lo .. hi with the EE's max.s / min.s (noreorder, as vu0.h's blocks) */
static inline f32 psp_clamp(f32 v, f32 lo, f32 hi) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(v), "f"(lo), "f"(hi));
    return r;
}
/* moves the camera's target to p, the eye with it */
static inline void psp_look(QVec *p) {
    PsSub *c = &D_005C1290.s;
    vu0CopyVector(c->f240, p);
    vu0CopyVector(c->at, c->f240);
    vu0AddVector(c->eye, c->at, D_0038D300);
}
/* the pad of the player whose turn it is */
#define PSP_CUR (PS_G48->pl[SG_CUR].f04)
int func_0011BAB0(int x);       /* abs */

//== fix
int func_00299650(void) {
    QVec d;
    QVec mat[4];
    PsSub *s = &D_005C1290.s;
    QVec pos = {0};
    int x;
    int y;
    int moved = 0;
    f32 ang;
    if (!psp_ok(PSP_CUR)) {
        return 0;
    }
    x = -(psp_rx(PSP_CUR) - 0x80);
    y = -(psp_ry(PSP_CUR) - 0x80);
    if (func_0011BAB0(x) > 0x40) {
        pos.x = x / 128.0f;
        moved = 1;
    }
    if (func_0011BAB0(y) > 0x40) {
        pos.z = y / 128.0f;
        pos.z *= -1.0f;
        moved = 1;
    }
    if (!moved) {
        return 0;
    }
    vu0SubVector(&d, s->at, s->eye);
    vu0ScaleVector(&d, &d, -1.0f);
    vu0UnitMatrix(mat);
    ang = vu0Micro30(d.x, d.z);
    vu0Micro70(mat, mat, ang);
    vu0ApplyMatrix(&pos, mat, &pos);
    vu0ScaleVector(&pos, &pos, 10.0f);
    vu0AddVector(&pos, &pos, s->at);
    if (D_005C127A.size == 0) {
        pos.x = psp_clamp(pos.x, 1320.0f, 6600.0f);
        pos.z = psp_clamp(pos.z, 0.0f, 2640.0f);
    } else {
        pos.x = psp_clamp(pos.x, 0.0f, 6930.0f);
        pos.z = psp_clamp(pos.z, 0.0f, 3960.0f);
    }
    psp_look(&pos);
    return 1;
}
