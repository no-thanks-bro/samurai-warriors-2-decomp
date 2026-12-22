/* tu_00300360: 0x300360-0x30B0B0 - one source file (batch 107 merged the file map's 24 units
   tu_00300360 ... tu_0030AAD0, among them the C units tu_00300360, tu_00300B80 and tu_00302200:
   func_00300360 and func_00302500 are static callees of tu_00305AE0 / tu_00307DD0 / tu_0030AAD0
   - the callers keep argument registers across them - and the .bss / .sbss of 0x302200-0x30B0B0
   lie in reverse text order; docs/notes/batch106.md "Unit boundary", docs/notes/batch107.md).
   .rodata 0x398070-0x398410 (stays asm), .data 0x36DDE0-0x36DFE0, .bss 0x5E7BD0-0x5EC590,
   .sbss 0x39C770-0x39C7CC.
   0x300360-0x302200 (the front; batch 118 in staging, merged by batch 119): a small rigid-body
   library - quaternion / matrix functions (0x300590, 0x3006E0, 0x3008A0, 0x300980, 0x301FC0),
   the physics body T305Phys with its cached mass / inertia / inverse inertia (0x300C80-0x300E50),
   the impulse factor (0x300B80), the contact response (0x300F80), one step (0x3013E0), gravity
   (0x301510), the ground contact (0x301530) and its impact effect (0x3003E0), stop /
   apply an impulse (0x301760 / 0x301810), and the shape callbacks of the two .rodata tables
   D_003981B0 (a box: 0x301AA0, 0x301B30, 0x301B80, 0x301C40) and D_003981A0 (round shapes:
   0x301E50, 0x301EA0, 0x301F00, 0x305AE0); 0x301D80 is the distance of a point to a box.
   0x302200-0x305AE0 (the former tu_00302200; batch 101 merged it from three map units, the
   front was written in staging by batch 104 and merged by batch 105):
   Stage-object action handlers called through ObjAction.c's type table D_0038DDC0 (types 0, 1, 2,
   4: init / f14 iterator func_003022A0 / f18 / f1C) and helpers for the other action units
   (0x305AE0, 0x307DB0, 0x307DD0, 0x308FE0, 0x309000 - all in this file now):
   - the 32 sound slots D_005EC090 (T302Snd, 0x20; free list D_0039C7C4): init func_00302410
     (ObjAction), alloc func_00302450, free func_003024A0, by id func_003024E0;
   - the camera tests func_00302500 (box) / func_003025D0 (distance), the object sound
     func_003026B0;
   - the four "move" action types with a 0x30-byte parameter block each (T302Par: D_005EBF50,
     D_005EBFC0, D_005EBFF0, D_005EC020; one wrapper family per block);
   - the spawner groups (T302Grp: four 0x30-byte rows from a stage table) and their 16 events
     D_005EC490 (T302Ev; free list D_0039C7C8): func_00302F50, func_00303010 (ObjAction),
     func_00303080, func_00303190, func_003031A0, func_00303550, func_00303CF0 / func_00303D10;
   - action type 0 (D_005EC050 table, func_00303DE0 / func_00304200 / func_003042D0 /
     func_003043F0).
   0x305AE0-0x3077F0: action type 15 (batch 106).
   0x3077F0-0x309350 (batch 110 in staging, merged by batch 111): action types 16-21 of the type
   table D_0038DDC0 (rows 0x38E0C0 ... 0x38E1B0): 16 cell switches (D_005E8B70 masks), 17 / 21
   the spawner groups D_0036DDE0 / D_0036DEB0, 18 random effects (D_005E8B30), 19 action slot
   counters (.sdata table D_0039C288), 20 falling parts (D_005E8310, the physics of
   func_00301530).
   0x309350-0x30B0B0 (batch 114 in staging, merged by batch 115): action types 6 / 7 (cell kind
   switches D_0039C798, StgAmbient's slots through the .data lists D_0036DF80), 9, 10 (the
   draw-table entry func_003098F0), 22 (objects thrown along a parabola, D_005E8200 /
   D_005E8180), 26 (a counter slot D_0039C790), 27 (slot id lists D_005E8110), 28 (object bit
   rows D_005E8010) and 29 (effects spawned at an object, D_005E7BD0).
   All C since batch 313. */

#include "common.h"
#include "types.h"          /* Obj70, Chara D_00484350, Rec240 D_004C4130, GameState, QVec */
#include "vu0.h"
#include "macros.h"         /* SPR */
#include "MotionManager.h"  /* Eff, func_001776A0 */
#include "ObjAction.h"      /* func_002BB340, func_002BB320, OBJ_SEEN */
#include "SecretsScene.h"   /* func_001FA700 */
#include "Field.h"          /* func_0018EE10, func_0018F2C0 */
#include "effect.h"         /* func_001CEB30, func_001CECA0, func_001CE7B0 */
#include "Stage.h"          /* func_00193780, func_00194CC0 */
#include "StgAmbient.h"     /* D_0058E1A0, func_00220B60 / C90 / D10 */
#include "tu_0024EDC0.h"    /* func_0024EC30, func_0024FA50, func_002504A0 / 4C0 (batch 147) */
#include "tu_002E9440.h"    /* func_002E9E20 / 9ED0 (batch 155) */
#include "tu_002F3C20.h"    /* func_002F5020 / 50B0 / 5340 (batch 163) */
#include "tu_00204B00.h"    /* func_002050E0, func_002065B0 (batch 167) */
#include "tu_002081B0.h"    /* func_00208390, func_002084D0 (batch 181) */
#include "tu_002105B0.h"    /* func_00210650 / 0670, func_002106B0 (batch 247) */

/* ---- types ---- */

/* 0x300360-0x301FC0 (the old units tu_00300360 / tu_00300B80 had their own Vec with QVec's
   layout) */
typedef QVec Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Vec f00; Vec f10; } PQ301;
typedef struct { Vec f00; Vec f10; } Seg301;
typedef struct { u8 pad[0x114]; Seg301 *f114; f32 *f118; } Obj301;

/* the player loop counter (an enum: the loop keeps its constant-init guard) and the camera
   flag view of D_004C4130 */
typedef enum { T304_0 } T304Idx;
typedef struct { u8 pad[0x230]; s8 b0 : 1; s8 rest : 7; u8 pad2[0xF]; } T304Cam;

/* ObjAction.c's running action slot (0x0C bytes, D_005C4820[50]; there `ActSlot`) */
typedef struct {
    Obj70 *obj;         /* 0x00 */
    f32 f4;             /* 0x04 timer */
    u8 f8;              /* 0x08 action type, 0x1E = free */
    u8 f9;              /* 0x09 state 0..3 */
    u8 fA;              /* 0x0A sound slot / event index, 0xFF = none */
    u8 fB;              /* 0x0B */
} ActSlot;

/* ObjAction.c's OaRec: the func_002081F0 record of an object */
typedef struct { QVec a; QVec b; } T305Box;   /* the object's size box (batch 106) */
typedef struct { u8 pad[0x10]; T305Box box; } T302ORec;

/* a sound slot (D_005EC090[32], 0x20) */
typedef struct T302Snd {
    struct T302Snd *next;   /* 0x00 free list */
    int h;                  /* 0x04 sound handle, 0x107 = none */
    u16 id;                 /* 0x08 sound id (func_00304880 restarts it) */
    u8 pad0A[6];
    QVec pos;               /* 0x10 */
} T302Snd;

/* the parameter block of a "move" action type (D_005EBF50 / D_005EBFC0 / D_005EBFF0 /
   D_005EC020, 0x30; filled by func_00302C00 from the stage data) */
typedef struct {
    u8 mode;            /* 0x00 0 offset, 1 turn, 2 turn by asin */
    u8 mask;            /* 0x01 */
    u8 f02;             /* 0x02 */
    u8 f03;             /* 0x03 length from the object's record */
    f32 len;            /* 0x04 */
    u8 snd[4];          /* 0x08 sounds of states 0..3 */
    u8 pad0C[4];
    f32 v0, a0;         /* 0x10 speed, acceleration in state 0 / 2 */
    f32 v1, a1;         /* 0x18 in state 1 / 3 */
    QVec dir;           /* 0x20 */
} T302Par;

/* a row of a spawner group (0x30): state, then the 0x20-byte stage table row */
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

typedef struct {
    void (*fn)(u8 *row, ActSlot *s);    /* 0x00 */
    u8 f04;             /* 0x04 action type */
    u8 f05;             /* 0x05 current row */
    u8 pad06[0xA];
    T302Rec rec[4];     /* 0x10 */
} T302Grp; /* 0xD0 */

/* a spawner event (D_005EC490[16], 0x10) */
typedef struct T302Ev {
    struct T302Ev *next;    /* 0x00 free list */
    u8 k;                   /* 0x04 group row */
    u8 pad5[3];
    u16 i;                  /* 0x08 */
    u16 n;                  /* 0x0A */
    f32 t;                  /* 0x0C */
} T302Ev;

/* func_00302F90's collector */
typedef struct {
    u8 *f0;             /* 0x00 */
    u16 n;              /* 0x04 */
    u16 list[0x15];     /* 0x06 */
} T302Col;

/* an effect parameter record (0x48) at D_0039C4F0 + 0x10 (tu_00151020.c's Rec48) */
typedef struct { u8 pad[0x39]; u8 f39; u8 pad3A[0xE]; } T302Fx;

/* func_00191510's x / z pair */
typedef struct { f32 x; f32 z; } T302XZ;

/* func_002081F0's record (types.h Rec2081F0 with the word at 0x2) */
typedef struct {
    u16 f0;
    u16 f2;             /* 0x2 count of func_002F50B0 ids */
    u16 f4;             /* 0x4 number of entries */
    u8 pad6[0x30 - 6];
    u16 e[1];           /* 0x30 first entry */
} T302Hdr;

/* a row of action type 0's table D_005EC050 (0x20) */
typedef struct {
    u8 f00;             /* 0x00 */
    u8 pad01[3];
    f32 len;            /* 0x04 */
    f32 t[2];           /* 0x08 time in state 0 / 1 */
    u8 snd[4];          /* 0x10 */
    u8 pad14[0xC];
} T302Row0;

/* a row of action type 5's table D_005EBF80 (0x10; func_003050A0 takes the stage's rows) */
typedef struct {
    int stage;          /* 0x00 */
    f32 len;            /* 0x04 */
    f32 v[2];           /* 0x08 speed in state 0 / 2, in state 1 / 3 */
} T302Row5;

/* the parameter block of action type 0x25 (D_005EBF10, 0x40; func_00305590 fills it): the
   object rises by h at speed up and sinks back at speed down, turning about axis */
typedef struct {
    QVec pivot;         /* 0x00 */
    QVec axis;          /* 0x10 */
    u8 snd0;            /* 0x20 */
    u8 pad21[3];
    f32 h;              /* 0x24 */
    f32 down;           /* 0x28 */
    f32 up;             /* 0x2C */
    u8 snd1;            /* 0x30 */
    u8 pad31[3];
    f32 h1;             /* 0x34 */
    f32 v1;             /* 0x38 */
    u8 pad3C[4];
} T302Lift;

/* (0x305AE0-0x3077F0, action type 15; batch 106) the object's size box in its func_002081F0
   record (T302ORec.box) */

/* an entry of the func_002081F0 record (a part of the object) */
typedef struct {
    u16 id;             /* 0x00 */
    u8 pad02[2];
    f32 f4;             /* 0x04 angle of the part's start matrix */
    u8 pad08[4];
    u32 fC;             /* 0x0C flags: 1 = at the object's position, 2 = no start angle
                           (func_00308D80) */
    QVec f10;           /* 0x10 the part's offset */
} T305Ent;

/* a row of the stage table of action type 15 (0x60): kind 0 = an area (D_005EBD30[4], count
   D_0039C7B8), else the stage's path (D_005EBEB0) */
typedef struct {
    u16 stage;          /* 0x00 */
    u16 kind;           /* 0x02 0 */
    f32 w;              /* 0x04 chance weight (func_003062F0) */
    f32 size;           /* 0x08 the smallest object size it takes */
    u16 snd;            /* 0x0C sound (+ 0x700) */
    u16 fx;             /* 0x0E effect record (D_0039C4F0 + 0x10) */
    f32 x, z;           /* 0x10 spawn point */
    f32 y0, y1;         /* 0x18 random height range */
    QVec v;             /* 0x20 start velocity */
    f32 x0, z0, x1, z1; /* 0x30 the area's box */
    QVec f40;           /* 0x40 (func_003069D0's T305Phys.f118) */
    f32 t0, t1;         /* 0x50 random wait range */
    f32 a0, a1;         /* 0x58 random start time range */
} T305Area;


typedef struct {
    u16 stage;          /* 0x00 */
    u16 kind;           /* 0x02 != 0 */
    u8 pad04[8];
    u32 n;              /* 0x0C number of points */
    T302XZ pt[10];      /* 0x10 */
} T305Path;

/* a node of the spawn list D_0039C7AC (in the work record) */
typedef struct T305Node {
    struct T305Node *next;  /* 0x0 */
    ActSlot *s;             /* 0x4 */
} T305Node;

/* a part of the broken object (0x60) */
typedef struct {
    QVec m[4];          /* 0x00 matrix */
    QVec v;             /* 0x40 velocity */
    QVec spin;          /* 0x50 */
} T305Part;

/* a work record (D_005E8BB0[4], 0xC60) */
typedef struct T305Work {
    struct T305Work *next;  /* 0x00 free list D_0039C7B4 */
    u8 st;                  /* 0x04 0 idle, 1 flying, 2 left its area, 3 broken */
    u8 area;                /* 0x05 D_005EBD30 index */
    u8 pad06[2];
    Eff *e;                 /* 0x08 the flying object's effect */
    f32 t;                  /* 0x0C wait before the next spawn */
    T305Node node;          /* 0x10 */
    int h;                  /* 0x18 sound handle, 0x107 = none */
    u8 pad1C[4];
    QVec pos;               /* 0x20 (pos, rot: func_00301A30's PQ301) */
    QVec rot;               /* 0x30 */
    QVec v;                 /* 0x40 velocity */
    QVec spin;              /* 0x50 */
    T305Part part[32];      /* 0x60 */
} T305Work; /* 0xC60 */

/* MotionManager.h's Eff with the words this unit sets (Bullet.c's f78 / f80) */
typedef struct {
    u8 pad00[0x20];
    QVec f20;           /* 0x20 */
    u8 pad30[0x48];
    f32 f78;            /* 0x78 radius */
    u8 pad7C[4];
    f32 f80;            /* 0x80 size */
    int f84;            /* 0x84 */
    u8 pad88[4];
    s8 b8C_0 : 1;       /* 0x8C */
    s8 b8C_1 : 1;
    s8 b8C_2 : 1;       /* busy */
    s8 b8C_3 : 1;
    u8 pad8D[0x33];
} T305Eff; /* 0xC0 */

/* the physics body of func_003013E0 / func_00301530 / func_00301510 (tu_00300B80's Obj301:
   f114 / f118); func_00305AE0 is entry 3 of its callback table D_003981A0; members 0x000-0x10F
   and f128 / f12C named by batch 118 */
typedef struct {
    Mat m00;            /* 0x000 the body's rotation (func_003006E0 from the quaternion) */
    Mat m40;            /* 0x040 its transpose */
    QVec f80;           /* 0x080 the shape's inertia (fn[2], func_00300CE0) */
    Mat m90;            /* 0x090 world inertia (func_00300D30) */
    Mat mD0;            /* 0x0D0 its inverse (func_00300E50) */
    QVec *pos;          /* 0x110 the state: pos, rot (quaternion), v, spin */
    T305Box *box;       /* 0x114 */
    QVec *f118;         /* 0x118 material: x density, y static / z sliding friction, w bounce */
    void **fn;          /* 0x11C D_003981A0 / D_003981B0 */
    f32 f120;           /* 0x120 gravity */
    f32 f124;           /* 0x124 impact effect scale (func_003003E0; func_00308B80 stores a
                           float; func_003069D0's 0 is the same sw $zero) */
    f32 f128;           /* 0x128 mass (func_00300C80) */
    int f12C;           /* 0x12C 1 = f128, 2 = f80, 4 = m90, 8 = mD0 are valid */
} T305Phys; /* 0x130 */

