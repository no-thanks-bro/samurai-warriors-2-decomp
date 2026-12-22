/* What it is: starts the sound stream system once: its semaphore, the SPU2 driver, the CD read thread.
   MATCH (batch 332; was 93.0%). The flag D_0039C438 is a function-local static in the original
   (`static int ready;` matches as well, but .sbss cannot come from C yet): MWCC then moves its
   load above the register saves. An extern that is const and has a section attribute gives the
   same code. NEEDS ONE EDIT OUTSIDE THE FUNCTION first, the flag's declaration (only this
   function uses it); without it the file scores 93.0%:
   sed -i 's/^extern int D_0039C438;$/extern const int D_0039C438 __attribute__((section(".sbss")));/' src/tu_00114ED0.c */
//@ func_00115580 0x115580
//== fix
int func_00115580(void)
{
    T114Sema s;
    int r;

    if (D_0039C438 == 0) {
        s.max_count = 1;
        s.init_count = 1;
        s.option = 0;
        D_0039C430 = CreateSema(&s);
        r = func_0010D440(0);
        func_00114ED0();
        if (r < 0) {
            DeleteSema(D_0039C430);
            return -1;
        }
        func_00115020(0);
        func_00114ED0();
        while (!func_0011AC90(2)) {
        }
        func_001168E0();
        /* declared const for the load above (a function-local static in the original) */
        *(int *)&D_0039C438 = 1;
    }
    return 0;
}
