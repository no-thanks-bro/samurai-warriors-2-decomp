/* DistantView.c -- 0x23AA00-0x23BAE0 (8 functions, 0x10E0 bytes).
   Batch 7 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. 2 of 8 functions use VU0 (func_0023ABD0, func_0023B120), written with
   include/vu0.h (batch 10).
   Status: 8/8 MATCH (--data clean); no parked file left.
   Distant view (stage background): two LINKDATA images (D_0039C698[2]) uploaded with
   func_001077F0, handles in D_0059A410[2].

   Data of this unit:
     .rodata 0x37C518 "DistantView.c" (func_0023AA00; units.csv range 0x37C518-0x37C528)
     .sdata  0x39C110 int[2] vram, 0x39C118 int[2] cbp, 0x39C120 int[2] BNS base
     .sbss   0x39C698 void *[2] images
     .bss    0x599380.., 0x59A410 u64[2] texture handles */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "vu0.h"
#include "DistantView.h"  /* this unit's functions other units call (batch 67) */
#include "StgAmbient.h"   /* D_0039C644 (batch 89) */

extern void *D_0039C698[2];
extern int D_0039C110[2];
extern int D_0039C118[2];
extern int D_0039C120[2];
/* D_0039C644: StgAmbient.h (batch 89) */
extern u64 D_0059A410[];

static void func_0023AA00(int i, int a1);

/* loads image i (1: stage variant 5/6 only, else BNS 0x43B in mode 3 or a1 + D_0039C120[i]);
   the variant is read before the i test (lw in the bne delay slot) */
//@ func_0023AA00 0x23AA00
static void func_0023AA00(int i, int a1)
{
    int v = D_0039C644;

    if (i == 1) {
        if (v == 5) {
            D_0039C698[i] = func_001026A0(1, 0x43C, NULL, 0, 0, 0, "DistantView.c", 299);
        } else if (v == 6) {
            D_0039C698[i] = func_001026A0(1, 0x43C, NULL, 0, 0, 0, "DistantView.c", 303);
        } else {
            D_0039C698[i] = NULL;
        }
    } else if (D_004E2DC0[0] == 3) {
        D_0039C698[i] = func_001026A0(1, 0x43B, NULL, 0, 0, 0, "DistantView.c", 317);
    } else {
        D_0039C698[i] = func_001026A0(1, a1 + D_0039C120[i], NULL, 0, 0, 0, "DistantView.c", 323);
    }
}

//@ func_0023AB60 0x23AB60
static void func_0023AB60(int i)
{
    D_0059A410[i] = func_001077F0(D_0039C698[i], D_0039C110[i], D_0039C118[i] * 4 + 0x3CE0);
}

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) DvVec;

/* camera direction angles; mula.s takes the RIGHT product of x*x + z*z */
//@ func_0023ABD0 0x23ABD0
static void func_0023ABD0(f32 *yaw, f32 *pitch) {
    DvVec d;
    f32 f;
    vu0SubVector(&d, (u8 *)D_0039C4C0 + 0x1D0, (u8 *)D_0039C4C0 + 0x1C0);
    f = vu0Sqrt(d.x * d.x + d.z * d.z);
    *pitch = -1.0f * func_00137080(d.y, f);
    *yaw = vu0Micro30(d.x, d.z);
}

/* The game-mode word is read through two symbols: stg_cur() reads D_004E2DC0, the tests read
   it as D_004DEAB0 + 0x4310. MWCC merges global loads only on the same symbol + offset, so the
   second symbol gives the original's fresh lui/lw right after the inline (reread study R1,
   batch 42). The cast view is fine here because there is no loop. */
typedef struct { u8 pad[0x4310]; int mode; } GsMode4310;   /* D_004DEAB0 + 0x4310 = D_004E2DC0 */
#define GS_MODE (((GsMode4310 *)&D_004DEAB0)->mode)

