/* func_002C7350 (0x2C7350, 0x800) -- PARKED, batch 193: best 99.0% (10 bad, 512 insns for 512).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants nonmatching/tu_002C2160/func_002C7350.c --short
   Diff class: scheduling only - five single instructions one slot off, every register exact.
   The experience page of player p (StatePostBattle.c's draw calls it with &W.d[p]): the own
   item's name / kind / icon (font state, func_0019D260, func_00315170, func_001B1890), the
   frames of D_0038E6E0 / 0x38E6F0 with images D_0038E7D0, the level bars (func_002C4DA0 /
   0x2C4840 with the record d->f24, or with a copy from func_00310830 once W.f344 >= 6), the
   labels of D_0038E650 / 0x38E6A0, the three numbers of D_0038E670 (the counter W.cnt while
   W.f344 is 1 / 2 / 4, the final values d->f50 / f54 / f5C after), the transfer of d->f60 into
   d->f28 at W.f344 5 (at most 0x6F a frame, capped at 99999, sound 3 every other frame,
   W.f344 = 7 when done), W.f344 >= 6 the W.f360 sequence (func_002CC9B0), then the roll-up
   steps of W.f344 (1 -> 2 -> 4 -> 5) when the counter is done.
   What decided the shape (11 runs + the pragma sweep, 58 versions, nothing better):
   - the compares written as the original's branch form: `> 2`, `> 4`, `> 5`, `n > 0x6F`,
     `t > 99999` (`slti / sltu at`); `>= 3` etc. give `slti v0` (92.2% -> 96.9%);
   - the third loop with its own counter j (`i` again: the counter and the two pointers in
     s0 / s4 / s3 instead of s4 / s3 / s0, 96.9% -> 99.0%);
   - T2C2Lv lv declared before buf (stack 0x100 / 0x80); d->f28 u32 (sltu).
   Residual (10 bad): (1) in both icon loops the original sets t2 = 0x80 (u8 argument of
   func_002C2F70) before `addiu a2, x, -2`; ours the other way round. Tried: an inline wrapper
   with the - 2 inside, `+ -2`, `- 2U`, `(u8)0x80`, x through a local (single / two-definition),
   y first through a local (97.9%), a volatile read of x - none moves it. (2) In the three
   else arms (`d->f50` / f54 / f5C) the original issues `lui (D_0038E670)` before the stack
   argument store `sd zero, 0(sp)`; ours stores first (the == arms with W.cnt.f0 match). Tried:
   the call through an inline, a pointer to the table row (95.1%), the table x / the value in a
   local first (one or two definitions, 95.5-97.5%), a volatile read of the table x.
   Next: compare with the sibling asm pages func_002C5390 / 0x2C5FC0 / 0x2C69E0 (same loops on D_0038E6F0 / D_0038E7D0) when
   one of them is written. */
//@ func_002C7350 0x2c7350
//== best
typedef struct {
    u8 f0;
    u8 pad1[11];
} T2C2Def;
extern T2C2Def D_00379F10[];
extern char *D_00381F40[];
extern int D_0038E650[][2];
extern int D_0038E670[][2];
extern int D_0038E6A0[];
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
#define T2C2_NUM(v, k) func_00314810(v, 0, D_0038E670[k][0], D_0038E670[k][1], 0, 0x10, 0x10, 0x80, 0)
static inline void t2c_ico(CpBuf *b, int i, int x, int y)
{
    func_002C2F70(b, i, x - 2, y - 2, 0, 0, 0x80);
}
#define T2C2_NUMB(v, k) T2C2_NUM(v, k)

void func_002C7350(void *a, CpBuf *b, CpBuf *c, int p, T2C2D *d)
{
    T2C2Lv lv;
    u8 buf[0x80];
    int id;
    int i;
    int j;
    int n;
    u32 t;
    int x;
    id = ((GameState *)&D_004DEAB0)->f43D0[p].f0;
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x15;
    func_00310390(0x18, 0x139, 0, 0xC4, 8, 0x80, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = 20.0f;
    func_00146630(func_0019D260(buf, id), 0xEC, 0x40, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_00315170(a, 0xEC, 0x5E, 0x14, 0x14, 0, id);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(D_00381F40[D_00379F10[id].f0], 0x104, 0x61, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_001B1890(c, id, 0x19F, 0x65, 0, 0x48, 0x52, 0x80, 0, 0);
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
    for (j = 0; j < 3; j++) {
        func_002C2F70(b, D_0038E6A0[j], D_0038E650[j][0], D_0038E650[j][1], 0, 0, 0x80);
    }
    if (W.f344 > 0) {
        if (W.f344 == 1) {
            T2C2_NUM(W.cnt.f0, 0);
        } else if (W.f344 > 0) {
            T2C2_NUMB(d->f50, 0);
        }
        if (W.f344 == 2) {
            T2C2_NUM(W.cnt.f0, 1);
        } else if (W.f344 > 2) {
            T2C2_NUMB(d->f54, 1);
        }
        if (W.f344 == 4) {
            T2C2_NUM(W.cnt.f0, 2);
        } else if (W.f344 > 4) {
            T2C2_NUMB(d->f5C, 2);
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
            W.f344 = 2;
            n = d->f54 / 30 + 1;
            func_003149C0(&W.cnt, 0, d->f54, n <= 0 ? 1 : n);
            break;
        case 2:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 0xF;
            W.f344 = 4;
            n = d->f5C / 30 + 1;
            if (n <= 0) {
                n = 1;
            }
            func_003149C0(&W.cnt, 0, d->f5C, n);
            break;
        case 4:
            if (--W.f37F > 0) {
                break;
            }
            W.f37F = 0xF;
            W.f344++;
            W.f385 = 0;
            break;
        case 8:
            break;
        }
    }
    D_0047C0B8[0] = 1;
}
