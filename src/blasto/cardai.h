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

extern const u8 D_800363A0[];
extern const u8 D_800363B4[];
extern const u8 D_800363C8[];
extern const u8 D_800363E0[];
extern const u8 D_800365E8[];
extern const u8 D_800365FC[];
extern u8 D_800CD974[];
extern void func_800A0E5C(void);
extern const u8 D_800364D4[];
extern const u8 D_800364E0[];
extern u8 D_801F88E8[];
extern u8 D_801FB4E0[];
extern s16 func_8009D674(CardDirEntry *e, s32 port, void *buf);
void func_8009E6A4(u8 *src, u8 *dst, u8 *a2);
extern const u8 D_8003637C[];
extern const u8 D_8003638C[];
extern u8 D_800C5251[];
extern s32 func_800A2430();
extern const u8 D_800365B4[];
extern const u8 D_800365C4[];
extern const u8 D_800365D0[];
extern u8 D_800C4BA4[];
extern const u8 D_80036610[];
extern const u8 D_80036620[];
extern const u8 D_80036630[];

extern const u8 D_800363F4[];

extern const u8 D_8003640C[];

extern const u8 D_80036428[];

extern const u8 D_80036448[];

extern const u8 D_80036528[];

extern const u8 D_80036368[];
extern const u8 D_80036538[];
extern const u8 D_80036548[];
extern const u8 D_8003655C[];
extern const u8 D_80036350[];
extern s32 func_8009D3C4(s32 a0);

extern const u8 D_80036568[];

extern const u8 D_80036578[];

extern const u8 D_8003658C[];

extern const u8 D_800365A0[];

extern s32 func_800A0788();

extern const u8 D_80036684[];

extern const u8 D_80036690[];

extern const char D_80036644[];
extern const char D_80036650[];
extern const char D_80036674[];

extern s32 func_8009D408();
extern s32 func_8009D484();
extern void func_8009D500();
extern s16 func_8009D80C();

extern s32 func_8009D6A0(char *name, s32 a1);

extern s16 func_8009D914(CardDirEntry *entry, char *name, void *data, s32 size, s32 port);

void func_8009E250(s32 a0, s8 *a1, s16 *a2);
void func_8009E298(void);
void func_8009E2A0(s16 a0, u8 *a1, s32 a2);
void func_8009E2B8(s32 a0, s8 *done, s16 *state);
void func_8009EAB4(s32 a0, s8 *a1);
s16 func_8009F7A0(CardDirEntry *entry, s32 port, s16 *state);
void func_8009FB2C(s32 a0, s8 *a1);
void func_8009FC3C(s32 a0, s8 *a1);
void func_800A018C(void);
void func_800A0194(void);
void func_800A019C(s32 port, s8 *mode_arg);
u8 func_800A0614(u8 *buf, SaveHeader *hdr);
void func_800A0688(s32 a0, s8 *a1);

typedef struct SlotStat
{
    s8 type;
    s8 pad1;
    s8 status;
    u8 count;
} SlotStat;

typedef struct Str14
{
    char c[14];
} Str14;

typedef struct Str18
{
    char c[18];
} Str18;

extern u8 *D_800CDC9C;
extern s32 D_8001002C;
extern s32 D_800CCCC4;
#ifndef PLATFORM_PC
extern u8 D_24700[]; /* a macro on PC (blasto.h) */
#endif
extern u8 *D_800CDCC4;
extern u8 D_800C4CE8[];
extern void (*D_800C4C94[])();
extern SlotStat D_800CDBF0[];
extern const u8 D_8003635C[];
extern const u8 D_800364F4[];
extern const u8 D_8003650C[];
extern const u8 D_8003651C[];
extern void func_800528C8();
extern void func_800A1528();
extern s16 func_800A15E8();
extern void func_8009E078(void *state);
extern POLY_F4 D_800CE5B0[2];
extern POLY_F4 D_800CE5E0[2];
extern POLY_F4 D_800CE568[2];
extern void func_8009DE00();
extern void *func_8009BD2C();
extern SlotStat *func_8009CEAC();
extern s16 func_8009E458(s32 port, u8 mode);
extern void func_800A07E0();

#endif /* CARDAI_H */
