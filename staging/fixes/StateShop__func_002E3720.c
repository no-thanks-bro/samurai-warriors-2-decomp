/* func_002E3720 (0x2E3720, 0x320) - batch 330 Part A: MATCH (was 88.4%).
 * What it is: buys the item under the cursor of the second sale list (money, "bought" bit, the list closed up) and puts its id into the sorted list l2E0A.
 *
 * Edit outside the function: one line in config/symbol_addrs.txt (the same as for func_002E18F0)
 *     // ld: D_00378680_CT = 0x378680;
 * What matched it: the item table as a member of a `const` struct object (func_002E18F0) and a plain `for`
 * (88.4 -> 88.9%). Then only the register of the list's id was left. It needs a variable that (1) was used
 * before the first loop's counter is set (here the price: 95.5% without) and (2) is assigned a second time
 * on one path of the loop (here at the end of the inner if; the compiler merges the two loads): only then
 * is it not replaced by the load's own register (88.9% without).
 * Stays global. */
typedef struct {
    u8 pad[0x1890];
    ShopDef r[0x36];            /* 0x1890 (TDEF's records) */
    u8 pad1B18[0x1D06 - 0x1B18];
    ShopDef2 r2[0x10];          /* 0x1D06 (T2's records) */
} ShopTblC;
extern const ShopTblC D_00378680_CT; /* = D_00378680 (config/symbol_addrs.txt, ld:) */
#define SHOP_CT D_00378680_CT
static inline void shop_bset(u8 *p, u8 m) {
    if (!(*p & m)) {
        *p |= m;
    }
}
//@ func_002E3720 0x2E3720
//== fix
void func_002E3720(void) {
    u32 id;
    u8 *b;
    u32 v; /* the price, then the id of a list entry */
    int k;

    id = D.e2E0[D.f7B3].id;
    v = D.e2E0[D.f7B3].price;
    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)v) - v;
    shop_bset(&D_004E189E[(int)id >> 3], 1 << ((int)id % 8));
    b = D_00378680 + id * 12;
    if (b[0x1891] >= 5) {
        D.f7CC = 1;
    }
    D.f7B8++;
    for (k = D.f7B3; k < D.n7AB - 1; k++) {
        func_002E3700(&D.e2E0[k], &D.e2E0[k + 1]);
    }
    D.e2E0[D.n7AB].id = 0x36;
    D.n7AB--;
    if (D.n7AB < 8) {
        D.f7B3 = MIN(D.n7AB - 1, D.f7B3);
        D.f7B2 = D.f7B3;
    } else if (D.n7AB - 8 < D.f7B3 - D.f7B2) {
        D.f7B3 = D.f7B3 - 1;
    }
    for (k = D.n628; k > 0; k--) {
        v = D.a620[k - 1];
        if (SHOP_CT.r[id].f0 > SHOP_CT.r[v].f0) {
            break;
        }
        if (SHOP_CT.r[id].f0 == SHOP_CT.r[v].f0) {
            if (SHOP_CT.r[id].f1 > SHOP_CT.r[v].f1) {
                break;
            }
            /* the game compares f0 again here (func_002E18F0 compares f1) */
            if (SHOP_CT.r[id].f0 == SHOP_CT.r[v].f0 && (int)id > (int)v) {
                break;
            }
            v = D.a620[k - 1];
        }
        SGS->l2E0A[k] = v;
    }
    D_004E18BA[k] = id;
    D.n628++;
    func_00311EE0(D.a620);
}
