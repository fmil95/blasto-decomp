#ifndef DRAWBLF_H
#define DRAWBLF_H

/*
 * drawblf.c: BLF background drawing.
 */

#include "blasto.h"
#include "scriptapi.h"

typedef struct Entity Entity;

typedef struct Game9C
{
    /* 0x000 */ u8 unk0[0x44];
    /* 0x044 */ s32 unk44;
    /* 0x048 */ u8 *unk48;
    /* 0x04C */ u8 unk4C[0x50 - 0x4C];
    /* 0x050 */ Entity *unk50;
    /* 0x054 */ u8 *unk54;
    /* 0x058 */ u8 unk58[0xA4 - 0x58];
    /* 0x0A4 */ s32 unkA4;
    /* 0x0A8 */ s32 unkA8;
    /* 0x0AC */ u8 unkAC[0x110 - 0xAC];
    /* 0x110 */ s32 unk110;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ u8 unk120[0x12C - 0x120];
    /* 0x12C */ s16 unk12C;
    /* 0x12E */ s16 unk12E;
    /* 0x130 */ s16 unk130;
    /* 0x132 */ u8 unk132[0x1C0 - 0x132];
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ u8 unk1C4[0x234 - 0x1C4];
    /* 0x234 */ s32 unk234;
    /* 0x238 */ u8 unk238[0x2EC - 0x238];
    /* 0x2EC */ s32 unk2EC;
    /* 0x2F0 */ s32 unk2F0;
    /* 0x2F4 */ s32 unk2F4;
    /* 0x2F8 */ s32 unk2F8;
} Game9C;

/* Entry of the Game9C object list (0x50 head). */
struct Entity
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ Entity *next;
    /* 0x18 */ Entity *prev;
    /* 0x1C */ u8 unk1C[0x28 - 0x1C];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 unk2C[0xA0 - 0x2C];
    /* 0xA0 */ s16 unkA0;
};

extern Game9C *D_800CDC9C;

extern s32 D_800CDC34;

extern u8 D_801F7300[];

void func_8009BC28(void *a, s32 b, s32 c);

void func_800529D8(void *fn, s32 a, s32 b);

void func_80068F54(void);

void func_8006788C(void);

void func_80069804(void);

extern u8 *D_800CCE34;

void func_800685F8(void);

void func_8003C8CC(s32 a);

void func_8009BD9C(void *a);

s32 func_80067880(void);
void func_80067F78(s32 a, s32 *b);
void func_8006833C(s32 a);
s32 func_80068368(void *a);
void func_8006885C(s32 a, s32 b);
void func_800694E0(s32 a, s32 *b);
void func_80069954(s32 a, s32 *b);
s32 func_8006C9FC(void);
s32 func_8006CA28(void);
s32 func_8006CA4C(void);
void func_8006CC10(void);
void func_8006CC18(void);
void func_8006DE88(void);
void func_8006DE90(void);
void func_8006DE98(void);
void func_8006DEA0(void);

#endif /* DRAWBLF_H */
