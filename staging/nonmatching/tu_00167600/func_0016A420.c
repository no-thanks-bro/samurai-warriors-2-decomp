/* func_0016A420 (0x16A420, 0x270, tu_00167600) - PARKED, batch 183. 64.9% (59 bad, 154 / 154).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00167600.c --variants staging/nonmatching/tu_00167600/func_0016A420.c
 * Diff class: registers (and one early branch). The shape is right: the record of o
 * (D_004E5BE0.e[o->f178], T167Obj: troops at 0x80 = tu_001F5F00's T1F5Tr, the boost block at
 * 0x98, flags 0xB8 / 0xBC), the LCG roll % 100 (u32) and the four outcomes. The original keeps
 * the troops pointer in t0 and the boost pointer in v0 (made in the delay slot of the r < 10
 * test), the roll in a0 and the scratchpad base in a0 (lui a0, 0x7000 first); here the troops
 * pointer is a0, the boost pointer t1 and the roll v0, and the max / current troop values swap
 * a0 / v1 in the MIN / MAX chain (`n = t->f2 + 50; n = MIN(n, t->f0); t->f2 = MAX(MIN(t->f0,
 * n), 0);` - the instruction sequence of the chain is exact). Only 2 runs: the early return
 * with its own store (this) 64.9%, `if (!(fB8 & 2)) { ... }` 63.0%; the pragma sweep:
 * propagation off 66.9%. Leads: the order of t / q / r (t and q before the roll?), the roll
 * through a local seed copy, MIN / MAX on locals, r as int. */
//@ func_0016A420 0x16A420
//== best
void func_0016A420(Chara *o, u8 v)
{
    T167Obj *e = T167E(o);
    T167Tr *t;
    T167Sub *q;
    u32 r;
    s16 n;

    if (e->fB8 & 2) {
        o->f14C = v;
        return;
    }
    {
        r = t167_rand() % 100;
        t = &e->f80;
        q = &e->f98;
        if (r < 10) {
            n = t->f2 + 50;
            n = MIN(n, t->f0);
            t->f2 = MAX(MIN(t->f0, n), 0);
            if (t->f4 < t->f2) {
                t->f4 = t->f2;
            }
            func_002513E0(o->f14E, 1, 6);
        } else if (r < 50) {
            e->fBC |= 0x8000000;
            q->f0 = 2.0f;
            q->fC = 600;
            func_002513E0(o->f14E, 9, 6);
            if (o->f14E < 2) {
                func_00352BB0(o->f14E, 0);
            }
        } else if (r < 90) {
            e->fBC |= 0x10000000;
            q->f4 = 2.0f;
            q->fC = 600;
            func_002513E0(o->f14E, 0xB, 6);
            if (o->f14E < 2) {
                func_00352BB0(o->f14E, 1);
            }
        } else {
            e->fBC |= 0x20000000;
            q->f11 = 1;
            q->fC = 600;
            func_002513E0(o->f14E, 0xF, 6);
            if (o->f14E < 2) {
                func_00352BB0(o->f14E, 2);
            }
        }
    }
    o->f14C = v;
}
