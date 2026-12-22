/* tu_001E2F60: 0x1E2F60-0x1EA370 (73 functions). Group A written in staging (batch 130),
   merged in batch 129.
   One source file with the three functions of the old file-map row tu_001EA080 (0x1EA080-0x1EA370):
   func_001EA080 reads this file's .bss D_00582670 and calls func_001E3090, and the .data
   tables D_00369090 / D_003690D0 that func_001EA2D0 / func_001EA320 dispatch through hold 21
   functions of this file that nothing else calls (docs/notes/batch130.md, "Unit boundary").
   Group A (the 47 functions under 0x200): 41 MATCH (42 with func_001E8B70, batch 10); all C
   since batch 313.
   The event scenes' objects: the command handlers of tu_001DEA00's event scripts (their
   argument reader is func_001DE8F0), per event side (D_0039C5C0 = 0 / 1):
   - D_00582670[2] (E2Set): the side's models (f00[k], ModelInst2) with their per-model tables;
   - D_0039C5D8[2]: four horse slots (E2Slot, 0x18: five ModelInst of HorseModel's
     func_002F39B0, an id and a type);
   - D_0039C5D0[2]: one 0x30 record (E2Obj30, a timer f14 / speed f18);
   - D_00582630[3]: three links (E2Link, 0x10) of two objects (E2Obj, 0x30, func_001E37F0)
     each, run by func_003498E0 / func_00349C10. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, Unit88, Rec6C, Big4E5BE0 D_004E5BE0, D_004E2F70, D_0039C5C0, D_0039C640, D_00377170, func_00118BC0 */
#include "model.h"          /* ModelInst, ModelInst2, func_0014FD40 */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "vu0.h"
#include "ev_config.h"      /* func_00216A80 / 0x216AB0 */
#include "tu_00196E60.h"    /* func_00197370, func_001973E0 */
#include "ModelManager.h"   /* D_00515060, func_001C5A30 / 0x1C5A80 / 0x1C5AD0 / 0x1C5B20 */
#include "tu_001E2F60.h"    /* the unit's own functions other units call */
#include "HorseModel.h"     /* func_002F3990 / 39B0 / 3AD0 / 3B40 (batch 163) */

typedef QVec Vec;  /* include/types.h */
typedef struct Obj1E8 { u8 pad[0x10]; Vec f10; } Obj1E8;
/* D_0039C640 (.sbss, struct Obj1E8 *): types.h (batch 60) */
extern Vec D_00582660;       /* .bss */
/* D_00377170 (.rodata vector): include/types.h */

/* ---- types ---- */

/* the script state of tu_001DEA00's event commands (a handler's argument) */
typedef struct {
    u32 f00;            /* 0x00 flags: 0x10 = the side models of D_00582670 (else the event record D_00582340) */
    u8 *f04;            /* 0x04 the event's word block (tested by the condition arguments) */
    u8 *f08;            /* 0x08 the command: [5] opcode, [6] argument count */
    u8 *f0C;            /* 0x0C argument values */
    u8 *f10;            /* 0x10 argument kinds, stream a */
    u8 *f14;            /* 0x14 stream b */
    u32 f18;            /* 0x18 the value a condition argument is tested against */
    u8 pad1C[0x2C - 0x1C];
    f32 f2C;            /* 0x2C an angle (func_001E5850) */
    QVec f30;           /* 0x30 a position (func_001E5850) */
    u8 pad40[0x10];
    u8 f50;             /* 0x50 condition mode: 0 = any bit, 1 = equal */
} E2Scr;

/* a ModelInst2's per-frame block (0xD0, tu_00147B30.c's T147Pk2): the two light matrices */
typedef struct {
    u8 pad00[0x40];
    f32 l0[4][4];       /* 0x40 light directions */
    f32 l1[4][4];       /* 0x80 light colours */
    u32 fC0[4];         /* 0xC0 */
} E2Pk;

/* ModelInst2 (model.h, 0x220) as this file sees it */
typedef struct {
    u8 pad000[0x1A0];
    f32 m1A0[4][4];     /* 0x1A0 the model's matrix */
    u8 pad1E0[8];
    int f1E8;           /* 0x1E8 */
    u8 pad1EC[4];
    int f1F0;           /* 0x1F0 */
    u8 pad1F4[8];
    void *f1FC;         /* 0x1FC the parent model of a part (func_001E44D0) */
    u8 f200;
    u8 f201;            /* 0x201 (func_001E44D0) */
    u8 pad202[6];
    int f208;           /* 0x208 */
    s8 used : 1;        /* 0x20C bit 0 */
    s8 b1 : 1;          /*       bit 1 */
    s8 b2 : 1;          /*       bit 2 */
    s8 b3 : 1;          /*       bit 3 */
    s8 b4 : 1;          /*       bit 4 (func_001E73A0) */
    u8 pad20D[0x13];
} E2Mi;

/* an entry of a model's part table (0x10; func_001E3B90 / func_001E4370) */
typedef struct {
    E2Mi *f0;           /* 0x00 */
    int f4;             /* 0x04 */
    int f8;             /* 0x08 */
    u8 fC;              /* 0x0C */
    u8 fD;              /* 0x0D */
    u8 fE;              /* 0x0E model id */
    u8 fF;              /* 0x0F */
} E2TEnt;
typedef struct {
    u32 n;
    E2TEnt *p;
} E2Tbl;

/* ModelManager.c's MdlObj10 */
typedef struct {
    int f0;
    u8 pad[0xC];
} E2O10;

/* D_00582670[2]: a side's event models (0x38) */
typedef struct {
    E2Mi **f00;         /* 0x00 the models (NULL = none) */
    u8 *f04;            /* 0x04 0x20 bytes per model */
    E2O10 *f08;         /* 0x08 */
    u32 *f0C;           /* 0x0C */
    f32 *f10;           /* 0x10 */
    int *f14;           /* 0x14 */
    u16 *f18;           /* 0x18 resource index (D_0051F8A0) */
    u8 *f1C;            /* 0x1C which table of f28 */
    u16 *f20;           /* 0x20 */
    u32 *f24;           /* 0x24 flags (bit 1, 2, 3, 4, 5) */
    E2Tbl *f28[2];      /* 0x28 two part tables per model */
    u16 (*f30)[4];      /* 0x30 four models per entry */
    int n;              /* 0x34 number of models */
} E2Set;

/* an event's play record, D_00582340[side] (0x174; tu_001DDC50.c's TdcEv) */
typedef struct {
    u8 pad00[0x68];
    u32 f68;            /* 0x68 */
    u32 f6C;            /* 0x6C one bit per model */
    void *f70[32];      /* 0x70 per model (func_001E6390) */
    u32 fF0;            /* 0xF0 one bit per model (func_001E4C10) */
    u16 fF4[32];        /* 0xF4 per model (func_001E4C10) */
    u16 f134[32];       /* 0x134 per model (func_001E4C10) */
} E2Ev;

/* D_0039C5D8[side][4]: a horse slot (0x18) */
typedef struct {
    ModelInst *m[5];    /* 0x00 func_002F39B0 */
    u16 id;             /* 0x14 */
    u8 type;            /* 0x16 */
    u8 used;            /* 0x17 */
} E2Slot;

/* D_0039C5D0[side] (0x30) */
typedef struct {
    QVec pos;           /* 0x00 (func_001E5850: set from the arguments, turned and moved) */
    int f10;            /* 0x10 */
    f32 f14;            /* 0x14 */
    f32 f18;            /* 0x18 per second */
    f32 f1C;            /* 0x1C */
    f32 f20;            /* 0x20 */
    f32 f24;            /* 0x24 */
    u8 pad28[8];
} E2Obj30;

struct E2Link;

/* an object of a link (0x30, func_001E37F0) */
typedef struct E2Obj {
    int f00;            /* 0x00 */
    f32 f04;            /* 0x04 */
    int f08;            /* 0x08 */
    int f0C;            /* 0x0C */
    QVec *f10;          /* 0x10 f1C vectors */
    QVec *f14;          /* 0x14 */
    void (*f18)(struct E2Obj *o);   /* 0x18 */
    int f1C;            /* 0x1C */
    f32 f20;            /* 0x20 */
    int f24;            /* 0x24 */
    struct E2Link *f28; /* 0x28 */
    u8 pad2C[4];
} E2Obj;

/* D_00582630[3] (0x10) */
typedef struct E2Link {
    E2Obj *f0;          /* 0x00 */
    E2Obj *f4;          /* 0x04 */
    int f8;             /* 0x08 */
    u16 fC;             /* 0x0C id */
    u8 fE;              /* 0x0E used */
    u8 fF;              /* 0x0F */
} E2Link;

/* Weapon.c's WpMdl (0x20) as this file reads it */
typedef struct {
    u8 pad00[3];
    struct {
        u8 id;          /* 0xFF = none */
        u8 f1;
    } e[2][4];          /* 0x03 */
    u8 pad13[2];
    u8 f15[2];          /* 0x15 */
    u8 pad17[9];
} E2Wp;

/* ModelManager.c's MdlRes (0x150) */
typedef struct {
    u8 pad000[4];
    int f4;             /* 0x04 nonzero = set up */
    u8 pad008[8];
    u8 o10[0xA];        /* 0x10 the motion object (func_00148340 / func_002F3B40) */
    u16 f1A;            /* 0x1A its frame count (func_001E9A80) */
    u8 pad1C[0x94];
    Model m[2];         /* 0xB0, 0xE0 */
    f32 m110[4][4];     /* 0x110 a matrix (func_001E4C10 points a model's f0C at it) */
} E2Res;

/* SecretsScene.c's HitObj (the ground probe of func_001FA780, 0x40) */
typedef struct {
    QVec *pos;          /* 0x00 */
    u8 pad04[0xC];
    f32 h;              /* 0x10 the ground height */
    u8 pad14[9];
    u8 f1D;             /* 0x1D */
    u8 pad1E[0x12];
    QVec f30;           /* 0x30 the ground normal (func_001E9A80) */
} E2Gnd;

/* ---- data (all extern) ---- */

