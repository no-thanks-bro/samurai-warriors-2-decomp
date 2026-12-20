/* func_002E18F0 (0x2E18F0, 0x2F0) -- PARKED, batch 79: best 92.0% (version b294c, batch 294 Part C: 22 bad, comp 187 = orig);
   91.4% `best` (batch 79: 23 bad, comp 187 = orig)
   (batch 57: 84.0%).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002E18F0.c
   Needs func_002E18D0 static and defined above it (a0 / a3 are kept across the call).
   Batch 79: the two "l = (u8)e2 | (u8)(l & 0xC0)" stores (in the loop and after it) as a
   TWO-DEFINITION local (`int v = (u8)e2; v = v | (u8)(l[k] & 0xC0); l[k] = v;`, batch 76's rule;
   the same fix matched the sibling func_002E2310): the or's operands and registers are right now
   (84.0% -> 90.9%); the inner equality `T2->r[e2].f1 == T2->r[id].f1` (operands swapped) 91.4%.
   The list as `D_004DEAB0.l2E12` (types.h GameState since batch 79) or `SGS->l2E12`: same code.
   Left (register colouring only): the insertion loop's preheader - the original has lv in a3
   and the hoisted &T2->r[id].f0 in t0 (ours swapped; lv as a two-definition local, a volatile
   read, u8 / u32, declared at function scope: all the same), the t6 / t7 pair of the f1
   compare, and `addu v1, v1, a2` (index + base) for e = &list[D.f7B1] (ours base + index;
   `list + i`, `i + list`, `&D.e280[i]` the same). 4 runs of batch 79 (~80 versions).
   Batch 294 Part C (one run, 12 versions: the index-first `addu` form of study 286 on
   e = &list[D.f7B1]): best 92.0% `b294c` - `s32 off;` at function scope and `off = D.f7B1 * 12;
   e = (ShopEnt *)(off + (s32)list);`: the head's `addu v1, v1, a2` (index + base) is exact now
   (u32 off, off declared with the value, `D.e280` for list: the same 92.0%); base-first
   `(s32)list + off`, no local (`D.f7B1 * 12 + (s32)list`), `(u8 *)list + off`, sizeof: 91.4%.
   Left: the insertion loop's preheader (lv / &T2->r[id].f0, the t6 / t7 pair) as above. */
/* ShopDef2 / ShopTbl2 / T2: src/StateShop.c (above func_002E0BD0, batch 97) */
static inline void shop_bset(u8 *p, u8 m) {
    if (!(*p & m)) {
        *p |= m;
    }
}
extern u8 D_005C5A60[];
extern u8 D_005C5A61[];
//@ func_002E18F0 0x2E18F0
//== b294c
void func_002E18F0(void) {
    ShopEnt *list = D.e280;
    ShopEnt *e;
    int id;
    u8 *b;
    int k;
    s32 off;
    off = D.f7B1 * 12; e = (ShopEnt *)(off + (s32)list);
    id = e->id;
    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)e->price) - e->price;
    shop_bset(&D_004E18A5[(int)id >> 3], 1 << ((int)id % 8));
    b = D_00378680 + id * 2;
    if (b[0x1D07] >= 4) {
        D.f7CC = 1;
    }
    D.f7B8++;
    for (k = D.f7B1; k < 7; k++) {
        func_002E18D0(&list[k], &list[k] + 1);
    }
    list[k].id = 0x10;
    D.n7AA--;
    if (D.n7AA > 0) {
        D.f7B1 = MIN(D.n7AA - 1, D.f7B1);
    }
    k = D.n62F;
    if (k > 0) {
        int lv = T2->r[id].f0;
        do {
            int e2 = D.a62C[k - 1];
            if (lv > T2->r[e2].f0) {
                break;
            }
            if (T2->r[id].f0 == T2->r[e2].f0) {
                if (T2->r[id].f1 > T2->r[e2].f1) {
                    break;
                }
                if (T2->r[e2].f1 == T2->r[id].f1 && (int)id > e2) {
                    break;
                }
            }
            { int v = (u8)e2; v = v | (u8)(D_004DEAB0.l2E12[k] & 0xC0); D_004DEAB0.l2E12[k] = v; }
            if (D_005C5A60[0] == k - 1) {
                D_004DEAB0.l2E12[D_005C5A60[0]] &= 0x7F;
                D_004DEAB0.l2E12[k] |= 0x80;
            } else if (D_005C5A61[0] == k - 1) {
                D_004DEAB0.l2E12[D_005C5A61[0]] &= 0xBF;
                D_004DEAB0.l2E12[k] |= 0x40;
            }
            k--;
        } while (k > 0);
    }
    { int v = (u8)id; v = v | (u8)(D_004E18C2[k] & 0xC0); D_004E18C2[k] = v; }
    func_00311F70(D.a62C);
}
//== best
void func_002E18F0(void) {
    ShopEnt *list = D.e280;
    ShopEnt *e;
    int id;
    u8 *b;
    int k;
    e = &list[D.f7B1];
    id = e->id;
    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)e->price) - e->price;
    shop_bset(&D_004E18A5[(int)id >> 3], 1 << ((int)id % 8));
    b = D_00378680 + id * 2;
    if (b[0x1D07] >= 4) {
        D.f7CC = 1;
    }
    D.f7B8++;
    for (k = D.f7B1; k < 7; k++) {
        func_002E18D0(&list[k], &list[k] + 1);
    }
    list[k].id = 0x10;
    D.n7AA--;
    if (D.n7AA > 0) {
        D.f7B1 = MIN(D.n7AA - 1, D.f7B1);
    }
    k = D.n62F;
    if (k > 0) {
        int lv = T2->r[id].f0;
        do {
            int e2 = D.a62C[k - 1];
            if (lv > T2->r[e2].f0) {
                break;
            }
            if (T2->r[id].f0 == T2->r[e2].f0) {
                if (T2->r[id].f1 > T2->r[e2].f1) {
                    break;
                }
                if (T2->r[e2].f1 == T2->r[id].f1 && (int)id > e2) {
                    break;
                }
            }
            { int v = (u8)e2; v = v | (u8)(D_004DEAB0.l2E12[k] & 0xC0); D_004DEAB0.l2E12[k] = v; }
            if (D_005C5A60[0] == k - 1) {
                D_004DEAB0.l2E12[D_005C5A60[0]] &= 0x7F;
                D_004DEAB0.l2E12[k] |= 0x80;
            } else if (D_005C5A61[0] == k - 1) {
                D_004DEAB0.l2E12[D_005C5A61[0]] &= 0xBF;
                D_004DEAB0.l2E12[k] |= 0x40;
            }
            k--;
        } while (k > 0);
    }
    { int v = (u8)id; v = v | (u8)(D_004E18C2[k] & 0xC0); D_004E18C2[k] = v; }
    func_00311F70(D.a62C);
}
