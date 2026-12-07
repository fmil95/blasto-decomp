#ifndef MEMCARD_H
#define MEMCARD_H

/*
 * memcard.c: memory card access.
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

void func_8009B3A0(void);

extern char *D_800C4B9C[];

extern char D_800CD910[];

typedef struct CardSlot
{
    s8 unk0;
    s8 unk1;
    s8 status;
    u8 unk3;
} CardSlot;

extern CardSlot D_800CDBF0[2];

typedef struct Entry17
{
    u8 unk0;
    u8 pad[0x10];
} Entry17;

extern Entry17 D_800C4BA4[];

s16 func_8009CD34(void);
void func_8009CDA8(void);
s16 func_8009CDF0(void);
void func_8009CE64(void);
s16 func_8009D060(s32 port);
s16 func_8009D1AC(s32 port);
s16 func_8009D2B4(s32 port);
s32 func_8009D3C4(s32 a0);
s32 func_8009D408(s32 chan);
s32 func_8009D484(s32 chan);
void func_8009D500(s32 a0);
s16 func_8009D538(CardDirEntry *dir, s32 port, s32 *freeBlocks);
s16 func_8009D674(s32 a0, s32 a1, s32 a2);
s32 func_8009D6A0(char *name, s32 a1);
void func_8009D708(s32 port, u8 mode);
s16 func_8009D80C(char *name, u8 *buf, s32 size, s32 port);
s16 func_8009D914(CardDirEntry *entry, char *name, void *data, s32 size, s32 port);
s32 func_8009DB70(s32 a0);

extern void *func_80050E50(char *name);
extern s32 func_8003C574(u32 *arg);
extern u32 *func_8003C580(u32 *arg);
extern void func_8009BC28(void *dst, void *src, s32 size);

#endif /* MEMCARD_H */
