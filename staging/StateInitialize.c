/* StateInitialize.c -- 0x161110-0x161620 (8 functions, 0x510 bytes).
   Pilot decomp (staging). Functions are tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 8/8 MATCH with the harness defaults (b210, -O4,p no-tailcall no_branch_likely,
   -str readonly) plus the pragma below.

   Data owned by this unit:
     .rodata 0x376E60 (0x12, align 16)  "StateInitialize.c" -- emitted by func_00161110
     .sbss   0x39C47C u8  D_0039C47C  (logo timer)        only used in this unit -> static?
             0x39C480 u8  D_0039C480  (fade-out started)  only used in this unit
             0x39C488 u64 D_0039C488  (texture/packet handle from func_001077F0)
             0x39C490 int D_0039C490  (sub-state 0..4)
     All four still match when defined here as statics. Note the original spacing (u8 at
     47C and 480) is wider than MWCC's own section alignment for u8 (1). */

/* Division by a variable gets "bnez; div; break 7" -- needs this (see docs/notes/pilot1.md).
   Probably a global setting for the whole game: ~1270 of ~1300 variable divisions have it. */
#pragma divbyzerocheck on

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64; /* MWCC PS2: long is 64-bit (ld/sd) */
typedef signed char s8;
typedef short s16;
typedef int s32;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define SCE_GS_SET_UV(u, v) ((u64)(u) | ((u64)(v) << 16))
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))

/* ---- externs ---- */
extern void *func_001026A0(int, int, int, int, int, int, char *, int);
extern u64 func_001077F0(void *, int, int);
extern void func_00102E90(void *);
extern void func_001BF590(int, int, int);
extern void func_00244890(int, int, int, int, int);
extern u64 *func_00105980(u64, int);
extern void func_00105A20(u64 *, int);
extern void func_0031FD10(void);
extern void func_0031FDF0(void);
extern void func_001EAC80(void);
extern int func_00323280(void);
extern void func_0017BD10(int);
extern void func_00322530(void);

typedef struct {
    u16 trig;      /* 0x00 (0x43FA4C) */
    u8 pad02[0x16];
    u8 f18;        /* 0x18 (0x43FA64) */
    u8 f19;        /* 0x19 (0x43FA65) */
} Pad43FA4C;
extern Pad43FA4C D_0043FA4C;

extern u8 D_004E5BCE[];

typedef struct {
    int prev; /* 0x39C894 */
    int cur;  /* 0x39C898 */
    int next; /* 0x39C89C */
    int req;  /* 0x39C8A0 */
} Mode39C894;
extern Mode39C894 D_0039C894;

/* .sbss of this unit */
extern u8 D_0039C47C;
extern u8 D_0039C480;
extern u64 D_0039C488;
extern int D_0039C490;

//@ func_00161110 0x161110
void func_00161110(void) {
    void *p = func_001026A0(1, 3, 0, 1, 0, 0, "StateInitialize.c", 25);
    D_0039C488 = func_001077F0(p, 0x1D00, 0x3FFC);
    func_00102E90(p);
    D_0039C47C = 0xB4;
    D_004E5BCE[0] = 0xFF;
    D_0039C480 = 0;
    func_001BF590(1, 6, 2);
}

/* Pad helpers, inlined. "return a && b;" does NOT match here (it is turned into
   branches); the if/return form materializes the bool first like the original. */
inline int pad_ok(void) {
    if (D_0043FA4C.f18 & 1) {
        return (D_0043FA4C.f19 & 1) == 1;
    }
    return 0;
}

inline u16 pad_trig(void) {
    if (pad_ok()) {
        return D_0043FA4C.trig;
    }
    return 0;
}

inline int ready_4E5BCE(void) {
    u8 x = D_004E5BCE[0];
    if (x == 0 || x == 0xFF) {
        return 0;
    }
    return 1;
}

//@ func_001611A0 0x1611A0
int func_001611A0(void) {
    u8 t;
    u8 d = MIN(D_0039C47C, 1);
    t = (D_0039C47C -= d);
    if (t < 120) {
        if (pad_trig() & 0x800) {
            func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 0;
        }
    }
    if (ready_4E5BCE()) {
        return 1;
    }
    if (D_0039C480 == 1) {
        return 0;
    }
    if (t == 0) {
        D_0039C480 = 1;
    }
    if (D_0039C480 == 1) {
        func_001BF590(0, 6, 8);
    }
    return 1;
}

//@ func_001612E0 0x1612E0
void func_001612E0(void) {
    u64 *p = func_00105980(D_0039C488, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x1108, 0x908);
    p[6] = SCE_GS_SET_XYZ(0x7780, (-0x480 / *(int *)0x70000154) + 0x8000, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x8880, (0x480 / *(int *)0x70000154) + 0x8000, 0xFFFE);
    func_00105A20(p, 0);
}

//@ func_001613D0 0x1613D0
void func_001613D0(void) {
    func_0031FD10();
    D_0039C490 = 0;
}

//@ func_001613F0 0x1613F0
void func_001613F0(void) {
    func_0031FDF0();
    func_001EAC80();
}

//@ func_00161420 0x161420
int func_00161420(void) {
    switch (D_0039C490) {
    case 0:
        if (func_00323280()) {
            D_0039C490++;
        }
        break;
    case 1:
        func_0017BD10(0x48);
        func_00161110();
        D_0039C490++;
        break;
    case 2:
        if (!func_001611A0()) {
            D_0039C490++;
        }
        break;
    case 3:
        func_0017BD10(0x4A);
        D_0039C490++;
        break;
    case 4:
        if (D_0039C894.next >= 0x1C && D_0039C894.req >= 0x1C) {
            D_0039C894.next = 1;
        }
        if (D_0039C894.req < 0x1C && D_0039C894.cur != D_0039C894.req) {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.req;
            D_0039C894.next = 0x1C;
        } else {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.next;
            D_0039C894.next = D_0039C894.req;
        }
        break;
    }
    return 1;
}

//@ func_001615A0 0x1615A0
void func_001615A0(void) {
}

//@ func_001615B0 0x1615B0
void func_001615B0(void) {
    switch (D_0039C490) {
    case 0:
        func_00322530();
        break;
    case 2:
        func_001612E0();
        break;
    case 1:
    case 3:
    case 4:
        break;
    }
}
