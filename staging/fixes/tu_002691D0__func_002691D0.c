/* func_002691D0 (tu_002691D0, 0x4D0) - MATCH, batch 294 Part A (study): the record pointer taken from
 * the symbol itself BEFORE the base pointer - T26ARec *r = &D_00583100.r[k]; then
 * T26AHud *const h = &D_00583100; - the form that matched func_00270910 / func_0026A520 - and the two
 * presets in the order split = 0; ofs = 0; (ofs first: 99.3%, 2 bad). The rest is batch 267's version
 * (the s64 GS y words set right before use, the x word in an int local, the head sprites as
 * T26AQuad f000[8] / f280[4], q declared between i and j). h first and r = &D_00583100.r[k] after it:
 * 93.8%; r = ...; h = ...; as statements (h plain) before the presets match too.
 * Batch 267's best was 94.8% (21 bad).
 * func_001A7AA0's prototype is not in src/tu_002691D0.c: it goes with the function (or into the
 * header of tu_001A7980 when that unit is C).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002691D0.c --variants staging/fixes/tu_002691D0__func_002691D0.c -f func_002691D0
 * then delete nonmatching/tu_002691D0/func_002691D0.c */
void func_001A7AA0(int n, u64 *p);     /* tu_001A7980.c: the UV corners of a small digit */
//@ func_002691D0 0x2691d0
//== fix
void func_002691D0(int k) {
    T26ARec *r = &D_00583100.r[k];
    T26AHud *const h = &D_00583100;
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

    split = 0;
    ofs = 0;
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
