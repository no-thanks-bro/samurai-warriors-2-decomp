/* common.h - included first by every C file of the game (src/).
 *
 * Compiler: MWCC PS2 3.0.1 b210, -O4,p -flag no-tailcall -flag no_branch_likely
 * -str readonly (set on the command line by build.ninja / tools/mwcc_try.py).
 * Sizes: int 4, long 8, long long 8, pointer 4, enum 4; plain char is signed.
 * Conventions: docs/decomp_guide.md.
 */
#ifndef COMMON_H
#define COMMON_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;      /* MWCC PS2: long is 64-bit (checked) */
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long s64;
typedef float f32;
typedef double f64;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Functions still in assembly. mwccgap (build) replaces each line with the
 * assembled function; the empty macros keep plain MWCC runs (mwcc_try.py) and
 * editors happy. Keep each on its own line, exactly as splat wrote it. */
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME)
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)
#endif

#endif /* COMMON_H */
