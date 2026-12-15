#ifndef TEXLOAD_H
#define TEXLOAD_H

/*
 * texload.c: texture loading.
 */

#include "frontend.h"
#include "texture.h"

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083C58;
extern s32 D_80083D14;
extern s32 D_80083C20;
extern s32 D_80083CD4;

/* ---- defined by the data blobs ------------------------------------------ */
#ifdef PLATFORM_PC
#define D_80035AB8 "Texture space unavailable for %s\n"
#else
extern char D_80035AB8[]; /* "Texture space unavailable for %s\n" */
#endif
extern char D_80083C88[];

void func_80056C0C(void);
TexInfo *func_80056D38(s32 a0);
s32 func_80056DB8(void);
s32 func_80056DD8(s32 a0);
s32 func_80056E5C(s32 a0, s32 a1);
void func_80056E8C(void);
void func_80056EA8(void);
void func_80056EB0(void);
void func_80056EB8(void);

#endif /* TEXLOAD_H */
