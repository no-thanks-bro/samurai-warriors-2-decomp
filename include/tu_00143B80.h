/* tu_00143B80.h - the IPU picture player of tu_00143B80.c (batch 251): a picture file is a
   header (width, height, number of frames) and a table of IPU-compressed frames; a player
   object decodes a queued frame into one of its two buffers and draws the other one.
   PartsSugo6.c, SceneTitle.c, im_manager.c (the animated textures) and tu_00106300.c (the
   engine's init / exit) call it; their own views of the object cast at the call. */
#ifndef TU_00143B80_H
#define TU_00143B80_H

#include "common.h"

/* one frame of a picture file */
typedef struct {
    u32 off;                /* 0x0 from the start of the file */
    u32 size;               /* 0x4 bytes of IPU data */
} T143Ent;

/* a picture file (im_manager.c's ImAnimHdr, PartsSugo6.c's PsAnimHdr) */
typedef struct {
    u8 pad0[8];
    u16 w;                  /* 0x08 width in pixels */
    u16 h;                  /* 0x0A height */
    u32 n;                  /* 0x0C number of frames */
    T143Ent tbl[1];         /* 0x10 */
} T143Hdr;

/* the player object (0x24; im_manager.c's ImAnim, PartsSugo6.c's PsAnim) */
typedef struct {
    u8 *data;               /* 0x00 the queued frame's IPU data */
    u32 size;               /* 0x04 its size */
    T143Hdr *hdr;           /* 0x08 the picture file */
    int n;                  /* 0x0C macroblocks per frame (w / 16 * h / 16) */
    int vram;               /* 0x10 GS buffer base of the upload */
    u8 *pk[2];              /* 0x14 upload packets (0x90 per macroblock), per buffer */
    u8 *buf[2];             /* 0x1C decoded RGBA32 macroblocks (0x400 each), per buffer */
} T143Anim;

void func_00143EA0(void);                                   /* wait until the queue is empty */
void func_00143ED0(T143Anim *o, int k, int c);              /* queue frame k */
void func_00143F80(T143Anim *o, u32 frame);                 /* queue a frame, draw the other buffer */
void func_00144020(T143Anim *o);                            /* free the buffers */
void func_00144060(T143Anim *o, T143Hdr *file, int vram);   /* set up a player */
void func_00144210(void);                                   /* init (the DMA end handler) */
void func_00144270(void);                                   /* exit */

#endif
