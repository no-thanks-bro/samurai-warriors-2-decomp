/* macros.h - small helper macros used by several units. */
#ifndef MACROS_H
#define MACROS_H

#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* GS register values (Sony libgraph names) */
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define SCE_GS_SET_UV(u, v) ((u64)(u) | ((u64)(v) << 16))
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u64)(scax0) | ((u64)(scax1) << 16) | ((u64)(scay0) << 32) | ((u64)(scay1) << 48))

/* VIF1 UNPACK code (Sony libvifpk form): the constant terms are not merged with an OR already in
 * `vuaddr` */
#define SCE_VIF1_SET_UNPACK(vuaddr, num, cmd, irq) \
    ((u32)(vuaddr) | ((u32)(num) << 16) | ((u32)(0x60 | (cmd)) << 24) | ((u32)(irq) << 31))

/* scratchpad word: `lui 0x7000; lw ofs`. Several units define the same text themselves; the guard
 * covers a unit that defines it before including this header. */
#ifndef SPR
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#endif

#endif /* MACROS_H */
