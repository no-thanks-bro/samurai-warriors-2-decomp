/* func_002AC6E0 (0x2AC6E0, 0xE40, VU0) -- PARKED, batch 111: best 68.5% (387 bad, comp 934 vs
   orig 912) after 3 runs (the queue's 70%-after-3-runs rule).
   The character carousel of the list screen: every list entry i < W.n on a closed Bezier path of
   four cubic segments (the 13 control points D_0038D7C0[13][2], segment k = points 3k..3k+3),
   moved by W.timer / 15 in the step direction W.dir; the entries sorted by their y
   (func_00118670, an insertion sort of 16-byte {key, idx} records; entry 0 = 448 = in front),
   then drawn back to front with func_002A9410 (scale 0.3 + 0.4 f, alpha 96 + 32 f / 64 + 64 f,
   entry 0: alpha 0x80, scale 0.7 + 0.3 t); in phases 9 / 10 (mode 0) the "new" / "owned twice"
   label by the item count CGS->f254A[cs_slot(id)][1] (two 26-case slot switches - the parked
   func_002AD970's inline, jtbl_0038D960 / jtbl_0038D8F0, the later switch's table first); in
   the list phases two blinking frames (vu0Micro00, func_002A76E0).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants nonmatching/SceneCharaSel/func_002AC6E0.c --short
   Exact already: the prologue / frame (0x3E0, s0-s7 + fp, f20 = t, f21 = scale): `CsWork *const w
   = &W;` at function scope (s1), every local in this declaration order (alpha .. m2: the stack
   offsets are the original's), sc declared before t; vu0ApplyMatrix written in the body - inside
   an inline it is a `jal` (run 2 -> 3: 59% -> 68%) - after the by-value copy `m2 = m;` (the
   original's lq / sq x 4 into sp+0xB0); the Bezier weights `u * u * u`, `3.0f * a * u * u` ...
   (operand order exact); the wrap and segment tests spelled `4.0f < a`, `0.0f > a`, `4.0f <= a`,
   `1.0f >= a` (compare / branch exact); the segment copies as CS_SEG loops with the enum counter
   CsIdx (b test, no strength reduction - exact shape); the second loop's arithmetic.
   Rodata: the unit's range is 0x38D8F0-0x38DB90 since batch 111 (was 0x38DB20-0x38DB90), so this
   function's two jump tables can come from C; the build is OK with it while the function is
   asm. D_0038D7C0 stays an extern (not in the range); D_0038D800 is shared with tu_002F9D10.
   Remaining (leads, in order):
   1. First loop register allocation: the original hoists &x into fp (`beqz fp` = the inline's
      x test) but computes &y fresh (`addiu a2, sp, 0x3C8`), and hoists &m2 / &m / &res / &wts
      into v1 / v0 / t9 / s7, the constants 1..4 into s6 / s5 / s3 / s2 and the eight table
      pointers into t7 / s0 / t6 / t5 / t4 / t3 / t2 / a1. Ours hoists &x into s7, &y into fp,
      the constants into t3..t0, and keeps the table pointers in a2 / a3 fresh per segment. Try:
      cs_xy with only x's pointer as a parameter (y stored directly), `int *px = &x;` as a
      function local, x / y declared in the other order; the segment loops as one inline with a
      `const s16 (*p)[2]` argument (the eight pointers would then be two per call).
   2. Second loop: the original keeps `id * 3 + 0x1A` in s3 (computed once: an `img` local used
      for func_001B1AF0 and func_002A9410) and id in s2, a0v in s6 (ours s2); the k == 0 block's
      `if (dir == 1 || dir == 2)` arms are scheduled differently (check the || spelling / an if
      on the else arm first).
   3. The end part (phases 9 / 10, the two blinking frames) was not looked at in detail. */
//@ func_002AC6E0 0x2ac6e0
/* the sort record of func_00118670 (insertion sort by key, 0x10) */
typedef struct {
    f32 key;            /* 0x0 */
    int idx;            /* 0x4 */
    int pad[2];
} CsSort;
typedef struct { QVec r[4]; } CsMat;
typedef enum { CS_I0 } CsIdx;
void func_00118670(int n, CsSort *e);
extern const s16 D_0038D7C0[13][2];

static inline int cs_slot(int c)
{
    int s = 0;

    switch (c) {
    case 0:
        s = 0;
        break;
    case 1:
        s = 1;
        break;
    case 2:
        s = 2;
        break;
    case 3:
        s = 3;
        break;
    case 4:
        s = 4;
        break;
    case 5:
        s = 5;
        break;
    case 6:
        s = 0x18;
        break;
    case 7:
        s = 6;
        break;
    case 8:
        s = 7;
        break;
    case 9:
        s = 8;
        break;
    case 0xA:
        s = 9;
        break;
    case 0xB:
        s = 0xA;
        break;
    case 0xC:
        s = 0x18;
        break;
    case 0xD:
        s = 0xB;
        break;
    case 0xE:
        s = 0xC;
        break;
    case 0xF:
        s = 0xD;
        break;
    case 0x10:
        s = 0xE;
        break;
    case 0x11:
        s = 0xF;
        break;
    case 0x12:
        s = 0x10;
        break;
    case 0x13:
        s = 0x11;
        break;
    case 0x14:
        s = 0x12;
        break;
    case 0x15:
        s = 0x13;
        break;
    case 0x16:
        s = 0x14;
        break;
    case 0x17:
        s = 0x15;
        break;
    case 0x18:
        s = 0x16;
        break;
    case 0x19:
        s = 0x17;
        break;
    }
    return s;
}

