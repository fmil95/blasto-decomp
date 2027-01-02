#ifndef ACTOR_H
#define ACTOR_H

/*
 * actor.c: actor behaviour: movement, AI and script commands on the current actor.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

struct PlayerEntity;

typedef struct Owner
{
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ struct Entry *list;
    /* 0x4C */ u8 pad4C[0x54 - 0x4C];
    /* 0x54 */ s32 unk54;
    /* 0x58 */ u8 *unk58;
    /* 0x5C */ u8 pad5C[0x60 - 0x5C];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ u8 pad64[0x90 - 0x64];
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 pad94[0x184 - 0x94];
    /* 0x184 */ s32 unk184;
    /* 0x188 */ u8 pad188[0x1F0 - 0x188];
    /* 0x1F0 */ VECTOR unk1F0;
    /* 0x200 */ u8 pad200[0x260 - 0x200];
    /* 0x260 */ s32 unk260;
    /* 0x264 */ u8 pad264[0x328 - 0x264];
    /* 0x328 */ s32 unk328;
    /* 0x32C */ u8 pad32C[0x474 - 0x32C];
    /* 0x474 */ s32 unk474;
    /* 0x478 */ u8 pad478[0x4E0 - 0x478];
    /* 0x4E0 */ s16 unk4E0;
} Owner;

typedef struct ActBody
{
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ s32 unk60;
    /* 0x064 */ u8 pad64[0x154 - 0x64];
    /* 0x154 */ s16 unk154;
    /* 0x156 */ u8 pad156[0x1E4 - 0x156];
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ u8 pad1F0[0x1F4 - 0x1F0];
    /* 0x1F4 */ VECTOR unk1F4;
    /* 0x204 */ u8 pad204[0x224 - 0x204];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ s32 unk228;
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ u8 pad230[0x2B4 - 0x230];
    /* 0x2B4 */ s32 unk2B4;
    /* 0x2B8 */ u8 pad2B8[0x2C4 - 0x2B8];
    /* 0x2C4 */ s32 unk2C4;
    /* 0x2C8 */ u8 pad2C8[0x31C - 0x2C8];
    /* 0x31C */ s32 unk31C;
    /* 0x320 */ u8 pad320[0x350 - 0x320];
    /* 0x350 */ s16 unk350;
    /* 0x352 */ s16 unk352;
    /* 0x354 */ s16 unk354;
    /* 0x356 */ u8 pad356[0x364 - 0x356];
    /* 0x364 */ u8 *unk364;
    /* 0x368 */ u8 pad368[0x384 - 0x368];
    /* 0x384 */ s16 unk384;
    /* 0x386 */ u8 pad386[0x484 - 0x386];
    /* 0x484 */ s16 unk484;
} ActBody;

typedef struct Entry
{
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ struct Entry *next;
    /* 0x020 */ u8 pad20[0x138 - 0x20];
    /* 0x138 */ s32 ref[3];
} Entry;

extern Owner *D_800CDC9C;

extern void func_8005B710(void *a, s32 b, s32 c);

extern void func_8003FBF8(void *a, s32 b);

extern void func_8004D5E0(void *a, void *b);

extern void func_8004D6A4(s32 a);

extern void func_8007A8A4(s32 a, s32 b);

extern s32 func_80041C48(s32 a, s32 b);

extern void func_8005B520(s32 a, s32 b, s32 c, s32 d, s32 e);

extern void func_8007A98C(s32 a, s32 b);

extern u8 *func_800589CC(void *p, s32 n);

extern void func_8004BE8C(struct PlayerEntity *entity);

extern void func_80062D60(s32 a, u8 *b, u8 *c, s32 d);

extern u8 D_800CCD68[];

extern u8 D_800CCD70[];

extern void func_8007A3B4(s32 a, s32 b);

extern s32 func_8007A5EC(s32 a, s32 b, s32 c);

extern void func_8007A814(s32 a, s32 b);

extern void func_80092290(struct PlayerEntity *entity);

extern void func_80091244(u8 *p);

extern s32 D_801F43A0[];

extern s32 D_801F43A4;

extern s32 D_801F43A8;

extern s32 D_801F43AC;

extern s32 D_801F43B0;

extern s32 func_80080D58(s32 a, s32 b, s32 c, s32 d);

extern void func_80062540(s32 a, s32 b, s32 c, s32 *d, s32 e);

extern void func_8006371C(void *a, s32 b, u32 c);

#define AXIS_NEAR(i, lim) ((a[i] - b[i] >= 0 ? a[i] - b[i] : b[i] - a[i]) < (lim))

