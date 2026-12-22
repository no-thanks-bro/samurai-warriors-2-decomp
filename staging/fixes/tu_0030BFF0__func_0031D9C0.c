/* What it is: the sprite words of icon i of the icon table (texel rectangle, screen corners at x, y, depth z, alpha a).
 * MATCH (study 326 Part E; was 84.7%). The icon's fields are read into locals in two pairs, v / u in front of the
 * RGBAQ word and h / w in front of the second UV word (as func_0031D430 does with its texel corner).
 * Edits outside the function: none (D_00398940 stays asm data, extern).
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
//== fix
void func_0031D9C0(u64 *p, int i, int x, int y, int z, int a)
{
    int u;
    int v;
    int w;
    int h;
    p[3] = func_00107040(D_004E3078[0], 0x3F6D);
    v = D_00398940[i].v;
    u = D_00398940[i].u;
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a & 0xFF, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    h = D_00398940[i].h;
    w = D_00398940[i].w;
    p[7] = SCE_GS_SET_UV((w + u) << 4 | 8, (h + v) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T315_PX(w + x), T315_PY(T315_SY(h) + T315_SY(y)), 0xFFFE - z);
}
