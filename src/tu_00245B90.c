/* tu_00245B90 (batch 162 from scratch, promoted in batch 164). The file map's row
   0x245B90-0x248460 (25 functions); boundary: docs/notes/batch162.md, "Unit boundary".

   The battle's message commands: sc_ctrl.c's func_00182040 runs a script request p (u8 *:
   p[0] flags, p[2] the command slot) through func_002481A0, which clears the message text
   of the window block D_004C90A0 and switches on the command word of slot p[2]
   (D_004C7840 + 0x1CF0, 8-byte records {op, a[3]}). Commands 1..20 build one message each:
   a line of a character's message file (D_004C7874[chara], 34 files), of the shared files
   D_004C786C / D_004C7870 / D_004C78FC[] / D_004C7940 (all loaded by sc_ctrl.c), formatted
   with names (func_0019D020) and numbers, tagged with the speaker (the sc_ubase record
   index and its id byte), and shown with func_0023BAE0. The window block's word layout is
   T245Msg (sc_ctrl.c's Sc4C90A0 / ScMsgW). The helpers at the top are static: their callers
   keep t7 / t8 / t9 across the calls (func_00245D00, func_00245E10).

   Status: all 25 MATCH in C (func_00247240 since batch 164: its three early exits are one
   `||` chain; func_00247FA0 last, batch 313).

   Data: .rodata 0x389BE0-0x389C88 from this C: "A %s", "a %s", jtbl_00389BF0 (switch of
   func_00247760), "" (func_002481A0's static const char[16]: 8-aligned at 0x389C20, a bare
   "" literal is 4-aligned) and jtbl_00389C30 (switch of func_002481A0). The tables before them,
   D_00389970 (int [26][4]) and D_00389B10 (int [26][2]), stay extern (game data, only read).
   .data D_0036C328 (5 u16 ids, the template of func_00246FF0's local) stays extern. Every
   other object is owned elsewhere (sc_ctrl.c's .bss block 0x4C7840.., the game state). */

#include "common.h"
#include "types.h"          /* Unit88, Rec6C, Big4E5BE0 D_004E5BE0, GameState D_004DEAB0, D_004E2F70, D_0039C4A8, func_00120820, func_00120C98 */
#include "macros.h"         /* SPR */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "tu_0021DBE0.h"    /* func_0021E060 */
#include "tu_0031DDD0.h"    /* func_0031E600 / func_0031E7F0 (batch 245) */
#include "tu_0023BAE0.h"    /* func_0023BAE0 (batch 253) */

/* ---- types ---- */

/* an x / z pair (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T245XZ;

/* the sc_ubase record a unit points to (Unit88.info; UBaseRec, 0x2C) */
typedef struct {
    u16 f0;             /* 0x00 name parts (func_0019D020) */
    u16 f2;             /* 0x02 */
    u8 f4;              /* 0x04 rank (compared between two officers) */
    u8 chara;           /* 0x05 character: index of its message file, < 0x22 */
    u8 f6;              /* 0x06 id */
    u8 pad07[0x2C - 7];
} T245Info; /* 0x2C */

/* the message window block D_004C90A0 (sc_ctrl.c's Sc4C90A0 / ScMsgW) */
typedef struct {
    u8 pad000[8];
    u8 buf[0x100];      /* 0x008 the text */
    int f108;           /* 0x108 set by func_0023BC70 (first digit of the line) */
    int f10C;           /* 0x10C (second digit) */
    int f110;           /* 0x110 (-1) */
    int f114;           /* 0x114 speaker: sc_ubase record index */
    int f118;           /* 0x118 */
    int f11C;           /* 0x11C speaker id (T245Info.f6) */
    int f120;           /* 0x120 */
    int f124;           /* 0x124 */
    int f128;           /* 0x128 */
    u16 f12C;           /* 0x12C name parts */
    u16 f12E;           /* 0x12E */
    int f130;           /* 0x130 */
    int f134;           /* 0x134 */
    f32 f138;           /* 0x138 x */
    f32 f13C;           /* 0x13C z */
    int f140;           /* 0x140 */
    int f144;           /* 0x144 */
    u8 pad148[4];
    int f14C;           /* 0x14C */
} T245Msg; /* 0x150 */

