#ifndef OBJDRAW_H
#define OBJDRAW_H

/*
 * objdraw.c: drawing of in-game objects with the GTE.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <rand.h>
#include "scriptapi.h"

extern u8 *D_800CDC64;

void func_80093E64(s32 a, s32 b, s32 c, s32 d);

void func_8004FD0C(u8 *o, MATRIX *m, s32 c);

void func_80093C60(u8 *p, s32 e, SVECTOR *v);

s32 func_80087A90(s32 a, s32 b);

extern u8 *D_800CDC9C;

s32 func_80093FF8(void);

extern char D_800CD4E8[];

u8 *func_8003ECC0(char *name);

extern u8 *D_800CDCC4;

s32 func_80086C98(POLY_FT4 *p, SVECTOR *v, s16 nearest);

#endif /* OBJDRAW_H */
