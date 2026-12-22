/* Draws the plate of slot 3 (the side line): an icon or a portrait, then one glyph, a name or a
   number of up to four digits, sliding in at the right edge, and on each mini-map the line from
   the plate to its map point.
   func_001BBBA0 (tu_001B5390, 0x1BBBA0, 0x1EF0, FPU) -- MATCH, batch 320 Part E.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001B5390__func_001BBBA0.c
   Edits outside the function:
   - config/units.csv: the unit gets the .rodata range 0x377D50-0x377DD0 (the function's four
     jump tables), then configure;
   - its prototype becomes static (check_fixes.py does it; the only caller is func_001BEFC0 of
     this unit);
   - the head below brings the extern D_00361E88 (.data, as cmnparts.h), the prototype of
     func_001B04F0, the type T1B5Map (a view of MiniMap.c's MnMap) and the macros T1B5_MAP /
     T1B5_XY / T1B5_FX / T1B5_FZ / T1B5_LINE / T1B5_ICON. No include;
   - wanted, not needed for the match: func_001B04F0 has the two f32 before `u32 *out` here;
     src/cmnparts.c (prototype, definition, one call) and src/tu_00268030.c (prototype) have
     them last and match in both orders - give them the order of this file. */
extern u8 *D_00361E88[];            /* .data font 1's glyph widths (cmnparts.h) */
/* cmnparts.c; the two f32 scales stand before out (the order of the argument set-up), as in
   func_001AFF60 */
int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, int e, f32 sx, f32 sy, u32 *out);

/* a map object D_0058DBA0[2] (MiniMap.c's MnMap), the part read here */
typedef struct {
    u8 pad000[0x240];
    f32 f240;           /* 0x240 zoom */
    f32 f244;           /* 0x244 = f240 / 500 */
    f32 f248;
    f32 f24C;
    f32 f250;           /* 0x250 screen x */
    f32 f254;           /* 0x254 screen y */
    f32 f258;           /* 0x258 view centre */
    f32 f25C;           /* 0x25C */
    u8 pad260[0x283 - 0x260];
    T1B5MnFl fl;        /* 0x283 */
    u8 pad284[0x290 - 0x284];
} T1B5Map;              /* 0x290 */
#define T1B5_MAP ((T1B5Map *)D_0058DBA0)

/* a corner word: screen x, y scaled to GS lines */
#define T1B5_XY(x, sy) SCE_GS_SET_XYZ((x) * 16 + 0x7000, (sy) * 8 + 0x7900, 0xFFFE - e->z)

/* slot 3's map point (the unit's T1B5Sub3 has the two words as int) */
#define T1B5_FX (*(f32 *)&s->f2E0)
#define T1B5_FZ (*(f32 *)&s->f2E4)

/* strip k: the line from the map point (s->f2E0, s->f2E4) to the window, cleared when the
   map is hidden, there is no point or (scrolling map) it lies outside the view; F = the map's
   flags, l = a name for the strip */
#define T1B5_LINE(k, l, F) { \
    u64 *l = pk->strip[k]; \
    if ((F).b0 || (F).b2) { \
        l[4] = 0; \
        l[6] = 0; \
        l[8] = 0; \
        l[10] = 0; \
    } else if (!(0.0f <= T1B5_FX) || !(0.0f <= T1B5_FZ)) { \
        l[4] = 0; \
        l[6] = 0; \
        l[8] = 0; \
        l[10] = 0; \
    } else { \
        T1B5Map *m = &T1B5_MAP[k]; \
        if ((F).b3) { \
            p.x = 0.0f + m->f258 - 500.0f * (40.0f * m->f240); \
            p.y = 0.0f + m->f258 + 500.0f * (40.0f * m->f240); \
            p.z = 0.0f + m->f25C - 500.0f * (20.0f * m->f240); \
            p.w = 0.0f + m->f25C + 500.0f * (20.0f * m->f240); \
            if (p.x <= T1B5_FX && p.y >= T1B5_FX && p.z <= T1B5_FZ && p.w >= T1B5_FZ) { \
                p.x = 0.0f + m->f250 + T1B5_FX * m->f244; \
                p.y = 0.0f + m->f254 - T1B5_FZ * m->f244; \
                l[4] = T1B5_XY((int)p.x, T1B5_SY((int)p.y)); \
                l[6] = T1B5_XY((int)(1.0f + p.x), T1B5_SY((int)p.y)); \
                l[8] = T1B5_XY(x + 0x16, T1B5_SY(y)); \
                l[10] = T1B5_XY(x + 0x1A, T1B5_SY(y)); \
            } else { \
                l[4] = 0; \
                l[6] = 0; \
                l[8] = 0; \
                l[10] = 0; \
            } \
        } else { \
            p.x = 0.0f + m->f250 + T1B5_FX * m->f244; \
            p.y = 0.0f + m->f254 - T1B5_FZ * m->f244; \
            l[4] = T1B5_XY((int)p.x, T1B5_SY((int)p.y)); \
            l[6] = T1B5_XY((int)(1.0f + p.x), T1B5_SY((int)p.y)); \
            l[8] = T1B5_XY(x + 0x16, T1B5_SY(y)); \
            l[10] = T1B5_XY(x + 0x1A, T1B5_SY(y)); \
        } \
    } \
}

