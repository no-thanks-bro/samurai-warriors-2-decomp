/* Fix file, batch 84 (study: which of two live values gets which register).
   func_002BB4A0 (0x2BB4A0, 0x170) -- MATCH. Replaces the parked attempt
   nonmatching/ObjAction/func_002BB4A0.c (batch 39: 96.7%, 3 bad: the entry address
   D_0039C71C + i*3 in a1 / a0 swapped).
   What made it match: the second loop's entry as a body-local pointer, `ActEnt *e =
   &D_0039C71C[i];`, and the flip test as an inline taking the entry (oa_flipe) - under the
   function's `opt_propagation off` the pointer is a variable defined in its own statement,
   so the original's base / index registers (lw a0 base; addu a1 i*3; addu a1, a0, a1) follow.
   The `D_0038DDC0[D_0039C71C[i].type]` test stays as it was (MWCC CSE's its address with e).
   Checked against: src/ObjAction.c (commit a20a338, INCLUDE_ASM line), with the live include/
   and with batch 84's snapshot of include/:
     tools/dk.sh python3 tools/mwcc_try.py src/ObjAction.c --variants staging/fixes/ObjAction__func_002BB4A0.c
     -> fix  MATCH  0 bad  comp 91  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/ObjAction.c staging/fixes/ObjAction__func_002BB4A0.c fix
   (the head's inline goes above the function; the pragma push / pop lines come with the version),
   then delete this file and nonmatching/ObjAction/func_002BB4A0.c and the PARKED comment above
   the INCLUDE_ASM line. */
static inline int oa_flipe(ActEnt *e)
{
    int f1 = e->f1;

    return D_004E2DC0[0] == 2 ? f1 != 0 : f1 == 1;
}
//@ func_002BB4A0 0x2BB4A0
//== fix
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
void func_002BB4A0(void)
{
    u32 i;
    u32 n;
    u32 off;

    if (D_004E2F7C[0] == 1) {
        func_002BB8D0();
    } else {
        i = 0;
        n = func_00196F70();
        if (n != 0) {
            off = 0;
            do {
                func_002BA9E0((Obj70 *)((u8 *)OBJ_ARRAY + off), 0);
                i++;
                off += 0x70;
            } while (i < n);
        }
    }
    for (i = 1; i < D_0039C740; i++) {
        ActEnt *e = &D_0039C71C[i];
        if (oa_flipe(e)) {
            func_002BAFE0(i, 2);
        } else if (D_0038DDC0[D_0039C71C[i].type].f10 & 0x20) {
            func_002BAFE0(i, 3);
        }
    }
    if (D_004E2F7C[0] == 1) {
        func_002BBB60();
    }
    func_001FD2A0();
}
#pragma pop
