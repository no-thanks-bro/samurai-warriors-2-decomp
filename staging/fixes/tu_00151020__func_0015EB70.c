/* func_0015EB70 (tu_00151020, 0x2E0) - batch 326 Part F: MATCH (was 97.8%).
 * What it is: The sounds of a hit of o on p: the target's guard kind or the attack's own sound, then a voice by the damage.
 *
 * What fixed it: p->f17E read into an int local before the test of p->f17F (its load fills the
 * blez delay slot); the side of the first call in a u8 local, since func_002EB0E0 takes a u32 now.
 * No edit outside the function. */

//@ func_0015EB70 0x15eb70
//== fix
void func_0015EB70(Chara *o, Chara *p, Atk *q, s16 dmg, int f4, int f5, int f6) {
    int done = 0;
    if (p) {
        u8 s = o->f14E;
        if ((s < 2 && D_004E2FC1[0]) || (p->f14E < 2 && D_004E2FC2[0])) {
            func_002EB0E0(s, 0xD);
        }
        if (f6 && o->f110->f1C == 0x3A) {
            func_002EB0E0(o->f14E, 0x229);
            done = 1;
        } else {
            int k = p->f17E;
            if (p->f17F > 0 && k != 0 && k < 6) {
                if (k == 1) {
                    if (o->f15C <= 0) {
                        func_002EB0E0(o->f14E, 0x233);
                        done = 1;
                    }
                } else if (k == 2) {
                    if (o->f172 > 0) {
                        func_002EB0E0(o->f14E, 0x234);
                        done = 1;
                    }
                } else {
                    func_002EB0E0(o->f14E, k + 0x232);
                    done = 1;
                }
            }
        }
    }
    if (!done && q->f1E != 0xFF) {
        int k;
        func_0015E9D0(&k, q->f1E);
        func_002EB0E0(o->f14E, k);
    }
    if (o->f118 < 0x3C && !f6 && !f5) {
        if (f4) {
            func_002EADC0(o->f14E, 10);
            return;
        }
        if (dmg < 6) {
            func_002EADC0(o->f14E, 7);
        } else if (dmg < 16) {
            func_002EADC0(o->f14E, rand_sp() % 100 < 40 ? 7 : 8);
        } else if (dmg < 31) {
            func_002EADC0(o->f14E, rand_sp() % 100 < 60 ? 8 : 9);
        } else {
            func_002EADC0(o->f14E, 9);
        }
    }
}