/* a command slot: D_004C7840 + 0x1CF0 + 8 * p[2] */
typedef struct {
    u16 op;             /* 0..0x14; 0x15 when done */
    u16 a[3];
} T245Cmd;
typedef struct {
    u8 pad[0x1CF0];
    T245Cmd cmd[1];     /* 0x1CF0 (= 0x4C9530) */
} T245Blk;

/* the unit's boolean (tu_002413E0.c's T241Bool): set by if / else it is materialised with
   branches (func_002466B0's coin flip); a compare assigned to it stays a value
   (`xori; sltu; beqz`, func_00247760's link test), where an int local is folded into the branch */
typedef enum { T245_FALSE, T245_TRUE } T245Bool;

/* five ids (func_00246FF0's local, copied from .data) */
typedef struct {
    u16 v[5];
} T245Ids;

/* ---- data (all extern) ---- */

extern T245Blk D_004C7840;      /* sc_ctrl.c's work block (ScBlk there) */
extern T245Msg D_004C90A0;      /* the message window block */
extern u8 *D_004C786C[];        /* .bss (sc_ctrl.c's block): message files */
extern u8 *D_004C7870[];
extern u8 *D_004C7874[];        /* [0x22] one per character */
extern u8 *D_004C78FC[];        /* [17] by func_00245B90 */
extern u8 *D_004C7940[];
extern int D_004C7944[];        /* the id of the last speaker of func_00247B60 */
extern u8 D_004CA8C8[];         /* sc_ctrl.c flag bytes (func_00187540) */
extern u8 D_004CA8CA[];
extern int D_004FC4E8[];        /* .bss (tu_001BF8E0: the tail of D_004E5BE0) */
extern u8 D_004E2FBE[];         /* .bss: the name id of each kind (ScenePreBattle.c) */
extern char *D_0037FE40[];      /* .rodata string table (another unit's) */
extern int D_00389970[26][4];   /* .rodata ids per character */
extern int D_00389B10[26][2];   /* .rodata ids per character */
extern T245Ids D_0036C328;      /* .data */

/* ---- functions of other units ---- */

/* func_0023BAE0 (show the message): tu_0023BAE0.h (batch 253) */
void func_0023BC70(T245Msg *w, u8 *out, u8 *src);        /* tu_0023BAE0.c: read a line (its own view of the block) */
void func_00182810(T245XZ *p);                           /* sc_ctrl.c (ScPt8 * there) */
void func_0030B0B0(T245XZ *p, u8 *s);                    /* tu_0030B0B0 */
void func_001F8580(T245XZ *p, f32 *x, f32 *z);           /* tu_001F6F20 (T1F6XZ * there; asm) */
Unit88 *func_001BF9C0(int a);                            /* tu_001BF8E0: a random unit */
void func_0021E100(u8 *e, u16 *out);                     /* tu_0021DBE0.c */

/* ---- helpers ---- */

#define T245_INFO(u) ((T245Info *)(u)->info)
#define T245_POS(u) ((T245XZ *)(((u)->flags & 0x20000) ? (u)->f30 : (u)->f28))
/* unit k through a cast view: the member offset stays in the load (`lw 8(base)`) where
   &D_004E5BE0.unit[k] folds it into %lo */
#define T245_UNIT(k) (&((Unit88 *)&D_004E5BE0)[k])
#define T245_LINK(u) (*(u16 *)((u8 *)(u) + 0x4A))

/* line k of a message file: the file starts with a count, then one offset per line */
static inline u8 *t245_msg(u8 *f, int k) {
    int *t = (int *)f + 1;
    return f + t[k];
}

/* the game's LCG on the scratchpad seed (tu_001D5740.c's form) */
static inline u32 t245_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* the same roll without the 16-bit mask (a coin flip `srl 16; andi 1`) */
static inline u32 t245_roll(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;
}

/* sc_ctrl.c's sc_unit_ok: active and none of 0xC40002 */
static inline int t245_unit_ok(Unit88 *u) {
    int r = 0;
    if (u->flags & 1) {
        int z = !((u->flags & 0xC40002) != 0);
        if (z) {
            r = 1;
        }
    }
    return r;
}

/* line k of character ch's message file, unless the messages are off */
static inline int t245_say(T245Msg *w, u8 *buf, int ch, int k) {
    int r;
    if (D_004CA8C8[0]) {
        r = 0;
    } else {
        func_0023BC70(w, buf, t245_msg(D_004C7874[ch], k));
        r = 1;
    }
    return r;
}