/* the icon in front of the text: texture 0x3EE3 + tex, texel corners (u0, 0x74) - (u1, 0x98) */
#define T1B5_ICON(tex, u0, u1) \
    t = (tex); \
    q->hdr[3] = func_00107040(D_004E3070[0], t + 0x3EE3); \
    q->uv0 = SCE_GS_SET_UV(u0, 0x748); \
    q->uv1 = SCE_GS_SET_UV(u1, 0x988); \
    q->xyz0 = T1B5_XY(x + 0xA, T1B5_SY(y - 0xF)); \
    q->xyz1 = T1B5_XY(x + 0x22, T1B5_SY(y - 0xF) + 0x2A);

//@ func_001BBBA0 0x1bbba0
//== fix
static void func_001BBBA0(T1B5Ent *e, int i) {
    T1B5Pk3 *pk;
    int d;
    T1B5Sub3 *s;
    int n;
    int face;
    int num;
    int k;
    int t;
    int j;
    int w;
    int x;
    int y;
    int col;
    int xx;
    T1B5Quad *q;
    QVec p;
    pk = NULL;
    switch (i) {
    case 0:
    case 1:
        pk = (T1B5Pk3 *)&W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = &W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = (T1B5Pk3 *)&W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Pk3 *)&W.d[SPR(int, 0x150)];
        break;
    }
    s = NULL;
    switch (i) {
    case 3:
        s = &W.s3;
        break;
    case 2:
        s = (T1B5Sub3 *)&W.s2;
        break;
    case 4:
        s = (T1B5Sub3 *)&W.s4;
        break;
    }
    face = 0;
    switch (s->f2ED) {
    case 0:
    case 6:
    case 7:
        n = 0x28;
        break;
    case 5:
        d = 1;
        num = s->f2EF * 0x32;
        for (k = 0; k < 4; k++) {
            num /= 10;
            if (num == 0) {
                break;
            }
            d++;
        }
        n = d * 16 + 0x24;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        face = 1;
        n = 0x48;
        break;
    }
    switch (s->f2ED) {
    case 0:
    case 6:
    case 7:
        if (s->f2F0 + 0x297 >= 0x2C8) {
            t = 0;
        } else {
            t = 16.0f * D_00361E88[0][s->f2F0 + 0x297] / 20.0f;
        }
        e->tw = t;
        e->x = 0x1F0 - t - n;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        t = func_0019CEC0((u16)s->f2E8, (u16)s->f2EA, 16.0f);
        e->tw = t;
        e->x = 0x1F0 - t - n;
        break;
    }
    w = e->tw + n + 0x10;
    if (w < 0x68) {
        w = 0x68;
    }
    if (e->st == 2) {
        x = e->x + (int)((f32)(u32)e->time / 10.0f * (f32)w);
        y = e->y;
    } else if (e->st == 7) {
        x = e->x + (int)((1.0f - (f32)(u32)e->time / 5.0f) * (f32)w);
        y = e->y;
    } else if (e->st == 4) {
        x = e->x;
        y = e->y;
    } else {
        return;
    }
    T1B5_LINE(0, l0, *(T1B5MnFl *)&D_0058DE23)
    if (D_004E5BD8[0] == 1) {
        T1B5_LINE(1, l1, T1B5_MAP[1].fl)
    }
    q = &pk->a[0];
    q->xyz0 = T1B5_XY(x, T1B5_SY(y));
    q->xyz1 = T1B5_XY(x + 0x68, T1B5_SY(y) + 0x1C);
    pk->a[1].xyz0 = T1B5_XY(x + 0x68, T1B5_SY(y));
    pk->a[1].xyz1 = T1B5_XY(x + w, T1B5_SY(y) + 0x1C);
    switch (s->f2EE) {
    case 0:
        col = 3;
        break;
    case 1:
        col = 1;
        break;
    case 2:
        col = 4;
        break;
    }
    p.x = (f32)(x + n);
    p.y = (f32)(y + 4);
    p.z = 0.0f;
    p.w = 0.0f;
    switch (s->f2ED) {
    case 0:
    case 6:
    case 7:
        j = func_001B04F0(pk->c[0].hdr, s->f2F0, &p, col, 0x80, 1, 16.0f, 16.0f, NULL);
        for (k = j; k < 2; k++) {
            pk->c[k].xyz0 = 0;
            pk->c[k].xyz1 = 0;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        j = func_001AFF60(pk->c[0].hdr, (u16)s->f2E8, (u16)s->f2EA, &p.x, col, 0x80, 16.0f, 16.0f, 1,
                          NULL);
        for (k = j; k < 2; k++) {
            pk->c[k].xyz0 = 0;
            pk->c[k].xyz1 = 0;
        }
        break;
    }
    for (k = 0; k < 4; k++) {
        pk->d[3 - k].xyz0 = 0;
        pk->d[3 - k].xyz1 = 0;
    }
    q = &pk->e;
    switch (s->f2ED) {
    case 0:
        T1B5_ICON(s->f2EE + 0x34, 0x808, 0x988)
        break;
    case 1:
        T1B5_ICON(0x37, 0x988, 0xB08)
        break;
    case 2:
        T1B5_ICON(s->f2EE + 0x31, 0xB08, 0xC88)
        break;
    case 3:
    case 6:
        T1B5_ICON(s->f2EE + 0x3B, 0xC88, 0xE08)
        break;
    case 4:
    case 7:
        T1B5_ICON(s->f2EE + 0x38, 0xE08, 0xF88)
        break;
    case 5:
        xx = x + 0xA + d * 16;
        q->hdr[3] = func_00107040(D_004E3070[0], 0x3EF2);
        q->uv0 = SCE_GS_SET_UV(8, 0x748);
        q->uv1 = SCE_GS_SET_UV(0x388, 0xA48);
        q->xyz0 = T1B5_XY(xx, T1B5_SY(y));
        q->xyz1 = T1B5_XY(xx + 0x1C, T1B5_SY(y) + 0x1C);
        num = s->f2EF * 0x32;
        xx -= 0x10;
        for (k = 0; k < d; k++) {
            int g = num % 10;
            int u = g % 5 * 0x28 + 0xC8;
            int v = g / 5 * 0x30;
            T1B5Quad *h;
            int z;
            num /= 10;
            h = &pk->d[3 - k];
            z = 0xFFFE - e->z;
            h->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
            h->uv0 = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
            h->uv1 = SCE_GS_SET_UV(((u + 0x28) << 4) | 8, ((v + 0x30) << 4) | 8);
            h->xyz0 = SCE_GS_SET_XYZ(T1B5_PX(xx), T1B5_PY(T1B5_SY(y)), z);
            h->xyz1 = SCE_GS_SET_XYZ(T1B5_PX(xx + 0x14), T1B5_PY(T1B5_SY(y) + 0x1C), z);
            xx -= 0x10;
        }
        break;
    }
    func_00105040(pk, 0x390, e->pri);
    if (face && s->f2EC != 0x87) {
        void *o = T1B5_OBJ(s, 0);
        func_001AF1F0(o, s->f2EC, 1);
        ((u64 *)o)[0x2A] = T1B5_XY(x + 0x24, T1B5_SY(e->y - 0xF));
        ((u64 *)o)[0x2C] = T1B5_XY(x + 0x44, T1B5_SY(e->y - 0xF) + 0x2A);
        func_001AF930(o, e->pri);
    }
}
