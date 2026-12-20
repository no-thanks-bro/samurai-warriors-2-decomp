/* tu_00118010: written from scratch as a staging file (batch 274). The file map's rows
   tu_00118010_sound (0x118010-0x118150, 4 functions), tu_00118150 (0x118150-0x1181A0, 2) and
   tu_001181A0_sound (0x1181A0-0x1181C0, 1): 0x118010-0x1181C0, 7 functions. Boundary:
   docs/notes/batch274.md, "Unit boundary: tu_00118010" - these three rows are probably the
   tail of tu_00114ED0's source file (func_00118010 reads its .sbss D_0039C428, the value its
   last function func_00118000 sets; func_00118160 / func_001181A0 are called only by its
   func_00115360). Promoted as a unit of its own (batch 265 Part B, the main session's
   decision); joining it to tu_00114ED0 is a backlog candidate.

   The second sound library's side of the sound service (the stream voices of libsdr's
   neighbour sd_call_00111E38): the stream volume getter, a voice-state query, the stop, the
   stream start of SeManager.c's music files, the IOP buffer address of the stream and the
   library's set-up call. */

#include "common.h"
#include "tu_00118010.h"    /* this unit's functions other units call */

/* SeManager.c's LINKDATA.ANS entry (its SeFile) */
typedef struct {
    int f0;                 /* 0x00 */
    int ofs;                /* 0x04 sectors */
    int size;               /* 0x08 sectors */
    int fC;                 /* 0x0C */
    int f10;                /* 0x10 */
} T118File; /* 0x14 */

/* .sbss */
extern u16 D_0039C428;      /* tu_00114ED0's: the stream volume (func_00118000 sets it) */
extern u8 *D_0039C474;      /* the stream buffer (IOP memory) */
extern int D_0039C478;      /* its size */

/* sd_call_00111E38 (the second sound library, GCC) / libkernl */
int func_00113910(int a, int ch);
int func_00113A90(int a);
int func_00113BC0(int a, int ch, u16 l, u16 r, int c, int d);
int func_00113CF0(int a, int ch, int b, int c, int d, int e, int f, int g, u8 h, u8 loop);
int func_00113F38(int a, int ch, int b, int c, int d, int e, int f, int g);
int func_00114120(int a, int b);
int func_00130398(u32 size);                /* sceSifAllocIopHeap (tu_00106300.c's prototype) */

static u16 func_00118010(void);

//@ func_00118010 0x118010
static u16 func_00118010(void)
{
    return D_0039C428;
}

//@ func_00118020 0x118020
int func_00118020(int ch)
{
    return (u8)func_00113910(1, ch);
}

//@ func_00118050 0x118050
void func_00118050(void)
{
    func_00113A90(1);
}

//@ func_00118070 0x118070
void func_00118070(T118File *e, int ch, int b, int off, int addr, int loop)
{
    u16 v;

    func_00113F38(1, ch, 0, ch + 0x14, addr, ch * 0x1040 + 0x10BE80, e->size << 11, 0x1000);
    func_00113CF0(1, ch, b, e->f0, e->ofs + off, e->size, e->fC, e->f10, 2, loop != 0);
    v = func_00118010();
    func_00113BC0(1, ch, v, v, 0, 2);
}

//@ func_00118150 0x118150
u8 *func_00118150(void)
{
    return D_0039C474;
}

//@ func_00118160 0x118160
void func_00118160(int size)
{
    if (size) {
        if ((D_0039C474 = (u8 *)func_00130398(size)) != NULL) {
            D_0039C478 = size;
        }
    }
}

//@ func_001181A0 0x1181A0
void func_001181A0(void)
{
    func_00114120(1, 4);
}
