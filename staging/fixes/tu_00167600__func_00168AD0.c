/* Sets up a character's model draw: its alpha, the GS packets, the weapon slots and the closing packet.
   func_00168AD0 (0x168AD0, 0x7E0), MATCH (batch 324, Part I; was parked at 84.8%). The alpha is 0x80 for a player, else
   f14D, dimmed for the troops of the battle of D_004C3F70 / D_004C3F74 and while D_0039C4A8 counts.
   Edits outside the function: none (types, externs, local prototypes, one macro and two inlines in the head). No pragma. */
typedef struct { u8 pad00[0x2F]; u8 f2F; } T8M1E8;
typedef struct { u8 pad000[0x1E8]; T8M1E8 *f1E8; } T8Mi;

extern Chara *D_004C3F70[];   /* .bss (tu_00161620's records; not gp-relative) */
extern Chara *D_004C3F74[];
extern u32 D_005BD9C0[];    /* .bss, per side (tu_00151020.c) */
extern int D_0039C4A8;      /* .sbss */
extern QVec D_00484300;     /* .bss (types.h) */

void func_0025C5E0(u8 ch, u8 v);                     /* tu_00258A10.c */
void func_002AF950(Chara *o);                        /* tu_002AF810.c (T2AFChr *) */
void func_0014F4B0(void *m, u8 a);                   /* tu_00147B30.c (T147Inst2 *) */
void func_0016F0D0(void *w, u8 a);                   /* tu_0016E9E0.c (T16EWpn *) */
void func_0016F330(void *w, void *a, void *b, void *c);  /* tu_0016E9E0.c */
void func_0016F6D0(void *w, void *a, void *b);       /* tu_0016E9E0.c */
void func_0014FD40(void *m);                         /* tu_00147B30.c (T147Inst *) */
void func_002F3BC0(void *m);                         /* HorseModel.c (ModelInst **) */

#define T8_PKT SPR(u32 *, 0x158)
#define T8_PKT32(v) (*T8_PKT++ = (v))

/* side c is 2 or 3 */
static inline int t8_troop(u8 c)
{
    u32 k = c;
    int r = k >= 2;

    if (r) {
        r = k < 4;
    }
    return r;
}

/* the alpha before any dimming */
static inline u8 t8_alpha(Chara *o, u8 c)
{
    return c < 2 ? 0x80 : o->f14D;
}

//@ func_00168AD0 0x168AD0
//== fix
void func_00168AD0(Chara *o, int k)
{
    int sh = 0;
    s8 boss;
    u8 c;
    int i;
    u8 a;
    int n;
    int fl;
    u32 *q;
    u64 *g;
    f32 f;
    f32 h;
    u8 nb;

    boss = o->b19C_7;
    if (boss && o->f15A == 3) {
        sh = 1;
    }
    if (o->b19D_3) {
        return;
    }
    c = o->f14E;
    a = t8_alpha(o, c);
    if (k) {
        if (!(c < 2) && o->b198_3 && !(c < 2) && !t8_troop(c)) {
            a = 0;
        }
        if (boss) {
            a = 0;
        }
    } else if (D_0039C4A8 != 0) {
        Chara *e0 = D_004C3F70[0];
        Chara *e1 = D_004C3F74[0];
        if (o != e0 && o != e1) {
            int sp = o->f118 == 0x3C;
            if (!sp || (e0 != o->m.fAC && e1 != o->m.fAC)) {
                if (o->b198_3) {
                    u8 v = sp ? 0x40 : 0x20;
                    if (v < a) {
                        a = v;
                    }
                } else if (o->b19F_2) {
                    f = 1.0f - (u32)D_0039C4A8 / 120.0f;
                    if (f < 0.75f) {
                        h = 0.0f;
                    } else {
                        f = (f - 0.75f) / 0.25f;
                        f = 1.0f > f ? f : 1.0f;
                        h = 0.0f > f ? 0.0f : f;
                    }
                    a = (u8)(a * h);
                }
            }
        }
    } else if (o->b198_3) {
        if (c < 2) {
            a = 0;
        } else if (a > 0x20) {
            a = 0x20;
        }
    }
    if (k) {
        if (D_005BD9C0[(u8)c] & 0x3E640) {
            func_0025C5E0(c, a);
        }
        if (!(a & 0xFF) || o->f14E < 2) {
            func_001CF6C0(o->f14E);
        }
    }
    func_002AF950(o);
    n = sh ? 2 : 1;
    q = T8_PKT;
    q[0] = (n + 1) | 0x10000000;
    q[1] = 0;
    T8_PKT = q + 2;
    T8_PKT32(0);
    T8_PKT32((n + 1) | 0x50000000);
    g = (u64 *)T8_PKT;
    *g++ = (u64)(u32)n | 0x1000000000008000;
    *g++ = 0xE;
    if (a < 0x80) {
        *g++ = 0x5001B;
    } else {
        *g++ = (u64)((T8Mi *)o->f11C)->f1E8->f2F << 4 | 0x5000B;
    }
    *g++ = 0x47;
    if (sh) {
        if (o->f186 < 0x80) {
            *g++ = 0x44;
        } else {
            *g++ = 0x48;
        }
        *g++ = 0x42;
    }
    T8_PKT = (u32 *)g;
    nb = o->f186;
    f = (f32)nb;
    q = T8_PKT;
    *q++ = 0x10000001;
    *q++ = 0;
    T8_PKT = q;
    T8_PKT32(0);
    T8_PKT32(0x6C010001);
    D_00484300.w = (f32)nb;
    vu0FTOI4Vector(T8_PKT, &D_00484300);
    T8_PKT += 4;
    func_0014F4B0((void *)o->f11C, a);
    for (i = 0; i < 4; i++) {
        if (!(o->m.f30->f1C & (1 << (i + 0x15))) && T167W(o)[i].b4C_0) {
            func_0016F0D0(&T167W(o)[i], a);
            if (T167_IN(T167W(o)[i].f48, 0x30, 8)) {
                fl = o->m.f30->f1C;
                if (fl & 0x2000) {
                    func_0016F330(&T167W(o)[i], func_00169350(o, 0x12), func_00169350(o, 0x15), func_00169350(o, 0x14));
                } else if (fl & 0x1000) {
                    func_0016F330(&T167W(o)[i], func_00169350(o, 0x13), func_00169350(o, 0x15), func_00169350(o, 0x14));
                }
            }
            if (T167_IN(T167W(o)[i].f48, 0x14, 8) && (o->m.f30->f1C & 0x3000)) {
                func_0016F6D0(&T167W(o)[i], func_00169350(o, 0x15), func_00169350(o, 0x14));
            }
        }
    }
    if (*(void **)o->pad134 != NULL) {
        func_0014FD40(*(void **)o->pad134);
    }
    if (o->f118 == 0x3C && o->f180 < 0x10) {
        func_002F3BC0(o->pad1A0);
    }
    if (sh) {
        q = T8_PKT;
        q[0] = 0x10000002;
        q[1] = 0;
        T8_PKT = q + 2;
        T8_PKT32(0);
        T8_PKT32(0x50000002);
        g = (u64 *)T8_PKT;
        g[0] = 0x1000000000008001;
        g[1] = 0xE;
        g[2] = 0x44;
        g[3] = 0x42;
        T8_PKT = (u32 *)(g + 4);
    }
    q = T8_PKT;
    q[0] = 0x10000000;
    q[1] = 0;
    T8_PKT = q + 2;
    T8_PKT32(0x13000000);
    T8_PKT32(0);
}
