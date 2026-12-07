/* tu_002488C0: 0x2488C0-0x24A2C0 (20 functions). Written in staging (batch 122), promoted in batch 121.
   A character's attack-element effects: one record per character (D_0059AB28[143], index =
   the character's slot c->f14E / its D_00484350 index) holds the flag word of the last update
   (f08), the effect objects this unit started for each element slot (f1C[13], effect.c's
   FxLists), the FxLists effects effect.c registers on the character (f50[8], free count n50)
   and the tu_00221B50 objects registered on it (fC[4], free count nC).
   - func_0024A0A0 (tu_00151020's func_0015AEF0): the update. It reads the two element codes
     of the current attack (Atk.f12 bits -> the codes of D_0036C340, 0x2E = none) and calls
     the element groups whose bits are set now or were set at the last update: 0x1F
     func_00248900, 0x3E0 func_00249090, 0x33C00 func_002493A0, 0xCC000 func_002496C0,
     0x1F00000 func_00248C30;
   - func_00249960 starts / stops one effect slot by its bit; func_00249A30 starts a
     tu_00221B50 object once; func_00249AD0 stops slot k (fade out through effect.c's list
     when the character has room, else end);
   - func_00249C70 (effect.c 0x1C6AB0) clears every record; func_00249FE0 (tu_001652F0)
     ends everything of one character; func_00249D30 / func_00249D60 / func_00249E00 (effect.c)
     and func_00249EB0 / func_00249F50 (tu_00221B50) are the room test / add / remove of the
     two registered lists. */

#include "common.h"
#include "types.h"          /* Chara, D_00484350, QVec, D_004E2F70, func_00169350 */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "effect.h"         /* func_001CEF70, func_001CE7B0 */

/* ---- types ---- */

/* effect.c's FxLists (0x110) as this unit sees it */
typedef struct {
    u8 pad00[0x24];
    int f24;            /* 0x24 effect id (0xF0: tu_0025A2A0's func_0025CBC0 on removal) */
    u8 pad28[0xC];
    u32 f34;            /* 0x34 flags: 1 / 2 cleared, 0x800 set = fade out */
    u32 f38;            /* 0x38 flags: 8 = end */
    u8 pad3C[0xF8 - 0x3C];
    u8 bF8;             /* 0xF8 sub index (effect.c: the low byte of fF8) */
    u8 padF9[3];
    int fFC;            /* 0xFC */
} T24Fx;

/* a tu_00221B50 object registered on a character (func_00249EB0) */
typedef struct {
    u8 pad00[0x10];
    int f10;            /* 0x10 id */
    u8 pad14[0x4C - 0x14];
    int f4C;            /* 0x4C element code */
} T24Obj;

/* D_0059AB28[143]: one per character (0x70) */
typedef struct {
    int n50;            /* 0x00 free entries of f50 (8) */
    int nC;             /* 0x04 free entries of fC (4) */
    u32 f08;            /* 0x08 flag word of the last func_0024A0A0 */
    T24Obj *fC[4];      /* 0x0C */
    T24Fx *f1C[13];     /* 0x1C effects started here, by slot */
    T24Fx *f50[8];      /* 0x50 effects effect.c registered (func_00249D60) */
} T24Rec;

/* Atk.f12: the attack's element bits (12 bits -> D_0036C340) */
typedef struct { u8 pad00[0x12]; u16 f12; } T24Atk;
/* Chara + 0x450: 10 records of 0x30, f28 = a tu_00210B60 trail (Weapon.c's WpTrail) */
typedef struct { u8 pad00[0x28]; void *f28; u8 pad2C[4]; } T24Trail;
typedef struct { u8 pad000[0x450]; T24Trail f450[10]; } T24Ch;
#define T24_B18B(c) (((u8 *)(c))[0x18B])

/* ---- data ---- */
extern T24Rec D_0059AB28[143];  /* .bss 0x59AB28 (effect.c, tu_00151020, tu_0024A2C0 read it) */
extern int D_0036C340[12];      /* .data: element code of each Atk.f12 bit */