extern u8 D_00582670[];             /* .bss E2Set [2], read through the cast view E2_SET */
extern E2Link D_00582630[3];        /* .bss */
extern E2Slot *D_0039C5D8[2];       /* .sbss */
extern E2Obj30 *D_0039C5D0[2];      /* .sbss */
extern u8 D_0039C5C8[4];            /* .sbss */
extern E2Res D_0051F8A0[64];        /* .bss ModelManager.c's resources */
/* the 0xD0 records at 0x4C45F4 (owner unknown, inside the camera block D_004C4130): two
   lists of 0x20-byte entries each (func_001E67B0) */
typedef struct {
    u32 n0;             /* 0x00 */
    u8 *p0;             /* 0x04 */
    u8 pad08[8];
    u32 n1;             /* 0x10 */
    u8 *p1;             /* 0x14 */
    u8 pad18[0xB8];
} E2Rd0; /* 0xD0 */
extern E2Rd0 D_004C45F4[];
extern E2Ev D_00582340[];           /* .bss E2Ev [2] (tu_001DEA00), read through the cast view E2_EV (typed since batch 184: func_001E8BE0 reads it directly) */
extern int D_0058D678[];            /* .bss ev_config.c's D_0058D360.f318: the second event */
extern u8 D_0058D683[];             /* .bss ev_config.c's D_0058D360.f323[side] */
extern u8 D_0058D685[];             /* .bss ev_config.c's D_0058D360.f325: the side index */
extern u8 D_0058D688[];             /* .bss ev_config.c's D_0058D360.f328[side] */
/* a script command handler; the .data tables of func_001EA2D0 / func_001EA320 hold 21 of
   this file's handlers (NULL = no handler) */
typedef void (*E2Cmd)(E2Scr *s);
extern E2Cmd D_00369090[16];        /* .data, 13 used */
extern E2Cmd D_003690D0[8];         /* .data */

/* ---- functions of other units ---- */

u8 *func_001DE8F0(void *dst, u8 *p, u8 a, u8 b);  /* tu_001DE8B0.c: read one argument (u8 kind / size: batch 259) */
u8 *func_00217780(u32 size);                        /* ev_config.c: allocate from the event heap */
u16 func_00216B70(int i);                           /* ev_config.c */
void func_003498E0(E2Obj *o);                       /* tu_003498E0.c (T349Obj *) */
void func_00349C10(E2Obj *o);                       /* tu_003498E0.c */
E2Wp *func_0016BFA0(int i);                         /* Weapon.c */
void func_00148340(void *o, void *a);               /* tu_00147B30.c */
void func_0014F490(E2Mi *m);                        /* (tu_00147B30.c) */
void func_0014F4B0(E2Mi *m, u8 c);               /* (tu_00147B30.c) */
void func_0014F880(E2Mi *m, QVec *dir, QVec *n, QVec *pt, u8 *col);  /* tu_00147B30 (asm, parked) */
void func_0014FE20(E2Mi *m);                        /* tu_00147B30 (a ModelInst) */
void *func_0014FBE0(E2Mi *m, u8 k);               /* tu_00147B30.c: bone matrix k (Weapon.c has u8 k, not shared) */
void func_0016F6D0(void *unused, void *m1, void *m2);  /* tu_0016E9E0.c (its own Mat type; no header yet) */
void func_001FA780(void *g);                        /* SecretsScene.c: ground probe */
QVec *func_002210F0(int a, u8 i);                   /* StgAmbient.c (there (int, int)) */
QVec *func_002AF810(int k);                         /* tu_002AF810.c: &D_0038DB90[k] */
void func_001434E8(void *d, void *s, void *a, void *b);         /* libvu0_00142E30 (gcc) */
void func_001435A8(void *d, void *s, void *a, void *b, void *c); /* libvu0_00142E30 (gcc) */
void func_00147F60(E2O10 *o);                       /* tu_00147B30.c */
void func_00147F80(void *file, E2O10 *o);           /* tu_00147B30.c */
void func_00149AF0(ModelInst2 *m);                  /* (tu_00147B30.c) */
/* func_0014D930: model.h (batch 135) */
ModelInst2 *func_001C5940(void);                    /* ModelManager.c */
ModelInst2 *func_001C5990(void);                    /* ModelManager.c */
ModelInst2 *func_001C59E0(void);                    /* ModelManager.c */
ModelInst2 *func_001C5BC0(void);                    /* ModelManager.c */

/* this file */
void func_001E3580(E2Obj *o);
static void func_001E44D0(u16 k, E2Tbl *t, u16 id, E2Mi *m, u8 j);
static void func_001E4370(E2Tbl *t, u16 id, u8 j);
static void func_001E73A0(u16 k, f32 t);
static void func_001E4920(E2Mi *m, QVec *v, int k);
static void func_001E7D00(u16 k, u8 c);
static void func_001E8020(u16 k, int a);
static void func_001E6640(u16 k, int a, u16 j);
static E2Mi *func_001E39D0(u16 k, u16 id);
static void func_001E7040(u16 k);
static void func_001E3C20(void);

/* ---- helpers ---- */

/* the side's record; the cast view keeps the member offset in the load (a direct member
   folds it into the %lo) */
#define E2_SET (&((E2Set *)D_00582670)[D_0039C5C0])
#define E2_EV (&((E2Ev *)D_00582340)[D_0039C5C0])

/* read one argument of the current command into dst (im_manager.c's scr_arg) */
static inline void e2_arg(E2Scr *s, void *dst) {
    u8 *a = s->f10++;
    u8 *b = s->f14++;
    s->f0C = func_001DE8F0(dst, s->f0C, *a, *b);
}

/* model k of the side exists */
static inline int e2_valid(u16 k) {
    E2Set *r = E2_SET;
    return k < r->n ? r->f00[k] != NULL : 0;
}

/* the same test with the table in its own local: the original's register order in
   func_001E6F00 (f00 loaded into the lower register) */
static inline int e2_valid2(u16 k) {
    E2Set *r = E2_SET;
    E2Mi **t;
    return k < r->n ? (t = r->f00, t[k] != NULL) : 0;
}

/* model k exists and has flag 2 */
static inline u32 e2_flag2(u16 k) {
    return e2_valid(k) ? E2_SET->f24[k] & 2 : 0;
}

/* model k's current part table */
static inline E2Tbl *e2_tbl(u16 k) {
    E2Set *r = E2_SET;
    return &r->f28[r->f1C[k]][k];
}

/* model k exists and part j of its current table is set (used by func_001E6640) */
static inline int e2_has(u16 k, u16 j) {
    E2Tbl *t;
    if (!e2_valid(k)) {
        return 0;
    }
    t = e2_tbl(k);
    return j < t->n ? t->p[j].f0 != NULL : 0;
}

/* the word at p passes the script's test (mode f50: 0 = any bit of f18, 1 = equal) */
static inline int e2_test(E2Scr *s, u32 *p) {
    if (s->f50 == 0) {
        return *p & s->f18;
    }
    if (s->f50 == 1) {
        return *p == s->f18;
    }
    return 0;
}

/* set (on) or clear flag bits of model k */
static inline void e2_bit(u16 k, u32 bit, int on) {
    if (on) {
        E2_SET->f24[k] |= bit;
    } else {
        E2_SET->f24[k] &= ~bit;
    }
}

/* read a word offset argument and test that word */
static inline int e2_cond(E2Scr *s) {
    int off;
    e2_arg(s, &off);
    return e2_test(s, (u32 *)(s->f04 + off));
}

/* e2_valid / e2_tbl as macros (batch 133): with no pointer local, MWCC's global CSE reuses the
   side record's address and the table pointer computed by a loop's test inside the body
   (func_001EA080; the inlines' `E2Set *r` locals recompute them) */
#define E2_VALID(k) ((k) < E2_SET->n ? E2_SET->f00[k] != NULL : 0)
#define E2_TBL(k) (&E2_SET->f28[E2_SET->f1C[k]][k])

/* entry e (= part i of model k's current table) is set; the `&&` with one `return 0` gives
   the original's single zero block */
static inline int e2_hase(u16 k, u16 i, E2TEnt *e) {
    if (E2_VALID(k) && i < E2_TBL(k)->n) {
        return e->f0 != NULL;
    }
    return 0;
}

/* e2_has with the `&&` shape (one shared zero block; e2_has's early return gives a branch over
   a branch instead): func_001E5230 */
static inline int e2_has4(u16 k, u16 j) {
    if (e2_valid(k) && j < e2_tbl(k)->n) {
        return e2_tbl(k)->p[j].f0 != NULL;
    }
    return 0;
}

/* part j of model k's current table (its own k / j copies: the index j * 0x10 is computed
   before the table address) */
static inline E2TEnt *e2_ent(u16 k, u16 j) {
    return &e2_tbl(k)->p[j];
}

/* model k's current part table with the side record in a local but f1C read through the
   macro: the loop guard of func_001E8020 (`f1C[k] * 4 + record`, `table + k * 8`) */
static inline E2Tbl *e2_tblr(u16 k) {
    E2Set *r = E2_SET;
    return &r->f28[E2_SET->f1C[k]][k];
}

/* e2_has4 over the macros (no record local) */
static inline int e2_hasm(u16 k, u16 j) {
    if (E2_VALID(k) && j < E2_TBL(k)->n) {
        return E2_TBL(k)->p[j].f0 != NULL;
    }
    return 0;
}

/* part j of model k is set and has bit 1 of fF */
static inline int e2_f2b(u16 k, u16 j) {
    return e2_hasm(k, j) ? E2_TBL(k)->p[j].fF & 2 : 0;
}

/* e2_flag2 over the macro (no record local): func_001E6640 */
static inline u32 e2_flag2m(u16 k) {
    return E2_VALID(k) ? E2_SET->f24[k] & 2 : 0;
}

/* e2_has4 with the macros except for the count: the table whose n is compared through the
   inline (record local; `f1C[k] * 4 + record`), the rest through the macros (func_001E6640) */
static inline int e2_hasn(u16 k, u16 j) {
    if (E2_VALID(k) && j < e2_tbl(k)->n) {
        return E2_TBL(k)->p[j].f0 != NULL;
    }
    return 0;
}

/* model k's MdlObj20 loads the file entry after the word p (func_001E6080's linked models) */
static inline void e2_mload(u16 k, u32 *p) {
    MdlObj20 *o = (MdlObj20 *)E2_SET->f04 + k;
    func_00147B70(o);
    func_00147B90(p + 1, o);
    E2_SET->f10[k] = 0;
}

/* func_001E4C10's accessors: each takes the model index as a u16 parameter, so the index is
   read (and re-masked) before the side's record - the original's load order */
