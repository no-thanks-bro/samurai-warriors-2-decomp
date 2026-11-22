/* SecretsScene.c -- 0x1FA130-0x1FACE0 (20 functions, 0xBB0 bytes).
   Batch 2 decomp, promoted to src/; functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 20/20 MATCH (0x1FA5E0 with a per-function pragma, research1; the VU0 functions
   0x1FA780 / 0x1FA870 / 0x1FAA80 with include/vu0.h, batches 9-10).

   Data owned by this unit (every reference is inside the unit):
     .rodata 0x37BAE8 (0xF, align 8)  "SecretsScene.c" -- emitted by func_001FA130
     .bss    0x582DE0 SecretScene (0xD0)  D_00582DE0
             0x582EB0 (0x120)             D_00582EB0  } both set up by func_001D1F60(obj, 0x30)
             0x582FD0 (0x120)             D_00582FD0  }  -- unit .bss ends at 0x5830F0
   Not owned: D_0039C4A8 (int, .sbss), D_004E2F70 (u32 flags inside a big object),
              D_004C4360 (signed bitfield byte inside a big object). */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SecretsScene.h"
#include "vu0.h"

typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4s;

/* game character / unit object Chara (0x630): include/types.h */

typedef struct {
    u8 pad0[0x20];
    float f20; /* 0x20 */
    u8 pad24[0xC];
} SceneElem; /* 0x30 */

/* 0x582DE0, 0xD0 bytes; passed to the per-mode handlers func_0025xxxx */
typedef struct {
    int mode;        /* 0x00 0/1/2 = variant, 3 = idle */
    int f04;
    float dt;        /* 0x08 */
    float t0;        /* 0x0C */
    float t1;        /* 0x10 */
    float t2;        /* 0x14 */
    float tend;      /* 0x18 */
    u32 step;        /* 0x1C */
    int f20;         /* 0x20 */
    int f24;
    Chara *p28;      /* 0x28 */
    Chara *p2C;      /* 0x2C */
    void *buf;       /* 0x30 LINKDATA BNS 0x891 */
    u8 pad34[0x10];
    u8 f44;          /* 0x44 */
    u8 f45;          /* 0x45 */
    u8 pad46[0x2A];
    SceneElem e[2];  /* 0x70 */
} SecretScene;

typedef struct {
    s8 b0 : 1;
    s8 b1 : 1; /* 0x4C4360 bit 1 */
    s8 rest : 6;
    u8 pad[15];
} Flags4C4360; /* size unknown (> 8: lui-addressed) */

/* object handled by func_001FA780 */
typedef struct {
    u8 pad0[4];
    u8 f4;      /* 0x04 */
    u8 f5;      /* 0x05 */
    u8 pad6[0xA];
    Vec4s v10;  /* 0x10 */
    u8 pad20[0x10];
    Vec4s v30;  /* 0x30 */
} HitObj;

extern void func_00102380(void (*)(void));
extern void func_001CFB80(void);
extern void func_001D1F60(void *, int);
extern void func_002121D0(HitObj *);
extern float func_002126F0(void *);
extern float func_00212BE0(void *);
extern void func_0025CD50(void);
extern void func_0025DF00(SecretScene *);
extern void func_0025E020(SecretScene *);
extern void func_0025E070(SecretScene *);
extern void func_0025E580(SecretScene *);
extern void func_0025E710(SecretScene *);
extern void func_0025E810(SecretScene *);
extern void func_0025E8B0(SecretScene *);
extern void func_0025ED60(SecretScene *);
extern void func_0025ED70(SecretScene *);
extern void func_0025EFB0(SecretScene *);
extern void func_0025F040(SecretScene *);
extern void func_0025FFA0(SecretScene *);
extern float func_00341060(void *);
extern void func_00341520(HitObj *);

extern int D_0039C4A8;
extern Flags4C4360 D_004C4360;
extern SecretScene D_00582DE0;
extern u8 D_00582EB0[0x120];
extern u8 D_00582FD0[0x120];

void func_001FA470(void);

/* float minimum through the EE min.s instruction (an inline-asm helper in the original;
   MIN() / ?: compiles to c.lt + branches) */
