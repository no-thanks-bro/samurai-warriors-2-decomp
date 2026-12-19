/* func_00152B30 (tu_00151020, 0x270) - MATCH, batch 288 (study): the parked file's function with the y product as a two-definition local holding the float field first (`y = eo->f9C; y = eo->f8C * y;`, like batch 84's x; tools/regwhatif.py: number the f9C load r39 before the cvt r37 / r38 - 98.7%, left the x product's operand order) and `#pragma opt_arithtransformation off` around the function (found by the pragma sweep: it keeps the cvt operand first in the x product; with the plain y it gives 97.4%). Written against src/tu_00151020.c (the parked file was standalone; the unit's UnitE has the fields). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants staging/fixes/tu_00151020__func_00152B30.c */
//@ func_00152B30 0x152b30
//== fix
#pragma push
#pragma opt_arithtransformation off
int func_00152B30(Chara *o, Chara *p, Atk *q, Vec *v, int *out) {
    u32 fl;
    *out = 0;
    if (p == NULL || (p->m.f30->f1C & 0x8000000)) {
        return 0;
    }
    if ((q->f28 & 0x4000000) || o->b19D_3) {
        return 0;
    }
    if (func_001D76B0(o, p, q, v)) {
        return 1;
    }
    if (o->f110->f1C == 0x3A && o->f1B8 <= 0) {
        return 0;
    }
    fl = o->m.f30->f18;
    if (!((fl & 2) && (o->f13C & 0x80000)) && !(fl & 0x10)) {
        return 0;
    }
    {
        UnitE *eo = (UnitE *)&D_004E5BE0.e[o->f178];
        UnitE *ep = (UnitE *)&D_004E5BE0.e[p->f178];
        f32 y;
        f32 x;
        y = eo->f9C;
        y = eo->f8C * y;
        x = ep->f98;
        x = ep->f8A * x;
        if (!(x / y < 4.0f)) {
            if (q->f04 * x / y < 80.0f) {
                goto no;
            }
        }
        if (func_0029D130(o)) {
            *out = 1;
            return 1;
        }
        {
            f32 z = 0.0f;
            if (z < vu0InnerProduct(&o->f70, v)) {
                return 1;
            }
        }
    }
no:
    return 0;
}
#pragma pop
