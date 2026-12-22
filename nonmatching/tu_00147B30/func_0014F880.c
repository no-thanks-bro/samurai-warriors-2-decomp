/* Score (batch 177, tools/check_parked.sh): 82.2% (81.2% before batch 311) against src/tu_00147B30.c - func_0014F720 is static there since batch 177 (64.2% while it was global). */
/* func_0014F880 (0x14F880) -- PARKED, batch 137: best 82.2% (38 bad, 213 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00147B30.c --variants nonmatching/tu_00147B30/func_0014F880.c --short
   NOTE: the 81.2% needs `static void func_0014F720` in src (batch 80 rule: F880 keeps t0 across
   the call to its static callee above it; F880 is F720's only caller, and F720 still matches as
   static). With F720 not static, as src has it while F880 is asm, this file scores 64.2%.
   Diff class: registers only, all inside the head (t147_head, here copied as t147_head2 so the
   unit's own copy stays as func_0014F4B0 needs it). Everything from the dot product on matches.
   Draws a model as a plane shadow: the frame head of func_0014F4B0 with alpha col[3], then
   d = func_0014F720(dir, plane (n, n . pt)), a DMA tag with d and the colour, then the CLUT tag.
   What decided the shape: v = *n is vu0CopyVector (lq/sq through a2), and the dot product is
   three products in locals BEFORE that copy and their sum AFTER it: `a = n->x * pt->x; b = ...;
   c = ...; vu0CopyVector(&v, n); v.w = c + (a + b);` - three mul.s, two add.s, no fusion (the
   volatile asm splits the expression; one expression always gave mula / madda / madd).
   Also `Mat d; Vec v;` in this order (d at sp+0x20, v at sp+0x10).
   Residual: the original keeps alpha (the u8 parameter of the head inline) in t0, the register
   of the lbu of col[3] (`andi t0, t0, 0xFF`), with b = v1 and addr = v0; ours gives alpha v1,
   b v0 and addr v1, which moves the addr = 0x14 load and swaps t1 / t4 later in the head.
   Tried (7 runs, ~45 variants): position of b among the head's locals (no effect), parameter
   type u8 / u32 / int and a (u8) cast on the store (u32 / int lose the andi: 81.7%, 212 insns),
   col[3] through a u8 / int local, the outer m declared last or assigned after the head (65%).
   Next: find what makes MWCC narrow col[3] in place (`andi t0, t0, 0xFF`, F4B0 has `andi v0,
   a1` for its parameter): the head written out in F880 with a u8 local for alpha, or the
   colour passed as a u8 array / struct of four u8.
   Batch 311 Part C (order sweep): `addr = 0x14;` moved up in the head, 82.2%; three more seeds from there: nothing. */
//@ func_0014F880 0x14f880
//== best
static inline void t147_head2(T147Inst2 *p, u8 alpha) {
    T147Mdl *m;
    T147Pk2 *b;
    u32 *w;
    u32 n;
    u32 cnt;
    u32 addr;
    u32 *q;
    b = &p->blk[SPR(int, 0x150)];
    m = T147_MDL(p);
    b->fC0[3] = alpha;
    addr = 0x14;
    b->tex[0] = m->tex;
    b->fC0[2] = m->f24;
    w = p->f1E0[SPR(int, 0x150)];
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    q = &w[3];
    n = m->f24 * 4;
    cnt = n + 1;
    if (n > 0x100) {
        *q = SCE_VIF1_SET_UNPACK(0x14, 0, 0x0C, 0);
        addr += 0x100;
        cnt++;
        q[0x401] = 0;
        q[0x402] = 0;
        q[0x403] = 0;
        q += 0x404;
    }
    *q = SCE_VIF1_SET_UNPACK(addr, (u8)n, 0x0C, 0);
    PKTDMA(0x3000000D, (u32)b);
    PKT32(0);
    PKT32(0);
    t147_dma(cnt | 0x30000000, (u32)p->f1E0[SPR(int, 0x150)]);
    PKT32(0);
    PKT32(0);
}
void func_0014F880(T147Inst2 *p, Vec *dir, Vec *n, Vec *pt, u8 *col) {
    T147Mdl *m = T147_MDL(p);
    Mat d;
    Vec v;
    f32 a;
    f32 b;
    f32 c;
    t147_head2(p, col[3]);
    
    a = n->x * pt->x;
    b = n->y * pt->y;
    c = n->z * pt->z;
    vu0CopyVector(&v, n);
    v.w = c + (a + b);
    func_0014F720(&d, dir, &v);
    PKTDMA(0x10000005, 0);
    PKT32(0);
    PKT32(0x6C05000B);
    vu0CopyMatrix(PKT_SP, &d);
    PKT_SP += 16;
    PKT32(col[0]);
    PKT32(col[1]);
    PKT32(col[2]);
    PKT32(col[3]);
    if (m->f2E) {
        PKTDMA(0x10000001, 0);
        PKT32(0);
        PKT32(0x6C010013);
        PKT32(0);
        PKT32(0);
        PKT32(0);
        PKT32(col[3]);
    } else {
        PKTDMA(0x10000000, 0);
        PKT32(0);
        PKT32(0x14000000);
    }
    func_001488B0(m);
}
