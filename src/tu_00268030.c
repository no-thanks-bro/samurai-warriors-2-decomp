/* tu_00268030: written from scratch as a staging file (batch 214), a C unit since batch 215.
   The file map's row 0x268030-0x2691D0 (5 functions); no .data / .rodata / .bss of its own in
   C (its record D_00583488 lies in tu_001FEBA0's HUD block and stays extern). Boundary:
   docs/notes/batch214.md, "Unit boundary - tu_00268030". All C since batch 313.

   The battle HUD's officer box: the part of 0x3C0 bytes at 0x8010 of each of tu_001FEBA0's two
   frame buffers (T268Part, twelve sprites) and the record D_00583488 (T268Rec) that says which
   officer it shows and for how many frames. tu_001D34B0's func_001D37B0 starts it
   (func_002690B0: an officer of the base table, his gauge, side and kind) and stops it
   (func_002691A0); tu_001FEBA0's func_00204350 sets the part up at the start of a battle
   (func_00268130, with a parts object of D_00583100.cp[]) and its func_00204790 draws it each
   frame (func_00268A00: a frame, a gauge with a shown value that counts down to the real one,
   the officer's name and his kind's glyph); func_00268030 hides it again. */

#include "common.h"
#include "types.h"          /* QVec, Unit88, Chara, D_004E5BE0, func_00107040 */
#include "macros.h"         /* SPR, SCE_GS_SET_* */
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "cmnparts.h"       /* CpObj, func_001AEAF0, func_001AF1F0, func_001AF920, func_001AFF60 */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */

/* ---- types ---- */

/* textured sprite (tu_00260250.c's T260Quad): texture header (func_00105910), RGBAQ,
   UV / XYZ2 twice */
typedef struct {
    u64 hdr[4];         /* 0x00 */
    u64 rgbaq;          /* 0x20 */
    u64 uv0;            /* 0x28 */
    u64 xyz0;           /* 0x30 */
    u64 uv1;            /* 0x38 */
    u64 xyz1;           /* 0x40 */
    u64 pad48;
} T268Quad;             /* 0x50 */

/* the unit's part of a frame buffer (tu_001FEBA0's T1FEBuf.f8010); image ids as
   func_00268130 sets them up */
typedef struct {
    T268Quad q[12];     /* 0x000 0..1 0x3F3F, 2..4 the font (name / glyph), 5 0x3F2A,
                           6..7 0x3F29 (the gauge), 8..10 0x3EF5, 11 0x3F3D (the frame) */
} T268Part;             /* 0x3C0 */

/* a frame buffer of tu_001FEBA0 (T1FEBuf, 0xDDD0) as this unit uses it */
typedef struct {
    u8 pad0000[0x8010];
    T268Part part;      /* 0x8010 */
} T268Buf;

/* the HUD block at 0x583100 (tu_001FEBA0's T1FEHud) as this unit reads it */
typedef struct {
    CpObj cp[2];        /* 0x000 a parts object per frame buffer */
    T268Buf *buf[2];    /* 0x2E0 the two frame buffers (= D_005833E0) */
} T268Hud;

/* the box's record (D_00583488, the HUD block + 0x388) */
typedef struct {
    u16 f0;             /* 0x0 frames left (180), 0 = hidden */
    u16 f2;             /* 0x2 the officer's index in the base table (D_004C7850) */
    s16 f4;             /* 0x4 his gauge's value */
    s16 f6;             /* 0x6 the value shown (counts down to f4) */
    s16 f8;             /* 0x8 the gauge's cap */
    u16 fA;             /* 0xA his name (two ids of the base record) */
    u16 fC;             /* 0xC */
    u8 fE;              /* 0xE his side (1 / 2 colour the gauge) */
    u8 fF;              /* 0xF his kind (the glyph) */
} T268Rec;

/* the start of a base-table record (sc_ubase.h UBaseRec, 0x2C) */
typedef struct {
    u16 id;             /* 0x0 */
    u16 f2;             /* 0x2 */
} T268Off;

