/* Score (batch 165, tools/check_parked.sh): best 33.3% today against src/SceneTitle.c as it is; the 92.9% below needs func_002A92D0 and the four unpackers as static C above it. */
/* func_002A9360 (0x2A9360, 0x40) -- parked, batch 54: blocked by the func_002A8F10 family
   (nonmatching/SceneTitle/func_002A8F10.c), and 2 bad of its own (92.9%), 3 runs.
   It returns the buffer from func_00102D80 without saving it: v0 survives the call of
   func_002A92D0 only when func_002A92D0 and the four unpackers are `static` C defined above it
   (none of them writes v0). With those in C and static, this version is 2 bad: the original
   reads h->size through the s-register copy (`daddu s0, a0; lw a1, 4(s0)`), ours through a0
   (`lw a1, 4(a0)`). Tried: a local copy of h, the call nested in the argument, an inline
   getter, an int * view, `register`, a volatile read (all 2 bad). With the unpackers in asm,
   d needs an s-register (more bad).
   Re-run (after making the family and func_002A92D0 static C): tools/dk.sh python3
   tools/mwcc_try.py src/SceneTitle.c --variants nonmatching/SceneTitle/func_002A9360.c --short
*/
//@ func_002A9360 0x2a9360
//== best
void *func_002A9360(StLz *h)
{
    u8 *d = func_00102D80(0x10, h->size);

    func_002A92D0(h, d);
    return d;
}