//@ func_0023AC90 0x23AC90
void func_0023AC90(void)
{
    int k;
    int id;
    u32 i;

    k = stg_cur();
    if (GS_MODE == 2) {
        k = 0x54;
    } else if (GS_MODE == 3) {
        k = 0x55;
    }
    {
        Info64 *r = &D_004C7844[0][k];
        id = r->f2;
    }
    if (GS_MODE == 3) {
        func_00102FD0(1);
    } else {
        func_00102FD0(0);
    }
    if (D_004E2DC0[0] != 2) {
        for (i = 0; i < 2; i++) {
            D_0039C698[i] = NULL;
            func_0023AA00(i, id);
        }
    }
    func_00102FD0(1);
}

#define DV_SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
typedef struct { f32 stq[4]; u32 rgba[4]; int xyz[4]; } DvVtx3;    /* 0x30 */
typedef struct { u64 h[6]; DvVtx3 v[18]; } DvPkt3;                  /* 0x390 */
typedef struct { u32 rgba[4]; int xyz[4]; } DvVtx2;                 /* 0x20 */
typedef struct { u64 h[2]; DvVtx2 v[18]; } DvPkt2;                  /* 0x250 */
typedef struct { u64 v; } DvTex0;
extern u64 D_00599380[2];
extern u64 D_00599390[2];
extern u64 D_005993A0[2];
extern DvPkt2 D_005993B0[2][2];
extern DvPkt3 D_00599CF0[2];
extern int D_0036A7F0[18];
extern int D_0036A840[2][18];
extern int D_0036A8D0[18];
extern int D_0036A920[2][18];
extern u64 D_00368C98[];
extern u64 D_00368CA0[];
extern u64 D_00368CA8[];
#pragma push
#pragma opt_unroll_loops off

/* uploads the two images of the distant view and builds its GS packets: the register packet
   D_00599380, two textured strips of 18 vertices (D_00599CF0) and four plain ones (D_005993B0)
   from the coordinate tables */
//@ func_0023ADC0 0x23adc0
void func_0023ADC0(void) {
    u32 i, j, k, n;

    func_00102FD0(0);
    if (D_004E2DC0[0] != 2) {
        for (i = 0; i < 2; i++) {
            if (D_0039C698[i]) {
                func_0023AB60(i);
                if (D_004E2DC0[0] != 3) {
                    func_00102E90(D_0039C698[i]);
                    D_0039C698[i] = NULL;
                }
            } else {
                D_0059A410[i] = ((u64)0x20000006 << 32) | 0x21311320;
            }
        }
        D_00368CA8[0] = D_00368CA0[0] = D_00368C98[0] = D_0059A410[1];
        {
            u64 *const tag = D_00599380;

            tag[0] = ((u64)0x10000000 << 32) | 0x8002;
            {
                u64 *const test = D_00599390;

                test[0] = 0x30003;
                test[1] = 0x47;
                tag[1] = 0xE;
                {
                    u64 *const clamp = D_005993A0;

                    clamp[0] = 4;
                    clamp[1] = 8;
                }
            }
        }
        for (j = 0; j < 2; j++) {
            D_00599CF0[j].h[0] = ((u64)0x10000000 << 32) | 1;
            D_00599CF0[j].h[1] = 0xE;
            D_00599CF0[j].h[2] = ((DvTex0 *)D_0059A410)->v;
            D_00599CF0[j].h[3] = 6;
            D_00599CF0[j].h[4] = ((u64)0x301E4000 << 32) | 0x8012;
            D_00599CF0[j].h[5] = 0x412;
            for (k = 0; k < 18; k++) {
                D_00599CF0[j].v[k].rgba[0] = 0x80;
                D_00599CF0[j].v[k].rgba[1] = 0x80;
                D_00599CF0[j].v[k].rgba[2] = 0x80;
                D_00599CF0[j].v[k].rgba[3] = 0x80;
                D_00599CF0[j].v[k].stq[0] = 0.0f;
                D_00599CF0[j].v[k].stq[1] = 0.0f;
                D_00599CF0[j].v[k].stq[2] = 1.0f;
                D_00599CF0[j].v[k].stq[3] = 0.0f;
                D_00599CF0[j].v[k].xyz[0] = (D_0036A7F0[k] << 4) + 0x7000;
                D_00599CF0[j].v[k].xyz[1] = ((D_0036A8D0[k] << 4) - 0xE00) / DV_SPR(int, 0x154) + 0x8000;
                D_00599CF0[j].v[k].xyz[2] = 0;
                D_00599CF0[j].v[k].xyz[3] = 0xFF0;
            }
        }
        for (n = 0; n < 2; n++) {
            for (j = 0; j < 2; j++) {
                D_005993B0[n][j].h[0] = ((u64)0x20164000 << 32) | 0x8012;
                D_005993B0[n][j].h[1] = 0x41;
                for (k = 0; k < 18; k++) {
                    D_005993B0[n][j].v[k].rgba[0] = 0x80;
                    D_005993B0[n][j].v[k].rgba[1] = 0x80;
                    D_005993B0[n][j].v[k].rgba[2] = 0x80;
                    D_005993B0[n][j].v[k].rgba[3] = 0x80;
                    D_005993B0[n][j].v[k].xyz[0] = (D_0036A840[n][k] << 4) + 0x7000;
                    D_005993B0[n][j].v[k].xyz[1] = ((D_0036A920[n][k] << 4) - 0xE00) / DV_SPR(int, 0x154) + 0x8000;
                    D_005993B0[n][j].v[k].xyz[2] = 0;
                    D_005993B0[n][j].v[k].xyz[3] = 0;
                }
            }
        }
    }
    func_00102FD0(1);
}
#pragma pop

