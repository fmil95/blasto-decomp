#ifndef BGROUND_H
#define BGROUND_H

/*
 * bground.c: background textures.
 */

#include "blasto.h"
#include "scriptapi.h"

typedef struct Entity Entity;

/* Global game state records (D_800CDC6C list, D_800CDC9C singleton). */
typedef struct Game6C Game6C;

struct Game6C
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ Game6C *next;
    /* 0x18 */ u8 unk18[0x78 - 0x18];
    /* 0x78 */ s32 unk78;
    /* 0x7C */ u8 unk7C[0x88 - 0x7C];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ u8 unk8C[0xA0 - 0x8C];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ u8 unkA4[0x10C - 0xA4];
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ s32 unk110;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
};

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

/* Stride-0x28 record table; the symbols below index its fields. */
typedef struct Slot
{
    s16 v;
    u8 pad[0x26];
} Slot;

extern Slot D_800D1200[];

void func_800671CC(char *a, s32 b);

void func_800676A4(char *a);

extern char *D_800BFB2C[];

extern u8 D_801FB411;

extern u8 D_801FB46D;

extern u8 D_801FB412;

extern u8 D_801FB413;

extern u8 D_801FB46E;

extern u8 D_801FB46F;

extern Game6C *D_800CDC6C;

s32 func_8006732C(void);
s32 func_80067388(char *a);
s32 func_80067408(void);
s32 func_80067458(void);
s32 func_80067564(char *a);

typedef struct Quad
{
    s32 a, b, c, d;
} Quad;

extern char D_800CD03C[];
extern const char D_800351D8[];
extern const char D_800351F4[];
extern Slot D_800D11EF[];
extern Slot D_800D11F8[];
extern Slot D_800D11FA[];
extern const char D_80035200[];
extern const char D_80035224[];
extern const char D_80035240[];

extern void func_8006A0E4(Quad q);
extern void func_80052780(char *a, void *cb, void *b, s32 c, char *d, s32 e, s32 f, s32 g, s32 h);

#endif /* BGROUND_H */
