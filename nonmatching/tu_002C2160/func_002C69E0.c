/* func_002C69E0 (0x2C69E0, 0x8B0) -- PARKED, batch 201: best 98.7% (14 bad, 556 insns for 556).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants nonmatching/tu_002C2160/func_002C69E0.c --short
   Diff class: scheduling only - every register exact, the same two residuals as the parked
   sibling func_002C7350 (its header lists the forms tried there).
   The page of player p's own item (StatePostBattle.c's draw calls it with &W.d[p]): the title
   through func_001B03C0(func_0019D340(id), func_0019D310(id), ...), the item frames (D_0038E6E0 /
   0x38E6F0 with images D_0038E7D0), the level bars (func_002C4DA0 / 0x2C4840, with a copy from
   func_00310830 once W.f344 >= 6), the four icons of D_0038E610 / 0x38E690, the four numbers of
   D_0038E630 (W.cnt while W.f344 is 1..4, d->f50 / f54 / f58 / f5C after), the transfer at 5
   and the roll-up steps (1 -> 2 -> 3 -> 4 -> 5) of the jump table jtbl_0038E950.
   What decided the shape (10 runs):
   - `case 0: break;` in the final switch: without it MWCC builds a compare chain, with it the
     original's 9-entry jump table - and every register of the function falls into place
     (76.1% -> 96.4%);
   - the third icon loop with its own counter j (as in func_002C7350; 96.4% -> 98.4%);
   - step 4 `W.f385 = 0;` before `W.f344++;` (98.7%);
   - declaration order of the scalars and the spellings of the title call change nothing.
   Residual (14 bad): (1) in the three icon loops the original sets t2 = 0x80 (func_002C2F70's
   u8 argument) before `addiu a2, x, -2`; (2) in the four else arms the original issues `lui
   (D_0038E630 + 8k)` before the stack argument `sd zero, 0(sp)`. Also tried: func_002C2F70
   called through a cast with an int / s16 / u32 last parameter (95.6%: the cast adds code).
   Next: solve the pair on whichever sibling first (func_002C7350, this one, the asm
   func_002C5FC0 / 0x2C5390 have the same loops) - the answer should carry over. */
