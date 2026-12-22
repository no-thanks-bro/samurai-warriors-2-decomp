/* Draws the ring of character pictures: each picture's place on a closed path of four Bezier
   segments, sorted back to front, then the item label and the two blinking frames.
   func_002AC6E0 (SceneCharaSel, 0x2AC6E0, 0xE40, VU0) -- MATCH, batch 322 Part A (was parked at
   68.5%, batch 111).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneCharaSel__func_002AC6E0.c
   Edits outside the function:
   - none in config/units.csv: the unit's .rodata range 0x38D8F0-0x38DB90 already holds the two
     jump tables (jtbl_0038D8F0 / jtbl_0038D960);
   - its prototype becomes static (check_fixes.py does it; the only caller is func_002AF680 of
     this unit);
   - the head below brings the types CsSort / CsMat, the prototype of func_00118670, the
     extern D_0038D7C0, the inlines cs_slot / cs_xy and the macro CS_SEG;
   - nonmatching/SceneCharaSel/func_002AD970.c (parked) has the same cs_slot: delete its copy when
     this file goes in;
   - the unit's header comment and the comment above the INCLUDE_ASM line still call it parked. */
/* the sort record of func_00118670 (tu_00118670.c T118Rec) */
typedef struct {
    f32 key;            /* 0x0 */
    int idx;            /* 0x4 */
    int pad[2];
} CsSort;
typedef struct { QVec r[4]; } CsMat;
void func_00118670(int n, CsSort *e);       /* tu_00118670: sorts by the key */
extern const s16 D_0038D7C0[13][2];         /* .rodata control points of the ring (x, y) */

/* the item slot of character c (0x18 = none) */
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

/* the control points of path segment k */
#define CS_SEG(k)                                                   \
    for (j = 0; j < 4; j++) {                                       \
        m.r[j].x = D_0038D7C0[(k) * 3 + j][0];                      \
        m.r[j].y = D_0038D7C0[(k) * 3 + j][1];                      \
        m.r[j].z = 0.0f;                                            \
        m.r[j].w = 0.0f;                                            \
    }

//@ func_002AC6E0 0x2ac6e0
//== fix
static void func_002AC6E0(void)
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
    f32 a;
    f32 step;
    f32 u;
    f32 f;
    f32 s;
    int i;
    int j;
    int k;
    int img;
    int id;
    int mode;
    u8 a0v;
    u8 c;

    if (w->dir == 3) {
        t = 1.0f - w->timer / 15.0f;
    } else if (w->dir == 4) {
        t = w->timer / 15.0f;
    } else {
        t = w->timer / 15.0f;
    }
    step = 4.0f / w->n;
    for (i = 0; w->n > i; i++) {
        a = step * i;
        if (w->dir == 1) {
            a = step * (i + t);
        } else if (w->dir == 2) {
            a = step * (i - t);
        } else if (w->dir == 3) {
            a = t * (step * i);
        } else if (w->dir == 4) {
            a = t * (step * i);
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
        vu0CopyMatrix(&m2, &m);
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
    for (i = 0; w->n > i; i++) {
        k = ents[i].idx;
        f = (f32)i / w->n;
        sc = 0.3f + 0.4f * f;
        mode = 2;
        a0v = 0;
        alpha = 96.0f + 32.0f * f;
        if (i >= w->n / 2) {
            mode = 1;
            alpha = 64.0f + 64.0f * f;
        }
        if (k == 0) {
            mode = 0;
            alpha = 0x80;
            if (w->dir == 1 || w->dir == 2) {
                sc = 0.7f + 0.3f * (1.0f - t);
                a0v = 128.0f * (1.0f - t);
            } else {
                sc = 0.7f + 0.3f * t;
                a0v = 128.0f * t;
            }
        }
        id = w->list[(w->cur + k) % w->n];
        img = id * 3 + 0x1A;
        func_001B1AF0(w->buf, img, &wd, &ht);
        rect[k][0] -= (s16)(sc * D_0038D800[id][0]);
        rect[k][1] -= (s16)(sc * D_0038D800[id][1]);
        rect[k][2] = wd * sc;
        rect[k][3] = ht * sc;
        func_002A9410(img, rect[k], id, alpha, a0v, mode, sc);
    }
    if (D_004E2DC0[0] == 0 && (w->phase == 9 || w->phase == 0xA)) {
        {
            CsWork *const v = &W;
            id = v->list[v->cur];
        }
        r2[0] = 0x51;
        r2[1] = 0xFA;
        r2[2] = 0x78;
        r2[3] = 0x4C;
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