/* a D_004E5BE0.e[] record (Obj4F5940, 0xC0; tu_00250FD0.c's T250E) */
typedef struct {
    u8 pad00[0x10];
    Unit88 *f10;        /* 0x10 the unit (f79 = side, flags bit 11) */
    Chara *f14;         /* 0x14 its character (f118 = kind) */
    u8 pad18[0x68 - 0x18];
    UBaseRec *f68;      /* 0x68 its record in the base table */
    u8 pad6C[0x80 - 0x6C];
    s16 f80;            /* 0x80 the gauge's cap */
    s16 f82;            /* 0x82 the gauge's value */
    s16 f84;            /* 0x84 */
    u8 pad86[0xB8 - 0x86];
    u32 fB8;            /* 0xB8 flags */
    u8 padBC[4];
} T268E;                /* 0xC0 */
#define T268_E(i) ((T268E *)&D_004E5BE0.e[i])

/* screen positions (tu_00260250.c's T260_X / T260_Y); func_00268A00 writes them as constants,
   as if SPR 0x154 were 2 */
#define T268_X(v) ((v) * 16 + 0x7000)
#define T268_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T268_Y2(v) (((v) * 16 - 0xE00) / 2 + 0x8000)
#define T268_XYZ(x, y) SCE_GS_SET_XYZ(x, y, 0xFFFE)

/* ---- data ---- */

extern T268Hud D_00583100;      /* .bss (tu_001FEBA0) */
extern T268Buf *D_005833E0[];   /* .bss = D_00583100.buf (a second symbol) */
extern T268Rec D_00583488;      /* .bss the box's record (tu_001FEBA0's block) */
extern u64 D_004E3070[];        /* .bss texture pack handles (cmnparts.c CpTex) */
extern u8 D_004E2FBE[];         /* .bss the name id of each kind (ScenePreBattle.c) */

/* the font state of the asm side (cmnparts.c's CpFont D_00361E70) */
typedef struct {
    u64 tex;            /* 0x00 */
    u64 tex2;           /* 0x08 second texture handle (-1 = none) */
} T268Font;
extern T268Font D_00361E70;
extern u64 D_00361E78[];
extern u16 D_00361E98[];
extern u16 D_00361E9A[];

int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, f32 sx, f32 sy, int e, u32 *out);
void func_001AA340(u64 *p, int x, int y, int z, int w, int h, int a, int f, int g);
static void func_00268030(void);

/* the font's texture (cmnparts.c func_001B0B10 writes it with one `t =` per arm; here the arms
   return: inside func_00268130's loop only this form keeps the original's `b` to the join after
   the second arm, after the loop both forms give the same code) */
static inline u64 T268_FontTex(void) {
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    if (t == -1) {
        return D_00361E70.tex;
    }
    if (n != 0) {
        return D_00361E70.tex;
    }
    return t;
}

/* ---- functions ---- */

/* hide the box: the record cleared, both parts' sprites moved off */
//@ func_00268030 0x268030
static void func_00268030(void) {
    T268Rec *const r = &D_00583488;
    T268Part *p;
    int i;
    r->f0 = 0;
    r->f2 = 0;
    r->f4 = 0;
    r->f6 = 0;
    r->f8 = 0;
    r->fC = 0;
    r->fA = 0;
    r->fE = 0;
    r->fF = 0;
    for (i = 0; i < 2; i++) {
        p = &D_00583100.buf[i]->part;
        p->q[11].xyz0 = 0;
        p->q[11].xyz1 = 0;
        func_001AF920(&D_00583100.cp[i]);
        p->q[8].xyz0 = 0;
        p->q[8].xyz1 = 0;
        p->q[9].xyz0 = 0;
        p->q[9].xyz1 = 0;
        p->q[10].xyz0 = 0;
        p->q[10].xyz1 = 0;
        p->q[5].xyz0 = 0;
        p->q[5].xyz1 = 0;
        p->q[7].xyz0 = 0;
        p->q[7].xyz1 = 0;
        p->q[6].xyz0 = 0;
        p->q[6].xyz1 = 0;
        p->q[0].xyz0 = 0;
        p->q[0].xyz1 = 0;
        p->q[1].xyz0 = 0;
        p->q[1].xyz1 = 0;
        p->q[3].xyz0 = 0;
        p->q[3].xyz1 = 0;
        p->q[4].xyz0 = 0;
        p->q[4].xyz1 = 0;
        p->q[2].xyz0 = 0;
        p->q[2].xyz1 = 0;
    }
}

