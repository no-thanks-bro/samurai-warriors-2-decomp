/* func_00329370 (0x329370, 0x310) -- PARKED, batch 196: best 96.9% (6 bad, 192 insns for 194).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00327170.c --variants staging/nonmatching/tu_00327170/func_00329370.c --short
   The scene's end: in mode 0x16 the loading screen ends (func_003550D0), func_001DB380, the
   squares' values from the board's square table (D_0038C9F0, 14-byte records, the small
   board's at +0x460), func_002E8B20, ModelSugo6.c's objects a[0..1] hidden / b[0..3] f290 = 1,
   each square object at (330 x, 0, 330 z, 1), the players' records (func_00289490 for 4 x 3),
   board UI mode 5; otherwise the board parts are freed.
   Diff class: one alignment nop. The third table access of the second loop (`G->sq[i].f0 =
   t327_sq(i)->f4`) has its join label 8-aligned in the original (nop at 0x32958C); ours is
   not padded (a rebuilt select - its arms assign one temp only, while the x / z accesses keep
   t6 live across their join and stay padded); the branch offsets after it shift by 4.
   What decided the rest: the table address as ModelSugo6.c writes it (`D_0038C9F0 + i * 14`,
   `+ 0x460` in the else arm, through an inline per access: 36.6% -> 92.8%), the loop bound
   `t327_sq_count() > i`, vu0CopyVector for the position, the last double loop with the
   names swapped (`for (j < 4) for (i < 3) func_00289490(j, i)`: outer counter in s1, 96.9%).
   Tried (7 runs + the pragma sweep, nothing better): the access as a ternary macro (each of
   the three or only the third), the cast views for the square stores / the object table,
   declaration orders; `opt_rebuildconditionals off` pads the join but changes other code (90.3%).
*/
static inline T327SqT *t327_sq(int i)
{
    u8 *e;
    if (G->size == 1) {
        e = D_0038C9F0 + i * 14;
    } else {
        e = D_0038C9F0 + i * 14 + 0x460;
    }
    return (T327SqT *)e;
}
//@ func_00329370 0x329370
//== best
void func_00329370(void)
{
    int i;
    int j;
    QVec v;

    if (D_0039C894.cur == 0x16) {
        func_003550D0();
        func_001DB380();
        for (i = 0; t327_sq_count() > i; i++) {
            G->sq[i].f0 = t327_sq(i)->f4;
        }
        func_002E8B20();
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        D_005C5C30.b[0]->f290 = 1;
        D_005C5C30.b[1]->f290 = 1;
        D_005C5C30.b[2]->f290 = 1;
        D_005C5C30.b[3]->f290 = 1;
        for (i = 0; t327_sq_count() > i; i++) {
            v.x = 330.0f * t327_sq(i)->x;
            v.y = 0.0f;
            v.z = 330.0f * t327_sq(i)->z;
            v.w = 1.0f;
            vu0CopyVector(&(&D_005C5C30)->c[i]->pos, &v);
            G->sq[i].f0 = t327_sq(i)->f4;
        }
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 3; i++) {
                func_00289490(j, i);
            }
        }
        PS.f588 = PS.f587;
        PS.f587 = 5;
        func_00299BF0(5);
    } else {
        func_0017C150();
        func_00292FD0();
        func_00292EA0();
        func_0029C000();
        func_0028C210();
    }
}
