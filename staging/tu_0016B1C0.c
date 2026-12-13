/* tu_0016B1C0: staging file (batch 196), written from scratch. The file map's row
   0x16B1C0-0x16B6D0 (7 functions, no data of its own); boundary: docs/notes/batch196.md,
   "Unit boundary: tu_0016B1C0".

   Small character helpers next to tu_00167600.c (the motion helpers of MotionManager.c):
   a bullet's effect ids cleared from its owner's movement block (func_0016B1C0, Bullet.c),
   the unit record flags of a character (func_0016B230 / func_0016B260: the record
   D_004E5BE0.e[o->f178] read in the folded form, its 0xB8 word), the knock-back of the
   character a grab holds (func_0016B2A0, VU0) and the musou gauge add (func_0016B370 /
   func_0016B680). */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, D_004E5BE0, D_004DEAB0, func_0016B230, func_00277F70 */
#include "macros.h"         /* MIN, MAX */
#include "vu0.h"            /* vu0SubVector, vu0Normalize */
#include "tu_00258A10.h"    /* func_0025C710, func_0025C780 */
#include "tu_002E9440.h"    /* func_002EB0E0 */

/* ---- types ---- */

/* Bullet.c's Bullet: the effect id at 0x94 (read lhu) */
typedef struct {
    u8 pad00[0x94];
    u16 f94;            /* 0x94 */
} T16BBul;

/* the movement block of a character (types.h Mov, Chara + 0x1E0) with the id at 0x78 */
typedef struct {
    u8 pad00[0x78];
    s16 f78;            /* 0x258 */
    u8 pad7A[6];
    s16 f80[6];         /* 0x260 effect ids, -1 = free (types.h Mov.f80) */
} T16BMov;

/* a unit block record D_004E5BE0.e[] (Obj4F5940, 0xC0) as func_0016B370 reads it: the musou
   gauge at 0x86 / 0x88 (ItemModel.c's ImE80 f6 / f8) */
typedef struct {
    s16 f0;             /* 0x80 troops max */
    s16 f2;             /* 0x82 */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou max */
    s16 f8;             /* 0x88 musou */
} T16BE80;
typedef struct {
    u8 pad00[0x10];
    u8 f10;             /* 0xA8 */
} T16BSub;
typedef struct {
    u8 pad00[0x80];
    T16BE80 f80;        /* 0x80 */
    u8 pad8A[0x98 - 0x8A];
    T16BSub f98;        /* 0x98 */
    u8 padA9[0xB8 - 0xA9];
    u32 fB8;            /* 0xB8 */
} T16BObj;
/* the unfolded view of tu_00167600.c's T167E */
#define T16BE(p) ((T16BObj *)&D_004E5BE0.e[(p)->f178])
/* the folded view: the 0xB8 word of the record */
#define T16B_B8(p) (*(u32 *)&D_004E5BE0.e[(p)->f178].data[0xB8])

/* a character with its byte at 0x1BC (types.h has it in a pad): the musou fraction in
   sixteenths. It must be a direct member of the object the parameter points to: a cast view
   (`((u8 *)o)[0x1BC]`, `((View *)o)->f1BC`, a local view pointer) keeps the byte's address in
   a register (87-89%). At the promotion this can become a Chara member (types.h: `u8 pad1BB;
   u8 f1BC;`) and the parameter `Chara *` - same code (checked with a header copy). */
typedef union {
    Chara c;
    struct {
        u8 pad000[0x1BC];
        u8 f1BC;        /* 0x1BC */
    } x;
} T16BCh;

/* ---- functions of other units ---- */

s16 func_0019D650(int c, int k);        /* tu_0019D310 (asm): a character's stat bonus */

/* ---- prototypes ---- */

void func_0016B1C0(Chara *o, T16BBul *b);
int func_0016B210(Chara *o);
int func_0016B260(Chara *o);
void func_0016B2A0(Chara *o);
int func_0016B370(T16BCh *o, f32 f);
int func_0016B680(Chara *o, f32 f);

/* ---- functions ---- */

