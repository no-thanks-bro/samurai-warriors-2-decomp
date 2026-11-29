/* func_00232CF0 (0x232CF0, 0x430) -- PARKED, batch 72: best 96.2% (15 bad, comp 266 vs orig 266).
   Menu page 9 (func_00234160's jump table): the item choice of player p - X takes / gives the
   item under the cursor (message "%s ..." when it is the other player's in a two-player game),
   O / triangle / up / down.
   Re-run (in staging: put the `//== best` function below in place of the placeholder in a scratch
   copy of staging/StatePreBattle.c as a `//@ func_00232CF0 0x232cf0` tagged definition, then
   --variants against that copy - checked so, 96.2%; after the promotion against the INCLUDE_ASM
   line of src/StatePreBattle.c):
     tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants nonmatching/StatePreBattle/func_00232CF0.c --short
   Left: the two "is it my item" compares. (1) X arm: the original loads the player word first,
   then the cursor byte, computes the item address in v0 / the record address in v1 and loads the
   record word before the item byte (`lw v1, 0x43D0(v1); lbu a1, 0(v0); bne a1, v1`); every form
   below loads the cursor byte into a1 first (item address in v1). (2) triangle arm: the loads are
   exact, only `bne v1, v0` instead of `bne v0, v1` (with the item written first the load order
   changes).
   What it needed: the first read of the player word (for the other player, `(w + 1) % 2`) through
   a second symbol, `SPBV->f68C` (= D_00598B0C; the original loads it again in the X arm: as
   `D_00598B0C[0]` both reads are CSE'd, 70.3%); the format index as a separate `int j = o +
   0x204;` (`D_00388EC0[o + 0x204]` folds 0x810 into %lo); `int trig / rep` from padn_trig /
   padn_rep (the second padn_ok reuses the first test, as in the original).
   Tried (12 runs): both compares as item == mine / mine == item, with the record word or the
   item read into an int / u8 local first, in both arms independently (about 100 versions); the
   `% n` steps with the operands swapped. Ideas left: a local for the cursor byte, the X arm's
   compare inside an inline returning the item, the item list as a struct {u8 id[8]; u8 n;}. */
//@ func_00232CF0 0x232cf0
//== best
void func_00232CF0(int p)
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
        int m = SPGS->f43D0[D_00598B0C[0]].f0;
        if (m == D_00598C50[D_00598C74[0]]) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (D_00598C50[D_00598C74[0]] == SPGS->f43D0[o].f0) {
            if (D_004E2F70[0] & 2) {
                char *nm = func_0019D120((char *)buf, SPGS->pl[o].chara);
                int j = o + 0x204;
                func_00120820(msg, D_00388EC0[j], nm);
                func_001B5390(0, msg, 1);
                func_001B6660(0, k);
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                func_001A4800(D_00598B0C[0], D_00598C50[D_00598C74[0]]);
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001A4800(D_00598B0C[0], D_00598C50[D_00598C74[0]]);
        }
        func_00311EE0(D_00598C50);
    } else if (trig & 0x80) {
        if (SPGS->f43D0[D_00598B0C[0]].f0 == D_00598C50[D_00598C74[0]]) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001A4910(D_00598B0C[0]);
        } else {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(1);
    } else if (rep & 0x1000) {
        if (D_00598C58[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + D_00598C58[0] - 1) % D_00598C58[0];
    } else if (rep & 0x4000) {
        if (D_00598C58[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + 1) % D_00598C58[0];
    }
}
