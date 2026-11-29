/* func_00232CF0 (0x232CF0, 0x430) -- FIX, batch 76 (scheduling study): MATCH.
   Replaces staging/nonmatching/StatePreBattle/func_00232CF0.c (batch 72, 96.2%; batch 75 moves
   it to nonmatching/StatePreBattle/). Two changes against that attempt, both "pin the chain the
   original issues first with a volatile read inside its own statement" (docs/notes/batch76.md):
   - X arm: `int me; int m = SPGS->f43D0[me = *(volatile int *)D_00598B0C].f0;` then
     `if (D_00598C50[D_00598C74[0]] == m)` (item first = the original's `bne a1(item), v1(m)`),
     and the inner else passes `me` to func_001A4800 (the original reuses the player word from a0;
     a second plain read of D_00598B0C[0] would be a reload after the volatile one: +2 insns).
   - triangle arm: `int m = SPGS->f43D0[*(volatile int *)D_00598B0C].f0;` then
     `if (D_00598C50[D_00598C74[0]] == m)` (loads stay player-first, `bne v0(item), v1(m)`).
   Checked against staging/StatePreBattle.c as of commit 25ae211 (its placeholder comment for
   0x232CF0; copy in scratch_sched/StatePreBattle.c) and against the working-tree
   src/StatePreBattle.c of batch 75's promotion (INCLUDE_ASM line), both:
     tools/dk.sh python3 tools/mwcc_try.py src/StatePreBattle.c --variants staging/fixes/StatePreBattle__func_00232CF0.c
     ->  fix   MATCH    0 bad  comp 266  100.0%
   Found with: scratch_sched/t2_232cf0.c (gen_variants: X=* ME=* Y=*, 50 versions, 1 run). */
//@ func_00232CF0 0x232cf0
//== fix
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
        int me;
        int m = SPGS->f43D0[me = *(volatile int *)D_00598B0C].f0;
        if (D_00598C50[D_00598C74[0]] == m) {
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
                func_001A4800(me, D_00598C50[D_00598C74[0]]);
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001A4800(D_00598B0C[0], D_00598C50[D_00598C74[0]]);
        }
        func_00311EE0(D_00598C50);
    } else if (trig & 0x80) {
        int m = SPGS->f43D0[*(volatile int *)D_00598B0C].f0;
        if (D_00598C50[D_00598C74[0]] == m) {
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
