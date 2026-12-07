/* tu_00300360 group A: 0x3077F0-0x309350 (48 functions). Staging file (batch 110).
   The unit tu_00300360 (0x300360-0x30B0B0, one source file, batch 107) is in the build as
   src/tu_00300360.c; its C ends at 0x3077F0. This file is the next part of it and goes in place
   of the INCLUDE_ASM lines of 0x3077F0-0x309110 at the promotion (docs/notes/batch110.md,
   promotion list). Types, data and helpers marked "from src/tu_00300360.c" are copies of the
   unit's own (the promotion drops them); func_00300360 / func_00302500 are static C copies of
   the unit's static functions (callers keep registers across them only when they are static and
   defined above).
   Stage-object action types 16-21 of ObjAction.c's type table D_0038DDC0 (rows 0x38E0C0 ...
   0x38E1B0):
   - type 16: cell switches (per entry a D_005E8B70 mask, func_00190FE0): init func_003077F0,
     f0C func_00307AA0, f14 iterator func_00307830 (objects of the matching cells), f1C
     func_00307B10, f20 / f24 save / restore func_00307BD0 / func_00307C60 (bits in
     types.h's D_0058DBA0 + 0x278 / + 0x508, then func_0018F2C0 on the cells);
   - type 17: a spawner group (T302Grp D_0036DDE0, fn func_00308030 = a sound at the object):
     the wrappers func_00307DB0 (ObjAction) ... func_003081E0, f14 iterator func_00307E00;
   - type 18: the D_005E8B30 block (0x40): a random effect in an area or at the object while a
     player is near (func_003084C0, helpers func_00308290 / func_00308390 / func_00308450);
     the u8 D_0039C7A4 (f20 / f24 / f28);
   - type 19: action slot counters (func_00308760 ... func_00308910, .sdata table D_0039C288);
   - type 20: falling parts (D_005E8310 = 2 x 16 bodies of 0x40, physics of func_00301530):
     init func_00308B40 (D_005E8B10), f08 func_00308B70, draw func_00308A80 (.data table
     D_0036DFA0), f18 func_00308B80, f1C func_00308D80;
   - type 21: a spawner group (T302Grp D_0036DEB0, fn func_00309110 = a player's camera shake
     when the player stands on a cell of the row's kind; D_005E8300 = 0x10 bytes of parameters):
     func_00308FE0 (ObjAction), func_00309000 ... func_003090B0. */

#include "common.h"
#include "types.h"          /* Obj70, Chara D_00484350, Rec240 D_004C4130, GameState, QVec */
#include "vu0.h"
#include "macros.h"         /* SPR */
#include "MotionManager.h"  /* Eff, func_001776A0 */
#include "ObjAction.h"      /* func_002BB340, func_002BB320 */

/* ---- types ---- */

/* from src/tu_00300360.c */
typedef QVec Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Vec f00; Vec f10; } PQ301;

/* from src/tu_00300360.c: the player loop counter and the camera flag view of D_004C4130 */
typedef enum { T304_0 } T304Idx;
typedef struct { u8 pad[0x230]; s8 b0 : 1; s8 rest : 7; u8 pad2[0xF]; } T304Cam;

/* from src/tu_00300360.c: ObjAction.c's running action slot (0x0C bytes, D_005C4820[50]) */
typedef struct {
    Obj70 *obj;         /* 0x00 */
    f32 f4;             /* 0x04 timer */
    u8 f8;              /* 0x08 action type, 0x1E = free */
    u8 f9;              /* 0x09 state 0..3 */
    u8 fA;              /* 0x0A sound slot / event index, 0xFF = none */
    u8 fB;              /* 0x0B */
} ActSlot;

/* from src/tu_00300360.c: ObjAction.c's OaRec, the func_002081F0 record's two vectors */
typedef struct { QVec a; QVec b; } T305Box;
typedef struct { u8 pad[0x10]; T305Box box; } T302ORec;

/* from src/tu_00300360.c: a row of a spawner group (0x30) */
typedef struct {
    u8 f00;             /* 0x00 count */
    u8 f01;             /* 0x01 */
    u8 pad02[2];
    f32 f04;            /* 0x04 */
    f32 f08;            /* 0x08 mean x */
    f32 f0C;            /* 0x0C mean z */
    u8 d00;             /* 0x10 stage */
    u8 d01;             /* 0x11 row index */
    u8 d02;             /* 0x12 */
    u8 d03;             /* 0x13 cell kind (func_00190F50) */
    u8 d04;             /* 0x14 */
    u8 d05;             /* 0x15 effect record */
    u8 d06;             /* 0x16 0 = random cell, else near a player */
    u8 pad17;
    u16 d08;            /* 0x18 count min */
    u16 d0A;            /* 0x1A count max */
    f32 d0C;            /* 0x1C interval */
    f32 d10, d14;       /* 0x20 random start range */
    f32 d18;            /* 0x28 */
    f32 d1C;            /* 0x2C */
} T302Rec;

