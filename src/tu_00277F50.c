/* tu_00277F50: written from scratch as a staging file (batch 230). The file map's rows
   tu_00277F50 (0x277F50-0x278980, 13 functions) and tu_00278980 (0x278980-0x278E50, 3
   functions) as one file: func_00278750 sets a battle entry's command script (the tables
   at 0x38BCF8, the row's .rodata) and runs it at once through func_00278BB0, the script
   step of the second row; the second row has no data of its own. Boundary:
   docs/notes/batch230.md, "Unit boundary: tu_00277F50".

   Helpers on a character's battle entry (D_004E5BE0.e[o->f178], types.h Obj4F5940; here
   the view T277E): the musou gauge unit and level (func_00277F70 / func_00277FD0 /
   func_00277F50 / func_00278060), two float tables (func_002780C0 / func_002780E0), the
   "troops low" test (func_00278100) and the voice ids built on it (func_00278190 /
   func_00278290), two action timing tests (func_00278310 / func_00278360), the per-frame
   pass over the 143 characters (func_002785B0), and the command scripts of the battle
   entries (func_00278750 sets one, func_00278BB0 runs it to the next wait; func_00278A30
   the condition commands, func_00278980 the distance test to the target entry).

   Data used:
     .data   0x36C7E0-0x36C820  the float tables D_0036C7E0 / D_0036C7F0 and the voice id
                                table D_0036C800 (5 u16 per kind) - extern here
     .rodata 0x38BCF8-0x38C0B0  the 39 command scripts (u32 words, 16-aligned each) - extern
     .rodata 0x38C0B0-0x38C14C  the jump table of func_00278750 (from C)
     .bss    0x4E5BE0, 0x4DEAB0, 0x484350, 0x4E2F70, 0x4C7838, 0x4C45E8 (other units') */

#include "common.h"
#include "macros.h"         /* MIN, SPR */
#include "types.h"          /* Chara, Mov, Act, Atk, D_004E5BE0, D_004DEAB0, D_00484350, D_004E2F70, GameState */
#include "vu0.h"            /* vu0Distance2XZ, vu0SubVector, vu0InnerProduct */

/* ---- types ---- */

/* an enum boolean: a test stored in it is materialised before the branch */
typedef enum { T277_FALSE, T277_TRUE } T277Bool;

/* the life / musou block of a battle entry (+0x80; tu_0020A1F0.c's T20ALife,
   tu_0016B1C0.c's T16BE80) */
typedef struct {
    s16 f0;             /* 0x80 troops max */
    s16 f2;             /* 0x82 troops */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou gauge unit */
    s16 f8;             /* 0x88 musou gauge */
} T277Life;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct T277E {
    struct T277E *f00;  /* 0x00 */
    struct T277E *f04;  /* 0x04 */
    struct T277E *f08;  /* 0x08 the entry it targets */
    struct T277E *f0C;  /* 0x0C */
    void *f10;          /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x6C - 0x18];
    const u32 *f6C;     /* 0x6C the command script, at the current command */
    int f70;            /* 0x70 the script number (func_00278750) */
    int f74;            /* 0x74 the character's action id when the last command ran */
    u16 f78;            /* 0x78 timer */
    u8 pad7A[6];
    T277Life f80;       /* 0x80 */
    u8 pad8A[0xB0 - 0x8A];
    u8 fB0;             /* 0xB0 */
    u8 padB1[0xBC - 0xB1];
    u32 fBC;            /* 0xBC flags */
} T277E; /* 0xC0 */

/* a character's battle entry */
#define T277_E(o) ((T277E *)&D_004E5BE0.e[(o)->f178])

/* a player record of the game state (types.h GsPlayer) with the s16 at 0x3C */
typedef struct {
    u8 pad00[0x3C];
    s16 f3C;            /* 0x3C the player's musou gauge unit */
    u8 pad3E[0x48 - 0x3E];
} T277Pl;
typedef struct {
    u8 pad[0x4340];
    T277Pl pl[2];       /* 0x4340 = GameState.pl */
} T277GS;
#define T277_GS ((T277GS *)&D_004DEAB0)

