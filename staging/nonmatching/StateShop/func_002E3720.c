/* func_002E3720 (0x2E3720, 0x320) -- PARKED, batch 57: best 88.4% (27 bad, comp 199 = orig).
   Re-run (after the promotion, against the INCLUDE_ASM line of src/StateShop.c):
     tools/dk.sh python3 tools/mwcc_try.py src/StateShop.c --variants nonmatching/StateShop/func_002E3720.c
   Needs func_002E3700 static and defined above it (a2 / t1 / t2 / v0 are kept across the call).
   Residual: register colouring of the insertion loop's preheader: the original materialises
   D_005C5430 in a0 and D_004DEAB0 in v1 (own lui each) and puts the record pointer in v0
   (reusing id*12); ours shares the D_005C5430 lui with the n628 load and colours v1 / v0 / a0
   the other way, so k / e2 / lv shift by one t-register. Probably the original's statics are
   separate objects (n628 has its own symbol): `D_005C5A58[0]` for n628 changed nothing.
   What fixed the rest (64.8% -> 88.4%): u32 id (signed casts where the original is signed),
   shop_bset(&f[n >> 3], 1 << (n % 8)), the ShopTbl12 cast view of D_00378680 + 0x1890 in the
   loop with a block-local lv in a do-while under `if (k > 0)`, compares bound-first.
   8 of 8 runs used. */
typedef struct { u8 f0; u8 f1; u8 pad[10]; } ShopDef12;
typedef struct { u8 pad[0x1890]; ShopDef12 r[1]; } ShopTbl12;
#define T12 ((ShopTbl12 *)D_00378680)
static inline void shop_bset(u8 *p, u8 m) {
    if (!(*p & m)) {
        *p |= m;
    }
}
//@ func_002E3720 0x2E3720
//== best
void func_002E3720(void) {
    u32 id;
    u8 *b;
    int k;
    id = D.e2E0[D.f7B3].id;
    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)D.e2E0[D.f7B3].price) - D.e2E0[D.f7B3].price;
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
    k = D.n628;
    if (k > 0) {
        int lv = T12->r[id].f0;
        do {
            int e2 = D.a620[k - 1];
            if (lv > T12->r[e2].f0) {
                break;
            }
            if (T12->r[id].f0 == T12->r[e2].f0) {
                if (T12->r[id].f1 > T12->r[e2].f1) {
                    break;
                }
                if (T12->r[id].f0 == T12->r[e2].f0 && (int)id > e2) {
                    break;
                }
            }
            SGS->l2E0A[k] = e2;
            k--;
        } while (k > 0);
    }
    D_004E18BA[k] = id;
    D.n628++;
    func_00311EE0(D.a620);
}