/* from src/tu_00300360.c: a spawner group (0xD0) */
typedef struct {
    void (*fn)(u8 *row, ActSlot *s);    /* 0x00 */
    u8 f04;             /* 0x04 action type */
    u8 f05;             /* 0x05 current row */
    u8 pad06[0xA];
    T302Rec rec[4];     /* 0x10 */
} T302Grp; /* 0xD0 */

/* from src/tu_00300360.c: func_00302F90's collector (the type of func_001907E0's callback) */
typedef struct {
    u8 *f0;             /* 0x00 */
    u16 n;              /* 0x04 */
    u16 list[0x15];     /* 0x06 */
} T302Col;

/* from src/tu_00300360.c: an effect parameter record (0x48) at D_0039C4F0 + 0x10 */
typedef struct { u8 pad[0x39]; u8 f39; u8 pad3A[0xE]; } T302Fx;

/* from src/tu_00300360.c: func_00191510's x / z pair */
typedef struct { f32 x; f32 z; } T302XZ;

/* from src/tu_00300360.c: func_002081F0's record (types.h Rec2081F0 with the word at 0x2) */
typedef struct {
    u16 f0;
    u16 f2;             /* 0x2 count of func_002F50B0 ids */
    u16 f4;             /* 0x4 number of entries */
    u8 pad6[0x30 - 6];
    u16 e[1];           /* 0x30 first entry */
} T302Hdr;

/* from src/tu_00300360.c: an entry of the func_002081F0 record (a part of the object);
   NEW here: the flags word at 0xC (was pad08[8]; func_00308D80) */
typedef struct {
    u16 id;             /* 0x00 */
    u8 pad02[2];
    f32 f4;             /* 0x04 angle of the part's start matrix */
    u8 pad08[4];
    u32 fC;             /* 0x0C flags: 1 = at the object's position, 2 = no start angle */
    QVec f10;           /* 0x10 the part's offset */
} T305Ent;

/* from src/tu_00300360.c: the physics object of func_003013E0 / func_00301530 / func_00301510;
   CHANGED here: f124 is f32 (func_00308B80 stores a float; func_003069D0's `c.f124 = 0` is the
   same `sw $zero` either way) */
typedef struct {
    u8 pad000[0x110];
    QVec *pos;          /* 0x110 the body (pos, rot, v, spin) */
    void *box;          /* 0x114 (T305Box *) */
    QVec *f118;         /* 0x118 */
    void **fn;          /* 0x11C callback table (D_003981A0 / D_003981B0) */
    f32 f120;           /* 0x120 */
    f32 f124;           /* 0x124 */
    int f128;           /* 0x128 */
    int f12C;           /* 0x12C */
} T305Phys; /* 0x130 */

/* (new) the context of the type 16 / 17 iterators func_00307830 / func_00307E00 (0x10) */
typedef struct {
    u8 *p;                          /* 0x0 the action entry's data (byte 0 = row / mask index) */
    int (*fn)(u32 id, void *arg);   /* 0x4 ObjAction's per-object test */
    void *arg;                      /* 0x8 */
    int n;                          /* 0xC objects accepted */
} T307It;

/* (new) the context of func_00307A20's cell walk (8 bytes) */
typedef struct {
    u32 mask;           /* 0x0 func_00190FE0 mask */
    int on;             /* 0x4 func_0018F2C0 */
} T307Set;

/* (new) the parameter block of action type 18 (D_005E8B30, 0x40; func_00308260 copies it) */
typedef struct {
    u8 fx0;             /* 0x00 effect record at the object (func_00308290) */
    u8 fx1;             /* 0x01 effect record in the area (func_00308390) */
    u8 snd;             /* 0x02 sound of func_00308290 (+ 0x700) */
    u8 pad03;
    f32 chance;         /* 0x04 chance of the object effect */
    f32 t0, t1;         /* 0x08 wait range (scaled by the slot's random byte) */
    QVec a;             /* 0x10 the effect's two points in the object's frame */
    QVec b;             /* 0x20 */
    f32 x0, z0, x1, z1; /* 0x30 the area (grown by 5000 for the player test) */
} T308Par;

/* (new) the parameter block of action type 20 (D_005E8B10, 0x20; func_00308B40 copies it) */
typedef struct {
    QVec f00;           /* 0x00 (T305Phys.f118) */
    f32 f10;            /* 0x10 start height offset */
    f32 f14;            /* 0x14 (T305Phys.f120) */
    f32 f18;            /* 0x18 (T305Phys.f124) */
    u8 pad1C[4];
} T308Fall;

