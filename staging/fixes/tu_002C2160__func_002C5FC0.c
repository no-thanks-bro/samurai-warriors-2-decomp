/* Fix file, batch 216 (harness only; study: single instructions one slot off). func_002C5FC0
   (0x2C5FC0, 0x8E0, tu_002C2160) -- MATCH from scratch (was asm, never parked; the queue
   pointed at it because it has the icon loops of func_002C69E0).
   The overview page of player p (StatePostBattle.c calls it with W.f1C, W.p, &W.e): the
   character's name (func_0019D120 into a stack buffer, font size 20) and title (func_0019D370
   copied, size 16), image 2 at (0xEA, 0x90), the icon loops on D_0038E6D0 (2 rows, ids
   D_0038E7D0[0..1]) and D_0038E6F0 (8 rows, ids D_0038E7D0[2..9]), the bar values
   (func_00310490 into a T2C2Lv on the stack, func_002C4DA0 mode 1, func_002C44C0), four
   func_0031DD70 labels, func_002CBBD0 with min(D_004E2FA8 + 1, 999), then the four numbers
   of the W.f348 roll-up (positions D_0038E6B0, the third clamped to 9999999 and the roll-up
   stopped there by func_00314A70) and the step switch on W.f348 with the W.f37F countdowns
   (jump table jtbl_0038E930; cases 4 / 5 share the tail W.f38C = 0).
   The two forms of this study (docs/notes/batch216.md): `extern const int D_0038E6B0[][2];`
   (the number positions; `lui` before the stack argument store) and the volatile image id in
   the icon loops' argument lists. The record e is a local view T2C2E5 (T2C2Lv at 0, f28..f38;
   src/tu_002C2160.c's T2C2E has only f28); W.f348 is D_005C5098.
   Checked (batch 216) on a scratch copy of src/tu_002C2160.c (as on 2026-12-13), alone and
   with the func_002C69E0 and func_002C7350 fixes applied:
     tools/dk.sh python3 tools/mwcc_try.py <copy> --variants staging/fixes/tu_002C2160__func_002C5FC0.c
     -> fix  MATCH  0 bad  comp 565  100.0%
     whole copy with all three applied, --data: 51/51 match, every data item OK (jtbl_0038E930
     at 0x38E930, jtbl_0038E950 at 0x38E950)
   Apply: `tools/apply_variant.py src/tu_002C2160.c staging/fixes/tu_002C2160__func_002C5FC0.c
   fix` (any order with the other two fixes), delete this file; the C jump tables
   jtbl_0038E930 (and jtbl_0038E950 of func_002C69E0) lie past the unit's .rodata range
   (0x38E860-0x38E900): re-run tools/rodata_range.py and widen the units.csv column (guide
   section 5; jtbl_0038E900 of the asm func_002C5390 inside it is fine), `mwcc_try.py --data`,
   ninja. */
