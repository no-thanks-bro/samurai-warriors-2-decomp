/* StateDemo.c -- 0x1C5F00-0x1C6780 (11 functions, 0x880 bytes).
   Batch 2 decomp (staging); functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 11/11 MATCH with the harness defaults (also with -DDEFINE_DATA).

   Data owned by this unit:
     .rodata 0x377E70 (0xC, align 8)   "StateDemo.c" -- emitted by func_001C5F40
             0x377E80 (0x68, align 16) jump table of func_001C6010 (26 cases)
     .data   0x364A80 DemoPair[19]     D_00364A80 {a, b} pairs picked at random; 0x1A = none;
                                       0x98 bytes, pad to 0x364B20
     .sbss   0x39C510 void *  D_0039C510  loaded LINKDATA BNS 10
             0x39C514 u8      D_0039C514  demo index 0..2 (cycled by func_001C64E0)
             0x39C515 u8      D_0039C515  sub-state 0..2
             0x39C516 u8      D_0039C516  "demo was played" flag
             0x39C517 u8      D_0039C517
             (all referenced only inside this unit -> static candidates)
   Not owned: D_0039C894 (mode block, see StateInitialize.c), D_004E5BCE, D_004E18F0,
              D_004DEAB0 (big game state), D_004E2F70 ... */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64; /* MWCC PS2: long is 64-bit */
typedef signed char s8;
typedef short s16;
typedef int s32;

typedef struct {
    int prev; /* 0x39C894 */
    int cur;  /* 0x39C898 */
    int next; /* 0x39C89C */
    int req;  /* 0x39C8A0 */
} Mode39C894;
#define MODE_NONE 0x1C

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1; /* 0x4E18F0 bit 1 */
    u8 rest : 6;
    u8 pad[15];
} Flags4E18F0; /* inside a bigger object (lui-addressed) */

extern void *func_001026A0(int arc, int idx, void *buf, int wait, u32 size, u32 ofs, char *file, int line);
extern void func_00102E90(void *);
extern void func_0015FFF0(int);
extern int func_0017BD10(int);
extern void func_001B13D0(void *, int, int, int, int, int, int, int, int);
extern void func_002A6DE0(void);


/* the 0x4E2Dxx..0x4E2Fxx words below are lui-addressed (inside the 0x4DEAB0 block), so they
   are declared as incomplete arrays */
/* big game-state block at 0x4DEAB0 (only what func_001C6010 indexes) */
typedef struct {
    u8 pad0[0x2C];
    u8 f2C;      /* +0x2C */
    u8 pad2D[0xEC - 0x2D];
} GameChara; /* 0xEC */

typedef struct {
    GameChara chara[0x24]; /* 0x0000 */
    u8 pad[0x2144 - 0x24 * 0xEC];
    u8 flags[0x40];        /* 0x2144 bit array */
} GameState;

typedef struct {
    int a; /* 0x00 */
    int b; /* 0x04 partner, 0x1A = none */
} DemoPair;

typedef struct {
    u8 b0;
    u8 pad[13];
} StageInfo; /* 14 bytes */

typedef struct {
    u8 pad[0x1400];
    StageInfo st[0x20]; /* +0x1400 */
} StageTbl;

typedef struct {
    u8 f0;
    u8 pad[99];
} Info64; /* 100 bytes */

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1; /* bit 2 */
    u8 rest : 5;
    u8 pad[15];
} Flags16;

extern void func_00101440(int);
extern void func_00102930(int);
extern void func_0019DA50(int, int);
extern void func_0019E2E0(int);
extern void func_001A4910(int);
extern void func_001A6FD0(void);
extern void func_001DABD0(void);
extern void func_001F6240(void *, int);
extern void func_00355010(int, int);