/* ---- other units ---- */
int func_0016B230(Chara *o);                    /* tu_0016B1C0 (asm) */
int func_001CEFA0(int id, Chara *o, int b, int c);   /* effect.c */
int func_001CF3D0(int k, QVec *x);              /* effect.c (asm) */
int func_00223040(int id, Chara *c, u8 k);      /* tu_00221B50 (asm) */
void func_00223250(T24Obj *o);                  /* tu_00221B50 (asm) */
void func_0025BF70(void);                       /* tu_0025A2A0 (asm) */
void func_0025C4B0(Chara *c);                   /* tu_0025A2A0 (asm) */
void func_0025CBC0(u8 k, u8 b);                 /* tu_0025A2A0 (asm) */
void func_002111B0(void *t);                    /* tu_00210B60 (asm; Weapon.c WpTrail *) */

/* ---- this unit ---- */
int func_00249960(int id, Chara *c, u8 k, T24Rec *r, int slot, u32 f, u32 m, u32 fl, int skip);
int func_00249A30(int id, Chara *c, T24Rec *r, u32 f, u32 m, u8 k);
void func_00249AD0(Chara *c, T24Rec *r, int slot);
void func_00249B90(T24Rec *r);
void func_00249BD0(T24Rec *r);
void func_00249C10(T24Rec *r);
int func_00249D30(u8 k);
void func_00249D60(u8 k, T24Fx *l);
void func_00248900(Chara *c, T24Rec *r, u32 f, u8 k0, u8 k1);
void func_00248C30(Chara *c, T24Rec *r, u32 f, u8 *k);
void func_00249090(Chara *c, T24Rec *r, u32 f);
void func_002493A0(Chara *c, T24Rec *r, u32 f);
void func_002496C0(Chara *c, T24Rec *r, u32 f);

//@ func_002488C0 0x2488C0
void func_002488C0(u8 *p) {
    if (*p == 0x14) {
        *p = 0x12;
    } else if (*p == 0x15) {
        *p = 0x13;
    }
}

/* the 0x1F group (k0 / k1 = the attack's two element codes, address taken: stack bytes).
   MWCC emits a sparse switch's compare chain in REVERSE source order of the case labels and
   the bodies in source order (orig compares 0xF, 0x11, 6, 5). `t = a == 0 && b == 0; if (!t)`
   is the materialised `xor; sltiu 1` test (an `if (!(a == 0 && b == 0))` branches). */
//@ func_00248900 0x248900
void func_00248900(Chara *c, T24Rec *r, u32 f, u8 k0, u8 k1) {
    u32 fl;
    int h;
    int skip;
    int t;
    fl = func_0016B230(c) ? 0x200 : 0;
    switch (c->f118) {
    case 5:
    case 6:
    case 0x11:
        if (k0 == 0x15) {
            k0 = 0x14;
        } else if (k1 == 0x15) {
            k1 = 0x14;
        }
        break;
    case 0xF:
        if (k0 == 0x14) {
            k0 = 0x15;
        } else if (k1 == 0x14) {
            k1 = 0x15;
        }
        break;
    }
    func_002488C0(&k0);
    func_002488C0(&k1);
    if (k0 == 0x2E) {
        k0 = 0x12;
    }
    h = func_001CF3D0(5, &c->f40);
    fl |= 8;
    skip = !h;
    func_00249960(0x27, c, k0, r, 2, f, 2, fl, skip);
    func_00249960(0xB, c, k0, r, 3, f, 0x10, fl, skip);
    func_00249960(0xB, c, k1, r, 4, f, 0x10, fl, skip);
    t = r->f1C[3] == NULL && r->f1C[4] == NULL;
    if (!t) {
        h = 0;
    }
    skip = !h;
    func_00249960(0x33, c, k0, r, 3, f, 4, fl, skip);
    func_00249960(0x33, c, k1, r, 4, f, 4, fl, skip);
    t = r->f1C[3] == NULL && r->f1C[4] == NULL;
    if (!t) {
        h = 0;
    }
    skip = !h;
    func_00249960(0x34, c, k0, r, 3, f, 8, fl, skip);
    func_00249960(0x34, c, k1, r, 4, f, 8, fl, skip);
    func_00249960(0xA, c, k0, r, 0, f, 1, fl, skip);
    func_00249960(0xA, c, k1, r, 1, f, 1, fl, skip);
}

