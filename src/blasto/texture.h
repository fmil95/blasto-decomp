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

typedef struct TexEntry
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ u8 pad6[0x14 - 6];
} TexEntry;
typedef struct SndNode
{
    struct SndNode *next;
    u8 pad4[0xC];
    u32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} SndNode;
typedef struct SndOwner
{
    u8 pad0[0x24];
    struct SndOwner *parent;
    u8 pad28[0x438];
    SndNode *list;
} SndOwner;
typedef struct SndGlobal
{
    u8 pad0[0x54];
    SndOwner *cur;
} SndGlobal;
typedef struct TexW1C
{
    u32 lo : 16;
    u32 y : 10;
    u32 hi : 6;
} TexW1C;
typedef struct TexW20
{
    u32 x : 10;
    u32 hi : 22;
} TexW20;
typedef struct Tex3
{
    s32 a;
    s32 b;
    s32 c;
} Tex3;

/* The texture descriptor filled in by func_8003E838. */
typedef struct TexInfo
{
    /* 0x0 */ u32 w : 8;
    u32 h : 8;
    u32 x : 10;
    u32 pad0 : 6;
    /* 0x4 */ u32 y : 10;
    u32 mode : 4;
    u32 pad1 : 2;
    u32 col : 8;
    u32 u : 8;
    /* 0x8 */ u32 v : 8;
    u32 clut : 12;
    u32 level : 4;
    u32 bit : 8;
} TexInfo;

extern TexInfo D_800CDFE8;
s32 func_8003DCDC(void);
s32 func_8003DBF8(void);
s32 func_8003C574(u32 *arg);
u32 *func_8003C580(u32 *arg);

extern const char D_80034AEC[];
extern u8 D_801F47A8[];
extern u8 D_801F47A9;
extern u8 D_801F4089;
extern u8 D_801F4107;
extern u8 *D_801F43C8[];
extern u8 *D_801F43CC;
extern u8 *D_801F43D0;
extern u8 *D_801F43D4;
extern struct SndGlobal *D_800CDC9C;
extern MATRIX D_800D4148;
extern s16 D_800D414A;
extern s16 D_800D414C;
extern s16 D_800D414E;
extern s16 D_800D4150;
extern s16 D_800D4152;
extern u16 D_800D4154;
extern u16 D_800D4156;
extern u16 D_800D4158;
extern MATRIX D_801F85D8;
extern s16 D_801F85DC;
extern s16 D_801F85E2;
extern s16 D_801F85E8;
extern const char D_80034B00[];
extern s32 D_800CDDC4;

extern void func_8009BEA4(char *msg);
extern s32 func_8003D648();
extern void func_8003CA10();
extern void func_8007514C();
extern s32 func_800752C4();
extern void func_80078044();
extern void func_800780B8();
extern void func_8009BF14(char *msg);
extern void func_8009BD9C(void *ptr);

#endif /* TEXTURE_H */
