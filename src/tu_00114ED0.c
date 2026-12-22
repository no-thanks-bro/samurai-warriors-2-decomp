/* tu_00114ED0: written from scratch as a staging file (batch 272), promoted in batch 265 (all
   82 functions C since batch 313, func_00117000 and 30 others static). The file map's row
   tu_00114ED0_gs_cdvd (0x114ED0-0x118010, 82 functions), between the libsdr island
   sd_call_00111E38 / tu_001145F0 and tu_00118010_sound. Boundary: docs/notes/batch272.md,
   "Unit boundary: tu_00114ED0".

   The game's sound / CD service: the reverb and output set-up of libsdr, the volume ramps,
   the CD stream request of the IOP sound driver (guarded by a semaphore), and the CD read
   thread (sceCdRead requests queued for a thread that sleeps until woken). */

#include "common.h"
#include "types.h"          /* func_00120820 (sprintf), func_00120C98 (strcpy) */
#include "tu_00114ED0.h"    /* this unit's functions other units call; SeBank (SeManager.h) */
#include "tu_00118010.h"    /* func_00118160 / func_001181A0 (batch 265) */

/* a 16-bit ramp: from -> to over n steps, i = the step */
typedef struct {
    u16 from;               /* 0x0 */
    u16 to;                 /* 0x2 */
    u16 n;                  /* 0x4 */
    u16 i;                  /* 0x6 */
} T114Ramp; /* 8 */

/* the stream request (0x4703E0) */
typedef struct {
    int flags;              /* 0x00 1 = start, 2 = stop, 4 = ?, 8 = volume */
    int f4;                 /* 0x04 */
    int f8;                 /* 0x08 */
    int fC;                 /* 0x0C */
    int f10;                /* 0x10 */
    int vol;                /* 0x14 */
} T114Strm; /* 0x18 */

/* a CD read request (func_00115F80 takes a list of them) */
typedef struct {
    int lsn;                /* 0x0 */
    int n;                  /* 0x4 */
    int f8;                 /* 0x8 */
    int fC;                 /* 0xC */
} T114Req; /* 0x10 */

/* a request's first word with bit 31 set: the address of the file name */
typedef struct {
    u32 addr : 31;
    u32 isname : 1;
} T114Name;

/* libcdvd's sceCdlFILE */
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} T114CdFile; /* 0x24 */

/* the CD read thread's block (0x470400) */
typedef struct {
    u8 stack[0x800];        /* 0x000 */
    int thread;             /* 0x800 (0x470C00) */
    int sema_done;          /* 0x804 */
    int sema;               /* 0x808 */
    int pad80C;             /* 0x80C */
    int busy;               /* 0x810 */
    int stop;               /* 0x814 */
    int reading;            /* 0x818 */
    int n;                  /* 0x81C */
    int f820;               /* 0x820 */
    int f824;               /* 0x824 */
    T114Req req[0x100];     /* 0x828 */
} T114Cd; /* 0x1828 */

/* the reverb attributes (SceSdEffectAttr) */
typedef struct {
    int core;               /* 0x00 */
    int mode;               /* 0x04 */
    s16 depth_L;            /* 0x08 */
    s16 depth_R;            /* 0x0A */
    int delay;              /* 0x0C */
    int feedback;           /* 0x10 */
} T114Rev; /* 0x14 */

/* the kernel's semaphore parameter (ee_sema_t) */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} T114Sema;

/* the kernel's thread parameter (ee_thread_t) */
typedef struct {
    int status;             /* 0x00 */
    void *func;             /* 0x04 */
    void *stack;            /* 0x08 */
    int stack_size;         /* 0x0C */
    void *gp_reg;           /* 0x10 */
    int initial_priority;   /* 0x14 */
    int current_priority;   /* 0x18 */
    u32 attr;               /* 0x1C */
    u32 option;             /* 0x20 */
} T114Thread; /* 0x24 */

/* libgraph's display registers and double buffer (sceGsDBuff, one context) */
typedef struct {
    u32 FBP : 9;
    u32 FBW : 6;
    u32 p0 : 5;
    u32 PSM : 5;
    u32 p1 : 7;
    u32 DBX : 11;
    u32 DBY : 11;
    u32 p2 : 10;
} T114DispFb;

typedef struct {
    u32 DX : 12;
    u32 DY : 11;
    u32 MAGH : 4;
    u32 MAGV : 2;
    u32 p0 : 3;
    u32 DW : 12;
    u32 DH : 11;
    u32 p1 : 9;
} T114Display;

typedef struct {
    u32 EN1 : 1;
    u32 EN2 : 1;
    u32 CRTMD : 3;
    u32 MMOD : 1;
    u32 AMOD : 1;
    u32 SLBG : 1;
    u32 ALP : 8;
    u32 p0 : 16;
    u32 p1 : 32;
} T114PMode;

typedef struct {
    u64 FBP : 9;
    u64 p0 : 7;
    u64 FBW : 6;
    u64 p1 : 2;
    u64 PSM : 6;
    u64 p2 : 2;
    u64 FBMSK : 32;
} T114Frame;

typedef struct {
    u32 ZBP : 9;
    u32 p0 : 15;
    u32 PSM : 4;
    u32 p1 : 4;
    u32 ZMSK : 1;
    u32 p2 : 31;
} T114Zbuf;

typedef struct {
    T114Frame frame1;       /* 0x00 */
    u64 frame1addr;
    T114Zbuf zbuf1;         /* 0x10 */
    u64 zbuf1addr;
    u64 rest[12];           /* 0x20 */
} T114DrawEnv; /* 0x80 */

typedef struct {
    T114PMode pmode;        /* 0x00 */
    u64 smode2;             /* 0x08 */
    T114DispFb dispfb;      /* 0x10 */
    T114Display display;    /* 0x18 */
    u64 bgcolor;            /* 0x20 */
} T114DispEnv; /* 0x28 */

typedef struct {
    T114DispEnv disp[2];    /* 0x000 */
    u64 giftag0[2];         /* 0x050 */
    T114DrawEnv draw0;      /* 0x060 */
    u64 clear0[12];         /* 0x0E0 */
    u64 giftag1[2];         /* 0x140 */
    T114DrawEnv draw1;      /* 0x150 */
    u64 clear1[12];         /* 0x1D0 */
} T114DBuff; /* 0x230 */

/* the picture header the movie player hands over (0x471E60) */
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
} T114Pic; /* 0x20 */

/* the movie player's work block (allocated, D_0039C468) */
typedef struct {
    u8 stack[0x1000];       /* 0x0000 the decode thread's stack */
    u8 spr[0x4000];         /* 0x1000 the scratchpad saved while it runs */
    int thread;             /* 0x5000 the caller, woken at the end */
    int a;                  /* 0x5004 */
    int b;                  /* 0x5008 */
    int c;                  /* 0x500C */
    int ret;                /* 0x5010 */
} T114Mv; /* 0x5014 */

