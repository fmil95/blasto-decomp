#ifndef PSYQ_H
#define PSYQ_H

/*
 * Minimal declarations for the PsyQ 4.1 library functions and types used by
 * the decompiled code. Written from the public library documentation, not
 * copied from the SDK headers. Add to it as more code gets decompiled.
 */

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;

/* ---- libapi ------------------------------------------------------------ */

struct EXEC
{
    u_long pc0;
    u_long gp0;
    u_long t_addr;
    u_long t_size;
    u_long d_addr;
    u_long d_size;
    u_long b_addr;
    u_long b_size;
    u_long s_addr;
    u_long s_size;
    u_long sp, fp, gp, ret, base;
};

/* Header of a PS-X EXE file ("PS-X EXE" key, then the EXEC block). */
struct XF_HDR
{
    char key[8];
    u_long text;
    u_long data;
    struct EXEC exec;
    char title[60];
};

struct DIRENTRY
{
    char name[20];
    long attr;
    long size;
    struct DIRENTRY *next;
    long head;
    char system[4];
}; /* size 0x28 */

#define SwCARD     0xF4000001
#define HwCARD     0xF0000011
#define EvSpIOE    0x0004
#define EvSpERROR  0x8000
#define EvSpTIMOUT 0x0100
#define EvSpNEW    0x2000
#define EvMdNOINTR 0x2000

#define O_RDONLY 0x0001
#define O_WRONLY 0x0002
#define O_CREAT  0x0200

long Exec(struct EXEC *exec, long argc, char **argv);
void FlushCache(void);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
long OpenEvent(unsigned long desc, long spec, long mode, long (*func)(void));
long CloseEvent(long event);
long TestEvent(long event);
long EnableEvent(long event);
long DisableEvent(long event);
void InitCARD(long pad_enable);
long StartCARD(void);
long StopCARD(void);
void _bu_init(void);
long _card_info(long chan);
long _card_clear(long chan);
long _card_load(long chan);
long _card_read(long chan, long block, unsigned char *buf);
long _card_write(long chan, long block, unsigned char *buf);
void _new_card(void);
long format(char *fs);
struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir);
struct DIRENTRY *nextfile(struct DIRENTRY *dir);
long open(char *name, unsigned long mode);
long close(long fd);
long read(long fd, void *buf, long n);
long write(long fd, void *buf, long n);
long erase(char *name);
void InitPAD(char *bufA, long lenA, char *bufB, long lenB);
void StopPAD(void);

/* ---- libc -------------------------------------------------------------- */

int printf(const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
int strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, int n);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, int n);
int atoi(const char *s);
void *memset(void *s, int c, unsigned int n);
void *memcpy(void *dst, const void *src, unsigned int n);
void bzero(void *p, int n);
void exit(int status);

/* ---- libsn (PC file server) ---------------------------------------------- */

int PCinit(void);
int PCopen(char *name, int flags);
int PCread(int fd, char *buf, int len);
int PCclose(int fd);

/* ---- libetc ------------------------------------------------------------ */

int VSync(int mode);
void PadInit(int mode);
u_long PadRead(int id);
int VSyncCallback(void (*f)(void));
int ResetCallback(void);
int StopCallback(void);

/* ---- libgpu ------------------------------------------------------------ */

/* FntPrint([id,] fmt, ...): the stream id is optional, so no prototype. */
int FntPrint();
void FntLoad(int tx, int ty);
int FntOpen(int x, int y, int w, int h, int isbg, int n);
u_long *FntFlush(int id);
int KanjiFntOpen(int x, int y, int w, int h, int dx, int dy, int cx, int cy, int isbg, int n);
int KanjiFntPrint();
u_long *KanjiFntFlush(int id);

typedef struct
{
    short x, y;
    short w, h;
} RECT;

typedef struct
{
    u_long tag;
    u_long code[15];
} DR_ENV; /* 0x40 */

typedef struct
{
    RECT clip;
    short ofs[2];
    RECT tw;
    u_short tpage;
    u_char dtd;
    u_char dfe;
    u_char isbg;
    u_char r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV; /* 0x5C */

typedef struct
{
    RECT disp;
    RECT screen;
    u_char isinter;
    u_char isrgb24;
    u_char pad0, pad1;
} DISPENV; /* 0x14 */

typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short x1, y1;
    short x2, y2;
    short x3, y3;
} POLY_F4; /* 0x18 */

typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    short x2, y2;
    u_char u2, v2;
    u_short pad1;
    short x3, y3;
    u_char u3, v3;
    u_short pad2;
} POLY_FT4; /* 0x28 */

