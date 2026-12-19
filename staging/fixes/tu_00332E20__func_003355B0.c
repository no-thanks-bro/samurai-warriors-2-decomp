/* func_003355B0 (tu_00332E20, 0x280) - MATCH, batch 288 (study): the parked file's best version with |len| computed by the fabs asm as a statement (macro T33_FABS) into a declared local ab, and the test as an inline on ab (t33_w): a declared local is numbered before the inline expansions, so |len| (fabs_bits' r, numbered at its nested expansion inside t33_z, after vu0Distance's r) moves ahead of len (tools/regwhatif.py: number r36 first, or r34 after r36). Every declaration place of ab matches; the plain test !(0.0001f <= ab) is not materialised ([flow]); fabs_bits / vu0Distance in wrapper inlines become calls. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_003355B0.c */
/* func_003355B0 (0x3355B0, 0x280, tu_00332E20) - PARKED, batch 142. 96.9% (5 bad, 160 / 160).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants nonmatching/tu_00332E20/func_003355B0.c
 * Spawns the object's flying parts (class D_00399020 = func_003335A0 ...): an effect at the
 * object (func_001776A0 / func_001B3410 with the 0x48-byte record k of D_0039C4F0 + 0x10), then
 * per entry of the object record a part task whose velocity points away from o + 0x40
 * (1800 / distance, or zero when the distance is under 0.0001).
 * Exact: the whole code but two FPRs. Left: the distance (vu0Distance's result) comes out in
 * f1 and its |x| (fabs_bits) in f0; the original has len in f0, |len| in f1 (mtc1 t1 / mfc1 t2 /
 * mtc1 t2 / c.le.s / div.s). Tried without a change (8 runs): the test as an inline returning
 * !(0.0001f <= fabs_bits(x)) (the original materialises it: c.le.s; li 1 / 0; xori; beqz), as
 * an int local, a separate f32 for |len| declared first, len as a reuse of an earlier float
 * variable (o->f50), the test inline with the copy / scale inside (71.9%); the pragma sweep
 * (58 forms) moved nothing. What matched on the way: `u16 id` (no andi; func_002081D0 takes a u16, see 0x334DF0), the
 * record pointer built as base + 0x10 then `fp += k`, `1800.0f`, declaration order v, q, d
 * (stack 0x90 / 0x80 / 0x70), the for increment `e = func_002082B0(e), n--`. */
#include "MotionManager.h"
extern T33A50 D_0039C2C0;
extern u8 D_00399020[];
void func_003008A0(T33Vec *d, T33Vec *v);
void func_001B3410(Eff *e, void *a, void *b, void *c, void *o);
typedef struct { u8 pad[0x48]; } T33Fx48;
static inline int t33_w(f32 a) {
    return !(0.0001f <= a);
}
#define T33_FABS(r, x) __asm__ __volatile__(VU0_NR \
        "mfc1 $t2, %1\n" \
        "lui $t1, 0x7FFF\n" \
        "ori $t1, $t1, 0xFFFF\n" \
        "and $t2, $t2, $t1\n" \
        "mtc1 $t2, %0\n" \
        VU0_RE : "=f"(r) : "f"(x) : "t1", "t2")
//@ func_003355B0 0x3355B0
//== fix
void func_003355B0(O33 *o, int k) {
    T33Vec v;
    T33Vec q;
    T33Vec d;
    T33A50 a = D_0039C2C0;
    u16 id = o->f54;
    Rec2081F0 *h;
    u8 *pos;
    T33Fx48 *fp;
    Eff *fx;
    u16 *e;
    int n;
    f32 len;
    func_002081F0(id);
    h = func_002081F0(func_002081D0(id));
    pos = (u8 *)o + 0x40;
    fp = (T33Fx48 *)((u8 *)D_0039C4F0 + 0x10); fp += k;
    fx = func_001776A0();
    vu0ScaleVector(&v, (void *)0x70000010, o->f50);
    func_003008A0(&q, &v);
    if (fx != NULL) {
        func_001B3410(fx, fp, pos, (void *)0x70000020, NULL);
    }
    n = h->f4;
    for (e = h->e; n != 0; e = func_002082B0(e), n--) {
        T33R50 *r;
        a.f4 = e;
        r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
        if (r != NULL) {
            vu0ApplyMatrix(&r->f10, o, (u8 *)e + 0x10);
            vu0SubVector(&d, &r->f10, pos);
            {
                f32 ab;
                f32 len = vu0Distance(&d, (void *)0x700000C0);
                T33_FABS(ab, len);
                if (t33_w(ab)) {
                    vu0CopyVector(&r->f30, (void *)0x700000C0);
                } else {
                    vu0ScaleVector(&r->f30, &d, 1800.0f / len);
                }
            }
            vu0CopyVector(&r->f20, &q);
            vu0CopyVector(&r->f40, (void *)0x700000C0);
        }
    }
}