/* the movie player's configuration (.data 0x35D6F8) */
typedef struct {
    int w;                  /* 0x00 */
    int h;                  /* 0x04 */
    int f8;                 /* 0x08 */
    int fC;                 /* 0x0C */
    int f10;                /* 0x10 */
    int f14;                /* 0x14 */
    int f18;                /* 0x18 */
    u8 f1C;                 /* 0x1C */
    u8 f1D;                 /* 0x1D */
    u8 f1E;                 /* 0x1E */
    u8 f1F;                 /* 0x1F */
    f32 f20;                /* 0x20 */
    void (*f24)(void);      /* 0x24 */
    void (*f28)(void);      /* 0x28 */
    void (*f2C)(T114Pic *); /* 0x2C */
    int (*f30)(void);       /* 0x30 */
    void (*f34)(int);       /* 0x34 */
    void (*f38)(int);       /* 0x38 */
    void *(*alloc)(u32, u32); /* 0x3C */
    void (*free)(void *);   /* 0x40 */
    int f44;                /* 0x44 */
    int f48;                /* 0x48 */
    int f4C;                /* 0x4C */
    int f50;                /* 0x50 */
    int f54;                /* 0x54 */
    int f58;                /* 0x58 */
} T114MvCfg;

/* SeBank, SeManager.c's SE bank record (0x24; this file reads spu and f04): include/SeManager.h */

/* one sound library's slots (0x472280, 16 of them) */
typedef struct {
    u8 n;                   /* 0x00 slots in use */
    u8 f1;                  /* 0x01 */
    u8 f2;                  /* 0x02 */
    u8 vol;                 /* 0x03 */
    SeBank *slot[15];       /* 0x04 */
} T114SeLib; /* 0x40 */

/* .sbss */
extern u8 D_0039C418;
extern u16 D_0039C41C;
extern u16 D_0039C420;
extern u16 D_0039C424;
extern u16 D_0039C428;
extern int D_0039C430;      /* the stream semaphore */
extern int D_0039C434;
/* set once by func_00115580, its only user (a function-local static in the original): const and with its
   section named, MWCC moves the load above the register saves as it does for the static */
extern const int D_0039C438 __attribute__((section(".sbss")));
extern u16 D_0039C43C;
extern u16 D_0039C440;
extern T114Ramp D_0039C448;
extern T114Ramp D_0039C450;
extern u16 D_0039C458;
extern u16 D_0039C42C;
extern int D_0039C45C;
extern void (*D_0039C460)(int);
extern int (*D_0039C464)(void);
extern T114Mv *D_0039C468;
extern void *D_0039C3E0;     /* tu_00100DE0's GIF channel */
extern int D_0039C46C;      /* the sound libraries' base address */
extern int D_0039C470;      /* the write position in the command buffer */
extern int _gp;

/* .bss */
extern T114DBuff D_00471C30;
extern T114Pic D_00471E60;
extern u8 D_00471E80[];     /* the sound command buffer */
extern T114SeLib D_00472280[16];
extern T114Ramp D_00470360[16];
extern T114Strm D_004703E0;
extern T114Cd D_00470400;
typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} T114RMode; /* sceCdRMode */
extern u8 D_00471C28[];     /* sceCdRMode */

/* .data */
extern int D_0035DE70[];
extern int D_0035DE80[];
extern int D_0035DEEC[];
extern int D_0035DEF4[];
extern int D_0035DEFC[];
extern int D_0035DF04[];
extern T114MvCfg D_0035D6F8;
typedef struct {
    T114Frame frame;
    u64 addr;
} T114FrameAd; /* 0x10 */
extern T114FrameAd D_0035DF60[];  /* a GS packet: the draw frames at [5] and [10] */

/* libsdr / libcdvd / kernel / libc */
int func_0010DC10(int a, void *b, int c, int d);
int func_0010DE00(int a, T114Rev *r);
int func_0010C750(int a, int b);
int func_0010D990(int a, u8 b);
int func_0010FDE8(int a, int *m);
int func_0010C1A0(int a, int b, int c, int d);
int func_0010C2A0(int a, int b, int c, int d, int e, int f, int g);
int func_0010C520(int a);
int func_0010C880(int a);
int func_0010C8E8(void);
int func_0010C6A8(int a, int b, int c, int d);
int func_0010C140(int a);
int func_0010C410(int a, int b, int c, int d, int e, int f, int g, int h);
int func_0010C628(int a, int b);
int func_0010C7D0(int a);
int func_0010C828(int a);
int func_0010D440(int a);
int func_0011AC90(int media);
int func_00121310(int c);
char *func_00120A20(char *d, const char *s);
int func_00119810(void *fp, char *name, int c);
int func_0011A538(int a);
int func_0011AA90(void);
int func_00119D20(int a);
int sceOpen(const char *name, int mode);
int sceLseek(int fd, int off, int whence);
int sceClose(int fd);
int sceRead(int fd, void *buf, int n);
int CreateSema(T114Sema *s);
int DeleteSema(int id);
int WaitSema(int id);
int SignalSema(int id);
int PollSema(int id);
int WakeupThread(int id);
int SleepThread(void);
int func_0011ABD8(void);
int func_0010BA90(int a, int b, int c, void *d, int e);
int func_0011A938(int lsn, int n, void *buf, u8 *mode);
int func_0011A758(int lsn, int n, void *buf, u8 *mode);
int func_0011AB40(void);
int func_0010BB68(int a, int b, int c, int d, int e);
u32 func_0010C920(int a, int b);
int func_001291A0(int id, void *arg);
int CreateThread(T114Thread *t);
int GetThreadId(void);
void ExitThread(void);
int TerminateThread(int id);
int DeleteThread(int id);
int func_001267A0(T114DBuff *db, int k);
int func_00126800(int mode);
int sceGsSyncPath(int mode, u16 timeout);
void *func_0011EEF0(void *d, void *s, int n);
int func_00107928(int a, int b, int c, int d);
int func_0010C248(int a);
int func_001079D8(void);
int func_00107A20(void);
int func_0010B548(int (*h)(void), int a);
int func_00128BA8(int ch);
int func_00128B40(int ch);
int func_0010B618(int id);
void *func_00102D80(u32 align, u32 size);
void func_00102E90(void *p);
void func_001038F0(void);

