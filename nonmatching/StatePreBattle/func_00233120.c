/* func_00233120 (0x233120, 0x580) -- PARKED, batch 77: best 94.6% (19 bad, comp 351 vs orig 351).
   The second item menu (list D_00598C68, count D_00598C6B, each player's pick D_00598C6C[p]; the
   owner bits of D_004E18C2: bit 6 = player 1, bit 7 = player 0): button 0x40 takes entry
   D_00598C74 (or says no: own pick / the other player's pick in 2-player mode with a message),
   0x80 gives it back, 0x10 goes back, 0x1000 / 0x4000 move. Sibling of func_00232CF0.
   Re-run:
     tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants nonmatching/StatePreBattle/func_00233120.c --short
   Exact: everything but two colour swaps. `o` from `SPBV->f68C` (with D_00598B0C[0] there the pad
   block colours differently: 71.5%); the pick read as `D_00598C6C[p]` each time (a `u8 *m`
   pointer makes MWCC reload it after the owner-bit stores: the original keeps it in v0).
   Left (pure colouring, the loads and their order are right): in the "take from the other
   player" arm the bit address is a1 / the player word a2 in the original (ours a2 / a1); in the
   "take" arm the cursor byte is a0 / the player word a1 (ours a1 / a0).
   Tried (8 runs, ~60 versions; templates in scratch_b77/t*_233120.c, not kept): inline parameter
   orders (i, pl) / (pl, i), u32 / u8 parameters, a pointer to the byte, two-definition and
   volatile reads of the player word / the cursor at each arm, function-scope `me` / `cur`
   assigned per arm (both declaration orders), the player word through SPBV->f68C.
   Batch 290 Part D: unchanged with the static same-unit callee(s) made global - not linkage. */
extern u8 D_00598C6C[];         /* .bss each player's pick in list D_00598C68 */
extern u8 D_004E18C2[];         /* owner bits by item (StateShop.c's extern; types.h once C) */
static inline void spb_clr(int i, int pl)
{
    if (pl == 1) {
        D_004E18C2[i] &= 0xBF;
    } else {
        D_004E18C2[i] &= 0x7F;
    }
}
static inline void spb_set(int i, int pl)
{
    if (pl == 1) {
        D_004E18C2[i] |= 0x40;
    } else {
        D_004E18C2[i] |= 0x80;
    }
}
//@ func_00233120 0x233120
//== best
void func_00233120(int p)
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
                spb_clr(D_00598C74[0], o);
                spb_set(D_00598C74[0], D_00598B0C[0]);
                if (D_00598C6C[p] < 3) {
                    spb_clr(D_00598C6C[p], D_00598B0C[0]);
                }
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            spb_set(D_00598C74[0], D_00598B0C[0]);
            if (D_00598C6C[p] < 3) {
                spb_clr(D_00598C6C[p], D_00598B0C[0]);
            }
        }
        func_00311F70(D_00598C68);
    } else if (trig & 0x80) {
        

        if (D_00598C74[0] == D_00598C6C[p]) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            spb_clr(D_00598C74[0], D_00598B0C[0]);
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
