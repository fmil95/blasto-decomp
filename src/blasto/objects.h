#ifndef OBJECTS_H
#define OBJECTS_H

/*
 * objects.c: object pools, object lists and their script commands.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

typedef struct Owner
{
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ struct Entry *list;
    /* 0x4C */ u8 pad4C[0x54 - 0x4C];
    /* 0x54 */ s32 unk54;
} Owner;

typedef struct Entry
{
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ struct Entry *next;
    /* 0x020 */ u8 pad20[0x138 - 0x20];
    /* 0x138 */ s32 ref[3];
} Entry;

extern Owner *D_800CDC9C;

extern void func_8009B3A0(void);

extern void *func_8009BD2C(s32 size, s32 a, s32 b);

extern void func_8003C8CC(Pool *pool, PoolItem *item);

typedef struct Link
{
    /* 0x00 */ struct Link *aNext;
    /* 0x04 */ struct Link *aPrev;
    /* 0x08 */ struct Link *next;
    /* 0x0C */ struct Link *prev;
    /* 0x10 */ u32 flags;
    /* 0x14 */ u8 pad14[0x4];
    /* 0x18 */ s32 f18;
    /* 0x1C */ s16 f1C;
    /* 0x1E */ u8 pad1E[2];
    /* 0x20 */ s32 f20;
    /* 0x24 */ s32 f24;
} Link;

extern s32 *func_8003EDE4(s32 *n, s32 id);

extern struct NameNode *func_8003E0F8(char *name);

extern void func_800744B0(s32 a, s32 b, s32 c, s32 d, s32 e);

extern void func_80078204(u8 *a, s32 b, s32 c);

extern s32 func_80073464(s32 a, s32 b, s32 c, s32 d);

extern void func_8003E638(struct NameNode *p);

extern struct NameNode *func_8003E738(char *name);

extern s32 D_800CDE78;

extern void func_80075468(s32 a, s32 b);

extern struct Link *func_8003CB50(struct Link **h, s32 a, s32 b, s32 id);

extern u32 *D_800CDCC4;

extern u8 D_800CDFB8[];

extern u8 D_800CDFD0[];

extern void func_8003C3A8(s32 arg);

void func_8003B92C(void);
s32 func_8003C388(void);
s32 func_8003C574(u32 *arg);
u32 *func_8003C580(u32 *arg);
void func_8003C5DC(u8 *p, s32 a, s32 b);
void func_8003C608(void);
Pool *func_8003C79C(s32 size, s32 count);
void func_8003CA10(void *hp, void *np);
void func_8003CAF4(s32 **a);
void func_8003CC3C(void);
s32 func_8003CCA4(void);
void func_8003CCC4(void);
s32 func_8003CD00(void);
s32 func_8003CD20(void);
s32 func_8003CD78(void);
s32 func_8003CDC4(void);
s32 func_8003CDE8(void);
s32 func_8003CE28(void);
s32 func_8003CE80(void);
s32 func_8003CEC0(void);
s32 func_8003CF2C(void);
s32 func_8003CF70(void);
s32 func_8003CFB4(void);
s32 func_8003CFFC(void);
s32 func_8003D044(void);
s32 func_8003D090(void);
s32 func_8003D0DC(void);
s32 func_8003D124(void);
void func_8003D2B8(PoolItem *n, Pool *pool);
s32 func_8003D328(u8 *a, char *name);
s32 func_8003D3C0(void);
void func_8003D4BC(void);
void func_8003D4C4(void);

typedef struct ScriptHdr
{
    u32 flags;
    u32 *a;
    u32 *b;
    u32 *c;
    u32 *d;
} ScriptHdr;
typedef struct Tbl16
{
    u8 b[16];
} Tbl16;

extern Tbl16 D_80034AB4;
extern u16 D_800CCCAC[];

extern u8 *func_80057800();
extern void func_8004DE64();
extern void func_8005504C();
extern void func_80085534();
extern void func_80054F94();
extern void func_80077EA4(s32 a, s32 b, s32 c, s32 d);
extern s16 func_80074638();
extern void func_8003C710(s32 level, s32 col, s32 bit, s32 *x, s32 *y);

extern u8 D_800BFD88[];
extern u8 *func_80054A9C();

#endif /* OBJECTS_H */