/* the callbacks of c->fn (fn[0] f32 radius is not called in this file) */
typedef f32 (*T301Mass)(T305Phys *c);
typedef void (*T301Inertia)(T305Phys *c, QVec *out);
typedef f32 (*T301Contact)(T305Phys *c, QVec *n, QVec *out);

/* ItemModel.c's ImGnd: the ground probe of func_001FA780 (SecretsScene.c's HitObj, 0x40) */
typedef struct {
    QVec *pos;          /* 0x00 the point to probe */
    u8 f04;             /* 0x04 the ground kind (func_001FA780 sets 12; func_003003E0's row) */
    u8 pad05[0xB];
    QVec hit;           /* 0x10 .x = the ground height */
    QVec f20;           /* 0x20 */
    QVec nrm;           /* 0x30 the ground normal */
} T305Gnd; /* 0x40 */

/* Bullet.c's Hit / Seg: the two hit records of a character (Chara + 0x290, 0x70 each) */
typedef struct { QVec f00, f10, f20, f30, f40, f50; } T305Seg;
typedef struct {
    u8 pad00[0x4C];
    s8 b0 : 1;          /* 0x4C */
    s8 b1 : 1;          /* active */
    s8 rest : 6;
    u8 pad4D[3];
    T305Seg *seg;       /* 0x50 */
    u8 pad54[0x1C];
} T305Hit; /* 0x70 */
typedef struct { u8 pad[0x290]; T305Hit hit[2]; u8 pad370[0x630 - 0x370]; } T305Chara;

/* (0x3077F0-0x309350, action types 16-21; batch 110) the context of the type 16 / 17
   iterators func_00307830 / func_00307E00 (0x10) */
typedef struct {
    u8 *p;                          /* 0x0 the action entry's data (byte 0 = row / mask index) */
    int (*fn)(u32 id, void *arg);   /* 0x4 ObjAction's per-object test */
    void *arg;                      /* 0x8 */
    int n;                          /* 0xC objects accepted */
} T307It;

/* the context of func_00307A20's cell walk (8 bytes) */
typedef struct {
    u32 mask;           /* 0x0 func_00190FE0 mask */
    int on;             /* 0x4 func_0018F2C0 */
} T307Set;

/* the parameter block of action type 18 (D_005E8B30, 0x40; func_00308260 copies it) */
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

/* the parameter block of action type 20 (D_005E8B10, 0x20; func_00308B40 copies it) */
typedef struct {
    QVec f00;           /* 0x00 (T305Phys.f118) */
    f32 f10;            /* 0x10 start height offset */
    f32 f14;            /* 0x14 (T305Phys.f120) */
    f32 f18;            /* 0x18 (T305Phys.f124) */
    u8 pad1C[4];
} T308Fall;

/* a falling body of action type 20 (D_005E8310[2][16], 0x40) */
typedef struct {
    QVec pos;           /* 0x00 */
    QVec rot;           /* 0x10 quaternion */
    QVec v;             /* 0x20 velocity */
    QVec spin;          /* 0x30 */
} T308Body;

/* the parameter block of action type 21 (D_005E8300, 0x10; func_00309000 copies it) */
typedef struct {
    f32 t;              /* 0x00 shake time (60 frames per unit) */
    int snd;            /* 0x04 sound (+ 0x700) */
    u8 pad08[8];
} T309Par;

/* (0x309350-0x30B0B0, action types 6 / 7, 9, 10, 22, 26-29; batch 114) */
/* an effect.c record as func_001CEB30 / func_001CECA0 return it (0x120; tu_00257480.c's
   HxFx, StgAmbient.c's AmbFx) */
typedef struct {
    u8 pad00[0x38];
    u32 f38;            /* 0x38 flags, 8 = end */
} T309Fx;

/* a row of action type 22's stage table (D_005E8200[4], 0x40; func_00309350 takes the
   stage's rows): at time t an object is thrown so that it lands at pos after len */
typedef struct {
    int stage;          /* 0x00 */
    int fx0;            /* 0x04 effect id (+ 0xE2) while it flies */
    int fx1;            /* 0x08 second effect (+ 0xE2) */
    int fx2;            /* 0x0C effect (+ 0xE2) where it lands */
    f32 t;              /* 0x10 start time */
    f32 len;            /* 0x14 flight time */
    f32 k;              /* 0x18 speed along dir */
    f32 a;              /* 0x1C fall acceleration */
    QVec pos;           /* 0x20 landing point */
    QVec dir;           /* 0x30 */
} T309Row;

/* the flying object of a type 22 row (D_005E8180[4], 0x20) */
typedef struct {
    f32 v;              /* 0x00 step along dir */
    f32 vy;             /* 0x04 vertical speed */
    T309Fx *fx0;        /* 0x08 */
    T309Fx *fx1;        /* 0x0C */
    QVec pos;           /* 0x10 */
} T309Obj;

/* type 26's counter slot (D_0039C790[1], 8 bytes; free list D_0039C788) */
typedef struct T30ASlot {
    u8 id;                  /* 0x0 the entry's byte 0 */
    u8 n;                   /* 0x1 count */
    u8 m;                   /* 0x2 */
    u8 pad3;
    struct T30ASlot *next;  /* 0x4 free list */
} T30ASlot;

/* an effect record of action type 29 (D_005E7BD0[16], 0x40; lists D_0039C770 /
   D_0039C774) */
typedef struct T30BRec {
    struct T30BRec *next;   /* 0x00 */
    T309Fx *fx;             /* 0x04 */
    f32 t;                  /* 0x08 time left */
    u8 pad0C[4];
    QVec pos;               /* 0x10 */
    QVec v;                 /* 0x20 step per frame */
    QVec f30;               /* 0x30 */
} T30BRec;

/* the parameter block of action type 29 (D_005E7FD0, 0x40; func_0030ABD0 copies it) */
typedef struct {
    int fx;             /* 0x00 effect id (+ 0x112) */
    f32 t;              /* 0x04 life time */
    f32 w0, w1;         /* 0x08 random wait range between two spawns */
    QVec lo;            /* 0x10 the velocity box */
    QVec hi;            /* 0x20 */
    QVec f30;           /* 0x30 */
} T30BPar;

/* ---- data ---- */

/* 0x300360-0x301FC0 */
extern f32 D_00398070[];            /* .rodata (asm) the three impact levels of func_003003E0 */
extern int D_00398080[][3];         /* .rodata (asm) effect per ground kind and level */
extern int D_0039C4A4;              /* .sbss MotionManager.c */
/* 0x302200-0x3077F0 */
extern u8 D_005EC090[];             /* .bss T302Snd[32] */
extern T302Par D_005EBF50;          /* .bss */
extern T302Snd *D_0039C7C4;         /* .sbss free sound slots */
extern int D_0039C7C0;              /* .sbss rows of D_005EC050 */
extern T302Ev *D_0039C7C8;          /* .sbss free events */
extern T302Ev D_005EC490[16];       /* .bss */
extern u8 D_005EC050[];             /* .bss 0x40: 0x20-byte rows of action type 0 */
extern T302Par D_005EBFC0;          /* .bss */
extern T302Par D_005EBFF0;          /* .bss */
extern T302Par D_005EC020;          /* .bss */
extern const f32 D_00398170[];      /* .rodata {-1.0f, 1.0f} (func_00303E20 only) */
extern f32 D_00398180[];            /* .rodata 5 floats for func_002E9E20 (func_00304AB0, func_003057F0) */
extern int D_0039C7BC;              /* .sbss rows of D_005EBF80 */
extern T302Row5 D_005EBF80[4];      /* .bss */
extern T302Lift D_005EBF10;         /* .bss */
extern T305Work D_005E8BB0[4];      /* .bss */
extern T305Area D_005EBD30[4];      /* .bss */
extern T305Path D_005EBEB0;         /* .bss (D_005EBEBC = .n) */
extern T305Node *D_0039C7AC;        /* .sbss the slots waiting for their spawn */
extern u32 D_0039C7B0;              /* .sbss its length */
extern T305Work *D_0039C7B4;        /* .sbss free work records */
extern u32 D_0039C7B8;              /* .sbss number of areas */
extern int D_0036E760[];            /* .data (tu_0024EDC0, tu_00309960) */
extern void *D_003981A0[];          /* .rodata {func_00301E50, func_00301EA0, func_00301F00,
                                       func_00305AE0} (this unit's row) */
/* 0x3077F0-0x309350 */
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
/* 0x309350-0x30B0B0 */
extern u32 D_0039C79C;              /* .sbss type 22: rows of D_005E8200 */
extern T309Row D_005E8200[4];       /* .bss */
extern T309Obj D_005E8180[4];       /* .bss */
extern u8 D_005E8150[0x30];         /* .bss type 10 (func_00309B10) */
extern u8 D_0039C798[2];            /* .sbss type 7: the cell kind, [0] 1 player / [1] 2 */
extern int *D_0036DF80[8];          /* .data type 7: StgAmbient slot lists (end >= 0x1E) */
extern T30ASlot *D_0039C788;        /* .sbss type 26: free slots */
extern T30ASlot D_0039C790[1];      /* .sbss type 26: the slot */
extern u8 D_005E8110[8][8];         /* .bss type 27: slot ids per entry (0xFF ends) */
extern u32 D_0039C784;              /* .sbss type 28: rows of D_005E8010 */
extern u8 D_005E8010[8][32];        /* .bss type 28: object bits per row */
extern T30BRec *D_0039C770;         /* .sbss type 29: active records */
extern T30BRec *D_0039C774;         /* .sbss type 29: free records */
extern f32 D_0039C778;              /* .sbss type 29: wait before the next spawn */
extern Obj70 *D_0039C780;           /* .sbss type 29: the object to spawn at */
extern T30BRec D_005E7BD0[16];      /* .bss */
extern T30BPar D_005E7FD0;          /* .bss */
extern void (*D_0036DFA0[])(Obj70 *o, f32 f);   /* .data draw table (tu_00196E60, tu_00204B00) */

/* ---- functions of other units ---- */

void func_001B3410(Eff *e, void *a, QVec *b, QVec *c, Chara *o);  /* tu_00151020.c (local there) */
int func_00190F50(u8 *cell, u8 k);
void func_001907E0(int (*fn)(u8 *cell, T302Col *c), T302Col *c);     /* tu_00190780.c: for each cell */
void func_003008A0(QVec *d, QVec *v);       /* this unit (front) */
void func_00300590(void *m, QVec *v);       /* this unit (front) */
void func_001B3A30(Eff *e);                 /* Bullet.c (Bullet *) */
void func_001B4A30(Eff *e);                 /* Bullet.c (Bullet *) */
void func_001B4B40(Eff *e);                 /* Bullet.c (Bullet *) */
int func_001B4BD0(Eff *e, T305Hit *h, QVec *a, QVec *b);   /* Bullet.c (void there, returns v0) */
void func_001FA780(T305Gnd *g);             /* SecretsScene.c */
int func_001FCD00(void);                    /* StgTexture.c */
int func_001FCE50(int a);                   /* StgTexture.c (void there; this caller sets a0 = 0) */
void func_0024F8B0(u16 id, QVec *pos);       /* tu_0024EDC0 (int id there: an int prototype moves 0x306F50; batch 147) */
void func_0024F9B0(u16 id, QVec *pos);       /* tu_0024EDC0 (int id there) */
void func_003013E0(T305Phys *c, f32 dt);    /* this unit (front) */
void func_00301510(T305Phys *c, f32 dt);    /* this unit (front) */
int func_00301530(T305Phys *c, QVec *n, f32 dt);   /* this unit (asm, parked) */
static void func_00301FC0(void *d, void *m, QVec *axis);  /* this unit (front) */
void func_003006E0(void *a, void *b, QVec *q);     /* this unit (front) */
int func_00190FE0(u8 *cell, u32 mask);      /* tu_00190780.c: the cell has a bit of mask */
int func_001910F0(u8 *out, u8 *cell);       /* tu_00190780.c: grid zone and cell of a cell */
void func_002DCC20(Rec0F0 *r, u32 t);       /* tu_002DC670.c: camera shake */
/* ObjAction.c */
int func_002BB2A0(int n);
ActSlot *func_002BA7D0(int i);
void func_002BA7F0(int i);
ActSlot *func_002BAAA0(int i, int a1);
void func_002BA9E0(Obj70 *o, int a1);
ActSlot *func_002BA840(Obj70 *o);
void func_002BA880(Obj70 *o);
void func_002BA910(Obj70 *o, int a1);
ActSlot *func_002BAB70(int a0, Obj70 *o, int a2);
u8 *func_002BB300(int i);
f32 func_002BB490(void);

/* this unit, defined further down */
static f32 func_00300C80(T305Phys *c);
static Mat *func_00300E50(T305Phys *c);
void func_00301810(T305Phys *c, QVec *r, QVec *imp);
static Eff *func_003037D0(T302Rec *r);
Eff *func_00303D30(T302Fx *a, QVec *pos, QVec *dir, f32 t);
static int func_003069D0(ActSlot *s);
static void func_00306D20(ActSlot *s);
static void func_00306F50(ActSlot *s, QVec *at, QVec *f);
static int func_00307890(u8 *cell, T307It *it);
static int func_00307A50(u8 *cell, T307Set *c);
void func_00307C60(int i, u8 *p, u8 on);
static int func_00307E50(u8 *cell, T307It *it);
int func_00309990(Obj70 *o, int st);
int func_00309B30(Obj70 *o, int st);

/* ---- helpers ---- */

#define OBJ_POS(o) ((QVec *)((u8 *)(o) + 0x30))
#define OBJ_POS40(o) ((QVec *)((u8 *)(o) + 0x40))
#define SPR_C0 ((QVec *)0x700000C0)

/* ObjAction.c's act_on: 1 for state 0 / 2 */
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

/* EE abs.s / min.s / max.s through one-instruction inline asm (as amb_min / amb_max in
   StgAmbient.c) */