/* the speaker of the message */
static inline void t245_speaker(T245Msg *w, T245Info *r, int a, int b) {
    w->f14C = 1;
    w->f114 = (UBaseRec *)r - D_004C7850[0];
    w->f11C = r->f6;
    w->f120 = a;
    w->f118 = b;
    w->f124 = 0;
}

/* ---- functions ---- */

//@ func_00245B90 0x245b90
static int func_00245B90(T245Info *r) {
    switch (r->chara) {
    case 6:
        return 0;
    case 0xC:
        return 1;
    case 0x1A:
        return 2;
    case 0x1B:
        return 3;
    case 0x1C:
        return 4;
    case 0x1D:
        return 5;
    case 0x1E:
        return 6;
    case 0x1F:
        return 7;
    case 0x20:
        return 8;
    case 0x21:
        return 9;
    case 0x24:
        return 0xA;
    case 0x25:
        return 0xB;
    case 0x26:
        return 0xC;
    case 0x27:
        return 0xD;
    case 0x28:
        return 0xE;
    case 0x29:
        return 0xF;
    case 0x2A:
        return 0x10;
    }
    return 0xD;
}

//@ func_00245D00 0x245d00
static int func_00245D00(int *k, T245Info *a, T245Info *b) {
    u32 i;
    u32 c;
    u32 id;
    if (D_004CA8CA[0]) {
        return 0;
    }
    c = a->f6;
    id = b->f6;
    if (c < 0x1A) {
        for (i = 0; i < 4; i++) {
            if (id == D_00389970[c][i]) {
                *k += i * 3;
                return 1;
            }
            if (c == 7 && i == 0) {
                switch (id) {
                case 5:
                case 6:
                case 0xA:
                case 0xF:
                case 0x15:
                case 0x17:
                    *k += i * 3;
                    return 1;
                }
            }
        }
    }
    return 0;
}

