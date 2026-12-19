/* tu_00164810: written from scratch as a staging file (batch 266). The file map's rows
   tu_00164810 (0x164810-0x164C10, 4 functions) and tu_00164C10 (0x164C10-0x1652F0, 4
   functions), between src/tu_00161620.c and src/tu_001652F0.c - one source file, very
   probably the head of tu_001652F0.c (calls both ways with it: func_00164B20 calls its
   func_00165A90, its func_001652F0 calls func_00164B50). Boundary: docs/notes/batch266.md,
   "Unit boundary: tu_00164810".

   Character set-up next to tu_001652F0.c's creation / release: clear a character
   (func_00164810), set its defaults (func_00164850: matrix, scale, the weapon slots, the ten
   0x30 records with their default from D_00376E80), reset + clear (func_00164B20), drop the
   weapons' / records' flags (func_00164B50); pick the kind's model pool (func_00164C10 /
   func_00164C70), set up the four weapons from the kind's model id list (func_00164CD0) and
   the character's models (func_00164F30).

   Data used:
     .rodata 0x376E80-0x376EB0  D_00376E80 (f32[10], the records' default; extern)
     .rodata 0x376EB0-0x376ED0  func_00164CD0's jump table jtbl_00376EB0 (C)
     ModelManager.c's resources D_0051F8A0 (0x150 each; extern) */

#include "common.h"
#include "types.h"
#include "vu0.h"
#include "model.h"
#include "HorseModel.h"     /* func_002F39B0 */
#include "tu_0024A2C0.h"    /* func_0024A440 */

/* ---- types (tu_001652F0.c's, with the members this file reads) ---- */

/* a weapon of a character (Weapon.c Wp, 0x70) */
typedef struct {
    u8 pad00[0x44];
    ModelInst2 *mdl;    /* 0x44 (Weapon.c Wp.mdl.b) */
    u8 pad48[4];
    s8 b4C_0 : 1;       /* 0x4C set up */
    s8 b4C_1 : 1;
    s8 b4C_2 : 1;       /*      the model is a ModelInst2 */
    u8 pad4D[0x70 - 0x4D];
} T165Wpn;

/* the 0x30 records at the end of a character (0x450, 10 of them) */
typedef struct {
    u8 pad00[0x20];
    f32 f20;            /* 0x20 (D_00376E80[i]) */
    s8 b24_0 : 1;       /* 0x24 */
    u8 pad25[0x30 - 0x25];
} T165Rec;

/* a character with the members types.h has in pads (Chara: 0x630) */
typedef union {
    Chara c;
    struct {
        u8 pad000[0x12C];
        u16 f12C;           /* 0x12C a fade's frame */
        u16 f12E;           /* 0x12E the fade's length */
        u8 pad130[4];
        ModelInst *f134;    /* 0x134 */
        u32 f138;           /* 0x138 */
        u8 pad13C[0x187 - 0x13C];
        u8 f187;            /* 0x187 */
        u8 pad188[0x192 - 0x188];
        s16 f192;           /* 0x192 */
        u8 pad194[0x198 - 0x194];
        s8 b198_0 : 1;      /* 0x198 (types.h names b198_0 .. b198_3) */
        s8 b198_1 : 1;
        s8 b198_2 : 1;
        s8 b198_3 : 1;
        s8 b198_4 : 1;
        s8 b198_5 : 1;
        u8 pad199[0x19C - 0x199];
        int f19C;           /* 0x19C the four flag bytes as one word */
        ModelInst *f1A0[5]; /* 0x1A0 */
        u8 pad1B4[0x1BB - 0x1B4];
        u8 f1BB;            /* 0x1BB */
        u8 pad1BC[0x290 - 0x1BC];
        T165Wpn w[4];       /* 0x290 */
        T165Rec r[10];      /* 0x450 */
    } x;
} T165Ch;

