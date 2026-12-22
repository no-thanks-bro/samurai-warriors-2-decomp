/* func_00233120 (0x233120, 0x580) -- MATCH against src/StatePreBattle.c (batch 334 Part F; was 94.6%).
   What it is: the second item menu's input (list D_00598C68): 0x40 takes the entry under the cursor (from the other player too, or says no), 0x80 gives it back, 0x10 goes back, 0x1000 / 0x4000 move.
   What made it match: the two owner-bit inlines take the player first and as an enum (SpbWho); with an
   int player, or the item first, the registers of the take arms are swapped.
   Outside the function: the prototype becomes static (its only caller, func_00234160, is in the unit). */
/* whose owner bit of D_004E18C2 */
typedef enum { SPB_PL0, SPB_PL1 } SpbWho;
/* take player pl's owner bit off item i */
static inline void spb_clr(SpbWho pl, int i)
{
    if (pl == SPB_PL1) {
        D_004E18C2[i] &= 0xBF;
    } else {
        D_004E18C2[i] &= 0x7F;
    }
}
/* give item i to player pl */
static inline void spb_set(SpbWho pl, int i)
{
    if (pl == SPB_PL1) {
        D_004E18C2[i] |= 0x40;
    } else {
        D_004E18C2[i] |= 0x80;
    }
}
//@ func_00233120 0x233120
//== fix
static void func_00233120(int p)
{
    u8 msg[0x100];
    u8 buf[0x80];
    int o = (SPBV->f68C + 1) % 2;
    int k;
    int trig;
    int rep;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (trig & 0x40) {
        if (D_00598C74[0] == D_00598C6C[p]) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (D_00598C74[0] == D_00598C6C[o]) {
            if (D_004E2F70[0] & 2) {
                char *nm = func_0019D120((char *)buf, SPGS->pl[o].chara);
                int j = o + 0x206;
                func_00120820(msg, D_00388EC0[j], nm);
                func_001B5390(0, msg, 1);
                func_001B6660(0, k);
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                spb_clr(o, D_00598C74[0]);
                spb_set(D_00598B0C[0], D_00598C74[0]);
                if (D_00598C6C[p] < 3) {
                    spb_clr(D_00598B0C[0], D_00598C6C[p]);
                }
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            spb_set(D_00598B0C[0], D_00598C74[0]);
            if (D_00598C6C[p] < 3) {
                spb_clr(D_00598B0C[0], D_00598C6C[p]);
            }
        }
        func_00311F70(D_00598C68);
    } else if (trig & 0x80) {
        if (D_00598C74[0] == D_00598C6C[p]) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            spb_clr(D_00598B0C[0], D_00598C74[0]);
        } else {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        func_00311F70(D_00598C68);
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(1);
    } else if (rep & 0x1000) {
        if (D_00598C6B[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + D_00598C6B[0] - 1) % D_00598C6B[0];
    } else if (rep & 0x4000) {
        if (D_00598C6B[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + 1) % D_00598C6B[0];
    }
}