/* bullet b is gone: clear its effect id from o's movement block */
//@ func_0016B1C0 0x16B1C0
void func_0016B1C0(Chara *o, T16BBul *b)
{
    T16BMov *m = (T16BMov *)&o->m;
    int i;

    if (b->f94 == m->f78) {
        m->f78 = -1;
    }
    for (i = 0; i < 6; i++) {
        if (b->f94 == m->f80[i]) {
            m->f80[i] = -1;
        }
    }
}

//@ func_0016B210 0x16B210
int func_0016B210(Chara *o)
{
    return !(o->m.f30->f18 & 0x40000860);
}

/* o's unit record has flag 0x200 (a player's) */
//@ func_0016B230 0x16B230
int func_0016B230(Chara *o)
{
    return T16B_B8(o) & 0x200;
}

//@ func_0016B260 0x16B260
int func_0016B260(Chara *o)
{
    return (T16B_B8(o) & 2) != 0;
}

/* the character o holds is thrown away from o: its knock-back direction (flat). The two
   tests as one `||` (two `if`s: 92.2%, the original's `beqz; nop; b` for the second) */
//@ func_0016B2A0 0x16B2A0
void func_0016B2A0(Chara *o)
{
    Chara *p = (Chara *)o->f140;
    Mov *m;

    if (p == NULL || p->b19D_1) {
        return;
    }
    p->b19D_1 = 1;
    m = &p->m;
    vu0SubVector(&m->v10, &p->f90, &o->f90);
    m->v10.y = 0.0f;
    vu0Normalize(&m->v10, &m->v10);
    if (m->f30->f18 & 0x20) {
        m->f44 = 5.0f;
        m->f4C = 5.0f;
    } else {
        m->f4C = 120.0f;
    }
}

/* the full-gauge test of func_0016B370 (ItemModel.c's func_002560E0 in another form): from
   the old to the new value a step of the player's gauge unit d was crossed - the sound,
   0x23B when the step is the last one. Its s16 parameters re-extend `old` before the
   division, as the original does (as plain code: 88-89%) */
static inline void t16b_snd(s16 n, s16 old, s16 mx, Chara *o)
{
    s16 d = func_00277F70(o);

    if (n >= d) {
        func_0025C710(o);
    }
    if (n / d != old / d) {
        func_002EB0E0(o->f14E, (n / d == mx / d) ? 0x23B : 0x248);
    }
}

/* musou gauge + f (times 1 + the item factor / 10 and, for a player, the stat bonus 8): the
   fraction is kept in sixteenths at o's 0x1BC; the gauge unit's sound; returns 1 when full.
   What decided it (batch 196): `old` an int read before mx, the integer part i its own s16
   and the sum before the fraction, the fraction product as its own statement `r = r * 16.0f`
   (one expression puts the constant first), in the if `n++` before the mask, the byte a
   direct member (see T16BCh), the game state through the cast view. */
//@ func_0016B370 0x16B370
int func_0016B370(T16BCh *o, f32 f)
{
    T16BObj *e;
    T16BE80 *s;
    T16BSub *q;
    s16 mx;
    int old;
    s16 n;
    s16 i;
    f32 k;
    f32 v;

    if (o->c.b19C_7) {
        return 0;
    }
    e = T16BE(&o->c);
    s = &e->f80;
    q = &e->f98;
    if (e->fB8 & 2) {
        return 0;
    }
    old = s->f8;
    mx = s->f6;
    k = 1.0f + 0.1f * (f32)(u32)q->f10;
    if (o->c.f14E < 2) {
        k *= 1.0f + 0.01f * (f32)func_0019D650(((GameState *)&D_004DEAB0)->pl[o->c.f14E].chara, 8);
    }
    v = f * k;
    i = (s16)v;
    n = old + i;
    {
        f32 r = v - (f32)i;

        r = r * 16.0f;
        o->x.f1BC += (u8)(int)r;
    }
    if (o->x.f1BC >= 16) {
        n++;
        o->x.f1BC &= 0xF;
    }
    n = MIN(mx, n);
    s->f8 = MAX(MIN(s->f6, n), 0);
    if (o->c.f14E < 2) {
        t16b_snd(n, old, mx, &o->c);
    }
    return n == mx;
}

//@ func_0016B680 0x16B680
int func_0016B680(Chara *o, f32 f)
{
    int r = func_0016B370((T16BCh *)o, f);

    if (r) {
        func_0025C780(o);
    }
    return r;
}
