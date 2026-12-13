/* Fix file, batch 216 (harness only; study: single instructions one slot off). func_002C7350
   (0x2C7350, 0x800, tu_002C2160) -- MATCH (was parked at 99.0%, batch 193).
   The experience page of player p (see the parked file's header for the content).
   The same two forms as tu_002C2160__func_002C69E0.c (docs/notes/batch216.md):
   (1) `extern const int D_0038E670[][2];` - the number position table as const: the
       scheduler issues `lui %hi(D_0038E670 + 8k)` before the stack argument store
       `sd zero, 0(sp)` in the three else arms (d->f50 / f54 / f5C), as the original
       (99.0% -> 99.6%);
   (2) the image id of the two icon loops read through a volatile pointer in the argument
       list (`*(volatile int *)&D_0038E7D0[i]`, `((volatile int *)D_0038E7D0)[i + 2]`): t2 =
       0x80 before `addiu a2, x, -2` (99.6% -> MATCH). The third loop (D_0038E6A0, no -2)
       stays plain.
   T2C2_NUMB (= T2C2_NUM) and the unused inline t2c_ico of the parked file are left out.
   Its head has only what tu_002C2160__func_002C69E0.c's head does not declare (that fix
   brings T2C2Def, the other table externs and the callee prototypes): apply that one FIRST.
   Checked (batch 216) on a scratch copy of src/tu_002C2160.c (as on 2026-12-13) with the
   func_002C69E0 fix applied:
     tools/dk.sh python3 tools/mwcc_try.py <copy> --variants staging/fixes/tu_002C2160__func_002C7350.c
     -> fix  MATCH  0 bad  comp 512  100.0%
   Apply: `tools/apply_variant.py src/tu_002C2160.c staging/fixes/tu_002C2160__func_002C7350.c
   fix` (after the func_002C69E0 fix), delete nonmatching/tu_002C2160/func_002C7350.c and this
   file, update the unit's "Parked:" header line, `mwcc_try.py --data`, ninja. */
//@ func_002C7350 0x2c7350
extern int D_0038E650[][2];
extern const int D_0038E670[][2];
extern int D_0038E6A0[];
#define T2C2_NUM(v, k) func_00314810(v, 0, D_0038E670[k][0], D_0038E670[k][1], 0, 0x10, 0x10, 0x80, 0)
//== fix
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
        func_002C2F70(b, *(volatile int *)&D_0038E7D0[i], D_0038E6E0[i][0] - 2, D_0038E6E0[i][1] - 2, 0, 0, 0x80);
    }
    for (i = 0; i < 8; i++) {
        func_002C2F70(b, ((volatile int *)D_0038E7D0)[i + 2], D_0038E6F0[i][0] - 2, D_0038E6F0[i][1] - 2, 0, 0, 0x80);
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
            T2C2_NUM(d->f50, 0);
        }
        if (W.f344 == 2) {
            T2C2_NUM(W.cnt.f0, 1);
        } else if (W.f344 > 2) {
            T2C2_NUM(d->f54, 1);
        }
        if (W.f344 == 4) {
            T2C2_NUM(W.cnt.f0, 2);
        } else if (W.f344 > 4) {
            T2C2_NUM(d->f5C, 2);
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
