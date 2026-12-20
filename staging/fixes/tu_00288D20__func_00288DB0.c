/* func_00288DB0 (tu_00288D20, 0x190) - MATCH, batch 284 (study): the parked best below, unchanged, once src/tu_00288D20.c reads the board size through the board block - FIRST make that edit (t28d_home's `D_005C127A.size == 1` -> `T28D_TURN->size == 1` with `#define T28D_TURN ((T28DTurn *)(D_005BE140 + 0x313A))` in place of `extern T28DTurn D_005C127A;`, docs/notes/batch284.md). The price `sh` into D_005BE140 and the size byte then may alias, so the size's lui stays after the store. Check (after the edit): tools/dk.sh python3 tools/mwcc_try.py src/tu_00288D20.c --variants staging/fixes/tu_00288D20__func_00288DB0.c */
/* func_00288DB0 (tu_00288D20, 0x190): PARKED by batch 228 - best 99.0% (the lui of the board
   size scheduled before the price's sh). A --variants file against src/tu_00288D20.c (batch 228: staging/tu_00288D20.c);
   raises the level: + 0.4 of the price.

   Best: "best" 99.0% (2 bad of 99) - ours puts `lui v0, %hi(D_005C127F)` (the first
   instruction of the home-square select) between the subu / addu and the `sh` of the new
   price; the original issues it after the `sh`, as if a block boundary stood between the
   price store and the select. Everything else is exact.
   What made it (64.6% -> 99.0%): no square pointer (each access through T28D_GAME->sq[sq]),
   and the price read into an int local before the call (`v = price; price = v +/- f(sq);`,
   the original's `lh s4` before the jal; `+=` reads it after the call); v declared first.
   Tried (4 runs + one pragma_variants run, --set all: nothing above 99.0%): the store in an
   else of the early return, the home square into a local first, `==` with an empty then, a
   label before the select, the select as if / return (99.0%) or ?: (97.0%), the board size
   as D_005C127F[] or a byte cast, s16 / u16 v (91%), declaration orders. The twin func_00288F40
   has the same residue. */
//@ func_00288DB0 0x288db0
//== fix
int func_00288DB0(int sq, int j) {
        int v;
        int t0;
        int t1;
    if (T28D_GAME->sq[sq].lv >= 6U) {
        func_002E7B50(sq, 0xAA, 0);
        func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
        v = T28D_GAME->sq[sq].price;
        T28D_GAME->sq[sq].price = v + func_00288C90(sq);
    if (sq != t28d_home(j)) {
        T28D_GAME->sq[sq].lv++;
        func_002E72F0(sq, &t0, &t1);
        func_002E7A60(sq, t0, t1);
    }
    func_002E7B50(sq, 0xAA, 0);
    func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
    return 1;
}