/* set a part up at the start of a battle (each sprite placed, then moved off until drawn) */
//@ func_00268130 0x268130
void func_00268130(T268Part *p, CpObj *o) {
    T268Rec *const r = &D_00583488;
    T268Quad *q;
    int i;
    r->f0 = 0;
    r->f2 = 0;
    r->f4 = 0;
    r->f6 = 0;
    r->f8 = 0;
    r->fC = 0;
    r->fA = 0;
    r->fE = 0;
    r->fF = 0;
    q = &p->q[11];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F3D), 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x1B08, 0x708);
    q->uv1 = SCE_GS_SET_UV(0x1E88, 0xA08);
    q->xyz0 = T268_XYZ(T268_X(0x11), T268_Y(0x19));
    q->xyz1 = T268_XYZ(T268_X(0x49), T268_Y(0x51));
    q->xyz0 = 0;
    q->xyz1 = 0;
    func_001AEAF0(o, 0x13, 0x14, 0, 0x2D, 0x32, 0x80, 0, 1);
    func_001AF920(o);
    q = &p->q[8];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EF5), 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x388, 0x988);
    q->uv1 = SCE_GS_SET_UV(0x4F8, 0xA48);
    q->xyz0 = T268_XYZ(T268_X(0x2D), T268_Y(0x23));
    q->xyz1 = T268_XYZ(T268_X(0x45), T268_Y(0x31));
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &p->q[9];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EF5), 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x508, 0x988);
    q->uv1 = SCE_GS_SET_UV(0x588, 0xA48);
    q->xyz0 = T268_XYZ(T268_X(0x45), T268_Y(0x23));
    q->xyz1 = T268_XYZ(T268_X(0x4D), T268_Y(0x31));
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &p->q[10];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3EF5), 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x588, 0x988);
    q->uv1 = SCE_GS_SET_UV(0x788, 0xA48);
    q->xyz0 = T268_XYZ(T268_X(0x45), T268_Y(0x23));
    q->xyz1 = T268_XYZ(T268_X(0x65), T268_Y(0x31));
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &p->q[5];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F2A), 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x888, 0xB08);
    q->uv1 = SCE_GS_SET_UV(0x8E8, 0xB68);
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y(0x26));
    q->xyz1 = T268_XYZ(T268_X(0x4B), T268_Y(0x2E));
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &p->q[7];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F29), 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x808, 0xB08);
    q->uv1 = SCE_GS_SET_UV(0x878, 0xB68);
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y(0x26));
    q->xyz1 = T268_XYZ(T268_X(0x4B), T268_Y(0x2E));
    q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x4E, 0x3F800000);
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &p->q[6];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F29), 0);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->uv0 = SCE_GS_SET_UV(0x808, 0xB08);
    q->uv1 = SCE_GS_SET_UV(0x868, 0xB68);
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y(0x26));
    q->xyz1 = T268_XYZ(T268_X(0x4B), T268_Y(0x2E));
    q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x28, 0x3F800000);
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &p->q[0];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F3F), 0);
    q->xyz0 = 0;
    q->xyz1 = 0;
    q = &p->q[1];
    func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F3F), 0);
    q->xyz0 = 0;
    q->xyz1 = 0;
    for (i = 0; i < 2; i++) {
        q = &p->q[3] + i;
        func_00105910(q->hdr, T268_FontTex(), 1);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    q = &p->q[2];
    func_00105910(q->hdr, T268_FontTex(), 1);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q->xyz0 = 0;
    q->xyz1 = 0;
}

/* draw the box into this frame's buffer (or hide it when its time is up): the frame, the gauge
   (cap r->f8 = 300 pixels; the shown value f6 counts down to f4), the kind's glyph and the
   officer's name, and a bar behind the name as long as both */