/* the motion set of a character (Chara.f110; tu_00151020.c's MotSet / Mot20 / Anm20) */
typedef struct {
    u8 pad[8];
    int f8;             /* 0x08 number of frames */
} T277AnmHdr;
typedef struct {
    T277AnmHdr *f00;
    u8 pad[0x1C];
} T277Anm;
typedef struct {
    u8 pad0[2];
    u16 f02;            /* 0x02 animation index */
    u8 pad4[0x18];
    u32 f1C;            /* 0x1C flags (0x40000000, 0x80000000: animation table) */
} T277Mot;
typedef struct {
    u8 pad0[8];
    T277Mot *f08;       /* 0x08 one record per action id */
    u8 pad0C[0x10];
    u8 f1C;             /* 0x1C character id */
} T277MotSet;
typedef struct {
    T277Anm *f00;
    u8 pad04[0x4C];
    T277Anm *f50;
    u8 pad54[0xD0 - 0x54];
} T277AnmSet;

/* ---- data (all extern) ---- */

extern f32 D_0036C7E0[4];           /* .data */
extern f32 D_0036C7F0[4];           /* .data */
extern u16 D_0036C800[][5];         /* .data voice ids, 5 per kind (labels D_0036C800 .. 808) */
extern T277Anm *D_004C7838[];       /* .bss the common animations (tu_00151020.c) */
extern T277AnmSet D_004C45E8[];     /* .bss one per character (tu_00151020.c) */

/* the command scripts (.rodata, u32 words; the jump table follows them) */
extern const u32 D_0038BCF8[];
extern const u32 D_0038BD10[];
extern const u32 D_0038BD20[];
extern const u32 D_0038BD40[];
extern const u32 D_0038BD60[];
extern const u32 D_0038BD80[];
extern const u32 D_0038BDA0[];
extern const u32 D_0038BDC8[];
extern const u32 D_0038BDE0[];
extern const u32 D_0038BDF0[];
extern const u32 D_0038BE10[];
extern const u32 D_0038BE30[];
extern const u32 D_0038BE50[];
extern const u32 D_0038BE70[];
extern const u32 D_0038BE80[];
extern const u32 D_0038BE90[];
extern const u32 D_0038BEB0[];
extern const u32 D_0038BED0[];
extern const u32 D_0038BEE0[];
extern const u32 D_0038BF00[];
extern const u32 D_0038BF20[];
extern const u32 D_0038BF40[];
extern const u32 D_0038BF50[];
extern const u32 D_0038BF60[];
extern const u32 D_0038BF70[];
extern const u32 D_0038BF80[];
extern const u32 D_0038BF90[];
extern const u32 D_0038BFA0[];
extern const u32 D_0038BFB0[];
extern const u32 D_0038BFD0[];
extern const u32 D_0038BFF0[];
extern const u32 D_0038C010[];
extern const u32 D_0038C030[];
extern const u32 D_0038C050[];
extern const u32 D_0038C060[];
extern const u32 D_0038C070[];
extern const u32 D_0038C080[];
extern const u32 D_0038C090[];
extern const u32 D_0038C0A0[];

/* ---- functions of other units ---- */

void func_00152990(Chara *o);               /* tu_00151020.c */
void func_001D36F0(Chara *c);               /* tu_001D34B0 (asm) */
void func_0020D840(T277E *e, int k);        /* tu_0020A1F0 (asm, parked) */
void func_0020D890(T277E *e);               /* tu_0020A1F0.c */
void func_0020D930(T277E *e);               /* tu_0020A1F0.c */
void func_0020D9B0(T277E *e, u32 m);        /* tu_0020A1F0.c */
void func_0020D9E0(T277E *e, u32 m);        /* tu_0020A1F0.c */

/* ---- prototypes ---- */

int func_00277F50(Chara *o);
int func_00277F70(Chara *o);
int func_00277FD0(Chara *o);
int func_00278060(Chara *c);
f32 func_002780C0(int k);
f32 func_002780E0(int k);
int func_00278100(Chara *o);
u16 func_00278190(Chara *o);
int func_00278290(Chara *o);
int func_00278310(Chara *o);
int func_00278360(Chara *o, f32 x);
void func_002785B0(void);
void func_00278750(T277E *e, int k);
static int func_00278A30(T277E *e, u32 cmd);
int func_00278BB0(T277E *e);

