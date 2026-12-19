/* Score (batch 277, a pragma sweep run to test mwcc_try's many-copies mode): best 100.0% (MATCH) - version
 * direct_ocf (below) = `direct` inside `#pragma opt_optimizecontrolflow off`; its own single compile
 * says MATCH, no LABELS line. Not applied (batch 277 was tooling only): a real-build item applies it
 * (tools/apply_variant.py, --data, the build) and deletes this file. The notes below are older. */
/* func_002C04C0 - NON-MATCHING (batch 117, harness): 12 bad of 1066 (98.9%), registers of loop 1.
 * Draws the pre-battle message window: the frame, then for sel 1 the last two entries of the
 * entry list D_004C7970 (sc_ctrl.c ScEnts), for sel 0 the last two lines of the log ring t->f4,
 * a marker on the map at the entry's point (p1 == 1, unless the stage hides it) and a scroll bar.
 * Two forms, each one difference short (12 runs):
 * - `split` (best): case 0's two loops in the inline t2c_list0 - case 0 is exact, but case 1's
 *   loop then swaps i and r/sv (ours i s5, r s0; original i s0, r s5). Its counter is a single
 *   web once the other loops use the inline's variables; a second web (`i = 0; e[i]` in the
 *   n == 1 arm), a separate entry pointer, block locals, a loop-1 inline, the declaration order
 *   did not move it.
 * - `direct` (14 bad): every loop in place (goto loops, enum counter) - all registers right, but
 *   loop 2 (the middle arm of `if n == 1 / else if f1100 < 0x10 / else`) closes with
 *   `slti at; beqz join; nop; b body; lw a2` instead of `slti v0; bnez body; nop; b join; nop`
 *   (the body's first load moved into the back branch), and the 8-align pads shift. Miniatures
 *   with the same arm do not invert; a do-while(0), an explicit goto join, the if shape do not help.
 * Solved on the way: `ok = 1;` as a statement after the declarations puts the shape B matrix copy
 * in the original's order (as an initializer the copy's address registers interleave differently);
 * `str`, `buf`, `m`, `dm`, `pos` declared in that order give the frame; `f50[m - 1u]` keeps the -1
 * out of the load; the f30 / f28 select as an inline returning the pointer keeps the original's
 * `b; nop` join; `f32 *q = ...pt; q[0] > 0 || q[1] > 0` gives the delay-slot `addiu a1`.
 * Lead: a form that gives loop 1's counter a second web without code (or the inversion's trigger).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002BBF00.c --variants nonmatching/tu_002BBF00/func_002C04C0.c --short
 */

//@ func_002C04C0 0x2C04C0
typedef struct { f32 x, y, z, w; } T2CV4u;
typedef union { f32 v[4]; T2CV4u a; T2CV4u b; } T2CVec;
typedef union {
    f32 m[4][4];
    struct { T2CVec r0, r1, r2, r3; } r;
    struct { T2CV4u x, y, z, w; } e;
} T2CMB;
typedef struct { QVec v[4]; } T2CMat;
/* sc_ctrl.c's ScEnt / ScEnts (D_004C7970) */
typedef struct {
    u8 f0;
    u8 id;
    u8 f2;
    u8 f3;              /* 0x03 index into D_00381FA0 */
    int f4;             /* 0x04 */
    u32 f8;
    u8 n;               /* 0x0C points */
    u8 m;               /* 0x0D units */
    u8 fE;
    u8 pad0F;
    f32 pt[8][2];       /* 0x10 */
    int f50[8];         /* 0x50 unit indices */
    u8 f70[0x100];      /* 0x70 name */
} T2CEnt;
typedef struct {
    T2CEnt e[16];
    u32 f1700;
} T2CEnts;
/* a ring of 16 log lines (0x110) */
typedef struct {
    int f0;             /* 0x00 */
    u8 pad04[4];
    f32 pt[2];          /* 0x08 */
    u8 msg[0x100];      /* 0x10 */
} T2CLine;
typedef struct {
    T2CLine r[16];      /* 0x0000 */
    u32 f1100;          /* 0x1100 count */
    u32 f1104;          /* 0x1104 head */
} T2CLog;
typedef struct T2CSrc {     /* the tag: src declares func_002C04C0 with struct T2CSrc * (batch 129) */
    T2CEnts *f0;
    T2CLog *f4;
} T2CSrc;
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 rest : 5;
} T2CBits;
typedef struct {
    u8 pad000[0x283];
    T2CBits f283;
    u8 pad284[0x290 - 0x284];
} T2CStg;
typedef enum { T2C_I0 } T2CIdx;

