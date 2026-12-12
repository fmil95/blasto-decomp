#ifndef CDSTREAM_H
#define CDSTREAM_H

/*
 * cdstream.c: CD-ROM streaming (XA audio).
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

typedef struct Loc
{
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} Loc;

typedef struct Entry12
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Entry12;

extern Entry12 D_800CE448[];

extern s32 D_801F9A80[];

extern u8 D_800CE49C[];

#define BCD(x) (((x) >> 4) * 10 + ((x) & 0xF))

extern s16 D_800CE4A8[];

extern s32 func_800513F0(s32 a, s32 b, s32 c);

void func_80097D90(void);
void func_80097E5C(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80097F38(void);
void func_80097F70(void);
void func_80097F9C(void);
s32 func_80097FE0(void);
s32 func_80097FEC(void);
s32 func_80097FF8(void);
s32 func_80098004(Loc *p);
u_char *func_80098084(s32 sector, u_char *pos);
void func_8009815C(void);
void func_80098190(s32 intr, u_char *result);
void func_8009836C(s32 cmd, s32 a1);
s32 func_80098784(void);
s32 func_800987AC(void);

typedef struct StreamCue
{
    s32 id;
    s32 unk4;
    s32 unk8;
} StreamCue;
extern StreamCue *D_800CDE88;
extern s32 D_800CDCB0;
extern s32 D_800C1578[];
extern s16 D_800C15F4[][40];
extern StreamCue D_801F5328[];
extern StreamCue D_801F5628[];
extern StreamCue D_800D0D80[];
extern StreamCue D_801F1A10[];
extern StreamCue D_801F9840[];
extern StreamCue D_801F44E0[];
extern StreamCue *D_800CD6C8;
extern StreamCue *D_800CD6CC;
extern StreamCue *D_800CD6D0;
extern s16 D_800C4944[][2];
void func_8009B3A0(void);
void func_80063528();
void func_800713AC();
s32 func_80073360(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e);
s16 func_8007452C(s32 p, s16 a, s16 b);
void func_800983BC(s32 id, s32 b);
s32 func_8009858C(void);

#endif /* CDSTREAM_H */