/* the second model instance at 0x11C (model.h ModelInst2) with the words this file uses */
typedef struct {
    u8 pad000[0x1F4];
    void *f1F4;         /* 0x1F4 the second model's bones */
    u8 pad1F8[4];
    int f1FC;           /* 0x1FC */
    u8 pad200;
    u8 f201;            /* 0x201 */
    u8 pad202[0x208 - 0x202];
    int f208;           /* 0x208 */
    s8 used : 1;        /* 0x20C (ModelInst2.used) */
    s8 b1 : 1;
    s8 b2 : 1;
    u8 pad20D[3];
    f32 f210;           /* 0x210 */
    f32 f214;           /* 0x214 */
} T164Inst2;
#define T164_INST2(o) ((T164Inst2 *)(o)->c.f11C)

/* a 4 x 4 matrix (MotionManager.c MmMat, tu_001652F0.c T165Mat) */
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) T165Mat;

/* Weapon.c's model id list (WpMdl, 0x20) as func_00164CD0 reads it: per set a (0 / 1) four
   (id, f1) pairs from 0x03, the arm rule at 0x13 + a, the hand rule at 0x15 + a */
typedef struct {
    u8 id;              /* model index, 0xFF = none */
    u8 f1;
} T164Pr;
typedef struct {
    u8 pad00[3];
    T164Pr e[2][4];     /* 0x03 */
    u8 f13[2];          /* 0x13 */
    u8 f15[2];          /* 0x15 */
} T164Wm;

/* ModelManager.c's resources (MdlRes, 0x150): two Models at 0xB0 / 0xE0 (f8 of the second
   = set up) */
typedef struct {
    u8 pad000[0x10];
    u8 f10[0xA0];       /* 0x010 the resource object */
    Model fB0;          /* 0x0B0 */
    Model fE0;          /* 0x0E0 */
    u8 pad110[0x150 - 0x110];
} T164Res;
extern T164Res D_0051F8A0[64];

extern const f32 D_00376E80[10];  /* .rodata the records' default */

/* ---- functions of other units ---- */

void func_00165A90(T165Ch *o);                  /* tu_001652F0.c */
void func_0016D310(T165Wpn *w);                 /* Weapon.c: clear a weapon */
int func_0016D330(T165Wpn *w, int kind, int f49, int big, int two, int skip);   /* Weapon.c */
void func_0016D940(T165Wpn *w);                 /* Weapon.c: release a weapon */
T164Wm *func_0016BFA0(int i);                   /* Weapon.c */
ModelInst2 *func_001C5940(void);                /* ModelManager.c: the model pools */
ModelInst2 *func_001C5990(void);
ModelInst2 *func_001C5BC0(void);
void func_00149AF0(ModelInst2 *m);              /* tu_00147B30 (asm) */
ModelInst *func_002EC200(void);                 /* tu_002EC1C0 (asm) */
Model *func_002EC1C0(int k);

/* ---- prototypes ---- */

void func_00164810(T165Ch *o);
void func_00164B50(T165Ch *o);

/* ---- functions ---- */

/* clear character o */
//@ func_00164810 0x164810
void func_00164810(T165Ch *o) {
    func_00118950(o, 0x630, 0);
    func_00150EF0(&o->c);
}

