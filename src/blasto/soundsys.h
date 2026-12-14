#ifndef SOUNDSYS_H
#define SOUNDSYS_H

/*
 * soundsys.c: sound system: SPU, sound banks (VAB) and sequences.
 */

#include "blasto.h"
#include <libsnd.h>
#include <libspu.h>

/* One slot of the channel table at D_801F9B1A. */
typedef struct ChannelSlot
{
    s16 id;
    u8 unk2[0x1A];
} ChannelSlot; /* size 0x1C */

void *func_8007600C(s32 a, s32 b, s32 c);

void *func_80076138(void *node);
void *func_80075EB0(s32 a, s32 b, s32 c);

s32 func_800513FC(char *name);

Bank *func_800755B8(s32 id);
Bank *func_80075600(s32 id);
Seq *func_80075680(s32 id);
void func_80075500(s16 a, s16 b);

void func_80071508(s16 arg0, s16 arg1);
void func_80071A7C(void);

typedef struct BankEx
{
    s32 unk0;
    BankEntry *entries;
    s32 vab;
    s32 flags;
} BankEx;

void func_80075324(Bank *p, s32 v);
extern BankEntry *D_800CD0C4;

Bank *func_80071038(Bank *bank, u8 *data, s32 size);

extern char D_801F8BD8[];

extern s16 D_800CDAC8[];

extern ChannelSlot D_801F9B1A[8];

s32 func_80070C18(s32 flag);
void func_80070DB8(void);
void func_80070F40(s16 mode);
s16 func_80070F84(void);
Bank *func_80070F90(Bank *bank, u8 *data);
Bank *func_80070FB0(Bank *bank, u8 *addr, u32 size);
s16 func_800712D0(void);
void func_8007132C(s32 a, s32 b, s32 c);
SoundFile *func_80071340(SoundFile *file);
void func_800713AC(s32 a, s32 b, s32 c);
s32 func_800713C0(Seq *seq);
void func_800714F0(u32 *p);
void func_80071CDC(Bank *bank);
void func_80071DC0(Seq *seq);
void func_8007295C(void);
s16 func_800729C8(s32 i);

void func_80075BAC(s16 vol, s32 angle, s16 *out0, s16 *out1, s16 ch);

/* A bank entry copied as words. */
extern u32 D_800C1514[];
typedef struct BankEntryWords
{
    s32 w[6];
} BankEntryWords;

#endif /* SOUNDSYS_H */
