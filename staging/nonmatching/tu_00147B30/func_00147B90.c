/* func_00147B90 (0x147B90) -- PARKED, batch 136: best 45.1% (58 bad, 102 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00147B30.c --variants staging/nonmatching/tu_00147B30/func_00147B90.c --short
   Diff class: registers only (every instruction is in place; the colouring is rotated).
   Reads a key-frame header h (count at +4, records from +0xC) into one local T147Bone (frame
   0x70) for bone 0 only, then a->f10 = its v00 with w = 1.0f (vu0CopyVector) and a->f0 = h.
   Each record: w = type (bits 8-12), n = keys per step (bits 13-15), count (bits 18-31), bone
   index (bits 0-7); the value at t = 0 is the cubic of func_00147D80 / func_0014DBB0.
   What decided the shape: it is func_0014DBB0's loop as an inline with lo = hi = 0 and t = 0.0f.
   Proof: `sub.s f1, f7, f2` for t - prev with t = 0 in f7 (a literal 0.0f - prev folds to
   neg.s) and the range test folded to `bnez idx`. With the inline (`best`) the instruction
   order is exact; the end copy is vu0CopyVector (lq/sq through a2, a2 = the count temp).
   Residual: the original's registers are i v1, k/idx/e a3, jtbl t0, 1 t1, q t2, cnt t3, n t4,
   w t5, j t6, type t7; ours put q in v1 and shift the rest up one (i a2, k a3->t0 ...).
   Tried (8 runs, ~4400 variants): declaration order of all seven locals (no effect inside the
   inline), extraction order (24), block-scope declarations, header-first parameter order, a
   single T147Bone instead of b[1], the evaluation alone as an inline with the loop written out,
   the loop written out with `f32 t = 0.0f` (same 45.1%). Next: give the inline the bone pointer
   / key pointer as an explicit local copy, or a different loop variable for the records (k
   advanced in the for-increment), or q derived as `(f32 *)k + 1`. */
//@ func_00147B90 0x147b90
//== best
static inline void t147_keys(T147Bone *b, T147KeyHdr *h, u32 lo, u32 hi, f32 t) {
    u32 *k;
    u32 i;
    u32 w;
    f32 *q;
    u32 idx;
    u32 n;
    u32 cnt;
    k = h->keys;
    for (i = 0; i < h->f4; i++) {
        w = *k;
        q = (f32 *)(k + 1);
        n = (w >> 13) & 7;
        idx = w & 0xFF;
        cnt = (w >> 18) & 0x3FFF;
        if (lo <= idx && idx <= hi) {
            u32 type = (w >> 8) & 0x1F;
            f32 v;
            T147Bone *e;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, u2;
                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                u = (t - prev) / (s[0] - prev);
                u2 = u * u;
                v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
            }
            e = &b[idx];
            e->f68 = 1;
            switch (type) {
            case 0: e->v10.x = v; break;
            case 1: e->v10.y = v; break;
            case 2: e->v10.z = v; break;
            case 3: e->v00.x = v; break;
            case 4: e->v00.y = v; break;
            case 5: e->v00.z = v; break;
            }
        }
        k = (u32 *)q + n * cnt;
    }
}
void func_00147B90(T147KeyHdr *h, T147Anm *a) {
    T147Bone b[1];
    a->f0 = h;
    t147_keys(b, h, 0, 0, 0.0f);
    vu0CopyVector(&a->f10, &b[0].v00);
    a->f10.w = 1.0f;
}