int func_0010DEA8(int k, int n, u8 *buf);
int func_0010FAA8(u8 *p);
int func_0010E3C8(u8 *p, u8 a, u8 b, u8 c, int d, int e, int f, int g);
int func_0010F598(u8 *p, u8 a, u8 b, u8 c, int d);
int func_0010DFF0(u8 *p, u8 a, u8 b, u8 c, int d, int e, int f, int g);
int func_00110568(int a, int b, u8 c, u8 d, u32 e);
int func_0010F9F8(u8 *p, u8 i, int v);
int func_0010F958(u8 *p, u8 i, u8 v);
int func_0010FBF0(int a, u8 i, int v);
int func_0010FB48(int a, u8 i, int v);
int func_00130398(void);
typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
} T114GParam; /* sceGsGParam */
void func_00125978(short mode, short inter, short omode, short ffmode);    /* sceGsResetGraph */
T114GParam *func_00125B08(void);                                          /* sceGsGetGParam */
void func_00126508(T114DBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear); /* sceGsSetDefDBuff */
void func_00100DE0(T114DBuff *db);      /* tu_00100DE0 (there: sceGsDBuffDc *, the same disp[] at 0) */
void FlushCache(int op);
int func_00132120(void);    /* DI */
int func_00132170(void);    /* EI */
int func_0011B990(void *d, int mode, int timeout);
void func_0011B758(void *d, void *addr, int qwc);   /* sceDmaSendN */
int func_00126420(void *p);

/* the start of every command: take the buffer, send it when it is nearly full */
#define SND_LOCK()                                              \
    WaitSema(D_0039C430);                                       \
    if (D_0039C470 > 0x3F2) {                                   \
        func_0010DEA8(3, D_0039C470, D_00471E80);               \
        D_0039C470 = 0;                                         \
    }

/* this unit, defined below (the ones other units call: include/tu_00114ED0.h) */
static void func_00114F20(u16 v);
static u16 func_00114F60(T114Ramp *r);
static u16 func_00114FC0(int v, u16 n);
void func_00115020(int v);
static void func_00115170(void);
static void func_001151A0(int on);
static void func_00115630(void);
static void func_00115660(void);
static void func_00115770(void);
static void func_00115860(int v);
static void func_00115960(int v);
static void func_001159B0(int k);
static void func_00115BD0(int v);
static int func_00115BE0(void);
static void func_00115C20(int on);
void func_00115C60(char *out, u8 *in);
int func_00115D60(void *fp, char *name, int c);
static int func_00115F30(int n);
static u16 func_00117330(u16 v);
static void func_00117530(void);
static void func_00117540(void);
void func_001166C0(T114Cd *d);
void func_001169D0(void);
void func_00116C10(int k);
static void func_001175B0(int k);
static void func_00117B10(int i, int v);
static void func_00117C70(int i, int v);
static void func_00117F30(int a);
static void func_00117F60(void);
void func_001157B0(u16 n);     /* tu_0017BFE0.c: int - not in the header (batch 265) */
u16 func_001157F0(void);       /* tu_0017BFE0.c: int */
int func_00115F80(T114Req *p); /* tu_00100840.c: void (T1008Req *) - not in the header (batch 265) */
void func_00116100(void);     /* tu_00100840.c: int - not in the header (batch 265) */
u16 func_00118000(u16 v);   /* SeManager.c: void (int) - not in the header (batch 265) */
void func_001168E0(void);


/* ---- this unit ---- */

//@ func_00114ED0 0x114ED0
void func_00114ED0(void)
{
    volatile int i;

    for (i = 0; i < 0x100000; i++) {
    }
}

//@ func_00114F20 0x114F20
static void func_00114F20(u16 v)
{
    D_0035DE70[3] = v;
    D_0035DE70[1] = v;
    func_0010DC10(1, D_0035DE70, 0, 2);
}

//@ func_00114F60 0x114f60
static u16 func_00114F60(T114Ramp *r)
{
    if (++r->i >= r->n) {
        r->n = 0;
        return r->to;
    }
    return r->from + r->i * (r->to - r->from) / r->n;
}

//@ func_00114FC0 0x114fc0
static u16 func_00114FC0(int v, u16 n)
{
    u16 old = D_0039C41C;
    u16 k = v & 0x7FFF;

    D_0039C448.n = n;
    D_0039C448.i = 0;
    if (n == 0) {
        func_00114F20(k);
        D_0039C41C = k;
    } else {
        D_0039C448.to = k;
        D_0039C448.from = old;
    }
    return old;
}

//@ func_00115020 0x115020
void func_00115020(int v)
{
    func_00114FC0(v, 0);
}

//@ func_00115040 0x115040
void func_00115040(int m)
{
    T114Rev r;

    r.core = 0;
    r.mode = 0x102;
    r.delay = 0x1E;
    r.feedback = 5;
    switch (m) {
    case 0:
        r.depth_L = 0x4FF;
        r.depth_R = 0x4FF;
        break;
    case 1:
        r.depth_L = 0x9FF;
        r.depth_R = 0x9FF;
        break;
    default:
        r.depth_L = 0x27FF;
        r.depth_R = 0x27FF;
        break;
    }
    func_0010DE00(1, &r);
    r.core = 1;
    r.mode = 0x100;
    r.depth_L = 0;
    r.depth_R = 0;
    func_0010DE00(1, &r);
}

//@ func_001150E0 0x1150e0
u8 func_001150E0(int m)
{
    u8 old = D_0039C418;
    int k;

    D_0039C418 = m;
    func_0010C750(1, m == 0);
    switch (m) {
    case 0:
        k = 2;
        break;
    case 1:
        k = 1;
        break;
    default:
        k = 0;
        break;
    }
    func_0010D990(1, k);
    return old;
}

//@ func_00115160 0x115160
int func_00115160(void)
{
    return D_0039C418;
}

//@ func_00115170 0x115170
static void func_00115170(void)
{
    func_00117530();
    func_00115630();
}

//@ func_001151A0 0x1151A0
static void func_001151A0(int on)
{
    if (on) {
        func_001175B0(3);
        func_001159B0(3);
    } else {
        func_001175B0(0);
        func_001159B0(0);
    }
}

//@ func_001151E0 0x1151e0
void func_001151E0(void)
{
    u16 v;
    u16 w;
    int i;
    T114Ramp *r;

    if (D_0039C450.n) {
        v = func_00114F60(&D_0039C450);
    } else {
        v = D_0039C420;
    }
    w = v;
    if (D_0039C440) {
        if (--D_0039C43C) {
            w = (u32)(v * D_0039C43C) / D_0039C440;
        } else {
            D_0039C440 = 0;
            w = 0;
            func_00115770();
        }
    }
    if (v != D_0039C420 || v != w) {
        D_0039C420 = v;
        func_00115960(w);
    }
    for (i = 0, r = D_00470360; i < 16; i++, r++) {
        if (r->n) {
            u16 x = func_00114F60(r);

            if (x != D_0039C424) {
                D_0039C424 = x;
                func_00117C70(i, (u8)(x * 127 / 0x3FFF));
            }
        }
    }
    if (D_0039C448.n) {
        u16 x = func_00114F60(&D_0039C448);

        if (x != D_0039C41C) {
            D_0039C41C = x;
            func_00114F20(x);
        }
    }
    func_001175B0(3);
    func_001159B0(0);
}

