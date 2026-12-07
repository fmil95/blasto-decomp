#ifndef DISPLAY_H
#define DISPLAY_H

/*
 * display.c: display and draw environments, frame swap.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

extern DRAWENV D_801FB3F8;

extern u8 D_801FB46C;

extern u8 D_801FB4B0[];

extern s32 D_800CCC98;

extern u8 D_801FB46A;

extern u8 D_801FB40E;

extern u16 D_801FB468;

extern u16 D_801FB40C;

void func_800400EC(s32 x, s32 y);
void func_800402E8(s32 w, s32 h);
void func_8004040C(u_long *ot);
void func_800404DC(u_long *ot);

extern s32 func_8005F568(VECTOR *a0, SVECTOR *a1, u8 *a2);

#endif /* DISPLAY_H */
