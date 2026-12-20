/* func_002ED2E0 (tu_002ED2E0, 0xF70): the shop screen's set-up of step k (k < 23, a jump table;
   7-10, 18, 19 do nothing): the slide-in interpolators of the work block's windows, the cursor
   blinks (func_0030C190), func_002CDBF0(8 / 10) (k 15 / 17). Study 300 Part A: MATCH at the
   first compile (4 of 4 template versions), the twin func_002CDBF0's put / at / to commands,
   the cases in block order, the row loops' y as i * K + B and their length as i * 2 + 10.

   Edits outside the function:
   - config/units.csv: tu_002ED2E0's row gets the .rodata range 0x38F510-0x38F570 (jtbl_0038F510,
     23 words + one word of padding; `tools/rodata_range.py tu_002ED2E0 --also func_002ED2E0`:
     the only item, used only by this function). D_0038F570 / D_0038F578 stay extern. Data from
     C: the unit is put in alone.
   - head: TbfBlink (incomplete) and func_0030C190's prototype as in include/tu_0030BFF0.h,
     func_002CDBF0's as in include/ScenePreBattle.h (the unit includes neither header), the
     three interpolator inlines t2ed_put / t2ed_at / t2ed_to above the function.
   - include/tu_002ED2E0.h: drop the "asm" comment after func_002ED2E0's prototype; the unit's
     head comment's status line. */
typedef struct TbfBlink TbfBlink;
void func_0030C190(TbfBlink *o, f32 t, u8 a, u8 hi, u8 lo, int dir);   /* tu_0030BFF0.h */
void func_002CDBF0(int k);                                              /* ScenePreBattle.h */

/* the interpolator commands (ScenePreBattle.c pb_put / pb_at / pb_to): put = start and target
   the same, at = start, to = target and length */
static inline void t2ed_put(T2EDLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->len = 0;
    l->time = 0;
    l->a0 = a;
    l->a1 = a;
}

