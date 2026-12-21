/* func_00178CC0 (0x178CC0, 0xC30): draws the characters in the list of the current camera
   (D_0039C4C0), with their shadows, and then the items and the effect objects.
   The list is D_004BCA00, or D_004BC110 / D_004BB820 (side 0 / 1) when D_004E2F70 & 2.
   First loop: the distance fog of each character (f186), the flags b198_3 and b19F_2 by its
   distance (0 when b198_5 is set), and its round shadow on the ground (turned to the normal
   at 0x100, or flat when f181 is set). Second loop: the draw; the special ones (kind 0x3C)
   with b198_3 go into D_00484310 for func_001798F0 instead, the models are set up only when
   the resource or the frame changes.

   MATCH (batch 304, 780 / 780). What decided it:
   - `(u32)(x + -0x3Du) > 2`: the constant in its own register (`addiu v0, zero, -0x3D; addu`)
     in the first loop; x - 0x3D folds it. The second loop has the plain form;
   - `!(lim <= z)`: `c.le.s; bc1t`; z < lim gives `c.lt.s; bc1f`;
   - a block pointer for the camera in front of vu0ApplyMatrix (as ItemModel.c);
   - &cam->m80 in a local before func_00178AA0 (the second argument computed first);
   - the shadow in ItemModel.c's func_002558C0 form, the normal's pointer a local set after
     the colour;
   - the declaration order (n, frame, p, list, i, last, k).
   Its head includes tu_00204B00.h (func_00205150); move the line to the top of the unit at
   the apply. No other edit outside the function: no data, linkage or prototype change;
   D_004BB820 is declared here for the first time. */