static inline E2Mi *e2_mi(u16 k) {
    return E2_SET->f00[k];
}
static inline void e2_res(u16 k) {
    E2_SET->f0C[k] = (u32)D_0051F8A0[E2_SET->f18[k]].m110;
}
static inline u32 e2_lnk(u16 k) {
    return (1 << k) & E2_EV->f68;
}
static inline u16 e2_lk(u16 k, int i) {
    return E2_SET->f30[k][i];
}
/* the two values read through pointers: b is loaded after the store address is formed */
static inline void e2_evset(E2Ev *e, u16 k, u16 *pa, u16 *pb) {
    e->fF4[k] = *pa;
    e->f134[k] = *pb;
}

/* GS packet writes through the scratchpad pointer SPR 0x158 (as src/StgTexture.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define PKT64(a, b) do { u64 *_q = SPR(u64 *, 0x158); _q[0] = (a); _q[1] = (b); SPR(u64 *, 0x158) = _q + 2; } while (0)

/* ---- functions ---- */

//@ func_001E2F60 0x1E2F60
static int func_001E2F60(int i) {
    if (i < 0x38) {
        return 0;
    }
    if (i < 0x3D) {
        return 1;
    }
    if (i < 0x40) {
        return 2;
    }
    return 0;
}

//@ func_001E2FB0 0x1E2FB0
static E2Slot *func_001E2FB0(u16 id) {
    E2Slot *p = D_0039C5D8[D_0039C5C0];
    int i;
    for (i = 0; i < 4; i++, p++) {
        if (p->used && p->id == id) {
            return p;
        }
    }
    return NULL;
}

//@ func_001E3010 0x1E3010
static E2Slot *func_001E3010(u16 id) {
    E2Slot *p = func_001E2FB0(id);
    int i;
    if (p) {
        return p;
    }
    p = D_0039C5D8[D_0039C5C0];
    for (i = 0; i < 4; i++, p++) {
        if (!p->used) {
            p->used = 1;
            p->id = id;
            return p;
        }
    }
    return NULL;
}

//@ func_001E3090 0x1E3090
static void func_001E3090(void) {
    int i;
    for (i = 0; i < 4; i++) {
        E2Slot *p = &D_0039C5D8[D_0039C5C0][i];
        func_002F3AD0(p->m);
        func_00118BC0(p, sizeof(E2Slot));
    }
}

//@ func_001E3100 0x1E3100
static void func_001E3100(u16 id, u16 type) {
    E2Slot *p = func_001E3010(id);
    if (p) {
        p->type = type;
        func_002F39B0(p->type, p->m);
    }
}

//@ func_001E3140 0x1E3140
static void func_001E3140(void) {
    func_00118BC0(D_0039C5D0[D_0039C5C0], sizeof(E2Obj30));
}

//@ func_001E3170 0x1E3170
static void func_001E3170(f32 dt) {
    E2Obj30 *p = D_0039C5D0[D_0039C5C0];
    p->f14 = p->f14 + p->f18 * dt;
}

//@ func_001E31A0 0x1E31A0
static E2Link *func_001E31A0(void) {
    E2Link *p = D_00582630;
    int i;
    for (i = 0; i < 3; i++, p++) {
        if (!p->fE) {
            return p;
        }
    }
    return NULL;
}

//@ func_001E31E0 0x1E31E0
static E2Link *func_001E31E0(u16 id) {
    int i;
    E2Link *p;
    for (i = 0, p = D_00582630; i < 3; i++, p++) {
        if (p->fE && p->fC == id) {
            return p;
        }
    }
    return NULL;
}


//@ func_001E3230 0x1E3230
static void func_001E3230(void) {
    int i;
    for (i = 0; i < 3; i++) {
        E2Link *p = &D_00582630[i];
        p->f8 = 0;
        p->fC = 0;
        p->fE = 0;
        p->fF = 0;
    }
}

typedef struct { u8 pad0[0x14]; u16 f14; } E2Part;

/* pushes the vectors of object o away from the segment between two bones of its link's model, to
   17.4 where they are closer (the point 0x700000C0 of the scratchpad is the reference) */
//@ func_001E3290 0x1e3290
static void func_001E3290(E2Link *l, E2Obj *o) {
    E2Mi *m;
    QVec a;
    QVec b;
    QVec d;
    QVec t;
    QVec u;
    int i;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    a.w = 1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    b.w = 1.0f;
    {
        u16 k = ((E2Part *)l->f8)->f14;
        m = E2_SET->f00[k];
    }
    vu0ApplyMatrix(&a, func_0014FBE0(m, 0x11), &a);
    vu0ApplyMatrix(&b, func_0014FBE0(m, 0x10), &b);
    vu0SubVector(&d, &b, &a);
    vu0AddVector(&b, &b, &d);
    vu0ScaleVector(&d, &d, 2.0f);
    for (i = 0; i < o->f1C; i++) {
        QVec *tp = &t;
        QVec *v = &o->f10[i];
        f32 r;
        f32 n;
        vu0SubVector(tp, v, &a);
        r = vu0InnerProduct(tp, &d);
        n = vu0InnerProduct(&d, &d);
        r = r / n;
        if (0.0f < r && r < 1.0f) {
            vu0ScaleVector(tp, &d, r);
            vu0AddVector(tp, tp, &a);
            vu0SubVector(&u, v, tp);
            if (vu0Distance(&u, (void *)0x700000C0) < 17.4f) {
                vu0Normalize(&u, &u);
                vu0ScaleVector(&u, &u, 17.4f);
                vu0AddVector(v, &u, tp);
            }
        }
    }
}

/* a vector copied from its .data template member by member (guide section 6, "Template double copy") */
typedef struct { f32 x, y, z, w; } E2V4u;
typedef union { f32 a[4]; Vec q; E2V4u s; } E2VU;
extern E2VU D_00369060;     /* .data */
extern E2VU D_00369070;     /* .data */
extern E2VU D_00369080;     /* .data */
static void func_001E3290(E2Link *l, E2Obj *o);
/* model k's resource index */
static inline u16 e2_f18(u16 k) {
    return E2_SET->f18[k];
}

/* a link object's callback - puts its last point on bone 0x15 of the link's model and its first
   on bone 0x11 of the horse model */
//@ func_001E3580 0x1e3580
void func_001E3580(E2Obj *o) {
    int bone = 0x15;
    E2VU a = D_00369060;
    E2VU b = D_00369070;
    E2VU c = D_00369080;
    E2Link *l = o->f28;
    void *m;
    E2VU *p;
    m = func_0014FBE0(e2_mi(l->fC), bone);
    func_001E3290(l, o);
    if (e2_f18(l->fC) == 0x14) {
        c.q.y = -c.q.y;
    }
    vu0ApplyMatrix(&o->f10[o->f1C - 1], m, &c);
    if (l->f0 == o) {
        p = &b;
    } else {
        p = &a;
    }
    vu0ApplyMatrix(o->f10, func_0014FBE0(e2_mi(((E2Part *)l->f8)->f14), 0x11), p);
}

//@ func_001E37F0 0x1E37F0
static void func_001E37F0(E2Obj *o) {
    o->f1C = 0x1C;
    o->f10 = (QVec *)func_00217780(o->f1C << 4);
    o->f14 = (QVec *)func_00217780(o->f1C << 4);
    o->f00 = 0;
    o->f04 = 0.98f;
    o->f08 = 0;
    o->f0C = 0;
    o->f24 = 0x24;
    o->f20 = 4.6f;
    o->f18 = func_001E3580;
}

//@ func_001E3870 0x1E3870
static void func_001E3870(void) {
    int i;
    E2Link *p;
    if (D_0058D678[0] == 0xB0) {
        func_001E3230();
        p = D_00582630;
        for (i = 0; i < 3; i++, p++) {
            p->f0 = (E2Obj *)func_00217780(sizeof(E2Obj));
            p->f4 = (E2Obj *)func_00217780(sizeof(E2Obj));
            func_001E37F0(p->f0);
            func_001E37F0(p->f4);
        }
    }
}

//@ func_001E3900 0x1E3900
static void func_001E3900(void) {
    int i;
    E2Link *p = D_00582630;
    for (i = 0; i < 3; i++, p++) {
        if (p->fE) {
            p->f0->f28 = p;
            func_003498E0(p->f0);
            p->f4->f28 = p;
            func_003498E0(p->f4);
        }
    }
}

//@ func_001E3970 0x1E3970
static void func_001E3970(void) {
    int i;
    E2Link *p = D_00582630;
    for (i = 0; i < 3; i++, p++) {
        if (p->fE) {
            func_00349C10(p->f0);
            func_00349C10(p->f4);
        }
    }
}

//@ func_001E39D0 0x1e39d0
static E2Mi *func_001E39D0(u16 k, u16 id) {
    E2Mi *m;
    E2Res *r;
    Model *m0;
    int i = id;
    if (i == 0x3C) {
        m = (E2Mi *)func_001C5940();
    } else if ((u32)(i - 0x3D) < 3) {
        m = (E2Mi *)func_001C5BC0();
    } else if (D_0051F8A0[i].m[1].f8) {
        m = (E2Mi *)func_001C5990();
    } else {
        m = (E2Mi *)func_001C5940();
    }
    r = &D_0051F8A0[i];
    m0 = &r->m[0];
    if (func_00216A80() || func_00216AB0()) {
        m = (E2Mi *)func_001C59E0();
    }
    if (m == NULL) {
        return NULL;
    }
    if ((u32)(i - 0x3D) < 3) {
        m->f208 = m->f1F0;
        func_00197370((ModelInst2 *)m);
    } else if (D_0051F8A0[i].m[1].f8) {
        func_001499F0((ModelInst2 *)m, m0, &r->m[1]);
    } else {
        func_001499F0((ModelInst2 *)m, m0, 0);
    }
    m->used = 1;
    func_00149AF0((ModelInst2 *)m);
    m->b2 = 1;
    return m;
}

//@ func_001E3B90 0x1E3B90
static void func_001E3B90(E2Tbl *t) {
    u32 i;
    for (i = 0; i < t->n; i++) {
        t->p[i].f0 = 0;
        t->p[i].f8 = 0;
        t->p[i].f4 = 0;
        t->p[i].fC = 0;
        t->p[i].fD = 0x2E;
        t->p[i].fE = 0xFF;
        t->p[i].fF = 0;
    }
}

