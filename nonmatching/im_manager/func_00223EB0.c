/* func_00223EB0 - NON-MATCHING (im_manager.c, parked in batch 16, moved here in batch 18).
 * A --variants file for the real unit (the version replaces the INCLUDE_ASM line, so the
 * unit's types and its static func_002236C0 / func_00223AB0 are used):
 *   tools/dk.sh python3 tools/mwcc_try.py src/im_manager.c --variants nonmatching/im_manager/func_00223EB0.c --short
 *
 * PARKED func_00223EB0 (0x223EB0, 0x2F0): 90.4 % (20 bad, all in the +-1200 clamp).
 * Residual (pattern: max.s/min.s pair sharing one output register): FPU colouring of an EE
 * max.s/min.s clamp - the original loads both constants first (lui a0 / lui v1) and writes
 * both instructions into one register (max.s f8,f3,f1; min.s f8,f8,f0; x in f3); every C
 * form here gives max.s f2,f7,f1; min.s f8,f2,f0 (x in f7). An asm that names %0 twice is
 * refused by MWCC ("illegal operand", =f / +f, volatile / noreorder). Tried: two asms (=f,
 * +f, volatile, macro), nested min(max()), separate pre-clamp locals, declaration orders.
 * Everything else (incl. f12 / f13 / v1 kept across func_002236C0) matched with
 * func_002236C0 static (it is static in src/im_manager.c since batch 18).
 */
//@ func_00223EB0 0x223eb0

/* clamp x to [lo, hi] with EE max.s + min.s (cf. fminf_ee in src/SecretsScene.c) */
static inline f32 fclamp_ee(f32 x, f32 lo, f32 hi) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(x), "f"(lo));
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(r), "f"(hi));
    return r;
}

//== best_90_4
/* screen rectangle of a record: scaled texture size (f20 / f30, max 2000), centred on
   (f00, f04) (+ record fB0's position with fA0 & 0x100; centred on the screen with fA0 & 8 /
   0x10), clamped to +-1200, its four corners f70..f8C rotated by f50; alpha fB4 */
void func_00223EB0(Im *m, Rec *r) {
    TexInfo *t = func_001072C0(r->fB8);
    f32 sx = (0.0f > r->f20) ? 0.0f : r->f20;
    f32 w = (int)t->w * sx;
    f32 sy = (0.0f > r->f30) ? 0.0f : r->f30;
    f32 h = (int)t->h * sy;
    f32 x;
    f32 y;
    f32 cx;
    f32 cy;
    w = (2000.0f > w) ? w : 2000.0f;
    h = (2000.0f > h) ? h : 2000.0f;
    x = 0.0f + r->f00 - 0.5f * (w - (int)t->w);
    y = 0.0f + r->f04 - 0.5f * (h - (int)t->h);
    if (r->fA0 & 0x100) {
        Rec *o = func_00223AB0(m, r->fB0);
        if (o) {
            x += o->f00;
            y += o->f04;
        }
    }
    if (r->fA0 & 8) {
        x = 0.5f * (512.0f - w);
    }
    if (r->fA0 & 0x10) {
        y = 0.5f * (384.0f - h);
    }
    x = fclamp_ee(x, -1200.0f, 1200.0f);
    y = fclamp_ee(y, -1200.0f, 1200.0f);
    r->f70 = x;
    r->f74 = y;
    cx = 0.0f + x + 0.5f * w;
    cy = 0.0f + y + 0.5f * h;
    func_002236C0(&r->f70, &r->f74, cx, cy, r->f50);
    w = x + w - 1.0f;
    r->f78 = w;
    r->f7C = y;
    func_002236C0(&r->f78, &r->f7C, cx, cy, r->f50);
    h = y + h - 1.0f;
    r->f80 = x;
    r->f84 = h;
    func_002236C0(&r->f80, &r->f84, cx, cy, r->f50);
    r->f88 = w;
    r->f8C = h;
    func_002236C0(&r->f88, &r->f8C, cx, cy, r->f50);
    r->fB4 = (int)(128.0f * r->f40);
    if (r->fA0 & 4) {
        r->fB4 = (int)(128.0f * r->f40 * m->f2C);
    }
    r->fB4 = (r->fB4 < 0) ? 0 : r->fB4;
    r->fB4 = (r->fB4 > 0x80) ? 0x80 : r->fB4;
}