static inline f32 fabsf_ee(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
static inline f32 t302_min(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t302_max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* vu0.h's vu0Micro20 (sin / cos of x) as a statement macro: through the inline, s and c come
   back in each other's FPR (func_003008A0, func_00301FC0; batch 118) */
#define T301_MICRO20(x, s, c) __asm__ __volatile__(VU0_NR \
        "mfc1 $9, %2\n" \
        "qmtc2.ni $9, $vf1\n" \
        "vcallms 0x20\n" \
        "qmfc2.i $9, $vf1\n" \
        "mtc1 $9, %0\n" \
        "qmfc2.ni $9, $vf2\n" \
        "mtc1 $9, %1\n" \
        VU0_RE : "=f"(s), "=f"(c) : "f"(x) : "$9")

/* the stage's random generator (SPR 0x15C) */
static inline u32 t302_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* an effect parameter record by index: the index is added after the + 0x10 (tu_00151020.c's fx) */
static inline T302Fx *t305_fx(T302Fx *t, int i)
{
    return &t[i];
}

/* ---- functions ---- */

/* random in lo..hi (static: the callers in 0x305AE0 / 0x307DD0 / 0x30AAD0 keep their argument
   registers across it) */
//@ func_00300360 0x300360
static f32 func_00300360(f32 lo, f32 hi)
{
    return lo + (hi - lo) * (f32)t302_rand() / 65535.0f;
}

/* the impact effect of func_00301530: the level is the number of D_00398070 levels e reaches */
//@ func_003003E0 0x3003E0
void func_003003E0(int kind, QVec *pos, f32 e)
{
    int i;
    int id;

    for (i = 0; i < 3; i++) {
        if (e < D_00398070[i]) {
            break;
        }
    }
    i--;
    if (i >= 0) {
        id = D_00398080[kind][i];
        if (id < 0x17E) {
            if (D_004E2F70[0] & 0x100000) {
                SPR(int, 0xD60) = 11;
            } else {
                if (D_0039C4A4 != 0 || !func_0024FA50()) {
                    return;
                }
                SPR(int, 0xD60) = 0;
            }
            func_001CE720(id, pos, NULL, 0);
        }
    }
}

//@ func_003004E0 0x3004e0
void func_003004E0(Vec *d, Vec *a, Vec *b) {
    Vec s1;     /* declared first = highest stack slot (sp+0x20) */
    Vec s2;
    Vec c;
    f32 w;
    vu0ScaleVectorXYZ(&s1, b, a->w);
    vu0ScaleVectorXYZ(&s2, a, b->w);
    vu0OuterProduct(&c, a, b);
    w = a->w * b->w - vu0InnerProduct(a, b);
    vu0AddVector(d, &s1, &s2);
    vu0AddVector(d, d, &c);
    d->w = w;
}

/* quaternion q -> rotation matrix m */
//@ func_00300590 0x300590
void func_00300590(void *m, QVec *q)
{
    f32 t2[4];
    f32 t1[4];
    f32 t0[4];
    f32 (*a)[4] = m;
    u32 i, j, k;

    for (i = 0; i < 3; i++) {
        t2[i] = 2.0f * (&q->x)[i] * (&q->x)[i];
        t1[i] = 2.0f * q->w * (&q->x)[i];
        t0[i] = 2.0f * (&q->x)[i] * (&q->x)[(i + 1) % 3];
    }
    vu0UnitMatrix(m);
    for (i = 0; i < 3; i++) {
        j = (i + 1) % 3;
        k = (i + 2) % 3;
        a[i][i] -= t2[j] + t2[k];
        a[j][i] = t0[i] - t1[k];
        a[k][i] = t0[k] + t1[j];
    }
}

/* quaternion q -> rotation matrix m and its transpose mt */
//@ func_003006E0 0x3006E0
void func_003006E0(void *m, void *mt, QVec *q)
{
    f32 t2[4];
    f32 t1[4];
    f32 t0[4];
    f32 (*a)[4] = m;
    f32 (*b)[4] = mt;
    u32 i, j, k;

    for (i = 0; i < 3; i++) {
        t2[i] = 2.0f * (&q->x)[i] * (&q->x)[i];
        t1[i] = 2.0f * q->w * (&q->x)[i];
        t0[i] = 2.0f * (&q->x)[i] * (&q->x)[(i + 1) % 3];
    }
    vu0UnitMatrix(m);
    vu0UnitMatrix(mt);
    for (i = 0; i < 3; i++) {
        j = (i + 1) % 3;
        k = (i + 2) % 3;
        a[i][i] -= t2[j] + t2[k];
        a[j][i] = t0[i] - t1[k];
        a[k][i] = t0[k] + t1[j];
        b[i][i] -= t2[j] + t2[k];
        b[j][i] = t0[i] + t1[k];
        b[k][i] = t0[k] - t1[j];
    }
}

/* rotation vector v (axis * angle) -> quaternion d */
//@ func_003008A0 0x3008A0
void func_003008A0(QVec *d, QVec *v)
{
    f32 len;
    f32 s, c;

    len = vu0Distance(v, SPR_C0);
    if (0.0f == len) {
        vu0CopyVector(d, (QVec *)0x70000030);
    } else {
        T301_MICRO20(0.5f * len, s, c);
        vu0ScaleVectorXYZ(d, v, s / len);
        d->w = c;
    }
}

/* rotation matrix m -> quaternion d */
//@ func_00300980 0x300980
void func_00300980(QVec *d, void *m)
{
    QVec q;
    f32 (*a)[4] = m;
    f32 t;
    f32 s;

    t = 1.0f + a[0][0] + a[1][1] + a[2][2];
    if (t > 0.0f) {
        q.x = a[1][2] - a[2][1];
        q.y = a[2][0] - a[0][2];
        q.z = a[0][1] - a[1][0];
        q.w = t;
    } else if (a[0][0] > a[1][1] && a[0][0] > a[2][2]) {
        t = 1.0f + a[0][0] - a[1][1] - a[2][2];
        q.x = t;
        q.y = a[1][0] + a[0][1];
        q.z = a[2][0] + a[0][2];
        q.w = a[2][1] - a[1][2];
    } else if (a[1][1] > a[2][2]) {
        t = 1.0f - a[0][0] + a[1][1] - a[2][2];
        q.x = a[1][0] + a[0][1];
        q.y = t;
        q.z = a[2][1] + a[1][2];
        q.w = a[2][0] - a[0][2];
    } else {
        /* the original repeats the y case's sum here */
        t = 1.0f - a[0][0] + a[1][1] - a[2][2];
        q.x = a[2][0] + a[0][2];
        q.y = a[2][1] + a[1][2];
        q.z = t;
        q.w = a[1][0] - a[0][1];
    }
    s = vu0Sqrt(t);
    s = 0.5f / s;
    vu0ScaleVector(&q, &q, s);
    vu0CopyVector(d, &q);
}

//@ func_00300B40 0x300b40
void func_00300B40(Mat *m, Vec *v, Vec *out) {
    Vec t;
    vu0OuterProduct(&t, &m->r[3], v);
    vu0AddVector(out, &m->r[2], &t);
}

/* the impulse factor of a push along n at the offset r: 1 / (1 / m + n . ((I^-1 (r x n)) x r)) */
//@ func_00300B80 0x300B80
static f32 func_00300B80(T305Phys *c, QVec *r, QVec *n)
{
    f32 im;
    f32 one = 1.0f;
    Mat *ii;
    QVec t;

    im = 1.0f / func_00300C80(c);
    ii = func_00300E50(c);
    vu0OuterProduct(&t, r, n);
    vu0ApplyMatrix(&t, ii, &t);
    vu0OuterProduct(&t, &t, r);
    return one / (im + vu0InnerProduct(n, &t));
}

/* the mass (fn[1], at least 1), cached */
//@ func_00300C80 0x300C80
static f32 func_00300C80(T305Phys *c)
{
    if (!(c->f12C & 1)) {
        c->f128 = t302_max(1.0f, ((T301Mass)c->fn[1])(c));
        c->f12C |= 1;
    }
    return c->f128;
}

/* the shape's inertia (fn[2]), cached */
//@ func_00300CE0 0x300CE0
static QVec *func_00300CE0(T305Phys *c)
{
    if (!(c->f12C & 2)) {
        ((T301Inertia)c->fn[2])(c, &c->f80);
        c->f12C |= 2;
    }
    return &c->f80;
}

/* the world inertia R diag(f80) R^T, cached */
//@ func_00300D30 0x300D30
static Mat *func_00300D30(T305Phys *c)
{
    QVec *v;
    Mat m;

    if (!(c->f12C & 4)) {
        v = func_00300CE0(c);
        vu0UnitMatrix(&m);
        m.r[0].x = v->x;
        m.r[1].y = v->y;
        m.r[2].z = v->z;
        vu0MulMatrix(&c->m90, &m, &c->m40);
        vu0MulMatrix(&c->m90, &c->m00, &c->m90);
        c->f12C |= 4;
    }
    return &c->m90;
}

/* its inverse R diag(1 / f80) R^T, cached */
//@ func_00300E50 0x300E50
static Mat *func_00300E50(T305Phys *c)
{
    QVec *v;
    Mat m;

    if (!(c->f12C & 8)) {
        v = func_00300CE0(c);
        vu0UnitMatrix(&m);
        m.r[0].x = 1.0f / v->x;
        m.r[1].y = 1.0f / v->y;
        m.r[2].z = 1.0f / v->z;
        vu0MulMatrix(&c->mD0, &m, &c->m40);
        vu0MulMatrix(&c->mD0, &c->m00, &c->mD0);
        c->f12C |= 8;
    }
    return &c->mD0;
}

/* the contact response at the offset r from the centre, ground normal n: a bounce force
   against the normal speed, then static / sliding friction on the tangent speed and the spin */
//@ func_00300F80 0x300F80
static void func_00300F80(T305Phys *c, QVec *r, QVec *n, f32 dt)
{
    QVec v;
    QVec vn;
    QVec vt;
    QVec f;
    QVec imp;
    QVec td;
    QVec ft;
    QVec dw;
    QVec iw;
    QVec rd;
    f32 fn;
    f32 idt;
    f32 d;
    f32 len;
    f32 k;
    f32 a;
    Mat *ii;

    idt = 1.0f / dt;
    func_00300C80(c);
    func_00300B40((Mat *)c->pos, r, &v);
    d = vu0InnerProduct(&v, n);
    vu0ScaleVector(&vn, n, d);
    vu0SubVector(&vt, &v, &vn);
    if (d < 0.0f) {
        k = func_00300B80(c, r, n);
        vu0ScaleVector(&f, &vn, idt * (-(1.0f + c->f118->w) * k));
    } else {
        vu0CopyVector(&f, SPR_C0);
    }
    len = vu0Distance(&vt, SPR_C0);
    fn = vu0InnerProduct(&f, n);
    if (fn > 0.0f) {
        ii = func_00300D30(c);
        vu0Normalize(&td, &vt);
        vu0ScaleVector(&td, &td, -1.0f);
        k = func_00300B80(c, r, &td);
        if (len * k > dt * (c->f118->y * fn)) {
            vu0ScaleVector(&ft, &td, c->f118->z * fn);
        } else {
            vu0ScaleVector(&ft, &vt, -idt * k);
        }
        vu0AddVector(&f, &f, &ft);
        vu0Normalize(&rd, r);
        a = vu0InnerProduct(&c->pos[3], &rd);
        if (a < 0.0f) {
            vu0ScaleVector(&rd, &rd, -1.0f);
            a = -a;
        }
        vu0ApplyMatrix(&iw, ii, &rd);
        k = vu0InnerProduct(&iw, &rd);
        if (a > k * (dt * (c->f118->y * fn))) {
            vu0ScaleVector(&dw, &rd, k * (dt * (-c->f118->z * fn)));
        } else {
            vu0ScaleVector(&dw, &rd, -a);
        }
        vu0AddVector(&c->pos[3], &c->pos[3], &dw);
    }
    vu0ScaleVector(&imp, &f, dt);
    func_00301810(c, r, &imp);
}

/* one step: move by v, turn the quaternion by spin, normalize it, rebuild the matrices */
//@ func_003013E0 0x3013E0
void func_003013E0(T305Phys *c, f32 dt)
{
    QVec dv;
    QVec w;
    QVec dq;
    Mat cp;
    QVec sq;
    QVec *q;
    f32 len;

    func_00118E30(&cp, c->pos, 0x40);
    vu0ScaleVector(&dv, &cp.r[2], dt);
    vu0AddVector(c->pos, &cp.r[0], &dv);
    vu0ScaleVector(&w, &cp.r[3], dt);
    func_003008A0(&dq, &w);
    func_003004E0(&c->pos[1], &dq, &cp.r[1]);
    q = &c->pos[1];
    vu0MulVector(&sq, q, q);
    len = sq.x + sq.y + sq.z + sq.w;
    len = vu0Sqrt(len);
    vu0DivVector(q, q, len);
    func_003006E0(c, &c->m40, &c->pos[1]);
}

/* gravity */
//@ func_00301510 0x301510
void func_00301510(T305Phys *c, f32 dt)
{
    c->pos[2].y += c->f120 * dt;
}

/* the ground contact: 1 (and the ground normal in n) when the body is in the ground */
//@ func_00301530 0x301530
int func_00301530(T305Phys *c, QVec *n, f32 dt)
{
    T305Gnd g;
    QVec p;
    QVec r;
    QVec pl;
    QVec u;
    QVec w;
    QVec s;
    f32 vn;
    f32 e;
    f32 dep;
    f32 d;
    f32 push;

    g.pos = c->pos;
    func_001FA780(&g);
    vu0CopyVector(&p, c->pos);
    vu0CopyVector(&pl, &g.nrm);
    p.y = g.hit.x;
    pl.w = vu0InnerProduct(&p, &g.nrm);
    dep = ((T301Contact)c->fn[3])(c, &pl, &r);
    p.y = g.hit.y;
    d = vu0InnerProduct(&p, &g.nrm) - pl.w;
    if (dep <= d) {
        func_00300B40((Mat *)c->pos, &r, &u);
        vn = vu0InnerProduct(&u, &g.nrm);
        if (d < dep - vn) {
            push = d - dep;
            e = vn * (vn * func_00300C80(c));
            vu0ScaleVector(&w, &g.nrm, push);
            vu0AddVector(&w, &r, &w);
            vu0AddVector(&w, c->pos, &w);
            func_003003E0(g.f04, &w, e * c->f124);
        }
    }
    if (dep < 0.0f) {
        func_00300F80(c, &r, &g.nrm, dt);
        vu0ScaleVector(&s, &g.nrm, -dep);
        vu0AddVector(c->pos, c->pos, &s);
        if (n != NULL) {
            vu0CopyVector(n, &g.nrm);
        }
        return 1;
    }
    return 0;
}

/* stop the body's motion at the offset r */
//@ func_00301760 0x301760
void func_00301760(T305Phys *c, QVec *r)
{
    QVec v;
    QVec n;
    QVec imp;

    func_00300B40((Mat *)c->pos, r, &v);
    vu0Normalize(&n, &v);
    vu0ScaleVector(&imp, &v, -func_00300B80(c, r, &n));
    func_00301810(c, r, &imp);
}

/* apply the impulse imp at the offset r (speed and spin clamped) */
//@ func_00301810 0x301810
void func_00301810(T305Phys *c, QVec *r, QVec *imp)
{
    Mat *ii;
    f32 m;
    f32 len;
    QVec dv;
    QVec t;
    QVec dw;

    ii = func_00300E50(c);
    m = func_00300C80(c);
    vu0DivVector(&dv, imp, m);
    vu0AddVector(&c->pos[2], &c->pos[2], &dv);
    len = vu0Distance(&c->pos[2], SPR_C0);
    if (len > 7500000.0f) {
        vu0ScaleVector(&c->pos[2], &c->pos[2], 7500000.0f / len);
    }
    vu0OuterProduct(&t, r, imp);
    vu0ApplyMatrix(&dw, ii, &t);
    vu0AddVector(&c->pos[3], &c->pos[3], &dw);
    len = vu0Distance(&c->pos[3], SPR_C0);
    if (len > 376.99112f) {
        vu0ScaleVector(&c->pos[3], &c->pos[3], 376.99112f / len);
    }
}

//@ func_00301A30 0x301a30
void func_00301A30(PQ301 *pq, Mat *out) {
    Mat m;
    func_00300590(&m, &pq->f10);
    vu0TransMatrix(out, &m, &pq->f00);
}

//@ func_00301AA0 0x301aa0
f32 func_00301AA0(Obj301 *o) {
    Vec t;
    Seg301 *s = o->f114;
    vu0SubVector(&t, &s->f10, &s->f00);
    return 0.5f * vu0Distance(&t, (Vec *)0x700000C0);
}

//@ func_00301B30 0x301b30
f32 func_00301B30(Obj301 *o) {
    Vec t;
    /* no local for o->f114 here (with one, as in func_00301AA0, v0/v1 swap) */
    vu0SubVector(&t, &o->f114->f10, &o->f114->f00);
    return *o->f118 * t.x * t.y * t.z;
}

/* D_003981B0 fn[2]: the inertia of a box */
//@ func_00301B80 0x301B80
void func_00301B80(T305Phys *c, QVec *out)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    vu0ScaleVectorXYZ(&d, &d, 0.5f);
    d.x = d.x * d.x;
    d.y = d.y * d.y;
    d.z = d.z * d.z;
    out->x = d.y + d.z;
    out->y = d.z + d.x;
    out->z = d.x + d.y;
    vu0ScaleVectorXYZ(out, out, func_00300C80(c) / 0.3f);
}

/* D_003981B0 fn[3]: the box corner deepest along -n (into out) and its height over the plane n */
//@ func_00301C40 0x301C40
f32 func_00301C40(T305Phys *c, QVec *n, QVec *out)
{
    QVec h;
    QVec ln;
    QVec p;
    u32 i;

    vu0SubVector(&h, &c->box->b, &c->box->a);
    vu0ScaleVectorXYZ(&h, &h, 0.5f);
    vu0ApplyMatrix(&ln, &c->m40, n);
    for (i = 0; i < 3; i++) {
        if ((&ln.x)[i] > 0.0f) {
            (&out->x)[i] = -(&h.x)[i];
        } else if ((&ln.x)[i] < 0.0f) {
            (&out->x)[i] = (&h.x)[i];
        } else {
            (&out->x)[i] = 0.0f;
        }
    }
    out->w = 0.0f;
    vu0ApplyMatrix(out, &c->m00, out);
    vu0AddVector(&p, c->pos, out);
    return vu0InnerProduct(n, &p) - n->w;
}

/* the squared distance of the point p to the box of half size h (both about the origin) */
//@ func_00301D80 0x301D80
f32 func_00301D80(QVec *h, QVec *p)
{
    QVec d;
    u32 i;

    for (i = 0; i < 3; i++) {
        (&d.x)[i] = fabsf_ee((&p->x)[i]);
    }
    vu0SubVector(&d, &d, h);
    for (i = 0; i < 3; i++) {
        if ((&d.x)[i] < 0.0f) {
            (&d.x)[i] = 0.0f;
        }
    }
    return vu0Distance2(&d, SPR_C0);
}

/* D_003981A0 fn[0]: the radius (half the largest side of the box) */
//@ func_00301E50 0x301E50
f32 func_00301E50(T305Phys *c)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    return 0.5f * t302_max(t302_max(d.x, d.y), d.z);
}

