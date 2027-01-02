#ifndef LEVGRID_H
#define LEVGRID_H

/*
 * levgrid.c: level loading and the level grid.
 */

#include "blasto.h"
#include "psyq.h"

struct PlayerEntity;

typedef struct Owner
{
    /* 0x00 */ u8 unk0[0x48];
    /* 0x48 */ u32 flags;
} Owner;

typedef struct Script
{
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ Owner *volatile owner;
    /* 0x14 */ u8 unk14[0x40 - 0x14];
    /* 0x40 */ s32 result;
} Script;

typedef struct Obj
{
    /* 0x00 */ u8 unk0[0x3C];
    /* 0x3C */ void *unk3C;
} Obj;

typedef struct Entry
{
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u32 flags;
    /* 0x10 */ u8 b10;
    /* 0x11 */ u8 b11;
    /* 0x12 */ u8 b12;
    /* 0x13 */ u8 b13;
    /* 0x14 */ u8 unk14[4];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 unk1A[0x28 - 0x1A];
} Entry; /* size 0x28 */

typedef struct Handle
{
    /* 0x00 */ struct Handle *prev;
    /* 0x04 */ struct Handle *next;
    /* 0x08 */ u8 sym;
    /* 0x09 */ u8 sym2;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 bits[5];
    /* 0x10 */ s32 *unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
} Handle;

typedef struct Entry16
{
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} Entry16;

typedef struct Named
{
    /* 0x00 */ char name[8];
    /* 0x08 */ u8 b8;
    /* 0x09 */ u8 b9;
    /* 0x0A */ u8 bA;
    /* 0x0B */ u8 padB;
} Named; /* size 0xC */

typedef struct Sym
{
    /* 0x00 */ char name[8];
    /* 0x08 */ u8 count;
} Sym; /* size 9 */

typedef struct List
{
    /* 0x00 */ s32 count;
    /* 0x04 */ struct Handle *head;
} List;

typedef struct Cell16
{
    /* 0x00 */ s32 unkC;
    /* 0x04 */ s32 unk10;
    /* 0x08 */ s32 unk14;
    /* 0x0C */ s32 unk18;
} Cell16;

typedef struct Block
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ Cell16 cells[0x100];
    /* 0x100C */ u8 unk100C[0x1174 - 0x100C];
    /* 0x1174 */ VECTOR unk1174[3];
    /* 0x11A4 */ s32 unk11A4[3];
} Block; /* size 0x11B0 */

typedef struct Flags
{
    /* 0x00 */ u8 unk0[0x50];
    /* 0x50 */ u8 *flags;
} Flags;

typedef struct Face
{
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ u16 bits;
    /* 0x08 */ s16 ax;
    /* 0x0A */ s16 ay;
    /* 0x0C */ s16 az;
    /* 0x0E */ u16 flags;
    /* 0x10 */ s16 bx;
    /* 0x12 */ s16 by;
    /* 0x14 */ s16 bz;
    /* 0x16 */ u16 pad16;
    /* 0x18 */ s16 cx;
    /* 0x1A */ s16 cy;
    /* 0x1C */ s16 cz;
} Face;

