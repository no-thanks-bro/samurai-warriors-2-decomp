/* func_0022BE00 (0x22BE00, 0xA0) -- PARKED, batch 74: best 85.0% (6 bad, comp 40 vs orig 40).
   For each (kind, value) pick-up of list b (SpoB: 41 entries, count at 0x148) whose kind is not
   0x28..0x34: chara[pl[p].chara].fC5[kind] = value | (old & 0x80). Called by func_0022DAF0.
   Re-run (against the staging file's placeholder):
     tools/dk.sh python3 tools/mwcc_try.py staging/StatePostBattle.c --variants staging/nonmatching/StatePostBattle/func_0022BE00.c --short
   Exact: the loop shape (the index loop with a body-local `SpoGet *e = &b->e[i];` gives the
   original's `blez; daddu a3, zero` guard and the pointer IV; `for (i = 0, e = b->e; ...)` and the
   other pointer forms put `i = 0` before the guard, 14 bad), the double `andi 0x80; andi 0xFF`
   (`(u8)(x & 0x80)`), `or a0, v, masked` (`e->v | ...`).
   Left: register colouring of three temporaries in the store block. Original: `addu t0, v1(GS),
   t0(id)`, `lbu t2, 4(a2)` (e->v), `addu t0, a0(c*0xEC), t0`, `lbu/sb 0xC5(t0)`, `or a0, t2, a0`;
   ours: GS + id in t2, e->v in t0, the final address in t1.
   Tried (6 runs, ~50 versions): local / no local / function-scope id, u32 id, u8 v read first, a
   pointer to the byte, `&= 0x80; |= v`, the character index or the record or the player record
   as a local, the address as an integer sum `(u8 *)SPOGS + id + c * 0xEC + 0xC5`, while / for
   loops, indexed `b->e[i]`. */
//@ func_0022BE00 0x22be00
//== best
void func_0022BE00(int p, SpoB *b)
{
    int i;

    for (i = 0; i < b->n; i++) {
        SpoGet *e = &b->e[i];
        int id = e->id;
        if (id < 0x28 || id >= 0x35) {
            SPOGS->chara[SPOGS->pl[p].chara].fC5[id] = e->v | (u8)(SPOGS->chara[SPOGS->pl[p].chara].fC5[id] & 0x80);
        }
    }
}