/* (new) a falling body of action type 20 (D_005E8310[2][16], 0x40) */
typedef struct {
    QVec pos;           /* 0x00 */
    QVec rot;           /* 0x10 quaternion */
    QVec v;             /* 0x20 velocity */
    QVec spin;          /* 0x30 */
} T308Body;

/* (new) the parameter block of action type 21 (D_005E8300, 0x10; func_00309000 copies it) */
typedef struct {
    f32 t;              /* 0x00 shake time (60 frames per unit) */
    int snd;            /* 0x04 sound (+ 0x700) */
    u8 pad08[8];
} T309Par;

/* ---- data ---- */

extern u32 D_0039C7A8;              /* .sbss number of D_005E8B70 entries */
extern u32 D_005E8B70[16];          /* .bss 0x40: type 16's cell masks */
extern const int D_00398150[];      /* .rodata (asm) per object kind: 1 = never */
extern T302Grp D_0036DDE0;          /* .data type 17's spawner group (fn func_00308030) */
extern T302Grp D_0036DEB0;          /* .data type 21's spawner group (fn func_00309110) */
extern u8 D_0039C7A4;               /* .sbss type 18's saved byte (effect f96) */
extern T308Par D_005E8B30;          /* .bss */
extern void (*D_0039C288[2])(Obj70 *o);     /* .sdata {NULL, func_00308700} */
extern T308Body D_005E8310[2][16];  /* .bss */
extern T308Fall D_005E8B10;         /* .bss */
extern int D_0039C7A0;              /* .sbss type 20's next body set */
extern void *D_003981B0[];          /* .rodata (asm) tu_00300B80's callback table */
extern T309Par D_005E8300;          /* .bss */

/* ---- functions of other units ---- */

void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);  /* tu_00151020.c (local there) */
int func_00190F50(u8 *cell, u8 k);
void func_001907E0(int (*fn)(u8 *cell, T302Col *c), T302Col *c);     /* Stage (asm): for each cell */
void func_00191510(T302XZ *d, QVec *pos);                           /* Stage (asm) */
int func_00190FE0(u8 *cell, u32 mask);      /* tu_00190F10 (asm): the cell has a bit of mask */
int func_001910F0(u8 *out, u8 *cell);       /* tu_00190F10 (asm): grid zone and cell of a cell */
void func_0018EE10(void);                   /* Field.c */
void func_0018F2C0(u8 *c, int on);          /* Field.c */
void func_002065B0(void *o, int id, void *m, f32 t);                /* tu_00332E20.c's declaration */
void func_002E9E20(int h, f32 a, f32 b, f32 c, f32 d, f32 e);
void func_002F5020(u32 k, u8 mode);         /* tu_002F3C20 (asm) */
void func_002F5340(u32 k);                  /* tu_002F3C20 (asm) */
void *func_00210650(int id);                /* tu_00210220 (asm); StgTexture.c's declaration */
void func_002DCC20(Rec0F0 *r, u32 t);       /* tu_002DC670 (asm): camera shake */
/* ObjAction.c */
ActSlot *func_002BA7D0(int i);
void func_002BA7F0(int i);
ActSlot *func_002BAAA0(int i, int a1);
ActSlot *func_002BA840(Obj70 *o);
void func_002BA880(Obj70 *o);
ActSlot *func_002BAB70(int a0, Obj70 *o, int a2);
u8 *func_002BB300(int i);
f32 func_002BB490(void);
int func_002BB2A0(int n);

/* this unit (src/tu_00300360.c) */
void func_003004E0(Vec *d, Vec *a, Vec *b);
void func_003006E0(void *a, void *b, QVec *q);  /* asm */
void func_003008A0(QVec *d, QVec *v);           /* asm */
void func_00301A30(PQ301 *pq, Mat *out);
void func_00301510(T305Phys *c, f32 dt);        /* asm */
int func_00301530(T305Phys *c, QVec *n, f32 dt);    /* asm */
void func_00302F50(T302Grp *g);
void func_00303080(T302Grp *g, u8 *data, u32 size);
int func_00303190(T302Grp *g, u8 *data);
int func_003031A0(T302Grp *g, ActSlot *s);
int func_00303550(T302Grp *g, Obj70 *o, int st);
void func_00303CF0(T302Grp *g, u8 *k, int v);
int func_00303D10(T302Grp *g, u8 *k);         /* src: u8 (see the notes) */
int func_00309990(Obj70 *o, int st);            /* asm (group B) */
int func_00309B30(Obj70 *o, int st);            /* asm (group B) */

/* this file, defined further down */
static int func_00307890(u8 *cell, T307It *it);
static int func_00307A50(u8 *cell, T307Set *c);
static int func_00307E50(u8 *cell, T307It *it);

/* ---- helpers ---- */