//@ func_002C69E0 0x2C69E0
typedef struct {
    u8 f0;
    u8 pad1[11];
} T2C2Def;
extern T2C2Def D_00379F10[];
extern char *D_00381F40[];
extern int D_0038E610[][2];
extern int D_0038E630[][2];
extern int D_0038E690[];
extern int D_0038E6E0[][2];
extern int D_0038E6F0[][2];
extern int D_0038E7D0[];
void func_00315170(void *b, int x, int y, int w, int h, int k, int id);
void func_00314810(int v, int a, int x, int y, int z, int w, int h, int alpha, int b);
int func_003149E0(T2C2Cnt *c);
void func_00310830(int id, u8 *p);
void func_002C4DA0(u32 *a, u32 *b, int mode, u8 c);
void func_002C4840(T2C2Lv *a, T2C2Lv *b);
void func_002CC990(void);
static void func_002C50D0(void);
static inline void t2c_title(int id)
{
    func_001B03C0(func_0019D340(id), func_0019D310(id), 0xEC, 0x40, 0, 0, 6, 0x15, 0x80, 20.0f, 20.0f);
}
#define T2C2_ICO_I ((void (*)(CpBuf *, int, int, int, int, int, int))func_002C2F70)
#define T2C2_ICO_S ((void (*)(CpBuf *, int, int, int, int, int, s16))func_002C2F70)
#define T2C2_ICO_U ((void (*)(CpBuf *, int, int, int, int, int, u32))func_002C2F70)
#define T2C2_NUM4(v, k) func_00314810(v, 0, D_0038E630[k][0], D_0038E630[k][1], 0, 0x10, 0x10, 0x80, 0)
//== best
void func_002C69E0(void *a, CpBuf *b, CpBuf *c, int p, T2C2D *d)
{
    T2C2Lv lv;
    int id;
    int i;
    int j;
    int n;
    u32 t;

    id = ((GameState *)&D_004DEAB0)->f43D0[p].f0;
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x15;
    func_00310390(0x18, 0x139, 0, 0xC4, 8, 0x80, 0);
    func_001B03C0(func_0019D340(id), func_0019D310(id), 0xEC, 0x40, 0, 0, 6, 0x15, 0x80, 20.0f, 20.0f);
    func_00315170(a, 0xEC, 0x5E, 0x14, 0x14, 0, id);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(D_00381F40[D_00379F10[id].f0], 0x104, 0x61, 0x98, 0x10, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_001B1890(c, id, 0x1A0, 0x64, 0, 0x48, 0x52, 0x80, 0, 0);
    for (i = 0; i < 2; i++) {
        func_002C2F70(b, D_0038E7D0[i], D_0038E6E0[i][0] - 2, D_0038E6E0[i][1] - 2, 0, 0, 0x80);
    }
    for (i = 0; i < 8; i++) {
        func_002C2F70(b, D_0038E7D0[i + 2], D_0038E6F0[i][0] - 2, D_0038E6F0[i][1] - 2, 0, 0, 0x80);
    }
    if (W.f344 < 6) {
        func_002C4DA0(&d->f24, &d->f24, 0, id);
        func_002C4840((T2C2Lv *)&d->f24, (T2C2Lv *)&d->f24);
    } else {
        func_00310830(id, (u8 *)&lv);
        func_002C4DA0(&d->f24, (u32 *)&lv, 0, id);
        func_002C4840((T2C2Lv *)&d->f24, &lv);
    }
    for (j = 0; j < 4; j++) {
        func_002C2F70(b, D_0038E690[j], D_0038E610[j][0] - 2, D_0038E610[j][1] - 2, 0, 0, 0x80);
    }
    if (W.f344 > 0) {
        if (W.f344 == 1) {
            T2C2_NUM4(W.cnt.f0, 0);
        } else {
            T2C2_NUM4(d->f50, 0);
        }
        if (W.f344 == 2) {
            T2C2_NUM4(W.cnt.f0, 1);
        } else if (W.f344 > 2) {
            T2C2_NUM4(d->f54, 1);
        }
        if (W.f344 == 3) {
            T2C2_NUM4(W.cnt.f0, 2);
        } else if (W.f344 > 3) {
            T2C2_NUM4(d->f58, 2);
        }
        if (W.f344 == 4) {
            T2C2_NUM4(W.cnt.f0, 3);
        } else if (W.f344 > 4) {
            T2C2_NUM4(d->f5C, 3);
        }
        if (W.f344 == 5) {
            n = d->f60;
            if (n > 0x6F) {
                n = 0x6F;
            }
            t = d->f28 + n;
            if (t > 99999) {
                t = 99999;
            }
            d->f28 = t;
            d->f60 -= n;
            if (d->f60 <= 0 || d->f28 >= 99999) {
                if (d->f68) {
                    func_002C50D0();
                    func_002CC990();
                    func_002C4460();
                }
                W.f344 = 7;
            }
            if (W.f385 % 2 == 0) {
                func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            W.f385++;
        } else if (W.f344 > 5) {
            W.f38C = func_002CC9B0(b, 0);
        }
    }
    if (!func_003149E0(&W.cnt)) {
        switch (W.f344) {
        case 0:
            break;
        case 1:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 5;
            W.f344++;
            n = d->f54 / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f54, n <= 0 ? 1 : n);
            break;
        case 2:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 5;
            W.f344++;
            n = d->f58 / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f58, n <= 0 ? 1 : n);
            break;
        case 3:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 0xF;
            W.f344++;
            n = d->f5C / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f5C, n <= 0 ? 1 : n);
            break;
        case 4:
            if (--W.f37F > 0) {
                break;
            }
            W.f385 = 0;
            W.f344++;
            break;
        case 8:
            break;
        }
    }
    D_0047C0B8[0] = 1;
}
