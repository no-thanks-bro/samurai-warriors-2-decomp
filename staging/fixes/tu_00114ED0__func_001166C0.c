/* What it is: the CD read thread: sleeps, runs the queued read requests (a sector number or a file
   name) in chunks, then spins the drive down and signals the done semaphore.
   MATCH (batch 332; was 90.4%). The parameter is copied into `T114Cd *const d`, declared after the
   request words, so that it is numbered after lsn (without const the copy is propagated and the
   parameter's own number counts). Nothing outside the function changes. */
//@ func_001166C0 0x1166C0
//== fix
void func_001166C0(T114Cd *arg)
{
    /* declared in the order of their registers, fp down to s0 */
    T114CdFile f;
    u32 last;
    int i;
    u32 lsn;
    u32 off;
    u32 n;
    u32 buf;
    T114Cd *const d = arg;
    u8 *p;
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
