/* func_0018B1B0 (sc_ctrl, 0x18B1B0, 0x8E0, 565 insns) - NON-MATCHING (study 298 Part D).
 * best 92.8% (64 bad, ours 567 insns) against src/sc_ctrl.c as it is now (func_0018AAF0 /
 * func_0018ADD0 / func_0018AE30 static C above it). Class: [regs] / [order] in the draw block.
 * Never tried before; written fresh from the asm (no twin at 0.40+). What it is: the per-frame
 * update of the current record e of D_004C7970 (the 16 ScEnt records): its points pt[0..n)
 * become blinking markers in the free quads of each mini map's packet buffer (MiniMap.c
 * MnBuf.fA630[8]: RGBAQ alpha 84 * |2t - 1| from the vsync counter, two XYZ2 words +- 7.5
 * around the screen point; with map bit 0 only within 50 / zoom of the player), its units
 * f50[0..m) move the map's ent[k] markers (x, y, side), or clear them when the unit is gone.
 * Residual, all in place (no flow or call difference):
 * (1) both copies of the draw block (sc_spr): the float constants 7.5f / 1.1666666f take the
 *     other GPRs (original: 7.5f's lui in v1 after the abs.s, 1.1666666f's ori in a0; ours
 *     7.5f in a0 built before the 0x3F95 lui) - the block schedules differently and gets one
 *     nop more per copy (the 2 extra insns; the nop before the j loop end of loop 1 follows);
 * (2) the loop-2 preheader: the original loads y (`lwc1 f0, 0xA8(sp)`) before the
 *     `addiu a1, %lo(D_0058DBA0)` of map; ours the other way (one pair).
 * Leads: (1) guide idioms.md "Hoisted float constants are numbered in evaluation order" (lines
 *     4552-4558): 7.5f is numbered first because `sy - 7.5f` (sy forward-substituted) needs more
 *     registers than 1.1666666f; make sy a real variable (assigned twice, e.g. `sy = 0.0f;
 *     sy = sy + map->f254 - py * map->f244;`, or sx and sy together) so the tie puts 1.1666666f
 *     first - not tried (run cap). (2) a //%%perm over the loop-2 head (`map = ...` before /
 *     after the call, the x / y uses) after (1).
 * What made the rest match (11 runs, 64-version sweeps; the forms in docs/notes/batch298.md
 * Part D): d as the cast view `(ScEnts *)&D_004C7970` (keeps the base in s5; `&D_004C7970`
 * folds the first load); `u8 ok = d->f1724 < 16` and `u8 ok2 = c < 16` (sltiu v1);
 * `e->f3 || (++d->f1728 >= 120 ? 1 : 0)` (sltiu; xori; beqz - a (u8) cast adds an andi);
 * map and j at the function head (pt then numbered after them: s0); `dx * dx + dy * dy` with
 * dx declared first; in loop 2 `k = d->f1704[i]` before `u = &...unit[e->f50[i]]`, `u32 side`
 * (a u8 local adds an andi at the u32 store), the map-entry flag read as the member
 * `D_004DEAB0.f44C0` in both arms (the array form is CSE'd into one hoisted load; the original
 * hoists two) and the entry as `(ScMapEnt *)((u8 *)map + k * 0x1C + 0x160)` (`&map->ent[k]`
 * becomes a strength-reduced IV); the clear as func_0018AAF0's sc_map_clr with m0 / m1 locals
 * (m1 assigned before the flag test). The pragma sweep (57 settings): nothing above 92.8%.
 * Head below: the unit has none of it (ScQuad / ScMapBufQ / ScMapV views, sc_fabs, sc_spr,
 * sc_markA / sc_markB); it uses the unit's sc_unit_ok and sc_map_clr. Linkage: global (the C
 * func_001832F0 calls it; sc_ctrl.c line ~197 declares it). Check:
 * tools/check_parked.sh --unit sc_ctrl staging/improved/sc_ctrl__func_0018B1B0.c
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
        q->xyz0 = SCE_GS_SET_XYZ((int)(sx - 7.5f) * 16 + 0x7000, (int)(1.1666666f * (sy - 7.5f)) * 8 + 0x7900, 0xFFFB);
        q->xyz1 = SCE_GS_SET_XYZ((int)(7.5f + sx) * 16 + 0x7000, (int)(1.1666666f * (7.5f + sy)) * 8 + 0x7900, 0xFFFB);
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
//== best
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
                    map = (ScMapV *)D_0058DBA0;
                    for (j = 0; j < 2; j++, map++) {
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
