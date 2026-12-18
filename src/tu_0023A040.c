/* tu_0023A040: written from scratch as a staging file (batch 258). The file map's row
   tu_0023A040_memcard (0x23A040-0x23AA00, 28 functions), between src/tu_00236970.c and
   src/DistantView.c. Boundary: docs/notes/batch258.md, "Unit boundary: tu_0023A040".

   The memory-card layer under saveload.c: one command at a time on port 0 (Sony's libmc,
   the gcc library row libmc_001415C8 - the callees are declared with the SDK's names in
   comments). saveload.c sets the command (func_0023A8B0), its file / buffer / seek
   arguments (func_0023A940 / 0x23A8C0 / 0x23A900) and starts it (func_0023A890); every
   frame func_0023A810 issues it (func_0023A4B0, state 0) or polls sceMcSync
   (func_0023A400, state 1) and hands the result to the command's handler
   (D_0037C4C0[cmd], func_0023A0F0 .. func_0023A2B0).

   Data used:
     .rodata 0x37C4C0-0x37C518  the handler table D_0037C4C0 (C), func_0023A4B0's jump
                                table jtbl_0037C4F0 (C), "" D_0037C510 (C, func_0023A710)
     .bss    0x5990E0-0x599380  the state D_005990E0 (McState), the open file
                                D_00599180 (McFile), the card info D_00599220 (McInfo),
                                the directory table D_00599240 (5 entries) - extern */

#include "common.h"
#include "types.h"          /* func_00120C98 (string copy) */
#include "tu_0023A040.h"

/* ---- types ---- */

/* the command state, D_005990E0 */
typedef struct {
    int state;              /* 0x00 -1 idle / done, 0 issue, 1 wait for sceMcSync, 2 failed */
    int cmd;                /* 0x04 MC_* (index of D_0037C4C0) */
    int port;               /* 0x08 */
    int retry;              /* 0x0C failed issues of the command */
    int retry2;             /* 0x10 failed getinfo results */
    char name[0x80];        /* 0x14 directory name (mkdir / getdir) */
} McState;

/* the open file, D_00599180[port] (0x98) */
typedef struct {
    int mode;               /* 0x00 open mode */
    int whence;             /* 0x04 seek mode */
    int fd;                 /* 0x08 */
    int offset;             /* 0x0C seek offset */
    int size;               /* 0x10 read / write size */
    void *buf;              /* 0x14 read / write buffer */
    char name[0x80];        /* 0x18 file name */
} McFile;

/* the card info, D_00599220[port] (0x14) */
typedef struct {
    u32 flags;              /* 0x00 */
    int type;               /* 0x04 sceMcGetInfo type */
    int free;               /* 0x08 sceMcGetInfo free clusters */
    int count;              /* 0x0C sceMcGetDir entries */
    int sel;                /* 0x10 selected entry (0..4) */
} McInfo;

/* a sceMcTblGetDir entry (0x40) */
typedef struct {
    u8 pad00[0x20];
    char name[0x20];        /* 0x20 EntryName */
} McDirEnt;

enum { MC_GETINFO, MC_OPEN, MC_CLOSE, MC_SEEK, MC_READ, MC_WRITE, MC_FLUSH, MC_MKDIR,
       MC_GETDIR, MC_FORMAT };

/* the getinfo results that leave the flags alone (four bands of ten codes) */
#define MC_ERR1(r) ((r) >= -19 && (r) <= -11)
#define MC_ERR2(r) ((r) >= -49 && (r) <= -40)
#define MC_ERR3(r) ((r) >= -59 && (r) <= -50)
#define MC_ERR4(r) ((r) >= -79 && (r) <= -70)

extern McState D_005990E0;
extern McFile D_00599180[];
extern McInfo D_00599220[];
extern McDirEnt D_00599240[][5];

/* ---- libmc (gcc library row libmc_001415C8, asm) ---- */

int func_001415C8(void);                                        /* sceMcInit */
int func_001419D8(int port, int slot, const char *name, int mode);  /* sceMcOpen */
int func_00141B00(int port, int slot, const char *name);        /* sceMcMkdir */
int func_00141B38(int fd);                                      /* sceMcClose */
int func_00141BF8(int fd, int offset, int mode);                /* sceMcSeek */
int func_00141D88(int fd, void *buf, int size);                 /* sceMcRead */
int func_00141EA0(int fd, const void *buf, int size);           /* sceMcWrite */
int func_00142018(int mode, int *cmd, int *result);             /* sceMcSync */
int func_00142138(int port, int slot, int *type, int *free, int *format);  /* sceMcGetInfo */
int func_00142328(int port, int slot, const char *name, u32 mode, int maxent,
                  McDirEnt *table);                             /* sceMcGetDir */
int func_00142648(int port, int slot);                          /* sceMcFormat */
int func_00142838(int fd);                                      /* sceMcFlush */