typedef struct Body
{
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ struct Body *next;
    /* 0x20 */ u8 unk20[0x24 - 0x20];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 unk28[0x48 - 0x28];
    /* 0x48 */ Flags *unk48;
    /* 0x4C */ u8 unk4C[0x60 - 0x4C];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ Pad64 *unk64;
    /* 0x68 */ u8 unk68[0xC8 - 0x68];
    /* 0xC8 */ s32 unkC8;
    /* 0xCC */ s32 unkCC;
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ s32 unkD4;
    /* 0xD8 */ Face *unkD8;
    /* 0xDC */ u8 unkDC[0x110 - 0xDC];
    /* 0x110 */ u32 unk110;
    /* 0x114 */ u32 unk114;
    /* 0x118 */ Face *unk118;
    /* 0x11C */ Face *unk11C;
    /* 0x120 */ Face *unk120;
    /* 0x124 */ u8 unk124[0x126 - 0x124];
    /* 0x126 */ s16 unk126;
    /* 0x128 */ s16 unk128;
    /* 0x12A */ s16 unk12A;
    /* 0x12C */ u8 unk12C[0x12E - 0x12C];
    /* 0x12E */ s16 unk12E;
    /* 0x130 */ s16 unk130;
    /* 0x132 */ s16 unk132;
    /* 0x134 */ u8 unk134[0x138 - 0x134];
    /* 0x138 */ s32 unk138;
    /* 0x13C */ s32 unk13C;
    /* 0x140 */ s32 unk140;
    /* 0x144 */ u8 unk144[0x148 - 0x144];
    /* 0x148 */ struct Body *unk148;
    /* 0x14C */ struct Body *unk14C;
    /* 0x150 */ struct Body *unk150;
    /* 0x154 */ s16 unk154;
    /* 0x156 */ s16 unk156;
    /* 0x158 */ s32 unk158;
    /* 0x15C */ s32 unk15C;
    /* 0x160 */ s32 unk160;
    /* 0x164 */ u8 unk164[0x16C - 0x164];
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ s32 unk170;
    /* 0x174 */ s32 unk174;
    /* 0x178 */ s32 unk178;
    /* 0x17C */ s32 unk17C;
    /* 0x180 */ u8 unk180[0x184 - 0x180];
    /* 0x184 */ s32 unk184;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ u8 unk190[0x194 - 0x190];
    /* 0x194 */ s32 unk194;
    /* 0x198 */ u8 unk198[0x1E4 - 0x198];
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ u8 unk1F0[0x1F4 - 0x1F0];
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ u8 unk200[0x204 - 0x200];
    /* 0x204 */ u16 unk204;
    /* 0x206 */ s16 unk206;
    /* 0x208 */ s16 unk208;
    /* 0x20A */ s16 unk20A;
    /* 0x20C */ u8 unk20C[0x20E - 0x20C];
    /* 0x20E */ s16 unk20E;
    /* 0x210 */ u8 unk210[0x214 - 0x210];
    /* 0x214 */ s32 unk214;
    /* 0x218 */ s32 unk218;
    /* 0x21C */ s32 unk21C;
    /* 0x220 */ u8 unk220[0x224 - 0x220];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ s32 unk228;
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ u8 unk230[0x234 - 0x230];
    /* 0x234 */ SVECTOR unk234;
    /* 0x23C */ SVECTOR unk23C;
    /* 0x244 */ u8 unk244[0x2B4 - 0x244];
    /* 0x2B4 */ s32 unk2B4;
    /* 0x2B8 */ u8 unk2B8[0x324 - 0x2B8];
    /* 0x324 */ s32 unk324;
    /* 0x328 */ u8 unk328[0x35C - 0x328];
    /* 0x35C */ s32 unk35C;
    /* 0x360 */ u8 unk360[0x364 - 0x360];
    /* 0x364 */ s32 unk364;
    /* 0x368 */ u8 unk368[0x384 - 0x368];
    /* 0x384 */ s16 unk384;
    /* 0x386 */ u8 unk386[0x3E6 - 0x386];
    /* 0x3E6 */ s16 unk3E6;
    /* 0x3E8 */ u8 unk3E8[0x3EE - 0x3E8];
    /* 0x3EE */ s16 unk3EE;
    /* 0x3F0 */ u8 unk3F0[0x470 - 0x3F0];
    /* 0x470 */ s16 unk470;
    /* 0x472 */ u8 unk472[0x47C - 0x472];
    /* 0x47C */ s16 unk47C;
    /* 0x47E */ u8 unk47E[0x482 - 0x47E];
    /* 0x482 */ s16 unk482;
} Body;

typedef struct Actor
{
    /* 0x00 */ u8 unk0[0x50];
    /* 0x50 */ Handle *unk50;
} Actor;