#include "tu_00100DE0.h"
/* packet steps: each returns the pointer behind what it wrote */
static inline u32 *dv_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) { p[0] = a; p[1] = b; p[2] = c; p[3] = d; return p + 4; }
static inline u32 *dv_w2(u32 *p, u32 a, u32 b) { p[0] = a; p[1] = b; return p + 2; }
static inline u32 *dv_ad(u32 *p, u64 a, u64 b) { u64 *q = (u64 *)p; *q++ = a; *q++ = b; return (u32 *)q; }

extern void func_001D0060(int);
static inline u32 *dv_w1(u32 *p, u32 a) { *p++ = a; return p; }
/* EE min.s / max.s, as fx_min / fx_max in effect.c */
static inline f32 dv_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 dv_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#pragma push
#pragma opt_propagation off

/* writes the packet of the main strip of the distant view: 18 vertices whose texture coordinates
   follow the camera's yaw and pitch, tinted by the stage's colour and fog value */
//@ func_0023B120 0x23b120
void func_0023B120(void) {
    DvPkt3 *pk = &D_00599CF0[DV_SPR(int, 0x150)];
    u32 *p = DV_SPR(u32 *, 0x158);
    f32 dt = func_00100FA0();
    f32 yaw, pitch;
    DvVec m[4];
    DvVec vt[18];
    DvVec e, d;
    u32 i;
    f32 a, u0, v0, fog;
    u8 *rgb;
    DvVec *v;
    DvVtx3 *w;

    if (D_004E2DC0[0] == 2) {
        return;
    }
    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else if (D_004E2F70[0] & 2) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = 0;
    }
    p = dv_w1(p, 0x30000003);
    p = dv_w1(p, (u32)D_00599380);
    p = dv_w1(p, 0x13000000);
    p = dv_w1(p, 0x51000003);
    p = dv_w1(p, 0x10000002);
    p = dv_w1(p, 0);
    p = dv_w1(p, 0x11000000);
    p = dv_w1(p, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)func_00100FB0() | 0x3A000000 | ((u64)1 << 32), 0x4E);
    func_0023ABD0(&yaw, &pitch);
    for (v = vt, i = 0; i < 18; i++, v++) {
        vu0CopyVector(v, (void *)0x700000C0);
    }
    vt[0].x = vt[1].x = -64.0f;
    for (v = &vt[2], i = 2; i < 18; i++, v++) {
        v->x = 16.0f + vt[i - 2].x;
    }
    /* the texture's left edge from the yaw: four repeats a turn */
    a = 4.0f * yaw;
    if (!(fabs_bits(a) <= 6.2831855f)) {
        a = a - 6.2831855f * (int)(a / 6.2831855f);
    }
    a = wrap_h(a);
    u0 = 0.5f + 0.5f * (a / 3.1415927f);
    /* its top edge from the screen height of a point 30000 ahead of the camera */
    vu0CopyVector(&e, (u8 *)D_0039C4C0 + 0x1C0);
    vu0SubVector(&d, (u8 *)D_0039C4C0 + 0x1D0, (u8 *)D_0039C4C0 + 0x1C0);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    vu0ScaleVector(&d, &d, 30000.0f);
    vu0AddVector(&e, &d, &d);
    vu0ApplyMatrix(&e, (u8 *)D_0039C4C0 + 0x100, &e);
    vu0DivVector(&e, &e, e.w);
    v0 = 1.0f - (e.y - (2048.0f - 0.5f * dt)) / dt;
    v = &vt[2];
    vt[0].y = -59.136f;
    vt[1].y = 59.136f;
    for (i = 2; i < 18; i++, v++) {
        v->y = vt[i - 2].y;
    }
    vu0Micro80(m, (void *)0x70000000, -1.0f * *(f32 *)((u8 *)D_0039C4C0 + 0x220));
    for (v = vt, w = pk->v, i = 0; i < 18; i++, v++, w++) {
        vu0ApplyMatrix(v, m, v);
        v->x *= *(f32 *)((u8 *)D_0039C4C0 + 0x224) / 0.2617994f;
        v->x /= 256.0f;
        v->y /= 128.0f;
        v->x += u0;
        v->y += v0;
        ((int *)w->stq)[0] = *(int *)&v->x;   /* copied as integers */
        ((int *)w->stq)[1] = *(int *)&v->y;
    }
    fog = D_0039C648[0];
    rgb = func_002211D0(7, 0);
    pk->v[1].xyz[3] = pk->v[0].xyz[3] = (int)dv_max(0.0f, dv_min(255.0f, 255.0f * (1.0f - fog))) << 4;
    for (i = 0; i < 18; i += 2) {
        pk->v[i].xyz[3] = pk->v[0].xyz[3];
        pk->v[i + 1].xyz[3] = pk->v[1].xyz[3];
    }
    p = dv_w1(p, 0x10000002);
    p = dv_w1(p, 0);
    p = dv_w1(p, 0x11000000);
    p = dv_w1(p, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16), 0x3D);
    p = dv_w1(p, 0x30000039);
    p = dv_w1(p, (u32)pk);
    p = dv_w1(p, 0x13000000);
    p = dv_w1(p, 0x51000039);
    p = dv_w1(p, 0x10000002);
    p = dv_w1(p, 0);
    p = dv_w1(p, 0x11000000);
    p = dv_w1(p, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)func_00100FB0() | 0x3A000000, 0x4E);
    DV_SPR(u32 *, 0x158) = p;
    func_001D0060(0);
}
#pragma pop