extern T2CMB D_0036CE50;        /* .data matrix template */
extern T2CEnts D_004C7970;      /* .bss (sc_ctrl.c ScEnts) */
extern char *D_00381FA0[];      /* .rodata name table */
extern char D_0038E510[];       /* .rodata format */
extern f32 D_005C4D2C[];        /* .bss angle */
extern int D_005C4D34[];        /* .bss stage record index */
int func_002CEE80(QVec *out, void *pos);        /* ScenePreBattle.c */
void func_00205BD0(int k, T2CMat *m);
void func_00314CC0(int x, int y, int z, int e, int k, f32 v);
void func_001A8860(int x, int y, int z, int w, int h, int alpha, int n, int vis, int pos, int k);

static inline int t2c_hide(T2CBits *f)
{
    if (!f->b2) {
        return 0;
    }
    return 1;
}
#define T2C_TRANS(d, m, v)                                                      \
    __asm__ __volatile__(VU0_NR                                                 \
        "lqc2 $vf1, 0x0(%2)\n"                                                  \
        "lqc2 $vf2, 0x30(%1)\n"                                                 \
        "lq $7, 0x0(%1)\n"                                                      \
        "lq $8, 0x10(%1)\n"                                                     \
        "lq $9, 0x20(%1)\n"                                                     \
        "vadd.xyz $vf2, $vf2, $vf1\n"                                           \
        "sq $7, 0x0(%0)\n"                                                      \
        "sq $8, 0x10(%0)\n"                                                     \
        "sq $9, 0x20(%0)\n"                                                     \
        "sqc2 $vf2, 0x30(%0)\n"                                                 \
        VU0_RE : : "r"(d), "r"(m), "r"(v) : "memory", "$7", "$8", "$9")
static inline void t2c_rot(T2CMat *d, T2CMB *m, f32 r)
{
    T2CMat rot;
    QVec neg = {0};
    neg.x = -m->e.w.x;
    neg.y = -m->e.w.y;
    neg.z = -m->e.w.z;
    neg.w = -m->e.w.w;
    T2C_TRANS(d, m, &neg);
    VU0_MICRO_ROT_ASM(&rot, d, r, "vcallms 0x70\n");
    T2C_TRANS(d, &rot, &m->e.w);
}
/* one text line: msg laid out into buf and drawn at (x, y) */
#define T2C_TEXT(msg, X, Y)                                                     \
    {                                                                           \
        u8 sv = D_0047C0CC[0];                                                  \
        D_0047C0CC[0] = 0x10;                                                   \
        func_001475B0(msg, buf, 0x196, NULL, NULL);                             \
        D_0047C0A4[0] = 6;                                                      \
        D_0047C0A8[0] = 6;                                                      \
        D_0047C0AC[0] = 6;                                                      \
        D_0047C0B0[0] = 6;                                                      \
        D_0047C0C0[0] = 16.0f;                                                  \
        D_0047C0C4[0] = 16.0f;                                                  \
        func_00146630(buf, X, Y, e, NULL);                                      \
        D_0047C0C0[0] = 16.0f;                                                  \
        D_0047C0C4[0] = 16.0f;                                                  \
        D_0047C0A4[0] = 5;                                                      \
        D_0047C0A8[0] = 5;                                                      \
        D_0047C0AC[0] = 5;                                                      \
        D_0047C0B0[0] = 5;                                                      \
        D_0047C0CC[0] = sv;                                                     \
    }