typedef struct Level
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ struct Level *unk14;
    /* 0x18 */ u8 unk18[0x38 - 0x18];
    /* 0x38 */ Flags *unk38;
    /* 0x3C */ u8 *unk3C;
    /* 0x40 */ Handle *unk40;
    /* 0x44 */ u8 unk44[0x50 - 0x44];
    /* 0x50 */ Entry *entries;
    /* 0x54 */ u8 unk54[0x84 - 0x54];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 unk88[0x12C - 0x88];
    /* 0x12C */ s32 unk12C;
    /* 0x130 */ u8 unk130[0x1E4 - 0x130];
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ u8 unk1F0[0x22C - 0x1F0];
    /* 0x22C */ u16 unk22C;
    /* 0x22E */ u16 unk22E;
    /* 0x230 */ u16 unk230;
} Level;

typedef struct Node
{
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ NodeSrc *unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ void (*unk14)(s32, s32);
    /* 0x18 */ u8 unk18[4];
    /* 0x1C */ void (*unk1C)(s32, s32);
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ struct Node *next;
    /* 0x38 */ u8 unk38[4];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
} Node;

typedef struct Ctx
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20[0x3C - 0x20];
    /* 0x3C */ u16 unk3C;
    /* 0x3E */ u16 unk3E;
    /* 0x40 */ u16 unk40;
    /* 0x42 */ u8 unk42[0x44 - 0x42];
    /* 0x44 */ Tree *unk44;
    /* 0x48 */ Body *unk48;
    /* 0x4C */ u8 unk4C[0x54 - 0x4C];
    /* 0x54 */ Body *unk54;
    /* 0x58 */ Player *unk58;
    /* 0x5C */ u8 unk5C[0x60 - 0x5C];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ u8 unk64[0x84 - 0x64];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 unk88[0x90 - 0x88];
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 unk94[0xA0 - 0x94];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ u8 unkAC[0xB4 - 0xAC];
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ s32 unkC0;
    /* 0xC4 */ u8 unkC4[0x134 - 0xC4];
    /* 0x134 */ s16 unk134;
    /* 0x136 */ s16 unk136;
    /* 0x138 */ s16 unk138;
    /* 0x13A */ s16 unk13A;
    /* 0x13C */ s16 unk13C;
    /* 0x13E */ s16 unk13E;
    /* 0x140 */ s16 unk140;
    /* 0x142 */ s16 unk142;
    /* 0x144 */ s16 unk144;
    /* 0x146 */ s16 unk146;
    /* 0x148 */ s16 unk148;
    /* 0x14A */ s16 unk14A;
    /* 0x14C */ u8 unk14C[0x154 - 0x14C];
    /* 0x154 */ s16 unk154;
    /* 0x156 */ s16 unk156;
    /* 0x158 */ u8 unk158[0x170 - 0x158];
    /* 0x170 */ s32 unk170;
    /* 0x174 */ u8 unk174[0x184 - 0x174];
    /* 0x184 */ s32 unk184;
    /* 0x188 */ u8 unk188[0x1C8 - 0x188];
    /* 0x1C8 */ s32 unk1C8;
    /* 0x1CC */ u8 unk1CC[0x1F0 - 0x1CC];
    /* 0x1F0 */ s32 unk1F0;
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ u8 unk200[0x220 - 0x200];
    /* 0x220 */ s32 unk220[3];
    /* 0x22C */ u8 unk22C[0x260 - 0x22C];
    /* 0x260 */ s32 unk260;
    /* 0x264 */ u8 unk264[0x2E0 - 0x264];
    /* 0x2E0 */ s32 unk2E0;
    /* 0x2E4 */ u8 unk2E4[0x2F8 - 0x2E4];
    /* 0x2F8 */ s32 unk2F8;
    /* 0x2FC */ u8 unk2FC[0x310 - 0x2FC];
    /* 0x310 */ s32 unk310;
    /* 0x314 */ u8 unk314[0x31C - 0x314];
    /* 0x31C */ s32 unk31C;
    /* 0x320 */ s32 unk320;
    /* 0x324 */ u8 unk324[0x470 - 0x324];
    /* 0x470 */ s32 unk470;
    /* 0x474 */ u8 unk474[0x488 - 0x474];
    /* 0x488 */ s32 unk488;
} Ctx;

