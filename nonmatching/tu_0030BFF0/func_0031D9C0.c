/* func_0031D9C0 - NON-MATCHING (batch 246): best 84.7% (39 bad) against
 * src/tu_0030BFF0.c as it is now (the row tu_0031D9C0 joined tu_0030BFF0.c as its tail in batch
 * 245; written against the staging file tu_0031D9C0.c, the same score); diff class: instruction order / registers of the
 * first three packet words. The original computes the RGBAQ word (in a3, from t1 / t0),
 * stores p[4] first and p[5] (UV, in t0) after it, but loads the icon's v (+4) before the
 * p[4] store and u (+0) after it, and the w / h loads come after the p[5] store. Written
 * in the natural order p[4], p[5], p[7] (69.9%) MWCC loads all four fields before storing
 * p[4]; with p[5] above p[4] (this version) the loads and the y / XYZ part are exact, but
 * the two stores and the RGBAQ / UV registers come out swapped.
 * Exact: `a & 0xFF` for the alpha (the original sign-extends it: dsll32 / dsra32 after the
 * andi; `(u8)a` or a u8 parameter drop that), the y scaling as tu_0030BFF0.c's
 * T315_SY / T315_PY with SY(h) added to SY(y), `w + x`.
 * Tried (11 runs + the full pragma sweep, none better): all six orders of p[4] / p[5] /
 * p[7]; the UV word with its halves in the other order; a non-const extern table (worse);
 * the table defined in the file (static, global, function-local static const: the same
 * 69.9% in the natural order); u / v / w / h in locals in either order (37-50%); the
 * packet through tu_0030BFF0.c's tbf_sl inline (the values as arguments, 70.6%).
 * Untried: the RGBAQ word passed in from func_0031DC50 (a different parameter list - its
 * callers pass alpha in t1, so not likely); the record through a cast view
 * (`((int *)D_00398940)[i * 4 + k]`).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0030BFF0.c --variants nonmatching/tu_0030BFF0/func_0031D9C0.c --diff
 * Batch 290 Part B (the GS-word form, 1 run of 12): no gain - the UV word's v term as an s64 / u64
 * shifted local (`vv = (u64)((D_00398940[i].v << 4) | 8) << 16`) before the RGBAQ store, then `p[5]
 * = (u64)u-term | vv` (or u in an int local), six statement orders: 66.3-74.8%.
 */
/* an icon of the image: texel rectangle (u, v) - (u + w, v + h) */
typedef struct {
    int u;              /* 0x0 */
    int v;              /* 0x4 */
    int w;              /* 0x8 */
    int h;              /* 0xC */
} T31DIcon; /* 0x10 */
extern const T31DIcon D_00398940[];  /* .rodata 0x398940-0x398B80, 36 icons */
//@ func_0031D9C0 0x31D9C0
//== best
void func_0031D9C0(u64 *p, int i, int x, int y, int z, int a) {
    int sy;
    int h;
    p[3] = func_00107040(D_004E3078[0], 0x3F6D);
    p[5] = SCE_GS_SET_UV((D_00398940[i].u << 4) | 8, (D_00398940[i].v << 4) | 8);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a & 0xFF, 0x3F800000);
    p[7] = SCE_GS_SET_UV(((D_00398940[i].w + D_00398940[i].u) << 4) | 8,
                         ((D_00398940[i].h + D_00398940[i].v) << 4) | 8);
    sy = T315_SY(y);
    h = T315_SY(D_00398940[i].h);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(sy), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(D_00398940[i].w + x), T315_PY(h + sy), 0xFFFE - z);
}