/* the defaults of character o on side `side` */
//@ func_00164850 0x164850
void func_00164850(T165Ch *o, u8 side) {
    T165Mat m;
    int i;
    T165Rec *r;
    o->c.f40.x = 0.0f;
    o->c.f40.y = 0.0f;
    o->c.f40.z = 0.0f;
    o->c.f40.w = 1.0f;
    o->c.f80.x = 0.0f;
    o->c.f80.y = 0.0f;
    o->c.f80.z = 0.0f;
    o->c.f80.w = 0.0f;
    o->c.f90.x = 0.0f;
    o->c.f90.y = 0.0f;
    o->c.f90.z = 0.0f;
    o->c.f90.w = 1.0f;
    o->c.fA0.x = 0.0f;
    o->c.fA0.y = 0.0f;
    o->c.fA0.z = 0.0f;
    o->c.fA0.w = 1.0f;
    o->c.fB0.x = 0.0f;
    o->c.fB0.y = 0.0f;
    o->c.fB0.z = 0.0f;
    o->c.fB0.w = 1.0f;
    o->c.f60.x = 1.0f;
    o->c.f60.y = 1.0f;
    o->c.f60.z = 1.0f;
    o->c.f60.w = 0.0f;
    if (!o->c.b19C_7 && (o->c.f1BA <= 3u || o->c.f118 >= 0x3C)) {
        vu0Micro50(o, &o->c.f50, &o->c.f40);
    } else {
        vu0Micro50(o, &o->c.f50, &o->c.f40);
        vu0UnitMatrix(&m);
        m.m[0][0] = o->c.f60.x;
        m.m[1][1] = o->c.f60.y;
        m.m[2][2] = o->c.f60.z;
        vu0MulMatrix(o, o, &m);
    }
    o->c.f118 = 0x40;
    o->x.f12C = 0;
    o->x.f12E = 0;
    o->c.f128 = -1;
    o->c.f15E = 0;
    o->x.f187 = 0;
    o->c.f18A = 0;
    o->c.f18B = 0;
    o->c.f157 = 0;
    o->c.f194 = 0;
    o->c.f14D = 0x80;
    o->c.f185 = 0x17;
    o->c.f120 = 0;
    o->c.f14C = 0x40;
    o->c.f188 = 0;
    o->c.f190 = 0;
    o->x.f192 = 0;
    o->c.f1BC = 0;
    o->c.f1BA = 7;
    o->x.f19C = 0;
    o->c.f14E = side;
    o->c.f14F = 0;
    o->c.b198_0 = 1;
    o->c.f178 = -1;
    for (i = 0; i < 4; i++) {
        func_0016D310(&o->x.w[i]);
    }
    for (r = o->x.r, i = 0; i < 10; i++, r++) {
        func_00118950(r, 0x30, 0);
        r->f20 = D_00376E80[i];
        r->b24_0 = 0;
    }
    func_00164B50(o);
}

/* reset and clear character o */
//@ func_00164B20 0x164B20
void func_00164B20(T165Ch *o) {
    func_00165A90(o);
    func_00164810(o);
}

/* drop flag 1 of the four weapons and flag 0 of the ten records */
//@ func_00164B50 0x164b50
void func_00164B50(T165Ch *o) {
    int i;
    T165Rec *r;
    for (i = 0; i < 4; i++) {
        o->x.w[i].b4C_1 = 0;
    }
    for (r = o->x.r, i = 0; i < 10; i++, r++) {
        r->b24_0 = 0;
    }
}

/* the model pool of kind k */
//@ func_00164C10 0x164C10
static ModelInst2 *func_00164C10(int k) {
    if (k == 0x3C) {
        return func_001C5990();
    }
    if ((u32)(k - 0x3D) < 3) {
        return func_001C5BC0();
    }
    return func_001C5940();
}

//@ func_00164C70 0x164C70
static ModelInst2 *func_00164C70(int k) {
    if (k == 0x3C) {
        return func_001C5990();
    }
    if (k == 0x3D || (u32)(k - 0x3D) < 2) {
        return func_001C5BC0();
    }
    return func_001C5990();
}

/* set up the four weapons of character o from set a of its kind's model id list */

//@ func_00164CD0 0x164cd0
int func_00164CD0(T165Ch *o, int a) {
    T164Wm *t = func_0016BFA0(o->c.f158);
    int i;
    int big;
    int two;
    int skip;
    T164Pr *e = t->e[a];
    for (i = 0; i < 4; e++, i++) {
        if (e->id == 0xFF) {
            continue;
        }
        switch (t->f13[a]) {
        case 0:
            skip = 1;
            two = 0;
            break;
        case 1:
            skip = i != 0;
            two = 0;
            break;
        case 2:
            skip = i != 1;
            two = 0;
            break;
        case 3:
            skip = !(i == 0 || i == 1);
            two = 0;
            break;
        case 4:
            skip = i != 0;
            two = i == 0;
            break;
        case 5:
            skip = i != 1;
            two = i == 1;
            break;
        case 6:
            skip = !(i == 0 || i == 1);
            two = i == 0 || i == 1;
            break;
        }
        switch (t->f15[a]) {
        case 0:
            big = 0;
            break;
        case 1:
            big = i == 0;
            break;
        case 2:
            big = i == 1;
            break;
        case 3:
            big = i == 0 || i == 1;
            break;
        }
        if (!func_0016D330(&o->x.w[i], e->id, e->f1, big, two, skip)) {
            return 0;
        }
        if (o->x.w[i].b4C_2) {
            ModelInst2 *mi = o->x.w[i].mdl;
            ((T164Inst2 *)mi)->f1FC = o->c.f11C;
            ((T164Inst2 *)mi)->f201 = e->f1;
        }
    }
    func_00150D00(&o->c);
    return 1;
}