#ifdef PLATFORM_PC
/* No global register variables on PC: an ordinary global instead. */
extern Script *script;
#else
register Script *script asm("s7");
#endif

/* Script call arguments in the scratchpad (same layout as scriptapi.h). */
typedef struct ScriptArg
{
    /* 0x00 */ s32 type;
    /* 0x04 */ void *ptr;
    /* 0x08 */ s32 value;
    /* 0x0C */ u8 unkC[0x1C - 0xC];
} ScriptArg; /* size 0x1C */

#define ARG(i) (((ScriptArg *)SCRATCHPAD_ADDR(0))[i].value)

extern s32 D_800CDC4C;

extern s16 D_800100AC;

extern Level *D_800CDC64;

extern Ctx *D_800CDC9C;

void func_80040CE8(void);

s32 func_80055BD4(void);

s32 func_8005B73C(struct PlayerEntity *entity, s32 mask,
                  s32 (*contact)(struct PlayerEntity *mover, struct PlayerEntity *hit, s32 mode));

void func_80057E38(Handle *h, u32 n, s32 val);

Handle *func_800589CC(void *a, s32 b);

void func_8003FBF8(void *a, s32 b);

void func_8009B3A0();

s32 func_8006371C(s32 a, s32 b, s32 c);

extern Level *D_800CDC6C;

s32 func_80052A40();

void func_800516DC(s32 a);

s32 func_800579C4(u8 *p);

extern Named D_801F7400[];

extern Sym D_801FC458[];

extern const char D_80034E40[];

void func_8009BEA4(char *s);

void *func_8009BDC0(s32 size, s32 a);

void func_80054BAC(u8 *p, s32 a);

extern s32 D_801F4310[];

extern u8 D_800C1CB0[];

s32 func_8005AD00(struct PlayerEntity *entity, VECTOR *start, VECTOR *ray, s32 kind, s32 flags);

void func_8009BC28(void *dst, void *src, s32 n);

void func_8005757C();

void func_800528C8();

extern u8 D_800C1D02[];

s32 func_8007A73C(Sym *s);

extern char D_800CCE94[];

extern char D_800CCE9C[];

typedef struct Slot2C
{
    /* 0x00 */ Tree *obj;
    /* 0x04 */ u8 unk4[0x18 - 4];
    /* 0x18 */ s32 pos[3];
    /* 0x24 */ u8 unk24[0x28 - 0x24];
    /* 0x28 */ s32 flags;
} Slot2C; /* size 0x2C */

extern Slot2C D_801F44B0[];
extern VECTOR D_801F86B0;
extern VECTOR D_801F86C0;
extern VECTOR D_801F4390;

typedef s32 (*ColCB)(Body *, Body *, s32);

Body *func_80058EF8(Body *a, Body *b, ColCB cb, s32 idx);

extern Body *D_801F3BE8[];

extern Body *D_801F4688[];

s32 func_80041AA4(void *a, void *b);

void func_8009BD9C(void *p);
extern s32 *func_8009BD2C();

