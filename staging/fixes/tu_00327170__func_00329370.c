/* The end of the sugoroku board's loading scene: sets the squares and their objects up and goes to board UI mode 5, or frees the board's parts.
   func_00329370 (0x329370, 0x310, tu_00327170) -- MATCH, study 326 Part I (was 96.9%).
   What made it match: the last table access through an inline whose small-board arm sets the
   pointer in two steps (`e = T + i * 14; e += 0x460;`): two assignments in one arm stop the
   select rebuild, so the join of the arms keeps its padding nop. The other accesses stay with
   the one-step inline (two steps there cost two instructions).
   No edit outside the function: the two inlines go in with it. Stays global. No data range. */
/* a square of the board tables: the big board's from 0, the small board's from 0x460 */
static inline T327SqT *t327_sq(int i)
{
    const u8 *e;
    if (G->size == 1) {
        e = D_0038C9F0 + i * 14;
    } else {
        e = D_0038C9F0 + i * 14 + 0x460;
    }
    return (T327SqT *)e;
}
/* the same in two steps (keeps the arms as branches) */
static inline T327SqT *t327_sq_step(int i)
{
    const u8 *e;
    if (G->size == 1) {
        e = D_0038C9F0 + i * 14;
    } else {
        e = D_0038C9F0 + i * 14;
        e += 0x460;
    }
    return (T327SqT *)e;
}
//@ func_00329370 0x329370
//== fix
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
            G->sq[i].f0 = t327_sq_step(i)->f4;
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
