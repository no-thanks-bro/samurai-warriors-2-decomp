/* func_002E94F0 (0x2E94F0, 0x3C0, tu_002E9440) - PARKED, batch 154. 48.5% (170 bad, 239 / 239);
 * the pragma sweep: best `opt_common_subs off` 57.8% (251 insns), everything else lower.
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002E9440.c --variants staging/nonmatching/tu_002E9440/func_002E94F0.c
 * The per-frame update of the 100 voices: follow the source (func_00114C80), pitch and pan
 * offsets (bank 1 gets a random pitch / volume once), clamp, play or update, count down.
 * Same instruction count and the same control flow; the bad lines are register colouring:
 * the original reloads v->se (lw 0x30) for the 0x124..0x127 test where MWCC keeps the first
 * load live in v1, so p / x / y land in a0 / a2 / a1 instead of v1 / a1 / a0, and the voice
 * pointer / index are s0 / s1 (ours s1 / s2). It also hoists the address of
 * D_00484350[1] byte 0x19C into s2 (`lb 0(s2)`); `Chara *c1` gets the hoist but keeps 0x19C
 * in the load.
 * Tried (about 25 versions in 7 runs): the voice loop as index / pointer (pointer: kept), q as
 * `&D_0059AAB8` / cast view (the cast view keeps the base like the original: kept), c1 as
 * Chara * / byte pointer with a local bitfield struct, 6 declaration orders, 6 orders of the
 * f / p / x / y set-up, the 0x124..0x127 test as an && chain or a switch (two case orders,
 * this one best).
 * Next: find why v->se is read twice (an inline taking the voice, or a store in between). */
//@ func_002E94F0 0x2e94f0
//== best
void func_002E94F0(void) {
    u32 i;
    Se3Voice *v;
    Se3Obj *o;
    Se3Queue *q;
    int b;
    int x;
    int y;
    int p;
    u32 f;
    Chara *c1 = &D_00484350[1];

    for (i = 0, v = D_005C5E20.voice; i < 100; i++, v++) {
        if (v->obj == 0x107) {
            continue;
        }
        o = &D_005C5E20.obj[v->obj];
        if (o->src == NULL) {
            v->t = 0.0f;
        } else {
            func_00114C80(v, o);
            q = (Se3Queue *)&D_0059AAB8;
            b = v->se >> 8;
            if (b != q->f34 && b != q->f38) {
                f = D_004E2F70[0];
                p = v->f14 + o->f58;
                x = v->f0C;
                y = v->f10;
                if (!(f & 8)) {
                    if (D_00484350[0].b19C_1 || ((f & 2) && c1->b19C_1)) {
                        if (b >= 0x3F && b < 0x4A) {
                            p -= 0x400;
                        }
                    }
                }
                if (b == 1) {
                    switch (v->se) {
                    case 0x124:
                    case 0x125:
                    case 0x126:
                    case 0x127:
                        break;
                    default:
                        if (!v->on) {
                            o->f5C = se3_rand() % 0x600 - 0x200;
                            o->f60 = se3_rand() % 20 + 0x5A;
                        }
                        x = x * o->f60 / 100;
                        y = y * o->f60 / 100;
                        p += o->f5C;
                        break;
                    }
                }
                v->f0C = MAX(MIN(0x3FFF, x), -0x3FFF);
                v->f10 = MAX(MIN(0x3FFF, y), -0x3FFF);
                v->f14 = MAX(MIN(0x2000, p), 0x800);
            }
            if (v->on) {
                func_002447F0(v->se, i + 1, v->f0C, v->f10, v->f14);
            } else {
                func_00244890(v->se, i + 1, v->f0C, v->f10, v->f14);
                v->on = 1;
            }
            if (v->t < 100.0f) {
                v->t -= 0.016666668f;
            }
        }
        if (v->t <= 0.0f) {
            func_002E9440(o, v, i + 1);
        }
    }
}
