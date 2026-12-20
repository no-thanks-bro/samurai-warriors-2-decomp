/* func_0018B1B0 (sc_ctrl, 0x18B1B0, 0x8E0, 565 insns) - MATCH (study 302 Part A; was parked at
 * 92.8% as nonmatching/sc_ctrl/func_0018B1B0.c, written in study 298 Part D).
 * What it is: the per-frame update of the current record e of D_004C7970 (the 16 ScEnt
 * records): its points pt[0..n) become blinking markers in the free quads of each mini map's
 * packet buffer, its units f50[0..m) move the map's ent[k] markers or clear them when the unit
 * is gone; the record is switched when e->f3 is set or after 120 frames.
 * What made it match (two edits to the parked version):
 * (1) in sc_spr the Y corners read the screen y through a cast, `(f32)sy - 7.5f` and
 *     `7.5f + (f32)sy`: the cast node makes the subtree heavier than the constant 1.1666666f,
 *     so MWCC emits 7.5f first (as the original), its lui no longer overlaps the 0xFFFB ori and
 *     both draw blocks schedule as the original (+6.8%);
 * (2) the loop-2 head as `for (j = 0, map = (ScMapV *)D_0058DBA0; ...)`: j = 0 before map in
 *     code order, so the post-allocation scheduler puts `daddu a0` / `lwc1 f0` before map's
 *     `addiu` (the last 4 bad).
 * Edits outside the function: the head below goes into src/sc_ctrl.c above the function (the
 * unit has none of it: the ScQuad / ScMapBufQ / ScMapV views of MiniMap.c's MnQuad / MnBuf /
 * MnMap, sc_fabs, sc_spr, sc_markA, sc_markB); it uses the unit's sc_unit_ok, sc_map_clr,
 * SC_MAP0, ScEnts / ScEnt / ScPt / ScPt8 / ScMap / ScMapEnt and D_004DEAB0.f44C0 (types.h).
 * No data of its own (every float constant is built with lui / ori). Linkage: global (the C
 * func_001832F0 calls it; sc_ctrl.c declares it). Delete nonmatching/sc_ctrl/func_0018B1B0.c and
 * the parked marker above its INCLUDE_ASM line when it goes in.
 * Check: tools/check_fixes.py staging/fixes/sc_ctrl__func_0018B1B0.c
 */
/* the textured sprite of MiniMap.c (MnQuad) */
typedef struct {
    u64 hdr[4];                 /* 0x00 */
    u64 rgbaq;                  /* 0x20 */
    u64 uv0;                    /* 0x28 */
    u64 xyz0;                   /* 0x30 0 = free */
    u64 uv1;                    /* 0x38 */
    u64 xyz1;                   /* 0x40 */
    u64 pad48;
} ScQuad;                       /* 0x50 */
typedef struct {
    u8 pad[0xA630];
    ScQuad q[8];                /* 0xA630 (MiniMap.c MnBuf.fA630) */
} ScMapBufQ;
/* the map object with the fields of MiniMap.c MnMap this function reads */
typedef struct {
    u8 pad000[8];
    ScMapBufQ *buf[2];          /* 0x008 */
    ScMapEnt pt[12];            /* 0x010 */
    ScMapEnt ent[8];            /* 0x160 */
    f32 f240;                   /* 0x240 zoom */
    f32 f244;                   /* 0x244 = f240 / 500 */
    f32 f248, f24C;
    f32 f250;                   /* 0x250 screen x */
    f32 f254;                   /* 0x254 screen y */
    f32 f258, f25C;
    f32 f260;                   /* 0x260 player position */
    f32 f264;                   /* 0x264 */
    u8 pad268[0x283 - 0x268];
    u8 f283;                    /* 0x283 bit 0: on */
    u8 pad284[0x290 - 0x284];
} ScMapV;                       /* 0x290 */