//@ func_00115360 0x115360
int func_00115360(int a, int b)
{
    int r;
    int i;

    func_00116100();
    func_00116040(0);
    if (D_0039C434 == 0) {
        int m[2];
        m[1] = 0xC00001;
        m[0] = 0;
        m[0] |= 0x100000;
        m[0] |= 0x200000;
        m[0] |= 0x400000;
        m[0] |= 0x800000;
        if ((r = func_0010FDE8(1, m)) < 0) {
            goto end;
        }
        D_0035DEEC[0] = D_0035DEF4[0] = m[0] ^ 0xFFFFFF;
        D_0035DEFC[0] = D_0035DF04[0] = m[1] ^ 0xFFFFFF;
        func_00117F30(a);
        func_00118160(b);
        if ((r = func_0010C1A0(1, 0x5010, 1, 0xA1)) < 0) {
            goto end;
        }
        if ((r = func_0010C2A0(1, 2, 1, 0x16, 0x17, 0, 0)) < 0) {
            goto end;
        }
        if ((r = func_0010DC10(1, D_0035DE80, 0, 0x1C)) < 0) {
            goto end;
        }
        func_00115040(0);
        func_00117F60();
        func_001181A0();
        D_0039C434 = 1;
    } else {
        func_00115170();
        func_0010C520(1);
        func_00117C30();
        func_001175B0(1);
    }
    func_00115BD0(0);
    D_0039C428 = 0;
    D_0039C424 = 0;
    D_0039C420 = 0;
    D_0039C450.n = 0;
    D_0039C448.n = 0;
    for (i = 0; i < 16; i++) {
        D_00470360[i].n = 0;
    }
    D_0039C440 = 0;
    func_001150E0(1);
    func_00115860(0x1F72);
    func_001179B0(0x3FFF);
    func_001151A0(1);
    func_00118000(0x2CDC);
    func_00117330(0x3FFF);
    func_00115020(0x3FFF);
    r = 0;
end:
    return r;
}

/* starts the sound stream system once: its semaphore, the SPU2 driver, the CD read thread */
//@ func_00115580 0x115580
int func_00115580(void)
{
    T114Sema s;
    int r;

    if (D_0039C438 == 0) {
        s.max_count = 1;
        s.init_count = 1;
        s.option = 0;
        D_0039C430 = CreateSema(&s);
        r = func_0010D440(0);
        func_00114ED0();
        if (r < 0) {
            DeleteSema(D_0039C430);
            return -1;
        }
        func_00115020(0);
        func_00114ED0();
        while (!func_0011AC90(2)) {
        }
        func_001168E0();
        /* declared const for the load above (a function-local static in the original) */
        *(int *)&D_0039C438 = 1;
    }
    return 0;
}

//@ func_00115630 0x115630
static void func_00115630(void)
{
    WaitSema(D_0039C430);
    D_004703E0.flags = 0;
    SignalSema(D_0039C430);
}

//@ func_00115660 0x115660
static void func_00115660(void)
{
    int r;

    WaitSema(D_0039C430);
    if (D_004703E0.flags & 2) {
        SignalSema(D_0039C430);
        r = func_0010C520(3);
        WaitSema(D_0039C430);
        if (r >= 0) {
            D_0039C458 = 0;
            D_004703E0.flags &= ~2;
        }
    }
    SignalSema(D_0039C430);
}

//@ func_001156E0 0x1156e0
void func_001156E0(int a, int b, int c)
{
    WaitSema(D_0039C430);
    D_0039C440 = 0;
    D_004703E0.flags = (D_004703E0.flags & ~0x36) | 1;
    D_004703E0.f4 = a;
    D_004703E0.fC = b;
    D_004703E0.f8 = 0;
    D_004703E0.f10 = c;
    SignalSema(D_0039C430);
    func_00115860(D_0039C420);
}

//@ func_00115770 0x115770
static void func_00115770(void)
{
    WaitSema(D_0039C430);
    D_004703E0.flags = (D_004703E0.flags & ~0x31) | 2;
    SignalSema(D_0039C430);
}

//@ func_001157B0 0x1157B0
void func_001157B0(u16 n)
{
    if (n == 0) {
        func_00115770();
    }
    D_0039C43C = n;
    D_0039C440 = n;
}

//@ func_001157F0 0x1157F0
u16 func_001157F0(void)
{
    if (D_0039C440) {
        return D_0039C43C;
    }
    return 0;
}

//@ func_00115810 0x115810
void func_00115810(int v, u16 n)
{
    D_0039C450.n = n;
    D_0039C450.i = 0;
    if (n == 0) {
        D_0039C420 = v & 0x7FFF;
        func_00115960(v & 0x7FFF);
    } else {
        D_0039C450.from = D_0039C420;
        D_0039C450.to = v & 0x7FFF;
    }
}

//@ func_00115860 0x115860
static void func_00115860(int v)
{
    func_00115810(v, 0);
}

//@ func_00115880 0x115880
int func_00115880(int a)
{
    int r = 0;

    if (a) {
        func_0010C880(1);
    }
    WaitSema(D_0039C430);
    if (D_004703E0.flags & 1) {
        r |= 0x80;
    }
    SignalSema(D_0039C430);
    if (func_0010C8E8() & 1) {
        r |= 1;
    }
    if (func_0010C8E8() & 4) {
        r |= 2;
    }
    return r;
}

//@ func_00115910 0x115910
static void func_00115910(void)
{
    if (D_0039C450.n) {
        D_0039C450.n = 0;
        D_0039C420 = D_0039C450.to;
    }
    if (D_0039C440) {
        D_0039C440 = 0;
    }
    func_00115630();
    func_0010C520(1);
    D_0039C458 = 0;
}

//@ func_00115960 0x115960
static void func_00115960(int v)
{
    WaitSema(D_0039C430);
    D_004703E0.flags |= 8;
    D_004703E0.vol = v;
    SignalSema(D_0039C430);
}