/* ---- prototypes ---- */

/* the global ones (saveload.c, tu_00106300.c): include/tu_0023A040.h (batch 253) */
static void func_0023A0C0(int port);
static int func_0023A0F0(McState *s, int r);
static int func_0023A170(McState *s, int r);
static int func_0023A1C0(McState *s, int r);
static int func_0023A1D0(McState *s, int r);
static int func_0023A200(McState *s, int r);
static int func_0023A230(McState *s, int r);
static int func_0023A260(McState *s, int r);
static int func_0023A2B0(McState *s, int r);
static void func_0023A400(McState *s);
static void func_0023A4B0(McState *s);

/* ---- functions ---- */

//@ func_0023A040 0x23A040
void func_0023A040(int port)
{
    D_005990E0.state = -1;
    D_005990E0.cmd = -1;
    D_005990E0.port = port;
    D_005990E0.retry = 0;
    D_005990E0.retry2 = 0;
    D_005990E0.name[0] = 0;
}

//@ func_0023A080 0x23A080
void func_0023A080(int port)
{
    McFile *f = &D_00599180[port];

    f->fd = -1;
    f->mode = -1;
    f->whence = -1;
    f->offset = 0;
    f->size = 0;
    f->buf = NULL;
}

//@ func_0023A0C0 0x23A0C0
static void func_0023A0C0(int port)
{
    McInfo *c = &D_00599220[port];

    c->flags = 0;
    c->free = 0;
    c->count = 0;
    c->sel = 0;
}

/* MC_FORMAT */
//@ func_0023A0F0 0x23A0F0
static int func_0023A0F0(McState *s, int r)
{
    McInfo *c = &D_00599220[s->port];

    if (r != 0) {
        func_0023A0C0(s->port);
        func_0023A080(s->port);
        c->flags |= 0x800;
        return 0;
    }
    c->flags &= ~0xC00;
    return 1;
}

/* MC_GETDIR */
//@ func_0023A170 0x23A170
static int func_0023A170(McState *s, int r)
{
    McInfo *c = &D_00599220[s->port];

    if (r >= 0) {
        c->count = r;
    } else {
        c->count = 0;
        if (r != -4) {
            return 0;
        }
    }
    return 1;
}

/* MC_MKDIR */
//@ func_0023A1C0 0x23A1C0
static int func_0023A1C0(McState *s, int r)
{
    return r == 0;
}

/* MC_READ, MC_WRITE */
//@ func_0023A1D0 0x23A1D0
static int func_0023A1D0(McState *s, int r)
{
    if (r < 0) {
        func_0023A080(s->port);
        return 0;
    }
    return 1;
}

/* MC_SEEK, MC_FLUSH */
//@ func_0023A200 0x23A200
static int func_0023A200(McState *s, int r)
{
    if (r != 0) {
        func_0023A080(s->port);
        return 0;
    }
    return 1;
}

/* MC_CLOSE */
//@ func_0023A230 0x23A230
static int func_0023A230(McState *s, int r)
{
    func_0023A080(s->port);
    return r == 0;
}

/* MC_OPEN */
//@ func_0023A260 0x23A260
static int func_0023A260(McState *s, int r)
{
    if (r < 0) {
        return 0;
    }
    {
        McFile *f = &D_00599180[s->port];

        f->fd = r;
    }
    return 1;
}

/* MC_GETINFO */
//@ func_0023A2B0 0x23A2B0
static int func_0023A2B0(McState *s, int r)
{
    McInfo *c = &D_00599220[s->port];

    if (r == 0) {
        c->flags |= 2;
    } else {
        func_0023A080(s->port);
        c->flags = 0;
        c->sel = 0;
        if (c->type == 1) {
            c->flags = 0x400001;
            return 0;
        }
        if (c->type == 3) {
            c->flags = 0x800001;
            return 0;
        }
        if (r != -1) {
            if (r == -2) {
                c->flags = 0x401;
            } else if (!(MC_ERR1(r) || MC_ERR2(r) || MC_ERR3(r) || MC_ERR4(r))) {
                c->flags = 0x40000001;
            }
            return 0;
        }
        c->flags = 1;
    }
    return 1;
}

/* the result handler of each command */
int (*const D_0037C4C0[10])(McState *s, int r) = {
    func_0023A2B0, func_0023A260, func_0023A230, func_0023A200, func_0023A1D0,
    func_0023A1D0, func_0023A200, func_0023A1C0, func_0023A170, func_0023A0F0,
};

/* state 1: wait for the command's end */
//@ func_0023A400 0x23A400
static void func_0023A400(McState *s)
{
    int cmd;
    int r;

    if (func_00142018(1, &cmd, &r) == 1) {
        if (D_0037C4C0[s->cmd](s, r)) {
            s->state = -1;
        } else {
            if (s->cmd == MC_GETINFO && ++s->retry2 < 3) {
                s->state = 0;
                return;
            }
            s->state = 2;
        }
        s->retry2 = 0;
    }
}

