/* tu_002105B0: written from scratch in staging (batch 248). The file map's rows tu_00210220
   (without its first function, 0x210220) and tu_002106E0: 0x2105B0-0x210B60, 15 functions
   that own the scratchpad block SPR 0x180-0x19F (no other function of the game reads it);
   boundary: docs/notes/batch248.md, "Unit boundary". The function before, func_00210220, is a
   battle-entry update (src/tu_0020A1F0.c's last function); the next one, 0x210B60, is tu_00210B60's.

   The stage's model set (tu_00196E60's func_00197A10 loads it, func_00197980 frees it):
   - func_00210A30 relocates the file b (b[0] offsets to b[1..]: three model lists and the
     shape-box list), puts the lists into SPR 0x180-0x198 and allocates the two box tables
     SPR 0x190 / 0x194; func_00210960 turns a list's sizes into pointers, func_00210890 fills
     the box tables, func_00210780 offsets every model's box by its position (func_002106E0)
     and prepares it (tu_00204B00's func_00207F70); func_002109D0 frees the box tables;
   - func_002105B0 .. func_002106B0: the readers (a model's info byte, the three model
     lists, the 12 fixed models after the count, the two box tables). */

#include "common.h"
#include "types.h"          /* func_00118BC0, D_004E2DC0 */
#include "macros.h"         /* SPR */
#include "linkdata.h"       /* func_00102D00, func_00102E90 */
#include "tu_002105B0.h"    /* this unit's functions other units call (batch 247) */

/* ---- types ---- */

/* a model record of the lists (tu_00204B00.c's T204Mdl): the box min / max at 0x50 / 0x60
   (func_002106B0 returns &f50), its position at 0x90; the header has the typedef */
struct T210Mdl {
    u8 pad00[0x50];
    f32 f50;            /* 0x50 box min x */
    f32 f54;            /* 0x54 */
    f32 f58;            /* 0x58 */
    u8 pad5C[4];
    f32 f60;            /* 0x60 box max x */
    f32 f64;            /* 0x64 */
    f32 f68;            /* 0x68 */
    u8 pad6C[0x90 - 0x6C];
    f32 f90;            /* 0x90 position x */
    f32 f94;            /* 0x94 */
    f32 f98;            /* 0x98 */
};

/* ---- functions of other units ---- */

void func_00207F70(T210Mdl *p, int flag, u16 id);  /* tu_00204B00.c (local there, T204Mdl *) */

/* ---- functions ---- */

//@ func_002105B0 0x2105b0
u8 func_002105B0(u16 id, int k) {
    return (SPR(u8 *, 0x180) + id * 16)[k];
}

//@ func_002105D0 0x2105d0
T210Mdl *func_002105D0(u16 id) {
    return SPR(T210Mdl **, 0x184)[id];
}

//@ func_002105F0 0x2105f0
T210Mdl *func_002105F0(u16 id) {
    return SPR(T210Mdl **, 0x188)[id];
}

//@ func_00210610 0x210610
T210Mdl *func_00210610(u16 id) {
    return SPR(T210Mdl **, 0x18C)[id];
}

//@ func_00210630 0x210630
T210Mdl *func_00210630(int k) {
    return SPR(T210Mdl **, 0x18C)[SPR(u16, 0x198) + k];
}

//@ func_00210650 0x210650
void *func_00210650(u16 id) {
    return SPR(void **, 0x194)[id];
}

//@ func_00210670 0x210670
u32 func_00210670(u16 id) {
    return *SPR(u8 **, 0x190)[id];
}

//@ func_00210690 0x210690
u8 *func_00210690(u16 id) {
    return SPR(u8 **, 0x190)[id] + 1;
}

//@ func_002106B0 0x2106b0
QVec *func_002106B0(u16 id) {
    T210Mdl *m = func_002105D0(id);
    if (m == NULL) {
        return NULL;
    }
    return (QVec *)&m->f50;
}

//@ func_002106E0 0x2106e0
static void func_002106E0(T210Mdl *m) {
    m->f50 = m->f50 + 100.0f * m->f90;
    m->f54 = m->f54 + -100.0f * m->f94;
    m->f58 = m->f58 + -100.0f * m->f98;
    m->f60 = m->f60 + 100.0f * m->f90;
    m->f64 = m->f64 + -100.0f * m->f94;
    m->f68 = m->f68 + -100.0f * m->f98;
}

