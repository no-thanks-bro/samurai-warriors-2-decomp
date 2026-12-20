/* func_001166C0 - NON-MATCHING (batch 272): best 90.4% (14 bad, orig 136 / compiled 136 insns)
 * against staging/tu_00114ED0.c (a --variants file: the version below replaces the
 * function's placeholder there). The CD read thread (created by func_001168E0 with
 * D_00470400 as its stack and argument): sleep, run the queued requests (a sector number,
 * or with bit 31 a file name pointer as a 31-bit field: skip to ':' and search the file until
 * found), read in chunks of at most 0x400 sectors (func_001163F0), or by the buffer's mode
 * bits through func_00116450 / func_00116540, retry on -1, stop the batch on -2, count done
 * requests under DI / EI, spin the drive down, signal the done semaphore.
 * Diff class: registers only - the parameter d and the sector number lsn are swapped (the
 * original keeps d in s1, lsn in s5); the instructions and their order are the original's.
 * Tried (6 runs: 120 declaration orders twice, the load order of the three request words, the
 * clamp form, the search loop form, a `void *` parameter with a typed local (worse), and the
 * full pragma sweep on this version, none better).
 * What made the rest match: `d->req[i].x` (not a request pointer), `u8 *p` (lbu), the
 * search loop as `for (;;) { if (func_00115D60(..)) break; }` (a `while (!f())` loses the
 * original's `sltu; xori; bnez`), `k = n; if (k > 0x400) k = 0x400;`, sceCdlFILE with its
 * flag word (0x24: the 0xD0 frame), the request words read n, buf, off.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00114ED0.c --variants staging/nonmatching/tu_00114ED0/func_001166C0.c --short
 */
//@ func_001166C0 0x1166C0
//== best
void func_001166C0(T114Cd *d)
{

    T114CdFile f;
    u8 *p;
    int i;
    u32 last;
    u32 off;
    u32 n;
    u32 buf;
    u32 lsn;
    u32 k;
    int r;

    for (;;) {
        SleepThread();
        last = 0;
        lsn = 0;
        for (i = 0; i < d->n; i++) {
            off = d->req[i].n;
            n = d->req[i].f8;
            buf = d->req[i].fC;
            if (!(d->req[i].lsn & 0x80000000)) {
                lsn = d->req[i].lsn;
            } else if (d->req[i].lsn != last) {
                p = (u8 *)((T114Name *)&d->req[i].lsn)->addr;
                last = d->req[i].lsn;
                while (*p++ != ':') {
                }
                for (;;) {
                    if (func_00115D60(&f, (char *)p, 0)) {
                        break;
                    }
                }
                lsn = f.lsn;
            }
            do {
                if (!func_001165C0()) {
                    r = -2;
                    break;
                }
                if (buf & 0x80000000) {
                    r = func_00116450(lsn, off, n, buf);
                } else if ((buf & 2) && !(buf & 1)) {
                    r = func_00116540(lsn, off, n, buf);
                } else {
                    k = n;
                    if (k > 0x400) {
                        k = 0x400;
                    }
                    r = func_001163F0(-1, lsn, off, k, buf);
                    if (r == 1) {
                        n -= k;
                        off += k;
                        buf += k << 11;
                        if (n) {
                            r = -1;
                        }
                    }
                }
            } while (r == -1);
            if (r == -2) {
                break;
            }
            func_00132120();
            d->f820++;
            func_00132170();
        }
        if ((func_0010C880(1) & 0x41) == 0x41) {
            func_0010C828(1);
        }
        SignalSema(d->sema_done);
    }
}