s32 func_80040678(s32 a);
void func_800406F4(void);
void func_80040720(s32 a);
void func_80040750(s32 a);
s32 func_80040780(s32 *p, s32 lo, s32 hi);
void func_800407BC(u8 *p, s32 a, s32 mask, s32 c);
void func_80040810(void);
s32 func_800408F4(u8 *a, u8 *b);
void func_80041130(void);
s32 func_80041810(s32 a, s32 b, s32 range);
s32 func_80041AA4(s32 *a, s32 *b);
s32 func_80041B8C(s32 *a, s32 *b);
void func_80041CCC(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 func_80041D04(s32 a, s32 b, s32 t);
s32 func_80041D28(s32 a, s32 b, s32 t);
void func_80041DA0(s32 *d, s32 *a, s32 *b, s32 t0, s32 t1);
void func_80041E30(s16 *d, s16 *a, s32 *b, s32 t0, s32 t1);
void func_80041EC0(s16 *d, s16 *a, s16 *b, s32 t);
s32 func_80042D9C(s16 *p);
void func_8004B548(u8 *p);
void func_8004B5A4(u8 *p);
void func_8004B62C(void);
void func_8004BE14(u8 *p);
void func_8004BE64(u8 *p);
s32 func_8004D378(u8 *p);
s32 func_8004D560(void);
void func_8004D588(void);
void func_8004D5A8(void);
void func_8004D5B0(void);
void func_8004D5B8(void);
s32 func_8004D5C0();
void func_8004D5C8();
void func_8004D5D0(void);
void func_8004D5D8(void);
void func_8004DA68(u8 *a, s32 b);

typedef struct Slot
{
    /* 0x0 */ s32 a;
    /* 0x4 */ s32 b;
    /* 0x8 */ s32 c;
    /* 0xC */ s32 d;
} Slot;

typedef struct Actor
{
    /* 0x000 */ u8 pad0[0xD0];
    /* 0x0D0 */ s32 f0D0;
    /* 0x0D4 */ u8 pad0D4[0x114 - 0xD4];
    /* 0x114 */ s32 v114[4];
    /* 0x124 */ u8 pad124[0x16C - 0x124];
    /* 0x16C */ s32 f16C;
    /* 0x170 */ s32 f170;
    /* 0x174 */ s32 f174[3];
    /* 0x180 */ u8 pad180[0x184 - 0x180];
    /* 0x184 */ s32 pos[3];
    /* 0x190 */ u8 pad190[0x1F4 - 0x190];
    /* 0x1F4 */ s32 f1F4[3];
    /* 0x200 */ u8 pad200[0x224 - 0x200];
    /* 0x224 */ s32 f224;
    /* 0x228 */ s32 f228;
    /* 0x22C */ s32 f22C;
    /* 0x230 */ u8 pad230[0x2B4 - 0x230];
    /* 0x2B4 */ s32 f2B4;
    /* 0x2B8 */ u8 pad2B8[0x37C - 0x2B8];
    /* 0x37C */ u32 flags;
    /* 0x380 */ u32 flags2;
    /* 0x384 */ s16 f384;
} Actor;

typedef struct Obj
{
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ s32 f60;
    /* 0x064 */ u8 pad64[0xC8 - 0x64];
    /* 0x0C8 */ s32 fC8;
    /* 0x0CC */ u8 padCC[0x224 - 0xCC];
    /* 0x224 */ s32 f224;
    /* 0x228 */ u8 pad228[0x22C - 0x228];
    /* 0x22C */ s32 f22C;
    /* 0x230 */ u8 pad230[0x23C - 0x230];
    /* 0x23C */ s16 f23C;
    /* 0x23E */ u8 pad23E[0x240 - 0x23E];
    /* 0x240 */ s16 f240;
    /* 0x242 */ u8 pad242[0x288 - 0x242];
    /* 0x288 */ s32 f288;
    /* 0x28C */ u8 pad28C[0x2B4 - 0x28C];
    /* 0x2B4 */ s32 f2B4;
    /* 0x2B8 */ u8 pad2B8[0x384 - 0x2B8];
    /* 0x384 */ s16 f384;
    /* 0x386 */ u8 pad386[0x394 - 0x386];
    /* 0x394 */ s16 f394;
} Obj;

typedef struct Game
{
    /* 0x000 */ u8 pad0[0x54];
    /* 0x054 */ Obj *obj;
    /* 0x058 */ u8 pad58[0x328 - 0x58];
    /* 0x328 */ s32 f328;
    /* 0x32C */ u8 pad32C[0x474 - 0x32C];
    /* 0x474 */ s32 f474;
} Game;

typedef struct Act
{
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ struct Act *next;
    /* 0x020 */ u8 pad20[0x2C - 0x20];
    /* 0x02C */ u8 *target;
    /* 0x030 */ u8 pad30[0xA0 - 0x30];
    /* 0x0A0 */ void (*update)(struct Act *);
    /* 0x0A4 */ u8 padA4[0x100 - 0xA4];
    /* 0x100 */ s32 f100;
    /* 0x104 */ s32 f104;
    /* 0x108 */ s32 f108;
    /* 0x10C */ u8 pad10C[0x110 - 0x10C];
    /* 0x110 */ s32 f110;
    /* 0x114 */ u8 pad114[0x168 - 0x114];
    /* 0x168 */ s32 f168;
    /* 0x16C */ u8 pad16C[0x198 - 0x16C];
    /* 0x198 */ s32 f198;
    /* 0x19C */ s32 f19C;
    /* 0x1A0 */ s32 f1A0;
    /* 0x1A4 */ u8 pad1A4[0x1E4 - 0x1A4];
    /* 0x1E4 */ s32 f1E4[3];
    /* 0x1F0 */ u8 pad1F0[0x1F4 - 0x1F0];
    /* 0x1F4 */ s32 f1F4[3];
    /* 0x200 */ u8 pad200[0x20A - 0x200];
    /* 0x20A */ s16 f20A;
    /* 0x20C */ u8 pad20C[0x27C - 0x20C];
    /* 0x27C */ s32 f27C;
    /* 0x280 */ u8 pad280[0x37C - 0x280];
    /* 0x37C */ s32 f37C;
    /* 0x380 */ u8 pad380[0x394 - 0x380];
    /* 0x394 */ s16 f394;
    /* 0x396 */ s16 f396;
    /* 0x398 */ u8 pad398[0x470 - 0x398];
    /* 0x470 */ s16 f470;
    /* 0x472 */ u8 pad472[0x482 - 0x472];
    /* 0x482 */ u16 f482;
} Act;

typedef struct Node
{
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u16 tblOff;
    /* 0x04 */ u16 child;
    /* 0x06 */ u8 end;
    /* 0x07 */ u8 pad7[0x1C - 7];
} Node;

extern s32 D_801F486C;
extern s32 D_801F4214;
extern void func_8009B3A0();
extern Act *D_800CCFA0;
extern s32 func_8005EE74();
s32 func_8004B634(u8 *a, u8 *b, s32 mode);
extern VECTOR D_800BFDA4;
extern void func_80042288(struct PlayerEntity *camera);
extern s32 D_800CDC40;
extern s32 D_800CDC44;
extern void func_8005DA28();
extern void func_80040038();
extern void func_8004AB10(u8 *p);
extern s32 func_8007798C();
extern void func_80078260();
extern void func_80073464();
extern s32 func_80083C44();

extern s16 D_800CDD5A;
extern s16 D_800CDD5C;
extern u16 D_800CDD42;
extern s16 D_800CDD44;
extern s32 D_801F72F0[];
extern s32 D_801F8600[];
extern VECTOR D_800D4168;
extern s32 D_800D416C;
extern s32 D_800D4170;
extern s32 D_801F20A4;
extern s32 D_801F20A8;
s32 csqrt(s32 a);

extern u8 D_800CCDA4[];
void func_8008C1D0(void *a, void *b, s32 c);
void func_8009A4B0(s32 a, s16 b);
s32 func_80077904(void);

typedef struct ActMap
{
    u8 pad0[0x50];
    u8 *unk50;
} ActMap;

typedef struct ActEnt
{
    u8 pad0[0x2C];
    s32 unk2C;
    u8 pad30[0x48 - 0x30];
    ActMap *unk48;
    u8 pad4C[0x60 - 0x4C];
    struct ActEnt *unk60;
    u8 pad64[0x110 - 0x64];
    s32 unk110;
    s32 unk114;
    u8 pad118[0x206 - 0x118];
    s16 unk206;
    u8 pad208[0x224 - 0x208];
    s32 unk224;
    s32 unk228;
    s32 unk22C;
    u8 pad230[0x298 - 0x230];
    s32 unk298;
    u8 pad29C[0x2C0 - 0x29C];
    s32 unk2C0;
    u8 pad2C4[0x384 - 0x2C4];
    s16 unk384;
    u8 pad386[0x396 - 0x386];
    u16 unk396;
    u8 pad398[0x3AC - 0x398];
    u8 unk3AC;
    u8 pad3AD[0x3E4 - 0x3AD];
    s16 unk3E4;
    s16 unk3E6;
    u8 pad3E8[0x3EC - 0x3E8];
    s16 unk3EC;
    u8 pad3EE[0x470 - 0x3EE];
    s16 unk470;
} ActEnt;

s32 func_8004A5A0(ActEnt *a, ActEnt *b, s32 mode);

extern s32 D_800BFDB4[];
extern s32 D_800100B8;
extern u8 D_800BFD34[];

#endif /* ACTOR_H */