/* D_003981A0 fn[1]: the mass */
//@ func_00301EA0 0x301EA0
f32 func_00301EA0(T305Phys *c)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    return 33.510323f * c->f118->x * d.x * d.y * d.z;
}

/* D_003981A0 fn[2]: the inertia of a round shape */
//@ func_00301F00 0x301F00
void func_00301F00(T305Phys *c, QVec *out)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    vu0ScaleVectorXYZ(&d, &d, 0.5f);
    d.x = d.x * d.x;
    d.y = d.y * d.y;
    d.z = d.z * d.z;
    out->x = d.y + d.z;
    out->y = d.z + d.x;
    out->z = d.x + d.y;
    vu0ScaleVectorXYZ(out, out, 0.2f * func_00300C80(c));
}

/* d = the rotation by the rotation vector axis (axis * angle) applied to m */
//@ func_00301FC0 0x301FC0
static void func_00301FC0(void *d, void *m, QVec *axis)
{
    f32 r[4][4];
    f32 q[4];
    f32 t2[4];
    f32 t1[4];
    f32 t0[4];
    f32 len;
    f32 s, c;
    f32 x2;
    u32 i, j, k;

    len = vu0Distance(axis, SPR_C0);
    if (0.0f != len) {
        T301_MICRO20(0.5f * len, s, c);
        vu0ScaleVectorXYZ(q, axis, s / len);
        q[3] = c;
        for (i = 0; i < 3; i++) {
            x2 = 2.0f * q[i];
            t2[i] = x2 * q[i];
            t1[i] = 2.0f * q[3] * q[i];
            t0[i] = x2 * q[(i + 1) % 3];
        }
        vu0UnitMatrix(r);
        for (i = 0; i < 3; i++) {
            j = (i + 1) % 3;
            k = (i + 2) % 3;
            r[i][i] -= t2[j] + t2[k];
            r[j][i] = t0[i] - t1[k];
            r[k][i] = t0[k] + t1[j];
        }
        vu0MulMatrix(d, r, m);
    }
}

//@ func_00302200 0x302200
static Eff *func_00302200(void *a, QVec *b, QVec *v, QVec *c)
{
    Eff *e = func_001776A0();

    if (e != NULL) {
        func_001B3410(e, a, b, c, NULL);
        vu0CopyVector(e, v);
        vu0CopyVector(&e->f30, v);
        vu0CopyVector(e->pad40, v);
    }
    return e;
}

/* the type table's f14: how many of the stage objects fn accepts */
//@ func_003022A0 0x3022A0
int func_003022A0(int a0, int (*fn)(u32, void *), void *arg)
{
    int cnt = 0;
    u32 i = 0;
    u32 n = func_00196F70();

    for (; i < n; i++) {
        if (fn(i, arg)) {
            cnt++;
        }
    }
    return cnt;
}

//@ func_00302330 0x302330
void func_00302330(int i)
{
    func_002BB340(i, 3);
}

//@ func_00302350 0x302350
static void func_00302350(Obj70 *o, void *m, f32 f)
{
    QVec save[4];
    QVec *mm = (QVec *)o;   /* a second name: the first copy and the call keep o in a0 */

    vu0CopyMatrix(save, o);
    vu0MulMatrix(mm, mm, m);
    func_002084D0(o, f);
    vu0CopyMatrix(mm, save);
}

//@ func_00302410 0x302410
void func_00302410(void)
{
    T302Snd *p = (T302Snd *)D_005EC090;
    int n = 32;

    D_0039C7C4 = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

//@ func_00302450 0x302450
static u8 func_00302450(void)
{
    T302Snd *p = D_0039C7C4;

    if (p == NULL) {
        return 0xFF;
    }
    D_0039C7C4 = p->next;
    p->h = 0x107;
    return ((u8 *)p - D_005EC090) / 32;
}

//@ func_003024A0 0x3024A0
static void func_003024A0(u8 id)
{
    if (id != 0xFF) {
        T302Snd *p = (T302Snd *)(D_005EC090 + id * 32);
        p->next = D_0039C7C4;
        D_0039C7C4 = p;
    }
}

/* from src/tu_00302200.c (already C there, batch 101) */
//@ func_003024E0 0x3024E0
static u8 *func_003024E0(u8 id) {
    return D_005EC090 + id * 32;
}

/* is a player inside the x / z box lo..hi */
//@ func_00302500 0x302500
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

/* is a player within r of pos */
//@ func_003025D0 0x3025D0
static int func_003025D0(QVec *pos, f32 r)
{
    T304Idx i;

    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (vu0Distance(pos, &D_00484350[i].f40) <= r) {
                break;
            }
        }
    }
    return i != 2;
}

static inline int t302_snd(int n)
{
    if (n <= 0) {
        return 0xFF;
    }
    if (n < 0x30) {
        return n + 0x6FF;
    }
    if (n < 0x78) {
        return n + 0x1D0;
    }
    if (n < 0x84) {
        return n + 0x588;
    }
    return 0xFF;
}

/* the object's sound k (bit 7: only near a player, bit 6: follows a slot, bits 0-5: offset);
   returns the sound slot or 0xFF */
//@ func_003026B0 0x3026B0
static u8 func_003026B0(Obj70 *o, u8 k)
{
    u8 id = 0xFF;       /* declared before pos: pos gets the lower register */
    QVec *pos = (QVec *)((u8 *)o + 0x40);
    f32 r;
    int s;
    int h;
    int b;              /* named: k & 0x3F (unnamed, numbered later) gets the lower register */

    if (k & 0x80) {
        r = 5000.0f;
        if (func_003025D0(pos, r)) {
            s = t302_snd(func_002081B0(o->f54, 8));
            if (s != 0xFF) {
                b = k & 0x40;
                s += k & 0x3F;
                if (b) {
                    id = func_00302450();
                    if (id == 0xFF) {
                        h = 0x107;
                    } else {
                        T302Snd *p = (T302Snd *)func_003024E0(id);
                        vu0CopyVector(&p->pos, pos);
                        h = func_002EACD0(s, 1, &p->pos);
                        p->h = h;
                        if (h == 0x107) {
                            func_003024A0(id);
                            id = 0xFF;
                        }
                    }
                } else {
                    h = func_002EACD0(s, 0, pos);
                }
                if (h != 0x107) {
                    func_002E9E20(h, 0.0f, 600.0f, 3000.0f, r, 0.5f);
                }
            }
        }
    }
    return id;
}

/* has the slot's object moved its full length */
//@ func_00302850 0x302850
static int func_00302850(T302Par *p, ActSlot *s)
{
    Obj70 *o = s->obj;
    f32 len;
    f32 t;
    f32 v, a;
    int on;

    if (p->f03 == 0) {
        len = p->len;
    } else {
        T302ORec *r = func_002081F0(o->f54);
        len = r->box.b.y - r->box.a.y;
    }
    t = s->f4;
    on = act_on(s->f9);
    v = on ? p->v0 : p->v1;
    a = on ? p->a0 : p->a1;
    return fabsf_ee(t * (v + 0.5f * a * t)) >= fabsf_ee(len);
}

/* move the object along the block's direction (the type table's f1C wrappers) */
//@ func_00302950 0x302950
static void func_00302950(T302Par *p, Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);
    f32 d;
    QVec v;             /* declared in reverse address order */
    QVec m[4];
    QVec q;

    if (p->f03 == 0) {
        d = p->len;
    } else {
        T302ORec *r = func_002081F0(o->f54);
        d = r->box.b.y - r->box.a.y;
    }
    if (s == NULL) {
        u8 b = (D_004E2F70[0] & 0x100000) ? 2 : 1;
        if (p->mask & b) {
            return;
        }
    } else {
        int on = act_on(s->f9);
        f32 t = s->f4;
        f32 sv = on ? p->v0 : p->v1;
        f32 sa = on ? p->a0 : p->a1;
        f32 x = t * (sv + 0.5f * sa * t);
        if (on) {
            if (fabsf_ee(x) < fabsf_ee(d)) {
                d = x;
            }
        } else if (fabsf_ee(x) > fabsf_ee(d)) {
            d = 0.0f;
        } else {
            d += x;
        }
    }
    switch (p->mode) {
    case 0:
        vu0ScaleVector(&v, &p->dir, d);
        vu0TransMatrix(m, (void *)0x70000000, &v);
        break;
    case 2:
        {
            f32 c = vu0Sqrt(1.0f - d * d);
            d = vu0Micro30(d, c);
        }
    case 1:
        vu0ScaleVector(&v, &p->dir, d);
        func_003008A0(&q, &v);
        func_00300590(m, &q);
        break;
    default:
        return;
    }
    func_00302350(o, m, f);
}

//@ func_00302C00 0x302C00
static void func_00302C00(T302Par *p, void *src, int size)
{
    func_00118E30(p, src, 0x30);
}

/* stop the slot's sound */
static inline void t302_stop(ActSlot *s)
{
    if (s->fA != 0xFF) {
        T302Snd *p = (T302Snd *)func_003024E0(s->fA);
        if (p != NULL) {
            func_002E9ED0(p->h);
            func_003024A0(s->fA);
        }
    }
}

//@ func_00302C20 0x302C20
static int func_00302C20(T302Par *p, ActSlot *s)
{
    int k;

    if (func_00302850(p, s)) {
        if (act_on(s->f9)) {
            k = 1;
        } else {
            s->obj->f68 = 0;
            k = 3;
        }
        t302_stop(s);
        func_003026B0(s->obj, p->snd[k]);
        return 1;
    }
    return 0;
}

//@ func_00302D10 0x302D10
static int func_00302D10(Obj70 *o, int st, int type, int f)
{
    ActSlot *s = func_002BA840(o);

    if (s != NULL && s->f8 == type) {
        t302_stop(s);
    }
    func_002BA880(o);
    switch ((u8)st) {
    case 0:
    case 1:
        func_002BAB70(type, o, st);
        o->f68 = f;
        return 1;
    case 2:
        o->f68 = f;
        return 1;
    case 3:
        o->f68 = 0;
        return 1;
    }
    return 0;
}

//@ func_00302E20 0x302E20
static int func_00302E20(T302Par *p, Obj70 *o, int st)
{
    ActSlot *s;

    if (p->f02) {
        func_002BA910(o, !act_on(st));
    }
    switch ((u8)st) {
    case 0:
        s = func_002BA840(o);
        if (s != NULL) {
            s->fA = func_003026B0(o, p->snd[0]);
        }
        /* fall through */
    case 2:
        return 1;
    case 1:
        s = func_002BA840(o);
        if (s != NULL) {
            s->fA = func_003026B0(o, p->snd[2]);
        }
        return 1;
    case 3:
        return 1;
    }
    return 0;
}

//@ func_00302F50 0x302F50
static void func_00302F50(T302Grp *g)
{
    int i;

    for (i = 0; i < 4; i++) {
        g->rec[i].f00 = 0;
        g->rec[i].f01 = 3;
        g->rec[i].d01 = 0xFF;
    }
}

//@ func_00302F90 0x302F90
static int func_00302F90(u8 *cell, T302Col *c)
{
    if (func_00190F50(cell, c->f0[0x13])) {
        if (c->n == 0x15) {
            return 0;
        }
        c->list[c->n] = *(u16 *)cell;
        c->n++;
    }
    return 1;
}

