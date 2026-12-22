/* func_002DF5C0 (0x2DF5C0, 0x760) - batch 330 Part B: MATCH (was 76.4%).
 * What it is: the input step of the item grid for player p: buys the item under the cursor once the question box is answered, else moves the cursor, asks or leaves.
 *
 * Edits outside the function: none needed. func_002DF380 (the grid's prices, called here) must be `static`, or
 * it clobbers v0 and p takes t0: the static prototype in this file's head does that. Tidier: make its own prototype
 * and definition static (its callers are this function and func_002E60D0) and drop the line.
 * What matched it (the buy block): the cursor and the id each in a local, the cursor first; the id of the unit's
 * enum type ShopId (as int / u32 the chain of the count byte is scheduled otherwise, or 4 is added in an own addiu);
 * the count byte as a member of the status block at the character's f04 (`addiu id, 0xC1; lbu 4(..)`); the money
 * read as a member of D_004DEAB0 (through D_004E0BF8 it is loaded before the count's store); i declared above j;
 * the count pointer of the last branch in two steps, the second an s32 sum (the operands of its addu).
 * Stays global. */
extern char *const D_00389138;
extern char *D_0037F0E0[];
/* a character's status block (GameChara + 4; tu_001A1EB0.c's T1AChr): the item counts at +0xC1 */
typedef struct {
    u8 pad0[0xC1];
    u8 cnt[0x27];       /* 0xC1 per item id: count in bits 0..6, bit 7 a flag */
} ShopStat;
#define SHOP_STAT(c) ((ShopStat *)&GS->chara[c].f04)
static void func_002DF380(int p);
//@ func_002DF5C0 0x2DF5C0
//== fix
void func_002DF5C0(int p)
{
    int k;
    int trig;
    int rep;
    int i;
    int j;
    int u = 5;
    int s;
    int id;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    switch (D.f76C) {
    case 5:
        j = 0;
        break;
    case 6:
        j = 1;
        break;
    case 7:
        j = 2;
        break;
    case 8:
        j = 3;
        break;
    }
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return;
    }
    if (u == 1) {
        if (s == 4) {
            {
                int k0 = D.f7B4;
                ShopId it = D.item[D.f780][j][k0].id;

                SHOP_STAT(GS->pl[D.f780].chara)->cnt[it] = (u8)((u8)(SHOP_STAT(GS->pl[D.f780].chara)->cnt[it] & ~0x80) + 1) | (u8)(SHOP_STAT(GS->pl[D.f780].chara)->cnt[it] & 0x80);
                D_004DEAB0.money = MAX((u64)D_004DEAB0.money, (u64)(u32)D.item[D.f780][j][k0].price) - (u32)D.item[D.f780][j][k0].price;
            }
            D.f7B8++;
            for (i = D.f7B4; i < 4; i++) {
                func_002DEA30(&D.item[D.f780][j][i], &D.item[D.f780][j][i + 1]);
            }
            D.item[D.f780][j][i].id = 0x28;
            D.f7A0[p][j]--;
            if (D.f7A0[p][j] > 0) {
                D.f7B4 = MIN(D.f7A0[p][j] - 1, D.f7B4);
            }
            func_002DF380(D.f780);
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005EC594[0] = D_005EC596[0];
        D_005EC598[0] = 1;
        D_005EC59C[0] = 0;
        func_002DE5C0(2);
    } else if (trig & 0x40) {
        if (D.f7A0[p][j] <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        id = D.item[D.f780][j][D.f7B4].id;
        if (id == 0x28) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        if (D_004E0BF8[0] < D.item[D.f780][j][D.f7B4].price) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389130);
            func_001B5390(0, buf, 1);
            func_001B6660(0, k);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389138, D_0037F0E0[id]);
            func_001B5390(1, buf, 1);
            func_001B6660(1, k);
        }
    } else if (rep & 0x20) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(9);
    } else {
        u8 *row = (u8 *)D.f7A0 + p * 4;
        u8 *pn = (u8 *)((s32)row + j);

        if (*pn > 1) {
            if (rep & 0x1000) {
                if (*pn > 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D.f7B4 = (D.f7B4 + *pn - 1) % *pn;
                }
            } else if (rep & 0x4000) {
                if (*pn > 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D.f7B4 = (D.f7B4 + 1) % *pn;
                }
            }
        }
    }
}