/* ---- functions ---- */

/* o's musou level is above 0 */
//@ func_00277F50 0x277F50
int func_00277F50(Chara *o)
{
    return func_00277FD0(o) > 0;
}

/* the musou gauge unit of o: a player's from the game state, else its entry's */
//@ func_00277F70 0x277F70
int func_00277F70(Chara *o)
{
    T277Life *l = &T277_E(o)->f80;

    if (o->f14E < 2) {
        return T277_GS->pl[o->f14E].f3C;
    }
    return l->f6;
}

/* the musou level of o: the gauge in gauge units (d an int: an s16 local is re-extended) */
//@ func_00277FD0 0x277FD0
int func_00277FD0(Chara *o)
{
    T277Life *l = &T277_E(o)->f80;
    int d;

    if (o->f14E < 2) {
        d = T277_GS->pl[o->f14E].f3C;
    } else {
        d = l->f6;
    }
    if (d <= 0) {
        return 0;
    }
    return l->f8 / d;
}

/* c's musou gauge holds at least one unit */
//@ func_00278060 0x278060
int func_00278060(Chara *c)
{
    s16 n = T277_E(c)->f80.f8;

    return n >= func_00277F70(c);
}

//@ func_002780C0 0x2780C0
f32 func_002780C0(int k)
{
    return D_0036C7E0[k];
}

//@ func_002780E0 0x2780E0
f32 func_002780E0(int k)
{
    return D_0036C7F0[k];
}

/* o's troops are low: under a quarter of the maximum (at most 50). `> 1` keeps the first
   compare in $at (`>= 2` gives a value compare); the second test through the enum boolean is
   the original's materialised `slt v0; beqz` */
//@ func_00278100 0x278100
int func_00278100(Chara *o)
{
    T277E *e = T277_E(o);
    T277Life *l;
    T277Bool low;

    if (e->fB0 > 1) {
        return 1;
    }
    l = &e->f80;
    low = l->f2 < MIN(l->f0 / 4, 50);
    if (low) {
        return 1;
    }
    return 0;
}

/* the voice id of o's kind for its state (the kind an int local read once) */
//@ func_00278190 0x278190
u16 func_00278190(Chara *o)
{
    int r = func_00278100(o);
    int k = o->f182;

    if (o->m.f30->f18 & 0x8000000) {
        if (r) {
            return D_0036C800[k][4];
        }
        return D_0036C800[k][3];
    }
    if (o->b19D_5) {
        return D_0036C800[k][2];
    }
    if (r) {
        return D_0036C800[k][1];
    }
    return D_0036C800[k][0];
}

/* an action id for o's state (the bit read once into an int local) */
//@ func_00278290 0x278290
int func_00278290(Chara *o)
{
    int b = o->b19F_1;

    if (o->m.f30->f18 & 0x8000000) {
        if (b) {
            return 0xC4;
        }
        return 0xC2;
    }
    if (o->b19D_5) {
        return 0xDE;
    }
    if (b) {
        return 0xDB;
    }
    return 0xC6;
}

//@ func_00278310 0x278310
int func_00278310(Chara *o)
{
    if ((o->m.f30->f1C & 0x20000) && (int)o->m.f3C >= 30) {
        return 1;
    }
    return 0;
}