//@ func_001159B0 0x1159b0
static void func_001159B0(int k)
{
    WaitSema(D_0039C430);
    if (D_0039C458 && !func_00116040(1) && !(func_0010C8E8() & 1) && !(D_004703E0.flags & 3)) {
        D_004703E0.flags |= 1;
    }
    if (D_004703E0.flags) {
        if ((D_004703E0.flags & 8) && !(D_004703E0.flags & 3)) {
            if (func_0010C6A8(k, D_004703E0.vol, -1, -1)) {
                goto end;
            }
            if (D_004703E0.flags &= ~8) {
                func_0010C140(1);
            }
        }
        if (!func_00116040(1)) {
            if (D_004703E0.flags & 2) {
                if (func_0010C520(k)) {
                    goto end;
                }
                D_0039C458 = 0;
                D_004703E0.flags &= ~2;
            }
            if (D_004703E0.flags & 1) {
                int a, b, c;

                if (D_004703E0.flags & 8) {
                    c = -1;
                    b = c;
                    a = D_004703E0.vol;
                } else {
                    c = -1;
                    b = c;
                    a = c;
                }
                if (func_0010C410(k, D_004703E0.f4, D_004703E0.fC, D_004703E0.f10, a, b, c,
                                  D_004703E0.f8)) {
                    goto end;
                }
                D_004703E0.flags &= ~0xD;
                D_0039C458 = ~D_004703E0.f10 == 0;
            }
        }
        if (D_004703E0.flags & 4) {
            if (func_0010C628(k, D_004703E0.f10)) {
                goto end;
            }
            D_004703E0.flags &= ~4;
        }
    }
end:
    SignalSema(D_0039C430);
}

//@ func_00115BD0 0x115BD0
static void func_00115BD0(int v)
{
    D_0039C458 = v;
}

//@ func_00115BE0 0x115BE0
static int func_00115BE0(void)
{
    if ((func_0010C880(1) & 0x41) == 1) {
        func_0010C7D0(1);
        return 1;
    }
    return 0;
}

//@ func_00115C20 0x115C20
static void func_00115C20(int on)
{
    if (on && (func_0010C880(1) & 0x41) == 0x41) {
        func_0010C828(1);
    }
}

/* writes the CD path of a file name to out: "\\NAME;1", in upper case, '/' as '\\', a '/' or '.'
   before the first other character dropped */
//@ func_00115C60 0x115c60
void func_00115C60(char *out, u8 *in)
{
    u8 *const src = in;
    char buf[0x60];
    int i;
    int n;
    u8 *q;
    int f;
    char *p;

    i = 0;
    n = 0;
    q = src;
    f = 0;
    p = buf;
    for (; i < 0x5D; i++, q++) {
        int c = *q;
        u8 d;

        if (c == 0) {
            buf[n] = c;
            break;
        }
        d = c;
        if (d == '/') {
            if (!f) {
                continue;
            }
            *p = '\\';
        } else if (d == '.') {
            if (!f) {
                continue;
            }
            *p = '.';
        } else {
            *p = func_00121310(d);
        }
        f = 1;
        p++;
        n++;
    }
    func_00120820((u8 *)out, "\\%s;1", buf);
}

//@ func_00115D60 0x115d60
int func_00115D60(void *fp, char *name, int c)
{
    char path[0x60];
    u32 n;
    int r;

    func_00115C60(path, (u8 *)name);
    for (n = 5; n; n--) {
        r = func_00119810(fp, path, c != 0);
        if (r) {
            break;
        }
        func_0011A538(0);
        while (!func_0011AA90()) {
        }
        func_00119D20(0);
    }
    return r;
}

//@ func_00115E10 0x115E10
int func_00115E10(void *fp, char *name, int c)
{
    int m;
    int r;

    func_00116040(0);
    m = func_00115BE0();
    r = func_00115D60(fp, name, c);
    func_00115C20(m);
    return r;
}

//@ func_00115E80 0x115e80
int func_00115E80(char *name)
{
    char buf[0x60];
    int fd;
    int size;
    int m;

    func_00116040(0);
    m = func_00115BE0();
    func_00120C98(buf, "cdrom0:");
    func_00120A20(buf, name);
    fd = sceOpen(buf, 1);
    if (fd < 0) {
        size = -1;
    } else {
        size = sceLseek(fd, 0, 2);
        sceClose(fd);
    }
    func_00115C20(m);
    return size;
}

//@ func_00115F30 0x115F30
static int func_00115F30(int n)
{
    D_00470400.n = n;
    D_00470400.f820 = 0;
    D_00470400.busy = 1;
    D_00470400.stop = 0;
    D_00470400.reading = 0;
    WakeupThread(D_00470400.thread);
    return 1;
}

//@ func_00115F80 0x115F80
int func_00115F80(T114Req *p)
{
    u32 i;

    if (func_00116040(1)) {
        return 0;
    }
    for (i = 0; i < 0xFF; i++, p++) {
        if (p->lsn == -1 || p->n == -1 || p->f8 == -1 || p->fC == -1) {
            break;
        }
        D_00470400.req[i].lsn = p->lsn;
        D_00470400.req[i].n = p->n;
        D_00470400.req[i].f8 = p->f8;
        D_00470400.req[i].fC = p->fC;
    }
    return func_00115F30(i);
}

//@ func_00116030 0x116030
int func_00116030(void)
{
    return D_00470400.f824;
}

//@ func_00116040 0x116040
int func_00116040(int mode)
{
    int r = 0;

    mode &= 1;
    if (mode) {
        if (PollSema(D_00470400.sema) == -1) {
            return 1;
        }
    } else {
        WaitSema(D_00470400.sema);
    }
    if (D_00470400.busy) {
        if (mode) {
            if (PollSema(D_00470400.sema_done) == -1) {
                r = 1;
                goto end;
            }
        } else {
            WaitSema(D_00470400.sema_done);
        }
        D_00470400.busy = 0;
    }
end:
    SignalSema(D_00470400.sema);
    return r;
}

//@ func_00116100 0x116100
void func_00116100(void)
{
    if (func_00116040(1)) {
        if (!D_00470400.stop && D_00470400.reading) {
            func_0011ABD8();
        }
        D_00470400.stop = 1;
    }
}

//@ func_00116160 0x116160
static void func_00116160(u8 *m)
{
    if (m) {
        *(T114RMode *)D_00471C28 = *(T114RMode *)m;
    } else {
        D_00471C28[0] = 0;
        D_00471C28[1] = 1;
        D_00471C28[2] = 0;
    }
}

//@ func_001161C0 0x1161c0
static int func_001161C0(int fd, int x, int lsn, int n, u32 buf)
{
    void *p = (void *)(buf & ~3);

    if (buf & 1) {
        if (func_0010BA90(1, x, lsn, p, n) < 0) {
            return -1;
        }
    } else {
        if (sceLseek(fd, lsn << 11, 0) != lsn << 11) {
            return -1;
        }
        if (sceRead(fd, p, n << 11) < (n << 11) - 0x7FF) {
            return -1;
        }
    }
    return 1;
}