inline float fminf_ee(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

//@ func_001FA130 0x1FA130
void func_001FA130(void) {
    D_00582DE0.buf = func_001026A0(1, 0x891, 0, 1, 0, 0, "SecretsScene.c", 11);
    func_001D1F60(D_00582EB0, 0x30);
    func_001D1F60(D_00582FD0, 0x30);
    D_00582DE0.mode = 3;
}

//@ func_001FA1A0 0x1FA1A0
void func_001FA1A0(void) {
    func_001D1F60(D_00582EB0, 0x30);
    func_001D1F60(D_00582FD0, 0x30);
}

//@ func_001FA1E0 0x1FA1E0
void func_001FA1E0(void) {
    func_00102E90(D_00582DE0.buf);
    D_00582DE0.buf = 0;
}

//@ func_001FA210 0x1FA210
void func_001FA210(Chara *a, Chara *b, int mode) {
    D_00582DE0.mode = mode;
    D_00582DE0.p28 = a;
    D_00582DE0.p2C = b;
    D_00582DE0.f44 = 0;
    if (mode == 0) {
        func_0025DF00(&D_00582DE0);
    } else if (mode == 1) {
        func_0025E710(&D_00582DE0);
    } else if (mode == 2) {
        func_0025ED70(&D_00582DE0);
    }
    D_0039C4A8 = 0;
    func_0025CD50();
    func_00102380(func_001FA470);
}

//@ func_001FA2B0 0x1FA2B0
void func_001FA2B0(void) {
    if (D_00582DE0.mode == 0) {
        func_0025E020(&D_00582DE0);
    } else if (D_00582DE0.mode == 1) {
        func_0025E810(&D_00582DE0);
    } else if (D_00582DE0.mode == 2) {
        func_0025EFB0(&D_00582DE0);
    }
    D_00582DE0.f45 = 0;
    D_00582DE0.step = 0;
    D_00582DE0.f20 = 0;
    D_00582DE0.mode = 3;
    D_004E2F70[0] &= ~0x200;
    func_00102380(func_001CFB80);
}

//@ func_001FA370 0x1FA370
int func_001FA370(float dt) {
    D_00582DE0.dt = dt;
    if (D_00582DE0.mode == 0) {
        func_0025E070(&D_00582DE0);
    } else if (D_00582DE0.mode == 1) {
        func_0025E8B0(&D_00582DE0);
    } else if (D_00582DE0.mode == 2) {
        func_0025F040(&D_00582DE0);
    }
    D_004C4360.b1 = 1;
    D_00582DE0.t2 += D_00582DE0.dt;
    D_00582DE0.t0 += D_00582DE0.dt;
    D_00582DE0.t1 += D_00582DE0.dt;
    return !(D_00582DE0.tend <= D_00582DE0.t2); /* c.le + xori, not "t2 < tend" */
}

//@ func_001FA470 0x1FA470
void func_001FA470(void) {
    if (D_00582DE0.mode == 0) {
        func_0025E580(&D_00582DE0);
    } else if (D_00582DE0.mode == 1) {
        func_0025ED60(&D_00582DE0);
    } else if (D_00582DE0.mode == 2) {
        func_0025FFA0(&D_00582DE0);
    }
}

//@ func_001FA4E0 0x1FA4E0
int func_001FA4E0(void) {
    return ((D_004E2F70[0] & 0x800000) && D_00582DE0.f45) || ((D_004E2F70[0] & 0x2000000) && D_00582DE0.f45);
}

//@ func_001FA550 0x1FA550
int func_001FA550(void) {
    return D_00582DE0.f20 == 5 || D_00582DE0.f20 == 6;
}

//@ func_001FA580 0x1FA580
int func_001FA580(void) {
    /* grouping matters: a left-nested && chain makes the first exit jump to the second test */
    return D_00582DE0.mode == 2 && (D_00582DE0.step < 5 && D_00582DE0.f20 == 8);
}

//@ func_001FA5D0 0x1FA5D0
void func_001FA5D0(void) {
    D_00582DE0.f44 = 1;
}

/* opt_rebuildconditionals (on at -O4) turns the two-armed if/else into xor+sltu; the
   original keeps the branches (bne; nop; b join; li 0 / li 1). Only for this function:
   on the command line it breaks 10 functions elsewhere (docs/notes/research1.md, pattern 6) */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_001FA5E0 0x1FA5E0
int func_001FA5E0(int id)
{
    int i;

    if (id == D_00582DE0.p28->f14E) {
        i = 0;
    } else {
        i = 1;
    }
    return D_00582DE0.step >= 6 || 0.0f < ((SecretScene *)&D_00582DE0)->e[i].f20;
}
#pragma pop

//@ func_001FA660 0x1FA660
int func_001FA660(void) {
    return D_00582DE0.mode == 2;
}

//@ func_001FA680 0x1FA680
Chara *func_001FA680(void) {
    Chara *p = 0;
    if ((D_004E2F70[0] & 0x800000) && func_001FA660() && func_001FA550()) {
        p = D_00582DE0.p2C;
        if (p && p->f14E == 0) {
            p = D_00582DE0.p28;
        }
    }
    return p;
}

//@ func_001FA700 0x1FA700
float func_001FA700(void *p) {
    float f = func_00341060(p);
    return fminf_ee(f, func_002126F0(p));
}

//@ func_001FA740 0x1FA740
float func_001FA740(void *p) {
    float f = func_00341060(p);
    return fminf_ee(f, func_00212BE0(p));
}

//@ func_001FA780 0x1FA780
void func_001FA780(HitObj *p) {
    p->f4 = 12;
    p->f5 = 0xFF;
    vu0CopyVector(&p->v10, (Vec4s *)0x700000C0);
    vu0CopyVector(&p->v30, (Vec4s *)0x70000130);
    func_00341520(p);
    p->v10.v[1] = p->v10.v[0];
    func_002121D0(p);
}

//@ func_001FA7F0 0x1FA7F0
int func_001FA7F0(Chara *p) {
    if (!p) {
        return 0;
    }
    if (p->f118 == 0x3C) {
        Chara *q = p->m.fAC;
        if (!q) {
            return 1;
        }
        if (q->f14E >= 2) {
            return 0;
        }
    } else if (p->f185 == 0x17 && p->f14E >= 2) {
        return 0;
    }
    return 1;
}

/* func_001FA870 / func_001FAA80: a hit test with VU0 helpers. The work area is the
   scratchpad 0x700006E0..0x7000073F: 0x6E0 difference vector, 0x6F0 its normal, 0x700 its
   length, 0x708/0x709 bytes, 0x720 a SecHit copy (func_001FA870 only). */
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define SPR_HIT ((SecHit *)0x70000720)      /* a macro: a local pointer is kept in s0 */
/* SecHit and func_00342130: include/types.h */
extern int func_00341AD0(SecHit *);
extern void func_002158E0(SecHit *);
extern void func_00215B50(SecHit *);

//@ func_001FA870 0x1FA870
void func_001FA870(SecHit *o) {
    SPR_HIT->f0 = o->f0;
    SPR_HIT->f4 = &o->f20;
    SPR_HIT->f8 = o->f8;
    SPR_HIT->fC = o->fC;
    SPR_HIT->f10 = o->f10;
    SPR_HIT->f18.w = 0;
    SPR_HIT->f14 = 1.0f;
    vu0SubVector((void *)0x700006E0, SPR_HIT->f4, SPR_HIT->f0);
    SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
    vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
    SPR(u8, 0x708) = 0;
    if (!(0.1f <= vu0DistanceXZ((void *)0x700006E0, (void *)0x700000C0))) {
        o->f18.w |= 0x8000;
    } else {
        SPR(u8, 0x709) = func_00342130(SPR_HIT);
        if (SPR_HIT->f8->f118 == 0x3C) func_00341980(SPR_HIT, 3);
        if (SPR(u8, 0x709)) func_00341980(SPR_HIT, 0);
        if (func_001FA7F0(SPR_HIT->f8)) func_00341AD0(SPR_HIT);
        if (SPR_HIT->f18.b) o->f18.w &= ~0x20;
    }
}

/* the early return in the first arm gets its own epilogue: if/else */
//@ func_001FAA80 0x1FAA80
void func_001FAA80(SecHit *o) {
    o->f18.w = 0;
    o->f14 = 1.0f;
    vu0SubVector((void *)0x700006E0, o->f4, o->f0);
    SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
    vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
    SPR(u8, 0x708) = 2;
    if (!(0.1f <= vu0DistanceXZ((void *)0x700006E0, (void *)0x700000C0))) {
        SPR(u8, 0x709) = func_00342130(o);
        if (SPR(u8, 0x709)) {
            func_00215B50(o);
            if (o->f18.w & 0x20) func_001FA870(o);
        }
        if (!o->f18.b) o->f18.w |= 0x8000;
    } else {
        SPR(u8, 0x709) = func_00342130(o);
        if (o->f8->f118 == 0x3C) {
            func_00341980(o, 3);
            if (o->f18.b) o->f18.w |= 4;
        }
        if (SPR(u8, 0x709)) {
            func_00341980(o, 0);
            func_002158E0(o);
            func_00215B50(o);
            if (o->f18.w & 0x20) func_001FA870(o);
        }
        if (func_001FA7F0(o->f8)) {
            if (func_00341AD0(o)) o->f18.w |= 2;
        }
    }
}
