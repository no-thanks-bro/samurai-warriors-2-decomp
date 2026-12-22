#ifndef SCENETITLE_H
#define SCENETITLE_H
/* SceneTitle.h - the functions of SceneTitle.c that other units call. The flag-list functions
   return 1 (found or added) / 0 (list full). */

int func_002A8900(int a);           /* sc_ctrl.c, ModelSugo6.c */
int func_002A8980(int a, int b);    /* sc_ctrl.c, ModelSugo6.c */
int func_002A8A20(int a);           /* sc_ctrl.c, ModelSugo6.c */
int func_002A8AA0(int a);           /* sc_ctrl.c */
void func_002A6DE0(void);           /* StateDemo.c */
/* the title pack's func_001B1890 wrapper (image i at rectangle r, alpha a; c / b
   go to the callee in the opposite order); PartsSugo6.c */
void func_002A7550(int i, s16 *r, int a, int c, int b);
/* sc_ctrl.c, StateBattle.c */
void func_002A8790(void);
void func_002A8B20(int m);          /* (sc_ctrl.c 0x183D70) */
void func_002A8CB0(int m);
/* StateShop.c */
void func_002A6910(void);
void func_002A6A80(void);
void func_002A6CD0(void);
void func_002A6D50(void);
void func_002A6E60(void);
void func_002A6F30(void);
/* SceneMugenSel.c; func_002A6F90 also StateConfig.c */
void func_002A6F90(void);
void func_002A75A0(int i, s16 *r, s16 *uv, int a, int c, int b);
void func_002A8DC0(void);
void func_002A8ED0(void);
/* the frames of images 0x4B / 0x4C (ST_FRAME; SceneCharaSel.c, SceneStageSel.c) */
void func_002A7790(int x, int y, int z, int w, int h, u8 alpha, int a);
void func_002A7F90(int x, int y, int z, int w, int h, u8 alpha, int a);   /* image 0x4C (SceneStageSel.c) */
/* image i at pt with the colour bytes col, scale sx / sy (func_001B15B0). The floats come before
   the two trailing ints: then the callers fill the jal delay slot with the last int */
void func_002A76E0(int i, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b);
/* struct CpBuf = cmnparts.h CpBuf (StObj below) */
struct CpBuf;

/* the interpolator (0x14; the layout of Bullet.c's
   func_001B4EF0 record - SceneMugenSel.c's MsLerp is this type) and the title object
   D_005C1830, whose interpolator SceneMugenSel.c's phase switch func_00326250 sets too */
typedef struct {
    s16 cur[4];     /* 0x00 x, y, w, h */
    s16 tgt[4];     /* 0x08 */
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} StLerp;
typedef struct {
    int state;              /* 0x00 D_005C1830 */
    void *f4;               /* 0x04 0x24-byte animated texture object (func_00144060) */
    void *f8;               /* 0x08 D_005C1838 LINKDATA 1/4 */
    struct CpBuf *buf;      /* 0x0C D_005C183C parts pack (LINKDATA 1/5, unpacked) */
    StLerp lerp;            /* 0x10 D_005C1840 */
    u8 f24[4];              /* 0x24 */
    u8 pad28[8];
} StObj;
extern StObj D_005C1830;

#endif /* SCENETITLE_H */