//@ func_00268A00 0x268a00
void func_00268A00(void) {
    T268Rec *const r = &D_00583488;
    T268Part *p;
    CpObj *o;
    T268Quad *q;
    QVec v;
    u32 out;
    int f;
    int n;
    int i;
    int x;
    int l;
    int lw;
    f32 m;
    f32 sc;
    f32 w;
    f32 s;
    if (r->f0 == 0) {
        func_00268030();
        return;
    }
    f = SPR(int, 0x150);
    p = &D_005833E0[f]->part;
    {
        CpObj *t = &D_00583100.cp[f];
        o = *(CpObj **)&t;  /* a copy the compiler does not look through: r->fF is loaded after the stores to o */
    }
    if (r->f4 < r->f6) {
        r->f6--;
    }
    m = (f32)r->f8;
    sc = m / 1000.0f;
    w = 300.0f * sc;
    lw = (int)w;
    l = (int)(w * (f32)r->f6 / m);
    s = sc * ((f32)r->f4 / m);
    q = &p->q[11];
    q->xyz0 = T268_XYZ(T268_X(0x11), T268_Y2(0x19));
    q->xyz1 = T268_XYZ(T268_X(0x49), T268_Y2(0x51));
    o->f150 = T268_XYZ(T268_X(0x13), T268_Y2(0x16));
    o->f160 = T268_XYZ(T268_X(0x40), T268_Y2(0x4F));
    func_001AF1F0(o, r->fF, 1);
    q = &p->q[8];
    q->xyz0 = T268_XYZ(T268_X(0x2D), T268_Y2(0x23));
    q->xyz1 = T268_XYZ(T268_X(0x45), T268_Y2(0x31));
    q = &p->q[9];
    q->xyz0 = T268_XYZ(T268_X(0x45), T268_Y2(0x23));
    q->xyz1 = T268_XYZ(T268_X(lw + 0x45), T268_Y2(0x31));
    q = &p->q[10];
    q->xyz0 = T268_XYZ(T268_X(lw + 0x45), T268_Y2(0x23));
    q->xyz1 = T268_XYZ(T268_X(lw + 0x65), T268_Y2(0x31));
    q = &p->q[5];
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    q->xyz1 = T268_XYZ(T268_X(lw + 0x43), T268_Y2(0x2E));
    q = &p->q[7];
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    q->xyz1 = T268_XYZ(T268_X((int)(300.0f * s) + 0x43), T268_Y2(0x2E));
    if (r->fE == 1) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x4E, 0x3F800000);
    } else if (r->fE == 2) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0xC0, 0x4E, 0x4E, 0x3F800000);
    }
    q = &p->q[6];
    q->xyz0 = T268_XYZ(T268_X(0x43), T268_Y2(0x26));
    q->xyz1 = T268_XYZ(T268_X(l + 0x43), T268_Y2(0x2E));
    if (r->fE == 1) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0x49, 0x4E, 0x28, 0x3F800000);
    } else if (r->fE == 2) {
        q->rgbaq = SCE_GS_SET_RGBAQ(0xC0, 0xC0, 0x4E, 0x28, 0x3F800000);
    }
    v.x = 72.0f;
    v.y = 46.0f;
    v.w = 0.0f;
    v.z = 0.0f;
    x = 0;
    n = func_001B04F0(p->q[2].hdr, D_004E2FBE[r->fE], &v, 5, 0x80, 16.0f, 16.0f, 1, &out);
    for (i = n; i < 1; i++) {
        q = &p->q[2] + i;
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    x += out + 0x10;
    v.x = (f32)(x + 0x48);
    n = func_001AFF60(p->q[3].hdr, r->fA, r->fC, &v.x, 5, 0x80, 16.0f, 16.0f, 1, &out);
    for (i = n; i < 2; i++) {
        q = &p->q[3] + i;
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    x += out;
    func_001AA340(p->q[0].hdr, 0x37, 0x2B, 0, x + 0x26, 0x18, 0x80, 1, 1);
    r->f0--;
}

/* show officer k's box for 180 frames (when he is active and his unit has flag 0x800); r const
   (one base register for all stores, guide section 6), the base record read into b first and
   the index stored right after f0 (the loads of f84 / f82 / f80 then fall where the original
   has them) */
//@ func_002690B0 0x2690b0
void func_002690B0(int k) {
    T268Rec *const r = &D_00583488;
    T268E *e = T268_E(k);
    UBaseRec *b;
    if (!(e->fB8 & 2) && (e->fB8 & 0x80) && (e->f10->flags & 0x800)) {
        b = e->f68;
        r->f0 = 0xB4;
        r->f2 = b - D_004C7850[0];
        r->f4 = e->f82;
        r->f6 = e->f84;
        r->f8 = e->f80;
        r->fC = ((T268Off *)b)->f2;
        r->fA = ((T268Off *)b)->id;
        r->fE = e->f10->f79;
        r->fF = e->f14->f118;
        if (r->f2 >= 0x239 && r->f2 < 0x23C) {
            r->fF = 0x23;
        }
    }
}

/* restart the box's time when it shows base record id */
//@ func_002691A0 0x2691a0
void func_002691A0(int id) {
    T268Rec *const r = &D_00583488;
    if (r->f2 == id) {
        r->f0 = 0xB4;
        r->f4 = 0;
        r->f6 = 0;
    }
}
