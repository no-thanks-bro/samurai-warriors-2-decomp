/* func_00238A50 (tu_00236970, 0x430) - PARKED: 32 bad, 91.4% (batch 115, 3 more runs; version
 * `best`). Batch 111: 49 bad after 12 runs (the cap), its version is `b111`.
 * A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants nonmatching/tu_00236970/func_00238A50.c --short
 * Breadth-first fill of the 11 x 8 tables blk / out from entry e (queue q of TuSel bytes; the
 * only caller is func_00238780, parked asm). Frame (0x160), prologue, every s-register, the
 * spill slots (h 0xEC, c 0xD0, k * 8 0xB0, &q[head] 0xC0, the sq of ne 0xA0) and the loops match.
 * What got it from 38% to 86%:
 *   - `head = 0; k = tail = 0;` - `int k = 0` is copy-propagated (`andi a2, zero, 0xF`), the
 *     chained assignment keeps k in s0 and the guard still folds to `beqz tail`;
 *   - `int m` with `(u8)(...)`: a `u8 m` gets a byte home (sb / lbu 0xE0) instead of fp;
 *   - blk / out as `[][8]` arrays (out + k * 8 + m in that order);
 *   - `extern const u8 D_003775E0[]` (made const in src, all 27 C functions unchanged): the
 *     mask is loaded once before the outer loop into s0;
 *   - `ne = (TuEnt *)n->f4 + m` before the inner loop (the TU_ENTS macro reloads n->f4 in it);
 *   - ne declared first in the loop block (43210 of a 120-order perm run).
 * Left (2 places):
 *   1. the first block: ours schedules the &q[head] IV start (`addiu sp, 0xF0; sw 0xC0`) before
 *      the `beqz s3` guard, the original after it (with the &q[tail] IV and the mask load);
 *      the s0 bitfield ops then use other a-registers. Tried: head = 0 at the top / in the
 *      for-init / after the push / before the loop, a while loop, `int k = 0` forms.
 *   2. the inner-loop preheader: the original's nd (`andi a2`) and the D_0037C410 base (a3) /
 *      &blk[k][m] (t1) are numbered after ours (ours t1 / a2 / a3). `(u8)(d + 1)` inline is worse
 *      (60%). Next: a perm of the preheader statements, nd as a block-local of the inner loop.
 * Batch 115 (3 runs, 41 versions; templates scratch_b115/t_8a50*.c, not tracked):
 *   - `head = k = tail = 0;` (one chain, head first or second) 86.5% -> 91.0%: the &q[head] IV
 *     start moves below the guard, but head is no longer known to be 0 there - the guard is
 *     `beq s2, s3` (orig `beqz s3`), the IV start `addu v0, s2, sp; addiu 0xF0` (orig `addiu
 *     v0, sp, 0xF0`), and the `bnez v0` after the fn call loses the original's `nop` after its
 *     `b` (-1 insn there, +1 in the IV start). `k = tail = head = 0` (head last) = batch 111's.
 *   - `TuBlk *cb = &blk[k][m];` named before nd (`jj = cb->j`): &blk[k][m] gets the original's t1;
 *     then nd (t0) and the D_0037C150[k] row (a3) are swapped (orig a2 / t0), D_0037C410's
 *     base a2 (orig a3). 91.4%.
 *   - No effect: `d = d + 1` with d for nd (`d++` is worse, 60%), the order of nd / ne, the
 *     declaration order of head / tail. Worse: D_0037C410 through a named `int *dt` (50-55%).
 *   Next: nd as the later web of a variable used before (batch 96 rule (4)); the guard with
 *   head known 0 but the IV start below it is still open.
 * Batch 231 (study 232's idiom 2, one run): the loop block's ne / cb / nd / j / n / t declared
 * at the function head (before tail, before head, after d; j / nd first): 91.4% each, no
 * change.
 */