/* from src/tu_00300360.c */
#define OBJ_POS(o) ((QVec *)((u8 *)(o) + 0x30))
#define SPR_C0 ((QVec *)0x700000C0)

/* (new) ObjAction.c's OBJ_SEEN: the scratchpad bit per stage object (0x50 bytes) */
#define OBJ_SEEN ((u8 *)0x700001E0)
/* (new) Obj70's byte at 0x67 (types.h: pad67): type 19's "counted" flag */
#define OBJ_F67(o) ((o)->pad67)        /* types.h: pad67 is a real member (f67) */

/* from src/tu_00300360.c: ObjAction.c's act_on: 1 for state 0 / 2 */
static inline int act_on(u8 a1)
{
    int on;

    switch (a1) {
    case 0:
    case 2:
        on = 1;
        break;
    case 1:
    case 3:
        on = 0;
        break;
    default:
        on = 0;
        break;
    }
    return on;
}

/* from src/tu_00300360.c: the stage's random generator (SPR 0x15C) */
static inline u32 t302_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* from src/tu_00300360.c: an effect parameter record by index (+ 0x10 first) */
static inline T302Fx *t305_fx(T302Fx *t, int i)
{
    return &t[i];
}

/* copy of src/tu_00300360.c's func_00300360: random in lo..hi */
static f32 func_00300360(f32 lo, f32 hi)
{
    return lo + (hi - lo) * (f32)t302_rand() / 65535.0f;
}

/* copy of src/tu_00300360.c's func_00302500: is a player inside the x / z box lo..hi */
static int func_00302500(f32 *lo, f32 *hi)
{
    T304Idx i;

    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (!(D_00484350[i].f40.x < lo[0]) && !(hi[0] < D_00484350[i].f40.x) &&
                !(D_00484350[i].f40.z < lo[1]) && !(hi[1] < D_00484350[i].f40.z)) {
                break;
            }
        }
    }
    return i != 2;
}

/* ---- functions ---- */

/* ==== action type 16: cell switches ==== */

/* the type's f00: the cell masks */
//@ func_003077F0 0x3077F0
void func_003077F0(u8 *data, u32 size)
{
    D_0039C7A8 = size / 4;
    func_00118E30(D_005E8B70, data, size);
}

/* the type's f14: how many objects of the entry's cells fn accepts */
//@ func_00307830 0x307830
int func_00307830(u8 *p, int (*fn)(u32, void *), void *arg)
{
    T307It it;

    if (p[0] < D_0039C7A8) {
        it.p = p;
        it.fn = fn;
        it.arg = arg;
        it.n = 0;
        func_001907E0((int (*)(u8 *, T302Col *))func_00307890, (T302Col *)&it);
        return it.n;
    }
    return 0;
}