/* the 0x1F00000 group; k = the caller's two element codes. Both switches: labels in reverse
   order of the original's compare chain, bodies in its block order. `if (x) fl[i] = 0x200;
   else fl[i] = 0;` (the ternary gives one store after the join). */
//@ func_00248C30 0x248c30
void func_00248C30(Chara *c, T24Rec *r, u32 f, u8 *k) {
    u32 fl[2];
    u32 i;
    int done;
    int skip;
    if (k[0] == 0x2E) {
        k[0] = 0x14;
    }
    for (i = 0; i < 2; i++) {
        if (func_0016B230(c)) {
            fl[i] = 0x200;
        } else {
            fl[i] = 0;
        }
        if (k[i] == 0x14 || k[i] == 0x15) {
            switch (c->f118) {
            case 0:
            case 1:
            case 6:
            case 0xC:
            case 0xE:
            case 0x10:
            case 0x12:
            case 0x14:
                fl[i] |= 0x200000;
                break;
            case 5:
            case 0x18:
                break;
            default:
                fl[i] |= 0x100000;
                break;
            }
        }
    }
    skip = !func_001CF3D0(5, &c->f40);
    done = func_00249960(0x48, c, k[0], r, 0xB, f, 0x100000, fl[0] | 0x10, skip);
    func_00249960(0x48, c, k[1], r, 0xC, f, 0x100000, fl[1] | 0x10, skip);
    if (!done) {
        done = func_00249960(0x49, c, k[0], r, 0xB, f, 0x400000, fl[0] | 0x10, skip);
        func_00249960(0x49, c, k[1], r, 0xC, f, 0x400000, fl[1] | 0x10, skip);
    }
    if (!done) {
        done = func_00249960(0x4A, c, k[0], r, 0xB, f, 0x200000, fl[0] | 0x10, skip);
        func_00249960(0x4A, c, k[1], r, 0xC, f, 0x200000, fl[1] | 0x10, skip);
    }
    if (!done) {
        switch (c->f118) {
        case 0:
        case 1:
        case 5:
        case 6:
        case 0xB:
        case 0xE:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x16:
            if (k[0] == 0x15) {
                k[0] = 0x14;
            }
            break;
        case 0xF:
            if (k[0] == 0x14) {
                k[0] = 0x15;
            }
            break;
        case 0x14:
            if (c->m.f30->f18 & 0x8000000) {
                if (k[0] == 0x15) {
                    k[0] = 0x14;
                }
            } else if (k[0] == 0x14) {
                k[0] = 0x15;
            }
            break;
        case 0xA:
        case 0x17:
        case 0x18:
        case 0x19:
            break;
        }
        for (i = 0; i < 2; i++) {
            if (fl[i] & 0x300000) {
                func_00249A30(3, c, r, f, 0x800000, k[i]);
            } else {
                func_00249A30(2, c, r, f, 0x800000, k[i]);
            }
        }
    }
}

/* the 0x3E0 group. 0x249090 / 0x2493A0 / 0x2496C0 share one shape: the kind (or the flag
   bits) picks ids, masks, flags and SPR words, then one pair of slots is started / stopped.
   All nine s-registers are taken, so 4-5 locals live on the stack, and the DECLARATION ORDER
   lays those spill homes out: top-down in declaration order (4-byte homes and the 16-byte
   slots of multiply-defined locals alike; the QVec local first, at the top), and it also
   decides which locals get s-registers - hence the odd orders below. The three flag words
   are assigned in both arms (`flA = 0x200; flB = 0x200; flC = 0x200;` / zeros: the second and
   third come out as copies of s-reg flA and a store), not chained after one ternary.
   Here `ok = 1;` must come first in case 2 (`two` is then stored from ok's register). */
