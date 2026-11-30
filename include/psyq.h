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

struct EXEC {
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
struct XF_HDR {
    char key[8];
    u_long text;
    u_long data;
    struct EXEC exec;
    char title[60];
};

long Exec(struct EXEC *exec, long argc, char **argv);
void FlushCache(void);
void EnterCriticalSection(void);
void InitPAD(char *bufA, long lenA, char *bufB, long lenB);
void StopPAD(void);

/* ---- libc -------------------------------------------------------------- */

int sprintf(char *s, const char *fmt, ...);
char *strcpy(char *dst, const char *src);
void *memset(void *s, int c, unsigned int n);
void *memcpy(void *dst, const void *src, unsigned int n);
void exit(int status);

/* ---- libetc ------------------------------------------------------------ */

int VSync(int mode);
int VSyncCallback(void (*f)(void));
int ResetCallback(void);
int StopCallback(void);

/* ---- libgpu ------------------------------------------------------------ */

int ResetGraph(int mode);
int SetGraphDebug(int level);
int DrawSyncCallback(void (*func)(void));

/* ---- libcd ------------------------------------------------------------- */

typedef struct {
    u_char minute;
    u_char second;
    u_char sector;
    u_char track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u_long size;
    char name[16];
} CdlFILE;

typedef void (*CdlCB)(u_char, u_char *);

#define CdlNop      0x01
#define CdlSetloc   0x02
#define CdlReadN    0x06
#define CdlStop     0x08
#define CdlPause    0x09
#define CdlSetmode  0x0E
#define CdlGetlocL  0x10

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
