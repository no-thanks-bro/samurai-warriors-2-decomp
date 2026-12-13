/* Fix file, batch 202 (harness only). func_003183B0 (0x3183B0, 0x7A0) -- MATCH.
   The rank-page title bar under func_00318B50 / func_00318C70 (both call it with the same six
   arguments): two sprites of texture 0x3F61 (the left plate 0x60 wide, the right one to
   x + 0x120, rows y .. y + 0x1C), then a full-screen quad in the colour of the page's kind
   (alpha 0 at the top-left / bottom-left corners, 0x33 at the others) whose left edge depends
   on the kind. tu_002F9D10.c's func_002FDD20 has the same code inline (its T2F9Rgb table is
   this D_003986B0).
   The one form that mattered: the second sprite through a pointer local `q = p[1];` (as
   tu_002F9D10.c writes it) - with `p[1][n]` MWCC reloads p[1] from the stack for each word and
   the GS words come out in another order (81.1%).
   Checked (batch 202) against the unit and include/ as on 2026-12-13 (the function still its
   INCLUDE_ASM line in the unit):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00315390.c --variants staging/fixes/tu_00315390__func_003183B0.c
     -> fix  MATCH  0 bad  comp 486  100.0%
   Applied the clean way to a scratch copy of the unit (t315_rank moved above func_003183B0,
   no copy; T315Rgb and D_003986B0 with the unit's types and data) together with nothing
   else: `mwcc_try.py <copy> --data` -> 29/29 match (the unit has no data columns).
   Apply: in src/tu_00315390.c put the typedef T315Rgb with the types and
   `extern T315Rgb D_003986B0[];` with the data externs, move t315_rank (with its comment) from
   below the INCLUDE_ASM line to above it, replace the INCLUDE_ASM line with the function below
   (t315_rankb -> t315_rank), delete this file, check with --data. D_003986B0 is declared
   non-const as in tu_002F9D10.c. */
//@ func_003183B0 0x3183b0
/* a colour record of the table D_003986B0 (.rodata, three kinds; tu_002F9D10.c's T2F9Rgb) */
typedef struct {
    u8 r, g, b, a;
} T315Rgb;
extern T315Rgb D_003986B0[];
/* = the unit's t315_rank (defined below this function's place there; a copy under another
   name for the harness - see Apply) */
static inline u8 t315_rankb(int t)
{
    u8 k;
    switch (t) {
    case 0:
        k = 1;
        break;
    case 1:
        k = 0;
        break;
    case 2:
        k = 2;
        break;
    }
    return k;
}
//== fix
/* the rank page t's title bar: two plates of texture 0x3F61 and a colour band of the page's
   kind (t315_rank) from the plates' right part to the right */
void func_003183B0(int x, int y, int z, int a, int k, int t)
{
    u64 *p[2];
    u64 *q;
    int i;
    u8 c;
    c = t315_rankb(t);
    for (i = 0; i < 2; i++) {
        p[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F61), 0);
        p[i][3] = func_00107040(D_004E3078[0], 0x3F61);
    }
    p[0][4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[0][5] = SCE_GS_SET_UV(0x8, 0x1D48);
    p[0][7] = SCE_GS_SET_UV(0x5F8, 0x1D78);
    p[0][6] = SCE_GS_SET_XYZ(T315_PX(x), T315_PY(T315_SY(y)), 0xFFFE - z);
    p[0][8] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y + 0x1C)), 0xFFFE - z);
    q = p[1];
    q[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    q[5] = SCE_GS_SET_UV(0x608, 0x1D48);
    q[7] = SCE_GS_SET_UV(0x678, 0x1D78);
    q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y)), 0xFFFE - z);
    q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x120), T315_PY(T315_SY(y + 0x1C)), 0xFFFE - z);
    for (i = 0; i < 2; i++) {
        func_00105A20(p[i], k);
    }
    q = func_00105730();
    func_001056F0(q);
    q[3] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0, 0x3F800000);
    q[5] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0x33, 0x3F800000);
    q[7] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0, 0x3F800000);
    q[9] = SCE_GS_SET_RGBAQ(D_003986B0[c].r, D_003986B0[c].g, D_003986B0[c].b, 0x33, 0x3F800000);
    switch (c) {
    case 0:
        q[4] = SCE_GS_SET_XYZ(T315_PX(x + 0x66), T315_PY(T315_SY(y)), 0xFFFE);
        q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x126), T315_PY(T315_SY(y)), 0xFFFE);
        q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x66), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        q[10] = SCE_GS_SET_XYZ(T315_PX(x + 0x126), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_001057D0(q, k);
        break;
    case 1:
        q[4] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y)), 0xFFFE);
        q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x128), T315_PY(T315_SY(y)), 0xFFFE);
        q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x60), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        q[10] = SCE_GS_SET_XYZ(T315_PX(x + 0x128), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_001057D0(q, k);
        break;
    case 2:
        q[4] = SCE_GS_SET_XYZ(T315_PX(x + 0x76), T315_PY(T315_SY(y)), 0xFFFE);
        q[6] = SCE_GS_SET_XYZ(T315_PX(x + 0x146), T315_PY(T315_SY(y)), 0xFFFE);
        q[8] = SCE_GS_SET_XYZ(T315_PX(x + 0x76), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        q[10] = SCE_GS_SET_XYZ(T315_PX(x + 0x146), T315_PY(T315_SY(y + 0x1C)), 0xFFFE);
        func_001057D0(q, k);
        break;
    }
}