static inline f32 sc_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* a blinking marker (15 x 15) at the map's screen point of (px, py) in the first free quad */
static inline void sc_spr(ScMapV *map, int j, f32 px, f32 py) {
    ScQuad *q = map->buf[SPR(int, 0x150)]->q;
    if ((D_004E2F70[0] & 2) || j != 1) {
        int k;
        f32 sx;
        f32 sy;
        f32 a;
        for (k = 0; k < 8; k++, q++) {
            if (q->xyz0 == 0) {
                break;
            }
        }
        if (map->f283 & 1) {
            f32 dx = px - map->f260;
            f32 dy = py - map->f264;
            f32 r = 50.0f / map->f244;
            if (r * r <= dx * dx + dy * dy) {
                return;
            }
        }
        sx = 0.0f + map->f250 + px * map->f244;
        sy = 0.0f + map->f254 - py * map->f244;
        a = 84.0f * sc_fabs(2.0f * (f32)(int)((u32)func_00102090() % 90) / 90.0f - 1.0f);
        q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 7.5f) * 16 + 0x7000, (int)(1.1666666f * ((f32)sy - 7.5f)) * 8 + 0x7900, 0xFFFB);
        q->xyz1 = SCE_GS_SET_XYZ((int)(7.5f + sx) * 16 + 0x7000, (int)(1.1666666f * (7.5f + (f32)sy)) * 8 + 0x7900, 0xFFFB);
        q->rgbaq = SCE_GS_SET_RGBAQ(0xDD, 0xDD, 0xDD, (u8)a, 0x3F800000);
    }
}

static inline void sc_markA(ScMapV *map, int j, u32 k, f32 px, f32 py, u32 side) {
    if ((D_004DEAB0.f44C0 & 2) || j != 1) {
        ScMapEnt *t = (ScMapEnt *)((u8 *)map + k * 0x1C + 0x160);
        if ((int)t->f0 > 0) {
            t->f10 = px;
            t->f14 = py;
            t->f18 = side;
        }
    }
}

static inline void sc_markB(ScMapV *map, int j, u32 k, f32 px, f32 py, u32 side) {
    if ((D_004DEAB0.f44C0 & 2) || j != 1) {
        ScMapEnt *t = (ScMapEnt *)((u8 *)map + k * 0x1C + 0x160);
        if ((int)t->f0 > 0) {
            t->f10 = px;
            t->f14 = py;
            t->f18 = side;
        }
    }
}

//@ func_0018B1B0 0x18b1b0
//== fix
void func_0018B1B0(void) {
    ScEnts *d = (ScEnts *)&D_004C7970;
    ScEnt *e;
    ScMapV *map;
    int j;
    f32 x;
    f32 y;
    u8 ok = d->f1724 < 16;
    if (ok) {
        e = &d->e[d->f1724];
        if (e->f3 || (++d->f1728 >= 120 ? 1 : 0)) {
            u32 c = func_0018AE30(d);
            u8 ok2 = c < 16;
            if (!ok2) {
                func_0018AAF0(d);
                d->f1724 = 16;
                return;
            }
            func_0018ADD0(d, c);
            e = &d->e[c];
        }
        {
            u32 n = e->n;
            ScPt *pt = e->pt;
            u32 i;
            for (i = 0; i < n; i++, pt++) {
                func_001F8580((ScPt8 *)pt, &x, &y);
                map = (ScMapV *)D_0058DBA0;
                for (j = 0; j < 2; j++, map++) {
                    if (map->f283 & 1) {
                        sc_spr(map, j, pt->x, pt->y);
                    } else {
                        sc_spr(map, j, x, y);
                    }
                }
            }
        }
        {
            u32 n = e->m;
            u32 i;
            for (i = 0; i < n; i++) {
                u32 k = d->f1704[i];
                Unit88 *u = &D_004E5BE0.unit[e->f50[i]];
                if (sc_unit_ok(u) && !(u->flags & 4)) {
                    u32 side = u->f79;
                    ScPt8 *p = (u->flags & 0x20000) ? (ScPt8 *)u->f30 : (ScPt8 *)u->f28;
                    func_001F8580(p, &x, &y);
                    for (j = 0, map = (ScMapV *)D_0058DBA0; j < 2; j++, map++) {
                        if (map->f283 & 1) {
                            sc_markA(map, j, k, p->x, p->y, side);
                        } else {
                            sc_markB(map, j, k, x, y, side);
                        }
                    }
                } else {
                    u8 ok3 = ~k != 0;
                    if (ok3) {
                        ScMap *m0;
                        ScMap *m1;
                        m0 = SC_MAP0;
                        sc_map_clr(m0, k);
                        m1 = &D_0058DE30;
                        if (D_004E2F70[0] & 2) {
                            sc_map_clr(m1, k);
                        }
                        d->f1704[i] = -1;
                    }
                }
            }
        }
    }
}