//@ func_00249090 0x249090
void func_00249090(Chara *c, T24Rec *r, u32 f) {
    u32 m1;
    u32 m0;
    int two;
    u32 flC;
    u32 flA;
    u32 flB;
    int id0;
    int id1;
    int id2;
    int spr0;
    int spr1;
    int ok;
    int on;
    if (func_0016B230(c)) {
        flA = 0x200;
        flB = 0x200;
        flC = 0x200;
    } else {
        flA = 0;
        flB = 0;
        flC = 0;
    }
    if (c->f118 == 2) {
        m1 = 0x20;
        m0 = 0x40;
        if (T24_B18B(c) > 0) {
            id0 = 0x3E;
            id1 = 0x3F;
            id2 = 0x40;
        } else {
            id0 = 0x3B;
            id1 = 0x3C;
            id2 = 0x3D;
        }
        ok = 1;
        spr1 = 0;
        spr0 = 0;
        flA |= 0x100;
        two = 1;
        flB |= 0x10100;
        flC |= 0x10110;
    } else if (c->f118 == 8) {
        id0 = 0x1E;
        m1 = 0x80;
        m0 = 0;
        spr0 = 3;
        id1 = 0x1F;
        id2 = 0x17E;
        spr1 = 0;
        ok = 1;
        two = 0;
        flB |= 0x10000;
    } else if (c->f118 == 0x15) {
        id0 = 0x41;
        ok = 1;
        m1 = 0x100;
        m0 = 0x200;
        id1 = 0x42;
        id2 = 0x17E;
        spr0 = 0;
        spr1 = 0;
        two = 1;
        flB |= 0x10000;
    } else {
        ok = 0;
    }
    if (!ok) {
        return;
    }
    if ((f & m0) && !(r->f08 & m0)) {
        func_00249AD0(c, r, 5);
        on = 1;
    } else {
        on = 0;
    }
    if (((f & m1) && !(r->f08 & m1)) || on) {
        SPR(int, 0xD60) = spr0;
        r->f1C[5] = (T24Fx *)func_001CEFA0(id0, c, 0x14, flA | 0x10001);
        if (two) {
            if (on) {
                SPR(int, 0xD60) = spr1;
                func_001CEF70(id1, c, 0x14, flB);
                if (!(D_004E2F70[0] & 2)) {
                    if (id2 != 0x17E) {
                        func_001CEF70(id2, c, 0x14, flC);
                    } else {
                        func_00223040(5, c, 0x14);
                    }
                }
            }
        } else {
            SPR(int, 0xD60) = spr1;
            r->f1C[6] = (T24Fx *)func_001CEFA0(id1, c, 0x14, flB | 1);
        }
    } else if (!(f & m1) && (r->f08 & m1)) {
        func_00249AD0(c, r, 5);
        func_00249AD0(c, r, 6);
    }
}

/* the 0x33C00 group (shape: see func_00249090); in the 0x400 / 0x1000 arms `id0 = ...` after
   `idB = ...` and in the 0x20000 arm `kA = 0x14;` last place the stack stores as the original */
