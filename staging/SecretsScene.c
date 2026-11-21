/* SecretsScene.c -- 0x1FA130-0x1FACE0 (20 functions, 0xBB0 bytes).
   Batch 2 decomp (staging); functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 16/20 MATCH with the harness defaults; 4 parked (0x1FA5E0, 0x1FA780 under #if 0; 0x1FA870, 0x1FAA80 VU0, described at the end).

   Data owned by this unit (every reference is inside the unit):
     .rodata 0x37BAE8 (0xF, align 8)  "SecretsScene.c" -- emitted by func_001FA130
     .bss    0x582DE0 SecretScene (0xD0)  D_00582DE0
             0x582EB0 (0x120)             D_00582EB0  } both set up by func_001D1F60(obj, 0x30)
             0x582FD0 (0x120)             D_00582FD0  }  -- unit .bss ends at 0x5830F0
   Not owned: D_0039C4A8 (int, .sbss), D_004E2F70 (u32 flags inside a big object),
              D_004C4360 (signed bitfield byte inside a big object). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64; /* MWCC PS2: long is 64-bit */
typedef signed char s8;
typedef short s16;
typedef int s32;


typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4s;

/* game character / unit object (only the fields used here) */
typedef struct Chara {
    u8 pad0[0x118];
    int f118;          /* 0x118 kind; 0x3C special */
    u8 pad11C[0x32];
    u8 f14E;           /* 0x14E */
    u8 pad14F[0x36];
    u8 f185;           /* 0x185 */
    u8 pad186[0x106];
    struct Chara *f28C; /* 0x28C */
} Chara;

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

extern void *func_001026A0(int arc, int idx, void *buf, int wait, u32 size, u32 ofs, char *file, int line);
extern void func_00102380(void (*)(void));
extern void func_00102E90(void *);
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
extern u32 D_004E2F70[];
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

/* PARKED func_001FA5E0 (0x1FA5E0, 0x80): best 75.9% (7 of 29 differ).
   Residual: the original computes the 0/1 index with a two-armed if/else into the parameter's
   register a0 (bne; nop; b; li 0 / li 1). MWCC turns every two-armed form (if/else, ?:,
   parameter reuse, inline helper) into xor+sltu and sinks it; only "i = 1; if (==) i = 0;"
   keeps branches, but with i in a1 and a different layout (below). */
#if 0
int func_001FA5E0(int id) {
    int i = 1;
    if (id == D_00582DE0.p28->f14E) {
        i = 0;
    }
    return D_00582DE0.step >= 6 || 0.0f < ((SecretScene *)&D_00582DE0)->e[i].f20;
}
#endif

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

/* PARKED func_001FA780 (0x1FA780, 0x70): best 8.3% by instruction count; logic complete.
   Residual: the two 16-byte scratchpad copies. The original computes the destination address
   into a register (addiu a1, s0, 0x10) and copies through a2 (lq a2 / sq a2, 0(a1)), like an
   inlined block move; an aligned(16) struct assignment (also via an inline helper, array
   member, or u64 pair struct) gives "lq v1; sq v1, 0x10(s0)", which shifts every register. */
#if 0
void func_001FA780(HitObj *p) {
    p->f4 = 12;
    p->f5 = 0xFF;
    p->v10 = *(Vec4s *)0x700000C0;
    p->v30 = *(Vec4s *)0x70000130;
    func_00341520(p);
    p->v10.v[1] = p->v10.v[0];
    func_002121D0(p);
}
#endif

//@ func_001FA7F0 0x1FA7F0
int func_001FA7F0(Chara *p) {
    if (!p) {
        return 0;
    }
    if (p->f118 == 0x3C) {
        Chara *q = p->f28C;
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

/* PARKED func_001FA870 (0x1FA870, 0x210) and func_001FAA80 (0x1FAA80, 0x260): VU0, not compiled.
   Both fill a scratchpad work area at 0x700006E0..0x7000073F and run hand-written VU0 inline
   asm with explicit vnop padding (vsub, a weighted length through vf31 + vsqrt/vwaitq +
   cfc2.ni $vi22, a normalise with vdiv), i.e. copies of three asm macros. Given that MWCC
   optimises/schedules inside inline asm (RelayCamera.c notes), these were not attempted.
   Structure (from the disassembly):
     work = (Work *)0x70000720: f0 = o->f0, f4 = &o->f20, f8 = o->f8 (Chara *), fC = o->fC,
       f10 = o->f10, f18 (u8 @0x738) = 0, f14 = 1.0f      [1FAA80 instead: o->f18 = 0; o->f14 = 1.0f]
     *(Vec *)0x700006E0 = *work->f4 - *work->f0;  len3 -> *(float *)0x70000700;
     *(Vec *)0x700006F0 = normalize(0x700006E0);  *(u8 *)0x70000708 = 0 (1FAA80: 2);
     d = weighted xz length; if (!(0.1f <= d)) { o->f18 |= 0x8000; return; }      (1FA870)
     *(u8 *)0x70000709 = func_00342130(work);
     if (work->f8->f118 == 0x3C) func_00341980(work, 3);
     if (*(u8 *)0x70000709) func_00341980(work, 0);
     if (func_001FA7F0(work->f8)) func_00341AD0(work);
     if (*(u8 *)0x70000738) o->f18 &= ~0x20;
   func_001FAA80 additionally calls func_002158E0 / func_00215B50 / func_001FA870 and sets
   o->f18 bits 0x4 / 0x2 / 0x8000. */
