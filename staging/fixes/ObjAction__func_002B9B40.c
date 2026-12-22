/* Calls a callback on every object of the grid cells between two neighbouring blocks, once per object; 0 when a callback stops it.
   func_002B9B40 (0x2B9B40, 0x2A0, ObjAction.c) -- MATCH, study 326 Part I (was 98.8%).
   What made it match: the spilled parameter a0 through a copy `g` that is set twice, before the
   loops and again in the body of the innermost one (`g = a0;`, a no-op): two definitions that are
   merged with the parameter get a 16-byte spill slot (sp+0xB0), one gets the 4-byte home (sp+0xBC).
   No edit outside the function. Stays global. No data range. */
//@ func_002B9B40 0x2B9B40
//== fix
int func_002B9B40(int a0, u8 *p1, u8 *p2, int (*cb)(Obj70 *, u8 *), u8 *ctx)
{
    ObjNode *n;
    int x1;
    int y1;
    int y;
    int x;
    int x0;
    u8 mask;
    u8 *bp;
    u8 m;
    Obj70 *o;
    u8 k;
    u32 id;
    int g;

    g = a0;     /* set twice: a 16-byte spill slot */
    if (p1[0] == p2[0]) {
        x0 = p1[0] * 10 + 1;
        y = (p1[1] + p2[1]) * 5 + 3;
        mask = 5;
        x1 = x0 + 8;
        y1 = y + 4;
    } else {
        y = p1[1] * 10 + 1;
        x0 = (p1[0] + p2[0]) * 5 + 3;
        x1 = x0 + 4;
        mask = 10;
        y1 = y + 8;
    }
    func_00118920(OBJ_SEEN, 0x50);
    for (; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            for (n = func_00194990(g, x, y); n; n = n->next) {
                g = a0;
                id = n->id;
                bp = OBJ_SEEN + (id >> 3);
                m = 1 << (id & 7);
                if (!(m & *bp)) {
                    *bp |= m;
                    o = &OBJ_ARRAY[id];
                    k = func_002081B0(o->f54, 10);
                    if (bit738(k)) {
                        if (!(D_0038DDC0[D_0039C71C[k].type].f10 & 2) || (mask & (1 << o->f5B))) {
                            if (!cb(o, ctx)) {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