s32 func_80053700(char *name);
void func_800537A0(u8 id);
void func_8005382C(void);
void func_80053834(Handle *h, List *list);
void func_8005391C(Tree *a, Tree *b);
void func_8005398C(void);
void func_800539B8(Actor *a);
void func_80053A90(void);
void func_80053A98(void);
void func_80053E98(Handle *h);
void func_800548FC(void);
Block *func_80054904(void);
void func_80054998(void);
void func_800549A0(void);
void func_800549A8(Obj *obj);
void func_800549D8(void);
void func_800549E0(void);
void func_800549E8(void);
s32 func_800549F0(void);
void func_800549F8(void);
void func_80054A00(void);
s32 func_80054A08(char *name);
Named *func_80054A9C(char *name);
s32 func_80054B18(char *name);
void func_80054EB0(char *name, s32 kind);
void func_80054F94(char *obj);
void func_8005504C(char *obj);
s32 func_800550F8(char *name);
Handle *func_800551A8(List *list, char *name);
void func_80055538(Tree *t);
void func_800555D0(s32 unused, Tree *t);
void func_80055858(void);
void func_80055860(void);
s32 func_80055868(void);
void func_80055870(void);
void func_80055878(void);
void func_80055880(void);
s32 func_80055888(char *name);
void func_80055970(void);
void func_80055978(s32 i, s32 *out, Level *lv);
void func_800559EC(void);
void func_800559F4(void);
void func_800559FC(void);
void func_80055A04(void);
void func_80055A0C(void);
void func_80055A14(void);
void func_80055A1C(void);
void func_80055A24(void);
void func_80055A2C(void);
void func_80055A34(void);
void func_80055C40(void);
s32 func_80055C60(void);
s32 func_80055CB0(void);
void func_80055CFC(Actor *a, s32 t);
void func_80055D58(void);
s32 func_80055D60(char *name);
void func_800566B8(Tree *t);
s32 func_800576C4(void);
Tree *func_80057800(char *name);
void func_800579AC(void);
void func_800579B4(void);
s32 func_800579BC(void);
u8 *func_80057A08(u8 *p);
void func_80057D08(Actor *a, s32 x, s32 y, s32 z);
s32 func_80057D9C(Handle *s, u32 n);
void func_80057FB4(Handle *slot);
void func_80058004(void);
void func_8005800C(void);
void func_80058014(void);
void func_8005801C(void);
s32 func_800588EC(void);
s32 func_80058944(void);
void func_8005899C(void);
void func_800589A4(void);
void func_800589AC(void);
void func_800589B4(void);
void func_800589BC(void);
void func_800589C4(void);
s32 func_80058B94(void);
void func_80058B9C(Body *b, s32 *lo, s32 *hi);
void func_80058C2C(Body *b, s32 *lo, s32 *hi);
Body *func_80058D3C(void);
s32 func_80059444(s32 a, s32 b);
void func_80059824(Body *a, Body *b);
s32 func_8005999C(s32 *a, s32 *b, s16 *m, s16 *out);
s32 func_8005B46C(s32 a, s32 b, s32 c, s32 d);
void func_8005B520(s32 x, s32 y, s32 z, s32 w, VECTOR *pos);
void func_8005B5C4(s32 a, s32 b);
void func_8005B710(s32 a, s32 b, s32 c);
s32 func_8005D530(void);
s32 func_8005D564(void);
s32 func_8005D578(void);
s32 func_8005D598(void);
s32 func_8005D5C8(void);
void func_8005D614(void);
void func_8005D61C(void);
void func_8005D624(void);
void func_8005D62C(void);
s32 func_8005D634(void);
s32 func_8005D6A0(void);
s32 func_8005D714(void);
s32 func_8005D780(void);
void func_8005D828(Tree *t, s32 id);

extern u8 *D_800CCE34;
void func_800529D8(void *fn, s32 a, s32 b);
void func_80053AA0();
void func_80053C3C();
#ifdef PLATFORM_PC
void func_800A5778(void *o);
#else
void func_800A5778(void);
#endif
u8 *func_8006CA64(s32 x, s32 y, Tree *t);
void func_80056738();

typedef struct LinkRec
{
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 unk1C[0x80 - 0x1C];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ u8 unk8C[0x94 - 0x8C];
    /* 0x94 */ char name[8];
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ char name2[8];
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ u8 unkAC[0xB8 - 0xAC];
} LinkRec;

/* The level grid header: cell counts, origin and cell size. */
typedef struct LinkSrc
{
    /* 0x00 */ s32 w;
    /* 0x04 */ u8 unk4[0x8 - 0x4];
    /* 0x08 */ s32 d;
    /* 0x0C */ s32 x0;
    /* 0x10 */ u8 unk10[0x14 - 0x10];
    /* 0x14 */ s32 z0;
    /* 0x18 */ s32 sx;
    /* 0x1C */ u8 unk1C[0x20 - 0x1C];
    /* 0x20 */ s32 sz;
    /* 0x24 */ u8 unk24[0x34 - 0x24];
    /* 0x34 */ s32 count;
} LinkSrc;