static inline void t2ed_at(T2EDLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void t2ed_to(T2EDLerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

//@ func_002ED2E0 0x2ed2e0
//== fix
/* the windows of step k slide in: start and target of their interpolators, the cursor blinks */
void func_002ED2E0(int k)
{
    int i;

    W.f1F4 = 0;
    switch (k) {
    case 0x14:
        t2ed_at(&W.l14C, -0x20, 0x27, 0x20, 0x18, 0x80);
        t2ed_to(&W.l14C, 0xE, 0x27, 0x20, 0x18, 0x80, 0xA);
        break;
    case 0x15:
        t2ed_at(&W.l160, 0x80, -0x24, 0xB8, 0x24, 0x80);
        t2ed_to(&W.l160, 0x80, 0xC, 0xB8, 0x24, 0x80, 0xA);
        break;
    case 0:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], -0x80 - i * 0x12C / 10, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l5C, 0x34, 0x2E, 0, 0, 0);
        t2ed_to(&W.l5C, 0x34, 0x2E, 0, 0, 0x80, 0xA);
        t2ed_at(&W.l84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80);
        t2ed_to(&W.l84, 4, 0x13F, 0x1F8, 0x1C, 0x80, 0xA);
        t2ed_at(&W.l70, 0x200, 0x26, 0xE8, 0x1C, 0x80);
        t2ed_to(&W.l70, 0x110, 0x26, 0xE8, 0x1C, 0x80, 0xA);
        func_0030C190((TbfBlink *)&W.c0, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], -0x80, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, 0xA);
        }
        t2ed_at(&W.l70, 0x110, 0x26, 0xE8, 0x1C, 0x80);
        t2ed_to(&W.l70, 0x200, 0x26, 0xE8, 0x1C, 0x80, 0xA);
        t2ed_at(&W.l84, 4, 0x13F, 0x1F8, 0x1C, 0x80);
        t2ed_to(&W.l84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80, 0xA);
        W.f1F4 = 1;
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], -0x80 - i * 0x12C / 10, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l5C, 0x34, 0x2E, 0, 0, 0);
        t2ed_to(&W.l5C, 0x34, 0x2E, 0, 0, 0x80, 0xA);
        t2ed_at(&W.l84, -0x1F8, 0x13F, 0x1F8, 0x1C, 0x80);
        t2ed_to(&W.l84, 4, 0x13F, 0x1F8, 0x1C, 0x80, 0xA);
        func_0030C190((TbfBlink *)&W.c0, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            t2ed_put(&W.l174[i], -0x80 - i * 0x12C / 10, i * 0x1C + 0xA8, 0x80, 0x18, 0x80);
            t2ed_to(&W.l174[i], 0x16, i * 0x1C + 0xA8, 0x80, 0x18, 0x80, i * 2 + 10);
        }
        for (i = 0; i < 5; i++) {
            t2ed_put(&W.row[i], 0x200 + i * 0x2FC / 10, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80);
            t2ed_to(&W.row[i], 0x98, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80, i * 2 + 10);
        }
        func_0030C190((TbfBlink *)&W.c0, 1.0f, 0x40, 0x40, 0, 1);
        break;
    case 4:
    case 0xB:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xFA - i * 0x204 / 10, i * 0x18 + 0x7E, 0xFA, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x7E, 0xFA, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xE2, 0x10C, 0x80);
        t2ed_to(&W.l138, 0x116, 0x4E, 0xE2, 0x10C, 0x80, 0xA);
        break;
    case 5:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xF8 - i * 0x200 / 10, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x7C, 0xDC, 0xD6, 0x80);
        t2ed_to(&W.l138, 0x10C, 0x7C, 0xDC, 0xD6, 0x80, 0xA);
        break;
    case 6:
    case 0xC:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xF8 - i * 0x200 / 10, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x7E, 0xF8, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xD8, 0xBC, 0x80);
        t2ed_to(&W.l138, 0x116, 0x4E, 0xD8, 0xBC, 0x80, 0xA);
        break;
    case 0xD:
        for (i = 0; i < 8; i++) {
            t2ed_put(&W.row[i], -0xE0 - i * 0x1D0 / 10, i * 0x18 + 0x50, 0xE0, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x50, 0xE0, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xE2, 0x10C, 0x80);
        t2ed_to(&W.l138, 0x116, 0x4E, 0xE2, 0x10C, 0x80, 0xA);
        break;
    case 0xE:
        for (i = 0; i < 3; i++) {
            t2ed_put(&W.row[i], -0xF8 - i * 0x200 / 10, i * 0x18 + 0x50, 0xF8, 0x18, 0x80);
            t2ed_to(&W.row[i], 8, i * 0x18 + 0x50, 0xF8, 0x18, 0x80, i * 2 + 10);
        }
        t2ed_at(&W.l138, 0x200, 0x4E, 0xD8, 0xBC, 0x80);
        t2ed_to(&W.l138, 0x10C, 0x4E, 0xD8, 0xBC, 0x80, 0xA);
        break;
    case 0xF:
        func_002CDBF0(8);
        func_002CDBF0(0xA);
        break;
    case 0x10:
        for (i = 0; i < 5; i++) {
            t2ed_put(&W.row[i], 0x98, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80);
            t2ed_to(&W.row[i], 0x98, i * 0x30 + 0x6C, 0x160, 0x2E, 0x80, 0);
        }
        break;
    case 0x11:
        func_002CDBF0(0xA);
        break;
    case 0x16:
        t2ed_at(&W.l1D8, -0x48, -0x14, 0xD8, 0x3C, 0x80);
        t2ed_to(&W.l1D8, 0, 0, 0x48, 0x14, 0x80, 0xA);
        func_0030C190((TbfBlink *)&W.cur[0], 1.0f, 0x26, 0x26, 0, 0);
        func_0030C190((TbfBlink *)&W.cur[1], 1.0f, 0x14, 0x14, 0, 0);
        break;
    }
}
