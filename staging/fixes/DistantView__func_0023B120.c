/* What it is: writes the packet of the main strip of the distant view: 18 vertices whose texture
   coordinates follow the camera's yaw and pitch, tinted by the stage's colour and fog value.
   MATCH (batch 332; was 47.9%). `#pragma opt_propagation off` around the function (without it the
   packet pointer lives in two registers across func_00100FB0: 81.8%); single packet words through
   dv_w1 (`*p++ = a; return p;`), register pairs through dv_ad; the third loop's pointer set after
   v0 and before the two constant y stores; the texture coordinates copied as two ints. Outside
   the function: the includes, macros, types, externs and inlines below (some
   are also in the fix files of func_0023ADC0 and func_0023B820, with the same text). */
#define DV_SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
typedef struct { f32 stq[4]; u32 rgba[4]; int xyz[4]; } DvVtx3;    /* 0x30 */
typedef struct { u64 h[6]; DvVtx3 v[18]; } DvPkt3;                  /* 0x390 */
extern u64 D_00599380[2];
extern DvPkt3 D_00599CF0[2];
#include "tu_00100DE0.h"
extern void func_001D0060(int);
static inline u32 *dv_ad(u32 *p, u64 a, u64 b) { u64 *q = (u64 *)p; *q++ = a; *q++ = b; return (u32 *)q; }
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
//@ func_0023B120 0x23B120
//== fix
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