/* the vector's x / y as ints */
static inline void cs_xy(QVec *v, int *x, int *y)
{
    if (x != NULL) {
        *x = v->x;
    }
    if (y != NULL) {
        *y = v->y;
    }
}

#define CS_SEG(k)                                                   \
    for (j = 0; j < 4; j++) {                                       \
        m.r[j].x = D_0038D7C0[(k) * 3 + j][0];                      \
        m.r[j].y = D_0038D7C0[(k) * 3 + j][1];                      \
        m.r[j].z = 0.0f;                                            \
        m.r[j].w = 0.0f;                                            \
    }
//== best
void func_002AC6E0(void)
{
    u8 alpha;
    int wd;
    int ht;
    u8 col[4];
    int x;
    int y;
    s16 r2[4];
    s16 rect[0x1A][4];
    CsSort ents[0x1A];
    QVec wts;
    QVec res;
    CsMat m;
    CsMat m2;
    CsWork *const w = &W;
    f32 sc;
    f32 t;
    f32 step;
    f32 a;
    f32 u;
    f32 f;
    f32 s;
    int i;
    CsIdx j;
    int k;
    int id;
    u8 a0v;
    u8 c;
    int mode;

    if (w->dir == 3) {
        t = 1.0f - w->timer / 15.0f;
    } else if (w->dir == 4) {
        t = w->timer / 15.0f;
    } else {
        t = w->timer / 15.0f;
    }
    step = 4.0f / w->n;
    for (i = 0; i < w->n; i++) {
        a = step * i;
        if (w->dir == 1) {
            a = step * (i + t);
        } else if (w->dir == 2) {
            a = step * (i - t);
        } else if (w->dir == 3) {
            a = t * a;
        } else if (w->dir == 4) {
            a = t * a;
        }
        if (4.0f < a) {
            a -= 4.0f;
        } else if (0.0f > a) {
            a += 4.0f;
        }
        if (0.0f > a) {
            a += 4.0f;
        }
        if (4.0f <= a) {
            a -= 4.0f;
        }
        if (1.0f >= a) {
            CS_SEG(0)
        } else if (2.0f >= a) {
            a -= 1.0f;
            CS_SEG(1)
        } else if (3.0f >= a) {
            a -= 2.0f;
            CS_SEG(2)
        } else if (4.0f >= a) {
            a -= 3.0f;
            CS_SEG(3)
        }
        u = 1.0f - a;
        wts.x = u * u * u;
        wts.y = 3.0f * a * u * u;
        wts.z = 3.0f * a * a * u;
        wts.w = a * a * a;
        m2 = m;
        vu0ApplyMatrix(&res, &m2, &wts);
        cs_xy(&res, &x, &y);
        rect[i][0] = x;
        rect[i][1] = y;
        if (i == 0) {
            ents[i].key = 448.0f;
        } else {
            ents[i].key = rect[i][1];
        }
        ents[i].idx = i;
    }
    func_00118670(w->n, ents);
    for (i = 0; i < w->n; i++) {
        k = ents[i].idx;
        f = (f32)i / w->n;
        sc = 0.3f + 0.4f * f;
        alpha = 96.0f + 32.0f * f;
        mode = 2;
        a0v = 0;
        if (i >= w->n / 2) {
            alpha = 64.0f + 64.0f * f;
            mode = 1;
        }
        if (k == 0) {
            alpha = 0x80;
            mode = 0;
            if (w->dir == 1 || w->dir == 2) {
                a0v = 128.0f * (1.0f - t);
                sc = 0.7f + 0.3f * (1.0f - t);
            } else {
                a0v = 128.0f * t;
                sc = 0.7f + 0.3f * t;
            }
        }
        id = w->list[(w->cur + k) % w->n];
        func_001B1AF0(w->buf, id * 3 + 0x1A, &wd, &ht);
        rect[k][0] -= (s16)(sc * D_0038D800[id][0]);
        rect[k][1] -= (s16)(sc * D_0038D800[id][1]);
        rect[k][2] = wd * sc;
        rect[k][3] = ht * sc;
        func_002A9410(id * 3 + 0x1A, rect[k], id, alpha, a0v, mode, sc);
    }
    if (D_004E2DC0[0] == 0 && (w->phase == 9 || w->phase == 0xA)) {
        r2[0] = 0x51;
        r2[1] = 0xFA;
        r2[2] = 0x78;
        r2[3] = 0x4C;
        {
            CsWork *const v = &W;
            id = v->list[v->cur];
        }
        if (w->dir == 3) {
            t = 1.0f - t;
        }
        if (CGS->f254A[cs_slot(id)][1] == 5) {
            func_002A7550(0x49, r2, 128.0f * (1.0f - t), 0, 1);
        } else if (CGS->f254A[cs_slot(id)][1] >= 2) {
            func_002A7550(0x4A, r2, 128.0f * (1.0f - t), 0, 1);
        }
    }
    if (w->phase == 9 || w->phase == 0xA || w->phase == 0xD || w->phase == 0xE || w->phase == 0x10) {
        func_001B4EF0(&w->lerp[20], r2, &alpha, 0, 1.0f);
        s = vu0Micro00(3.1415927f * ((f32)((u32)func_00102090() % 60) / 60.0f));
        c = 64.0f + 128.0f * s;
        col[0] = c;
        col[1] = c;
        col[2] = c;
        col[3] = 0x80;
        func_002A76E0(0x4D, r2, col, 1.0f, 1.0f, 0, 1);
        func_001B4EF0(&w->lerp[21], r2, &alpha, 0, 1.0f);
        func_002A76E0(0x4E, r2, col, 1.0f, 1.0f, 0, 1);
    }
}
