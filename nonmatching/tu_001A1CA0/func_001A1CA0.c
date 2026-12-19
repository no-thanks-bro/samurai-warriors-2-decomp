/* func_001A1CA0 - NON-MATCHING (batch 268).
 * Batch 288 Part C: best 93.1% (6 bad) with the test split and the byte's row base in a
 * two-definition local, `if (need && kind < 0x28) { b = (u8 *)&D_004DEAB0; b += (u32)kind; if
 * ((u8)(((u8 (*)[0xEC])b)[T1A1_GS->pl[pl].chara][0xC5] & ~0x80) < need) break; }` (`u8 *b;`
 * after kind); tools/regwhatif.py then wants b's addu (r95) after the chara load (r96): a chara
 * local (single or two definitions, before / between / after b's statements) and b through the
 * reused h or e pointer changed nothing (3 forms, 24 versions). The version below is this one
 * (batch 279 put it in).
 * Batch 268: 92.0% (7 bad, orig 87 / compiled 87 insns) against the unit (then
 * staging/tu_001A1CA0.c, now src/tu_001A1CA0.c; a --variants file: the version below replaces
 * the function there). Diff class: two temporaries of the loop's bonus-byte address
 * swapped - the original puts `&D_004DEAB0 + kind` into t4 and `chara * 0xEC` into t2 (kind's
 * register), ours the other way round (base + kind in t2, the product in t4); everything
 * else (control flow, loads, the compare and the stores) is the original's.
 * What it took to get here (7 runs + the full pragma sweep: no pragma helps): the strength
 * through a pointer to the pair at +0x80 (`h`), the bound first (`h->max * 80 / 100 > h->cur`
 * for `slt at`), int locals kind / need loaded in that order, `(u8)(bonus & ~0x80) < need`
 * (the andi on the masked byte), and the byte addressed as base + kind first
 * (`((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[c][0xC5]`; the direct member
 * D_004DEAB0.chara[c].fC5[kind] adds the product first: 72%).
 * Lead: base + kind must be numbered before the product (the register numbering rule);
 * untried: kind / the chara index as two-definition locals, the bonus read through an inline.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1CA0.c --variants nonmatching/tu_001A1CA0/func_001A1CA0.c --short
 */
typedef struct { s16 max; s16 pad; s16 cur; } T1A1Hp;
//@ func_001A1CA0 0x1A1CA0
//== best
void func_001A1CA0(int pl, int k)
{
    T1A1E *e = T1A1_E(k);
    T1A1Hp *h = (T1A1Hp *)&e->f80;
    T1A1Rec *r;
    int idx;
    int i;
    int need;
    int kind;
    u8 *b;

    if (D_004E2F70[0] & 0x1C) {
        return;
    }
    if (h->max * 80 / 100 > h->cur) {
        return;
    }
    r = e->f68;
    idx = r - (T1A1Rec *)D_004C7850[0];
    if (idx == T1A1_GS->pl[pl].f34) {
        return;
    }
    for (i = 0; i < 3; i++) {
        kind = r->f22[i];
        need = r->f25[i];
        if (need && kind < 0x28) {
            b = (u8 *)&D_004DEAB0;
            b += (u32)kind;
            if ((u8)(((u8 (*)[0xEC])b)[T1A1_GS->pl[pl].chara][0xC5] & ~0x80) < need) {
                break;
            }
        }
    }
    if (i < 3) {
        T1A1_GS->pl[pl].f34 = idx;
        T1A1_GS->pl[pl].f38 = 0;
        T1A1_GS->pl[pl].f3A = 0;
    }
}
