/* func_001E3580 (0x1E3580, 0x270, VU0) -- PARKED, batch 69: best 84.4% (34 bad, comp 154 vs orig 154).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E3580.c --short
   Three local vectors copied from .data templates D_00369060 / D_00369070 / D_00369080 with
   lq/sq + two lwc1/swc1 copies each: the 3-member union of guide section 6 "Template double
   copy" (E2VU) - the copies are EXACT in this form. What decided them (8 runs, ~230 versions
   from a tools/gen_variants.py template):
   - `E2Link *l = o->f28;` declared FIRST with its initialiser (any order with l after a / b / c,
     or `l = o->f28;` as a statement, gives other lui temp registers for the copies: 94 bad);
   - the second matrix call as the helper's argument (`vu0ApplyMatrix(o->f10, func_0014FBE0(..),
     p)`): a `void *m` reused for both calls added an s-register (frame 0x80);
   - `((E2Rec38 *)D_00582670)[D_0039C5C0].f18` (the cast keeps 0x18 in the load);
   - the first call's argument in a block local `int k` (40 -> 34 bad).
   Residual: (1) the original loads l (`lw s1, 0x28(a0)`) and D_0039C5C0 late (after the b copy /
   the c sq), ours hoists both to the top; (2) in all three table reads the record index and the
   u16 index take swapped registers (orig `sll a0, idx*7, 3` / `sll v1, fC, 2`; the second read
   orig base v1 / idx a1 / fC a0, ours base a1). Tried without effect: declaration orders of all
   four groups (24), union member orders, initialiser vs assignment, plain / cast / pointer /
   inline / reversed index spellings, volatile reads of l, D_0039C5C0 or l->fC, a table-pointer
   local. Next idea: index the table through a u16 local read before the record index
   (`u16 k = l->fC; ... f0[k]`), or an inline taking (record index, u16 index). */
//@ func_001E3580 0x1e3580
/* batch 129: the unit's own E2Link / E2Obj / D_00582670 (u8[]) are used now; the record view
   E2Rec38 and the f8 part pointer are casts (E2Link.f8 is an int in the unit). */
typedef struct { f32 x, y, z, w; } E2V4u;
typedef union { f32 a[4]; Vec q; E2V4u s; } E2VU;   /* 16-aligned through Vec */
extern E2VU D_00369060;
extern E2VU D_00369070;
extern E2VU D_00369080;
typedef struct { u8 pad0[0x14]; u16 f14; } E2Part;
typedef struct { E2Mi **f0; u8 pad4[0x14]; u16 *f18; u8 pad1C[0x1C]; } E2Rec38;
/* func_0014FBE0: the unit's own prototype (E2Mi *, int) since batch 141 */
void func_001E3290(E2Link *l, E2Obj *o);
//== best
void func_001E3580(E2Obj *o)
{
    E2Link *l = o->f28;
    E2VU a = D_00369060;
    E2VU b = D_00369070;
    E2VU c = D_00369080;
    void *m;
    E2VU *p;
    {
        E2Mi *k = ((E2Rec38 *)D_00582670)[D_0039C5C0].f0[l->fC];
        m = func_0014FBE0(k, 0x15);
    }
    func_001E3290(l, o);
    if (((E2Rec38 *)D_00582670)[D_0039C5C0].f18[l->fC] == 0x14) {
        c.q.y = -c.q.y;
    }
    vu0ApplyMatrix(&o->f10[o->f1C - 1], m, &c);
    if (l->f0 == o) {
        p = &b;
    } else {
        p = &a;
    }
    vu0ApplyMatrix(o->f10, func_0014FBE0(((E2Rec38 *)D_00582670)[D_0039C5C0].f0[((E2Part *)l->f8)->f14], 0x11), p);
}