typedef struct
{
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    u_char r1, g1, b1, p1;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    u_char r2, g2, b2, p2;
    short x2, y2;
    u_char u2, v2;
    u_short pad2;
    u_char r3, g3, b3, p3;
    short x3, y3;
    u_char u3, v3;
    u_short pad3;
} POLY_GT4; /* 0x34 */

typedef struct
{
    u_long tag;
    u_long code[2];
} DR_TWIN; /* 0xC */

/* Primitive helpers, equivalent to the libgpu macros of the same names. */
#define setRGB0(p, r, g, b) ((p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b))
#define setRGB1(p, r, g, b) ((p)->r1 = (r), (p)->g1 = (g), (p)->b1 = (b))
#define setRGB2(p, r, g, b) ((p)->r2 = (r), (p)->g2 = (g), (p)->b2 = (b))
#define setRGB3(p, r, g, b) ((p)->r3 = (r), (p)->g3 = (g), (p)->b3 = (b))
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3)                                                              \
    ((p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), (p)->x2 = (_x2), (p)->y2 = (_y2),             \
     (p)->x3 = (_x3), (p)->y3 = (_y3))
#define setXYWH(p, _x0, _y0, _w, _h)                                                                                   \
    ((p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x0) + (_w), (p)->y1 = (_y0), (p)->x2 = (_x0),                       \
     (p)->y2 = (_y0) + (_h), (p)->x3 = (_x0) + (_w), (p)->y3 = (_y0) + (_h))
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3)                                                              \
    ((p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), (p)->u2 = (_u2), (p)->v2 = (_v2),             \
     (p)->u3 = (_u3), (p)->v3 = (_v3))
#define setUVWH(p, _u0, _v0, _w, _h)                                                                                   \
    ((p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u0) + (_w), (p)->v1 = (_v0), (p)->u2 = (_u0),                       \
     (p)->v2 = (_v0) + (_h), (p)->u3 = (_u0) + (_w), (p)->v3 = (_v0) + (_h))

#define setRECT(r, _x, _y, _w, _h) ((r)->x = (_x), (r)->y = (_y), (r)->w = (_w), (r)->h = (_h))
#define setSemiTrans(p, abe)       ((abe) ? ((p)->code |= 2) : ((p)->code &= ~2))

int ResetGraph(int mode);
int SetGraphDebug(int level);
int DrawSyncCallback(void (*func)(void));
int DrawSync(int mode);
void SetDispMask(int mask);
DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);
DRAWENV *PutDrawEnv(DRAWENV *env);
DISPENV *PutDispEnv(DISPENV *env);
u_short GetTPage(int tp, int abr, int x, int y);
u_long *ClearOTag(u_long *ot, int n);
u_long *ClearOTagR(u_long *ot, int n);
void DrawOTag(u_long *p);
void AddPrim(void *ot, void *p);
void AddPrims(void *ot, void *p0, void *p1);
void DrawPrim(void *p);
void SetPolyF4(POLY_F4 *p);
void SetPolyFT4(POLY_FT4 *p);
void SetPolyGT4(POLY_GT4 *p);
void SetSemiTrans(void *p, int abe);
void SetShadeTex(void *p, int tge);
void SetTexWindow(DR_TWIN *p, RECT *tw);
int LoadImage(RECT *rect, u_long *p);

/* ---- libcd ------------------------------------------------------------- */

typedef struct
{
    u_char minute;
    u_char second;
    u_char sector;
    u_char track;
} CdlLOC;

typedef struct
{
    CdlLOC pos;
    u_long size;
    char name[16];
} CdlFILE;

typedef void (*CdlCB)(u_char, u_char *);

#define CdlNop     0x01
#define CdlSetloc  0x02
#define CdlReadN   0x06
#define CdlStop    0x08
#define CdlPause   0x09
#define CdlSetmode 0x0E
#define CdlGetlocL 0x10

#define CdlModeSpeed 0x80

int CdInit(void);
int CdSetDebug(int level);
int CdFlush(void);
int CdControl(u_char com, u_char *param, u_char *result);
int CdControlB(u_char com, u_char *param, u_char *result);
int CdReady(int mode, u_char *result);
int CdGetSector(void *madr, int size);
CdlCB CdReadyCallback(CdlCB func);
CdlCB CdSyncCallback(CdlCB func);
void (*CdReadCallback(void (*func)(void)))(void);
CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
CdlLOC *CdIntToPos(int i, CdlLOC *p);
int CdPosToInt(CdlLOC *p);

#endif /* PSYQ_H */
