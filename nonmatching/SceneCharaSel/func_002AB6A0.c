/* func_002AB6A0 (0x2AB6A0, 0x660) -- PARKED, batch 70: best 95.8% (28 bad, comp 405 vs orig 405).
   The character panel of game mode 3 (func_002ABD00 calls it with interpolator 16's rect and
   alpha): a frame, two image-0x5D headers with their labels (func_0031DC50 8 / 0..3), the
   character's name (D_00398260[] by the 3-byte record at D_0038C9F0 + 0x77E + 3 * id), its
   "%s" / "%s(%s)" title from the 14-byte records at D_0038C9F0 + 0xB / + 0x46B (names in
   D_00382A60[]), and five bars (func_001ADFA0) from the game state's per-character record
   (D_004DEAB0 + 0xEC * id: f24 / 99999, f04 / 320, f08 / 320, f0C / 200, f10 / 200).
   Re-run (batch 73: promoted; against the INCLUDE_ASM line of src/SceneCharaSel.c, 95.8%):
     tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants nonmatching/SceneCharaSel/func_002AB6A0.c --short
   Exact: everything except the `"%s(%s)"` call of ids 0x14 / 0x15. Found on the way: `u8 a`
   (and `u8 alpha` for func_0031DC50: the original passes a unmasked to it and to
   func_002A7F90's u8, masks it for func_002A75A0's int; int / int 89%, u8 / int 92%); the
   14-byte records as a struct view `((CsSqTbl *)D_0038C9F0)->a[k].fB` / `->b[k].fB` (keeps
   0xB / 0x46B in the load; a byte index `D[k * 14 + 0xB]` or a plain / const `u8 *` base folds
   them into %lo); `CsRect q = *(CsRect *)r` struct copies (the original re-reads q[0] / q[1]
   from the stack after the copy).
   Residual: in that call the original computes the THIRD argument first (`lbu a3, 0x77F(s0)`
   first; D_0038C9F0's base in a2, D_00382A60's in v1, i.e. the base registers coalesce with
   the second argument's chain); ours computes the second first (bases in a3 / a2). Tried (12
   runs): locals for the two names / indices / table pointers in both orders (forward-
   substituted, no change), inline lookups (plain, with a constant ternary, if/return), ternary
   macros (`c ? x : y` with constant c - the guide's right-to-left rule did not apply), a
   non-variadic or unprototyped sprintf alias, a common name computed before the branch
   (hoisted). Ideas left: other spellings of the record view (two separate extern tables at
   0x38C9FB / 0x38CE5B), the bars' and name code moved into inlines (changes the IR order
   around the call), the function's statements around the call permuted with gen_variants. */
typedef struct {
    u8 pad0[4];
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u8 pad14[0x24 - 0x14];
    int f24;
    u8 pad28[0xEC - 0x28];
} CsChara;
extern u8 D_0038C9F0[];
typedef struct { u8 pad0[0xB]; u8 fB; u8 padC[2]; } CsSq;
typedef struct { CsSq a[0x50]; CsSq b[1]; } CsSqTbl;
extern char *D_00382A60[];
extern char *D_00398260[];
extern char D_0038D8E0[];
extern char D_0038D8E8[];
extern u8 D_0047C0CC[];
void func_002A7F90(int x, int y, int z, int w, int h, u8 alpha, int a);
void func_001ADFA0(int x, int y, int z, int c0, int c1, int a, int k, f32 v, f32 f1, f32 f2);
void func_0030B380(void *s, int x, int y, int a, int b, f32 sc);
static inline char *cs_nma(int k)
{
    return D_00382A60[((CsSqTbl *)D_0038C9F0)->a[k].fB];
}
static inline char *cs_nmb(int k)
{
    return D_00382A60[((CsSqTbl *)D_0038C9F0)->b[k].fB];
}
/* batch 73: types.h (batch 71) declares func_0031DC50 with `int alpha`; this attempt needs u8
   (int gives 93.3%), so it calls the u8 prototype under another name - harness only (the
   jal target is masked); a build would need the prototype settled or a symbol alias */
