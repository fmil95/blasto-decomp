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

struct PlayerEntity;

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
    u8 unk484[0x4E0 - 0x484];
    s16 unk4E0;
    s16 unk4E2;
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

extern void func_8008B988(void *a, s16 b);

extern void func_8008BAC8(void *a, s16 b);

typedef struct Rect3
{
    s16 x;
    s16 y;
    s16 z;
} Rect3;

struct PlayerEntity *func_8008E160(struct PlayerEntity *shooter, s32 weapon, s32 joint, SVECTOR *offset);

extern s16 func_800945B4(u8 a);
s32 func_80094714(void);
s32 func_80094F70(void);
extern char D_800CD60C[];
extern char D_800CD5AC[];
extern char D_800CD63C[];
extern char D_800CD644[];
extern char D_800CD64C[];
extern u8 D_800C42DA;
extern s32 D_800100B8;
extern void func_800927A0(void);
extern s32 func_8003ED60(void *a);
extern void func_8009927C(s32 a);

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

/* An object pushed around by a moving platform. */
typedef struct Pushed
{
    u8 unk0[0x1C];
    struct Pushed *unk1C;
    u8 unk20[0x24 - 0x20];
    s32 unk24;
    u8 unk28[0x110 - 0x28];
    s32 unk110;
    u8 unk114[0x1F4 - 0x114];
    s32 unk1F4;
    s32 unk1F8;
    s32 unk1FC;
    u8 unk200[0x206 - 0x200];
    s16 unk206;
    u8 unk208[0x224 - 0x208];
    s32 unk224;
    s32 unk228;
    s32 unk22C;
    u8 unk230[0x2B4 - 0x230];
    s32 unk2B4;
    u8 unk2B8[0x384 - 0x2B8];
    s16 unk384;
    u8 unk386[0x39C - 0x386];
    s32 unk39C;
    u8 unk3A0[0x3E4 - 0x3A0];
    s16 unk3E4;
} Pushed;

extern void func_80095D6C(Pushed *a, s32 force, s32 mode, s32 *dir);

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

extern s32 D_800CD400;
extern u8 D_800C42B0[];
extern char D_800CD61C[];
extern char D_800CD554[];
extern s32 func_80062D60(void *a, char *b, char *c, s32 d);
extern void func_80062E50(s32 a, s32 b, s32 c);
extern s32 func_8007798C(void);
extern void func_80073464(s32, s32, s32, s32);
extern s32 func_8008DED0(u8 *a, u8 *b, s16 c, s32 d, s32 e);
extern char *D_800C4800[];
extern s32 func_80041B8C(void *a, void *b);
extern SVECTOR D_800CD654;
extern s32 func_80097FE0();
extern void func_80097F9C();
extern void func_80083C44(s32, VECTOR *, s32, s32);
extern void func_80087A90();
extern void func_80087CB0();
extern u8 *D_800CDCC4;
extern MATRIX D_801F4788;
s32 func_800871A8(s32 *a, s16 *b, long *sxy);
extern s16 D_800CDD42;
extern char D_800CD4B8[];

extern u8 D_800C4CE8[];
extern u8 D_800C429C[];
extern const char D_80035910[];
extern const char D_8003592C[];
extern s32 D_800C4804[];
extern char *D_800C4820[];
extern char D_800CD694[];
extern void func_800A1528(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void func_800A14BC(s32 r, s32 g, s32 b);
extern void func_800A23B0(s32 x, s32 y, char *s, s32 d);
extern u8 *func_8003F728(s32 a, s32 b);

#endif /* ACTORDRAW_H */
