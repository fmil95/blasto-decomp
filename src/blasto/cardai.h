#ifndef CARDAI_H
#define CARDAI_H

/*
 * cardai.c: memory card screens.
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

extern s32 func_80061190(s32 a, s32 b);

extern void func_80073464(s32 a, s32 b, s32 c, s32 d);

extern s32 func_8007798C();

void func_8009BD9C(void *ptr);

void func_8009BC28(void *dst, void *src, s32 size);

typedef struct SaveHeader
{
    u32 magic;
    char name[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1C;
    u8 unk1D;
    u16 unk1E;
    u8 unk20;
} SaveHeader;

typedef struct SaveBuf
{
    u8 unk0[0x200];
    s32 unk200;
    s32 unk204;
} SaveBuf;

extern u8 D_800363F4[];

extern u8 D_8003640C[];

extern u8 D_80036428[];

extern u8 D_80036448[];

extern u8 D_80036528[];

extern u8 D_80036368[];

extern u8 D_80036568[];

extern u8 D_80036578[];

extern u8 D_8003658C[];

extern u8 D_800365A0[];

extern s32 func_800A0788();

extern u8 D_80036684[];

extern u8 D_80036690[];

extern s32 func_8009D408(s32 chan);

extern s32 func_8009D6A0(char *name, s32 a1);

extern s16 func_8009D914(CardDirEntry *entry, char *name, void *data, s32 size, s32 port);

void func_8009E250(s32 a0, s8 *a1, s16 *a2);
void func_8009E298(void);
void func_8009E2A0(s16 a0, u8 *a1, s32 a2);
void func_8009E2B8(s32 a0, s8 *done);
void func_8009EAB4(s32 a0, s8 *a1);
s16 func_8009F7A0(CardDirEntry *entry, s32 port, s16 *state);
void func_8009FB2C(s32 a0, s8 *a1);
void func_8009FC3C(s32 a0, s8 *a1);
void func_800A018C(void);
void func_800A0194(void);
u8 func_800A0614(u8 *buf, SaveHeader *hdr);
void func_800A0688(s32 a0, s8 *a1);

#endif /* CARDAI_H */
