/* The trail set-up (effect.c calls it): clears the six slots, writes the fixed words of their 62 vertices and the VIF
   header of both packet halves, the GS words of the seven texture blocks, zeroes the counts per character and fills
   the four Catmull-Rom weights.
   func_00210E40 (tu_00210B60, 0x250): MATCH, study 328 Part F (was 10.2%). What did it: the halves' addresses made in
   the vertex loop through an inline that changes its own parameter (only the back end hoists them then), func_00210CD0
   static, the 11 GS words declared as arrays (each reached with lui, not gp-relative).
   Edits outside the function, needed first (GNU sed, on src/tu_00210B60.c):
     sed -i -E 's/^extern u64 (D_00368[0-9A-F]+|D_00369[0-9A-F]+);/extern u64 \1[];/; s/^void func_00210CD0\(/static void func_00210CD0(/' src/tu_00210B60.c
   and the comment above func_00210CD0 ("global here while func_00210E40 is asm") goes. Nothing else uses these externs. */
/* a half of a slot by its offset: the parameter is changed, so the address stays in the caller's loop */
static inline T211Half *t211_half(void *t, int o) {
    t = (u8 *)t + o;
    return t;
}
//@ func_00210E40 0x210e40
//== fix
void func_00210E40(void) {
    u32 i;
    u32 j;
    T211Trail *t;
    for (i = 0, t = D_005844E0; i < 6; i++, t++) {
        T211Half *a;
        T211Half *b;
        func_00118BC0(t, sizeof(T211Trail));
        t->f8 = i;
        for (j = 0; j < 62; j++) {
            f32 v;
            if (!(j & 1)) {
                v = 0.0f;
            } else {
                v = 1.0f;
            }
            a = t211_half(t, 0x40);
            *(int *)&a->v[j].t = *(int *)&v;
            a->v[j].q = 1.0f;
            a->v[j].padC = 0;
            a->v[j].w = 1.0f;
            b = t211_half(t, 0xC00);
            *(int *)&b->v[j].t = *(int *)&v;
            b->v[j].q = 1.0f;
            b->v[j].padC = 0;
            b->v[j].w = 1.0f;
        }
        a->vif[0] = 0;
        a->vif[1] = 0;
        a->vif[2] = 0x11000000;
        a->vif[3] = 0x6C00000C;
        b->vif[0] = 0;
        b->vif[1] = 0;
        b->vif[2] = 0x11000000;
        b->vif[3] = 0x6C00000C;
        t->f1C = 0x8F;
    }
    D_003691C0[0] = D_00368BE8[0];
    D_00369200[0] = D_00368BE8[0];
    D_00369240[0] = D_00368BF0[0];
    D_003692C0[0] = D_00368BF8[0];
    D_00369280[0] = D_00368C00[0];
    D_00369300[0] = D_00368BF8[0];
    D_00369340[0] = D_00368BF0[0];
    D_0039C5F4 = 0;
    D_0039C0D8 = 6;
    for (i = 0; i < 143; i++) {
        D_00584450[i] = 0;
    }
    if (!(D_004E2F70[0] & 2)) {
        D_00584450[1] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        func_00210CD0(&D_00584410[i], 0.2f * (f32)(int)(i + 1));
    }
}
