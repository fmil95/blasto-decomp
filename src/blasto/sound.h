#ifndef SOUND_H
#define SOUND_H

/*
 * sound.c: sound effect playback and volume control.
 */

#include "blasto.h"
#include <libsnd.h>
#include <libspu.h>

/* A playing sound: a set of voices (bits of voiceMask) taken from a bank. */
typedef struct Sound
{
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ u8 bank;
    /* 0x03 */ u8 unk3[2];
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7[9];
    /* 0x10 */ s8 voiceCount;
    /* 0x11 */ u8 unk11[3];
    /* 0x14 */ s32 voiceMask;
} Sound;

void func_80097C84(s32 a, s32 b);

void func_80097C94(void);

extern u8 D_801F7240[];

void func_80075BAC(s16 vol, s16 angle, s16 *out0, s16 *out1, s16 ch);

void func_800758C0(u8 *vh, s16 prog, s16 tone, s16 vol, s16 pan, u16 *outL, u16 *outR);

extern void *func_8007600C();

void func_8009BEA4(void *a, void *b, void *c, s32 line);

s16 func_8007452C(Bank *p, s16 a, s16 b);

s16 func_80072BDC(Bank *p, s16 a, s16 b, s16 c);

void func_80074808(Bank *p, s16 a, s16 b, s16 c, s16 d);

void func_80074CE4(Bank *p, s16 a, s16 b, s16 c, s16 d);

s32 func_800730C8(SoundFile *p, s16 a, s16 b, s16 c, s16 d, s32 e);

extern u8 D_8003540C[];

extern u8 D_8003543C[];

extern u8 D_8003544C[];

extern u8 D_80035478[];

extern u8 D_800CD114[];

typedef struct Node
{
    s16 unk0;
    s16 unk2;
    s32 unk4;
    u8 pad8[8];
    u16 unk10;
    u8 pad12[6];
    struct Node *next;
} Node;

Node *func_80075EB0();

typedef struct
{
    s16 a;
    s16 b;
    u8 pad[0x18];
} Item;

extern Item D_801F9B18[];

void func_8007629C(s32);

void func_80070C18(s32);

s32 func_800732F4(SoundFile *p, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f);
s32 func_80073360(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e);
s32 func_800733F8(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f);
s16 func_80073464(s32 id, s16 a, s16 b, s16 c);
void func_800734D8(Bank *bank, s16 idx, s16 vol, s16 pitch);
void func_80073670(s32 id, s16 a, s16 b, s16 c);
void func_800736D4(s32 pause);
void func_800739A8(void);
void func_800744B0(s32 id, s16 a, s16 b, s16 c, s16 d);
s16 func_80074638(s32 id, s16 a, s16 b);
void func_80074C68(s32 id, s16 a, s16 b, s16 c, s16 d);
void func_8007514C(s32 id, s16 a, s16 b, s16 c, s16 d);
s16 func_800751C8(Bank *bank, s16 idx, s16 mode);
s16 func_800752C4(s32 id, s16 a, s16 b);
void func_80075324(Bank *bank, s32 idx);
void func_80075468(s32 a, s16 b);
void func_80075500(s16 type, s16 depth);
Bank *func_800755B8(s32 id);
Bank *func_80075600(s32 id);
s32 func_80075648(void);
s32 *func_80075680(s32 id);
s32 func_80075704(s16 id);
SoundFile *func_80075784(s32 id);
void func_800757C4(Sound *snd, s16 vol, s16 pan);
s16 func_80075B5C(s32 mask, s16 n);
Item *func_800760D0(void);
Node *func_80076138(Node *n);
void func_80076194(s32 *a, s16 b);
void func_8007627C(void);
void func_80076698(void *a);

extern char D_80035368[];
extern char D_80035384[];
extern s32 D_801F9B30;
extern s16 D_801F9B1A;
extern s32 D_801F9B1C;

extern s16 D_800CDAC8[];

s32 func_800513F0();
void func_80097D90(void);
void func_80097E5C();
s32 func_80075E40(s32 arg0, s32 arg1, s32 arg2);

extern char D_8003532C[];
extern char D_8003535C[];

extern char D_80035390[];
extern char D_800353C0[];

extern char D_800353CC[];
extern char D_800352E8[];
extern char D_8003531C[];
extern char D_800353FC[];

typedef struct BlastoSongEntry
{
    /* 0x00 */ char name[0xC];
    /* 0x0C */ s32 ids[8];
    /* 0x2C */ s32 count;
    /* 0x30 */ u8 unk30[0xC];
    /* 0x3C */ char vh[0x14];
} BlastoSongEntry;

extern s32 D_800C1590[];
extern s32 D_800C15A4;
extern s32 D_800C15A8;
extern s32 D_800C1574;
extern BlastoSongEntry D_800C15AC[];
extern s32 *D_800C1554[8];
extern s32 D_801F20B0[];
extern char D_80035504[];
extern s32 D_800CDD9C;

#endif /* SOUND_H */
