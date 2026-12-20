/* func_002691D0 (tu_002691D0, 0x4D0): best 94.8% (21 bad of 307). PARKED by batch 267 after 10
   runs (+ one pragma_variants run, --set all: no gain). A --variants file against
   src/tu_002691D0.c (with T26APart's head as T26AQuad f000[8] / f280[4], batch 267).
   Class: the prologue only - everything from the clamp of D_004E2FB0 - D_004E2FAC on is exact.
   The residue: the temps of k * 0x2C (the record pointer r): the original computes 4k / 10k /
   11k in v0, 5k in v1 and h + 44k in a1, and schedules that chain first (before the lui of
   D_00583100 and its spill sw to 0xE0); ours keeps the chain in v1, puts h + 44k in v0 and
   loads the D_004E2F70 flag early. tools/regwhatif.py: "no renumbering: the interference graph
   differs" (the lui of D_004E2F70 one value in ours, two in the original).
   THE SAME residue as the parked func_0026A520 (99.0%) and func_00270910: all three set
   off = 0 / 0xC0 by a nested test of D_004E2F70 & 2 and k right after the record pointer; the
   matched one-player twins have no such test. A study of the family, not more spellings.
   What made it (63.9% -> 94.8%): the GS y words of the two-player branch as s64 locals set
   right before use with the y written in place, ya = (s64)T26A_Y8(T26A_SY(ofs + 0x10)) << 16
   (a sy variable set before the loops puts the hoisted invariants in the wrong order and drops
   the two padding nops), the x word in an int local a (the or then takes x as rs); the head
   sprites as two arrays (f280[j] folds 0xA310 + 0x280 into one constant); q declared between
   i and j (j in s4, q in s5); loop 2's last two sprites at 0x180 + (j + 1) * 0xE.
   Tried for the prologue without a gain: the six orders of ofs = 0 / split = 0 / r = ...; r
   initialised at its declaration, after the test, as &D_00583100.r[k]; split or ofs set in
   an else arm; the flag read into a local first; h non-const, h assigned before the outer
   loop or in its for initialiser; no h at all (87.9-94.8%). */
void func_001A7AA0(int n, u64 *p);     /* tu_001A7980.c: the UV corners of a small digit */
//@ func_002691D0 0x2691d0
//== best
void func_002691D0(int k) {
    T26AHud *const h = &D_00583100;
    T26ARec *r;
    int split;
    int ofs;
    int v;
    int i;
    T26AQuad *q;
    int j;
    s64 ya;
    s64 yb;
    int a;
    int n;

    ofs = 0;
    split = 0;
    r = &h->r[k];
    if (D_004E2F70[0] & 2) {
        split = 1;
        if (k == 0) {
            ofs = 0;
        } else {
            ofs = 0xC0;
        }
    }
    v = D_004E2FB0[0] - D_004E2FAC[0];
    if (v < 0) {
        v = 0;
    }
    r->f00 = v;
    r->f2B = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            q = &h->buf[i]->part[k].f000[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F42), 0);
            q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            if (split) {
                ya = (s64)T26A_Y8(T26A_SY(ofs + 0x10)) << 16;
                a = T26A_X(0x10 + j * 0xE);
                q->xyz0 = (u64)a | ya | ((u64)0xFFFE << 32);
                yb = (s64)T26A_Y8(T26A_SY(ofs + 0x10) + 0x12) << 16;
                a = T26A_X(0x20 + j * 0xE);
                q->xyz1 = (u64)a | yb | ((u64)0xFFFE << 32);
            } else {
                q->xyz0 = T26A_XYZ(T26A_X(0x180 + j * 0xE), T26A_Y8(0x146));
                q->xyz1 = T26A_XYZ(T26A_X(0x190 + j * 0xE), T26A_Y8(0x158));
            }
            if (j == 2) {
                q->uv0 = SCE_GS_SET_UV(0x1B88, 0xC08);
                q->uv1 = SCE_GS_SET_UV(0x1C88, 0xD08);
            } else if (j == 5) {
                q->uv0 = SCE_GS_SET_UV(0x1B88, 0xD08);
                q->uv1 = SCE_GS_SET_UV(0x1C88, 0xE08);
            } else {
                func_001A7AA0(0, q->hdr);
            }
        }
        for (j = 0; j < 4; j++) {
            q = &h->buf[i]->part[k].f280[j];
            func_00105910(q->hdr, func_00107040(D_004E3070[0], 0x3F42), 0);
            q->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
            if (j < 2) {
                if (split) {
                    ya = (s64)T26A_Y8(T26A_SY(ofs + 0x10)) << 16;
                    a = T26A_X(0x10 + j * 0xE);
                    q->xyz0 = (u64)a | ya | ((u64)0xFFFE << 32);
                    yb = (s64)T26A_Y8(T26A_SY(ofs + 0x10) + 0x12) << 16;
                    a = T26A_X(0x20 + j * 0xE);
                    q->xyz1 = (u64)a | yb | ((u64)0xFFFE << 32);
                } else {
                    q->xyz0 = T26A_XYZ(T26A_X(0x180 + j * 0xE), T26A_Y8(0x146));
                    q->xyz1 = T26A_XYZ(T26A_X(0x190 + j * 0xE), T26A_Y8(0x158));
                }
            } else {
                q->xyz0 = T26A_XYZ(T26A_X(0x180 + (j + 1) * 0xE), T26A_Y8(0x146));
                q->xyz1 = T26A_XYZ(T26A_X(0x190 + (j + 1) * 0xE), T26A_Y8(0x158));
            }
            func_001A7AA0(0, q->hdr);
        }
    }
}
