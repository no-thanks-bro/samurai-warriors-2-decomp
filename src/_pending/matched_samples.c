/* Sample functions from the MWCC game area of SLUS_214.62, first guesses.
   Annotations "//@ name 0xADDR" are read by tools/mwcc_try.py. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

/* ---- s01: 0x18cea0, leaf, struct copy with shift */
typedef struct { u32 a; u32 b; } Src_18cea0;
typedef struct { u8 pad[0x58]; u32 x58; u32 x5c; } Dst_18cea0;
//@ func_0018CEA0 0x18cea0
void func_0018CEA0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x58 = s->b >> 4;
    d->x5c = s->a;
}

/* ---- s02: 0x1905a0, gp-relative pointer, != 0 */
typedef struct { u8 pad[0x56]; u8 f56; } Obj_1905a0;
extern Obj_1905a0 *D_0039C4E8;
//@ func_001905A0 0x1905a0
int func_001905A0(void) {
    return D_0039C4E8->f56 != 0;
}

/* ---- s03: 0x185e20, absolute global, == */
typedef struct { int *p; int pad[7]; } Big_4c794c;
extern Big_4c794c D_004C794C;
//@ func_00185E20 0x185e20
int func_00185E20(int x) {
    return x == *D_004C794C.p;
}

/* ---- s04: 0x17c2e0, two gp-relative byte stores */
extern u8 D_0039C4D0;
extern u8 D_0039C4D4;
//@ func_0017C2E0 0x17c2e0
void func_0017C2E0(void) {
    D_0039C4D0 = D_0039C4D4 = 0x28;
}

/* ---- s05: 0x191540, 4 args, store through 4th */
//@ func_00191540 0x191540
int func_00191540(int a, int b, int c, int *d) {
    *d = 1;
    return 0;
}

/* ---- s06: 0x191550, scratchpad writes */
//@ func_00191550 0x191550
void func_00191550(int x) {
    *(volatile int *)0x70000888 = x;
    *(volatile int *)0x7000088C = (0x18 >> x) & 1;
}

/* ---- s07: 0x178ca0, non-leaf wrapper */
extern void func_00178CC0(int);
//@ func_00178CA0 0x178ca0
void func_00178CA0(void) {
    func_00178CC0(0);
}

/* ---- s08: 0x18aee0, search loop over a global array */
typedef struct { u8 f0; u8 id; u8 pad[0x16E]; } Ent_18aee0;
extern Ent_18aee0 D_004C7970[16];
//@ func_0018AEE0 0x18aee0
Ent_18aee0 *func_0018AEE0(int id) {
    u32 i;
    Ent_18aee0 *e = D_004C7970;
    for (i = 0; i < 16; i++, e++) {
        if (id == e->id) {
            return e;
        }
    }
    return 0;
}

/* ---- s09: 0x182040, sq save of s0, call, bit clear */
extern int func_002481A0(u8 *p);
//@ func_00182040 0x182040
int func_00182040(u8 *p) {
    if (!func_002481A0(p)) {
        return 0;
    }
    *p &= ~3;
    return 1;
}

/* ---- s10: 0x18b0f0, call result used as pointer */
extern void func_00120C98(void *dst, int arg);
extern Ent_18aee0 *func_0018AEE0_u8(u8 id); /* same function, u8 prototype as seen by this caller */
//@ func_0018B0F0 0x18b0f0
void func_0018B0F0(int id, int arg) {
    Ent_18aee0 *e = func_0018AEE0_u8(id);
    if (e) {
        func_00120C98((u8 *)e + 0x70, arg);
    }
}

/* ---- s11: 0x18c890, float, R5900 mula/madd */
typedef struct { float x, y; } V2;
//@ func_0018C890 0x18c890
float func_0018C890(V2 *a, V2 *b) {
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return dx * dx + dy * dy;
}

/* ---- s12: 0x1de880, gp-relative floats */
extern float D_0039C5AC;  /* gp-0x7944 */
extern float D_0039C5A8;  /* gp-0x7948 */
extern int D_0039C5A0;    /* gp-0x7950 */
//@ func_001DE880 0x1de880
int func_001DE880(float t) {
    D_0039C5A0 = 0;
    D_0039C5AC += t;
    D_0039C5A8 += t;
    return 0;
}

/* ---- s13: 0x1f90b0, switch with jump table */
//@ func_001F90B0 0x1f90b0
int func_001F90B0(int x) {
    switch ((u8)x) {
    case 0: return 4;
    case 1: return 4;
    case 2: return 8;
    case 3: return 4;
    case 4: return 2;
    case 5: return 4;
    }
    return 4;
}

/* ---- s14: 0x2233d0, two calls, !(x & 8) */
typedef struct { int flags; int pad[15]; } Big_597ab0;
extern Big_597ab0 D_00597AB0;
extern void func_00229260(Big_597ab0 *);
extern void func_0022A880(Big_597ab0 *);
//@ func_002233D0 0x2233d0
int func_002233D0(void) {
    func_00229260(&D_00597AB0);
    func_0022A880(&D_00597AB0);
    return !(D_00597AB0.flags & 8);
}

/* ---- s15: 0x197620, loop with 2 sq saves, inline helper, break */
typedef struct { u8 pad[0x40]; u8 sub[0x29]; u8 f69; } Obj_197620;
extern Obj_197620 *D_004DEA10[32];
extern void func_00218550(void *);
inline int idle_197620(Obj_197620 *o) { return !(o->f69 & 7); }
//@ func_00197620 0x197620
void func_00197620(void) {
    Obj_197620 **pp = D_004DEA10;
    int i;
    for (i = 0; i < 32; i++, pp++) {
        if (!*pp) {
            break;
        }
        if (idle_197620(*pp)) {
            func_00218550((*pp)->sub);
        }
    }
}
/* Holdout functions: written once with the final settings, no flag tuning. */

extern void func_0034C130(void);
//@ func_002406C0 0x2406c0
void func_002406C0(void) {
    func_0034C130();
}

typedef struct { u8 pad[5]; u8 lo : 3; u8 f : 1; u8 hi : 4; u8 rest[10]; } Bits_5c1280; /* real size unknown, > 8 (not gp-relative) */
extern Bits_5c1280 D_005C1280;
//@ func_00287BF0 0x287bf0
void func_00287BF0(int x) {
    D_005C1280.f = x ? 1 : 0;
}

extern void func_002DA990(void);
extern int D_005C5420[4];
extern int D_005C4D40[4];
//@ func_002C0490 0x2c0490
void func_002C0490(void) {
    func_002DA990();
    D_005C4D40[0] = D_005C5420[0];
}

typedef struct { int a[8]; } Blk;
extern Blk D_005EBF50;
extern void func_00302C20(Blk *, int);
//@ func_00305500 0x305500
void func_00305500(int x) {
    func_00302C20(&D_005EBF50, x);
}

extern Blk D_00399280;
extern void func_00335FE0(Blk *, int, int, int);
//@ func_003367C0 0x3367c0
void func_003367C0(int a, int b, int c, int d, int e) {
    func_00335FE0(&D_00399280, a, c, e);
}
