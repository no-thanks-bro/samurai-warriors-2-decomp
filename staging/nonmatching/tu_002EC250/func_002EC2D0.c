/* func_002EC2D0 (0x2EC2D0, 0x280, tu_002EC250) - PARKED, batch 159. 93.0% (11 bad, 157 / 157);
 * the pragma sweep changes nothing.
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002EC250.c --variants staging/nonmatching/tu_002EC250/func_002EC2D0.c
 * Sets the figure up: model resource ch (a ModelInst2 from the 45-pool when the resource's
 * second model is loaded, else from the 12-pool), motion set mot, weapon set wk (up to four
 * weapons from func_0016BFA0's WpMdl; f15 says which are big), then the rest pose.
 * Exact: everything but two registers of the weapon loop: the original keeps the entry pointer
 * (r + 3, step 2) in s3 and the compiler's weapon IV (o + i * 0x70) in s4; here they are swapped.
 * What it took to get here: the Model pointer `md` in a block before the if (computed in the
 * beqz delay slot), f84 through the inline t2ec_o10 (a plain D_0051F8A0[ch].o10 is CSE'd with
 * md's index; the original recomputes ch * 0x150), declarations r, big, i, e, and `e++, i++`.
 * Tried without a change (about 70 versions in 11 runs): every order of the four declarations
 * (and with md as a fifth), the entry as u8 * (`(u8 *)r + 3`, `&r->e[0][0].id`), for-init and
 * increment orders, the entry set before the loop, `o->w + i`, while loops, big block-local.
 * An explicit weapon pointer `w = o->w; w++` gives the right colours (96.8%) but its own IV base
 * (o + 0x90, offsets 0 / 0x4C / 0x44 instead of 0x90 / 0xDC / 0xD4); a body-local
 * `w = &o->w[i]` or entry pointer `e = &r->e[0][i]` costs three instructions (160). */
//@ func_002EC2D0 0x2ec2d0
//== best
/* the resource's motion object (the call keeps the index computation apart from the one above) */
static inline void *t2ec_o10(int k) {
    return D_0051F8A0[k].o10;
}

//@ func_002EC2D0 0x2ec2d0
void func_002EC2D0(T2ecObj *o, int ch, int mot, int wk) {
    T2ecWm *r;
    int big;
    int i;
    T2ecWe *e;
    o->f70 = ch;
    o->f74 = wk;
    o->f78 = mot;
    {
        Model *md = &D_0051F8A0[ch].m[0];
        if (D_0051F8A0[ch].m[1].f8) {
            o->f80 = func_001C5990();
        } else {
            o->f80 = func_001C5940();
        }
        o->f80->used = 1;
        func_001499F0((ModelInst2 *)o->f80, md, 0);
    }
    o->f84 = t2ec_o10(ch);
    if (wk < 0x85) {
        r = func_0016BFA0(wk);
        for (i = 0, e = r->e[0]; i < 4; e++, i++) {
            func_0016D310(&o->w[i]);
            if (e->id != 0xFF) {
                switch (r->f15[0]) {
                case 0:
                    big = 0;
                    break;
                case 1:
                    big = i == 0;
                    break;
                case 2:
                    big = i == 1;
                    break;
                case 3:
                    big = i == 0 || i == 1;
                    break;
                }
                func_0016D330(&o->w[i], e->id, e->f1, big, 0, 1);
                if (o->w[i].big) {
                    T2ecMi *m = o->w[i].mdl;
                    m->f1FC = o->f80;
                    m->f201 = e->f1;
                }
            }
        }
    }
    t2ec_rest(o);
    vu0UnitMatrix(o->m);
    func_002F3AD0(o->f250);
    o->f7C = 0x10;
}