/* state 0: issue the command */
//@ func_0023A4B0 0x23A4B0
static void func_0023A4B0(McState *s)
{
    int r = -1;             /* declared first: r gets a1, the case constants a0 */
    int port = s->port;
    McInfo *c = &D_00599220[port];
    McFile *f;

    switch (s->cmd) {
    case MC_GETINFO:
        r = func_00142138(port, 0, &c->type, &c->free, NULL);
        break;
    case MC_MKDIR:
        r = func_00141B00(port, 0, s->name);
        break;
    case MC_GETDIR:
        r = func_00142328(port, 0, s->name, 0, 5, D_00599240[port]);
        break;
    case MC_FORMAT:
        r = func_00142648(port, 0);
        break;
    default:
        f = &D_00599180[port];
        switch (s->cmd) {
        case MC_OPEN:
            r = func_001419D8(port, 0, f->name, f->mode);
            break;
        case MC_CLOSE:
            r = func_00141B38(f->fd);
            break;
        case MC_SEEK:
            r = func_00141BF8(f->fd, f->offset, f->whence);
            break;
        case MC_READ:
            r = func_00141D88(f->fd, f->buf, f->size);
            break;
        case MC_WRITE:
            r = func_00141EA0(f->fd, f->buf, f->size);
            break;
        case MC_FLUSH:
            r = func_00142838(f->fd);
            break;
        }
        break;
    }
    if (r == 0) {
        s->retry = 0;
        s->state = 1;
    } else if (++s->retry >= 3) {
        s->retry = 0;
        s->state = 2;
    }
}

//@ func_0023A6A0 0x23A6A0
void func_0023A6A0(int k)
{
    if (k < 5) {
        McInfo *c = &D_00599220[D_005990E0.port];

        c->sel = k;
    }
}

//@ func_0023A6E0 0x23A6E0
int func_0023A6E0(void)
{
    McInfo *c = &D_00599220[D_005990E0.port];

    return c->sel;
}

/* the name of directory entry i ("" past the count) */
//@ func_0023A710 0x23A710
char *func_0023A710(int i)
{
    /* the original's "" is 8-aligned after the jump table (D_0037C510, 8 bytes): a plain ""
       gets a 4-aligned section and the build came out 4 bytes off (batch 253; guide §6,
       batch 164's short literal) */
    static const char s[8] = "";

    if (i >= func_0023A7B0()) {
        return (char *)s;
    }
    return D_00599240[D_005990E0.port][i].name;
}

//@ func_0023A780 0x23A780
u32 func_0023A780(void)
{
    McInfo *c = &D_00599220[D_005990E0.port];

    return c->free;
}

//@ func_0023A7B0 0x23A7B0
int func_0023A7B0(void)
{
    McInfo *c = &D_00599220[D_005990E0.port];

    return c->count;
}

//@ func_0023A7E0 0x23A7E0
int func_0023A7E0(void)
{
    return D_00599220[D_005990E0.port].flags;
}

/* per frame: issue or wait; 1 = finished (done or failed) */
//@ func_0023A810 0x23A810
int func_0023A810(void)
{
    McState *s = &D_005990E0;

    switch (s->state) {
    case 0:
        func_0023A4B0(s);
        break;
    case 1:
        func_0023A400(s);
        break;
    }
    return s->state == 2 || s->state == -1;
}

//@ func_0023A890 0x23A890
void func_0023A890(void)
{
    D_005990E0.state = 0;
}

//@ func_0023A8A0 0x23A8A0
int func_0023A8A0(void)
{
    return D_005990E0.state;
}

//@ func_0023A8B0 0x23A8B0
void func_0023A8B0(int cmd)
{
    D_005990E0.cmd = cmd;
}

//@ func_0023A8C0 0x23A8C0
void func_0023A8C0(void *buf, int size)
{
    McFile *f = &D_00599180[D_005990E0.port];

    f->buf = buf;
    f->size = size;
}

//@ func_0023A900 0x23A900
void func_0023A900(int whence, int offset)
{
    McFile *f = &D_00599180[D_005990E0.port];

    f->whence = whence;
    f->offset = offset;
}

//@ func_0023A940 0x23A940
void func_0023A940(int mode, u8 *name)
{
    McFile *f = &D_00599180[D_005990E0.port];

    f->mode = mode;
    func_00120C98(f->name, name);
}

//@ func_0023A990 0x23A990
void func_0023A990(u8 *name)
{
    func_00120C98(D_005990E0.name, name);
}

//@ func_0023A9C0 0x23A9C0
void func_0023A9C0(void)
{
    func_001415C8();
    func_0023A0C0(0);
    func_0023A080(0);
    func_0023A040(0);
}
