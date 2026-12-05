#ifndef TEXTURE_H
#define TEXTURE_H

/*
 * texture.c: VRAM allocation and named textures.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

extern void func_8009B3A0(void);

extern void func_8003C8CC(Pool *pool, PoolItem *item);

extern s32 *D_800CCE34;

extern u8 D_801F4088[];

extern char *func_80052990(char *a, u8 *b);

extern s32 *func_8003E838(void *a);

extern struct NameNode *func_8003E538(char *name, void *a);

extern s32 func_80052C10(char *name);

extern void func_80052780(char *a, void *cb, void *b, s32 c, u8 *d, s32 e, s32 f, s32 g, s32 h);

extern u8 D_800CCCB8[];

extern u8 D_800CCCBC[];

void func_8003DBF0(void);
void func_8003DC64(u32 v);
void func_8003DCBC(u32 v);
void func_8003E09C(u8 *p);
NameNode *func_8003E0F8(char *name);
void func_8003E158(void);
void func_8003E638(NameNode *n);
NameNode *func_8003E738(char *name);
void func_8003E808(s32 a, s32 *p);
u8 *func_8003ECC0(char *name);
s32 func_8003ED40(void);
s32 *func_8003EDE4(s32 *n, s32 id);
void func_8003EE14(void);
void func_8003EE30(void);
void func_8003EE38(void);

#endif /* TEXTURE_H */