/* o's action is at its end (within x frames of its switch frame) */
//@ func_00278360 0x278360
int func_00278360(Chara *o, f32 x)
{
    Act *a = o->m.f30;
    Atk *k = a->f14;
    T277E *e = T277_E(o);
    f32 t = o->m.f3C;

    if ((a->f18 & 0x400000) || a->f00 == 0xD4 || a->f00 == 0xD5) {
        if (e->f80.f8 <= 0) {
            if (a->f00 == 0xD4 || a->f00 == 0xD5) {
                if (!((f32)k->f22 < t) && !(t + x <= (f32)k->f22)) {
                    return 1;
                }
            } else if (k != NULL) {
                int n;

                if (k && (k->f28 & 0x800000)) {
                    n = k->f06;
                } else {
                    T277MotSet *s = (T277MotSet *)o->f110;
                    T277Mot *m = &s->f08[a->f00];
                    T277Anm *p;

                    if (m->f1C & 0x40000000) {
                        p = &D_004C7838[0][m->f02];
                    } else if (m->f1C & 0x80000000) {
                        p = &D_004C45E8[s->f1C].f50[m->f02];
                    } else {
                        p = &D_004C45E8[s->f1C].f00[m->f02];
                    }
                    n = p->f00->f8 - 1;
                }
                if ((f32)n - 1.0f <= t) {
                    return 1;
                }
            } else {
                return 1;
            }
        }
    }
    if (a->f00 == 0xD5 && !((f32)k->f22 < t) && !(t + x <= (f32)k->f22)) {
        if (e->f80.f8 <= 0 || !(o->f13C & 0x20000)) {
            return 1;
        }
    }
    return 0;
}

/* once per frame: the characters in an action 0x13..0x19 or with no troops left. The entry
   before the action (registers), i before c in the for-init (the `daddu s0` between the
   `lui` / `addiu` of c) */
//@ func_002785B0 0x2785B0
void func_002785B0(void)
{
    Chara *c;
    int i;

    for (i = 0, c = D_00484350; i < 0x8F; i++, c++) {
        Act *a;
        T277E *e;

        if (!c->b198_1) {
            continue;
        }
        e = T277_E(c);
        a = c->m.f30;
        if (a->f00 == 0x13 || a->f00 == 0x14 || a->f00 == 0x15 || a->f00 == 0x16 ||
            a->f00 == 0x17 || a->f00 == 0x18 || a->f00 == 0x19) {
            if (c->f14E >= 2) {
                func_00152990(c);
            }
            continue;
        }
        if (e->f80.f2 != 0 || c->f118 >= 0x3C) {
            continue;
        }
        if (!(a->f18 & 0x8000060) && c->b19C_5) {
            func_00152990(c);
            continue;
        }
        if (!(a->f18 & 0x20) || (a->f18 & 0x800)) {
            continue;
        }
        func_001D36F0(c);
        c->b19C_2 = 1;
        c->b19C_3 = 0;
        *(s16 *)&c->pad12C[0] = 0x20;
        *(s16 *)&c->pad12C[2] = 0x20;
        if (c->f14E < 2) {
            D_004E2F70[0] |= 0x20000000;
        }
    }
}

/* set battle entry e's command script k and run it to its first wait */
//@ func_00278750 0x278750
void func_00278750(T277E *e, int k)
{
    const u32 *p;

    switch (k) {
    case 0: p = D_0038BCF8; break;
    case 1: p = D_0038BD10; break;
    case 2: p = D_0038BD20; break;
    case 3: p = D_0038BD40; break;
    case 4: p = D_0038BD60; break;
    case 5: p = D_0038BD80; break;
    case 6: p = D_0038BDA0; break;
    case 7: p = D_0038BDC8; break;
    case 8: p = D_0038BDE0; break;
    case 9: p = D_0038BDF0; break;
    case 10: p = D_0038BE10; break;
    case 11: p = D_0038BE30; break;
    case 12: p = D_0038BE50; break;
    case 13: p = D_0038BE70; break;
    case 14: p = D_0038BE80; break;
    case 15: p = D_0038BE90; break;
    case 16: p = D_0038BEB0; break;
    case 17: p = D_0038BED0; break;
    case 18: p = D_0038BEE0; break;
    case 19: p = D_0038BF00; break;
    case 20: p = D_0038BF20; break;
    case 21: p = D_0038BF40; break;
    case 22: p = D_0038BF50; break;
    case 23: p = D_0038BF60; break;
    case 24: p = D_0038BF70; break;
    case 25: p = D_0038BF80; break;
    case 26: p = D_0038BF90; break;
    case 27: p = D_0038BFA0; break;
    case 28: p = D_0038BFB0; break;
    case 29: p = D_0038BFD0; break;
    case 30: p = D_0038BFF0; break;
    case 31: p = D_0038C010; break;
    case 32: p = D_0038C030; break;
    case 33: p = D_0038C050; break;
    case 34: p = D_0038C060; break;
    case 35: p = D_0038C070; break;
    case 36: p = D_0038C080; break;
    case 37: p = D_0038C090; break;
    case 38: p = D_0038C0A0; break;
    default: return;
    }
    e->f6C = p;
    e->f70 = k;
    e->fBC |= 0x4000;
    func_00278BB0(e);
}