/* reset the side's models: every per-model array cleared (f18 = 0x40), then the slots, objects
   and the rest (func_001E3090 / 0x1E3140 / 0x1E3230) */
//@ func_001E3C20 0x1e3c20
static void func_001E3C20(void) {
    int i;
    for (i = 0; i < E2_SET->n; i++) {
        func_00147B70((MdlObj20 *)(E2_SET->f04 + i * 0x20));
        func_00147F60(&E2_SET->f08[i]);
        E2_SET->f00[i] = NULL;
        E2_SET->f10[i] = 0.0f;
        E2_SET->f20[i] = 0;
        E2_SET->f14[i] = 0;
        E2_SET->f0C[i] = 0;
        E2_SET->f18[i] = 0x40;
        E2_SET->f1C[i] = 0;
        func_00118BC0(E2_SET->f30[i], 8);
        E2_SET->f24[i] = 0;
        E2_SET->f28[0][i].p = NULL;
        E2_SET->f28[0][i].n = 0;
        E2_SET->f28[1][i].p = NULL;
        E2_SET->f28[1][i].n = 0;
    }
    func_001E3090();
    func_001E3140();
    func_001E3230();
}


//@ func_001E3EE0 0x1e3ee0
static void func_001E3EE0(void) {
    E2Set *r = E2_SET;
    int i;
    if (r->n == 0) {
        return;
    }
    r->f00 = (E2Mi **)func_00217780(r->n * sizeof(E2Mi *));
    r = E2_SET;
    r->f04 = func_00217780(r->n * 0x20);
    r = E2_SET;
    r->f08 = (E2O10 *)func_00217780(r->n * sizeof(E2O10));
    r = E2_SET;
    r->f0C = (u32 *)func_00217780(r->n * sizeof(u32));
    r = E2_SET;
    r->f10 = (f32 *)func_00217780(r->n * sizeof(f32));
    r = E2_SET;
    r->f20 = (u16 *)func_00217780(r->n * sizeof(u16));
    r = E2_SET;
    r->f14 = (int *)func_00217780(r->n * sizeof(int));
    r = E2_SET;
    r->f18 = (u16 *)func_00217780(r->n * sizeof(u16));
    r = E2_SET;
    r->f1C = func_00217780(r->n);
    r = E2_SET;
    r->f30 = (u16 (*)[4])func_00217780(r->n * sizeof(u16 [4]));
    r = E2_SET;
    r->f24 = (u32 *)func_00217780(r->n * sizeof(u32));
    for (i = 0; i < 2; i++) {
        r = E2_SET;
        r->f28[i] = (E2Tbl *)func_00217780(r->n * sizeof(E2Tbl));
    }
    func_001E3C20();
}

/* the record id for a model id - the side's own record for 1000 to 1002, else the id itself when
   its kind is loaded, else the side record of the same kind */
//@ func_001E4150 0x1e4150
static u16 func_001E4150(u16 id) {
    u8 k;
    Rec6C *g;
    int i;
    UBaseRec *r;
    if (id == 1000) {
        u16 side;
        if (D_0039C5C0 == 0) {
            side = 0x24E;
        } else {
            side = 0x24F;
        }
        return side;
    }
    if (id == 1001) {
        return func_00216B70(D_0058D683[D_0058D685[0]]);
    }
    if (id == 1002) {
        return 0x252;
    }
    g = &D_004E5BE0.grp[4];
    r = &D_004C7850[0][id];
    k = r->f06;
    for (i = 4; i < 0x70; i++, g++) {
        if ((g->flags & 1) && g->u[0]->f79 && k < 0x1C && k == g->u[0]->info->f06) {
            return id;
        }
    }
    if (k == D_004C7850[0][0x24E].f06) {
        return 0x24E;
    }
    if ((D_004E2F70[0] & 2) && k == D_004C7850[0][0x24F].f06) {
        return 0x24F;
    }
    return id;
}

//@ func_001E42A0 0x1E42A0
static int func_001E42A0(u16 id) {
    int r = id;
    if (id == 1000) {
        if (D_0039C5C0 == 0) {
            r = 0x41;
        } else {
            r = 0x42;
        }
    } else if (id == 1001) {
        r = D_0058D683[D_0058D685[0]];
    } else if (id == 1002) {
        r = 0x43;
    }
    return r;
}

//@ func_001E4310 0x1E4310
static u16 func_001E4310(int i) {
    u16 k = func_00216B70(i);
    UBaseRec *r;
    if (k == 0x252) {
        return 0x40;
    }
    r = &D_004C7850[0][k];
    return r->f06;
}

/* builds part table t from weapon model j of record id: one entry per used part, then the flag
   of the first two entries */
