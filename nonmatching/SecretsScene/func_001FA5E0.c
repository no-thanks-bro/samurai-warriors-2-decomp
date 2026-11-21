/* func_001FA5E0 - NON-MATCHING (parked in batch 2; notes from the attempt):
 * Harness now (exact original length, score = equal insns / longer side): 7 bad, orig 29 / compiled 27 insns, 75.9%.
 * PARKED func_001FA5E0 (0x1FA5E0, 0x80): best 75.9% (7 of 29 differ).
 * Residual: the original computes the 0/1 index with a two-armed if/else into the parameter's
 * register a0 (bne; nop; b; li 0 / li 1). MWCC turns every two-armed form (if/else, ?:,
 * parameter reuse, inline helper) into xor+sltu and sinks it; only "i = 1; if (==) i = 0;"
 * keeps branches, but with i in a1 and a different layout (below).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/SecretsScene/func_001FA5E0.c --diff
 */
#include "common.h"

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

//@ func_001FA5E0 0x1FA5E0
int func_001FA5E0(int id) {
    int i = 1;
    if (id == D_00582DE0.p28->f14E) {
        i = 0;
    }
    return D_00582DE0.step >= 6 || 0.0f < ((SecretScene *)&D_00582DE0)->e[i].f20;
}
