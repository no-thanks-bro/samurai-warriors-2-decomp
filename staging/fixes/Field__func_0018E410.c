/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0018E410 (0x18e410, Field) -- MATCH. Parked attempt: nonmatching/Field/func_0018E410.c
   (standalone form), 95.3% (8 bad: prologue scheduling - the original loads w = D_003775D0[t]
   before the guard's beqz, with `sq s0` in its delay slot).
   The fix: both .rodata tables `const` - `extern const u16 D_003775D0[];` and
   `extern const int D_0037C440[];` (each alone: 95.3%, no change). A load from a const object
   may be scheduled above the prologue's register-save stores; from a plain extern it is not.
   No pragma, the body is the parked text unchanged.
   Needs in src/Field.c: line `extern u16 D_003775D0[];` (above func_0018DE30) becomes
   `extern const u16 D_003775D0[];` - checked on a copy of src/Field.c: all 42 C functions still
   MATCH and --data is clean (func_0018DE30 reads the table too). D_0037C440 is used only here.
   Check (against a copy of the unit with that one line changed, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/Field.c --variants staging/fixes/Field__func_0018E410.c
     -> fix MATCH    0 bad  comp 106  100.0%
   (against the unchanged unit the head's const D_0037C440 alone gives 95.3%.)
   Apply: make D_003775D0 const in src/Field.c, then tools/dk.sh python3 tools/apply_variant.py
   src/Field.c staging/fixes/Field__func_0018E410.c fix, move the extern to the unit's list,
   delete this file and the parked file, check with --data. */
extern const int D_0037C440[];      /* .rodata */
//@ func_0018E410 0x18e410
//== fix
void func_0018E410(StageHdr *h, u8 b, u8 c, int t)
{
    FldJ j;
    u16 w = D_003775D0[t];
    int v = D_0037C440[t];
    for (j = 0; j < 2; j++) {
        u8 i = 0;
        u8 m;
        u16 *row = *(u16 **)((u8 *)h + 8 + (u32)j * 4);
        u16 *rc = row + c * h->f54;
        if (h->f54 > 0) {
            do {
                FldDist *e = (FldDist *)&row[b];
                u16 d = e->d;
                u16 k = (b == i) ? v : e->k;
                if (d != 0xFFF) {
                    m = 0;
                    if (h->f54 > 0) {
                        do {
                            FldDist *q = (FldDist *)&row[m];
                            u16 x = ((FldDist *)&rc[m])->d;
                            u16 cur = q->d;
                            if (x != 0xFFF) {
                                u16 s = x + (d + w);
                                if (s < cur) {
                                    q->d = s;
                                    q->k = k;
                                }
                            }
                            m++;
                        } while (m < h->f54);
                    }
                }
                row += h->f54;
                i++;
            } while (i < h->f54);
        }
    }
}
