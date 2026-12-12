/* func_00169A70 (0x169A70, 0x1C0, tu_00167600) - PARKED, batch 183. 97.3% (3 bad, 112 / 112).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00167600.c --variants staging/nonmatching/tu_00167600/func_00169A70.c
 * Diff class: one address. In the last condition the original makes `addiu a1, s3, 0x1E0`
 * (&p->m, in the delay slot after the action-id test) and reads the grab links as 0xA0(a1) /
 * 0xA4(a1); here they are 0x280(s3) / 0x284(s3) and the slot is a nop. Everything else is
 * exact. Tried: a Mov *pm local at the top (53.9%, it takes an s-register), `((Mov *)&p->m)->`,
 * an inline `t167_free(Mov *)` (87.9%), a pm local in an inner block (96.4%); the pad-array
 * forms of 0x120 / 0x144 (same). The pragma sweep (57 settings) changed nothing. Leads: the
 * last condition as nested ifs with the pm local, the grab-link test through an inline that
 * takes the Chara, the order of the && terms. */
//@ func_00169A70 0x169A70
//== best
void func_00169A70(Chara *o, Chara *p, T167Mot *m, int on, int v)
{
    Mov *mv = &o->m;
    Act *prev = p->m.f34;

    if (!(m->f28 & 0xC0000000) && p->f11C != 0) {
        CH_AT(o, u64, 0x120) |= 1 << ((u8 *)p->f11C)[0x202];
    }
    if (((u8 *)p->f110)[0x1C] != 0x3A || (p->m.f30->f18 & 0x800)) {
        if (on) {
            mv->b9C_3 = 1;
            if (o->f14E < 2) {
                func_001D8900(o->f14E, 1);
            } else if (o->b19C_7) {
                func_001D8900(o->f15B, 1);
            }
        }
    }
    CH_AT(o, Chara *, 0x144) = p;
    if (prev != NULL && (prev->f1C & 0x80000)) {
        func_00152330(o);
    }
    if (p != NULL && (m->f2C & 0x400) && !o->b19C_7 && p->m.f30->f00 >= 0x87 && p->m.f30->f00 < 0x8B &&
        p->m.fA0 == NULL && p->m.fA4 == NULL && !p->b19C_7) {
        func_00155610(o, p, m, v);
    }
}
