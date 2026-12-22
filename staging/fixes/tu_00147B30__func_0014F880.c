/* Draws a model as a flat shadow: its frame block with the colour's alpha, the projection onto the plane (n, pt) along dir, the colour, the palette tag.
 * func_0014F880 (0x14F880, 0x360, tu_00147B30) - MATCH, batch 330 Part J (82.2% before).
 * What matched: both DMA ref tags of the head inline through one helper t147_ref(count, address) that ORs in the tag id itself, and
 * `addr = 0x14;` right after the alpha store. func_0014F4B0 matches with the same inline, so t147_head is changed, not copied.
 * One edit outside the function, before this file goes in (t147_head's two tags and its addr line; the new inline above it;
 * run it as it stands, without it this file scores 81.2%):
sed -i -e '/^static inline void t147_head(/,/^}/{/^    addr = 0x14;$/d;s/^    b->fC0\[3\] = alpha;$/&\n    addr = 0x14;/;s/PKTDMA(0x3000000D, /t147_ref(0xD, /;s/t147_dma(cnt | 0x30000000, /t147_ref(cnt, /}' -e "s|^/\* TEX0's CBP field moved|/\* a DMA ref tag to n quadwords at b *\/\nstatic inline void t147_ref(u32 n, u32 b) {\n    u32 *p = PKT_SP;\n    p[0] = n \| 0x30000000;\n    p[1] = b;\n    PKT_SP = p + 2;\n}\n\n&|" src/tu_00147B30.c
 * Stays global (its callers are in tu_001E2F60). No data range. */
//@ func_0014F880 0x14f880
//== fix
void func_0014F880(T147Inst2 *p, Vec *dir, Vec *n, Vec *pt, u8 *col) {
    T147Mdl *m = T147_MDL(p);
    Mat d;
    Vec v;
    f32 a;
    f32 b;
    f32 c;
    t147_head(p, col[3]);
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
