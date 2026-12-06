#ifndef RENDER3D_H
#define RENDER3D_H

/*
 * render3d.c: GTE-based drawing of 3D shapes.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

extern void *func_8003C85C(Pool *pool);

extern void func_8009BC28(s32 a, s32 b, s32 c);

extern s32 D_800CDCA0;
extern u8 *D_800CDC64;
extern void func_8005045C(u8 *a, s32 b);

s32 func_8004EDD0(s8 *p);
s32 func_8004EDEC(s8 *p);
s32 func_8004EE08(s8 *p);
s32 func_8004EE24(u8 *a, s8 *b);
s32 func_8004EE60(u8 *a, s8 *b);
s32 func_8004EEA0(u8 *a, s8 *b);
void func_8004FCDC(void);
void func_8004FCE4(void);
void func_8004FCEC(void);
void func_8004FCF4(void);
void func_8004FCFC(void);
void func_8004FD04(void);
s32 func_80050B44(u8 *p);
s32 func_80050B50(void);

#endif /* RENDER3D_H */