//@ func_001E4370 0x1e4370
static void func_001E4370(E2Tbl *t, u16 id, u8 j) {
    UBaseRec *r = &D_004C7850[0][id];
    E2Wp *w = func_0016BFA0(r->f09);
    int i;
    u32 k;
    E2TEnt *p;
    for (i = 3; i >= 0; i--) {
        if (w->e[j][i].id != 0xFF) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    t->n = i + 1;
    p = (E2TEnt *)func_00217780(t->n << 4);
    func_00118BC0(p, t->n << 4);
    t->p = p;
    func_001E3B90(t);
    for (k = 0; k < t->n; k++) {
        p[k].fE = w->e[j][k].id;
        p[k].fD = w->e[j][k].f1;
    }
    if (w->f15[j] == 1 || w->f15[j] == 3) {
        p[0].fC = 1;
    }
    if (w->f15[j] == 2 || w->f15[j] == 3) {
        p[1].fC = 1;
    }
}

/* builds part table t of model k: func_001E4370, then for every entry with a model id an
   instance of D_00515060[fE] (a ModelInst2 or a ModelInst from the event / normal pools) and
   bit 1 of fF. MATCH since batch 231 (study 232): the two arms' instance pointers are declared
   at the function head BEFORE the counter, the model pointer after it - as block-locals of the
   arms they put the counter below the compiler's IV (guide section 6 "Register numbering"). */
static inline u8 e2_mdl_ok(Model *m) {
    return m->f8 != 0;
}
static inline E2TEnt *e2_ent2(u16 k, u16 j) {
    E2Set *r = E2_SET;
    return &(k + r->f28[r->f1C[k]])->p[j];
}

//@ func_001E44D0 0x1e44d0
static void func_001E44D0(u16 k, E2Tbl *t, u16 id, E2Mi *m, u8 j) {
    E2Mi *mi;           /* the ModelInst2 arm */
    ModelInst *mi1;     /* the ModelInst arm */
    u32 i;
    E2TEnt *e;
    Model *md;
    if (id == 0x252) {
        return;
    }
    func_001E4370(t, id, j);
    for (i = 0; i < t->n; i++) {
        e = &t->p[i];
        if (e->fE == 0xFF) {
            continue;
        }
        md = &D_00515060[e->fE];
        if (!e2_mdl_ok(md)) {
            return;
        }
        if (e->fC) {
            if (func_00216A80() || func_00216AB0()) {
                mi = (E2Mi *)func_001C5B20();
            } else {
                mi = (E2Mi *)func_001C5A80();
            }
            if (mi == NULL) {
                return;
            }
            func_001499F0((ModelInst2 *)mi, md, 0);
            e->f0 = mi;
            mi->used = 1;
            mi->f1FC = m;
            mi->f201 = e->fD;
        } else {
            if (func_00216A80() || func_00216AB0()) {
                mi1 = func_001C5AD0();
            } else {
                mi1 = func_001C5A30();
            }
            if (mi1 == NULL) {
                return;
            }
            func_00150070(mi1, md);
            e->f0 = (E2Mi *)mi1;
            mi1->used = 1;
            mi1->f165 = e->fD;
        }
        e2_ent2(k, i)->fF |= 2;
    }
}

/* model k of the side becomes m */
static inline void e2_miset(u16 k, E2Mi *m) {
    E2_SET->f00[k] = m;
}

/* gives model k of the side the resource id: stores the id, makes the model (func_001E39D0) and
   its parts for both part tables, then selects table 0 (1 for id 0x18) */
//@ func_001E4730 0x1e4730
static void func_001E4730(u16 k, u16 id, u16 a) {
    u8 j;
    if (id != 0x40 && (D_0051F8A0[id].f4 != 0 || (u32)(id - 0x3D) < 3)) {
        E2_SET->f18[k] = id;
        e2_miset(k, func_001E39D0(k, id));
        for (j = 0; j < 2; j++) {
            E2_SET->f1C[k] = j;
            func_001E44D0(k, e2_tbl(k), a, E2_SET->f00[k], E2_SET->f1C[k]);
        }
        E2_SET->f1C[k] = 0;
        if (id == 0x18) {
            E2_SET->f1C[k] = 1;
        }
    }
}

/* the lights of model m for this frame (block SPR 0x150): direction set 0 = D_00582660, 0, and
   the direction from the side's E2Obj30 to v (zero without v or once the timer f14 has run out);
   colour set 1 = ambience 5 of k, (0,0,0,1) and the colour p->f10 scaled by the fall-off with
   the scratchpad camera distance and the remaining time (each part at most 255), ambience 4.
   (batch 141: the copies are vu0CopyVector (`lq / sq $a2`); `0.0f > s ? 0.0f : s` and
   `x > 255.0f ? 255.0f : x` keep the false value in the result register; the time factor in
   t first, then `t * p->f24` as the argument) */
//@ func_001E4920 0x1E4920
static void func_001E4920(E2Mi *m, QVec *v, int k) {
    E2Obj30 *p = D_0039C5D0[D_0039C5C0];
    QVec g;
    QVec e;
    QVec c0;
    QVec h;
    QVec f;
    QVec c1;
    QVec q;
    E2Pk *b;
    f32 t;
    vu0CopyVector(&c0, &D_00582660);
    vu0CopyVector(&c1, func_002210F0(5, k));
    e.x = 0.0f;
    e.y = 0.0f;
    e.z = 0.0f;
    e.w = 0.0f;
    f.x = 0.0f;
    f.y = 0.0f;
    f.z = 0.0f;
    f.w = 1.0f;
    if (v != NULL && p->f14 < p->f1C) {
        f32 r;
        f32 s;
        vu0SubVector(&g, v, &p->pos);
        r = vu0Distance(&g, (void *)0x700000C0);
        vu0Normalize(&g, &g);
        s = 1.0f - r / p->f20;
        t = 0.0f > s ? 0.0f : s;
        t = t * ((p->f1C - p->f14) / p->f1C);
        vu0ScaleVector(&h, func_002AF810(p->f10), t * p->f24);
        h.x = h.x > 255.0f ? 255.0f : h.x;
        h.y = h.y > 255.0f ? 255.0f : h.y;
        h.z = h.z > 255.0f ? 255.0f : h.z;
    } else {
        g.x = 0.0f;
        g.y = 0.0f;
        g.z = 0.0f;
        g.w = 0.0f;
        h.x = 0.0f;
        h.y = 0.0f;
        h.z = 0.0f;
        h.w = 1.0f;
    }
    vu0CopyVector(&q, func_002210F0(4, k));
    b = &((E2Pk *)m)[SPR(int, 0x150)];
    func_001434E8(b->l0, &c0, &e, &g);
    func_001435A8(b->l1, &c1, &f, &h, &q);
}

/* command: model k's matrix from (x, z, angle) and the event's own turn / offset (s->f2C /
   s->f30), also for its four linked models; outside the side models (flag 0x10 clear) the
   two further arguments are only recorded in the event record */
//@ func_001E4C10 0x1E4C10
void func_001E4C10(E2Scr *s) {
    u16 k;
    u16 a;
    u16 b;
    f32 r;
    QVec v;
    f32 m[4][4];
    e2_arg(s, &k);
    e2_arg(s, &a);
    e2_arg(s, &b);
    if (!(s->f00 & 0x10)) {
        E2Ev *e = E2_EV;
        u32 bit = 1 << k;
        if (!(bit & e->fF0)) {
            e->fF0 |= bit;
            e2_evset(e, k, &a, &b);
        }
        return;
    }
    e2_arg(s, &v.x);
    e2_arg(s, &v.z);
    v.y = 0.0f;
    v.w = 1.0f;
    e2_arg(s, &r);
    if (e2_valid(k)) {
        E2Mi *mi = e2_mi(k);
        int i;
        vu0UnitMatrix(m);
        vu0Micro70(m, m, r);
        vu0TransMatrix(m, m, &v);
        vu0Micro70(m, m, s->f2C);
        vu0TransMatrix(m, m, &s->f30);
        vu0CopyMatrix(mi->m1A0, m);
        e2_res(k);
        e2_bit(k, 2, 1);
        if (e2_lnk(k)) {
            for (i = 0; i < 4; i++) {
                u16 j = e2_lk(k, i);
                if (e2_valid(j)) {
                    vu0CopyMatrix(e2_mi(j)->m1A0, m);
                    e2_res(j);
                }
            }
        }
    }
}

//@ func_001E5160 0x1E5160
void func_001E5160(E2Scr *s) {
    u16 k;
    e2_arg(s, &k);
    if (e2_valid(k)) {
        E2_SET->f24[k] &= ~2;
    }
}

/* command: set (on) or clear bit 1 of fF of part j of model k */
//@ func_001E5230 0x1E5230
void func_001E5230(E2Scr *s) {
    u16 k;
    u16 j;
    u16 on;
    e2_arg(s, &k);
    e2_arg(s, &j);
    e2_arg(s, &on);
    if (!e2_valid(k) || !e2_has4(k, j)) {
        return;
    }
    if ((u8)on) {
        e2_ent(k, j)->fF |= 2;
    } else {
        e2_ent(k, j)->fF &= ~2;
    }
}

//@ func_001E5460 0x1E5460
void func_001E5460(E2Scr *s) {
    u16 k;
    u16 a;
    u16 b;
    e2_arg(s, &k);
    e2_arg(s, &a);
    e2_arg(s, &b);
    if (e2_valid(k)) {
        e2_bit(k, 4, !a);
        e2_bit(k, 8, b);
    }
}

//@ func_001E5630 0x1E5630
void func_001E5630(E2Scr *s) {
    u16 k;
    u16 type;
    e2_arg(s, &k);
    if (e2_valid(k) ? E2_SET->f18[k] == 0x3C : 0) {
        e2_arg(s, &type);
        func_001E3100(k, type);
    }
}

//@ func_001E5740 0x1E5740
void func_001E5740(E2Scr *s) {
    u16 k;
    u16 v;
    e2_arg(s, &k);
    if (e2_valid(k)) {
        e2_arg(s, &v);
        E2_SET->f20[k] = v;
    }
}

/* command: the side's 0x30 record - id, position, four values; the position turned by the
   script's angle f2C and moved to its f30 */
//@ func_001E5850 0x1E5850
void func_001E5850(E2Scr *s) {
    E2Obj30 *p = D_0039C5D0[D_0039C5C0];
    u16 v;
    f32 m[4][4];
    e2_arg(s, &v);
    p->f10 = v;
    e2_arg(s, &p->pos.x);
    e2_arg(s, &p->pos.y);
    e2_arg(s, &p->pos.z);
    e2_arg(s, &p->f1C);
    e2_arg(s, &p->f18);
    e2_arg(s, &p->f20);
    e2_arg(s, &p->f24);
    p->f14 = 0.0f;
    vu0UnitMatrix(m);
    vu0Micro70(m, m, s->f2C);
    vu0ApplyMatrix(&p->pos, m, &p->pos);
    vu0AddVector(&p->pos, &p->pos, &s->f30);
}

//@ func_001E5AB0 0x1E5AB0
void func_001E5AB0(E2Scr *s) {
    e2_arg(s, &D_0039C5C8[0]);
    e2_arg(s, &D_0039C5C8[1]);
    e2_arg(s, &D_0039C5C8[2]);
    e2_arg(s, &D_0039C5C8[3]);
}

//@ func_001E5B90 0x1E5B90
void func_001E5B90(E2Scr *s) {
    e2_arg(s, &D_00582660.x);
    e2_arg(s, &D_00582660.y);
    e2_arg(s, &D_00582660.z);
    vu0Normalize(&D_00582660, &D_00582660);
}

//@ func_001E5C90 0x1E5C90
void func_001E5C90(E2Scr *s) {
    u16 k;
    e2_arg(s, &k);
    if (e2_valid(k)) {
        E2_SET->f20[k] = D_0058D688[D_0058D685[0]];
    }
}

void func_0034A040(E2Obj *a, E2Obj *b, void *m0, void *m1);
/* vu0CopyVector with the target's address formed before the source's */
static inline void e2_cp(QVec *d, QVec *s) {
    vu0CopyVector(d, s);
}
/* model k of the side exists and is of kind 0x3C */
static inline int e2_kind3C(u16 k) {
    E2Set *r = E2_SET;
    E2Mi **t;
    u16 *u;
    return (k < E2_SET->n ? (t = r->f00, t[k] != NULL) : 0) ? (u = r->f18, u[k] == 0x3C) : 0;
}

/* script command - binds a free link to a horse model and joins the link's two objects between
   the two models */
//@ func_001E5D60 0x1e5d60
void func_001E5D60(E2Scr *s) {
    int i;
    E2Link *p = func_001E31A0();
    u16 id;
    e2_arg(s, &p->fC);
    e2_arg(s, &id);
    if (!e2_kind3C(id) || p == NULL || !e2_valid2(p->fC)) {
        return;
    }
    p->f8 = (int)func_001E2FB0(id);
    p->fE = 1;
    p->fF = 0;
    func_001E73A0(p->fC, 0.0f);
    func_001E73A0(((E2Slot *)p->f8)->id, 0.0f);
    {
        void *m0 = func_0014FBE0(e2_mi(p->fC), 0x15);
        func_0034A040(p->f0, p->f4, m0, func_0014FBE0(e2_mi(((E2Slot *)p->f8)->id), 0x11));
    }
    for (i = 0; i < p->f0->f1C; i++) {
        e2_cp(&p->f0->f14[i], &p->f0->f10[i]);
    }
    for (i = 0; i < p->f4->f1C; i++) {
        e2_cp(&p->f4->f14[i], &p->f4->f10[i]);
    }
    func_001E3900();
}

//@ func_001E6010 0x1E6010
void func_001E6010(E2Scr *s) {
    u16 id;
    E2Link *p;
    e2_arg(s, &id);
    p = func_001E31E0(id);
    if (p) {
        p->fE = 0;
        p->fF = 0;
    }
}

/* command: model k (flag 2) loads the file entry after the first argument word that passes
   the script's test - and so do its four linked models when E2_EV's bit k is set. The model
   pointer as `MdlObj20 *` arithmetic (the index re-masked as the original); the link loop
   reuses i (batch 141: a dedicated counter swaps its register with the offset's) */
//@ func_001E6080 0x1e6080
void func_001E6080(E2Scr *s) {
    u16 k;
    int off;
    u32 *p;
    int i;
    e2_arg(s, &k);
    if (e2_flag2(k)) {
        MdlObj20 *o = (MdlObj20 *)E2_SET->f04 + k;
        for (i = 1; i < s->f08[6]; i++) {
            e2_arg(s, &off);
            p = (u32 *)(s->f04 + off);
            if (e2_test(s, p)) {
                break;
            }
        }
        if (i != s->f08[6]) {
            func_00147B70(o);
            func_00147B90(p + 1, o);
            E2_SET->f10[k] = 0;
            if ((1 << k) & E2_EV->f68) {
                for (i = 0; i < 4; i++) {
                    u16 m = E2_SET->f30[k][i];
                    if (e2_valid(m)) {
                        e2_mload(m, p);
                    }
                }
            }
        }
    }
}

//@ func_001E6390 0x1E6390
void func_001E6390(E2Scr *s, u16 k, void *p) {
    if (!(s->f00 & 0x10)) {
        E2Ev *e = E2_EV;
        u32 *m = &e->f6C;
        u32 bit = 1 << k;
        if (!(bit & *m)) {
            *m |= bit;
            e->f70[k] = p;
        }
        return;
    }
    if (e2_valid(k)) {
        E2O10 *o = &E2_SET->f08[k];
        func_00147F60(o);
        func_00147F80(p, o);
        E2_SET->f14[k] = 0;
        E2_SET->f24[k] &= ~0x20;
    }
}

//@ func_001E6500 0x1E6500
void func_001E6500(E2Scr *s) {
    u16 k;
    int off;
    u32 *p;
    u8 i;
    e2_arg(s, &k);
    for (i = 1; i < s->f08[6]; i++) {
        e2_arg(s, &off);
        p = (u32 *)(s->f04 + off);
        if (e2_test(s, p)) {
            break;
        }
    }
    if (i != s->f08[6]) {
        func_001E6390(s, k, p + 1);
    }
}

/* entry j of model k's current part table gets a (f4) and f8 = 0 when its fC is set; only for
   a valid model with flag 2. Static: its two callers below keep temporaries across the call
   (batch 141: the macros for the flag / valid tests and the entry, e2_tbl for the count) */
//@ func_001E6640 0x1E6640
static void func_001E6640(u16 k, int a, u16 j) {
    E2TEnt *e;
    if (!e2_flag2m(k) || !e2_hasn(k, j)) {
        return;
    }
    e = &e2_tbl(k)->p[j];
    if (e->fC) {
        e->f8 = 0;
        e->f4 = a;
    }
}

/* command: model k (and its four linked models when E2_EV's bit k is set), entry j gets the
   0x20-byte record x of list r of D_004C45F4 (list 1 when sel is set) */
//@ func_001E67B0 0x1E67B0
void func_001E67B0(E2Scr *s) {
    u16 k;
    u16 sel;
    u16 j;
    u16 r;
    u16 x;
    int a = 0;
    e2_arg(s, &k);
    e2_arg(s, &j);
    e2_arg(s, &sel);
    e2_arg(s, &r);
    e2_arg(s, &x);
    if (sel) {
        u32 xx = x;
        if (xx < D_004C45F4[r].n1) {
            a = (int)(D_004C45F4[r].p1 + xx * 0x20);
        }
    } else {
        u32 xx = x;
        if (xx < D_004C45F4[r].n0) {
            a = (int)(D_004C45F4[r].p0 + xx * 0x20);
        }
    }
    func_001E6640(k, a, j);
    if ((1 << k) & E2_EV->f68) {
        int i;
        for (i = 0; i < 4; i++) {
            u16 m = E2_SET->f30[k][i];
            if (e2_valid(m)) {
                func_001E6640(m, a, j);
            }
        }
    }
}

/* command: model k, entry v; with more than two arguments only when the script condition
   holds (the empty then-block gives the original's `bnez / b` pair) */
//@ func_001E6A60 0x1E6A60
void func_001E6A60(E2Scr *s) {
    u16 k;
    u16 v;
    e2_arg(s, &k);
    e2_arg(s, &v);
    if (s->f08[6] > 2 && !e2_cond(s)) {
    } else {
        func_001E6640(k, 0, v);
    }
}

//@ func_001E6B90 0x1E6B90
void func_001E6B90(E2Scr *s) {
    u16 k;
    u16 v;
    e2_arg(s, &k);
    e2_arg(s, &v);
    E2_SET->f1C[k] = v;
}

//@ func_001E6C40 0x1E6C40
void func_001E6C40(E2Scr *s) {
    u16 k;
    u16 on;
    e2_arg(s, &k);
    e2_arg(s, &on);
    if (!(s->f00 & 0x10)) {
        if (on) {
            E2_EV->f68 |= 1 << k;
        }
        return;
    }
    if (e2_flag2(k)) {
        if (on) {
            E2_SET->f24[k] |= 0x10;
        } else {
            E2_SET->f24[k] &= ~0x10;
        }
    }
}

//@ func_001E6DF0 0x1E6DF0
void func_001E6DF0(E2Scr *s) {
    u16 k;
    u16 on;
    e2_arg(s, &k);
    e2_arg(s, &on);
    if (e2_valid(k)) {
        E2_SET->f00[k]->b2 = on;
    }
}


//@ func_001E6F00 0x1E6F00
void func_001E6F00(E2Scr *s) {
    QVec v = {0};
    u16 k;
    e2_arg(s, &k);
    e2_arg(s, &v.y);
    if (e2_valid2(k)) {
        E2Set *r = E2_SET;
        vu0TransMatrix(r->f00[k]->m1A0, r->f00[k]->m1A0, &v);
    }
}

/* a bone of a model (0x70; tu_001652F0.c's T165Bone) */
typedef struct {
    QVec v00;
    QVec v10;
    f32 m20[4][4];
    void *f60;
    void *f64;
    u8 f68;
    u8 f69;
    u8 pad6A[6];
} E2Bone;
typedef struct {
    u32 f0;
    u32 f4;
    int f8;
    u32 keys[1];
} E2Key;
typedef struct {
    u8 pad000[0x1F0];
    E2Bone *f1F0;
    E2Bone *f1F4;
    u8 pad1F8[0x10];
    E2Bone *f208;
    s8 used : 1;
    s8 b1 : 1;
    s8 b2 : 1;
} E2MiB;
static inline E2Bone *e2_bones(E2MiB *p) {
    E2Bone *e;
    if (p->b1 && p->f1F4 != NULL) {
        e = p->f1F4;
    } else {
        e = p->f1F0;
    }
    return e;
}
/* e2_valid with the count on the left: the count is loaded into the higher register and the
   index scaled before the table is loaded (func_001E7040) */
static inline int e2_valid3(u16 k) {
    E2Set *r = E2_SET;
    return r->n > k ? r->f00[k] != NULL : 0;
}
/* the bones up to lim of model mk at its time f10 (tu_001652F0.c's t165_pose) */
static inline void e2_pose(E2MiB *m, u16 mk, u32 lim) {
    E2Bone *bones = e2_bones(m);
    f32 t = E2_SET->f10[mk];
    E2Key *h = (E2Key *)((MdlObj20 *)E2_SET->f04)[mk].f0;
    u32 *p = h->keys;
    u32 i;
    u32 type;
    u32 w;
    u32 k;
    u32 n;
    u32 cnt;
    f32 *q;
    f32 v;
    u32 ty;

    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (!(lim < k)) {
            E2Bone *b;

            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, d;

                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                d = s[0] - prev;
                u = (t - prev) / d;
                v = s[4] + (s[1] * (u * (u * u)) + s[2] * (u * u) + u * s[3]);
            }
            b = &bones[k];
            b->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: b->v10.x = v; break;
            case 1: b->v10.y = v; break;
            case 2: b->v10.z = v; break;
            case 3: b->v00.x = v; break;
            case 4: b->v00.y = v; break;
            case 5: b->v00.z = v; break;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}

/* sets the bones of model k from its key stream at the model's time (each channel gives one
   value of a bone), then rebuilds the matrices of the bones it changed */
//@ func_001E7040 0x1e7040
static void func_001E7040(u16 k) {
    E2MiB *m;
    E2Bone *r;
    u32 i;
    u32 lim;
    if (E2_SET->f18[k] == 0x3E) {
        lim = 6;
    } else {
        lim = 8;
    }
    if (e2_valid3(k) ? ((MdlObj20 *)E2_SET->f04)[k].f0 != 0 : 0) {
        m = (E2MiB *)E2_SET->f00[k];
        e2_pose(m, k, lim);
        r = m->f208 = e2_bones(m);
        for (i = 0; i < lim; i++, r++) {
            if (r->f68) {
                r->f68 = 0;
                vu0Micro50(r->m20, &r->v10, &r->v00);
            }
        }
    }
}

typedef struct {
    u32 f0;             /* 0x00 */
    u32 f4;             /* 0x04 number of channels */
    u32 f8;             /* 0x08 length */
} E2KeyH;
typedef struct {
    E2KeyH *f0;         /* 0x00 */
    u8 pad04[0x1C];
} E2Anm;
void func_0014DD70(E2Mi *m, E2Anm *a, f32 t);                       /* tu_00147B30 */
void func_0014E390(E2Mi *m, void *a, E2O10 *o, int k, f32 t);       /* tu_00147B30 */
u32 func_00147FA0(E2O10 *o);                                        /* tu_00147B30: the frame count */
void func_0014DA90(E2Mi *m);                                        /* tu_00147B30 */
void func_0014D760(E2Mi *m, int flag);                              /* tu_00147B30 */
/* x clamped to 0..n: max.s and min.s in one asm statement (noreorder, as vu0.h's blocks) */
static inline f32 e2_clamp(f32 x, f32 n) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(x), "f"(0.0f), "f"(n));
    return r;
}
/* part j of model k is set and is a ModelInst2 (fC) */
static inline int e2_fcm(u16 k, u16 j) {
    return e2_hasm(k, j) ? E2_TBL(k)->p[j].fC : 0;
}

