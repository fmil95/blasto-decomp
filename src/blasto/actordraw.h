#ifndef ACTORDRAW_H
#define ACTORDRAW_H

/*
 * actordraw.c: actor and bonus drawing with the GTE.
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

extern Hdr16 *D_800CDC64;

typedef struct Node
{
    u8 unk0[0x1C];
    struct Node *next;
    u8 unk20[0x64 - 0x20];
    void *unk64;
} Node;

typedef struct Outer
{
    u8 unk0[0x48];
    Node *unk48;
    u8 unk4C[0x54 - 0x4C];
    Inner *unk54;
    u8 unk58[0x60 - 0x58];
    s32 frame;
    u8 unk64[0x90 - 0x64];
    s32 unk90;
    u8 unk94[0x122 - 0x94];
    s16 unk122;
    u8 unk124[0x15C - 0x124];
    s16 unk15C;
    s16 unk15E;
    u8 unk160[0x166 - 0x160];
    s16 unk166;
    u8 unk168[0x480 - 0x168];
    s32 unk480;
} Outer;

extern Outer *D_800CDC9C;

typedef struct ActorSub
{
    u8 unk0[0x1C];
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
} ActorSub;

typedef struct Actor
{
    u8 unk0[0x44];
    s32 unk44;
    u8 unk48[0x54 - 0x48];
    ActorSub *unk54;
    u8 unk58[0x1E4 - 0x58];
    u8 unk1E4[0x30];
    u8 unk214[0x22C - 0x214];
    SVECTOR unk22C;
    u8 unk234[0x38C - 0x234];
    s32 unk38C;
    u8 unk390[0x39C - 0x390];
    u8 unk39C;
    u8 unk39D[0x3E8 - 0x39D];
    VECTOR unk3E8;
    s32 unk3F8;
    s32 unk3FC;
    s32 unk400;
    u8 unk404[0x450 - 0x404];
    s32 unk450;
} Actor;

s32 func_8008CD6C(void);

extern void func_8008B988(void *a, s16 b);

extern void func_8008BAC8(void *a, s16 b);

typedef struct Rect3
{
    s16 x;
    s16 y;
    s16 z;
} Rect3;

s32 func_8008E160(s32 a, s32 b, s32 c, Rect3 *r);

extern s16 func_800945B4(u8 a);

extern s32 func_80063918(void *a, s32 b);

extern void *func_8003DEC4(s32 a);

extern void func_8004FD0C(s32 a, MATRIX *m, s32 c);

extern s32 func_80052BB8();

extern s32 D_800CCE34;

typedef struct Entity
{
    u8 unk0[0x28];
    s32 unk28;
    s32 unk2C;
} Entity;

extern Entity *func_8003EDE4(s32 a, s32 b);

extern void func_80095D6C(void *base, s32 a, s32 b, void *c);

s32 func_80094F4C(void);
s32 func_80095800(void);
s32 func_80095830(void);
s32 func_80095888(void);
s32 func_800958B8(void);
s32 func_80095930(void);
s32 func_800959F4(void);
s32 func_80095A88(void);
void func_80095A90(s32 a0, SVECTOR *v, s32 a2, VECTOR *out, s32 a4);
s32 func_80095C48(void);
s32 func_800961DC(void);

#endif /* ACTORDRAW_H */
