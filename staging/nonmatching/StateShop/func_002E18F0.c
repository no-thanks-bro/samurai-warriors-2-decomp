/* func_002E18F0 (0x2E18F0, 0x2F0) -- PARKED, batch 57: best 84.0% (37 bad, comp 187 = orig).
   Re-run (after the promotion, against the INCLUDE_ASM line of src/StateShop.c):
     tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002E18F0.c
   Needs func_002E18D0 static and defined above it (a0 / a3 are kept across the call).
   Residual: t-register colouring only. In the insertion loop's preheader the original has lv in
   a3 and the hoisted &T2[id].f0 in t0 (ours swapped), and in `l = (u8)e2 | (u8)(l & 0xC0)` the
   original loads l into the or's destination register (ours: the masked e2 there); same for the
   final store after the loop. Structure is right: the ShopTbl2 cast view of D_00378680 + 0x1D06,
   the first compare through a block-local `lv` in a do-while under `if (k > 0)` (the second
   compare reloads through the hoisted address), the `shop_bset(&f[n >> 3], 1 << (n % 8))` flag
   inline, compares written bound-first (`lv > x` gives `slt at`), `&list[k] + 1` for the copy.
   D_004DEAB0x is a harness stand-in: GameState with the shop's members (l2E12 at 0x2E12) - for
   the promotion add those members to types.h GameState and write D_004DEAB0.l2E12. The two
   mark bytes as separate labels D_005C5A60 / D_005C5A61 (or struct members: same score).
   4 of 8 runs used. */
typedef struct { u8 f0; u8 f1; } ShopDef2;
typedef struct { u8 pad[0x1D06]; ShopDef2 r[1]; } ShopTbl2;
#define T2 ((ShopTbl2 *)D_00378680)
static inline void shop_bset(u8 *p, u8 m) {
    if (!(*p & m)) {
        *p |= m;
    }
}
extern ShopGs D_004DEAB0x;     /* stand-in: GameState with the shop's members */
extern u8 D_005C5A60[];
extern u8 D_005C5A61[];
//@ func_002E18F0 0x2E18F0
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
                if (T2->r[id].f1 == T2->r[e2].f1 && (int)id > e2) {
                    break;
                }
            }
            D_004DEAB0x.l2E12[k] = (u8)(D_004DEAB0x.l2E12[k] & 0xC0) | (u8)e2;
            if (D_005C5A60[0] == k - 1) {
                D_004DEAB0x.l2E12[D_005C5A60[0]] &= 0x7F;
                D_004DEAB0x.l2E12[k] |= 0x80;
            } else if (D_005C5A61[0] == k - 1) {
                D_004DEAB0x.l2E12[D_005C5A61[0]] &= 0xBF;
                D_004DEAB0x.l2E12[k] |= 0x40;
            }
            k--;
        } while (k > 0);
    }
    D_004E18C2[k] = (u8)(D_004E18C2[k] & 0xC0) | (u8)id;
    func_00311F70(D.a62C);
}