//@ func_00210780 0x210780
static void func_00210780(void) {
    u16 i;
    T210Mdl *m;
    for (i = 0; i < SPR(u16, 0x198); i++) {
        if ((m = func_002105D0(i)) != NULL) {
            func_002106E0(m);
            func_00207F70(m, 1, i);
        }
        if ((m = func_002105F0(i)) != NULL) {
            func_002106E0(m);
            func_00207F70(m, 0, i);
        }
        if ((m = func_00210610(i)) != NULL) {
            func_002106E0(m);
            func_00207F70(m, 1, i);
        }
    }
    for (i = 0; i < 12; i++) {
        m = func_00210630(i);
        if (m) {
            func_002106E0(m);
            func_00207F70(m, 1, i);
        }
    }
}

//@ func_00210890 0x210890
static void func_00210890(u32 *p) {
    u8 **a = SPR(u8 **, 0x190);
    u8 **b = SPR(u8 **, 0x194);
    u32 n = p[0];
    u8 *d = (u8 *)(((u32)(p + 1) + n * 4 + 15) & ~15);
    u32 off = 0;
    u32 i;
    SPR(u8, 0x1A0) = 0;
    SPR(u8, 0x1A1) = 4;
    SPR(u8, 0x1B0) = 1;
    SPR(u8, 0x1B1) = 4;
    for (i = 0; i < p[0]; i++, a++, b++) {
        u32 sz = p[i + 1];
        if (sz == 0) {
            *a = (u8 *)0x700001A0;
            *b = NULL;
        } else if (sz == 0x20) {
            *a = (u8 *)0x700001B0;
            *b = d + off;
        } else {
            *a = d + off;
            *b = d + off + 0x10;
        }
        off += sz;
    }
}

//@ func_00210960 0x210960
static void func_00210960(u32 *p) {
    u32 n = p[0];
    u8 *d = (u8 *)(((u32)(p + 1) + n * 4 + 15) & ~15);
    u32 off = 0;
    u32 i;
    for (i = 0; i < p[0]; i++) {
        u32 sz = p[i + 1];
        if (sz != 0) {
            p[i + 1] = (u32)(d + off);
            off += sz;
        }
    }
}

//@ func_002109D0 0x2109d0
void func_002109D0(void) {
    if (SPR(void *, 0x194) != NULL) {
        func_00102E90(SPR(void *, 0x194));
        SPR(void *, 0x194) = NULL;
    }
    if (SPR(void *, 0x190) != NULL) {
        func_00102E90(SPR(void *, 0x190));
        SPR(void *, 0x190) = NULL;
    }
}

/* the list ends (p + 1: the entries after the count) are taken right after each call: the
   original keeps them in t3 / t2 / a1 across the static callee (proof that func_00210960 is
   static in this file) */
//@ func_00210A30 0x210a30
void func_00210A30(u8 *a, u32 *b) {
    u32 i;
    u32 *p;
    u32 *q;
    u32 *r;
    u32 *e1, *e2, *e3;
    u32 n;
    func_00118BC0((void *)0x70000180, 0x40);
    for (i = 0; i < b[0]; i++) {
        b[i + 1] += (u32)b;
    }
    p = (u32 *)b[1];
    func_00210960(p);
    e1 = p + 1;
    q = (u32 *)b[2];
    func_00210960(q);
    e2 = q + 1;
    r = (u32 *)b[3];
    func_00210960(r);
    e3 = r + 1;
    if (D_004E2DC0[0] == 2) {
        n = 2000;
    } else {
        n = p[0] * 4;
    }
    SPR(u8 *, 0x180) = a;
    SPR(u32 *, 0x184) = e1;
    SPR(u32 *, 0x188) = e2;
    SPR(u32 *, 0x18C) = e3;
    SPR(void *, 0x190) = func_00102D00(n);
    SPR(void *, 0x194) = func_00102D00(n);
    SPR(u16, 0x198) = p[0];
    func_00118BC0(SPR(void *, 0x190), n);
    func_00118BC0(SPR(void *, 0x194), n);
    func_00210780();
    func_00210890((u32 *)b[4]);
}
