#ifndef TEXT_H
#define TEXT_H

/*
 * text.c: on-screen text and fades.
 */

#include "blasto.h"
#include <boot.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <libapi.h>
#include <libcd.h>
#include <kernel.h>
#include <strings.h>
#include "scriptapi.h"

/* Header written in front of a memory card save (see func_800A0C7C). */
typedef struct SaveHeader
{
    /* 0x00 */ u32 magic; /* 0xDEADBEEF */
    /* 0x04 */ char name[0x10];
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 sum;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 pad1D;
    /* 0x1E */ u16 slot;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ u8 data[1];
} SaveHeader;

typedef struct TextCardSlot
{
    /* 0x0 */ s8 unk0;
    /* 0x1 */ s8 unk1;
    /* 0x2 */ s8 status;
    /* 0x3 */ u8 unk3;
} TextCardSlot;

typedef struct TextCardBlockHeader
{
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 buttons[12];
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u32 magic;
} TextCardBlockHeader;

extern TextCardSlot D_800CDBF0[2];
extern char D_800CD978[];
extern char D_800CD980[];
extern char D_800CD984[];
extern void *func_8009BD2C(s32 size, s32 a, s32 b);
extern s16 func_8009D80C(CardDirEntry *e, u8 *buf, s32 size, s32 port);
extern s16 func_8009D914(CardDirEntry *e, char *name, u8 *buf, s32 size, s32 port);
extern void func_8009DB0C(u8 *icon, char *name);
extern void func_8009BD9C(void *p);
void func_800A0C7C(SaveHeader *h);

extern char D_800C4BA4[][17];
extern u16 D_800100B0[];
extern void func_8009BC28(void *dst, void *src, s32 n);

typedef struct Item
{
    u8 unk0[0x10];
    s16 unk10;
} Item;

extern Item *D_800CD988[];

/* A font texture loaded by func_800A11CC. */
typedef struct FontTex
{
    /* 0x00 */ NameNode *node;
    /* 0x04 */ u8 pad4;
    /* 0x05 */ s8 slot;
    /* 0x06 */ u16 tpage;
    /* 0x08 */ u16 clut;
    /* 0x0A */ s16 u;
    /* 0x0C */ s16 v;
} FontTex;

typedef struct TextTexImage
{
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ u32 pad1C : 16;
    /* 0x1C */ u32 x : 10;
    /* 0x1C */ u32 pad1C_26 : 6;
    /* 0x20 */ u32 y : 10;
    /* 0x20 */ u32 pad20 : 22;
    /* 0x24 */ u32 pad24 : 8;
    /* 0x24 */ u32 clut : 12;
    /* 0x24 */ u32 pad24_20 : 12;
} TextTexImage;

extern char D_800CD9A0[];
extern char *func_80052990(char *a, char *b);
extern void *func_80050E50(char *name);
extern NameNode *func_8003E538(char *name, void *a);
extern s32 func_8003DBF8(void);
extern s32 func_8003C574(u32 *arg);
extern u32 *func_8003C580(u32 *arg);

extern u8 D_800CDE09;

extern u8 D_800CDE0A;

extern u8 D_800CD9A4[];

extern s16 func_800A163C(s32 a);

extern u8 D_800CD9AC[];

extern u16 D_800C4E90[33];

extern u8 D_800C4ED4[33];

extern u16 D_800C4E84[];

extern u16 D_800C4E86[];

extern s32 D_800C4EF8[];

extern s32 D_800C4EFC;

void func_800A1180(s16 a0, s32 a1);
void func_800A14A0(void);
void func_800A5258(void);
extern void func_800404DC(u_long *ot);
extern u8 *D_800CDCC4;
extern s32 D_800CCCC4;
#ifndef PLATFORM_PC
extern u8 D_24700[]; /* a macro on PC (blasto.h) */
#endif
void func_800A1528(s16 a0, s16 a1, s32 a2, s16 a3, u16 a4, s32 a5);
s32 func_800A15E8(s16 a0);
void func_800A180C(s32 a0, s32 a1, u8 a2);
void func_800A1838(void);
void func_800A1858(s32 arg0);
void func_800A23B0(s32 a0, s32 a1, s32 a2, s32 a3);
u8 func_800A2430(u16 *src, char *dst);
u8 func_800A250C(u32 c);
void func_800A25D8(u8 *str, u8 *out);
s32 func_800A2654(u8 c);
s32 func_800A2760(s32 key);

extern s32 func_80061190(s32 a, s32 b);
extern s32 func_8007798C(void);
extern void func_80073464(s32 a, s32 b, s32 c, s32 d);

#endif /* TEXT_H */