//@ func_002493A0 0x2493a0
void func_002493A0(Chara *c, T24Rec *r, u32 f) {
    u32 flA;
    u32 flB;
    int sprB;
    u32 m0;
    int sprA;
    int idA;
    int id0;
    int idB;
    u32 m1;
    u32 flC;
    u8 kA;
    u8 kB;
    QVec p;
    void *a;
    if (func_0016B230(c)) {
        flA = 0x200;
        flB = 0x200;
        flC = 0x200;
    } else {
        flA = 0;
        flB = 0;
        flC = 0;
    }
    if ((f & 0x20000) || (r->f08 & 0x20000)) {
        sprA = 0;
        flA |= 0x10000;
        idA = 0xAB;
        idB = 0x17E;
        m1 = 0x20000;
        m0 = 0;
        kA = 0x14;
    } else if ((f & 0x400) || (r->f08 & 0x400)) {
        sprA = 3;
        idA = 0xC0;
        sprB = 0;
        idB = 0xC1;
        id0 = 0xBF;
        m1 = 0x400;
        m0 = 0x800;
        flA |= 8;
        flB |= 8;
        kA = 0;
        kB = 0;
    } else if ((f & 0x1000) || (r->f08 & 0x1000)) {
        sprA = 0;
        idA = 0xC3;
        sprB = 0;
        idB = 0xC4;
        id0 = 0xC2;
        m1 = 0x1000;
        m0 = 0x2000;
        flA |= 8;
        flB |= 8;
        kA = 0;
        kB = 0;
    } else if ((f & 0x10000) || (r->f08 & 0x10000)) {
        sprA = 0;
        idA = 0x9A;
        idB = 0x17E;
        m1 = 0x10000;
        m0 = 0;
        flA |= 0x8000;
        kA = 0;
    } else {
        m1 = 0;
        m0 = 0;
    }
    if ((f & m0) && !(r->f08 & m0)) {
        func_00249AD0(c, r, 7);
        func_00249AD0(c, r, 8);
        a = func_00169350(c, 7);
        vu0SubVector(&p, (u8 *)func_00169350(c, 6) + 0x30, (u8 *)a + 0x30);
        vu0ScaleVector(&p, &p, 0.5f);
        vu0AddVector(&p, &p, (u8 *)a + 0x30);
        SPR(int, 0xD60) = 0;
        func_001CE7B0(id0, &p, NULL, flC);
    }
    if ((f & m1) && !(r->f08 & m1)) {
        SPR(int, 0xD60) = sprA;
        r->f1C[7] = (T24Fx *)func_001CEFA0(idA, c, kA, flA | 1);
        if (idB != 0x17E) {
            SPR(int, 0xD60) = sprB;
            r->f1C[8] = (T24Fx *)func_001CEFA0(idB, c, kB, flB | 1);
        }
    } else if (!(f & m1) && (r->f08 & m1)) {
        func_00249AD0(c, r, 7);
        func_00249AD0(c, r, 8);
    }
}

/* the 0xCC000 group (shape: see func_00249090) */
//@ func_002496C0 0x2496c0
void func_002496C0(Chara *c, T24Rec *r, u32 f) {
    u32 flA;
    u32 flB;
    int sprB;
    u32 m0;
    u32 m1;
    int idA;
    int id0;
    int idB;
    int sprA;
    u32 flC;
    u8 kA;
    u8 kB;
    QVec p;
    void *a;
    if (func_0016B230(c)) {
        flA = 0x200;
        flB = 0x200;
        flC = 0x200;
    } else {
        flA = 0;
        flB = 0;
        flC = 0;
    }
    if ((f & 0x4000) || (r->f08 & 0x4000)) {
        idA = 0xC6;
        sprA = 0;
        idB = 0xC7;
        sprB = 0;
        id0 = 0xC5;
        m1 = 0x4000;
        m0 = 0x8000;
        flA |= 8;
        flB |= 8;
        kA = 0;
        kB = 0;
    } else if ((f & 0x40000) || (r->f08 & 0x40000)) {
        idA = 0xC9;
        sprA = 0;
        idB = 0x17E;
        m1 = 0x40000;
        id0 = 0xD0;
        m0 = 0x80000;
        flA |= 0x10;
        kA = 0;
    } else {
        m1 = 0;
        m0 = 0;
    }
    if ((f & m0) && !(r->f08 & m0)) {
        func_00249AD0(c, r, 9);
        func_00249AD0(c, r, 10);
        a = func_00169350(c, 7);
        vu0SubVector(&p, (u8 *)func_00169350(c, 6) + 0x30, (u8 *)a + 0x30);
        vu0ScaleVector(&p, &p, 0.5f);
        vu0AddVector(&p, &p, (u8 *)a + 0x30);
        SPR(int, 0xD60) = 0;
        func_001CE7B0(id0, &p, NULL, flC);
    }
    if ((f & m1) && !(r->f08 & m1)) {
        SPR(int, 0xD60) = sprA;
        r->f1C[9] = (T24Fx *)func_001CEFA0(idA, c, kA, flA | 1);
        if (idB != 0x17E) {
            SPR(int, 0xD60) = sprB;
            r->f1C[10] = (T24Fx *)func_001CEFA0(idB, c, kB, flB | 1);
        }
    } else if (!(f & m1) && (r->f08 & m1)) {
        func_00249AD0(c, r, 9);
        func_00249AD0(c, r, 10);
    }
}

/* start (bit m set now, not before) or stop (the reverse) effect slot `slot`; 1 = changed.
   `int ret = 0;` with `ret = 1` in both arms (early `return 1`s put the 0 in the epilogue) */