//@ func_00116280 0x116280
static int func_00116280(int base, int off, int n, u32 buf)
{
    void *p = (void *)(buf & ~3);
    int lsn;
    int r;

    while (func_0011A538(1) != 2) {
        if (D_00470400.stop) {
            return -2;
        }
    }
    lsn = off + base;
    D_00470400.reading = 1;
    if (buf & 1) {
        r = func_0011A938(lsn, n, p, D_00471C28);
    } else {
        r = func_0011A758(lsn, n, p, D_00471C28);
    }
    if (r) {
        func_00119D20(0);
    }
    D_00470400.reading = 0;
    if (D_00470400.stop) {
        return -2;
    }
    if (!r) {
        return -1;
    }
    switch (func_0011AB40()) {
    case 0:
        return 1;
    case 1:
        return -2;
    case 0x31:
        return -1;
    default:
        return -1;
    }
}

//@ func_001163F0 0x1163F0
int func_001163F0(int fd, u32 lsn, int x, int n, u32 buf)
{
    if (D_00470400.stop) {
        return -2;
    }
    if (lsn & 0x80000000) {
        return func_001161C0(fd, lsn, x, n, buf);
    }
    return func_00116280(lsn, x, n, buf);
}

//@ func_00116450 0x116450
int func_00116450(u32 a, int b, int c, u32 d)
{
    int r = 1;
    u32 m = d & 0x7FFFFFFE;

    if (d & 1) {
        if (a & 0x80000000) {
            if (func_0010BA90(r, a, b, (void *)m, c) < 0) {
                r = -1;
            }
            return r;
        }
        return func_00116280(a, b, c, d);
    }
    return r;
}

//@ func_001164E0 0x1164E0
static int func_001164E0(int a, int b, int c, int d)
{
    int r = func_0010BB68(1, a, b, c, d);

    if (r < 0) {
        if (r == -4) {
            return -1;
        }
        return -3;
    }
    return 1;
}

//@ func_00116540 0x116540
int func_00116540(int a, int b, int c, u32 d)
{
    u32 m = d & ~2;

    func_00117540();
    func_001175B0(1);
    while (func_001164E0(a, b, m, c) == -1) {
    }
    return 1;
}

//@ func_001165C0 0x1165C0
int func_001165C0(void)
{
    func_00115660();
    func_0010C880(1);
    if ((func_0010C8E8() & 1) && func_0010C920(0, 0) < 0x1E) {
        if ((func_0010C8E8() & 0x41) == 0x41) {
            func_0010C828(1);
        }
        while (!!(func_0010C8E8() & 1) && func_0010C920(0, 0) < 0x5F) {
            if (D_00470400.stop) {
                return 0;
            }
            func_00115660();
        }
    }
    if ((func_0010C8E8() & 0x41) == 1) {
        func_0010C7D0(1);
    }
    return 1;
}

/* the CD read thread: sleeps, runs the queued read requests (a sector number or a file name) in
   chunks, then spins the drive down and signals the done semaphore */
//@ func_001166C0 0x1166c0
void func_001166C0(T114Cd *arg)
{
    /* declared in the order of their registers, fp down to s0 */
    T114CdFile f;
    u32 last;
    int i;
    u32 lsn;
    u32 off;
    u32 n;
    u32 buf;
    T114Cd *const d = arg;
    u8 *p;
    u32 k;
    int r;

    for (;;) {
        SleepThread();
        last = 0;
        lsn = 0;
        for (i = 0; i < d->n; i++) {
            off = d->req[i].n;
            n = d->req[i].f8;
            buf = d->req[i].fC;
            if (!(d->req[i].lsn & 0x80000000)) {
                lsn = d->req[i].lsn;
            } else if (d->req[i].lsn != last) {
                p = (u8 *)((T114Name *)&d->req[i].lsn)->addr;
                last = d->req[i].lsn;
                while (*p++ != ':') {
                }
                for (;;) {
                    if (func_00115D60(&f, (char *)p, 0)) {
                        break;
                    }
                }
                lsn = f.lsn;
            }
            do {
                if (!func_001165C0()) {
                    r = -2;
                    break;
                }
                if (buf & 0x80000000) {
                    r = func_00116450(lsn, off, n, buf);
                } else if ((buf & 2) && !(buf & 1)) {
                    r = func_00116540(lsn, off, n, buf);
                } else {
                    k = n;
                    if (k > 0x400) {
                        k = 0x400;
                    }
                    r = func_001163F0(-1, lsn, off, k, buf);
                    if (r == 1) {
                        n -= k;
                        off += k;
                        buf += k << 11;
                        if (n) {
                            r = -1;
                        }
                    }
                }
            } while (r == -1);
            if (r == -2) {
                break;
            }
            func_00132120();
            d->f820++;
            func_00132170();
        }
        if ((func_0010C880(1) & 0x41) == 0x41) {
            func_0010C828(1);
        }
        SignalSema(d->sema_done);
    }
}

//@ func_001168E0 0x1168e0
void func_001168E0(void)
{
    T114Sema s;
    T114Thread t;

    s.max_count = 1;
    s.init_count = 0;
    s.option = 0;
    D_00470400.sema_done = CreateSema(&s);
    s.option = 0;
    s.max_count = 1;
    s.init_count = 1;
    D_00470400.sema = CreateSema(&s);
    s.option = 0;
    s.max_count = 1;
    s.init_count = 1;
    D_00470400.pad80C = CreateSema(&s);
    D_00470400.busy = 0;
    D_00470400.f820 = 0;
    func_00116160(NULL);
    D_00470400.f824 = 0;
    t.option = 0;
    t.func = func_001166C0;
    t.stack = &D_00470400;
    t.stack_size = 0x800;
    t.initial_priority = 5;
    t.gp_reg = &_gp;
    D_00470400.thread = CreateThread(&t);
    func_001291A0(D_00470400.thread, &D_00470400);
}

/* the movie player's draw step: the frame registers of the two draw environments go into the GS
   packet, the packet is sent, then the buffer's draw environment is set */
//@ func_001169D0 0x1169d0
void func_001169D0(void)
{
    D_0035DF60[5].frame = D_00471C30.draw0.frame1;
    D_0035DF60[10].frame = D_00471C30.draw1.frame1;
    FlushCache(0);
    func_00126800(0);
    func_0011B990(D_0039C3E0, 1, 0);
    func_0011B758(D_0039C3E0, D_0035DF60, 0xF);
    sceGsSyncPath(0, 0);
    func_00126420(D_0035D6F8.f58 ? (void *)D_00471C30.giftag1 : (void *)D_00471C30.giftag0);
    sceGsSyncPath(0, 0);
}

/* an 8-byte display register of context k, copied as words */
static inline void T114CopyReg(u32 *d, u32 *s)
{
    int i;

    for (i = 0; i < 2; i++) {
        d[i] = s[i];
    }
}

/* the movie player's buffer swap: shows buffer k one line lower and one line shorter (DISPFB1's
   DBY + 1, DISPLAY1's DH - 1) */
