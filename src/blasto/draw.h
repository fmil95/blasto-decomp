#ifndef DRAW_H
#define DRAW_H

/*
 * draw.c: sprite and primitive drawing helpers.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

typedef struct DSub
{
    u8 unk0[0x1C];
    u8 unk1C[0x38 - 0x1C];
    s16 unk38;
    u8 unk3A[0x48 - 0x3A];
    s32 unk48;
    u8 unk4C[0x54 - 0x4C];
    struct DAnim *unk54;
    struct DModel *unk58;
} DSub;

/* A model's placement entry. */
typedef struct DEnt
{
    u8 unk0[0xE];
    u16 unkE;
    u8 unk10[0x16 - 0x10];
    u8 unk16;
} DEnt;

typedef struct DModel
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC[0x1C - 0xC];
    s32 count[20];
    u8 unk6C[0x74 - 0x6C];
    s32 unk74;
    u8 unk78[0x94 - 0x78];
    char name[1];
} DModel;

typedef struct DAnim
{
    u8 unk0[0x90];
    s32 unk90;
} DAnim;

typedef struct DMap
{
    u8 unk0[0x50];
    u8 *unk50;
    u8 unk54[0x88 - 0x54];
    s32 unk88;
} DMap;

typedef struct DCnt
{
    u8 unk0[0x14];
    s32 unk14;
} DCnt;

typedef struct DObj
{
    u8 unk0[0x14];
    struct DObj *next;
    struct DObj *prev;
    struct DObj *unk1C;
    struct DObj *unk20;
    struct DObj *parent;
    struct DObj *child;
    u8 unk2C[0x38 - 0x2C];
    u8 *unk38;
    u8 unk3C[0x48 - 0x3C];
    DMap *unk48;
    u8 unk4C[0x50 - 0x4C];
    DCnt *unk50;
    u8 unk54[0x64 - 0x54];
    DSub *unk64;
    struct DGame *unk68;
    void *unk6C;
    void *unk70;
    void *unk74;
    void *unk78;
    void **unk7C;
    MATRIX mat;
    u8 unkA0[0xC8 - 0xA0];
    s32 unkC8;
    s32 unkCC;
    u8 unkD0[0xE8 - 0xD0];
    s32 unkE8;
    s32 unkEC;
    u8 unkF0[0x104 - 0xF0];
    s32 unk104;
    u8 unk108[0x1F4 - 0x108];
    VECTOR pos;
    s16 unk204;
    s16 unk206;
    s16 unk208;
    s16 unk20A;
    u8 unk20C[0x20E - 0x20C];
    s16 unk20E;
    u8 unk210[0x23C - 0x210];
    SVECTOR rot;
    u8 unk244[0x254 - 0x244];
    s16 unk254;
    s16 unk256;
    s16 unk258;
    u8 unk25A[0x284 - 0x25A];
    s32 unk284;
    u8 unk288[0x2C8 - 0x288];
    s32 unk2C8;
    u8 unk2CC[0x368 - 0x2CC];
    s16 unk368;
    s16 unk36A;
    s16 unk36C;
    u8 unk36E[0x370 - 0x36E];
    u8 unk370;
    u8 unk371;
    u8 unk372;
    u8 unk373;
    s32 unk374;
    u8 unk378[0x3EC - 0x378];
    s16 unk3EC;
    u8 unk3EE[0x3F0 - 0x3EE];
    s32 unk3F0;
    u8 unk3F4[0x45C - 0x3F4];
    s32 unk45C;
    s32 unk460;
    u8 unk464[0x470 - 0x464];
    s16 unk470;
    u8 unk472[0x47A - 0x472];
    s16 unk47A;
    s16 unk47C;
    s16 unk47E;
    s16 unk480;
    s16 unk482;
    s16 unk484;
    s16 unk486;
    s16 unk488;
    s16 unk48A;
    s16 unk48C;
} DObj;

typedef struct DGame
{
    u8 unk0[0x14];
    VECTOR camPos;
    u8 unk24[0x44 - 0x24];
    DObj *unk44;
    DObj *unk48;
    u8 unk4C[0x54 - 0x4C];
    void *unk54;
    u8 unk58[0x164 - 0x58];
    s16 unk164;
    u8 unk166[0x170 - 0x166];
    s32 unk170;
    u8 unk174[0x260 - 0x174];
    s32 unk260;
    u8 unk264[0x2E0 - 0x264];
    s32 unk2E0;
} DGame;

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern DGame *D_800CDC9C;
extern void func_8003F114(MATRIX *m, DObj *o);
extern void func_8003FBF8(DObj *a, s32 b);
extern void func_8003E160(DObj *o, MATRIX *m, s32 a);
extern void func_8003E3A8(DObj *o);
extern void func_8004FE88(DObj *o, MATRIX *m, DSub *sub);
extern void func_80085AE4(DObj *o, MATRIX *m, DSub *sub);
extern void func_8008A760(DObj *o);

extern u8 *D_800CDC64;

extern void func_80087CB0(s32 a, s32 b, s32 c, s32 d);
extern s32 func_80040038(u8 *p);

extern s32 D_800CCC94;
extern s32 D_800CCC98;
extern s32 D_800CCC9C;
void func_8007CC08(void);
void func_80061268(void);

#endif /* DRAW_H */