//@ func_00249960 0x249960
int func_00249960(int id, Chara *c, u8 k, T24Rec *r, int slot, u32 f, u32 m, u32 fl, int skip) {
    int ret = 0;
    if ((f & m) && !(r->f08 & m)) {
        if (!skip && k < 0x2E) {
            SPR(int, 0xD60) = 0;
            r->f1C[slot] = (T24Fx *)func_001CEFA0(id, c, k, fl | 1);
        }
        ret = 1;
    } else if (!(f & m) && (r->f08 & m)) {
        if (r->f1C[slot] != NULL) {
            func_00249AD0(c, r, slot);
        }
        ret = 1;
    }
    return ret;
}

/* start the tu_00221B50 object (id, k) once when bit m is newly set (ret as in func_00249960;
   k is passed on unmasked: func_00223040 takes a u8) */
//@ func_00249A30 0x249a30
int func_00249A30(int id, Chara *c, T24Rec *r, u32 f, u32 m, u8 k) {
    u32 i;
    int ret = 0;
    int ok = 1;
    if ((f & m) && !(r->f08 & m)) {
        for (i = 0; i < 4; i++) {
            if (r->fC[i] != NULL && r->fC[i]->f10 == id && r->fC[i]->f4C == k) {
                ok = 0;
            }
        }
        if (ok && k < 0x2E) {
            func_00223040(id, c, k);
        }
        ret = 1;
    }
    return ret;
}

/* stop slot `slot`: fade out through effect.c when the character has room for one more
   registered effect, else end it. The slot address as a byte offset from f1C keeps the
   original's `sll; addu v1, v1, a1` operand order (`&r->f1C[slot]` and the other forms tried
   give `addu v1, a1, v1`) */
//@ func_00249AD0 0x249ad0
void func_00249AD0(Chara *c, T24Rec *r, int slot) {
    T24Fx **p = (T24Fx **)((u8 *)r->f1C + slot * 4);
    T24Fx *e;
    if (*p != NULL) {
        if (func_00249D30(c->f14E)) {
            (*p)->fFC = 1;
            func_00249D60(c->f14E, *p);
            e = *p;
            e->f34 &= ~1;
            e->f34 &= ~2;
            (*p)->f34 |= 0x800;
            *p = NULL;
        } else if (*p != NULL) {
            (*p)->f38 |= 8;
            *p = NULL;
        }
    }
}

//@ func_00249B90 0x249B90
void func_00249B90(T24Rec *r) {
    u32 i;
    for (i = 0; i < 13; i++) {
        if (r->f1C[i] != NULL) {
            r->f1C[i]->f38 |= 8;
            r->f1C[i] = NULL;
        }
    }
}

//@ func_00249BD0 0x249BD0
void func_00249BD0(T24Rec *r) {
    u32 i;
    for (i = 0; i < 8; i++) {
        if (r->f50[i] != NULL) {
            r->f50[i]->f38 |= 8;
        }
    }
}

//@ func_00249C10 0x249C10
void func_00249C10(T24Rec *r) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (r->fC[i] != NULL) {
            func_00223250(r->fC[i]);
        }
    }
}

/* clear every record (i = 0 before r in the for-init: the original sets t0 before the %lo) */
//@ func_00249C70 0x249c70
void func_00249C70(void) {
    u32 i, j;
    T24Rec *r;
    for (i = 0, r = D_0059AB28; i < 143; i++, r++) {
        r->n50 = 8;
        r->nC = 4;
        r->f08 = 0;
        for (j = 0; j < 13; j++) {
            r->f1C[j] = NULL;
        }
        for (j = 0; j < 8; j++) {
            r->f50[j] = NULL;
        }
        for (j = 0; j < 4; j++) {
            r->fC[j] = NULL;
        }
    }
    func_0025BF70();
}

//@ func_00249D30 0x249D30
int func_00249D30(u8 k) {
    return D_0059AB28[k].n50 > 0;
}