typedef struct LinkLv
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 unk18[0x20 - 0x18];
    /* 0x20 */ LinkSrc *src;
    /* 0x24 */ u8 *cells;
    /* 0x28 */ u8 unk28[0x2C - 0x28];
    /* 0x2C */ LinkRec *recs;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 unk34[0x3C - 0x34];
    /* 0x3C */ List *list;
    /* 0x40 */ u8 unk40[0x48 - 0x40];
    /* 0x48 */ Handle *cur;
    /* 0x4C */ s16 *unk4C;
    /* 0x50 */ u8 *seen;
    /* 0x54 */ u8 unk54[0x64 - 0x54];
    /* 0x64 */ s32 *unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ u8 unk74[0x78 - 0x74];
    /* 0x78 */ s32 unk78;
    /* 0x7C */ u8 unk7C[0x80 - 0x7C];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 unk88[0x94 - 0x88];
    /* 0x94 */ s32 unk94;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ u8 unk9C[0xA0 - 0x9C];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ u8 unkA4[0x10C - 0xA4];
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ s32 unk110;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ VECTOR unk11C;
    /* 0x12C */ s32 unk12C;
} LinkLv;

s32 func_80055E20(List *list, s32 unused, LinkLv *lv, u8 *data, s32 full);

typedef struct LinkPath
{
    char s[0x1A];
} LinkPath;

typedef struct LinkEnt
{
    /* 0x00 */ char name[12];
    /* 0x0C */ char sub[12];
    /* 0x18 */ s16 a;
    /* 0x1A */ s16 b;
} LinkEnt;

#define ACT(off, T) (*(T *)(e + (off)))

#define CTX_U16(off) (*(u16 *)((u8 *)D_800CDC9C + (off)))

extern const char D_80034E14[];
extern char D_800CCEA4[];
extern char D_800CCEAC[];
extern char D_800CCEB4[];
extern char D_800CCEBC[];
extern char D_800CCEC4[];
extern char D_800CCEC8[];
extern char D_800CCED0[];
extern const char D_80034E70[];
extern const char D_80034EC0[];
extern const char D_80034E7C[];
extern char D_800CCED8[];
extern char D_800CCEDC[];
extern char D_800CCEE4[];
extern char D_800CCEEC[];
extern char D_800CCEF0[];
extern char D_800CCEF4[];
extern char D_800CCEFC[];
extern char D_800CCF04[];
extern const char D_80034E90[];
extern const char D_80034ECC[];
extern const char D_80034EE4[];
extern const char D_80034EFC[];
extern char D_800CCF10[];
extern char D_800CCF18[];
extern char D_800CCF20[];
extern char D_800CCF24[];
extern char D_800CCF2C[];
extern char D_800CCF34[];
extern char D_800CCF3C[];
extern char D_800CCF44[];
extern char D_800CCF4C[];
extern s32 D_800CDE50;
extern s32 *D_800CDE40;
extern char D_800CCF54[];
extern char D_800CCF5C[];
extern char D_800CCF64[];
extern const LinkPath D_80034F08;
extern char D_800CCF6C[];
extern LinkEnt D_801FBE88[];

extern void func_8004DF88();
extern void func_80085774();
extern s32 func_8003DEC4();
extern s32 func_8003B5DC();
extern s32 func_80053F34();
extern u8 *func_8003F728();
extern void func_8004BE64();
extern s32 func_8006308C();
extern s32 func_80062D60();
extern s32 func_80052990();
extern s32 func_800542FC();
extern void func_80052780();
extern void func_80051B88();
extern s32 func_80098AA8();
extern s32 func_800989D0();
extern void func_80050D18();
extern void func_80050E50();
extern void func_80052FC8();
extern void func_80063528();
extern s32 func_80050BAC();
extern s32 func_80052C10();
extern void func_80051168();
extern void func_800512E8();

typedef struct LoadState
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 state;
} LoadState;

typedef struct LoadCmd
{
    u8 *obj;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 offset;
} LoadCmd;

#endif /* LEVGRID_H */
