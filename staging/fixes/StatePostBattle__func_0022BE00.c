/* Fix file, batch 84 (study: which of two live values gets which register).
   func_0022BE00 (0x22BE00, 0xA0) -- MATCH. Replaces the parked attempt
   nonmatching/StatePostBattle/func_0022BE00.c (batch 74: 85.0%, 6 bad: GS + id, e->v and the
   final address coloured t2 / t0 / t1 where the original has t0 / t2 / t0).
   What made it match (the batch 84 rule): the value the original keeps in the HIGHER register
   although it is issued later (e->v, t2) is defined FIRST - a two-definition local `int v =
   e->v; ... v = v | ...;` (its load still floats down to the original's place) - and the
   character index is read through a volatile pointer right after it (the head pin of batch 76),
   so the index load and GS + id follow in the original's order and registers.
   Checked against: src/StatePostBattle.c (commit a20a338, INCLUDE_ASM line), with the live
   include/ and with batch 84's snapshot of include/:
     tools/dk.sh python3 tools/mwcc_try.py src/StatePostBattle.c --variants staging/fixes/StatePostBattle__func_0022BE00.c
     -> fix  MATCH  0 bad  comp 40  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/StatePostBattle.c staging/fixes/StatePostBattle__func_0022BE00.c fix,
   then delete this file, nonmatching/StatePostBattle/func_0022BE00.c and the NON-MATCHING
   comment above the INCLUDE_ASM line. */
//@ func_0022BE00 0x22be00
//== fix
void func_0022BE00(int p, SpoB *b)
{
    int i;

    for (i = 0; i < b->n; i++) {
        SpoGet *e = &b->e[i];
        int id = e->id;
        if (id < 0x28 || id >= 0x35) {
            int v = e->v;
            int c = *(volatile int *)&SPOGS->pl[p].chara;
            v = v | (u8)(SPOGS->chara[c].fC5[id] & 0x80);
            SPOGS->chara[c].fC5[id] = v;
        }
    }
}