/* writes the DMA packet that draws plain strip i of the distant view: the register packet, the
   frame and test registers, the stage's colour and the strip itself */
//@ func_0023B820 0x23b820
void func_0023B820(int i) {
    u32 *p = DV_SPR(u32 *, 0x158);
    DvPkt2 *pk = &D_005993B0[i][DV_SPR(int, 0x150)];
    u8 *rgb;

    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = i;
    }
    p = dv_w4(p, 0x30000003, (u32)D_00599380, 0x13000000, 0x51000003);
    p = dv_w2(p, 0x10000002, 0);
    p = dv_w2(p, 0x11000000, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)func_00100FB0() | 0x3A000000 | ((u64)1 << 32), 0x4E);
    rgb = func_002211D0(7, 0);
    p = dv_w2(p, 0x10000002, 0);
    p = dv_w2(p, 0x11000000, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16), 0x3D);
    p = dv_w4(p, 0x30000025, (u32)pk, 0x13000000, 0x51000025);
    p = dv_w4(p, 0x10000002, 0, 0x11000000, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)func_00100FB0() | 0x3A000000, 0x4E);
    DV_SPR(u32 *, 0x158) = p;
}

//@ func_0023BA50 0x23BA50
void func_0023BA50(void)
{
    u32 i;

    if (D_004E2DC0[0] == 3) {
        func_00102FD0(1);
    } else {
        func_00102FD0(0);
    }
    for (i = 0; i < 2; i++) {
        if (D_0039C698[i]) {
            func_00102E90(D_0039C698[i]);
            D_0039C698[i] = NULL;
        }
    }
    func_00102FD0(1);
}
