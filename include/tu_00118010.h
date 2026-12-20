#ifndef TU_00118010_H
#define TU_00118010_H

/* tu_00118010 (0x118010-0x1181C0, batch 274 / 265): the stream side of the sound service -
   the voice state of a stream channel, the stop, the stream start, the IOP stream buffer and
   the library's set-up call. Users: SeManager.c, tu_00114ED0.c.
   func_00118070(file, ch, b, off, addr, loop) is declared by each user with its own view of
   the 0x14-byte LINKDATA entry (SeManager.c's SeFile, the unit's T118File). */

int func_00118020(int ch);          /* the voice state (the code returns a byte) */
void func_00118050(void);           /* stop */
u8 *func_00118150(void);            /* the stream buffer (IOP) */
void func_00118160(int size);       /* allocate it */
void func_001181A0(void);           /* the library's set-up call */

#endif