//@ func_00245E10 0x245e10
static Unit88 *func_00245E10(int pl, Unit88 *u) {
    int ch;
    u32 j;
    if (D_004CA8CA[0]) {
        return NULL;
    }
    ch = ((GameState *)&D_004DEAB0)->pl[pl].chara;
    if (u != NULL) {
        u32 id = T245_INFO(u)->f6;
        for (j = 0; j < 2; j++) {
            if (id == D_00389B10[ch][j]) {
                return u;
            }
        }
    } else {
        u32 r = t245_roll() & 1;
        for (j = 0; j < 2; j++) {
            int id = D_00389B10[ch][(r + j) & 1];
            if (id != 0x1A) {
                u32 n;
                Rec6C *g;
                for (g = &D_004E5BE0.grp[4], n = 4; n < 0x70; n++, g++) {
                    if (g->flags & 1) {
                        Unit88 *l = g->u[0];
                        if (t245_unit_ok(l) && !(l->flags & 4) && !l->f79 && id == T245_INFO(l)->f6) {
                            return l;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

//@ func_00245FB0 0x245fb0
static int func_00245FB0(u8 *p, u16 *a) {
    Unit88 *u;
    if (D_0039C4A8 && a[1] == D_004FC4E8[0]) {
        return 0;
    }
    u = &D_004E5BE0.unit[a[1]];
    if (!(u->flags & 1)) {
        return 1;
    }
    if (!func_0031E600(a[0], a[1])) {
        return 1;
    }
    if (!(u->flags & 6)) {
        return 1;
    }
    p[0] |= 0x10;
    return 1;
}

//@ func_00246080 0x246080
static void func_00246080(u8 *p, u16 *a) {
    Unit88 *u = &D_004E5BE0.unit[a[1]];
    if (t245_unit_ok(u) && !(u->flags & 4)) {
        int k = a[0];
        int s = u->f79;
        T245Info *r = T245_INFO(u);
        int fl = u->flags & 0x200;
        if (func_0031E7F0(k, (TddRec *)r, T245_POS(u), s, fl)) {
            p[0] |= 0x10;
        }
    }
}

//@ func_00246150 0x246150
static void func_00246150(u8 *p, T245Msg *w, u8 *buf) {
    u8 name[0x100];
    u8 fmt[0x100];
    func_0023BC70(w, fmt, t245_msg(D_004C786C[0], 0x13));
    func_0019D020((char *)name, T245_INFO(&D_004E5BE0.unit[0])->f0, T245_INFO(&D_004E5BE0.unit[0])->f2);
    func_00120820(buf, (char *)fmt, name);
    w->f14C = 0;
    w->f134 = 1;
    func_0023BAE0(p, w->f108, 0);
}

//@ func_002461F0 0x2461f0
static void func_002461F0(u8 *p, T245Msg *w, u8 *buf) {
    func_0023BC70(w, buf, t245_msg(D_004C786C[0], 0x12));
    w->f14C = 0;
    w->f134 = 1;
    func_0023BAE0(p, w->f108, 0);
}

//@ func_00246260 0x246260
static void func_00246260(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    Unit88 *u = &D_004E5BE0.unit[a[0]];
    T245Info *r;
    u32 ch;
    if (t245_unit_ok(u) && !(u->flags & 4) && u->f79) {
        r = T245_INFO(u);
        ch = r->chara;
        if (ch < 0x22) {
            if (t245_say(w, buf, ch, t245_rand() % 3 + 11)) {
                t245_speaker(w, r, 0, 1);
                func_0023BAE0(p, w->f110, 1);
            }
        }
    }
}

//@ func_002463F0 0x2463f0
static void func_002463F0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    Unit88 *u = &D_004E5BE0.unit[a[1]];
    T245Info *r;
    T245Info *o;
    u32 ch;
    int k;
    if (t245_unit_ok(u) && !(u->flags & 4) && !u->f79) {
        r = T245_INFO(u);
        o = T245_INFO(T245_UNIT(a[0]));
        ch = r->chara;
        if (ch < 0x22) {
            if (func_00245E10(a[0], u)) {
                k = 0x10;
                func_00245D00(&k, r, o);
            } else if (r->f4 < o->f4) {
                k = 9;
            } else {
                k = 0xA;
            }
            if (t245_say(w, buf, ch, k)) {
                t245_speaker(w, r, 1, 0);
                func_0023BAE0(p, w->f110, 1);
            }
        }
    }
}

//@ func_002465E0 0x2465e0
static void func_002465E0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    Unit88 *u;
    func_0023BC70(w, buf, t245_msg(D_004C7940[0], 0));
    u = &D_004E5BE0.unit[a[0]];
    func_00182810(T245_POS(u));
    w->f14C = 1;
    w->f114 = 0x1E4;
    w->f11C = D_004C7850[0][0x1E4].f06;
    w->f120 = 0;
    w->f118 = 0;
    w->f124 = 0;
    func_0023BAE0(p, w->f110, 1);
}

//@ func_002466B0 0x2466b0
static void func_002466B0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245Info *r = T245_INFO(T245_UNIT(a[0]));
    int n = func_00245B90(r);
    T245Bool c;
    if (!(t245_roll() & 1)) {
        c = T245_FALSE;
    } else {
        c = T245_TRUE;
    }
    func_0023BC70(w, buf, t245_msg(D_004C78FC[n], c));
    t245_speaker(w, r, 3, 0);
    func_0023BAE0(p, w->f110, 1);
}

//@ func_002467D0 0x2467d0
static void func_002467D0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    u8 name[0x100];
    u8 fmt[0x100];
    Unit88 *u;
    func_0023BC70(w, fmt, t245_msg(D_004C786C[0], 5));
    u = &D_004E5BE0.unit[a[0]];
    func_0019D020((char *)name, T245_INFO(u)->f0, T245_INFO(u)->f2);
    func_00120820(buf, (char *)fmt, name);
    pt = *T245_POS(u);
    func_00182810(&pt);
    func_0030B0B0(&pt, buf);
    w->f14C = 0;
    w->f134 = 1;
    func_0023BAE0(p, w->f108, 0);
}

//@ func_002468D0 0x2468d0
static void func_002468D0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    int k;
    Unit88 *u = &D_004E5BE0.unit[a[0]];
    T245Info *r = T245_INFO(u);
    if ((int)a[1] % 1000 < 100) {
        if (D_004E2F70[0] & 4) {
            k = 1;
        } else {
            Unit88 *o = func_00245E10(a[0], NULL);
            if (o) {
                T245Info *n = T245_INFO(o);
                k = 0xE;
                func_00245D00(&k, n, r);
                r = n;
            } else {
                o = func_001BF9C0(0);
                if (o && u != o) {
                    k = 2;
                    r = T245_INFO(o);
                    u = o;
                } else {
                    k = 1;
                }
            }
        }
    } else {
        k = 3;
    }
    if (r->chara < 0x22u) {
        if (t245_say(w, buf, r->chara, k)) {
            if (!(u->f84 & 0x8000)) {
                func_00182810(T245_POS(u));
            }
            t245_speaker(w, r, 1, 0);
            func_0023BAE0(p, w->f110, 1);
        }
    }
}

//@ func_00246AE0 0x246ae0
static void func_00246AE0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    u8 name[0x100];
    u8 fmt[0x100];
    Unit88 *u = &D_004E5BE0.unit[a[0]];
    T245Info *r = T245_INFO(u);
    func_0023BC70(w, fmt, t245_msg(D_004C786C[0], 6));
    func_0019D020((char *)name, r->f0, r->f2);
    func_00120820(buf, (char *)fmt, name, (int)a[1] / 100 * 100);
    func_00182810(T245_POS(u));
    w->f14C = 0;
    w->f134 = 0;
    func_0023BAE0(p, w->f108, 0);
}

//@ func_00246C10 0x246c10
static void func_00246C10(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    T245XZ q;
    u8 name[0x100];
    u8 fmt[0x100];
    Unit88 *u = &D_004E5BE0.unit[a[0]];
    u32 side;
    int k;
    u16 n0;
    u16 n1;
    int v;
    if (t245_unit_ok(u)) {
        side = u->f79;
        switch (side) {
        case 0:
            k = 0x11;
            break;
        case 1:
            k = 0x12;
            break;
        case 2:
            k = 0x13;
            break;
        default:
            return;
        }
        func_0023BC70(w, fmt, t245_msg(D_004C7870[0], k));
        n0 = T245_INFO(u)->f0;
        n1 = T245_INFO(u)->f2;
        func_0019D020((char *)name, n0, n1);
        v = (int)a[1] / 50 * 50;
        func_00120820(buf, (char *)fmt, name, v);
        if (u->f84 & 0x8000) {
            pt.x = -1.0f;
            pt.z = -1.0f;
            *(u64 *)&q = *(u64 *)&pt;
        } else {
            pt = *T245_POS(u);
            func_001F8580(&pt, &q.x, &q.z);
        }
        w->f128 = 5;
        w->f12C = n0;
        w->f12E = n1;
        w->f130 = side;
        w->f120 = 1;
        w->f138 = q.x;
        w->f13C = q.z;
        w->f144 = v;
        func_0030B0B0(&pt, buf);
        w->f14C = 3;
        func_0023BAE0(p, 0, 3);
    }
}

//@ func_00246E50 0x246e50
static void func_00246E50(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    Unit88 *u = &D_004E5BE0.unit[a[0]];
    T245Info *r;
    if (t245_unit_ok(u) && !(u->flags & 4) && !u->f79) {
        r = T245_INFO(u);
        if (r->chara < 0x22u) {
            if (t245_say(w, buf, r->chara, 8)) {
                if (!(u->f84 & 0x8000)) {
                    func_00182810(T245_POS(u));
                }
                t245_speaker(w, r, 3, 0);
                func_0023BAE0(p, w->f110, 1);
            }
        }
    }
}

//@ func_00246FF0 0x246ff0
static int func_00246FF0(u16 id) {
    T245Ids t = *(T245Ids *)&D_0036C328;
    u32 i;
    for (i = 0; i < 5; i++) {
        if (id == t.v[i]) {
            return 1;
        }
    }
    return 0;
}

//@ func_00247060 0x247060
static void func_00247060(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    u8 name[0x100];
    u8 fmt[0x100];
    Unit88 *u = &D_004E5BE0.unit[a[0]];
    T245Info *r;
    u16 n0;
    if (t245_unit_ok(u) && !(u->flags & 4) && !u->f79) {
        r = T245_INFO(u);
        if (u->f84 & 0x8000) {
            pt.x = -1.0f;
            pt.z = -1.0f;
        } else {
            pt = *T245_POS(u);
        }
        if (a[1]) {
            func_0023BC70(w, buf, t245_msg(D_004C786C[0], 3));
        } else {
            func_0023BC70(w, fmt, t245_msg(D_004C786C[0], 4));
            n0 = r->f0;
            func_0019D020((char *)name, n0, r->f2);
            func_00120820(buf, (char *)fmt, name);
            if (func_00246FF0(n0)) {
                func_00120820(fmt, "A %s", buf);
                func_00120C98(buf, fmt);
            }
        }
        if (!(u->f84 & 0x8000)) {
            func_00182810(&pt);
        }
        func_0030B0B0(&pt, buf);
        w->f14C = 0;
        w->f134 = 0;
        func_0023BAE0(p, w->f108, 0);
    }
}

//@ func_00247240 0x247240
static void func_00247240(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    T245XZ q;
    u8 name[0x100];
    u8 fmt[0x100];
    Rec6C *g = &D_004E5BE0.grp[a[0]];
    Unit88 *u;
    T245Info *r;
    u32 side;
    int k;
    u16 n0;
    u16 n1;
    if (!(g->flags & 1) || (u = g->u[0]) == NULL || !t245_unit_ok(u)) {
        return;
    }
    r = T245_INFO(u);
    side = u->f79;
    switch (side) {
    case 0:
        k = a[1] ? 0xA : 0xD;
        break;
    case 1:
        k = a[1] ? 0xB : 0xE;
        break;
    case 2:
        k = a[1] ? 0xC : 0xF;
        break;
    default:
        return;
    }
    func_0023BC70(w, fmt, t245_msg(D_004C7870[0], k));
    n0 = r->f0;
    n1 = r->f2;
    func_0019D020((char *)name, n0, n1);
    func_00120820(buf, (char *)fmt, name);
    pt = *T245_POS(u);
    w->f11C = r->f6;
    if (a[1]) {
        w->f128 = 3;
        w->f120 = 1;
    } else {
        w->f128 = 4;
        w->f120 = 3;
    }
    w->f12C = n0;
    w->f12E = n1;
    w->f130 = side;
    if (u->f84 & 0x8000) {
        pt.x = -1.0f;
        pt.z = -1.0f;
        *(u64 *)&q = *(u64 *)&pt;
    } else {
        func_001F8580(&pt, &q.x, &q.z);
    }
    w->f138 = q.x;
    w->f13C = q.z;
    w->f14C = 3;
    func_0030B0B0(&pt, buf);
    func_0023BAE0(p, 0, 3);
}

//@ func_002474F0 0x2474f0
static void func_002474F0(u8 *p, T245Msg *w, u16 *a) {
    w->f128 = a[1] ? 6 : 7;
    w->f140 = D_004E2FBE[a[0]];
    w->f130 = a[0];
    w->f138 = -1.0f;
    w->f13C = -1.0f;
    w->f14C = 3;
    func_0023BAE0(p, 0, 3);
}

//@ func_00247560 0x247560
static void func_00247560(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    UnitCell c;
    u8 fmt[0x100];
    int one = a[2] == 1;
    int k;
    u32 id;
    Unit88 *u;
    u8 *e;
    switch (a[2]) {
    case 0:
        k = 7;
        break;
    case 1:
        k = one ? 5 : 8;
        break;
    case 2:
        k = one ? 6 : 9;
        break;
    default:
        return;
    }
    func_0023BC70(w, fmt, t245_msg(D_004C7870[0], k));
    id = D_004E2FBE[a[2]];
    func_00120820(buf, (char *)fmt, D_0037FE40[id]);
    u = &D_004E5BE0.unit[a[0]];
    w->f128 = 0;
    w->f140 = id;
    w->f130 = a[2];
    e = func_0021E060((u8 *)&u->f40);
    if (e != NULL) {
        func_0021E100(e, &c.w);
        pt.x = 2500.0f + 5000.0f * (int)c.x;
        pt.z = 2500.0f + 5000.0f * (int)c.z;
    } else {
        pt.x = -1.0f;
        pt.z = -1.0f;
    }
    w->f138 = pt.x;
    w->f13C = pt.z;
    func_0030B0B0(&pt, buf);
    w->f14C = 3;
    func_0023BAE0(p, 0, 3);
}

//@ func_00247760 0x247760
static void func_00247760(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    u8 n1[0x100];
    u8 n2[0x100];
    u8 fmt[0x100];
    u8 tmp[0x100];
    Unit88 *u = &D_004E5BE0.unit[a[1]];
    Unit88 *o;
    T245Info *r;
    T245Info *oi;
    int t;
    int z;
    int k;
    T245Bool h;
    h = T245_LINK(u) != 0x184;
    if (h != T245_FALSE) {
        o = &D_004E5BE0.unit[T245_LINK(u)];
        t = o->flags & 0x800;
    } else {
        t = 0;
    }
    z = a[0] == 0;
    switch (u->f79) {
    case 0:
        if (t) {
            if (a[0] == 1) {
                k = 0xB;
            } else {
                k = 0xD;
            }
        } else {
            k = 0xF;
        }
        break;
    case 1:
        if (t) {
            k = z ? 7 : 0xE;
        } else {
            k = z ? 9 : 0x10;
        }
        break;
    case 2:
        if (t) {
            k = z ? 8 : 0xC;
        } else {
            k = z ? 0xA : 0x11;
        }
        break;
    default:
        return;
    }
    func_0023BC70(w, fmt, t245_msg(D_004C786C[0], k));
    r = T245_INFO(u);
    if (o->flags & 0x180) {
        T245Bool i;
        if (o->flags & 0x80) {
            i = T245_FALSE;
        } else {
            i = T245_TRUE;
        }
        o = &D_004E5BE0.unit[i];
    }
    oi = T245_INFO(o);
    func_0019D020((char *)n1, r->f0, r->f2);
    func_0019D020((char *)n2, oi->f0, oi->f2);
    switch (k) {
    case 7:
    case 8:
        if (func_00246FF0(r->f2)) {
            func_00120820(tmp, "a %s", n1);
            func_00120C98(n1, tmp);
        }
        if (func_00246FF0(oi->f2)) {
            func_00120820(tmp, "A %s", n2);
            func_00120C98(n2, tmp);
        }
        func_00120820(buf, (char *)fmt, n2, n1);
        break;
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
        if (func_00246FF0(r->f2)) {
            func_00120820(tmp, "A %s", n1);
            func_00120C98(n1, tmp);
        }
        if (func_00246FF0(oi->f2)) {
            func_00120820(tmp, "a %s", n2);
            func_00120C98(n2, tmp);
        }
        func_00120820(buf, (char *)fmt, n1, n2);
        break;
    case 9:
    case 0xA:
        func_00120820(buf, (char *)fmt, n1);
        break;
    case 0xF:
    case 0x10:
    case 0x11:
        func_00120820(buf, (char *)fmt, n1);
        if (func_00246FF0(r->f2)) {
            func_00120820(fmt, "A %s", buf);
            func_00120C98(buf, fmt);
        }
        break;
    default:
        return;
    }
    *(u64 *)&pt = *(u64 *)T245_POS(u);
    if (!(u->f84 & 0x8000)) {
        func_00182810(&pt);
    }
    func_0030B0B0(&pt, buf);
    w->f14C = 0;
    w->f134 = 0;
    func_0023BAE0(p, w->f108, 0);
}

//@ func_00247B60 0x247b60
static void func_00247B60(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    int k;
    Unit88 *me;
    Unit88 *f;
    T245Info *fi;
    u32 n;
    Rec6C *g;
    int hit;
    u32 side;
    T245Info *mi;
    if (D_004E2F70[0] & 0x4000000) {
        return;
    }
    me = &D_004E5BE0.unit[a[0]];
    f = NULL;
    hit = 0;
    mi = T245_INFO(me);
    side = me->f79;
    for (g = &D_004E5BE0.grp[4], n = 4; n < 0x70; n++, g++) {
        if (g->flags & 1) {
            Unit88 *l = g->u[0];
            if (t245_unit_ok(l) && side == l->f79 && (l->flags & 0x400) &&
                D_004C7944[0] != T245_INFO(l)->f6) {
                fi = T245_INFO(l);
                f = l;
                k = 0xF;                if (func_00245D00(&k, fi, mi) && t245_rand() % 100 < 40) {
                    hit = 1;
                    break;
                }
                if ((l->flags & 0x200) && t245_rand() % 100 < 40) {
                    break;
                }
                if ((u32)((UBaseRec *)l->info - D_004C7850[0]) < 0x28 && t245_rand() % 100 < 40) {
                    break;
                }
                if (t245_rand() % 100 < 20) {
                    break;
                }
            }
        }
    }
    if (f) {
        if (!hit) {
            k = 0xF;
            if (!func_00245D00(&k, fi, mi)) {
                if (fi->f4 < mi->f4) {
                    k = 5;
                } else {
                    k = (t245_roll() & 1) ? 6 : 7;
                }
            }
        }
        if (fi->chara < 0x22u) {
            if (t245_say(w, buf, fi->chara, k)) {
                if (!(f->f84 & 0x8000)) {
                    func_00182810(T245_POS(f));
                }
                t245_speaker(w, fi, 1, 0);
                D_004C7944[0] = fi->f6;
                func_0023BAE0(p, w->f110, 1);
            }
        }
    }
}

/* Command 1: an officer speaks, then a unit's name goes through a line of the shared file into a
   floating text at its position */
//@ func_00247FA0 0x247fa0
static void func_00247FA0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    T245Msg m;
    u8 name[0x100];
    u8 fmt[0x100];
    u8 text[0x100];
    T245Info *r = (T245Info *)&D_004C7850[0][a[0] + 0x24E];
    Unit88 *u;
    T245Bool k;
    if (r->chara < 0x22u) {
        if (t245_say(w, buf, r->chara, 0)) {
            u = &D_004E5BE0.unit[a[0]];
            func_00182810(T245_POS(u));
            u = &D_004E5BE0.unit[a[1]];
            pt = *T245_POS(u);
            k = u->f79 == 1 ? T245_FALSE : T245_TRUE;
            func_0023BC70(&m, fmt, t245_msg(D_004C7870[0], k));
            func_0019D020((char *)name, T245_INFO(u)->f0, T245_INFO(u)->f2);
            func_00120820(text, (char *)fmt, name);
            func_0030B0B0(&pt, text);
            t245_speaker(w, r, 1, 0);
            func_0023BAE0(p, w->f110, 1);
        }
    }
}
static void func_00247FA0(u8 *p, T245Msg *w, u8 *buf, u16 *a);