/* set up the models of character o (k: keep the fade-in off) */
//@ func_00164F30 0x164f30
int func_00164F30(T165Ch *o, int k) {
    Model *mb;
    T164Res *res;
    int i;
    int kind = o->c.f118;
    /* the tests read D_0051F8A0[kind] directly: their address is the folded label
       D_0051F988 (+ the index), kept apart from res */
    res = &D_0051F8A0[kind];
    mb = &res->fB0;
    if (D_0051F8A0[kind].fE0.f8) {
        o->c.f11C = (int)func_00164C70(o->c.f118);
    } else {
        o->c.f11C = (int)func_00164C10(o->c.f118);
    }
    if (o->c.f11C == 0) {
        return 0;
    }
    T164_INST2(o)->used = 1;
    T164_INST2(o)->f208 = 0;
    T164_INST2(o)->b2 = 1;
    if (D_0051F8A0[kind].fE0.f8) {
        if (T164_INST2(o)->f1F4 == NULL) {
            T164_INST2(o)->used = 0;
            o->c.f11C = 0;
            return 0;
        }
        func_001499F0((ModelInst2 *)o->c.f11C, mb, (int)&res->fE0);
    } else {
        func_001499F0((ModelInst2 *)o->c.f11C, mb, 0);
    }
    o->c.f130 = res->f10;
    if (o->c.f158 < 0x85) {
        if (!func_00164CD0(o, 0)) {
            T164_INST2(o)->used = 0;
            o->c.f11C = 0;
            o->c.f130 = NULL;
            for (i = 0; i < 4; i++) {
                if (o->x.w[i].b4C_0) {
                    func_0016D940(&o->x.w[i]);
                }
            }
            return 0;
        }
        o->c.b19D_0 = 0;
    }
    if (o->c.f156 < 0xF) {
        o->x.f134 = func_002EC200();
        if (o->x.f134 != NULL) {
            o->x.f134->used = 1;
            o->x.f134->f165 = 9;
            func_00150070(o->x.f134, func_002EC1C0(o->c.f156));
        } else {
            o->c.f156 = 0xF;
        }
    }
    if (o->c.f118 == 0x3C) {
        func_002F39B0(o->c.f180, o->x.f1A0);
    }
    o->c.f16C = NULL;
    o->c.f1B4 = NULL;
    {
        T164Inst2 *q = T164_INST2(o);
        f32 *p = &q->f210;      /* defined before the test: its own register (folded inside) */
        if (q->f214 > 0.0f) {
            p[0] = 0.0f;
            p[1] = 0.0f;
        }
    }
    o->c.f181 = 0;
    func_0024A440(&o->c);
    if (!o->c.b19C_2 && !k && !(o->c.m.f30->f18 & 0x40020)) {
        if (o->x.f1BB < 5 && o->x.f138 > 5) {
            o->c.b19C_3 = 1;
            o->c.b19C_2 = 0;
            o->x.f12C = 0;
            o->x.f12E = 5;
            o->c.f14D = 0;
        } else {
            o->c.b19C_3 = 1;
            o->c.b19C_2 = 0;
            o->x.f12C = 0;
            o->x.f12E = 0x10;
            o->c.f14D = 0;
        }
    }
    func_00149AF0((ModelInst2 *)o->c.f11C);
    o->x.f1BB = 0;
    o->x.b198_4 = 1;
    return 1;
}
