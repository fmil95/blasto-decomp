#ifndef TEXT_H
#define TEXT_H

/*
 * text.c: on-screen text and fades.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <libapi.h>
#include <libcd.h>
#include <kernel.h>
#include "scriptapi.h"

typedef struct Item
{
    u8 unk0[0x10];
    s16 unk10;
} Item;

extern Item *D_800CD988[];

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
void func_800A1528(s16 a0, s16 a1, s32 a2, s16 a3, u16 a4, s32 a5);
s32 func_800A15E8(s16 a0);
s32 func_800A180C(s32 a0, s32 a1, u8 a2);
s32 func_800A1838(void);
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
