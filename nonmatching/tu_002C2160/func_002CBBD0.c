/* func_002CBBD0 (0x2CBBD0, 0xC40) -- PARKED, batch 215: best 99.9% (2 bad, 783 insns for 783).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants nonmatching/tu_002C2160/func_002CBBD0.c --short
   Diff class: scheduling only - in the last loop (W.f364 2, the digits at their targets) the
   `subu v0, s0, s3` of d[n - i - 1] lands one slot before the first `lh` of tgt[0] instead of
   after it. Batch 215: the lerp[17] set-up of the frame-9 / frame-14 arms is t2c_put + t2c_to
   (cur and tgt with len / time 0 and both alphas, then the new target; the same pair matches
   func_002C8EA0's flash bar) - 94.9% -> 99.9%. Tried for the last loop (12 forms, all 2 bad or
   worse): 0x84 + d[...], d[n - 1 - i] (98.2%), (d - 1)[n - i], the call with the tgt members
   inline (96.0%), the r[] stores in other orders (99.4%), the digit in an int before / between
   the r[] stores, a u8 pointer to the digit, a `continue`, d[(u8)(n - i) - 1] (98.2%).
   Next: a `//%%perm` sweep of the loop's declarations, or the loop as a do-while.
   (batch 207 header follows)
   batch 292 (regwhatif: registers agree; 3 forms, 348 versions, all 2 bad): the loop-top `subu` of
   n - i stays above the first `lh` whatever the source order - the index or the digit in the reused
   v at every place among the r[] stores, a volatile / two-definition read of tgt[0], a block-scoped
   lerp / tgt / byte pointer, the loop as do-while. Not statement order: a scheduler priority
   question. */
/* (batch 207) best 94.9% (60 bad, 783 insns for 783).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants nonmatching/tu_002C2160/func_002CBBD0.c --short
   Diff class: scheduling only - the 12 stores of the lerp[17] set-up in the frame-9 and
   frame-14 arms come out in another order; everything else is exact (one `subu` of the last
   loop one slot off).
   The number page of func_002C5FC0 (its only caller, asm): the value v split into digits d[]
   (lowest first; `u8 d[3]` at sp+0x8C written `d[n - 1]`, n a u8 from 1 - the 1-based d[4] at
   0x8B gave 67.8%), W.f364 1 = the roll-in counted by W.f383 (u8 member, reloaded after its
   ++), 2 = the label and the digits at their targets.
   What decided the shape (10 runs):
   - the digit loops walk `T2C2Dig` - lerp[23..25] / [26..28] as their own member arrays d23 /
     d26 of a cast view: IV = &W (lui/addiu before the loop), 0x1FC / 0x238 in each use's
     displacement. `&W.lerp[23 + i]` (direct or cast) gives an offset IV and 22 extra
     instructions (84.7% -> 94.9%; guide §6 "Loop IV = the block base").
   Residual: the original's order in the frame-9 arm is cur3, cur1, tgt0, cur0, tgt1, cur2, tgt2,
   tgt3, time, len, a0, a1 (loads r3, r1, r0 first, r2 later). Tried for the lerp[17] stores:
   t2c_at + t2c_to (best), t2c_to + t2c_at, the original's order written out, chained
   `cur = tgt = r` assignments, SceneTitle's st_lerp_from order, the 24 orders of the four
   groups (cur / time, a0 / tgt / a1, len), the 120 orders of the four cur stores and the
   time / a0 pair (best 95.1%: cur1, cur0, cur2, cur3 first), a cast view of lerp[17] (94.0 /
   94.6%), a pointer local (90.9%); the 12-pragma core sweep changes nothing.
   Next: r as a struct of four s16 instead of an array (untried), or the store order of the
   original read as a scheduler question (study 216's class: single stores one slot off). */
//@ func_002CBBD0 0x2CBBD0
//== best
#define T2C2_LS(A1, N) do { t2c_put(&W.lerp[17], r[0], r[1], r[2], r[3], al); t2c_to(&W.lerp[17], r[0], r[1] - 2, r[2], 0x1C, A1, N); } while (0)
typedef struct {
    u8 pad0[0x1FC];
    T2C2Lerp d23[3];    /* 0x1FC = lerp[23] */
    T2C2Lerp d26[3];    /* 0x238 = lerp[26] */
} T2C2Dig;
#define T2C2_LP(b, i) (&((T2C2Dig *)&D_005C4D50)->d##b[i])

/* the number page of func_002C5FC0 (W.f364 1 = roll in, 2 = still): the value v as digits
   d[1..n] (lowest first), W.f383 counts the frames of the roll-in - the banner lerp[20]
   (image 0x65; at frames 9 and 14 lerp[17] is set up from it), then the label 0x83 at lerp[21]
   / [22] (x moved by the digit count) and the digits 0x84 + d at lerp[23 + i] / [26 + i];
   at frame 0x1A W.f364 = 2 and sound 7. W.f364 2: the label and the digits at their targets. */
void func_002CBBD0(CpBuf *b, int v, int k)
{
    s16 r[4];
    u8 d[3];
    u8 al;
    u8 n;
    int i;
    u64 *g;
    n = 1;
    while (v / 10 > 0) {
        d[n++ - 1] = v % 10;
        v /= 10;
    }
    d[n - 1] = v % 10;
    if (W.f364 == 0) {
        return;
    }
    if (W.f364 == 1) {
        W.f383++;
        if (W.f383 < 9) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 9) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            T2C2_LS(al, 5);
        } else if (W.f383 < 0xE) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 0xE) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            T2C2_LS(0, 7);
        } else if (W.f383 < 0x10) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 < 0x15) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 < 0x1A) {
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 == 0x1A) {
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            W.f364 = 2;
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else {
        r[0] = W.lerp[21].tgt[0];
        r[1] = W.lerp[21].tgt[1];
        r[2] = W.lerp[21].tgt[2];
        r[3] = W.lerp[21].tgt[3];
        func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], W.lerp[21].a1, k, 0);
        for (i = 0; i < n; i++) {
            r[0] = T2C2_LP(23, i)->tgt[0];
            r[1] = T2C2_LP(23, i)->tgt[1];
            r[2] = T2C2_LP(23, i)->tgt[2];
            r[3] = T2C2_LP(23, i)->tgt[3];
            func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], T2C2_LP(23, i)->a1, k, 0);
        }
    }
    g = func_001051D0();
    g[2] = 0x44 | ((u64)0x80 << 32);
    g[3] = 0x43;
    func_00105310(g, k);
}