//@ func_002C5FC0 0x2C5FC0
typedef struct {
    T2C2Lv lv;      /* 0x00 the bar values (func_002C4DA0 / 0x2C44C0) */
    int f28;        /* 0x28 */
    int f2C;        /* 0x2C */
    int f30;        /* 0x30 */
    int f34;        /* 0x34 */
    int f38;        /* 0x38 */
} T2C2E5;
extern const int D_0038E6B0[][2];
extern int D_0038E6D0[][2];
extern int D_0038E6F0[][2];
extern int D_0038E7D0[];
char *func_0019D370(int ch);
void func_00310490(int ch, u8 *p);
void func_002C4DA0(u32 *a, u32 *b, int mode, u8 c);
void func_002C44C0(T2C2Lv *a, T2C2Lv *b);
void func_002CBBD0(CpBuf *b, int v, int k);
void func_00314810(int v, int a, int x, int y, int z, int w, int h, int alpha, int b);
int func_003149E0(T2C2Cnt *c);
void func_00314A70(T2C2Cnt *c);
#define T2C2_NUM5(v, k) func_00314810(v, 0, D_0038E6B0[k][0], D_0038E6B0[k][1], 0, 0x10, 0x10, 0x80, 0)
#define T2C2_MAX7(v) ((v) > 9999999 ? 9999999 : (v))
//== fix
void func_002C5FC0(CpBuf *b, int p, T2C2E5 *e)
{
    T2C2Lv lv;
    char buf[0x80];
    int id;
    int i;
    int n;
    int v;
    id = ((GameState *)&D_004DEAB0)->pl[p].chara;
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x15;
    func_00310390(0x18, 0xFD, 0, 0xC4, 8, 0x80, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = 20.0f;
    func_00146630(func_0019D120(buf, id), 0xEC, 0x40, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_002C2F70(b, 2, 0xEA, 0x90, 0, 0, 0x80);
    func_00120C98(buf, func_0019D370(id));
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(buf, 0x120, 0x92, 0, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    for (i = 0; i < 2; i++) {
        func_002C2F70(b, *(volatile int *)&D_0038E7D0[i], D_0038E6D0[i][0] - 2, D_0038E6D0[i][1] - 2, 0, 0, 0x80);
    }
    for (i = 0; i < 8; i++) {
        func_002C2F70(b, ((volatile int *)D_0038E7D0)[i + 2], D_0038E6F0[i][0] - 2, D_0038E6F0[i][1] - 2, 0, 0, 0x80);
    }
    func_00310490(id, (u8 *)&lv);
    func_002C4DA0((u32 *)e, (u32 *)&lv, 1, id);
    func_002C44C0(&e->lv, &lv);
    func_0031DD70(0x1B, 0x12, 0xCC, 0, -1, -1, 0, 0x80);
    func_0031DD70(0x1C, 0x12, 0xE6, 0, -1, -1, 0, 0x80);
    func_0031DD70(0x1D, 0x12, 0x106, 0, -1, -1, 0, 0x80);
    func_0031DD70(0x1A, 0x12, 0x140, 0, -1, -1, 0, 0x80);
    n = D_004E2FA8[0] + 1;
    func_002CBBD0(b, n < 999 ? n : 999, 0);
    if (W.f348 <= 0) {
        T2C2_NUM5(e->f34, 2);
    } else if (W.f348 > 0) {
        if (W.f348 == 1) {
            T2C2_NUM5(W.cnt.f0, 0);
        } else if (W.f348 > 1) {
            T2C2_NUM5(e->f28, 0);
        }
        if (W.f348 == 2) {
            T2C2_NUM5(W.cnt.f0, 1);
        } else if (W.f348 > 2) {
            T2C2_NUM5(e->f2C, 1);
        }
        if (W.f348 == 3) {
            v = e->f34 + W.cnt.f0;
            if (v > 9999999) {
                v = 9999999;
            }
            T2C2_NUM5(v, 2);
            if (v >= 9999999) {
                func_00314A70(&W.cnt);
            }
        } else if (W.f348 > 3) {
            T2C2_NUM5(T2C2_MAX7(e->f34 + e->f30), 2);
        } else if (W.f348 < 3) {
            T2C2_NUM5(T2C2_MAX7(e->f34), 2);
        }
        if (W.f348 == 4) {
            T2C2_NUM5(W.cnt.f0, 3);
        } else if (W.f348 > 4) {
            T2C2_NUM5(e->f38, 3);
        }
    }
    if (!func_003149E0(&W.cnt)) {
        switch (W.f348) {
        case 0:
            break;
        case 1:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            n = e->f2C / 30 + 1;
            func_003149C0(&W.cnt, 0, e->f2C, n <= 0 ? 1 : n);
            W.f37F = 5;
            break;
        case 2:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            n = e->f30 / 30 + 1;
            func_003149C0(&W.cnt, 0, e->f30, n <= 0 ? 1 : n);
            W.f37F = 5;
            break;
        case 3:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            n = e->f38 / 30 + 1;
            func_003149C0(&W.cnt, 0, e->f38, n <= 0 ? 1 : n);
            W.f37F = 5;
            break;
        case 4:
            if (--W.f37F > 0) {
                break;
            }
            W.f348++;
            W.f37F = 5;
        case 5:
            W.f38C = 0;
            break;
        }
    }
    D_0047C0B8[0] = 1;
}