/* moves model k's body animation, its three blend groups and the animations of its attached
   parts on by t, each time clamped to 0 .. length - 1 */
//@ func_001E73A0 0x1e73a0
static void func_001E73A0(u16 k, f32 t) {
    E2Mi *m = E2_SET->f00[k];
    u16 i;
    if ((k < E2_SET->n ? m != NULL : 0) ? ((MdlObj20 *)E2_SET->f04)[k].f0 != 0 : 0) {
        func_0014DD70(m, &((E2Anm *)E2_SET->f04)[k], e2_clamp(t + E2_SET->f10[k], ((E2Anm *)E2_SET->f04)[k].f0->f8 - 1));
    }
    if (e2_valid(k) ? E2_SET->f08[k].f0 != 0 : 0) {
        f32 x = t + ((f32 *)E2_SET->f14)[k];
        E2O10 *o = &E2_SET->f08[k];
        x = e2_clamp(x, func_00147FA0(o) - 1);
        func_0014E390(m, (void *)E2_SET->f0C[k], o, 0, x);
        func_0014E390(m, (void *)E2_SET->f0C[k], o, 1, x);
        func_0014E390(m, (void *)E2_SET->f0C[k], o, 2, x);
    }
    func_0014DA90(m);
    if (E2_SET->f24[k] & 0x40) {
        u8 *q = (u8 *)m->f208 + 0x460;
        func_00118BC0(q + 0x20, 0x40);
        *(f32 *)(q + 0x5C) = 1.0f;
    }
    m->b4 = 1;
    func_0014D760(m, func_001E2F60(E2_SET->f18[k]));
    i = 0;
    if (i < e2_tblr(k)->n) {
        do {
            if (e2_f2b(k, i)) {
                if (e2_fcm(k, i)) {
                    E2TEnt *e = &E2_TBL(k)->p[i];
                    if ((e2_hase(k, i, e) ? e->fC : 0) ? e->f4 : 0) {
                        E2Anm *a = (E2Anm *)e->f4;
                        func_0014DD70(e->f0, a, e2_clamp(*(f32 *)&e->f8 + t, a->f0->f8 - 1));
                    }
                    func_0014DA90(e->f0);
                    func_0014D760(e->f0, 3);
                }
            }
            i++;
        } while (i < E2_TBL(k)->n);
    }
}