//@ func_00238A50 0x238a50
//== best
void func_00238A50(StageHdr *h, u8 *ent, TuBlk (*blk)[8], u8 (*out)[8])
{
    u8 pos0[2];
    TuSel s0;
    u8 pos[2];
    TuSel s1;
    TuSel q[0x58];
    int tail;
    int head;
    u8 *e = ent;
    int k;
    FldCell *c;
    int m;
    u8 d;

    head = k = tail = 0;
    func_00118BC0(blk, 0x80);
    func_00118950(out, 0x80, 0xFF);
    *(u16 *)pos0 = ((TuEnt *)e)->cell;
    c = fld_cell(h, pos0);
    m = (u8)((e - TU_ENTS(c)) / 16);
    s0.k = k;
    s0.m = m;
    q[tail++] = s0;
    blk[k][m].on = 1;
    out[k][m] = 0;
    for (; head != tail; head++) {
        TuEnt *ne;
        TuBlk *cb;
        u8 nd;
        u32 j;
        FldCell *n;
        TuFn *t;

        d = out[k][m];
        k = q[head].k;
        m = q[head].m;
        t = &D_0037C460[k];
        *(u16 *)pos = c->f0->f4;
        if (t->fn(h, pos, pos, t->arg) == 0) {
            n = NULL;
        } else {
            n = fld_cell(h, pos);
        }
        cb = &blk[k][m];
        nd = d + 1;
        ne = (TuEnt *)n->f4 + m;
        for (j = 0; j < 4; j++) {
            TuFlag *f = &ne->fl[j];

            if (f->on) {
                int dir = D_0037C410[f->kind];

                if (dir < 0 || dir >= 8 || (D_003775E0[0] & n->f18[dir])) {
                    int nk = D_0037C150[k][f->kind];

                    if (nk >= 0 && nk < 11) {
                        u32 nm = f->b4;

                        if (nd < out[nk][nm]) {
                            TuBlk *b;
                            u8 jj;

                            out[nk][nm] = nd;
                            b = &blk[nk][nm];
                            b->on = 1;
                            if (head == 0) {
                                jj = j;
                            } else {
                                jj = cb->j;
                            }
                            b->j = jj;
                            s1.k = nk;
                            s1.m = nm;
                            q[tail++] = s1;
                        }
                    }
                }
            }
        }
    }
}
//== b111
void func_00238A50(StageHdr *h, u8 *ent, TuBlk (*blk)[8], u8 (*out)[8])
{
    u8 pos0[2];
    TuSel s0;
    u8 pos[2];
    TuSel s1;
    TuSel q[0x58];
    int tail;
    int head;
    u8 *e = ent;
    int k;
    FldCell *c;
    int m;
    u8 d;

    head = 0;
    k = tail = 0;
    func_00118BC0(blk, 0x80);
    func_00118950(out, 0x80, 0xFF);
    *(u16 *)pos0 = ((TuEnt *)e)->cell;
    c = fld_cell(h, pos0);
    m = (u8)((e - TU_ENTS(c)) / 16);
    s0.k = k;
    s0.m = m;
    q[tail++] = s0;
    blk[k][m].on = 1;
    out[k][m] = 0;
    for (; head != tail; head++) {
        TuEnt *ne;
        u8 nd;
        u32 j;
        FldCell *n;
        TuFn *t;

        d = out[k][m];
        k = q[head].k;
        m = q[head].m;
        t = &D_0037C460[k];
        *(u16 *)pos = c->f0->f4;
        if (t->fn(h, pos, pos, t->arg) == 0) {
            n = NULL;
        } else {
            n = fld_cell(h, pos);
        }
        nd = d + 1;
        ne = (TuEnt *)n->f4 + m;
        for (j = 0; j < 4; j++) {
            TuFlag *f = &ne->fl[j];

            if (f->on) {
                int dir = D_0037C410[f->kind];

                if (dir < 0 || dir >= 8 || (D_003775E0[0] & n->f18[dir])) {
                    int nk = D_0037C150[k][f->kind];

                    if (nk >= 0 && nk < 11) {
                        u32 nm = f->b4;

                        if (nd < out[nk][nm]) {
                            TuBlk *b;
                            u8 jj;

                            out[nk][nm] = nd;
                            b = &blk[nk][nm];
                            b->on = 1;
                            if (head == 0) {
                                jj = j;
                            } else {
                                jj = blk[k][m].j;
                            }
                            b->j = jj;
                            s1.k = nk;
                            s1.m = nm;
                            q[tail++] = s1;
                        }
                    }
                }
            }
        }
    }
}
