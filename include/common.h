/* common.h - included first by every C file of the game (src/).
 *
 * Compiler: MWCC PS2 3.0.1 b210, -O4,p -flag no-tailcall -flag no_branch_likely
 * -str readonly (set on the command line by build.ninja).
 * Sizes: int 4, long 8, long long 8, pointer 4, enum 4; plain char is signed.
 */
#ifndef COMMON_H
#define COMMON_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;      /* MWCC PS2: long is 64-bit */
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long s64;
typedef float f32;
typedef double f64;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Placeholders for functions kept in assembly: the build replaces each line with the assembled
 * function, a plain compiler run or an editor sees nothing. Each stands on its own line. */
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME)
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)
#endif

#endif /* COMMON_H */
