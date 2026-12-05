#ifndef MUSIC_H
#define MUSIC_H

/*
 * music.c: music sequence control.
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

typedef struct Slot
{
    u8 unk0;
    u8 unk1;
    u8 a[16];
    u8 b[16];
    u8 c[16];
    u8 pad[2];
} Slot; /* size 0x34 */

extern Slot D_800CE108[];

extern u8 D_800CDB10[];

extern s32 D_800C4880;

void func_80097BDC(s32 idx, s16 val);
u8 func_80097C1C(s32 i);
void func_80097C30(u8 a0);
u8 func_80097C54(void);
void func_80097C60(void);
s32 func_80097C94(void);
void func_80097CBC(s32 slot, s32 i, s32 *a, s32 *b, s32 *c);
void func_80097D18(s32 slot, s32 i, u8 a, u8 b, s32 c);
u8 func_80097D68(s32 i);

#endif /* MUSIC_H */