/* the packet through the scratchpad pointer (StgTexture.c's macros; the ALPHA_1 values written as
   numbers: 0x800000004A = A 2, B 2, C 0, D 1, FIX 0x80) */
//@ func_001E7A80 0x1E7A80
static void func_001E7A80(void) {
    PKTDMA(0x10000003, 0);                  /* DMA cnt, 3 qwords */
    PKT32(0x13000000);                      /* VIF FLUSHA */
    PKT32(0x51000003);                      /* VIF DIRECTHL 3 */
    PKT64(0x1000000000008002, 0xE);         /* GIFtag NLOOP 2, EOP, A+D */
    PKT64(0x800000004A, 0x42);              /* ALPHA_1 */
    PKT64(0x31801, 0x47);                   /* TEST_1 */
    PKTDMA(0x10000004, 0);
    PKT32(0x13000000);
    PKT32(0x51000004);
    PKT64(0x3027400000008001, 0x441);       /* GIFtag: sprite, RGBAQ, XYZ2, XYZ2 */
    PKT32(0);                               /* RGBAQ 0, 0, 0, 0x80 */
    PKT32(0);
    PKT32(0);
    PKT32(0x80);
    PKT32(0x7000);                          /* XYZ2 */
    PKT32(0x7900);
    PKT32(0);
    PKT32(0);
    PKT32(0x9000);                          /* XYZ2 */
    PKT32(0x8700);
    PKT32(0);
    PKT32(0);
    PKTDMA(0x10000003, 0);
    PKT32(0x13000000);
    PKT32(0x51000003);
    PKT64(0x1000000000008002, 0xE);
    PKT64(0x8000000044, 0x42);              /* ALPHA_1: A 0, B 1, C 0, D 1, FIX 0x80 */
    PKT64(0x5000D, 0x47);                   /* TEST_1 */
}

//@ func_001E7D00 0x1e7d00
static void func_001E7D00(u16 k, u8 c) {
    u16 i;
    i = 0;
    if (i < e2_tblr(k)->n) {
        do {
            if (e2_f2b(k, i)) {
                E2TEnt *e = &E2_TBL(k)->p[i];
                if (e2_hase(k, i, e) ? e->fC : 0) {
                    func_0014F4B0(e->f0, c);
                } else {
                    ModelInst *m = (ModelInst *)e->f0;
                    m->f164 = c;
                    func_0014FD40(m);
                }
                {
                    E2Mi *m = E2_SET->f00[k];
                    if (E2_SET->f18[k] == 5 && E2_SET->f1C[k] == 0) {
                        void *a = func_0014FBE0(m, 0x15);
                        func_0016F6D0(0, a, func_0014FBE0(m, 0x14));
                    }
                }
            }
            i++;
        } while (i < E2_TBL(k)->n);
    }
}

/* for every part i of model k that is set, has bit 1 of fF and is a ModelInst2 (fC):
   func_001E4920(part, NULL, a). The loop's guard and its end test are two spellings (batch
   141): the guard through e2_tblr, the end test through the macro - each copy's operand order */
//@ func_001E8020 0x1E8020
static void func_001E8020(u16 k, int a) {
    u16 i;
    i = 0;
    if (i < e2_tblr(k)->n) {
        do {
            if (e2_f2b(k, i)) {
                E2TEnt *e = &E2_TBL(k)->p[i];
                if (e2_hase(k, i, e) ? e->fC : 0) {
                    func_001E4920(e->f0, NULL, a);
                }
            }
            i++;
        } while (i < E2_TBL(k)->n);
    }
}

//@ func_001E8290 0x1e8290
static void func_001E8290(u16 k, QVec *dir, QVec *n, QVec *pt, u8 *col) {
    u16 i;
    i = 0;
    if (i < e2_tblr(k)->n) {
        do {
            if (e2_f2b(k, i)) {
                E2TEnt *e = &E2_TBL(k)->p[i];
                if (e2_hase(k, i, e) ? e->fC : 0) {
                    func_0014F880(e->f0, dir, n, pt, col);
                } else {
                    func_0014FE20(e->f0);
                }
            }
            i++;
        } while (i < E2_TBL(k)->n);
    }
}

//@ func_001E8540 0x1E8540
static void func_001E8540(u16 k) {
    E2Slot *p = func_001E2FB0(k);
    int i;
    if (p) {
        int t = func_002F3990(p->type);
        func_002F3B40(D_0051F8A0[E2_SET->f18[k]].o10, t);
        func_0014F490(E2_SET->f00[k]);
        for (i = 0; i < 5; i++) {
            if (p->m[i]) {
                func_0014FD40(p->m[i]);
            }
        }
    }
}

//@ func_001E8640 0x1E8640
static void func_001E8640(u16 k, E2Mi *m, void *b, u8 c) {
    func_00148340(D_0051F8A0[E2_SET->f18[k]].o10, b);
    func_0014F4B0(m, c);
    func_001E7D00(k, c);
}

//@ func_001E86F0 0x1E86F0
static void func_001E86F0(u16 k) {
    QVec v;
    E2Gnd g;
    E2Mi *m;
    u16 id;
    int i;
    for (i = 0; i < 4; i++) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        id = E2_SET->f30[k][i];
        m = E2_SET->f00[id];
        vu0ApplyMatrix(&v, m->m1A0, &v);
        vu0ScaleVector(&v, &v, 1.0f / v.w);
        g.pos = &v;
        func_001FA780(&g);
        v.y = g.h - 1.0f;
        func_001E4920(m, &v, g.f1D);
        func_001E8020(id, g.f1D);
    }
}

//@ func_001E8840 0x1E8840
static void func_001E8840(u16 k, void *a) {
    int i;
    u8 c = 0x30;
    f32 t = 0.0f;
    for (i = 0; i < 4; i++) {
        u16 id;
        E2Mi *m;
        t -= 0.3f;
        c -= 6;
        id = E2_SET->f30[k][i];
        E2_SET->f24[id] |= 2;
        m = E2_SET->f00[id];
        func_001E73A0(id, t);
        func_001E8640(id, m, a, c);
        E2_SET->f24[id] &= ~2;
    }
}

//@ func_001E89A0 0x1E89A0
E2Mi *func_001E89A0(u16 k) {
    if (e2_valid(k)) {
        return E2_SET->f00[k];
    }
    return NULL;
}

//@ func_001E8A20 0x1E8A20
E2Mi *func_001E8A20(u16 k) {
    if (e2_valid(k) ? (E2_SET->f24[k] & 2) : 0) {
        return E2_SET->f00[k];
    }
    return NULL;
}

//@ func_001E8AC0 0x1E8AC0
int func_001E8AC0(void) {
    return E2_SET->n;
}

//@ func_001E8AF0 0x1E8AF0
u16 func_001E8AF0(u16 k) {
    return E2_SET->f18[k];
}

//@ func_001E8B30 0x1E8B30
f32 func_001E8B30(u16 k) {
    return E2_SET->f10[k];
}

//@ func_001E8B70 0x1E8B70
static void func_001E8B70(void) {
    vu0SubVector(&D_00582660, &D_0039C640->f10, &D_00377170);
    vu0Normalize(&D_00582660, &D_00582660);
}

/* the side's event record read as a direct member (E2_EV: a cast view) */
#define E2_EVD (&D_00582340[D_0039C5C0])
static u16 func_001E4150(u16 id);
static void func_001E4730(u16 k, u16 id, u16 a);
int func_001DE9D0(int n);                           /* tu_001DE8B0.c */
static inline u32 e2_bit1(u16 k) {
    return 1 << k;
}
static inline u16 e2_f4(u16 k) {
    return E2_EV->fF4[k];
}
static inline u16 e2_f134(u16 k) {
    return E2_EV->f134[k];
}

/* sets up the event's side models: counts the linked ones, makes a model for every bit of the
   event's model mask, then gives each linked one four free model slots and makes the same model
   there */