//@ func_002481A0 0x2481a0
int func_002481A0(u8 *p) {
    T245Cmd *c = &D_004C7840.cmd[p[2]];
    /* the original's "" lies 8-aligned at 0x389C20 (16 bytes to the jump table); a bare ""
       is 4-aligned and lands at 0x389C1C, right after jtbl_00389BF0 (build 16 bytes short) */
    static const char empty[16] = "";
    T245Msg *const w = &D_004C90A0;
    u8 *buf = w->buf;
    func_00120C98(buf, empty);
    switch (c->op) {
    case 1:
        func_00247FA0(p, w, buf, c->a);
        break;
    case 2:
        func_00247B60(p, w, buf, c->a);
        break;
    case 3:
        func_00247760(p, w, buf, c->a);
        break;
    case 4:
        func_00247560(p, w, buf, c->a);
        break;
    case 5:
        func_002474F0(p, w, c->a);
        break;
    case 6:
        func_00247240(p, w, buf, c->a);
        break;
    case 7:
        func_00247060(p, w, buf, c->a);
        break;
    case 8:
        func_00246E50(p, w, buf, c->a);
        break;
    case 9:
        func_00246C10(p, w, buf, c->a);
        break;
    case 10:
        func_00246AE0(p, w, buf, c->a);
        break;
    case 11:
        func_002468D0(p, w, buf, c->a);
        break;
    case 12:
        func_002467D0(p, w, buf, c->a);
        break;
    case 13:
        func_002466B0(p, w, buf, c->a);
        break;
    case 14:
        func_002465E0(p, w, buf, c->a);
        break;
    case 15:
        func_002463F0(p, w, buf, c->a);
        break;
    case 16:
        func_00246260(p, w, buf, c->a);
        break;
    case 17:
        func_002461F0(p, w, buf);
        break;
    case 18:
        func_00246150(p, w, buf);
        break;
    case 19:
        func_00246080(p, c->a);
        break;
    case 20:
        if (!func_00245FB0(p, c->a)) {
            return 0;
        }
        break;
    }
    c->op = 0x15;
    return 1;
}