//@ func_00249D60 0x249D60
void func_00249D60(u8 k, T24Fx *l) {
    u8 i;
    T24Rec *r;
    if (k < 143) {
        r = &D_0059AB28[k];
        for (i = 0; i < 8; i++) {
            if (r->f50[i] == NULL) {
                break;
            }
        }
        if (i < 8) {
            r->f50[i] = l;
            r->n50--;
        } else if (l != NULL) {
            l->f38 |= 8;
        }
    }
}

//@ func_00249E00 0x249E00
void func_00249E00(u8 k, T24Fx *l) {
    u8 i;
    T24Rec *r;
    if (k < 143) {
        r = &D_0059AB28[k];
        for (i = 0; i < 8; i++) {
            if (r->f50[i] == l) {
                break;
            }
        }
        if (i < 8) {
            r->f50[i] = NULL;
            r->n50++;
            if (l->f24 == 0xF0) {
                func_0025CBC0(k, l->bF8);
            }
        }
    }
}

//@ func_00249EB0 0x249EB0
void func_00249EB0(u8 k, T24Obj *o) {
    u8 i;
    T24Rec *r;
    if (k < 143) {
        r = &D_0059AB28[k];
        for (i = 0; i < 4; i++) {
            if (r->fC[i] == NULL) {
                break;
            }
        }
        if (i < 4) {
            r->fC[i] = o;
            r->nC--;
        } else {
            func_00223250(o);
        }
    }
}

//@ func_00249F50 0x249F50
void func_00249F50(u8 k, T24Obj *o) {
    u8 i;
    T24Rec *r;
    if (k < 143) {
        r = &D_0059AB28[k];
        for (i = 0; i < 4; i++) {
            if (r->fC[i] == o) {
                break;
            }
        }
        if (i < 4) {
            r->fC[i] = NULL;
            r->nC++;
        }
    }
}

/* end everything of character k (i declared first: the walking Chara pointer gets s1) */
//@ func_00249FE0 0x249fe0
void func_00249FE0(u8 k) {
    u32 i;
    T24Rec *r;
    Chara *c;
    T24Trail *t;
    if (k < 143) {
        r = &D_0059AB28[k];
        c = &D_00484350[k];
        func_00249B90(r);
        func_00249BD0(r);
        func_00249C10(r);
        r->f08 = 0;
        func_0025C4B0(c);
        for (i = 0; i < 10; i++) {
            t = &((T24Ch *)c)->f450[i];
            if (t->f28 != NULL) {
                func_002111B0(t->f28);
                t->f28 = NULL;
            }
        }
    }
}

/* the update of character k with the new flag word f (tu_00151020 func_0015AEF0). r declared
   before c (c gets s1); the table index `(int)i` of the u32 counter is not strength-reduced */
//@ func_0024A0A0 0x24a0a0
void func_0024A0A0(u8 k, u32 f) {
    T24Rec *r;
    Chara *c;
    T24Atk *a;
    u32 n, i;           /* n declared first: i gets the lower register (t1) */
    u32 old;
    u8 e[2];
    if (k < 143) {
        c = &D_00484350[k];
        if (c->f11C != 0) {
            r = &D_0059AB28[k];
            a = (T24Atk *)c->m.f30->f14;
            if (a != NULL) {
                for (i = 0, n = 0; i < 12 && n < 2; i++) {
                    if (a->f12 & (1 << i)) {
                        e[n] = D_0036C340[(int)i];
                        n++;
                    }
                }
                for (; n < 2; n++) {
                    e[n] = 0x2E;
                }
            } else {
                e[0] = 0x2E;
                e[1] = 0x2E;
            }
            old = r->f08;
            if ((f & 0x1F) || (old & 0x1F)) {
                func_00248900(c, r, f & 0x1F, e[0], e[1]);
            }
            if ((f & 0x3E0) || (old & 0x3E0)) {
                func_00249090(c, r, f & 0x3E0);
            }
            if ((f & 0x33C00) || (old & 0x33C00)) {
                func_002493A0(c, r, f & 0x33C00);
            }
            if ((f & 0xCC000) || (old & 0xCC000)) {
                func_002496C0(c, r, f & 0xCC000);
            }
            if ((f & 0x1F00000) || (old & 0x1F00000)) {
                func_00248C30(c, r, f & 0x1F00000, e);
            }
            r->f08 = f;
        }
    }
}
