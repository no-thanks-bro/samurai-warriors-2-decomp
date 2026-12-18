/* tu_00181970: written from scratch as a staging file (batch 260). The file map's row
   tu_00181970 (0x181970-0x181EC0, 6 functions), the last row before sc_ctrl.c. Boundary:
   docs/notes/batch260.md, "Unit boundary: tu_00181970" (perhaps one file with the row before
   it, tu_00181470, the entries' per-frame update).

   The battle entries D_004E5BE0.e (0x8F of 0xC0 bytes, types.h Obj4F5940; tu_001BF8E0.c's
   T1BFE, tu_0020A1F0.c's T20AE): take a free one (func_00181970: entries 4..0x79, the search
   starting where the last one ended, D_004FC488), give one back (func_00181A00: its sound /
   escort state and its character), the load and the save of the first four (the players'
   and their guards': position, direction, life block, the block at 0x98 and the two flag
   words), the end (empty) and the start (clear the entries, each gets its character
   D_00484350[k] and the character its index). Called by tu_001BF8E0.c in the order groups,
   units (tu_00180FF0), entries; func_00181A00 also by sc_ctrl.c and tu_0020A1F0.c. No data. */

#include "common.h"
#include "types.h"          /* Chara D_00484350, Big4E5BE0 D_004E5BE0, QVec,
                               func_00118E30 / func_00118BC0 */

/* ---- types ---- */

/* a unit slot (types.h Unit88), what this file reads */
typedef struct {
    u8 pad00[0x80];
    u32 flags;          /* 0x80 bit 0: used */
    u32 f84;            /* 0x84 */
} T181U; /* 0x88 */

/* a battle entry (0xC0; tu_001BF8E0.c's T1BFE), what this file reads */
typedef struct T181E {
    u8 pad00[0x10];
    T181U *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x80 - 0x18];
    u8 f80[0x18];       /* 0x80 the life block */
    u8 f98[0x20];       /* 0x98 */
    u32 fB8;            /* 0xB8 flags: bit 0 used, 0x8000 the escort */
    u32 fBC;            /* 0xBC flags */
} T181E; /* 0xC0 */

#define T181_E(k)   ((T181E *)&D_004E5BE0.e[k])

/* ---- other units ---- */

extern T181E D_004F5940[];      /* = D_004E5BE0.e (a second symbol; tu_001BF8E0.c) */
extern u32 D_004FC488[];        /* .bss: the entry the next search starts with */
extern u32 D_004FC48C[];        /* .bss (tu_001BF8E0.c, tu_0020A1F0.c) */

void func_0020DA00(T181E *e);           /* tu_0020A1F0.c (T20AE *): the escort's end */
void func_002EAD90(u32 obj);            /* tu_002E9440.c: D_005C5E20[obj].f1A4 = 0xFF */
void func_00165A90(Chara *c);           /* tu_001652F0 */
void func_001659F0(Chara *o, QVec *p);  /* tu_001652F0 */

/* ---- this unit ---- */

/* a free entry (4..0x79) marked used, NULL when there is none (i declared before k: the
   two swap t0 / t1 the other way) */
//@ func_00181970 0x181970
T181E *func_00181970(void)
{
    T181E *r;
    u32 i;
    u32 k;
    T181E *e;

    r = NULL;
    k = D_004FC488[0];
    for (i = 4; i < 0x7A; i++) {
        e = T181_E(k);
        if (!(e->fB8 & 1)) {
            e->fB8 |= 1;
            r = e;
            break;
        }
        if (k < 0x79) {
            k++;
        } else {
            k = 4;
        }
    }
    D_004FC488[0] = k;
    return r;
}

/* give an entry back */
//@ func_00181A00 0x181A00
void func_00181A00(T181E *e)
{
    if (e->fB8 & 0x8000) {
        func_0020DA00(e);
    } else {
        func_002EAD90(e - D_004F5940);
    }
    func_00165A90(e->f14);
    e->fBC = 0;
    e->fB8 = 0;
}

/* load the first four entries from the save block at src; returns the end of the block. A
   character whose unit is used and not in one of the states 0xC40002 is put at the saved
   position with the saved direction. The test as one `&&` value (the original's
   materialised `sltu; xori`; nested ifs setting ok: 93.2%) */
//@ func_00181A80 0x181A80
u8 *func_00181A80(u8 *src)
{
    u32 i;
    T181E *e;
    QVec pos;
    QVec rot;
    int ok;
    Chara *c;
    f32 y;

    for (i = 0, e = D_004F5940; i < 4; i++, e++) {
        if (e->fB8 & 1) {
            func_00118E30(&pos, src, 0x10);
            func_00118E30(&rot, src + 0x10, 0x10);
            func_00118E30(e->f80, src + 0x20, 0x18);
            func_00118E30(e->f98, src + 0x38, 0x20);
            func_00118E30(&e->fB8, src + 0x58, 4);
            func_00118E30(&e->fBC, src + 0x5C, 4);
            src += 0x60;
            ok = (e->f10->flags & 1) && !(e->f10->flags & 0xC40002);
            if (ok) {
                c = e->f14;
                func_001659F0(c, &pos);
                y = rot.y;
                c->m.f58 = y;
                c->m.b9C_0 = 0;
                c->f50.y = y;
            }
            e->fBC &= ~2;
        } else {
            src += 0x60;
        }
    }
    return src;
}

/* save the first four entries into the save block at dst; returns the end of the block */
//@ func_00181BE0 0x181BE0
u8 *func_00181BE0(u8 *dst)
{
    u32 i;
    T181E *e;

    for (i = 0, e = D_004F5940; i < 4; i++, e++) {
        if (e->fB8 & 1) {
            func_00118E30(dst, &e->f14->f90, 0x10);
            func_00118E30(dst + 0x10, &e->f14->f50, 0x10);
            func_00118E30(dst + 0x20, e->f80, 0x18);
            func_00118E30(dst + 0x38, e->f98, 0x20);
            func_00118E30(dst + 0x58, &e->fB8, 4);
            func_00118E30(dst + 0x5C, &e->fBC, 4);
            dst += 0x60;
        } else {
            dst += 0x60;
        }
    }
    return dst;
}

/* the entries' end */
//@ func_00181CC0 0x181CC0
void func_00181CC0(void)
{
}

/* the entries' start. The character through a pointer c, stored into the entry before
   its index is set (the other order: 59.8%; the index stores through D_00484350[i]: the
   unrolled loop's remainder folds f178 into the address, 46.5%) */
//@ func_00181CD0 0x181CD0
void func_00181CD0(void)
{
    u32 i;
    Chara *c;

    func_00118BC0(D_004F5940, 0x6B40);
    for (i = 0; i < 0x8F; i++) {
        c = &D_00484350[i];
        T181_E(i)->f14 = c;
        c->f178 = i;
    }
    D_004FC488[0] = 4;
    D_004FC48C[0] = 0;
}