/* the target entry of e is (far = 1: at least / far = 0: at most) r away (x / z). Static:
   its caller keeps e in a0 across the call. The NULL test through the enum boolean */
//@ func_00278980 0x278980
static int func_00278980(T277E *e, int far, f32 r)
{
    T277Bool has = e->f08 != NULL;

    if (has) {
        f32 rr = r * r;
        f32 d = vu0Distance2XZ(&e->f14->f90, &e->f08->f14->f90);

        if (far) {
            return d >= rr;
        }
        return d <= rr;
    }
    return 1;
}

/* a condition command of a script: 1 = met. 0x80005: the call's result returned as is
   when nonzero (`bnez v0` to the end), the dot test returned directly */
//@ func_00278A30 0x278A30
static int func_00278A30(T277E *e, u32 cmd)
{
    Chara *c = e->f14;
    int r;

    switch (cmd & ~0x800000) {
    case 0x80001:
        if (c->m.b9C_1) {
            return c->m.f44 <= 0.0f;
        }
        return 0;
    case 0x80002:
        return func_00278980(e, 1, 500.0f);
    case 0x80003:
        return func_00278980(e, 1, 200.0f);
    case 0x80004:
        return func_00278980(e, 1, 150.0f);
    case 0x80005:
        r = func_00278980(e, 0, 150.0f);
        if (r == 0) {
            QVec d;

            vu0SubVector(&d, &e->f08->f14->f90, &e->f14->f90);
            return vu0InnerProduct(&e->f14->f70, &d) < 0.0f;
        }
        return r;
    default:
        return 1;
    }
    return 1;
}

/* run e's script from the current command: 0 = ended, 1 = waiting. The script number
   test is a switch (`== 0x1E || == 0x1F` gives a range test), its block and the 0x80005
   call an if / else-if before one `return 1`; the action id an int local compared second */
//@ func_00278BB0 0x278BB0
int func_00278BB0(T277E *e)
{
    u32 cmd = *e->f6C;
    Chara *c;

    if (cmd & 0x80000000) {
        return 0;
    }
    if (cmd & 0x80000) {
        if (func_00278A30(e, cmd)) {
            e->f6C++;
            return func_00278BB0(e);
        }
        if (cmd & 0x80007) {
            switch (e->f70) {
            case 0x1E:
            case 0x1F:
                return 0;
            }
        } else if (cmd & 0x80005) {
            func_0020D890(e);
        }
        return 1;
    }
    c = e->f14;
    if (!(cmd & 0x800000)) {
        int id = c->m.f30->f00;

        if (e->f74 == id) {
            return 1;
        }
    }
    if (cmd & 0x100000) {
        switch (cmd & ~0x800000) {
        case 0x100001:
            func_0020D840(e, 0x100020);
            break;
        case 0x100002:
            func_0020D930(e);
            break;
        case 0x100003:
            func_0020D840(e, 0x40000);
            break;
        case 0x100004:
            func_0020D840(e, 0x10);
            break;
        }
    } else {
        if (cmd & 0x40000) {
            c->f13C = 0;
            vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
        }
        if (cmd & 0x200000) {
            e->fBC |= 0x100000;
        } else {
            e->fBC &= ~0x100000;
        }
        if (cmd & 0x10000) {
            func_0020D890(e);
        }
        if ((cmd & 0x20000) && (cmd & 0x7FFF)) {
            func_0020D9E0(e, cmd & 0x7FFF);
        }
        if (cmd & 0x400000) {
            func_0020D9B0(e, 0x1000000);
        }
    }
    e->f6C++;
    e->f74 = c->m.f30->f00;
    e->f78 = 120;
    return 1;
}