//@ func_00116C10 0x116c10
void func_00116C10(int k)
{
    T114DispFb fb;
    T114Display dp;

    *(volatile int *)0x10000800 = 0;
    func_001267A0(&D_00471C30, k);
    T114CopyReg((u32 *)&fb, (u32 *)((T114DispEnv *)&D_00471C30.disp[0].dispfb + k));
    fb.DBY = fb.DBY + 1;
    T114CopyReg((u32 *)&dp, (u32 *)((T114DispEnv *)&D_00471C30.disp[0].display + k));
    dp.DH = dp.DH - 1;
    *(volatile u64 *)0x12000070 = *(u64 *)&fb;
    *(volatile u64 *)0x12000080 = *(u64 *)&dp;
}

//@ func_00116CF0 0x116CF0
void func_00116CF0(int a)
{
    if (D_0039C460) {
        D_0039C460(a + 1);
    }
}

//@ func_00116D20 0x116D20
void func_00116D20(void)
{
    func_0010C6A8(1, D_0039C42C, 0x3FFF, 0);
    sceGsSyncPath(0, 0);
    func_00126800(0);
    func_001169D0();
    func_001267A0(&D_00471C30, 0);
    sceGsSyncPath(0, 0);
}

//@ func_00116D80 0x116D80
void func_00116D80(void)
{
    func_0010C6A8(1, D_0039C420, 0x3FFF, 0);
    func_00126800(0);
    func_001169D0();
}

//@ func_00116DC0 0x116DC0
void func_00116DC0(T114Pic *p)
{
    D_00471E60 = *p;
    if (p->f4 != 0x1C) {
        p->f1C = 0x18;
        D_00471E60.f1C = 0x18;
    }
}

//@ func_00116E50 0x116E50
int func_00116E50(void)
{
    if (D_0039C464) {
        if (D_0039C45C == 0) {
            func_001038F0();
            D_0039C45C = 2;
        }
        return D_0039C464();
    }
    return 0;
}

//@ func_00116EB0 0x116eb0
int func_00116EB0(void)
{
    if (D_0039C45C) {
        (*(volatile int *)&D_0039C45C)--;
    }
    return -1;
}

//@ func_00116ED0 0x116ED0
void func_00116ED0(T114Mv *m)
{
    func_0011EEF0(m->spr, (void *)0x70000000, 0x4000);
    m->ret = func_00107928(m->a, m->b, 0, m->c);
    func_0011EEF0((void *)0x70000000, m->spr, 0x4000);
    WakeupThread(m->thread);
    ExitThread();
}

//@ func_00116F40 0x116F40
static int func_00116F40(int base, int *q)
{
    T114Mv *m = D_0039C468;
    T114Thread t;
    int id;

    m->thread = GetThreadId();
    m->a = base + q[0];
    m->b = q[1];
    m->c = 0;
    t.func = func_00116ED0;
    t.stack_size = 0x1000;
    t.initial_priority = 2;
    t.gp_reg = &_gp;
    t.stack = m;
    t.option = 0;
    id = CreateThread(&t);
    func_001291A0(id, m);
    SleepThread();
    TerminateThread(id);
    DeleteThread(id);
    return m->ret;
}

//@ func_00117000 0x117000
static void func_00117000(int a, int b)
{
    D_0035D6F8.w = 0x280;
    D_0035D6F8.h = 0x1C0;
    D_0035D6F8.f8 = 0x1180;
    D_0035D6F8.fC = 0;
    D_0035D6F8.f10 = 0xA;
    D_0035D6F8.f14 = 0x280;
    D_0035D6F8.f18 = 0x1C0;
    D_0035D6F8.f1C = 0;
    D_0035D6F8.f1D = 5;
    D_0035D6F8.f1E = 2;
    D_0035D6F8.f1F = 2;
    D_0035D6F8.f20 = 1.0f;
    D_0035D6F8.f24 = func_00116D20;
    D_0035D6F8.f28 = func_00116D80;
    D_0035D6F8.f2C = func_00116DC0;
    D_0035D6F8.f30 = func_00116E50;
    D_0035D6F8.f34 = func_00116CF0;
    D_0035D6F8.f38 = func_00116C10;
    D_0035D6F8.alloc = func_00102D80;
    D_0035D6F8.free = func_00102E90;
    D_0035D6F8.f44 = 0;
    D_0035D6F8.f4C = a;
    D_0035D6F8.f50 = b ? a : -1;
    D_0035D6F8.f54 = 0x514;
}

//@ func_00117140 0x117140
static void func_00117140(int on)
{
    if (on) {
        func_00116040(0);
        func_00115910();
        func_0010C248(1);
        func_0010C1A0(1, 0x5010, 1, 0x32);
    } else {
        func_0010C248(1);
        func_0010C1A0(1, 0x5010, 1, 0xA1);
    }
}

//@ func_001171B0 0x1171b0
int func_001171B0(int a, int b, int *q, int d, int (*e)(void), void (*f)(int))
{
    int r;
    int h;
    int on;
    int k;
    int n;

    func_00117140(1);
    if (d) {
        k = func_001079D8();
    }
    D_0039C468 = func_00102D80(0x40, 0x5014);
    if (D_0039C468 == NULL) {
        r = -1;
    } else {
        D_0039C464 = e;
        D_0039C460 = f;
        D_0039C45C = 0;
        h = func_0010B548(func_00116EB0, 0);
        on = func_00128BA8(2);
        func_00117000(b, d);
        r = func_00116F40(a, q);
        if (on) {
            func_00128B40(2);
        }
        func_0010B618(h);
        func_00102E90(D_0039C468);
    }
    if (d) {
        k = func_00107A20();
    }
    func_00117140(0);
    if (d) {
        for (n = k * 60 / 1000; n > 0; n--) {
            func_00126800(0);
        }
    }
    return r;
}

//@ func_00117330 0x117330
static u16 func_00117330(u16 v)
{
    u16 old = D_0039C42C;

    D_0039C42C = v;
    return old;
}

//@ func_00117340 0x117340
void func_00117340(void)
{
    int i;

    func_00125978(1, 1, 2, 0);
    func_00125B08()->sceGsFFMode = 0;
    func_00126508(&D_00471C30, 0, 0x280, 0x1C0, 0, 0x3A, 1);
    D_00471C30.disp[0].dispfb.FBP = 0;
    D_00471C30.disp[1].dispfb.FBP = 0x8C;
    D_00471C30.draw0.frame1.FBP = 0x8C;
    D_00471C30.draw1.frame1.FBP = 0;
    D_00471C30.draw0.zbuf1.ZBP = 0x118;
    D_00471C30.draw1.zbuf1.ZBP = 0x118;
    func_00100DE0(&D_00471C30);
    for (i = 0; i < 2; i++) {
        D_00471C30.disp[i].pmode.EN1 = 1;
        D_00471C30.disp[i].pmode.EN2 = 1;
        D_00471C30.disp[i].pmode.MMOD = 1;
        D_00471C30.disp[i].pmode.SLBG = 0;
        D_00471C30.disp[i].pmode.ALP = 0x80;
    }
    FlushCache(0);
}