//@ func_00303010 0x303010
void func_00303010(void)
{
    u32 n;              /* u32 count-down declared before p: the original's a2 / a1 */
    T302Ev *p;

    func_00118BC0(D_005EC490, 0x100);
    p = D_005EC490;
    D_0039C7C8 = p;
    for (n = 15; n != 0; n--) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

/* the stage word (the != 2 arm first, as MiniMap.c mn_dd) */
static inline int t302_stage(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004DEAB0.f432C[D_004E2FA8[0] % 5];
}

/* init: take the rows of the stage table for this stage */
//@ func_00303080 0x303080
static void func_00303080(T302Grp *g, u8 *data, u32 size)
{
    u32 n;
    u32 k;

    for (n = size / 32; n != 0; n--, data += 32) {
        if (data[0] == t302_stage()) {
            func_00118E30(&g->rec[data[1]].d00, data, 32);
        }
    }
    for (k = 0; k < 4; k++) {
        T302Rec *r = &g->rec[k];
        if (g->rec[k].d01 == k) {
            f32 v = 60.0f * r->d1C;
            r->f04 = 0.5f * v * v;
        }
    }
}

//@ func_00303190 0x303190
static int func_00303190(T302Grp *g, u8 *data)
{
    g->f05 = data[0];
    return 1;
}


/* step a spawner event of the slot; 0 = keep it, 1 = done */
//@ func_003031A0 0x3031A0
static int func_003031A0(T302Grp *g, ActSlot *s)
{
    T302Ev *ev = &D_005EC490[s->fA];
    f32 t = s->f4;
    T302Rec *r = &g->rec[ev->k];
    f32 t0 = t - func_002BB490();
    f32 t1;
    f32 end;

    for (;;) {
        if (t0 <= 0.0f && 0.0f < t) {
            ev->t = func_00300360(r->d10, r->d14);
        }
        if (t0 <= ev->t && ev->t < t) {
            g->fn(&r->d00, s);
        }
        t1 = ev->t + r->d18;
        if (t0 <= t1 && t1 < t) {
            u32 span = (u16)(r->d0A - r->d08);  /* masked once, before ev->i = 0 */
            ev->i = 0;
            ev->n = r->d08 + (span ? t302_rand() % span : 0);
        }
        end = t1 + ev->n * r->d0C;
        for (; ev->i < ev->n; ev->i++) {
            f32 te = t1 + ev->i * r->d0C;
            Eff *e;
            if (!(t0 <= te && te < t)) {
                break;
            }
            e = func_003037D0(r);
            if (e != NULL) {
                e->f96 = r->f01;
            }
        }
        if (!(end <= t)) {
            break;
        }
        t0 -= end;
        t -= end;
    }
    s->f4 = t;
    if (s->obj->f69 & 8) {
        return 0;
    }
    r->f00--;
    if (r->f00 > 0) {
        QVec *p = OBJ_POS(s->obj);
        f32 inv = 1.0f / r->f00;
        r->f08 *= r->f00 + 1;
        r->f0C *= r->f00 + 1;
        r->f08 -= p->x;
        r->f0C -= p->z;
        r->f08 *= inv;
        r->f0C *= inv;
    }
    ev->next = D_0039C7C8;
    D_0039C7C8 = ev;
    return 1;
}

/* start a spawner event for the object (the current row of g, state st) */
//@ func_00303550 0x303550
static int func_00303550(T302Grp *g, Obj70 *o, int st)
{
    T302Rec *r;
    int n;
    ActSlot *s;

    /* the select keeps the empty then-arm (`b` over r = NULL) */
    r = &g->rec[g->f05];
    r = (r->d01 == g->f05) ? r : NULL;
    /* if / else, not ?: (with ?: the r != NULL test moves above it) */
    n = func_002081B0(o->f54, 7);
    if (n == 0) {
        n = 0x28;
    } else {
        n = n - 1;
    }
    if (r != NULL && n == r->d04) {
        if (act_on(st)) {
            if (D_0039C7C8 == NULL) {
                return 0;
            }
            s = func_002BAB70(g->f04, o, st);
            if (s != NULL) {
                QVec *p = OBJ_POS(o);
                f32 inv;
                r->f08 *= r->f00;
                r->f0C *= r->f00;
                r->f00++;
                r->f08 += p->x;
                r->f0C += p->z;
                inv = 1.0f / r->f00;
                r->f08 *= inv;
                r->f0C *= inv;
                s->fA = D_0039C7C8 - D_005EC490;
                D_0039C7C8->k = g->f05;
                D_0039C7C8 = D_0039C7C8->next;
                return 1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

/* a random one of the n entries of l */
static inline int t303_pick(int *l, int n)
{
    return l[n ? t302_rand() % n : 0];
}

/* player record i */
static inline Chara *t303_chr(int i)
{
    return &D_00484350[i];
}

/* starts the effect of a spawner row at a random cell of its kind, or near a random player who
   stands on one, aimed away from the row's centre */
//@ func_003037D0 0x3037d0
static Eff *func_003037D0(T302Rec *r)
{
    u8 cell[2];
    int lst[2];
    T302XZ xz;
    QVec w;
    QVec v;
    QVec d;
    T302Col col;
    T302Fx *fx = t305_fx((T302Fx *)((u8 *)D_0039C4F0 + 0x10), r->d05);

    if (r->d06 == 0) {
        u8 *c;
        int n;
        col.n = 0;
        col.f0 = (u8 *)r;
        func_001907E0(func_00302F90, &col);
        n = col.n;
        if (n > 0) {
            c = (u8 *)&col.list[n ? t302_rand() % n : 0];
            v.x = c[0] * 5000 + t302_rand() * 5000 / 0xFFFF;
            v.y = func_00193780(0);
            v.z = c[1] * 5000 + t302_rand() * 5000 / 0xFFFF;
            v.w = 1.0f;
            v.y = func_001FA700(&v);
        } else {
            return 0;
        }
    } else {
        T304Idx i;
        int cnt = 0;
        for (i = 0; i < 2; i++) {
            if (((T304Cam *)D_004C4130)[i].b0) {
                func_00191510(&xz, &D_00484350[i].f40);
                cell[0] = (int)xz.x / 5000;
                cell[1] = (int)xz.z / 5000;
                if (func_00190F50(cell, r->d03)) {
                    lst[cnt++] = i;
                }
            }
        }
        if (cnt != 0) {
            vu0CopyVector(&v, &t303_chr(t303_pick(lst, cnt))->f40);
            v.x += 2000.0f * func_00300360(-1.0f, 1.0f);
            v.z += 2000.0f * func_00300360(-1.0f, 1.0f);
            xz.x = v.x;
            xz.z = v.z;
            cell[0] = (int)xz.x / 5000;
            cell[1] = (int)xz.z / 5000;
            if (func_00190F50(cell, r->d03)) {
                v.y = func_001FA700(&v);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    vu0CopyVector(&w, (void *)0x70000030);
    w.x = r->f08;
    w.z = r->f0C;
    vu0SubVector(&d, &v, &w);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    return func_00303D30(fx, &v, &d, r->d1C);
}

//@ func_00303CF0 0x303CF0
static void func_00303CF0(T302Grp *g, u8 *k, int v)
{
    T302Rec *r = &g->rec[*k];
    r->f01 = v;
}

/* int, not u8: func_00308180 masks the result itself (andi 0xFF after the call); this
   function's lbu matches either way */
//@ func_00303D10 0x303D10
static int func_00303D10(T302Grp *g, u8 *k)
{
    T302Rec *r = &g->rec[*k];
    return r->f01;
}

//@ func_00303D30 0x303D30
Eff *func_00303D30(T302Fx *a, QVec *pos, QVec *dir, f32 t)
{
    f32 ft = 60.0f * t;
    QVec p;
    QVec q;

    vu0CopyVector(&p, pos);
    p.y = p.y - 0.5f * ft * ft;
    vu0ScaleVectorXYZ(&q, dir, -a->f39 * ft);
    vu0AddVector(&q, &p, &q);
    q.y = p.y;
    return func_00302200(a, &p, &q, dir);
}

/* the type table's f00 of action type 0 */
//@ func_00303DE0 0x303DE0
void func_00303DE0(u8 *data, u32 size)
{
    D_0039C7C0 = size / 32;
    func_00118E30(D_005EC050, data, size);
}

/* pose the object's parts for action type 0: the first two parts turn by +-len (the time in
   the slot's state, up to the row's len), then the object's own matrix */
//@ func_00303E20 0x303E20
void func_00303E20(Obj70 *o, f32 t)
{
    ActSlot *s = func_002BA840(o);
    int ids[2] = {0};
    QVec n[4];
    QVec m[4];
    T302Row0 *row;
    f32 len;
    f32 k;
    T302Hdr *h;
    u32 cnt;
    u16 *e;
    u32 i;

    row = (T302Row0 *)(D_005EC050 + *func_002BB300(func_002081B0(o->f54, 10)) * 32);
    if (s == NULL) {
        k = 1.0f;
        len = row->len;
    } else {
        int on = act_on(s->f9);
        int j;
        f32 x;
        switch (on) {
        case 0:
            j = 1;
            break;
        default:
            j = 0;
            break;
        }
        x = s->f4 * row->t[j];
        if (on) {
            len = t302_min(x, row->len);
        } else {
            len = t302_max(row->len - x, 0.0f);
        }
        k = len / row->len;
    }
    h = func_002081F0(o->f54);
    cnt = h->f4;
    for (i = 0, e = h->e; i < cnt && i < 2; e = func_002082B0(e), i++) {
        ids[i] = *e;
    }
    for (i = 0, e = h->e; i < cnt && i < 2; e = func_002082B0(e), i++) {
        QVec *v = func_002106B0(*e);
        if (i < 2) {
            vu0Micro70(m, (void *)0x70000000, len * D_00398170[i]);
        } else {
            vu0UnitMatrix(m);
        }
        func_00208390(n, e);
        vu0MulMatrix(n, n, m);
        if (v != NULL) {
            n[3].z -= k * (v[1].z - v[0].z);
        }
        vu0MulMatrix(n, o, n);
        func_002065B0(o, *e, n, t);
    }
    if (!(o->f69 & 0x10)) {
        u32 b = o->f5A;
        if (b < 0xFF) {
            int mode = (o->f69 & 0x20) ? 1 : 2;
            for (i = 0; i < h->f2; i++) {
                func_002F50B0(b + i, mode, t);
            }
        }
    }
}

//@ func_00304200 0x304200
static int func_00304200(ActSlot *s)
{
    int on = act_on(s->f9);
    T302Row0 *row;
    int i;

    row = (T302Row0 *)(D_005EC050 + *func_002BB300(func_002081B0(s->obj->f54, 10)) * 32);
    /* a switch: `on ? 0 : 1` and if / else become sltu / xori */
    switch (on) {
    case 0:
        i = 1;
        break;
    default:
        i = 0;
        break;
    }
    return s->f4 * row->t[i] >= row->len;
}

//@ func_003042D0 0x3042D0
int func_003042D0(ActSlot *s)
{
    Obj70 *o;
    u8 *row;
    int k;

    if (func_00304200(s)) {
        o = s->obj;
        row = D_005EC050 + *func_002BB300(func_002081B0(o->f54, 10)) * 32;
        if (act_on(s->f9)) {
            k = 1;
        } else {
            o->f68 = 0;
            k = 3;
        }
        t302_stop(s);
        func_003026B0(o, row[0x10 + k]);
        return 1;
    }
    return 0;
}

//@ func_003043F0 0x3043F0
int func_003043F0(Obj70 *o, int st)
{
    u8 *e = func_002BB300(func_002081B0(o->f54, 10));
    ActSlot *s = func_002BA840(o);
    u8 *row;

    if (s != NULL && s->f8 == 0) {
        t302_stop(s);
    }
    row = D_005EC050 + *e * 32;
    func_002BA880(o);
    switch ((u8)st) {
    case 0:
        func_002BA910(o, 0);
        s = func_002BAB70(0, o, st);
        if (s == NULL) {
            return 0;
        }
        o->f68 = 4;
        s->fA = func_003026B0(o, row[0x10]);
        return 1;
    case 1:
        func_002BA910(o, 1);
        s = func_002BAB70(0, o, st);
        if (s == NULL) {
            return 0;
        }
        s->fA = func_003026B0(o, row[0x12]);
        return 1;
    case 2:
        func_002BA910(o, 0);
        o->f68 = 4;
        return 1;
    case 3:
        func_002BA910(o, 1);
        o->f68 = 0;
        return 1;
    }
    return 0;
}

/* the wrappers of one parameter block (the fourth family, D_005EBF50, is in the back) */
#define T302_F1C(name, P)                                                       \
    void name(Obj70 *o, f32 f) { func_00302950(&P, o, f); }
#define T302_F00(name, P)                                                       \
    void name(void *data, int size) { func_00302C00(&P, data, size); }
#define T302_F18(name, P)                                                       \
    int name(ActSlot *s) { return func_00302C20(&P, s); }
#define T302_F14(name, P, T, F)                                                 \
    int name(Obj70 *o, int st) {                                                \
        if (func_00302D10(o, st, T, F)) {                                       \
            return func_00302E20(&P, o, st);                                    \
        }                                                                       \
        return 0;                                                               \
    }

//@ func_003045B0 0x3045B0
T302_F1C(func_003045B0, D_005EC020)
//@ func_003045E0 0x3045E0
T302_F00(func_003045E0, D_005EC020)
//@ func_00304610 0x304610
T302_F18(func_00304610, D_005EC020)
//@ func_00304640 0x304640
T302_F14(func_00304640, D_005EC020, 1, 5)
//@ func_003046A0 0x3046A0
T302_F1C(func_003046A0, D_005EBFF0)
//@ func_003046D0 0x3046D0
T302_F00(func_003046D0, D_005EBFF0)
//@ func_00304700 0x304700
T302_F18(func_00304700, D_005EBFF0)
//@ func_00304730 0x304730
T302_F14(func_00304730, D_005EBFF0, 2, 6)
//@ func_00304790 0x304790
T302_F1C(func_00304790, D_005EBFC0)
//@ func_003047C0 0x3047C0
T302_F00(func_003047C0, D_005EBFC0)
//@ func_003047F0 0x3047F0
T302_F18(func_003047F0, D_005EBFC0)
//@ func_00304820 0x304820
T302_F14(func_00304820, D_005EBFC0, 4, 7)

/* ---- the back: action types 5, 0xB and 0x25, the camera-gated sound of type 1 ---- */

/* restart the slot's sound if it is not playing (d = the five func_002E9E20 values) */
//@ func_00304880 0x304880
static void func_00304880(ActSlot *s, f32 *d)
{
    T302Snd *p = (T302Snd *)func_003024E0(s->fB);

    if (p != NULL && p->h == 0x107) {
        p->h = func_002EACD0(p->id, 1, &p->pos);
        if (p->h != 0x107) {
            func_002E9E20(p->h, d[0], d[1], d[2], d[3], d[4]);
        }
    }
}

/* stop the slot's sound (keep the sound slot) */
//@ func_00304910 0x304910
static void func_00304910(ActSlot *s)
{
    T302Snd *p = (T302Snd *)func_003024E0(s->fB);

    if (p != NULL && p->h != 0x107) {
        func_002E9ED0(p->h);
        p->h = 0x107;
    }
}

//@ func_00304960 0x304960
int func_00304960(int i, u8 *data, int st)
{
    return func_002BA7D0(i) != NULL || act_on(st);
}

//@ func_003049E0 0x3049E0
int func_003049E0(int i, u8 *data, int st)
{
    ActSlot *s = func_002BA7D0(i);

    if (s != NULL && s->fA == 0) {
        func_00304910(s);
        func_003024A0(s->fB);
        func_002BA7F0(i);
        s = NULL;
    }
    if (act_on(st)) {
        return s != NULL;
    }
    return s == NULL;
}

/* Is either camera (D_004C4130[i], flag bit 0 of byte 0x230) closer than 5000 to the
   object's slot vector? The enum counter keeps the loop's constant-init guard. p stays in a1
   across func_003024E0 because that is a static function defined above (batch 97 / 101). */
//@ func_00304AB0 0x304AB0
int func_00304AB0(ActSlot *p) {
    u8 *q = func_003024E0(p->fB);
    T304Idx i;
    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (vu0Distance(&D_00484350[i].f40, q + 0x10) < 5000.0f) {
                break;
            }
        }
    }
    if (i == 2) {
        func_00304910(p);
    } else {
        func_00304880(p, D_00398180);
    }
    return 0;
}

/* type 1's f1C: the object's sound follows the mean position of the objects in the group */
//@ func_00304BE0 0x304be0
int func_00304BE0(Obj70 *o, int st)
{
    u16 id = o->f54;
    int snd = t302_snd(func_002081B0(id, 8));
    u8 n;
    ActSlot *s;
    T302Snd *p;
    QVec v;

    func_00309B30(o, st);
    if (snd != 0xFF) {
        func_002081F0(id);
        n = func_002081B0(id, 10);
        s = func_002BA7D0(n);
        if (s == NULL && act_on(st)) {
            s = func_002BAAA0(n, st);
            if (s != NULL) {
                u8 k = func_00302450();
                if (k == 0xFF) {
                    func_002BA7F0(n);
                    s = NULL;
                } else {
                    p = (T302Snd *)func_003024E0(k);
                    s->fA = 0;
                    s->fB = k;
                    p->h = 0x107;
                }
            }
        }
        if (s != NULL) {
            int b8;
            u8 k;
            p = (T302Snd *)func_003024E0(s->fB);
            b8 = o->f69 & 8;
            if (act_on(st)) {
                p->id = snd;
                /* each count converted in its own block-scoped float (the original's empty
                   bltz before the u8 -> float diamond, and the addresses recomputed) */
                if (!b8) {
                    s->fA++;
                    k = s->fA;
                    {
                        f32 f1 = k - 1;
                        vu0ScaleVector(&v, &p->pos, f1);
                    }
                    vu0AddVector(&v, &v, OBJ_POS(o));
                    {
                        f32 fk = k;
                        vu0DivVector(&p->pos, &v, fk);
                    }
                }
            } else if (b8) {
                s->fA--;
                k = s->fA;
                if (k > 0) {
                    {
                        f32 f1 = k + 1;
                        vu0ScaleVector(&v, &p->pos, f1);
                    }
                    vu0SubVector(&v, &v, OBJ_POS(o));
                    {
                        f32 fk = k;
                        vu0DivVector(&p->pos, &v, fk);
                    }
                }
            }
        }
    }
    return 1;
}

/* type 5's f1C: raise / lower the object by the row's length */
//@ func_00304F40 0x304F40
void func_00304F40(Obj70 *o, f32 f)
{
    int b8 = o->f69 & 8;
    u8 n = func_002081B0(o->f54, 10);
    ActSlot *s = func_002BA7D0(n);
    T302Row5 *r = &D_005EBF80[*func_002BB300(n)];
    f32 d;
    QVec v;
    QVec m[4];

    if (s == NULL) {
        if (b8) {
            d = r->len;
        } else {
            d = 0.0f;
            o->f68 = 0;
        }
    } else if (b8) {
        f32 x = s->f4 * r->v[0];
        d = x;
        if (fabsf_ee(x) > fabsf_ee(r->len)) {
            d = r->len;
        }
    } else {
        f32 x = s->f4 * r->v[1];
        if (fabsf_ee(x) > fabsf_ee(r->len)) {
            d = 0.0f;
        } else {
            d = x + r->len;
        }
    }
    v.x = 0.0f;
    v.y = d;
    v.z = 0.0f;
    v.w = 1.0f;
    vu0TransMatrix(m, (void *)0x70000000, &v);
    func_00302350(o, m, f);
}

/* type 5's f00: take the rows of this stage */
//@ func_003050A0 0x3050a0
void func_003050A0(u8 *data, u32 size)
{
    u32 n = size / 16;
    T302Row5 *r;
    u8 *p = data;       /* a copy declared last: data gets s0 below n s2 / r s1 */

    D_0039C7BC = 0;
    /* the count against sizeof (size_t): dsll32 / dsra32 + sltiu */
    for (r = D_005EBF80; n != 0 && D_0039C7BC < sizeof(D_005EBF80) / sizeof(D_005EBF80[0]);
         p += 16, n--) {
        if (*(int *)p == t302_stage()) {
            func_00118E30(r, p, 16);
            r++;
            D_0039C7BC++;
        }
    }
}

/* type 5's f18: has the slot's object moved its full length */
//@ func_00305180 0x305180
int func_00305180(ActSlot *s)
{
    int on = act_on(s->f9);
    T302Row5 *r = &D_005EBF80[s->fA];
    f32 v = on ? r->v[0] : r->v[1];

    return fabsf_ee(s->f4 * v) >= fabsf_ee(r->len);
}

/* type 5's f1C: move the object's parts (their vector pairs) by the row's length */
//@ func_00305220 0x305220
int func_00305220(Obj70 *o, int st)
{
    u8 *e = func_002BB300(func_002081B0(o->f54, 10));
    T302Hdr *h = func_002081F0(o->f54);
    u32 bits;
    u16 *ent;
    u32 i;
    QVec *v;
    u32 b8;
    int on;
    f32 d;

    /* declared in register order, assigned in this order (the b8 andi lands in the
       switch's first delay slot) */
    bits = o->f5C;
    ent = h->e;
    v = (QVec *)(SPR(u8 *, 0x1D4) + o->f56 * 32);
    i = 0;
    b8 = o->f69 & 8;
    on = act_on(st);
    if ((!b8 && on) || (b8 && !on)) {
        d = D_005EBF80[*e].len;
        d = on ? d : -d;
        for (; i < h->f4; ent = func_002082B0(ent), i++) {
            if (bits & (1 << i)) {
                u32 n = func_00210670(*ent);
                while (n != 0) {
                    n--;
                    v[0].y += d;
                    v[1].y += d;
                    v += 2;
                }
            }
        }
        o->f68 = 8;
        func_002BA9E0(o, on);
    }
    return 1;
}

/* type 5's f0C */
//@ func_003053F0 0x3053f0
int func_003053F0(int i, u8 *data, int st)
{
    ActSlot *s;

    func_002BA7F0(i);
    switch ((u8)st) {
    case 0:
    case 1:
        s = func_002BAAA0(i, st);
        if (s != NULL) {
            s->fA = data[0];
            return 1;
        }
        break;
    case 2:
    case 3:
        return 1;
    }
    return 0;
}

//@ func_003054A0 0x3054A0
T302_F1C(func_003054A0, D_005EBF50)
//@ func_003054D0 0x3054D0
T302_F00(func_003054D0, D_005EBF50)
//@ func_00305500 0x305500
T302_F18(func_00305500, D_005EBF50)
//@ func_00305530 0x305530
T302_F14(func_00305530, D_005EBF50, 0xB, 9)

/* type 0x25's f00 */
//@ func_00305590 0x305590
void func_00305590(void *data, int size)
{
    func_00118E30(&D_005EBF10, data, 0x40);
}

/* the time of one rise and fall of type 0x25 */
static inline f32 t302_total(void)
{
    f32 rise = D_005EBF10.h / D_005EBF10.up;
    f32 fall = D_005EBF10.h / D_005EBF10.down;

    return rise + fall;
}

/* the height of type 0x25 at time t */
//@ func_003055C0 0x3055C0
static f32 func_003055C0(f32 t)
{
    f32 t0 = D_005EBF10.h / D_005EBF10.up;

    if (t < t0) {
        return D_005EBF10.up * t;
    }
    return D_005EBF10.h - D_005EBF10.down * (t - t0);
}

/* type 0x25's f1C: turn the object about the axis through the pivot */
//@ func_00305610 0x305610
void func_00305610(Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);
    f32 d;
    QVec n[4];
    QVec m[4];
    QVec a;
    QVec b;

    if (s == NULL) {
        d = D_005EBF10.h1;
    } else if (s->obj->f69 & 8) {
        f32 t = s->f4;
        if (t < 0.0f) {
            f32 tt = t302_total();
            d = func_003055C0(tt + t);
        } else {
            d = t * D_005EBF10.v1;
        }
    } else {
        d = func_003055C0(s->f4);
    }
    vu0ScaleVector(&a, &D_005EBF10.pivot, -1.0f);
    vu0ScaleVector(&b, &D_005EBF10.axis, d);
    vu0Micro40(m, &b);
    vu0TransMatrix(n, (void *)0x70000000, &a);
    vu0MulMatrix(n, m, n);
    vu0TransMatrix(n, n, &D_005EBF10.pivot);
    func_00302350(o, n, f);
}

/* type 0x25's f18 */
//@ func_003057F0 0x3057f0
int func_003057F0(ActSlot *s)
{
    Obj70 *o = s->obj;
    int near = !(o->f69 & 1);
    f32 t;

    if (o->f69 & 8) {
        if (!(s->f4 < D_005EBF10.h1 / D_005EBF10.v1)) {
            func_00304910(s);
            func_003024A0(s->fB);
            return 1;
        }
        if (!(s->f4 < 0.0f)) {
            if (near && func_003025D0(OBJ_POS40(o), 2250.0f)) {
                func_00304880(s, D_00398180);
            } else {
                func_00304910(s);
            }
        }
        return 0;
    }
    t = t302_total();
    if (!(s->f4 < t)) {
        QVec *pos = OBJ_POS40(o);
        s->f4 -= t;
        if (near && func_003025D0(pos, 2250.0f)) {
            int h = func_002EACD0(D_005EBF10.snd0 + 0x700, 0, pos);
            if (h != 0x107) {
                func_002E9E20(h, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
            }
        }
    }
    return 0;
}

/* type 0x25's f14 */
//@ func_003059A0 0x3059A0
int func_003059A0(Obj70 *o, int st)
{
    ActSlot *s = func_002BA840(o);

    if (s != NULL) {
        func_003024A0(s->fB);
        s->fB = 0xFF;
    }
    switch ((u8)st) {
    case 0:
        if (s != NULL) {
            u8 id = func_00302450();
            f32 t = t302_total();
            s->f4 -= t;
            s->fB = id;
            if (id != 0xFF) {
                T302Snd *p = (T302Snd *)func_003024E0(id);
                p->h = 0x107;
                p->id = D_005EBF10.snd1 + 0x700;
                vu0CopyVector(&p->pos, OBJ_POS40(o));
            }
        }
        return 1;
    case 2:
        func_002BA880(o);
        return 1;
    case 1:
    case 3:
        o->f68 = 10;
        func_002BAB70(0xD, o, st);
        return 1;
    }
    return 0;
}


/* entry 3 of the physics callback table D_003981A0: steer the object along the stage's path
   (pushed away from the path's nearest segment within 3000) and turn the normal n into out */
//@ func_00305AE0 0x305AE0
f32 func_00305AE0(T305Phys *o, QVec *n, QVec *out)
{
    T302XZ acc;
    QVec d;
    QVec t;
    QVec a;
    QVec b;
    QVec dir;
    QVec h;
    f32 r;
    f32 m;
    u32 i;

    vu0SubVector(&d, &o->box->b, &o->box->a);
    m = t302_max(t302_max(d.x, d.y), d.z);
    r = 0.5f * m;
    acc.x = 0.0f;
    acc.z = 0.0f;
    if (func_00300360(0.0f, 1.0f) < 0.75f) {
        for (i = 0; i + 1 < D_005EBEB0.n; i++) {
            f32 da, db, dp, dist;
            a.x = D_005EBEB0.pt[i].x;
            a.y = 0.0f;
            a.z = D_005EBEB0.pt[i].z;
            a.w = 1.0f;
            b.x = D_005EBEB0.pt[i + 1].x;
            b.y = 0.0f;
            b.z = D_005EBEB0.pt[i + 1].z;
            b.w = 1.0f;
            vu0SubVector(&dir, &b, &a);
            vu0Normalize(&dir, &dir);
            da = vu0InnerProduct(&a, &dir);
            db = vu0InnerProduct(&b, &dir);
            dp = vu0InnerProduct(o->pos, &dir);
            if (da <= dp && dp <= db) {
                vu0ScaleVector(&h, &dir, dp - da);
                vu0AddVector(&h, &a, &h);
                vu0SubVector(&dir, &h, o->pos);
                dist = vu0DistanceXZ(&dir, SPR_C0);
                vu0Normalize(&dir, &dir);
                if (0.0f < dist && dist < 3000.0f) {
                    acc.x += 0.75f * dir.x;
                    acc.z += 0.75f * dir.z;
                }
            }
        }
    }
    vu0Normalize(out, n);
    out->w = 0.0f;
    if (!(vu0Distance(&o->pos[2], SPR_C0) <= 150.0f)) {
        out->x += acc.x + func_00300360(-0.15f, 0.15f);
        out->z += acc.z + func_00300360(-0.15f, 0.15f);
        out->y += func_00300360(-0.15f, 0.15f);
    }
    vu0ScaleVectorXYZ(out, out, -r);
    vu0AddVector(&t, o->pos, out);
    return vu0InnerProduct(n, &t) - n->w;
}

/* init of the work records (ObjAction.c func_002BB640) */
//@ func_00305F50 0x305F50
void func_00305F50(void)
{
    T305Work *w;
    int i;

    func_00118BC0(D_005E8BB0, sizeof(D_005E8BB0));
    w = D_005E8BB0;
    D_0039C7B4 = w;
    for (i = 0; i < 3; i++) {
        w[i].next = &w[i + 1];
    }
    w[3].next = NULL;
}

static void func_00306070(Obj70 *o, f32 f);

/* the object's draw (.data table D_0036DFA0) */
//@ func_00305FA0 0x305FA0
void func_00305FA0(Obj70 *o, f32 f)
{
    ActSlot *s;
    T305Work *w;

    if (!(D_004E2F70[0] & 0x100000)) {
        s = func_002BA840(o);
        if (s != NULL) {
            w = &D_005E8BB0[s->fA];
            switch (w->st) {
            case 1:
                func_002050E0(o, f);
            case 2:
                func_002084D0(o, f);
                break;
            case 3:
                func_00306070(o, f);
                break;
            }
        }
    }
}

/* draw the parts */
//@ func_00306070 0x306070
static void func_00306070(Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);
    T305Work *w = &D_005E8BB0[s->fA];
    T302Hdr *h = func_002081F0(func_002081D0(o->f54));
    u32 i;
    u32 n = h->f4;
    u16 *e;
    f32 k = 1.0f - s->f4;

    for (i = 0, e = h->e; i < n; i++) {
        func_002065B0(o, *e, &w->part[i], f * k);
        e = func_002082B0(e);
    }
}

/* the type's f00: take the stage table rows of this stage */
//@ func_00306150 0x306150
void func_00306150(u8 *data, u32 size)
{
    u32 n;
    T305Area *a = (T305Area *)data;
    T305Area *p = D_005EBD30;

    D_005EBEB0.n = 0;
    D_0039C7B8 = 0;
    for (n = size / sizeof(T305Area); n != 0; n--, a++) {
        if (a->stage == t302_stage()) {
            if (a->kind == 0) {
                if (D_0039C7B8 >= 4) {
                    return;
                }
                func_00118E30(p, a, sizeof(T305Area));
                p++;
                D_0039C7B8++;
            } else {
                func_00118E30(&D_005EBEB0, a, sizeof(T305Area));
            }
        }
    }
}

/* the type's f08 */
//@ func_00306270 0x306270
int func_00306270(int i, u8 *p, int st)
{
    return D_0039C7B8 != 0;
}

/* the type's f0C */
//@ func_00306280 0x306280
int func_00306280(int i, u8 *p, int st)
{
    switch ((u8)st) {
    case 0:
    case 2:
        func_002BA7F0(i);
        D_0039C7B0 = 0;
        D_0039C7AC = NULL;
        return 1;
    case 1:
    case 3:
        return func_002BAAA0(i, st) != 0;
    }
    return 0;
}

/* choose the slot's area (by chance and size) and wait, and put the slot into the spawn list */
//@ func_003062F0 0x3062F0
static void func_003062F0(ActSlot *s)
{
    QVec d;
    T305Work *w = &D_005E8BB0[s->fA];
    T302ORec *h = func_002081F0(s->obj->f54);
    T305Box *b = &h->box;
    T305Area *r;
    T305Node **pp;
    f32 m;
    f32 rem;
    f32 x;
    u32 k;
    u8 i;

    vu0SubVector(&d, &b->b, &b->a);
    m = t302_max(t302_max(d.x, d.y), d.z);
    i = 0;
    r = D_005EBD30;
    rem = 1.0f;
    for (; i + 1 < D_0039C7B8; i++, r++) {
        if (m < r->size) {
            continue;
        }
        x = r->w;
        if (fabsf_ee(x - rem) < 0.0001f) {
            break;
        }
        if (t302_rand() % 100 < (u32)(100.0f * x / rem)) {
            break;
        }
        rem -= r->w;
    }
    w->area = i;
    w->t = func_00300360(r->t0, r->t1);
    w->st = 0;
    k = D_0039C7B0 + 1;
    k = k ? t302_rand() % k : 0;
    pp = &D_0039C7AC;
    for (; k != 0; k--) {
        pp = &(*pp)->next;
    }
    w->node.s = s;
    w->node.next = *pp;
    *pp = &w->node;
    D_0039C7B0++;
}

/* is a player inside the slot's area grown by 5000 */
//@ func_00306540 0x306540
static int func_00306540(ActSlot *s)
{
    f32 lo[2];
    f32 hi[2];
    T305Work *w = &D_005E8BB0[s->fA];
    T305Area *r = &D_005EBD30[w->area];

    lo[0] = r->x0 - 5000.0f;
    lo[1] = r->z0 - 5000.0f;
    hi[0] = 5000.0f + r->x1;
    hi[1] = 5000.0f + r->z1;
    return func_00302500(lo, hi);
}

/* spawn the flying object of the slot's area; 0 = not now (a player is near) */
//@ func_003065E0 0x3065E0
static int func_003065E0(ActSlot *s)
{
    QVec d;
    QVec p;
    QVec q;
    ActSlot *t = func_002BA7D0(func_002081B0(s->obj->f54, 10));
    T305Work *w;
    T305Area *r;
    T302ORec *h;
    T305Box *bx;
    T305Eff *e;
    T302Fx *fx;
    T304Idx i;
    f32 m;

    if (!func_00306540(s)) {
        return 0;
    }
    w = &D_005E8BB0[s->fA];
    r = &D_005EBD30[w->area];
    t->f4 = -func_00300360(r->a0, r->a1);
    p.x = r->x;
    p.z = r->z;
    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (vu0DistanceXZ(&D_00484350[i].f40, &p) < 5000.0f) {
                return 0;
            }
        }
    }
    h = func_002081F0(s->obj->f54);
    bx = &h->box;
    vu0SubVector(&d, &bx->b, &bx->a);
    m = t302_max(t302_max(d.x, d.y), d.z);
    fx = t305_fx((T302Fx *)((u8 *)D_0039C4F0 + 0x10), r->fx);
    e = (T305Eff *)func_001776A0();
    if (e != NULL) {
        f32 y;
        w->pos.x = r->x;
        w->pos.y = func_00193780(0);
        w->pos.z = r->z;
        w->pos.w = 1.0f;
        y = func_00300360(r->y0, r->y1);
        w->pos.y = y + func_001FA700(&w->pos) - 0.5f * m;
        vu0CopyVector(&w->v, &r->v);
        vu0CopyVector(&w->rot, (void *)0x70000030);
        vu0CopyVector(&w->spin, SPR_C0);
        func_00301A30((PQ301 *)&w->pos, (Mat *)s->obj);
        vu0CopyVector(&q, &w->pos);
        q.y += 0.5f * m;
        func_001B3410((Eff *)e, fx, &q, &w->v, NULL);
        func_001B3A30((Eff *)e);
        func_001B4B40((Eff *)e);
        vu0CopyVector(&e->f20, SPR_C0);
        e->f78 = 0.8f * (0.5f * m);
        e->f80 = m;
        s->obj->f69 &= ~7;
        e->f84 = 0;
        e->b8C_1 = 1;
        e->b8C_2 = 1;
        w->e = (Eff *)e;
        w->h = 0x107;
        w->st = 1;
    }
    return 1;
}

//@ func_00306990 0x306990
static void func_00306990(ActSlot *s)
{
    if (func_003069D0(s)) {
        func_00306D20(s);
    }
}

/* one physics step of the flying object; 0 = it broke */
//@ func_003069D0 0x3069D0
static int func_003069D0(ActSlot *s)
{
    T305Phys c;
    QVec d;
    QVec v;
    QVec nrm;
    f32 dt = func_002BB490();
    T305Work *w = &D_005E8BB0[s->fA];
    Eff *e = w->e;
    T305Area *r = &D_005EBD30[w->area];
    Obj70 *o = s->obj;
    QVec *pos = OBJ_POS(o);
    T302ORec *h = func_002081F0(o->f54);
    T305Box *bx = &h->box;
    f32 m;
    int hit;

    vu0SubVector(&d, &bx->b, &bx->a);
    m = t302_max(t302_max(d.x, d.y), d.z);
    c.pos = &w->pos;
    c.box = bx;
    c.f118 = &r->f40;
    c.fn = D_003981A0;
    c.f120 = 3600.0f;
    c.f124 = 0;
    c.f12C = 0;
    func_003013E0(&c, dt);
    vu0Normalize(&nrm, &w->v);
    hit = func_00301530(&c, &v, dt);
    func_00301510(&c, dt);
    vu0CopyVector(&e->f30, &w->pos);
    e->f30.y += 0.5f * m;
    func_00301A30((PQ301 *)&w->pos, (Mat *)o);
    if (pos->x < r->x0 || r->x1 < pos->x || pos->z < r->z0 || r->z1 < pos->z) {
        w->st = 2;
    }
    if (hit && w->h == 0x107) {
        w->h = func_002EACD0(r->snd + 0x700, 1, &w->pos);
        func_002E9E20(w->h, 1.0f, 300.0f, 7000.0f, 7500.0f, 1.0f);
    }
    if (hit) {
        if (w->st == 2) {
            func_00306F50(s, SPR_C0, SPR_C0);
            return 0;
        }
        if (vu0InnerProduct(&v, (void *)0x70000010) <= -0.8f) {
            return 1;
        }
        if (vu0InnerProduct(&v, &nrm) < -0.5f) {
            func_00306F50(s, SPR_C0, SPR_C0);
            return 0;
        }
        return 1;
    }
    return 1;
}

/* break the object when it hits a player's hit record */
//@ func_00306D20 0x306D20
static void func_00306D20(ActSlot *s)
{
    QVec hb;
    QVec ha;
    QVec p;
    QVec q;
    QVec d;
    T304Idx i;
    Eff *e;
    T305Hit *hp;
    int found;
    int j;

    if (D_0036E760[func_002081B0(s->obj->f54, 11)] & 1) {
        found = 0;
        hp = NULL;
        e = ((T305Work *)D_005E8BB0)[s->fA].e;
        for (i = 0; i < 2 && !found; i++) {
            if (((T304Cam *)D_004C4130)[i].b0) {
                T305Chara *c = (T305Chara *)&D_00484350[i];
                for (j = 0; j < 2; j++) {
                    hp = &c->hit[j];
                    if (hp->b1 && func_001B4BD0(e, hp, &ha, &hb)) {
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (found) {
            T305Seg *g = hp->seg;
            vu0InterVector(&p, &g->f20, &g->f30, 0.5f);
            vu0InterVector(&q, &g->f40, &g->f50, 0.5f);
            vu0SubVector(&d, &p, &q);
            vu0ScaleVector(&d, &d, 100000.0f);
            func_00306F50(s, &p, &d);
        }
    }
}

/* break the object into its parts: each part gets the object's matrix, a velocity and a spin
   from the force f at the point at */
//@ func_00306F50 0x306F50
static void func_00306F50(ActSlot *s, QVec *at, QVec *f)
{
    QVec tmp;
    QVec d;
    QVec u;
    T305Work *w = &D_005E8BB0[s->fA];
    Eff *e = w->e;
    u16 id;

    if (w->h != 0x107) {
        func_002E9ED0(w->h);
        w->h = 0x107;
    }
    id = func_002081D0(s->obj->f54);
    if (id == 0xFFFF) {
        func_003062F0(s);
    } else {
        T302Hdr *h;
        u32 n;
        QVec *op;
        T304Idx i;
        T305Ent *en;
        Obj70 *o;
        f32 k2;
        f32 k1;

        func_0024F8B0(id, &w->pos);
        func_0024F9B0(id, &w->pos);
        h = func_002081F0(id);
        n = h->f4;
        k1 = 1e-8f;
        k2 = 3.2e-9f;
        en = (T305Ent *)h->e;
        o = s->obj;
        op = OBJ_POS(o);
        s->f4 = 0.0f;
        for (i = 0; i < n; i++) {
            T305Part *p = &w->part[i];
            vu0Micro70(p, (void *)0x70000000, en->f4);
            vu0TransMatrix(p, p, &en->f10);
            vu0MulMatrix(p, p, o);
            vu0ApplyMatrix(&tmp, o, &en->f10);
            vu0SubVector(&d, &tmp, op);
            func_00300B40((Mat *)&w->pos, &en->f10, &p->v);
            vu0ScaleVector(&u, f, k1);
            vu0AddVector(&p->v, &p->v, &u);
            vu0SubVector(&tmp, at, &tmp);
            vu0OuterProduct(&p->spin, &tmp, f);
            vu0ScaleVector(&p->spin, &p->spin, k2);
            en = (T305Ent *)func_002082B0((u16 *)en);
        }
        w->st = 3;
    }
    func_001B4A30(e);
    w->e = NULL;
}

/* move the parts (ground bounce, spin, gravity) */
//@ func_00307250 0x307250
static void func_00307250(ActSlot *s)
{
    T305Gnd g;
    QVec t;
    QVec old;
    QVec r;
    QVec tmp;
    T305Work *w = &D_005E8BB0[s->fA];
    T302Hdr *h;
    u32 i;
    u16 *e;
    f32 dt;
    u32 n;

    if (!(s->f4 < 1.0f)) {
        func_003062F0(s);
    } else {
        h = func_002081F0(func_002081D0(s->obj->f54));
        dt = func_002BB490();
        for (i = 0, n = h->f4, e = h->e; i < n; i++) {
            T305Part *p = &w->part[i];
            g.pos = &p->m[3];
            func_001FA780(&g);
            if (g.hit.x < p->m[3].y) {
                f32 dn;
                p->m[3].y = g.hit.x;
                dn = vu0InnerProduct(&p->v, &g.nrm);
                if (dn < 0.0f) {
                    vu0ScaleVector(&tmp, &g.nrm, 1.5f * -dn);
                    vu0AddVector(&p->v, &p->v, &tmp);
                }
            }
            vu0CopyVector(&old, &p->m[3]);
            vu0CopyVector(&p->m[3], (void *)0x70000030);
            vu0ScaleVector(&r, &p->spin, dt);
            func_00301FC0(p, p, &r);
            vu0ScaleVector(&t, &p->v, dt);
            vu0AddVector(&old, &old, &t);
            vu0TransMatrix(p, p, &old);
            p->v.y += 3600.0f * dt;
            e = func_002082B0(e);
        }
    }
}

/* the type's f18: the spawner slot (no object) starts the waiting slots in turn, an object's
   slot runs its work record; 1 = done */
//@ func_003074B0 0x3074B0
int func_003074B0(ActSlot *s)
{
    Obj70 *o = s->obj;
    T305Work *w;

    if (o == NULL) {
        if (s->f8 == 15) {
            if (D_0039C7B0 != 0) {
                ActSlot *t = D_0039C7AC->s;
                T305Work *tw = &D_005E8BB0[t->fA];
                if (!(s->f4 < tw->t)) {
                    s->f4 -= tw->t;
                    D_0039C7AC = D_0039C7AC->next;
                    D_0039C7B0--;
                    if (!func_003065E0(t)) {
                        func_003062F0(t);
                    }
                }
            }
            return 0;
        }
        return 1;
    }
    w = &D_005E8BB0[s->fA];
    if (o->f6B == 0x8F) {
        w->next = D_0039C7B4;
        D_0039C7B4 = w;
        return 1;
    }
    if (func_002BA7D0(func_002081B0(o->f54, 10)) == NULL) {
        w->next = D_0039C7B4;
        D_0039C7B4 = w;
        return 1;
    }
    switch (w->st) {
    case 0:
        break;
    case 1:
    case 2:
        func_00306990(s);
        break;
    case 3:
        func_00307250(s);
        break;
    }
    return 0;
}

/* the type's f1C */
//@ func_00307650 0x307650
int func_00307650(Obj70 *o, int st)
{
    ActSlot *s;
    T305Work *w;

    switch ((u8)st) {
    case 0:
    case 2:
        if (o->f6B == 0x8F) {
            o->f69 |= 7;
        } else {
            s = func_002BA840(o);
            o->f69 &= ~7;
            func_001FCE50(0);
            if (s != NULL) {
                w = &D_005E8BB0[s->fA];
                if (w->e != NULL) {
                    func_001B4A30(w->e);
                    w->e = NULL;
                }
                w->st = 0;
            }
        }
        return 1;
    case 3:
    case 1:
        if (o->f6B == 0x8F && func_002BA840(o) == NULL && D_0039C7B4 != NULL) {
            o->f69 |= 7;
            func_001FCD00();
            s = func_002BAB70(15, o, st);
            if (s == NULL) {
                return 0;
            }
            w = D_0039C7B4;
            D_0039C7B4 = w->next;
            s->fA = w - D_005E8BB0;
            func_003062F0(s);
            return 1;
        }
        return 0;
    }
    return 0;
}

/* ---- 0x3077F0-0x309350: action types 16-21 (batch 110 in staging, merged by batch 111) ---- */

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
    o->f67 = 0;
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
        f = D_0039C288[o->f67] != NULL;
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
                o->f67 = 1;
                return 1;
            }
        } else if (f) {
            if (s == NULL) {
                return 0;
            }
            s->fB--;
            o->f67 = 0;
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
        func_003006E0(&c, &c.m40, c.pos + 1);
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
static void func_00309110(u8 *row, ActSlot *s)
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

/* ---- 0x309350-0x30B0B0: action types 6 / 7, 9, 10, 22, 26-29 (batch 114 in staging, merged by
   batch 115) ---- */

/* Stage-object action types of ObjAction.c's type table D_0038DDC0 (rows of 0x30: f00 init
   (data, size), f08 / f0C (i, p, st), f14 iterator (p, fn, arg), f18 step (slot), f1C (object,
   st), f20 / f24 save / restore):
   - types 6 / 7 (rows 0x38DEE0 / 0x38DF10): cell kind switches (D_0039C798[2], one kind per
     mode; StgAmbient's slots through the .data lists D_0036DF80): f1C func_00309B30, f00
     func_00309BF0, f14 func_00309C20, f0C func_00309F50, f20 func_0030A130, f24 func_0030A1D0;
   - type 9 (row 0x38DF70): f1C func_00309830 (half the time func_00309990);
   - type 10 (row 0x38DFA0): f00 func_00309960 (D_005E8150, read by ObjAction through
     func_00309B10), f18 func_00309AD0, f1C func_00309990 (also type 28's); func_003098F0 is
     entry 3 of the .data draw table D_0036DFA0;
   - type 22 (row 0x38E1E0): objects thrown along a parabola at a stage time (D_005E8200 rows,
     D_005E8180 states, count D_0039C79C): f00 func_00309350, f08 func_003094B0, f18
     func_00309590;
   - type 26 (row 0x38E2A0): one counter slot (D_0039C790, free list D_0039C788): func_0030A330
     (ObjAction's reset), f08 func_0030A4C0, f0C func_0030A560, f14 func_0030A3F0, f1C
     func_0030A600, f20 func_0030A7F0, f24 func_0030A820;
   - type 27 (row 0x38E2D0): slot id lists D_005E8110: f00 func_0030A890, f08 func_0030A8D0;
   - type 28 (row 0x38E300): object bit rows D_005E8010 (rows 0 / 1 for ObjAction through
     func_0030AAB0 / func_0030AAC0): f00 func_0030A950, f14 func_0030A990, f1C func_00309990;
   - type 29 (row 0x38E330): effects spawned at an object (16 records D_005E7BD0, active list
     D_0039C770, free list D_0039C774, parameters D_005E7FD0): func_0030AB40 (ObjAction's
     reset), func_0030AB90 (ObjAction), f00 func_0030ABD0, f0C func_0030AC00, f18
     func_0030AC80, f1C func_0030AFA0 (type 21's spawner group D_0036DEB0; f08 is type 21's
     func_00309060). */

/* the object's cell kind (func_002081B0 key 7): 0 = none (0x28), else k - 1 */
static inline int t309_cell(Obj70 *o)
{
    u8 k = func_002081B0(o->f54, 7);

    if (k == 0) {
        return 0x28;
    }
    return k - 1;
}

/* StgAmbient's slot k is on (slots 0..9) */
static inline u8 t309_amb(int k)
{
    u8 v = 0;

    if (k < 10) {
        v = D_0058E1A0[k];
    }
    return v;
}

/* ==== action type 22: thrown objects (D_005E8200 / D_005E8180) ==== */

/* the type's f00: the rows of this stage */
//@ func_00309350 0x309350
void func_00309350(T309Row *data, u32 size)
{
    T309Row *d = D_005E8200;
    u32 n = size / 64;

    D_0039C79C = 0;
    while (n--) {
        if (data->stage == t302_stage()) {
            func_00118E30(d, data, 0x40);
            d++;
            D_0039C79C++;
        }
        data++;
    }
}

/* end the effects of the rows flying at the slot's time */
//@ func_00309420 0x309420
static void func_00309420(ActSlot *s)
{
    u32 n = D_0039C79C;
    u32 i;

    for (i = 0; i < n; i++) {
        T309Row *r = &D_005E8200[i];
        T309Obj *b = &D_005E8180[i];
        f32 t = r->t;
        f32 e = t + r->len;
        if (t < s->f4 && s->f4 <= e) {
            if (b->fx0 != NULL) {
                b->fx0->f38 |= 8;
            }
            if (b->fx1 != NULL) {
                b->fx1->f38 |= 8;
            }
        }
    }
}

/* the type's f08 */
//@ func_003094B0 0x3094B0
int func_003094B0(int i, u8 *p, int st)
{
    ActSlot *s = func_002BA7D0(i);

    if (act_on(st)) {
        if (s == NULL) {
            if (D_0039C79C != 0) {
                return func_002BAAA0(i, st) != 0;
            }
            return 0;
        }
        func_00309420(s);
        s->f4 = 0.0f;
        return 1;
    }
    if (s != NULL) {
        func_00309420(s);
        func_002BA7F0(i);
    }
    return 1;
}

/* the type's f18: start, move and land the rows' objects */
//@ func_00309590 0x309590
int func_00309590(ActSlot *s)
{
    int ret = 1;
    f32 dt = func_002BB490();
    f32 t = s->f4;
    u32 n = D_0039C79C;
    f32 t0 = t - dt;
    u32 i;

    if (D_004E2F70[0] & 0x100000) {
        SPR(int, 0xD60) = 11;
    } else {
        return ret;
    }
    for (i = 0; i < n; i++) {
        T309Row *r = &D_005E8200[i];
        T309Obj *b = &D_005E8180[i];
        f32 a = r->t;
        f32 e = a + r->len;
        QVec w;
        QVec v;

        if (t0 <= a && a < t) {
            f32 len = r->len;
            vu0ScaleVectorXYZ(&w, &r->dir, r->k * len);
            vu0SubVector(&b->pos, &r->pos, &w);
            b->pos.y -= r->a * (0.5f * len * len);
            b->v = r->k * dt;
            b->vy = 0.0f;
            b->fx0 = (T309Fx *)func_001CECA0(r->fx0 + 0xE2, &b->pos, &r->dir, 1);
            b->fx1 = (T309Fx *)func_001CECA0(r->fx1 + 0xE2, &b->pos, &r->dir, 0x2001);
        }
        if (t0 <= e && e < t) {
            if (b->fx0 != NULL) {
                b->fx0->f38 |= 8;
            }
            if (b->fx1 != NULL) {
                b->fx1->f38 |= 8;
            }
            func_001CE7B0(r->fx2 + 0xE2, &r->pos, NULL, 0);
        }
        if (t <= e) {
            ret = 0;
            if (!(t0 <= a)) {
                vu0ScaleVectorXYZ(&v, &r->dir, b->v);
                b->vy += r->a * dt;
                v.y += b->vy * dt;
                vu0AddVector(&b->pos, &b->pos, &v);
            }
        }
    }
    return ret;
}

/* ==== action type 9 ==== */

/* the type's f1C: half the time func_00309990 in state 0 / 2 */
//@ func_00309830 0x309830
int func_00309830(Obj70 *o, int st)
{
    if (act_on(st)) {
        if (t302_rand() % 100 < 50) {
            func_00309990(o, st);
        }
        return 1;
    }
    func_00309990(o, st);
    return 0;
}

/* ==== action type 10 ==== */

/* entry 3 of the .data draw table D_0036DFA0: fade with the slot's timer */
//@ func_003098F0 0x3098F0
void func_003098F0(Obj70 *o, f32 f)
{
    ActSlot *s = func_002BA840(o);

    if (s == NULL) {
        o->f68 = 0;
    } else if (s->f4 < 1.0f) {
        f *= s->f4;
    }
    func_002084D0(o, f);
}

/* the type's f00 */
//@ func_00309960 0x309960
void func_00309960(u8 *data, u32 size)
{
    func_00118E30(D_005E8150, data, 0x30);
}

/* the type's f1C (types 10 and 28) */
//@ func_00309990 0x309990
int func_00309990(Obj70 *o, int st)
{
    if (D_0036DFA0[o->f68] == func_003098F0) {
        func_002BA880(o);
    }
    switch ((u8)st) {
    case 0:
        if (D_0036E760[func_002081B0(o->f54, 11)] & 0x200) {
            func_002504A0(o);
        } else {
            func_002504C0(o);
        }
    case 2:
        o->f69 |= 1;
        func_002BA910(o, 0);
        return 1;
    case 1:
        if (func_002BAB70(10, o, st) != NULL) {
            o->f68 = 3;
        }
    case 3:
        o->f69 &= ~1;
        func_002BA910(o, 1);
        func_0024EC30(o);
        return 1;
    }
    return 0;
}

/* the type's f18 */
//@ func_00309AD0 0x309AD0
int func_00309AD0(ActSlot *s)
{
    if (!(s->f4 < 1.0f)) {
        s->obj->f68 = 0;
        return 1;
    }
    return 0;
}

/* ObjAction 0x2BA400 */
//@ func_00309B10 0x309B10
u8 func_00309B10(int i)
{
    return D_005E8150[i];
}

/* ==== action types 6 / 7: cell kind switches ==== */

/* the f1C of types 6 / 7 (and of tu_00300360 0x304BE0 / 0x3090B0): the object's ids */
//@ func_00309B30 0x309B30
int func_00309B30(Obj70 *o, int st)
{
    T302Hdr *h = func_002081F0(o->f54);
    u32 k = o->f5A;
    u32 i;

    if (k < 0xFF) {
        for (i = 0; i < h->f2; i++) {
            u32 j = k + i;
            if ((u8)st == 3) {
                func_002F5340(j);
            }
            func_002F5020(j, st);
        }
        return 1;
    }
    return 0;
}

/* type 7's f00 */
//@ func_00309BF0 0x309BF0
void func_00309BF0(u8 *data, u32 size)
{
    func_00118E30(D_0039C798, data, 2);
}

typedef enum { T309_P1, T309_P2 } T309Side;
/* what t309_cell gives: the kind number, 0x28 = no kind */
typedef enum { T309_NOKIND = 0x28 } T309Kind;

/* type 7's f14 iterator, calls fn(i, arg) for each object of this mode's cell kind that has a
   cell of id p[0] in its box */
//@ func_00309C20 0x309c20
int func_00309C20(u8 *p, int (*fn)(u32, void *), void *arg)
{
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();
    T309Side k = (D_004E2F70[0] & 0x100000) ? T309_P2 : T309_P1;

    for (; i < n; i++, o++) {
        T309Kind c = t309_cell(o);

        if (D_0039C798[k] == c) {
            u8 *b = &o->f6C;
            int found = 0;
            int x;
            int z;

            for (z = b[1]; z <= b[3] && !found; z++) {
                for (x = b[0]; x <= b[2] && !found; x++) {
                    if (p[0] == func_00194CC0(o->f60, x, z)) {
                        found = 1;
                    }
                }
            }
            if (found) {
                fn(i, arg);
            }
        }
    }
    return 1;
}

/* switch the objects of kind D_0039C798[a] / [b] on a cell of id id */
//@ func_00309DB0 0x309DB0
static void func_00309DB0(int id, int a, int b)
{
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();

    for (; i < n; i++, o++) {
        int c = t309_cell(o);
        int found = 0;
        int same = D_0039C798[b] == c;
        int x;
        int z;

        if (D_0039C798[a] == c || same) {
            u8 *bx = &o->f6C;

            for (z = bx[1]; z <= bx[3] && !found; z++) {
                for (x = bx[0]; x <= bx[2] && !found; x++) {
                    if (id == func_00194CC0(o->f60, x, z)) {
                        found = 1;
                    }
                }
            }
        }
        if (found) {
            func_00309B30(o, (u8)(same ? 2 : 3));
        }
    }
}

/* type 7's f0C: StgAmbient's slots of the entry on / off */
//@ func_00309F50 0x309F50
int func_00309F50(int i, u8 *p, u8 st)
{
    int *r = D_0036DF80[p[0]];
    int *q;

    if (r == NULL) {
        return 0;
    }
    for (q = r; *q < 0x1E; q++) {
        switch (st) {
        case 0:
            if (!t309_amb(*q)) {
                func_00220B60(*q);
            }
            break;
        case 2:
            if (!t309_amb(*q)) {
                func_00220C90(*q);
            }
            break;
        case 1:
        case 3:
            if (t309_amb(*q)) {
                func_00220D10(*q);
            }
            break;
        }
    }
    return 1;
}

/* the state of entry k's slots: 2 all on, 3 not */
//@ func_0030A0A0 0x30A0A0
static u8 func_0030A0A0(int k)
{
    int *p = D_0036DF80[k];
    int *q;
    if (p == NULL) return 3;
    for (q = p; *q < 0x1E; q++) { if (!t309_amb(q[0])) return 3; }
    return 2;
}

/* type 7's f20 */
//@ func_0030A130 0x30A130
u8 func_0030A130(int i, u8 *p)
{
    u8 k = p[0];
    u8 st = func_0030A0A0(k);

    if (act_on(st) && (D_004E2F70[0] & 0x100000)) {
        func_00309DB0(k, 0, 1);
    }
    return st;
}

/* type 7's f24 */
//@ func_0030A1D0 0x30A1D0
void func_0030A1D0(int i, u8 *p, int v)
{
    u8 k = p[0];
    u8 cur = func_0030A0A0(k);

    if (act_on(v)) {
        if (!act_on(cur)) {
            func_002BB340(i, v);
        }
        if (D_004E2F70[0] & 0x100000) {
            func_00309DB0(k, 1, 0);
        }
    } else if (act_on(cur)) {
        func_002BB340(i, v);
    }
}

/* ==== action type 26: a counter slot (D_0039C790) ==== */

/* ObjAction's reset */
//@ func_0030A330 0x30A330
void func_0030A330(void)
{
    func_00118BC0(D_0039C790, sizeof(D_0039C790));
    D_0039C788 = D_0039C790;
    D_0039C788->next = NULL;
}

//@ func_0030A360 0x30A360
static T30ASlot *func_0030A360(int id)
{
    T30ASlot *e = D_0039C788;

    if (e == NULL) {
        return NULL;
    }
    D_0039C788 = e->next;
    e->id = id;
    e->n = 0;
    return e;
}

//@ func_0030A390 0x30A390
static T30ASlot *func_0030A390(int id)
{
    T30ASlot *e = D_0039C790;
    int n = 1;

    while (n--) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

//@ func_0030A3D0 0x30A3D0
static void func_0030A3D0(T30ASlot *e)
{
    if (e != NULL) {
        e->id = 0;
        e->next = D_0039C788;
        D_0039C788 = e;
    }
}

/* the type's f14: how many objects with byte p[0] (key 10) fn accepts */
//@ func_0030A3F0 0x30A3F0
int func_0030A3F0(u8 *p, int (*fn)(u32, void *), void *arg)
{
    int cnt = 0;
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();

    for (; i < n; i++, o++) {
        u8 c = func_002081B0(o->f54, 10);

        if (c == p[0]) {
            if (fn(i, arg)) {
                cnt++;
            }
        }
    }
    return cnt;
}

/* the type's f08 */
//@ func_0030A4C0 0x30A4C0
int func_0030A4C0(int i, u8 *p, u8 st)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (act_on(st)) {
        if (e == NULL) {
            e = func_0030A360(p[0]);
        }
    } else if (e != NULL) {
        e->m = 0;
    }
    return e != NULL;
}

/* the type's f0C */
//@ func_0030A560 0x30A560
int func_0030A560(int i, u8 *p, u8 st)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (e->n == 0) {
        func_0030A3D0(e);
        e = NULL;
    }
    if (act_on(st)) {
        return e != NULL;
    }
    return e == NULL;
}

/* a random number below n */
static inline u32 t30a_rnd(int n)
{
    if (n != 0) {
        return t302_rand() % n;
    }
    return 0;
}

/* the type's f1C */
//@ func_0030A600 0x30A600
int func_0030A600(Obj70 *o, int st)
{
    T30ASlot *e = func_0030A390(func_002081B0(o->f54, 10));
    int d;

    if (act_on(st)) {
        if (o->f69 & 1) {
            return 0;
        }
    } else if (!(o->f69 & 1)) {
        return 0;
    }
    switch ((u8)st) {
    case 0:
    case 2:
        if (func_00309990(o, 2)) {
            e->n++;
            return 1;
        }
        return 0;
    case 1:
        d = e->n - e->m;
        if (d < 0) {
            return 0;
        }
        if (d == 0) {
            return 0;
        }
        if (t30a_rnd(d) != 0) {
            e->m++;
            return 0;
        }
    case 3:
        if (func_00309990(o, 3)) {
            e->n--;
            e->m = e->n;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* the type's f20 */
//@ func_0030A7F0 0x30A7F0
u8 func_0030A7F0(int i, u8 *p)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (e == NULL) {
        return 0;
    }
    return e->n;
}

/* the type's f24 */
//@ func_0030A820 0x30A820
void func_0030A820(int i, u8 *p, u8 v)
{
    T30ASlot *e = func_0030A390(p[0]);

    if (v == 0) {
        if (e != NULL) {
            func_0030A3D0(e);
        }
    } else {
        if (e == NULL) {
            e = func_0030A360(p[0]);
        }
        if (e != NULL) {
            e->n = v;
        }
    }
}

/* ==== action type 27: slot id lists (D_005E8110) ==== */

/* the type's f00 */
//@ func_0030A890 0x30A890
void func_0030A890(u8 *data, u32 size)
{
    func_00118E30(D_005E8110, data, MIN(size, 0x40));
}

/* the type's f08: pass st to the entry's slots */
//@ func_0030A8D0 0x30A8D0
int func_0030A8D0(int i, u8 *p, int st)
{
    u8 *ids = D_005E8110[p[0]];
    u32 k;

    for (k = 0; k < 8; k++) {
        if (ids[k] == 0xFF) {
            break;
        }
        func_002BB340(ids[k], st);
    }
    return 1;
}

/* ==== action type 28: object bit rows (D_005E8010) ==== */

/* the type's f00 */
//@ func_0030A950 0x30A950
void func_0030A950(u8 *data, u32 size)
{
    D_0039C784 = size / 32;
    func_00118E30(D_005E8010, data, size);
}

/* bit k of a row (bit 0 = none) */
static inline int t30b_bit(u8 *bits, int k)
{
    if (k == 0) {
        return 0;
    } else {
        u8 *const q = &bits[(u32)k >> 3];
        u8 m = *q;

        return ((1 << (k % 8)) & m) != 0;
    }
}

/* counts the objects fn(i, arg) accepts among those whose kind (func_002081B0) has its bit set
   in row p[0] + 2 of D_005E8010 */
//@ func_0030A990 0x30a990
int func_0030A990(u8 *p, int (*fn)(u32, void *), void *arg)
{
    int cnt = 0;
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();
    u8 *bits = D_005E8010[p[0] + 2];

    for (; i < n; i++, o++) {
        if (t30b_bit(bits, func_002081B0(o->f54, 10))) {
            if (fn(i, arg)) {
                cnt++;
            }
        }
    }
    return cnt;
}

/* ObjAction 0x2BB7F0 */
//@ func_0030AAB0 0x30AAB0
u8 *func_0030AAB0(void)
{
    return D_005E8010[0];
}

/* ObjAction 0x2BB7F0 */
//@ func_0030AAC0 0x30AAC0
u8 *func_0030AAC0(void)
{
    return D_005E8010[1];
}

/* ==== action type 29: effects spawned at an object (D_005E7BD0) ==== */

//@ func_0030AAD0 0x30AAD0
static T30BRec *func_0030AAD0(void)
{
    T30BRec *r = D_0039C774;

    if (r != NULL) {
        D_0039C774 = r->next;
        r->next = D_0039C770;
        D_0039C770 = r;
    }
    return r;
}

//@ func_0030AB00 0x30AB00
static void func_0030AB00(T30BRec **pp)
{
    T30BRec *r = *pp;

    if (r != NULL) {
        if (r->fx != NULL) {
            r->fx->f38 |= 8;
        }
        *pp = r->next;
        r->next = D_0039C774;
        D_0039C774 = r;
    }
}

/* ObjAction's reset */
//@ func_0030AB40 0x30AB40
void func_0030AB40(void)
{
    T30BRec *r = D_005E7BD0;
    int n = 16;

    D_0039C780 = NULL;
    D_0039C778 = 0.0f;
    D_0039C774 = r;
    D_0039C770 = NULL;
    while (--n) {
        r->next = r + 1;
        r = r + 1;
    }
    r->next = NULL;
}

/* ObjAction 0x2BB610: end every record */
//@ func_0030AB90 0x30AB90
void func_0030AB90(void)
{
    while (D_0039C770 != NULL) {
        func_0030AB00(&D_0039C770);
    }
}

/* the type's f00 */
//@ func_0030ABD0 0x30ABD0
void func_0030ABD0(u8 *data, u32 size)
{
    func_00118E30(&D_005E7FD0, data, 0x40);
}

/* the type's f0C */
//@ func_0030AC00 0x30AC00
int func_0030AC00(int i, u8 *p, int st)
{
    switch ((u8)st) {
    case 0:
    case 2:
        return func_002BAAA0(i, st) != 0;
    case 3:
        func_0030AB90();
        func_002BA7F0(i);
    case 1:
        return 1;
    }
    return 0;
}

/* the type's f18: move the records, spawn the next one at the object */
//@ func_0030AC80 0x30AC80
int func_0030AC80(ActSlot *s)
{
    f32 dt = func_002BB490();
    T30BRec **pp;
    T30BRec *r;
    QVec d;
    QVec v;

    if (D_004E2F70[0] & 0x100000) {
        SPR(int, 0xD60) = 11;
    } else {
        return 1;
    }
    for (pp = &D_0039C770; (r = *pp) != NULL;) {
        if (r->t <= 0.0f || r->fx == NULL) {
            func_0030AB00(pp);
        } else {
            r->t -= dt;
            vu0AddVector(&r->pos, &r->pos, &r->v);
            pp = &r->next;
        }
    }
    if (D_0039C780 != NULL && !(s->f4 < D_0039C778)) {
        r = func_0030AAD0();
        if (r != NULL) {
            vu0CopyVector(&r->pos, OBJ_POS(D_0039C780));
            vu0SubVector(&d, &D_005E7FD0.hi, &D_005E7FD0.lo);
            d.x = d.x * (f32)t302_rand() / 65535.0f;
            d.y = d.y * (f32)t302_rand() / 65535.0f;
            d.z = d.z * (f32)t302_rand() / 65535.0f;
            vu0AddVector(&v, &d, &D_005E7FD0.lo);
            vu0ScaleVector(&r->v, &v, dt);
            vu0CopyVector(&r->f30, &D_005E7FD0.f30);
            r->fx = (T309Fx *)func_001CEB30(D_005E7FD0.fx + 0x112, &r->pos, &r->f30, 0);
            r->t = D_005E7FD0.t;
            D_0039C778 = func_00300360(D_005E7FD0.w0, D_005E7FD0.w1);
            s->f4 = 0.0f;
        }
    }
    return 0;
}

/* Matched with an optimizer pragma (batch 138 sweep, applied in batch 139; opt_dead_assignments
   off and opt_propagation off match too): without it the `r != NULL` test moves above the
   cell's if / else (97.0%). The pragma may stand for a source spelling nobody has found. */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_0030AFA0 0x30afa0
int func_0030AFA0(Obj70 *o, int st)
{
    T302Rec *r = &D_0036DEB0.rec[D_0036DEB0.f05];
    int c;

    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    c = t309_cell(o);
    if (r != NULL && c == r->d04) {
        if (act_on(st)) {
            D_0039C780 = o;
        } else {
            D_0039C780 = NULL;
        }
        return 1;
    }
    return 0;
}
#pragma pop
