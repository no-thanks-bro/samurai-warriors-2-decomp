/* Fix file, batch 286 (harness only; study of the Persona 4 project's compiler tools).
   func_00335220 (0x335220, 0x150, tu_00332E20) -- MATCH (was parked at 94.0% since batch 13 /
   42 / 165: k / q swapped in s0 / s2).
   How it was found (docs/notes/batch286.md, step 3): a capture of the compiler's register
   colouring (mwccps2-debugger's b210 snapshot under GDB + wibo in a study container) and the
   Persona 4 project's colouring what-if model. The capture showed q as a compiler temporary
   (numbered after every declared local) and k as a declared local; the model said that
   swapping their scan places gives the original's s0 / s2. q becomes a declared local that
   keeps its number once it has a COPY USE - here a second name `r = q;` read in a later
   block (after the calls). With q surviving, the model named the last step: o numbered
   right after q, or k after o - plain declaration orders; all four such orders MATCH.
   Unit form: the unit's own types (T33Own, T33Tm, O33 = Obj70) and its two-argument
   func_0024F9B0 prototype - the original passes &v in a1 (the parked standalone file had a
   one-argument prototype and matched only because a1 already held &v).
   Checked (batch 286) against the live src/ and include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_00335220.c
     -> fix  MATCH  0 bad  comp 84  100.0%
   Apply: `tools/apply_variant.py src/tu_00332E20.c staging/fixes/tu_00332E20__func_00335220.c
   fix --func-only` and move the unit's `void func_003355B0(O33 *o, int k);` (now below
   func_003355B0's INCLUDE_ASM line) up into the prototype list above func_00335220 - the head
   line below stands in for it (func_002081D0 / func_002081F0 / func_0024F9B0 /
   func_002EACD0 are declared in types.h or the unit already); delete
   nonmatching/tu_00332E20/func_00335220.c and this file, update the unit's "PARKED"
   comment, `mwcc_try.py --data`, ninja. */
//@ func_00335220 0x335220
void func_003355B0(O33 *o, int k);   /* as the unit declares it further down */
//== fix
int func_00335220(T33Own *w, f32 dt) {
    T33Vec v;
    T33Tm *p = w->f10;
    int a;
    f32 t;
    t = *(volatile f32 *)&p->f04 + dt;
    a = 4.0f * p->f04;
    p->f04 = t;
    if (a != (int)(4.0f * t)) {
        func_002EACD0(0x70A, 0, (u8 *)w->f14 + 0x40);
    }
    if (!(t < 2.3f)) {
        u8 *q;
        O33 *o;
        u16 k;
        u8 *r;
        u16 id;
        o = w->f14;
        id = o->f54;
        k = func_002081D0(id);
        q = func_002081F0(id);
        o->f69 |= 7;
        func_003355B0(o, 0x7D);
        r = q;
        vu0InterVector(&v, r + 0x20, r + 0x10, 0.5f);
        vu0ApplyMatrix(&v, o, &v);
        func_0024F9B0(k, &v);
        return 1;
    }
    return 0;
}
