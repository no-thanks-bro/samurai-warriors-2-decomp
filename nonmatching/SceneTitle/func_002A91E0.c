/* func_002A91E0 (0x2A91E0, the LZ family of func_002A8F10, window B = 13 bits) -- parked in
   batches 54-58 without a file; this file (batch 221) only records it, not retried.
   best 56.7% (func_002A8F10's best text with the window constants of B = 13). The residual,
   what was tried and the family macro: nonmatching/SceneTitle/func_002A8F10.c (same picture:
   every instruction and the schedule right, only the colours of the loop temporaries differ).
   When func_002A8F10 matches, this one follows with its constants.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/SceneTitle.c --variants nonmatching/SceneTitle/func_002A91E0.c --short
*/
//@ func_002A91E0 0x2a91e0
//== best
void func_002A91E0(StLz *h, u8 *dst)
{
    u8 *start = dst;
    u8 *lit = (u8 *)h + (h->lit & ~3);
    u64 m = 0;
    u64 *f = (u64 *)h + 1;
    int n = 0;
    u16 *code = (u16 *)((u8 *)h + (h->code & ~3));

    for (;;) {
        m >>= 1;
        if (m == 0) {
            m = 0x8000000000000000;
            f++;
        }
        if (*f & m) {
            *dst++ = *lit++;
            n++;
        } else {
            int w; int len; u8 *p;
            w = *code;
            len = w & 0x1FFF;
            if (len == 0) {
                return;
            }
            p = start + ((n & -0x2000) + len - 1);
            if ((n & 0x1FFF) < len) {
                p -= 0x2000;
            }
            len = (w >> 13) + 3;
            code++;
            n += len;
            for (; len != 0; len--) {
                *dst++ = *p++;
            }
        }
    }
}

