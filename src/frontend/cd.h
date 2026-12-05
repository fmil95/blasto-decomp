#ifndef CD_H
#define CD_H

/*
 * cd.c: CD-ROM access (file search, loads, XA streaming).
 */

#include "frontend.h"

/* ---- .sdata ------------------------------------------------------------- */
extern char D_80083700[]; /* "cd.c" */
extern char D_80083708[]; /* "Read" */
extern s32 D_80083710;
extern s32 D_80083714;
extern s32 D_80083718;
extern s32 D_8008371C;
extern s32 D_80083720;
extern s32 D_80083724;
extern s32 D_80083728;
extern s32 D_8008372C;
extern s32 D_80083730;
extern s32 D_80083734;
extern s32 D_80083738;
extern s16 D_8008373C;
extern s16 D_8008373E;
extern s32 D_80083740;

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083B38;
extern s32 D_80083B3C;
extern s32 D_80083B40;
extern s32 D_80083B44;
extern s32 D_80083B48;

/* ---- defined by the data blobs ------------------------------------------ */
extern char D_80084478[];
extern u8 D_800844CC[];
extern s16 D_800844D8[];

void func_80052BB4(void);
void func_80052C24(void);
void func_80052C80(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80052D5C(void);
void func_80052D94(void);
void func_80052DC0(void);
s32 func_80052E04(void);
s32 func_80052E10(void);
s32 func_80052E1C(void);
s32 func_80052E28(u_char *b);
u_char *func_80052EA8(s32 sector, u_char *pos);
void func_80052F80(void);
void func_80052FB4(s32 intr, u_char *result);
void func_80053190(s32 a0, s32 a1);

#endif /* CD_H */