void func_0031DC50_u8(int i, int x, int y, int z, int k, u8 alpha);
#define func_0031DC50 func_0031DC50_u8
//@ func_002AB6A0 0x2ab6a0
//== best
void func_002AB6A0(s16 *r, u8 a)
{
    CsRect q;
    s16 uv[4];
    u8 buf[0x80];
    int id = W.list[W.cur];
    int save;
    int save2;
    int x;
    CsChara *ch;
    int lv;
    u8 *t;

    func_002A7F90(r[0], r[1], 0, r[2], r[3], a, 3);
    save = D_0047C0A4[0];
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    q = *(CsRect *)r;
    q.v[2] = 0x30;
    q.v[3] = 0x10;
    q.v[0] += 0x10;
    q.v[1] += 8;
    uv[0] = 0;
    uv[1] = 0;
    uv[2] = 0x30;
    uv[3] = 0x10;
    func_002A75A0(0x5D, q.v, uv, a, 0, 3);
    x = r[0] + 0x10;
    func_0031DC50(8, x, r[1] + 0x1A, 0, 3, a);
    q = *(CsRect *)r;
    q.v[2] = 0x30;
    q.v[3] = 0x10;
    q.v[0] += 0x10;
    q.v[1] += 0x36;
    uv[0] = 0;
    uv[1] = 0x10;
    uv[2] = 0x30;
    uv[3] = 0x10;
    func_002A75A0(0x5D, q.v, uv, a, 0, 3);
    func_0031DC50(0, x, r[1] + 0x4C, 0, 3, a);
    func_0031DC50(1, x, r[1] + 0x5E, 0, 3, a);
    func_0031DC50(2, x, r[1] + 0x70, 0, 3, a);
    func_0031DC50(3, x, r[1] + 0x82, 0, 3, a);
    save2 = D_0047C0CC[0];
    D_0047C0CC[0] = 0x12;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    ch = &((CsChara *)&D_004DEAB0)[id];
    lv = ch->f24;
    t = D_0038C9F0 + id * 3;
    func_00120C98(buf, D_00398260[t[0x780]]);
    func_0030B380(buf, r[0] + 0x44, r[1] + 9, 3, 0, 16.0f);
    if (id == 0x14 || id == 0x15) {
        func_00120820(buf, D_0038D8E8, cs_nma(t[0x77E]), cs_nmb(t[0x77F]));
    } else {
        func_00120820(buf, D_0038D8E0, cs_nma(t[0x77E]));
    }
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146F10(buf, r[0] + 0x44, r[1] + 0x36, 0x70, 0x10, 3, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = save;
    D_0047C0A8[0] = save;
    D_0047C0AC[0] = save;
    D_0047C0B0[0] = save;
    D_0047C0CC[0] = save2;
    func_001ADFA0(r[0] + 0x44, r[1] + 0x2C, 0, 4, 4, 0x5C, 3, (f32)lv / 99999.0f, 0.0f, 1.0f);
    {
        f32 v = (f32)ch->f04 / 320.0f;

        func_001ADFA0(r[0] + 0x44, r[1] + 0x50, 0, 5, 5, 0x5C, 3, v, v, 1.0f);
    }
    func_001ADFA0(r[0] + 0x44, r[1] + 0x62, 0, 6, 6, 0x5C, 3, (f32)ch->f08 / 320.0f, 0.0f, 1.0f);
    func_001ADFA0(r[0] + 0x44, r[1] + 0x74, 0, 7, 7, 0x5C, 3, (f32)ch->f0C / 200.0f, 0.0f, 1.0f);
    func_001ADFA0(r[0] + 0x44, r[1] + 0x86, 0, 8, 8, 0x5C, 3, (f32)ch->f10 / 200.0f, 0.0f, 1.0f);
}