/* the unit point of entry r: its last unit's f30 / f28 pair (`- 1u` keeps the -1 out of the load) */
static inline f32 *t2c_upt(T2CEnt *r)
{
    Unit88 *u = &D_004E5BE0.unit[r->f50[r->m - 1u]];
    if (u->flags & 0x20000) {
        return u->f30;
    }
    return u->f28;
}
/* case 0's two lines: newest first while the log is not full, else around the ring head */
static inline void t2c_list0(int x, int y, int e, T2CSrc *t, u8 p, char *buf)
{
    T2CIdx i;
    int k;

    if (t->f4->f1100 < 0x10) {
        i = 0;
        goto t2;
        b2:
        {
            T2CLog *l = t->f4;
            k = l->f1100 - (p - 1 + i) - 1;
            if (k >= 0 && (u32)k < l->f1100) {
                func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
            }
        }
        i++;
        t2:
        if (i < 2) {
            goto b2;
        }
    } else {
        i = 0;
        goto t3;
                b3:
        {
            int j = p - 1 + i;
            if (j >= 0) {
                T2CLog *l = t->f4;
                if ((u32)j < l->f1100) {
                    k = (l->f1104 - j + 0xF) & 0xF;
                    func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                    T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                }
            }
        }
        i++;
                t3:
        if (i < 2) {
            goto b3;
        }
    }
}
//== split
void func_002C04C0(int x, int y, int c, int d, int f, int e, int sel, T2CSrc *t, u8 p1, u8 p,
                   u8 unused, int skip)
{
    int ok;
    T2CEnt *r;
    f32 *pt;
    u8 n;
    T2CIdx i;
    int k;
    u64 *pk;
    char str[0x80];
    char buf[0x80];
    T2CMB m = D_0036CE50;
    T2CMat dm;
    QVec pos;

    ok = 1;
    pk = func_001051D0();
    pk[2] = 0x44 | ((u64)0x80 << 32);
    pk[3] = 0x43;
    func_00105310(pk, e);
    func_0030DBC0(x, y, c, d, f, 0x80, e);
    if (skip) {
        return;
    }
    switch (sel) {
    case 1:
        n = MIN(t->f0->f1700, 2);
        if (p1 == 1) {
            r = &D_004C7970.e[t->f0->f1700 - p - 1];
            if (r->n > 0) {
                func_002CEE80(&pos, r->pt[r->n - 1]);
            } else if (r->m > 0) {
                pt = t2c_upt(r);
                func_002CEE80(&pos, pt);
            }
            if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                if (r->n > 0) {
                    pt = r->pt[r->n - 1];
                } else if (r->m > 0) {
                    pt = t2c_upt(r);
                } else {
                    ok = 0;
                }
                if (ok && (pt[0] > 0.0f || pt[1] > 0.0f)) {
                    func_001914B0(&pos, pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 4 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            r = &D_004C7970.e[0];
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, r->f4);
            func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
            T2C_TEXT(str, x + 0x16, y + 0x31)
        } else {
            i = 0;
            goto t1;
        b1:
            k = p - 1 + i;
            if (k >= 0 && (u32)k < t->f0->f1700) {
                r = &D_004C7970.e[t->f0->f1700 - k - 1];
                func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, r->f4);
                func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
                T2C_TEXT(str, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
            }
            i++;
        t1:
            if (i < 2) {
                goto b1;
            }
        }
        {
            u32 nn = t->f0->f1700;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    case 0:
        n = MIN(t->f4->f1100, 2);
        if (p1 == 1) {
            u8 j = (t->f4->f1104 - p + 0xF) & 0xF;
            f32 *q = t->f4->r[j].pt;
            if (q[0] > 0.0f || q[1] > 0.0f) {
                func_002CEE80(&pos, q);
                if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                    func_001914B0(&pos, t->f4->r[j].pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 2 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, t->f4->r[0].f0);
            T2C_TEXT(t->f4->r[0].msg, x + 0x16, y + 0x31)
        } else {
            t2c_list0(x, y, e, t, p, buf);
        }
    j0:
        {
            u32 nn = t->f4->f1100;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    }
}
//== direct
void func_002C04C0(int x, int y, int c, int d, int f, int e, int sel, T2CSrc *t, u8 p1, u8 p,
                   u8 unused, int skip)
{
    int ok;
    T2CEnt *r;
    f32 *pt;
    u8 n;
    T2CIdx i;
    int k;
    u64 *pk;
    char str[0x80];
    char buf[0x80];
    T2CMB m = D_0036CE50;
    T2CMat dm;
    QVec pos;

    ok = 1;
    pk = func_001051D0();
    pk[2] = 0x44 | ((u64)0x80 << 32);
    pk[3] = 0x43;
    func_00105310(pk, e);
    func_0030DBC0(x, y, c, d, f, 0x80, e);
    if (skip) {
        return;
    }
    switch (sel) {
    case 1:
        n = MIN(t->f0->f1700, 2);
        if (p1 == 1) {
            r = &D_004C7970.e[t->f0->f1700 - p - 1];
            if (r->n > 0) {
                func_002CEE80(&pos, r->pt[r->n - 1]);
            } else if (r->m > 0) {
                pt = t2c_upt(r);
                func_002CEE80(&pos, pt);
            }
            if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                if (r->n > 0) {
                    pt = r->pt[r->n - 1];
                } else if (r->m > 0) {
                    pt = t2c_upt(r);
                } else {
                    ok = 0;
                }
                if (ok && (pt[0] > 0.0f || pt[1] > 0.0f)) {
                    func_001914B0(&pos, pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 4 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            r = &D_004C7970.e[0];
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, r->f4);
            func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
            T2C_TEXT(str, x + 0x16, y + 0x31)
        } else {
            i = 0;
            goto t1;
        b1:
            k = p - 1 + i;
            if (k >= 0 && (u32)k < t->f0->f1700) {
                r = &D_004C7970.e[t->f0->f1700 - k - 1];
                func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, r->f4);
                func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
                T2C_TEXT(str, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
            }
            i++;
        t1:
            if (i < 2) {
                goto b1;
            }
        }
        {
            u32 nn = t->f0->f1700;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    case 0:
        n = MIN(t->f4->f1100, 2);
        if (p1 == 1) {
            u8 j = (t->f4->f1104 - p + 0xF) & 0xF;
            f32 *q = t->f4->r[j].pt;
            if (q[0] > 0.0f || q[1] > 0.0f) {
                func_002CEE80(&pos, q);
                if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                    func_001914B0(&pos, t->f4->r[j].pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 2 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, t->f4->r[0].f0);
            T2C_TEXT(t->f4->r[0].msg, x + 0x16, y + 0x31)
        } else if (t->f4->f1100 < 0x10) {
            i = 0;
            goto t2;
                    b2:
            {
                T2CLog *l = t->f4;
                k = l->f1100 - (p - 1 + i) - 1;
                if (k >= 0 && (u32)k < l->f1100) {
                    func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                    T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                }
            }
            i++;
                    t2:
            if (i < 2) {
                goto b2;
            }
        } else {
            i = 0;
            goto t3;
        b3:
            {
                int j = p - 1 + i;
                if (j >= 0) {
                    T2CLog *l = t->f4;
                    if ((u32)j < l->f1100) {
                        k = (l->f1104 - j + 0xF) & 0xF;
                        func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                        T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                    }
                }
            }
            i++;
        t3:
            if (i < 2) {
                goto b3;
            }
        }
    j0:
        {
            u32 nn = t->f4->f1100;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    }
}

//== direct_ocf
#pragma push
#pragma opt_optimizecontrolflow off
void func_002C04C0(int x, int y, int c, int d, int f, int e, int sel, T2CSrc *t, u8 p1, u8 p,
                   u8 unused, int skip)
{
    int ok;
    T2CEnt *r;
    f32 *pt;
    u8 n;
    T2CIdx i;
    int k;
    u64 *pk;
    char str[0x80];
    char buf[0x80];
    T2CMB m = D_0036CE50;
    T2CMat dm;
    QVec pos;

    ok = 1;
    pk = func_001051D0();
    pk[2] = 0x44 | ((u64)0x80 << 32);
    pk[3] = 0x43;
    func_00105310(pk, e);
    func_0030DBC0(x, y, c, d, f, 0x80, e);
    if (skip) {
        return;
    }
    switch (sel) {
    case 1:
        n = MIN(t->f0->f1700, 2);
        if (p1 == 1) {
            r = &D_004C7970.e[t->f0->f1700 - p - 1];
            if (r->n > 0) {
                func_002CEE80(&pos, r->pt[r->n - 1]);
            } else if (r->m > 0) {
                pt = t2c_upt(r);
                func_002CEE80(&pos, pt);
            }
            if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                if (r->n > 0) {
                    pt = r->pt[r->n - 1];
                } else if (r->m > 0) {
                    pt = t2c_upt(r);
                } else {
                    ok = 0;
                }
                if (ok && (pt[0] > 0.0f || pt[1] > 0.0f)) {
                    func_001914B0(&pos, pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 4 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            r = &D_004C7970.e[0];
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, r->f4);
            func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
            T2C_TEXT(str, x + 0x16, y + 0x31)
        } else {
            i = 0;
            goto t1;
        b1:
            k = p - 1 + i;
            if (k >= 0 && (u32)k < t->f0->f1700) {
                r = &D_004C7970.e[t->f0->f1700 - k - 1];
                func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, r->f4);
                func_00120820((u8 *)str, D_0038E510, r->f70, D_00381FA0[r->f3]);
                T2C_TEXT(str, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
            }
            i++;
        t1:
            if (i < 2) {
                goto b1;
            }
        }
        {
            u32 nn = t->f0->f1700;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    case 0:
        n = MIN(t->f4->f1100, 2);
        if (p1 == 1) {
            u8 j = (t->f4->f1104 - p + 0xF) & 0xF;
            f32 *q = t->f4->r[j].pt;
            if (q[0] > 0.0f || q[1] > 0.0f) {
                func_002CEE80(&pos, q);
                if (!t2c_hide(&((T2CStg *)D_0058DBA0)[D_005C4D34[0]].f283)) {
                    func_001914B0(&pos, t->f4->r[j].pt);
                    m.e.w.x = pos.x;
                    m.e.w.y = pos.y;
                    m.e.w.z = pos.z;
                    m.e.w.w = pos.w;
                    t2c_rot(&dm, &m, D_005C4D2C[0]);
                    func_00205BD0(7, &dm);
                    D_005C4D2C[0] += 0.05f;
                }
            }
            func_0030F810(x + 8, y + 2 + (n == 1 ? 0x1D : 0), 0, 0x1AA, 0x32, 0x80, e);
        }
        if (n == 1) {
            func_00314CC0(x + 0x16, y + 0x23, 0xC, e, 6, t->f4->r[0].f0);
            T2C_TEXT(t->f4->r[0].msg, x + 0x16, y + 0x31)
        } else if (t->f4->f1100 < 0x10) {
            i = 0;
            goto t2;
                    b2:
            {
                T2CLog *l = t->f4;
                k = l->f1100 - (p - 1 + i) - 1;
                if (k >= 0 && (u32)k < l->f1100) {
                    func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                    T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                }
            }
            i++;
                    t2:
            if (i < 2) {
                goto b2;
            }
        } else {
            i = 0;
            goto t3;
        b3:
            {
                int j = p - 1 + i;
                if (j >= 0) {
                    T2CLog *l = t->f4;
                    if ((u32)j < l->f1100) {
                        k = (l->f1104 - j + 0xF) & 0xF;
                        func_00314CC0(x + 0x16, y + 6 + (1 - i) * 0x3A, 0xC, e, 6, l->r[k].f0);
                        T2C_TEXT(t->f4->r[k].msg, x + 0x16, y + 0x14 + (1 - i) * 0x3A)
                    }
                }
            }
            i++;
        t3:
            if (i < 2) {
                goto b3;
            }
        }
    j0:
        {
            u32 nn = t->f4->f1100;
            if (nn == 0) {
                nn = 1;
            }
            func_001A8860(x + 0x1BC, y + 8, 0, 0x10, 0x60, 0x80, nn, 1, nn - 1 - p, e);
        }
        break;
    }
}
#pragma pop