#include "tu_00204B00.h" /* func_00205150 */
/* the effect objects (Bullet.c), the items (ItemModel.c) and the character models (tu_00147B30.c) */
extern Mm10 D_004BB820[];       /* .bss: as D_004BC110, for the second player */
void func_002558C0(void);
void func_00255420(f32 dt);
void func_001B4D70(void *p, f32 z);
void func_00148340(void *o, int k);
void func_00148440(void *o, int k);
void func_00150080(void *cam);
void func_00168AD0(Chara *c, int k);
/* a flag set through an inline: `andi rX, zero, 1` for the constant 0 */
static inline void mms_b198_3(Chara *c, int v) {
    c->b198_3 = v;
}
static inline void mms_b19F_2(Chara *c, int v) {
    c->b19F_2 = v;
}
typedef struct { s8 b0 : 1; s8 b1 : 1; s8 b2 : 1; s8 b3 : 1; s8 b4 : 1; s8 b5 : 1; } MmsBits;
#define MMS_BITS(c) ((MmsBits *)((u8 *)(c) + 0x198))   /* types.h names no bit 5 of 0x198 */
#define MMS_CAM ((MmCam *)D_0039C4C0)
/* DMA packet: the fog value for the VU1 program */
#define MMS_FOG(f) do { \
    u32 *q = PKT_SP; \
    *q++ = 0x10000001; \
    *q++ = 0; \
    PKT_SP = q; \
    PKT32(0); \
    PKT32(0x6C010001); \
    D_00484300.w = (f); \
    vu0FTOI4Vector(PKT_SP, &D_00484300); \
    PKT_SP += 4; \
} while (0)
/* DMA packet: the shadow matrix m and its strength c; uses the locals a and f (the fog) */
#define MMS_SEND(m, c) do { \
    u32 *q; \
    u32 *n; \
    q = PKT_SP; \
    *q++ = 0x10000005; \
    *q++ = 0; \
    PKT_SP = q; \
    PKT32(0x13000000); \
    PKT32(0x6C058000); \
    q = PKT_SP; \
    n = q + 16; \
    vu0CopyMatrix(q, m); \
    PKT_SP = n; \
    D_00484300.w = f; \
    vu0FTOI4Vector(PKT_SP, &D_00484300); \
    a = (c) / 128.0f; \
    PKT_SP[2] = *(u32 *)&a; \
    PKT_SP += 4; \
    q = PKT_SP; \
    *q++ = 0x10000000; \
    *q++ = 0; \
    PKT_SP = q; \
    PKT32(0); \
    PKT32(0x14000000); \
} while (0)
//@ func_00178CC0 0x178cc0
//== fix
void func_00178CC0(int side) {
    int n;
    u8 frame;
    Mm10 *p;
    Mm10 *list;
    int i;
    Chara *last = NULL;
    int k;
    Chara *c;
    Eff *e;
    f32 far;
    f32 dist;
    f32 lim;
    QVec pos;
    QVec t;
    MM_T0();
    MMS_FOG(255.0f);
    far = MMS_CAM->f23C;
    k = func_001FA4E0();
    if (D_004E2F70[0] & 2) {
        if (side == 0) {
            n = D_0039C4B0;
            list = D_004BC110;
        } else {
            n = D_0039C4B4;
            list = D_004BB820;
        }
    } else {
        n = D_0039C4AC;
        list = D_004BCA00;
    }
    dist = vu0DistanceXZ(&MMS_CAM->at, &MMS_CAM->eye);
    lim = k ? dist : 100.0f;
    {
        MmMat *b = &MMS_CAM->m80;
        func_00178AA0(&MMS_CAM->mC0, b);
    }
    for (i = 0, p = list; i < n; i++, p++) {
        f32 f;
        c = &D_00484350[p->f4];
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        {
            MmCam *cam = MMS_CAM;
            vu0ApplyMatrix(&t, cam, &c->f90);
        }
        vu0DivVector(&t, &t, t.w);
        f = func_001C5C10(t.z, far);
        if (!k && (D_004E2F70[0] & 2)) {
            mms_b198_3(c, 0);
            mms_b19F_2(c, 0);
        } else {
            if (c->f118 < 0x3C) {
                if (!(lim <= t.z)) {
                    mms_b198_3(c, !MMS_BITS(c)->b5);
                } else {
                    mms_b198_3(c, 0);
                }
            } else {
                if ((k || !c->m.fAC) && !(dist <= t.z)) {
                    mms_b198_3(c, !MMS_BITS(c)->b5);
                } else {
                    mms_b198_3(c, 0);
                }
            }
            if (D_0039C4A8 && !(dist <= t.z)) {
                mms_b19F_2(c, !MMS_BITS(c)->b5);
            } else {
                mms_b19F_2(c, 0);
            }
        }
        if (k && c->f14E < 2) {
            mms_b198_3(c, 0);
            mms_b19F_2(c, 0);
        }
        if ((u32)(c->f118 + -0x3Du) > 2 && !c->b19D_3 && !(c->m.f30->f18 & 0x8000000)) {
            f32 r;
            if (c->f118 == 0x3C) {
                vu0ScaleVector(&pos, &c->f70, 40.0f);
                vu0AddVector(&pos, &pos, &c->f90);
                r = 100.0f;
            } else {
                vu0CopyVector(&pos, &c->f90);
                r = 50.0f;
            }
            pos.y = *(f32 *)((u8 *)c + 0xE0);
            if (!c->f181) {
                f32 a;
                QVec x;
                QVec z;
                QVec s[4];
                QVec m[4];
                QVec *up;
                f32 col = c->f14D;
                up = (QVec *)((u8 *)c + 0x100);
                vu0UnitMatrix(s);
                s[0].x = s[1].y = s[2].z = 0.75f * r;
                vu0OuterProduct(&x, up, &c->f70);
                vu0OuterProduct(&z, &x, up);
                z.w = 0.0f;
                x.w = 0.0f;
                vu0CopyVector(&m[0], &x);
                vu0CopyVector(&m[1], up);
                vu0CopyVector(&m[2], &z);
                m[3].x = 0.0f;
                m[3].y = 0.0f;
                m[3].z = 0.0f;
                m[3].w = 1.0f;
                vu0MulMatrix(m, s, m);
                vu0TransMatrix(m, m, &pos);
                MMS_SEND(m, col);
            } else {
                f32 a;
                QVec m[4];
                f32 col = c->f14D;
                vu0TransMatrix(m, (void *)0x70000000, &pos);
                m[0].x = m[1].y = m[2].z = 0.75f * r;
                MMS_SEND(m, col);
            }
        }
        c->f186 = f;
    }
    func_002558C0();
    func_00205150();
    D_0039C4B8 = 0;
    for (i = 0; i < 15; i++) {
        D_00484310[i] = 0;
    }
    func_00150080(D_0039C4C0);
    func_001501D0();
    func_001504B0(100);
    for (i = 0; i < n; i++, list++) {
        c = &D_00484350[list->f4];
        if (c->b198_1 && c->f11C && (u32)(c->f118 - 0x3D) > 2) {
            if (c->f118 == 0x3C && c->b198_3 && D_0039C4B8 < 15) {
                D_00484310[D_0039C4B8++] = c;
            } else {
                if (c->f118 == 0x3C) {
                    func_002F3B80(c);
                    frame = c->f14F;
                    last = c;
                } else if (last == NULL || last->f130 != c->f130) {
                    func_00148340(c->f130, c->f14F);
                    frame = c->f14F;
                    last = c;
                } else if (frame != c->f14F) {
                    func_00148440(c->f130, c->f14F);
                    frame = c->f14F;
                    last = c;
                }
                func_00168AD0(c, k);
            }
        }
    }
    MMS_FOG(255.0f);
    func_001504B0(4);
    func_00255420(far);
    for (i = 0, e = D_004BD2F0; i < 0x40; i++, e++) {
        if (e->b8C_0) {
            func_001B4D70(e, far);
        }
    }
    MM_T0();
    MM_T0();
}
