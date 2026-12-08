#ifndef DRAW_H
#define DRAW_H

/*
 * draw.c: sprite and primitive drawing helpers.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

struct DObj;
extern void func_8003FBF8(struct DObj *a, s32 b);

extern u8 *D_800CDC64;

extern void func_80087CB0(s32 a, s32 b, s32 c, s32 d);
extern s32 func_80040038(u8 *p);

extern s32 D_800CCC94;
extern s32 D_800CCC98;
extern s32 D_800CCC9C;
void func_8007CC08(void);
void func_80061268(void);

#endif /* DRAW_H */
