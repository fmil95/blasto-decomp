#ifndef FILENAME_H
#define FILENAME_H

/*
 * filename.c: level file name building and file load error messages.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

extern char D_80034DA8[];

extern void *func_8009BD2C(s32 size, s32 a, s32 b);

extern void *func_8009BDC0(s32 size, s32 a);

extern void func_8003C8CC(Pool *pool, PoolItem *item);

extern void func_8009BC28(s32 a, s32 b, s32 c);

extern void func_8009BD9C(void *p);

extern char D_800CCE4C[];

extern s32 func_80050BAC(char *name, s32 a, s32 b, s32 c);

extern void func_80051168(s32 h, void *a, s32 b);

extern void func_8009BEA4(char *msg);

extern s32 func_80050B44(u8 *p);

void *func_80050D18(char *name, s32 size);
void *func_80050DCC(char *name, void *b);
void *func_80050E50(char *name);
void *func_80050F08(char *name);
void func_80050FE4(s32 a, s32 *out);
void func_800510E4(s32 a, s32 *p);
void func_800512E8(s32 *p);

#endif /* FILENAME_H */
