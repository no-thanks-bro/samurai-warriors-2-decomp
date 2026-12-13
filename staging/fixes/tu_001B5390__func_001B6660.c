/* Fix file, batch 208 (harness only; study: a reload the original keeps). func_001B6660
   (0x1B6660, 0x1A4, tu_001B5390) -- MATCH (was parked at 93.3%, batch 192).
   Opens window i (the parked file's header describes it). Its only miss was scheduling: the
   original keeps slot 3's `e->time = 0` (`sb zero, 0x122(s0)`) right after the jal and leaves
   `beq a0, v1; nop` on the layout-flag test; ours moved the store into that delay slot. The
   flag as a MEMBER of the unit's .bss block (`W.flag`, D_004E3090 + 0x2B48) fixes it: a store
   through a pointer may alias a struct member, so MWCC cannot move the store below the flag's
   load; it may for the incomplete array `extern u8 D_004E5BD8[];` (which a pointer store
   never touches). The same member form gives func_001BB4A0's reload without volatile.
   Checked (batch 208) against src/tu_001B5390.c and include/ as on 2026-12-13 with Apply (a)
   done in a scratch copy of the unit (nothing else changed; the function still its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py <copy> --variants staging/fixes/tu_001B5390__func_001B6660.c
     -> fix  MATCH  0 bad  comp 105  100.0%
   After (a) the same command on src/tu_001B5390.c checks it. Both fix files applied to the copy
   (apply_variant.py): `mwcc_try.py <copy> --data` -> 35/35 match (34 C functions + 0x1B6660).
   Note: a stand-in struct under another symbol gives the reload too but NOT func_001B6660's
   order (93.3%): the record pointer e = &W.e[i] points into D_004E3090, so only a flag inside
   the same symbol keeps the store above the flag's load.
   Apply (shared with the other tu_001B5390 fix file of batch 208; do (a) once, first):
   (a) in src/tu_001B5390.c complete T1B5Work to the end of the unit's .bss row (0x4E5BE0):
       after the member `T1B5Ent e[5];` (0x2574) add
         u8 fade[4];   // 0x2B3C D_004E5BCC (T1B5Fade; the unit keeps its own label for it)
         u8 msg[8];    // 0x2B40 D_004E5BD0 (T1B5Msg; the same)
         u8 flag;      // 0x2B48 D_004E5BD8 the layout flag
         u8 pad2B49[7];
       (the notes as block comments in the unit) and make the size comment 0x2B50. Nothing
       else uses the complete type (types.h has only the incomplete `struct T1B5Work`), and
       every other function keeps `D_004E5BD8[0]` / D_004E5BCC / D_004E5BD0 as they are.
   (b) `tools/apply_variant.py src/tu_001B5390.c staging/fixes/tu_001B5390__func_001B6660.c fix
       --func-only`, and put the two inlines t1b5_fmax / t1b5_mapy of the head here into the unit
       above the function; delete nonmatching/tu_001B5390/func_001B6660.c and this file,
       `mwcc_try.py --data`, ninja. */
//@ func_001B6660 0x1b6660
static inline f32 t1b5_fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline void t1b5_mapy(int *y) {
    T1B5Mn *m = (T1B5Mn *)D_0058DBA0;
    if (y != NULL) {
        if (((T1B5MnFl *)&D_0058DE23)->b3) {
            *y = 0x98;
        } else {
            *y = 32.0f + t1b5_fmax(100.0f, m->f24C);
        }
    }
}
//== fix
void func_001B6660(int i, int k) {
    T1B5Ent *e = &W.e[i];
    switch (i) {
    case 0:
    case 1:
        e->time = 1;
        break;
    case 2:
        if (t1b5_sub(i)->f1 == 0) {
            e->time = 10;
        } else {
            e->time = 20;
        }
        break;
    case 3:
        func_00244890(0xC, 0, 0, 0x3FFF, 0x1000);
        e->time = 0;
        if (W.flag != 1) {
            t1b5_mapy(&e->y);
        }
        break;
    case 4:
        e->time = 10;
        break;
    }
    e->st = 1;
    e->pad = k;
}