#ifdef DEFINE_DATA /* -DDEFINE_DATA: data defined here (checked against the ELF) */
DemoPair D_00364A80[19] = {
    { 0x00, 0x01 }, { 0x01, 0x1A }, { 0x02, 0x0A }, { 0x03, 0x10 }, { 0x04, 0x16 },
    { 0x05, 0x12 }, { 0x07, 0x09 }, { 0x08, 0x1A }, { 0x0B, 0x0E }, { 0x0D, 0x17 },
    { 0x0E, 0x0F }, { 0x10, 0x1A }, { 0x11, 0x13 }, { 0x13, 0x1A }, { 0x14, 0x1A },
    { 0x15, 0x1A }, { 0x16, 0x1A }, { 0x18, 0x1A }, { 0x19, 0x1A },
};
#else
extern DemoPair D_00364A80[19]; /* .data */
#endif
extern StageTbl D_00378680;
extern Info64 *D_004C7844[]; /* lui-addressed */
extern GameState D_004DEAB0;
extern int D_004E2DC0[];
extern int D_004E2DC4[];
extern int D_004E2DC8[];
extern int D_004E2DDC[];
extern int D_004E2DF0[];
extern int D_004E2E38[];
extern u32 D_004E2F70[];
extern int D_004E2F7C[];
extern int D_004E2FA8[];
extern u8 D_004E5BE0[];
extern u8 D_004E5C68[];
extern Flags16 D_0058DE23;
extern Flags16 D_0058E0B3;

extern Mode39C894 D_0039C894;
extern u8 D_004E5BCE[];
extern Flags4E18F0 D_004E18F0;

extern void *D_0039C510;
extern u8 D_0039C514;
extern u8 D_0039C515;
extern u8 D_0039C516;
extern u8 D_0039C517;

void func_001C6010(int);

//@ func_001C5F00 0x1C5F00
u8 func_001C5F00(void) {
    return D_0039C516;
}

//@ func_001C5F10 0x1C5F10
void func_001C5F10(void) {
    D_004E18F0.b1 = D_0039C517 ? 1 : 0; /* "!= 0" swaps the two load registers */
}

//@ func_001C5F40 0x1C5F40
void func_001C5F40(void) {
    if (D_0039C510 == 0) {
        D_0039C510 = func_001026A0(1, 10, 0, 1, 0, 0, "StateDemo.c", 68);
    }
}

//@ func_001C5F90 0x1C5F90
void func_001C5F90(void) {
    if (D_0039C510) {
        func_00102E90(D_0039C510);
        D_0039C510 = 0;
    }
}

//@ func_001C5FC0 0x1C5FC0
void func_001C5FC0(void) {
    if (D_0039C510) {
        func_001B13D0(D_0039C510, 300, 16, 0, 200, 84, 128, 7, 0);
    }
}

/* LCG on the scratchpad word 0x7000015C */
inline u32 rand_sp(void) {
    u32 *seed = (u32 *)0x7000015C;
    *seed = *seed * 0x41C64E6D + 12345;
    return (*seed >> 16) & 0xFFFF;
}

inline int flag_test(int n) {
    return ((GameState *)&D_004DEAB0)->flags[n >> 3] & (u8)(1 << (n % 8));
}