/* func_001907E0's callback: the objects of the cell's 10 x 10 grid square */
//@ func_00307890 0x307890
static int func_00307890(u8 *cell, T307It *it)
{
    u8 b[2];
    int zone;
    int x0;
    int y0;
    int x;
    int y;
    int yy;
    ObjNode *n;

    func_00118920(OBJ_SEEN, 0x50);
    if (func_00190FE0(cell, D_005E8B70[it->p[0]])) {
        zone = func_001910F0(b, cell);
        x0 = b[0] * 10;
        y0 = b[1] * 10;
        for (y = 0; y < 10; y++) {
            yy = y0 + y;
            for (x = 0; x < 10; x++) {
                for (n = func_00194990(zone, x0 + x, yy); n; n = n->next) {
                    u32 id = n->id;
                    u8 *bp = OBJ_SEEN + (id >> 3);
                    u8 m = 1 << (id & 7);
                    if (!(m & *bp)) {
                        *bp |= m;
                        if (it->fn(id, it->arg)) {
                            it->n++;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

/* set the cells of the mask on / off */
//@ func_00307A20 0x307A20
static void func_00307A20(u32 mask, int on)
{
    T307Set c;

    c.mask = mask;
    c.on = on;
    func_001907E0((int (*)(u8 *, T302Col *))func_00307A50, (T302Col *)&c);
}

//@ func_00307A50 0x307A50
static int func_00307A50(u8 *cell, T307Set *c)
{
    if (func_00190FE0(cell, c->mask)) {
        func_0018F2C0(cell, c->on);
    }
    return 1;
}

void func_00307C60(int i, u8 *p, u8 on);

/* the type's f0C */
//@ func_00307AA0 0x307AA0
int func_00307AA0(int i, u8 *p, u8 st)
{
    func_00307C60(i, p, act_on(st) ? 0 : 1);
    return 1;
}

/* the type's f1C */
//@ func_00307B10 0x307B10
int func_00307B10(Obj70 *o, int st)
{
    u16 id = o->f54;
    int k = func_002081B0(id, 10);
    u8 kind = func_002081B0(id, 2);

    if (D_00398150[kind]) {
        return 0;
    }
    if (func_002BB2A0(k) && func_002BB320(k) == 10) {
        return 0;
    }
    return func_00309990(o, st);
}

/* the type's f20: the entry's switch bit */
//@ func_00307BD0 0x307BD0
u8 func_00307BD0(int i, u8 *p)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f10A;
    int k;
    StageHdrEnt *e;

    for (k = 0; k < n; k++) {
        e = &h->f10C[k];
        if (e->fB == *p) {
            return (D_0058DBA0[0x278 + (k >> 3)] & (u8)(1 << (k % 8))) != 0;
        }
    }
    return 0;
}

/* the type's f24: set the entry's switch bit and its cells */
//@ func_00307C60 0x307C60
void func_00307C60(int i, u8 *p, u8 on)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f10A;
    int k;
    StageHdrEnt *e;

    for (k = 0; k < n; k++) {
        e = &h->f10C[k];
        if (e->fB == *p) {
            /* types.h's one array (Field.c's spelling): with two externs for 0x58DE18 /
               0x58E0A8 MWCC moves the second load above the first store */
            if (on == 1) {
                D_0058DBA0[0x278 + (k >> 3)] |= (u8)(1 << (k % 8));
                D_0058DBA0[0x508 + (k >> 3)] |= (u8)(1 << (k % 8));
            } else {
                D_0058DBA0[0x278 + (k >> 3)] &= ~(u8)(1 << (k % 8));
                D_0058DBA0[0x508 + (k >> 3)] &= ~(u8)(1 << (k % 8));
            }
            break;
        }
    }
    func_00307A20(D_005E8B70[*p], on == 1);
    func_0018EE10();
}

/* ==== action type 17: spawner group D_0036DDE0 ==== */

/* the wrappers of one spawner group (type 21 has the same with D_0036DEB0) */
#define T307_RESET(name, G)                                                     \
    void name(void) { func_00302F50(&G); }
#define T307_F00(name, G)                                                       \
    void name(u8 *data, u32 size) { func_00303080(&G, data, size); }
#define T307_F08(name, G)                                                       \
    int name(int i, u8 *data) { return func_00303190(&G, data); }
#define T307_F18(name, G)                                                       \
    int name(ActSlot *s) { return func_003031A0(&G, s); }

/* ObjAction's reset */
//@ func_00307DB0 0x307DB0
T307_RESET(func_00307DB0, D_0036DDE0)
//@ func_00307DD0 0x307DD0
T307_F00(func_00307DD0, D_0036DDE0)

/* the type's f14 */
//@ func_00307E00 0x307E00
int func_00307E00(u8 *p, int (*fn)(u32, void *), void *arg)
{
    T307It it;

    it.p = p;
    it.fn = fn;
    it.arg = arg;
    it.n = 0;
    func_00118920(OBJ_SEEN, 0x50);
    func_001907E0((int (*)(u8 *, T302Col *))func_00307E50, (T302Col *)&it);
    return it.n;
}

//@ func_00307E50 0x307E50
static int func_00307E50(u8 *cell, T307It *it)
{
    u8 b[2];
    int zone;
    int x0;
    int y0;
    int x;
    int y;
    int yy;
    ObjNode *n;

    if (func_00190F50(cell, it->p[0])) {
        zone = func_001910F0(b, cell);
        x0 = b[0] * 10;
        y0 = b[1] * 10;
        for (y = 0; y < 10; y++) {
            yy = y0 + y;
            for (x = 0; x < 10; x++) {
                for (n = func_00194990(zone, x0 + x, yy); n; n = n->next) {
                    u32 id = n->id;
                    u8 *bp = OBJ_SEEN + (id >> 3);
                    u8 m = 1 << (id & 7);
                    if (!(m & *bp)) {
                        *bp |= m;
                        if (it->fn(id, it->arg)) {
                            it->n++;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

//@ func_00307FB0 0x307FB0
T307_F08(func_00307FB0, D_0036DDE0)
//@ func_00307FD0 0x307FD0
T307_F18(func_00307FD0, D_0036DDE0)

//@ func_00308000 0x308000
int func_00308000(Obj70 *o, int st)
{
    return func_00303550(&D_0036DDE0, o, st);
}

/* the group's fn: the object's sound */
//@ func_00308030 0x308030
void func_00308030(u8 *row, ActSlot *s)
{
    Obj70 *o = s->obj;
    u32 k = o->f5A;
    T302Hdr *h = func_002081F0(o->f54);
    u32 i;
    QVec p;
    int snd;

    for (i = 0; i < h->f2; i++) {
        func_002F5020(k + i, 2);
    }
    vu0InterVector(&p, &((T302ORec *)h)->box.b, &((T302ORec *)h)->box.a, 0.5f);
    vu0ApplyMatrix(&p, o, &p);
    snd = func_002EACD0(0x219, 0, &p);
    if (snd != 0x107) {
        func_002E9E20(snd, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
    }
}

/* the type's f28 */
//@ func_00308160 0x308160
void func_00308160(int i, u8 *p, int v)
{
    func_00303CF0(&D_0036DDE0, p, v);
}

/* the type's f20 */
//@ func_00308180 0x308180
u8 func_00308180(int i, u8 *p)
{
    return func_00303D10(&D_0036DDE0, p);
}

/* the type's f24 */
//@ func_003081B0 0x3081B0
void func_003081B0(int i, u8 *p, u8 v)
{
    func_00303CF0(&D_0036DDE0, p, v);
}

/* the type's f2C */
//@ func_003081E0 0x3081E0
void func_003081E0(ActSlot *s)
{
    Obj70 *o = s->obj;
    u32 k = o->f5A;
    T302Hdr *h = func_002081F0(o->f54);
    u32 i;

    for (i = 0; i < h->f2; i++) {
        func_002F5340(k + i);
    }
}

/* ==== action type 18: random effects (D_005E8B30) ==== */

/* ObjAction's reset */
//@ func_00308250 0x308250
void func_00308250(void)
{
    D_0039C7A4 = 3;
}

/* the type's f00 */
//@ func_00308260 0x308260
void func_00308260(u8 *data, u32 size)
{
    func_00118E30(&D_005E8B30, data, 0x40);
}

/* the effect at the object */
//@ func_00308290 0x308290
static void func_00308290(Obj70 *o)
{
    QVec p;
    QVec q;
    T302Fx *fx = t305_fx((T302Fx *)((u8 *)D_0039C4F0 + 0x10), D_005E8B30.fx0);
    Eff *e;

    vu0ApplyMatrix(&p, o, &D_005E8B30.a);
    vu0ApplyMatrix(&q, o, &D_005E8B30.b);
    e = func_001776A0();
    if (e != NULL) {
        func_001B3410(e, fx, &p, &q, NULL);
        e->f96 = D_0039C7A4;
        func_002EACD0(D_005E8B30.snd + 0x700, 0, &p);
    }
}

/* the effect at a random point of the area */
//@ func_00308390 0x308390
static void func_00308390(void)
{
    T302XZ p;
    QVec pos;
    Eff *e;
    T302Fx *fx;

    p.x = func_00300360(D_005E8B30.x0, D_005E8B30.x1);
    p.z = func_00300360(D_005E8B30.z0, D_005E8B30.z1);
    func_001914B0(&pos, &p);
    fx = &((T302Fx *)((u8 *)D_0039C4F0 + 0x10))[D_005E8B30.fx1];
    e = func_001776A0();
    if (e != NULL) {
        func_001B3410(e, fx, &pos, (QVec *)0x70000020, NULL);
        e->f96 = D_0039C7A4;
    }
}

/* is a player inside the area grown by 5000 */
//@ func_00308450 0x308450
static int func_00308450(void)
{
    f32 lo[2];
    f32 hi[2];

    lo[0] = D_005E8B30.x0 - 5000.0f;
    lo[1] = D_005E8B30.z0 - 5000.0f;
    hi[0] = 5000.0f + D_005E8B30.x1;
    hi[1] = 5000.0f + D_005E8B30.z1;
    return func_00302500(lo, hi);
}

/* the wait for the slot's random byte k: t0 .. t1 */
static inline f32 t308_wait(f32 t0, f32 t1, u32 k)
{
    return t0 + k * (t1 - t0) / 255.0f;
}

/* the type's f18 */
//@ func_003084C0 0x3084C0
int func_003084C0(ActSlot *s)
{
    f32 t = s->f4;
    f32 t0 = t - func_002BB490();
    f32 w;

    for (;;) {
        if (t0 <= 0.0f && 0.0f < t) {
            if (func_00308450()) {
                if (func_00300360(0.0f, 1.0f) < D_005E8B30.chance) {
                    func_00308290(s->obj);
                } else {
                    func_00308390();
                }
            }
            /* t302_rand without its & 0xFFFF (with it MWCC keeps an andi) */
            SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
            s->fA = SPR(u32, 0x15C) >> 16;
        }
        w = t308_wait(D_005E8B30.t0, D_005E8B30.t1, s->fA);
        if (!(w <= t)) {
            break;
        }
        t0 -= w;
        t -= w;
    }
    s->f4 = t;
    return !(s->obj->f69 & 8);
}

/* the type's f1C */
//@ func_00308650 0x308650
int func_00308650(Obj70 *o, int st)
{
    switch ((u8)st) {
    case 0:
    case 2:
        if (func_002BAB70(0x12, o, st)) {
            return 1;
        }
        break;
    case 3:
    case 1:
        return 1;
    }
    /* one return 0 after the switch (no default: with a default MWCC folds the
       if into sltu) */
    return 0;
}

/* the type's f28 / f20 / f24 */
//@ func_003086D0 0x3086D0
void func_003086D0(int i, u8 *p, u8 v)
{
    D_0039C7A4 = v;
}

//@ func_003086E0 0x3086E0
u8 func_003086E0(int i, u8 *p)
{
    return D_0039C7A4;
}

//@ func_003086F0 0x3086F0
void func_003086F0(int i, u8 *p, u8 v)
{
    D_0039C7A4 = v;
}

/* ==== action type 19: slot counters ==== */

/* entry 1 of the .sdata table D_0039C288: drop the object's count */
//@ func_00308700 0x308700
void func_00308700(Obj70 *o)
{
    ActSlot *s = func_002BA7D0(func_002081B0(o->f54, 10));

    if (s != NULL) {
        s->fB--;
    }
    o->f69 &= ~8;
    OBJ_F67(o) = 0;
}

/* the type's f04 */
//@ func_00308760 0x308760
int func_00308760(int i)
{
    return func_002BA7D0(i) == NULL;
}

/* the type's f08 */
//@ func_00308790 0x308790
int func_00308790(int i, u8 *p, u8 st)
{
    if (!act_on(st) && func_00308760(i)) {
        return 0;
    }
    return 1;
}

/* the type's f0C */
//@ func_00308810 0x308810
int func_00308810(int i, u8 *p, u8 st)
{
    ActSlot *s = func_002BA7D0(i);

    if (s == NULL) {
        return 0;
    }
    if (!act_on(st) || s->fB == 0) {
        func_002BA7F0(i);
    }
    return 1;
}

/* the type's f18 */
//@ func_003088C0 0x3088C0
int func_003088C0(ActSlot *s)
{
    if (s->fB == 0) {
        if (s->fA < 0xFF && s->fA != 0) {
            func_002BB340(s->fA, 0);
        }
        return 1;
    }
    return 0;
}

/* the type's f1C */
//@ func_00308910 0x308910
int func_00308910(Obj70 *o, int st)
{
    u8 k;
    ActSlot *s;
    int f;

    /* ?: (sltu / xori); "== 0" or "!" give a plain bnez */
    if ((o->f69 & 7) ? 0 : 1) {
        k = func_002081B0(o->f54, 10);
        s = func_002BA7D0(k);
        f = D_0039C288[OBJ_F67(o)] != NULL;
        if (act_on(st)) {
            if (!f) {
                if (s == NULL) {
                    s = func_002BAAA0(k, st);
                    if (s != NULL) {
                        s->fA = *func_002BB300(k);
                        s->fB = 0;
                    }
                }
                if (s == NULL) {
                    return 0;
                }
                s->fB++;
                OBJ_F67(o) = 1;
                return 1;
            }
        } else if (f) {
            if (s == NULL) {
                return 0;
            }
            s->fB--;
            OBJ_F67(o) = 0;
            return 1;
        }
        return 1;
    }
    return 0;
}

/* ==== action type 20: falling parts (D_005E8310) ==== */

/* entry 11 of the .data draw table D_0036DFA0: draw the parts */
//@ func_00308A80 0x308A80
void func_00308A80(Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);
    T308Body *b = D_005E8310[s->fA];
    T302Hdr *h = func_002081F0(o->f54);
    u32 i;
    u32 n = h->f4;
    u16 *e;
    Mat m;

    for (i = 0, e = h->e; i < n; i++, b++) {
        func_00301A30((PQ301 *)b, &m);
        func_002065B0(o, *e, &m, f);
        e = func_002082B0(e);
    }
}

/* the type's f00 */
//@ func_00308B40 0x308B40
void func_00308B40(u8 *data, u32 size)
{
    func_00118E30(&D_005E8B10, data, 0x20);
}

/* the type's f08 */
//@ func_00308B70 0x308B70
int func_00308B70(int i, u8 *p, int st)
{
    D_0039C7A0 = 0;
    return 1;
}

/* the type's f18: one physics step of the parts */
//@ func_00308B80 0x308B80
int func_00308B80(ActSlot *s)
{
    T308Body *b = D_005E8310[s->fA];
    T302Hdr *h = func_002081F0(s->obj->f54);
    f32 dt = func_002BB490();
    u32 n = h->f4;
    u32 i;
    u16 *e;

    for (i = 0, e = h->e; i < n; i++) {
        QVec t1;
        QVec t2;
        QVec q;
        T308Body cp;
        T305Phys c;
        QVec sq;
        f32 len;

        c.pos = &b[i].pos;
        c.box = func_00210650(*e);
        c.f118 = &D_005E8B10.f00;
        c.fn = D_003981B0;
        c.f124 = D_005E8B10.f18;    /* f124 first: the original loads 0x18 before 0x14 */
        c.f120 = D_005E8B10.f14;
        c.f12C = 0;
        func_00118E30(&cp, c.pos, 0x40);
        vu0ScaleVector(&t1, &cp.v, dt);
        vu0AddVector(c.pos, &cp.pos, &t1);
        vu0ScaleVector(&t2, &cp.spin, dt);
        func_003008A0(&q, &t2);
        func_003004E0(c.pos + 1, &cp.rot, &q);
        /* normalize the quaternion: written out here (vu0Sqrt is not inlined inside
           another inline or as an argument) */
        vu0MulVector(&sq, c.pos + 1, c.pos + 1);
        len = vu0Sqrt(sq.x + sq.y + sq.z + sq.w);
        vu0DivVector(c.pos + 1, c.pos + 1, len);
        func_003006E0(&c, c.pad000 + 0x40, c.pos + 1);
        func_00301510(&c, dt);
        func_00301530(&c, NULL, dt);
        e = func_002082B0(e);
    }
    return 0;
}

/* the type's f1C: start the parts at the object (state 0 / 2) */
//@ func_00308D80 0x308D80
int func_00308D80(Obj70 *o, int st)
{
    if (act_on(st)) {
        T308Body *b = D_005E8310[D_0039C7A0];
        T302Hdr *h = func_002081F0(o->f54);
        u32 n;
        f32 a = o->f50;
        u32 i;
        T305Ent *e;
        QVec t;

        for (i = 0, n = h->f4, e = (T305Ent *)h->e; i < n; i++) {
            if (!(e->fC & 1)) {
                vu0ApplyMatrix(&b[i].pos, o, &e->f10);
            } else {
                vu0CopyVector(&b[i].pos, OBJ_POS(o));
            }
            b[i].pos.y -= D_005E8B10.f10;
            vu0ScaleVector(&t, (QVec *)0x70000010, a);
            func_003008A0(&b[i].rot, &t);
            if (!(e->fC & 2)) {
                vu0ScaleVector(&t, (QVec *)0x70000010, e->f4);
                func_003008A0(&b[i].rot, &t);
            }
            vu0CopyVector(&b[i].v, SPR_C0);
            vu0CopyVector(&b[i].spin, SPR_C0);
            e = (T305Ent *)func_002082B0((u16 *)e);
        }
        o->f68 = 0;
        o->f69 |= 7;
        func_002BA880(o);
    } else {
        ActSlot *s;

        o->f68 = 0xB;
        o->f69 &= ~7;
        s = func_002BAB70(0x14, o, st);
        if (s != NULL) {
            s->fA = D_0039C7A0;
        }
    }
    D_0039C7A0++;
    return 1;
}

/* ==== action type 21: spawner group D_0036DEB0 ==== */

/* ObjAction's reset */
//@ func_00308FE0 0x308FE0
T307_RESET(func_00308FE0, D_0036DEB0)

/* the type's f00: the parameters, then the group's rows */
//@ func_00309000 0x309000
void func_00309000(u8 *data, u32 size)
{
    func_00118E30(&D_005E8300, data, 0x10);
    func_00303080(&D_0036DEB0, data + 0x10, size - 0x10);
}

//@ func_00309060 0x309060
T307_F08(func_00309060, D_0036DEB0)
//@ func_00309080 0x309080
T307_F18(func_00309080, D_0036DEB0)

//@ func_003090B0 0x3090B0
int func_003090B0(Obj70 *o, int st)
{
    if (func_00303550(&D_0036DEB0, o, st)) {
        return func_00309B30(o, st);
    }
    return 0;
}

/* the group's fn: shake the camera of each player who stands on a cell of the row's kind */
//@ func_00309110 0x309110
void func_00309110(u8 *row, ActSlot *s)
{
    T302Rec *r;
    T304Idx i;
    int hit;
    int h;

    r = &D_0036DEB0.rec[D_0036DEB0.f05];
    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    hit = 0;
    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            T302XZ p;
            u8 c[2];

            func_00191510(&p, &D_00484350[i].f40);
            c[0] = (int)p.x / 5000;
            c[1] = (int)p.z / 5000;
            if (func_00190F50(c, r->d03)) {
                func_002DCC20(&D_004C3F50[i], 60.0f * D_005E8300.t);
                hit = 1;
            }
        }
    }
    if (hit) {
        h = func_002EACD0(D_005E8300.snd + 0x700, 0, OBJ_POS(s->obj));
        if (h != 0x107) {
            func_002E9E20(h, 0.0f, 7500.0f, 20000.0f, 25000.0f, 1.0f);
        }
    }
}