//@ func_001E8BE0 0x1e8be0
void func_001E8BE0(E2Scr *s) {
    int n = 0;
    u16 *lk[2] = {0};
    int cnt;
    u16 k;
    u16 **w;
    u32 bit;
    u16 u;
    u16 v;
    int j;
    int c;
    if (!(s->f00 & 1)) {
        return;
    }
    cnt = func_001DE9D0(E2_EV->fF0);
    for (k = 0; k < cnt; k++) {
        if (e2_lnk(k)) {
            n++;
        }
    }
    if (n >= 3) {
        return;
    }
    w = lk;
    E2_SET->n = cnt + n * 4;
    func_001E3EE0();
    for (k = 0; k < E2_SET->n; k++) {
        if ((bit = 1 << k) & E2_EVD->fF0) {
            if (bit & E2_EVD->f68) {
                *w++ = E2_SET->f30[k];
            }
            u = func_001E4310(func_001E42A0(E2_EVD->fF4[k]));
            v = func_001E4150(E2_EVD->f134[k]);
            func_001E4730(k, u, v);
            if (bit & E2_EVD->f6C) {
                E2O10 *o = &E2_SET->f08[k];
                func_00147F60(o);
                func_00147F80(E2_EVD->f70[k], o);
                E2_SET->f14[k] = 0;
                E2_SET->f24[k] |= 0x20;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        if (lk[j] == NULL) {
            break;
        }
        c = 0;
        for (k = 0; k < E2_SET->n; k++) {
            u32 m = e2_bit1(k);
            if (!(m & E2_EVD->fF0)) {
                lk[j][c] = k;
                c++;
                E2_EVD->fF0 |= m;
                if (c >= 4) {
                    break;
                }
            }
        }
    }
    for (k = 0; k < E2_SET->n; k++) {
        if (e2_lnk(k)) {
            u = func_001E4310(func_001E42A0(e2_f4(k)));
            v = func_001E4150(e2_f134(k));
            for (j = 0; j < 4; j++) {
                func_001E4730(E2_SET->f30[k][j], u, v);
            }
        }
    }
    D_0039C5C8[0] = 0x20;
    D_0039C5C8[3] = 0x50;
    D_0039C5C8[1] = 0x20;
    D_0039C5C8[2] = 0x20;
    func_001E8B70();
}

//@ func_001E91C0 0x1E91C0
void func_001E91C0(void) {
    D_0039C5D8[D_0039C5C0] = (E2Slot *)func_00217780(0x60);
    D_0039C5D0[D_0039C5C0] = (E2Obj30 *)func_00217780(sizeof(E2Obj30));
    func_001E3870();
}


/* per frame: the models with flag 2 - the 0x3D..0x3F kinds through func_001E7040, the rest
   once (flag 0x80) set up with func_001E73A0 and their animation primed */
//@ func_001E9210 0x1E9210
void func_001E9210(void *s) {
    u16 k;
    for (k = 0; k < E2_SET->n; k++) {
        if (E2_VALID(k) ? E2_SET->f24[k] & 2 : 0) {
            if ((u32)(E2_SET->f18[k] - 0x3D) < 3) {
                func_001E7040(k);
            } else {
                func_001E73A0(k, 0.0f);
                if (!(E2_SET->f24[k] & 0x80)) {
                    E2Mi *m = E2_SET->f00[k];
                    func_001E2F60(E2_SET->f18[k]);
                    if (E2_SET->f18[k] < 0x1C) {
                        func_0014D930((ModelInst2 *)m, func_001E2F60(E2_SET->f18[k]), 0x32);
                    }
                    E2_SET->f24[k] |= 0x80;
                }
            }
        }
    }
    func_001E3900();
}

/* func_001E9420 (batch 179): the side's animation clocks, once per frame. For every model k:
   its motion time f10[k] += dt and its second clock f14[k] (read as f32) += dt / 2, each
   stepped back when past the last frame (frame count - 1, unsigned), f14 cleared for f24 bit
   0x20, the model's b4 set; then every part j of its current table with fF bit 1, fC and an
   animation f4 steps its own time f8 the same way and sets its model's b4. Then
   func_001E3170(dt). */
typedef struct {
    u8 pad[8];
    u32 f8;             /* 0x08 number of frames */
} E2Frm;
/* E2Set.f04's 0x20 objects (model.h MdlObj20) with the animation pointer typed */
typedef struct {
    E2Frm *f0;
    u8 pad[0x1C];
} E2M20;
/* E2TEnt with f4 / f8 as this function reads them */
typedef struct {
    E2Mi *f0;           /* 0x00 */
    E2M20 *f4;          /* 0x04 the part's animation */
    f32 f8;             /* 0x08 its time */
    u8 fC;              /* 0x0C */
    u8 fD;
    u8 fE;
    u8 fF;              /* 0x0F */
} E2TEntF;
/* the accessor chains of func_001E9420: each `cond ? x : 0` tested as a value */
static inline int e2_has04(u16 k) {
    return E2_VALID(k) ? ((E2M20 *)E2_SET->f04)[k].f0 != NULL : 0;
}
static inline int e2_has08(u16 k) {
    return E2_VALID(k) ? E2_SET->f08[k].f0 != 0 : 0;
}
static inline int e2_fc(u16 k, u16 j) {
    return e2_hasm(k, j) ? E2_TBL(k)->p[j].fC : 0;
}
static inline int e2_anm4(u16 k, u16 j) {
    return e2_fc(k, j) ? E2_TBL(k)->p[j].f4 : 0;
}

//@ func_001E9420 0x1e9420
void func_001E9420(f32 dt) {
    u16 k;
    u16 j;
    f32 t;
    E2TEntF *e;
    for (k = 0; k < E2_SET->n; k++) {
        if (E2_VALID(k)) {
            if (e2_has04(k)) {
                /* two statements: `t = x + dt` gives add.s with the operands swapped */
                t = E2_SET->f10[k];
                t += dt;
                if ((f32)(((E2M20 *)E2_SET->f04)[k].f0->f8 - 1) < t) {
                    t -= dt;
                }
                E2_SET->f10[k] = t;
            }
            if (e2_has08(k)) {
                t = ((f32 *)E2_SET->f14)[k];
                t += 0.5f * dt;
                if ((f32)(func_00147FA0(&E2_SET->f08[k]) - 1) < t) {
                    t -= 0.5f * dt;
                }
                ((f32 *)E2_SET->f14)[k] = t;
                if (E2_SET->f24[k] & 0x20) {
                    ((f32 *)E2_SET->f14)[k] = 0.0f;
                }
            }
            E2_SET->f00[k]->b4 = 1;
        }
        for (j = 0; j < E2_TBL(k)->n; j++) {
            if (e2_f2b(k, j)) {
                if (e2_anm4(k, j)) {
                    e = (E2TEntF *)&E2_TBL(k)->p[j];
                    t = e->f8 + dt;
                    if ((f32)(e->f4->f0->f8 - 1) < t) {
                        t -= dt;
                    }
                    e->f8 = t;
                    e->f0->b4 = 1;
                }
            }
        }
    }
    func_001E3170(dt);
}

typedef struct {
    u8 pad00[0x99];
    u8 f99;             /* 0x99 */
    u8 pad9A[6];
} E2Par;                /* 0xA0 */
typedef struct {
    u8 b[0x240];
} E2Cam;
extern E2Par *D_0039C4F4;   /* .sbss */
extern E2Cam D_00581E90[];  /* .bss one camera per side */
void func_00150080(void *cam);
void func_00150280(void);
void func_00150590(void);
void func_00150330(void *cam);
void func_001504B0(int n);
int func_001F8190(int a);
/* the resource ids 61 to 63 are not drawn here */
static inline int e2_id61(u16 id) {
    return id == 61 || id == 62 || id == 63;
}

/* the event's draw - puts every shown model of the side on the ground with its lights and
   shadow, then draws them */
//@ func_001E9A80 0x1e9a80
void func_001E9A80(E2Scr *s) {
    E2Gnd g;
    QVec v;
    u16 k;
    u32 *q;
    func_001E7A80();
    q = PKT_SP;
    *q++ = 0x10000001;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0);
    PKT32(0x6C010001);
    D_00484300.w = 255.0f;
    vu0FTOI4Vector(PKT_SP, &D_00484300);
    PKT_SP += 4;
    func_00150080(&D_00581E90[D_0039C5C0]);
    func_00150280();
    func_00150590();
    for (k = 0; k < E2_SET->n; k++) {
        int n = E2_SET->n;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        if ((k < n ? E2_SET->f00[k] != NULL : 0) ? E2_SET->f24[k] & 2 : 0) {
            if (!e2_id61(E2_SET->f18[k])) {
                E2Mi *m = E2_SET->f00[k];
                vu0ApplyMatrix(&v, m->m1A0, &v);
                vu0ScaleVector(&v, &v, 1.0f / v.w);
                g.pos = &v;
                func_001FA780(&g);
                v.y = g.h - 1.0f;
                func_001E4920(m, &v, g.f1D);
                func_001E8020(k, g.f1D);
                if (E2_SET->f24[k] & 0x10) {
                    func_001E86F0(k);
                }
                if (!(E2_SET->f24[k] & 4) && !(E2_SET->f24[k] & 8)) {
                    func_0014F880(m, (QVec *)&D_00582660, &g.f30, &v, D_0039C5C8);
                    func_001E8290(k, (QVec *)&D_00582660, &g.f30, &v, D_0039C5C8);
                }
            }
        }
    }
    func_00150330(&D_00581E90[D_0039C5C0]);
    for (k = 0; k < E2_SET->n; k++) {
        if (E2_VALID(k) ? E2_SET->f24[k] & 2 : 0) {
            if (!e2_id61(E2_SET->f18[k])) {
                E2Mi *m;
                int fr;
                int id;
                int last;
                func_001504B0(D_0039C4F4[E2_SET->f18[k]].f99);
                id = E2_SET->f18[k];
                fr = func_001F8190(E2_SET->f20[k]);
                last = D_0051F8A0[id].f1A - 1;
                fr = fr < last ? fr : last;
                m = E2_SET->f00[k];
                if (e2_valid(k) ? E2_SET->f18[k] == 60 : 0) {
                    func_001E8540(k);
                } else {
                    func_001E8640(k, m, (void *)fr, 0x80);
                    if (E2_SET->f24[k] & 0x10) {
                        func_001504B0(0);
                        func_001E8840(k, (void *)fr);
                        func_001504B0(100);
                    }
                }
                q = PKT_SP;
                *q++ = 0x10000000;
                *q++ = 0;
                PKT_SP = q;
                PKT32(0x13000000);
                PKT32(0);
            }
        }
    }
    func_001E3970();
}

/* the side's models off: clear the "used" bit and the f1E8 / f160 word of every model and of
   every part in both part tables (the event's end) */
//@ func_001EA080 0x1EA080
void func_001EA080(void) {
    u16 k;
    u16 i;
    u8 j;
    for (k = 0; k < E2_SET->n; k++) {
        if (E2_VALID(k)) {
            E2Mi *m = E2_SET->f00[k];
            m->used = 0;
            m->f1E8 = 0;
            for (j = 0; j < 2; j++) {
                E2_SET->f1C[k] = j;
                for (i = 0; i < E2_TBL(k)->n; i++) {
                    E2TEnt *e = &E2_TBL(k)->p[i];
                    if (e2_hase(k, i, e)) {
                        if (e->fC) {
                            E2Mi *p = e->f0;
                            p->f1E8 = 0;
                            p->used = 0;
                        } else {
                            ModelInst *p = (ModelInst *)e->f0;
                            p->f160 = 0;
                            p->used = 0;
                        }
                    }
                }
            }
        }
    }
    func_001E3090();
    func_001973E0();
}

/* run the current command's handler of table D_00369090 (13 opcodes) */
//@ func_001EA2D0 0x1EA2D0
void func_001EA2D0(E2Scr *s) {
    int op = s->f08[5];
    if (op < 0xD) {
        E2Cmd f = D_00369090[op];
        if (f) {
            f(s);
        }
    }
}

/* the same with table D_003690D0 (8 opcodes) */
//@ func_001EA320 0x1EA320
void func_001EA320(E2Scr *s) {
    int op = s->f08[5];
    if (op < 8) {
        E2Cmd f = D_003690D0[op];
        if (f) {
            f(s);
        }
    }
}
