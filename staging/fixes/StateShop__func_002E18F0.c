/* func_002E18F0 (0x2E18F0, 0x2F0) - batch 330 Part A: MATCH (was 92.0%).
 * What it is: buys the item under the cursor of the first sale list (money, "bought" bit, the list closed up) and puts its id into the sorted list l2E12.
 *
 * Edit outside the function: one line in config/symbol_addrs.txt, a second name of the big table
 *     // ld: D_00378680_CT = 0x378680;
 * What matched it: the item table read as a `const` struct OBJECT (a member of D_00378680_CT). A cast of
 * D_00378680 (u8 []) does not do it, not even with D_00378680 itself declared const: the front end
 * hoists a load out of a loop only when the object is const. Then the plain `for` loop gives the
 * preheader (92.0 -> 98.4%); the item's level in a local for the two inner compares (-> MATCH).
 * `(int)id > e2` needs its cast although id is an int: without it id takes another register (87.7%).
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
extern u8 D_005C5A60[];
extern u8 D_005C5A61[];
//@ func_002E18F0 0x2E18F0
//== fix
void func_002E18F0(void) {
    ShopEnt *list = D.e280;
    ShopEnt *e;
    int id;
    u8 *b;
    int k;
    s32 off;

    off = D.f7B1 * 12;
    e = (ShopEnt *)(off + (s32)list);
    id = e->id;
    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)e->price) - e->price;
    shop_bset(&D_004E18A5[id >> 3], 1 << (id % 8));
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
    for (k = D.n62F; k > 0; k--) {
        int e2 = D.a62C[k - 1];
        if (SHOP_CT.r2[id].f0 > SHOP_CT.r2[e2].f0) {
            break;
        }
        if (SHOP_CT.r2[id].f0 == SHOP_CT.r2[e2].f0) {
            int lv = SHOP_CT.r2[id].f1;
            if (lv > SHOP_CT.r2[e2].f1) {
                break;
            }
            if (lv == SHOP_CT.r2[e2].f1 && (int)id > e2) {
                break;
            }
        }
        {
            int v = (u8)e2;
            v = v | (u8)(D_004DEAB0.l2E12[k] & 0xC0);
            D_004DEAB0.l2E12[k] = v;
        }
        if (D_005C5A60[0] == k - 1) {
            D_004DEAB0.l2E12[D_005C5A60[0]] &= 0x7F;
            D_004DEAB0.l2E12[k] |= 0x80;
        } else if (D_005C5A61[0] == k - 1) {
            D_004DEAB0.l2E12[D_005C5A61[0]] &= 0xBF;
            D_004DEAB0.l2E12[k] |= 0x40;
        }
    }
    {
        int v = (u8)id;
        v = v | (u8)(D_004E18C2[k] & 0xC0);
        D_004E18C2[k] = v;
    }
    func_00311F70(D.a62C);
}