//@ func_00117530 0x117530
static void func_00117530(void)
{
    D_0039C470 = 0;
}

//@ func_00117540 0x117540
static void func_00117540(void)
{
    int n;

    SND_LOCK();
    n = func_0010FAA8(&D_00471E80[D_0039C470]);
    if (n > 0) {
        D_0039C470 += n;
    }
    SignalSema(D_0039C430);
}

//@ func_001175B0 0x1175B0
static void func_001175B0(int k)
{
    WaitSema(D_0039C430);
    if (D_0039C470) {
        if (func_0010DEA8(k, D_0039C470, D_00471E80) != -1) {
            D_0039C470 = 0;
        }
    }
    SignalSema(D_0039C430);
}

//@ func_00117610 0x117610
void func_00117610(int a, int b, int c, int d, int e, int f, int g)
{
    int n;

    SND_LOCK();
    n = func_0010E3C8(&D_00471E80[D_0039C470], a, b, c, d, e, f, g);
    if (n > 0) {
        D_0039C470 += n;
    }
    SignalSema(D_0039C430);
}

//@ func_001176F0 0x1176F0
void func_001176F0(int a, int b, int c, int d)
{
    int n;

    SND_LOCK();
    n = func_0010F598(&D_00471E80[D_0039C470], a, b, c, d);
    if (n > 0) {
        D_0039C470 += n;
    }
    SignalSema(D_0039C430);
}

//@ func_001177A0 0x1177A0
void func_001177A0(int a, int b, int c, int d, int e, int f, int g)
{
    int n;

    SND_LOCK();
    n = func_0010DFF0(&D_00471E80[D_0039C470], a, b, c, d, e, f, g);
    if (n > 0) {
        D_0039C470 += n;
    }
    SignalSema(D_0039C430);
}

//@ func_00117880 0x117880
u16 func_00117880(int i, int v, u16 n)
{
    u16 old = D_0039C424;
    int j;

    D_00470360[i].n = n;
    D_00470360[i].i = 0;
    if (n == 0) {
        func_00117C70(i, (u8)(v * 127 / 16383));
        D_0039C424 = v;
    } else if (i >= 16) {
        for (j = 0; j < 16; j++) {
            D_00470360[j].from = old;
            D_00470360[j].to = v;
        }
    } else {
        D_00470360[i].from = old;
        D_00470360[i].to = v;
    }
    return old;
}

//@ func_001179B0 0x1179B0
void func_001179B0(int v)
{
    func_00117880(16, v, 0);
}

//@ func_001179E0 0x1179e0
void func_001179E0(int i, int j)
{
    SeBank *s = D_00472280[i].slot[j];
    u8 v;
    int n;

    if (s) {
        if (func_00110568(1, D_0039C46C + s->f04, i, j, s->spu) >= 0) {
            v = D_0039C424 * 127 / 16383;
            SND_LOCK();
            n = func_0010F9F8(&D_00471E80[D_0039C470], i, v & 0xFF);
            if (n > 0) {
                D_0039C470 += n;
                D_00472280[i].vol = v;
            }
            SignalSema(D_0039C430);
        }
    }
}

//@ func_00117B10 0x117B10
static void func_00117B10(int i, int v)
{
    int n;

    if (i >= 16) {
        for (i = 0; i < 16; i++) {
            SND_LOCK();
            n = func_0010F958(&D_00471E80[D_0039C470], i, v);
            if (n > 0) {
                D_0039C470 += n;
            }
            SignalSema(D_0039C430);
        }
    } else {
        SND_LOCK();
        n = func_0010F958(&D_00471E80[D_0039C470], i, v);
        if (n > 0) {
            D_0039C470 += n;
        }
        SignalSema(D_0039C430);
    }
}

//@ func_00117C30 0x117C30
void func_00117C30(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        func_00117B10(i, 15);
    }
}

//@ func_00117C70 0x117c70
static void func_00117C70(int i, int v)
{
    T114SeLib *p;

    int n;

    if (i >= 16) {
        p = D_00472280;

        for (i = 0; i < 16; i++, p++) {
            SND_LOCK();
            n = func_0010F9F8(&D_00471E80[D_0039C470], i, v & 0xFF);
            if (n > 0) {
                p->vol = v;
                D_0039C470 += n;
            }
            SignalSema(D_0039C430);
        }
    } else {
        SND_LOCK();
        n = func_0010F9F8(&D_00471E80[D_0039C470], i, v & 0xFF);
        if (n > 0) {
            D_0039C470 += n;
            D_00472280[i].vol = v;
        }
        SignalSema(D_0039C430);
    }
}

//@ func_00117DD0 0x117DD0
void func_00117DD0(int i, int v)
{
    func_0010FBF0(1, i, v);
    D_00472280[i].f2 = v;
}

//@ func_00117E20 0x117E20
void func_00117E20(int i, int v)
{
    func_0010FB48(1, i, v);
    D_00472280[i].f1 = v;
}

//@ func_00117E70 0x117E70
void func_00117E70(int i, int j)
{
    T114SeLib *p = &D_00472280[i];

    if (p->slot[j]) {
        p->slot[j] = NULL;
        p->n--;
    }
}

//@ func_00117EB0 0x117eb0
int func_00117EB0(int i, SeBank *s)
{
    T114SeLib *p = &D_00472280[i];
    int j;

    if (p->n >= 15) {
        return 15;
    }
    p->n++;
    for (j = 0; j < 15; j++) {
        if (p->slot[j] == NULL) {
            p->slot[j] = s;
            break;
        }
    }
    return j;
}

//@ func_00117F20 0x117F20
int func_00117F20(void)
{
    return D_0039C46C;
}

//@ func_00117F30 0x117F30
static void func_00117F30(int a)
{
    if (a) {
        D_0039C46C = func_00130398();
    }
}

//@ func_00117F60 0x117f60
static void func_00117F60(void)
{
    int i;
    T114SeLib *p;
    int j;

    for (i = 0, p = D_00472280; i < 16; i++, p++) {
        p->n = 0;
        func_00117E20(i, 0);
        func_00117DD0(i, 0);
        func_00117C70(i, 0x7F);
        for (j = 0; j < 15; j++) {
            p->slot[j] = NULL;
        }
    }
    func_001175B0(1);
}

//@ func_00118000 0x118000
u16 func_00118000(u16 v)
{
    u16 old = D_0039C428;

    D_0039C428 = v;
    return old;
}