//@ func_001C6010 0x1C6010
void func_001C6010(int two) {
    int a;
    int b;
    int st;
    int x;
    int y;
    int info;
    int k;
    DemoPair *e;
    do {
        k = rand_sp() % 19; /* index, not a DemoPair pointer: fixes the loop registers */
        a = 0x1A;
        b = D_00364A80[k].b;
        if (two) {
            if (b != 0x1A && flag_test(b)) {
                a = D_00364A80[k].a;
            }
        } else {
            if (b == 0x1A || !flag_test(b)) {
                a = D_00364A80[k].a;
            }
        }
    } while (a == 0x1A || !flag_test(a));
    D_004E2DF0[0] = a;
    if (two) {
        D_004E2E38[0] = b;
    } else {
        D_004E2E38[0] = 0x1A;
    }
    func_001A6FD0();
    func_001A4910(0);
    ((GameState *)&D_004DEAB0)->chara[a].f2C = a * 4;
    func_0019DA50(0, 1);
    func_0019E2E0(0);
    if (two) {
        func_001A4910(1);
        ((GameState *)&D_004DEAB0)->chara[b].f2C = b * 4;
        func_0019DA50(1, 1);
        func_0019E2E0(1);
        D_004E2F70[0] = (D_004E2F70[0] & ~1) | 2;
    } else {
        func_001A4910(1);
        D_004E2F70[0] = (D_004E2F70[0] | 1) & ~2;
    }
    D_004E2DC0[0] = 1;
    st = 0; /* both this and "case 0: st = 0" are needed for the v1 = 0 in the bounds-check slot */
    switch (a) {
    case 0: st = 0; break;
    case 1: st = 1; break;
    case 2: st = 2; break;
    case 3: st = 3; break;
    case 4: st = 4; break;
    case 5: st = 5; break;
    case 6: st = 0x18; break;
    case 7: st = 6; break;
    case 8: st = 7; break;
    case 9: st = 8; break;
    case 10: st = 9; break;
    case 11: st = 10; break;
    case 12: st = 0x18; break;
    case 13: st = 11; break;
    case 14: st = 12; break;
    case 15: st = 13; break;
    case 16: st = 14; break;
    case 17: st = 15; break;
    case 18: st = 16; break;
    case 19: st = 17; break;
    case 20: st = 18; break;
    case 21: st = 19; break;
    case 22: st = 20; break;
    case 23: st = 21; break;
    case 24: st = 22; break;
    case 25: st = 23; break;
    }
    x = ((StageTbl *)&D_00378680)->st[st].b0;
    y = x;
    if (D_004E2DC0[0] == 2) {
        y = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        y = 0x55;
    }
    info = D_004C7844[0][y].f0;
    /* statement order decides the lui temp registers; the stores come out reordered */
    D_004E2FA8[0] = 0;
    D_004E2DC4[0] = st;
    D_004E2DC8[0] = x;
    D_004E2DDC[0] = info;
    D_004E2F70[0] |= 0x10;
    D_004E2F7C[0] = 0;
    func_00101440(1);
    func_001DABD0();
    D_0058DE23.b2 = 1;
    D_0058E0B3.b2 = 1;
    D_0039C517 = D_004E18F0.b1 ? 1 : 0;
    D_004E18F0.b1 = 0;
    func_001F6240(D_004E5BE0, 0);
    func_001F6240(D_004E5C68, 0);
    func_00355010(a, info);
    func_00102930(0);
}

//@ func_001C64D0 0x1C64D0
void func_001C64D0(void) {
    D_0039C515 = 0;
}

//@ func_001C64E0 0x1C64E0
void func_001C64E0(void) {
    D_0039C514 = (D_0039C514 + 1) % 3; /* written first although stored second */
    D_0039C516 = 1;
}

/* same inline as in StateInitialize.c */
inline int ready_4E5BCE(void) {
    u8 x = D_004E5BCE[0];
    if (x == 0 || x == 0xFF) {
        return 0;
    }
    return 1;
}

//@ func_001C6510 0x1C6510
int func_001C6510(void) {
    switch (D_0039C515) {
    case 0:
        if (!ready_4E5BCE()) {
            D_0039C515 = 1;
        }
        break;
    case 1:
        switch (D_0039C514) {
        case 1:
            func_001C5F40();
            func_001C6010(0);
            if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
                D_0039C894.next = 7;
            }
            D_0039C515 = 2;
            break;
        case 2:
            func_001C5F40();
            func_001C6010(1);
            if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
                D_0039C894.next = 7;
            }
            D_0039C515 = 2;
            break;
        case 0:
            if (func_0017BD10(0x47) > 0) {
                func_0015FFF0(0);
            } else {
                func_0015FFF0(1);
            }
            if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
                D_0039C894.next = 1;
            }
            D_0039C515 = 2;
            break;
        }
        /* fall through */
    case 2:
        if (!ready_4E5BCE()) {
            func_002A6DE0();
            if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
                D_0039C894.prev = D_0039C894.cur;
                D_0039C894.cur = D_0039C894.req;
                D_0039C894.next = MODE_NONE;
            } else {
                D_0039C894.prev = D_0039C894.cur;
                D_0039C894.cur = D_0039C894.next;
                D_0039C894.next = D_0039C894.req;
            }
        }
        break;
    }
    return 1;
}

//@ func_001C6760 0x1C6760
void func_001C6760(void) {
}

//@ func_001C6770 0x1C6770
void func_001C6770(void) {
}
