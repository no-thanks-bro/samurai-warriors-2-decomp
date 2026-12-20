/* func_001A1CA0 (tu_001A1CA0, 0x160) - MATCH, batch 290 Part A (study): the chara index read into the reused parameter k (its later web; k is dead after e = T1A1_E(k)) inside the if, k = T1A1_GS->pl[pl].chara;, and the byte addressed in place as ((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[k][0xC5] - the load is numbered before base + kind, as tools/regwhatif.py asked (batch 288: b's addu r95 after the chara load r96). Batch 288's best (93.1%) had base + kind in a two-definition local b; with b kept and k loaded before it 98.9% (1 bad), k loaded after b's statements 93.1%; a fresh chara local, the index-first spelling k[...] without k, or the read in an inline give 92.0-93.1%. b = (u8 *)&D_004DEAB0 + kind; after the k load matches too. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1CA0.c --variants staging/fixes/tu_001A1CA0__func_001A1CA0.c - then delete nonmatching/tu_001A1CA0/func_001A1CA0.c */
typedef struct { s16 max; s16 pad; s16 cur; } T1A1Hp;
//@ func_001A1CA0 0x1A1CA0
//== fix
void func_001A1CA0(int pl, int k)
{
    T1A1E *e = T1A1_E(k);
    T1A1Hp *h = (T1A1Hp *)&e->f80;
    T1A1Rec *r;
    int idx;
    int i;
    int need;
    int kind;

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
            k = T1A1_GS->pl[pl].chara;
            if ((u8)(((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[k][0xC5] & ~0x80) < need) {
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
