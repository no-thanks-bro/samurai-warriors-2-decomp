/* func_001E3290 (0x1E3290, 0x2F0, VU0) -- PARKED, batch 141: best 94.7% (10 bad, comp 188 vs orig 188).
   Batch 288 (tools/regwhatif.py: renumber - &t (hoisted la, r126) after &a r113 and before the
   loop body's i*16 temp r123; 3 forms, 17 versions, none better): codegen emits v's sll before
   the call's &t (the complex argument first); tried &t through a pointer at the body top (no
   change), in the for-init or before the loop (87%: the la before the guard), the first
   vu0SubVector as an asm macro with the operands in order, &o->f10[i] passed directly with v
   assigned after it or not at all (no change).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E3290.c --short
   Called by func_001E3580 (parked) with its link l and object o: the segment from model
   l->f8's bone 0x11 to bone 0x10 (both points (0,0,0,1) through the bone matrices), d = twice
   that segment; every vector of o->f10 whose projection on d lies inside (0, 1) and that is
   closer than 17.4 to the scratchpad point 0x700000C0 is pushed out to 17.4 from the segment.
   All vu0.h helpers (ApplyMatrix, Sub / Add / ScaleVector, InnerProduct, Distance, Normalize).
   What decided it (4 runs + the pragma sweep, ~40 versions):
   - the model index read into a `u16 k` block local before `E2_SET->f00[k]` (the head's
     n*0x38 / k*4 registers: 20 -> 10 bad; the macro with the index inline, a record local,
     a part local, a cast record view all give the swapped pair);
   - locals declared a, b, d, t, u (stack 0x80 / 0x70 / 0x60 / 0x50 / 0x40), the init stores
     in either order.
   Residual: in the loop the address of t (sp+0x50) and the i*16 temporary take swapped
   registers (orig a3 / a2, ours a2 / a3). Tried without effect: v as `&o->f10[i]`,
   `o->f10 + i`, a byte-offset `i << 4`, declared outside the loop; t / u declared inside the
   loop; r / n declared at the top; r as one division expression; a guarded do-while; the
   scratchpad pointer in a local (63.5%); every pragma of tools/pragma_variants.py (none
   better). */
//@ func_001E3290 0x1e3290
typedef struct { u8 pad0[0x14]; u16 f14; } E2Part;
//== best
void func_001E3290(E2Link *l, E2Obj *o) {
    E2Mi *m;
    QVec a;
    QVec b;
    QVec d;
    QVec t;
    QVec u;
    int i;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    a.w = 1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    b.w = 1.0f;
    {
        u16 k = ((E2Part *)l->f8)->f14;
        m = E2_SET->f00[k];
    }
    vu0ApplyMatrix(&a, func_0014FBE0(m, 0x11), &a);
    vu0ApplyMatrix(&b, func_0014FBE0(m, 0x10), &b);
    vu0SubVector(&d, &b, &a);
    vu0AddVector(&b, &b, &d);
    vu0ScaleVector(&d, &d, 2.0f);
    for (i = 0; i < o->f1C; i++) {
        QVec *v = &o->f10[i];
        f32 r;
        f32 n;
        vu0SubVector(&t, v, &a);
        r = vu0InnerProduct(&t, &d);
        n = vu0InnerProduct(&d, &d);
        r = r / n;
        if (0.0f < r && r < 1.0f) {
            vu0ScaleVector(&t, &d, r);
            vu0AddVector(&t, &t, &a);
            vu0SubVector(&u, v, &t);
            if (vu0Distance(&u, (void *)0x700000C0) < 17.4f) {
                vu0Normalize(&u, &u);
                vu0ScaleVector(&u, &u, 17.4f);
                vu0AddVector(v, &u, &t);
            }
        }
    }
}
