#ifndef MENU_H
#define MENU_H

/*
 * menu.c: options, calibration and status screens.
 */

#include "blasto.h"
#include <boot.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <libapi.h>
#include <libcd.h>
#include <kernel.h>
#include "scriptapi.h"

typedef struct Node
{
    u8 unk0[0x1C];
    struct Node *next;
    u8 unk20[0x64 - 0x20];
    void *unk64;
} Node;

typedef struct SaveNode
{
    struct SaveNode *next;
    u8 unk4[0x14 - 0x4];
    s32 unk14;
} SaveNode;

typedef struct SaveList
{
    s32 count;
    SaveNode *head;
} SaveList;

typedef struct SaveSrc
{
    u8 unk0[0x20];
    struct Dim *unk20;
    u8 unk24[0x3C - 0x24];
    SaveList *unk3C;
    u8 unk40[0x50 - 0x40];
    u8 *unk50;
    u8 *unk54;
    u8 unk58[0x68 - 0x58];
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    u8 unk74[0x78 - 0x74];
    s32 unk78;
} SaveSrc;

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
    u8 unk124[0x136 - 0x124];
    s16 unk136;
    s16 unk138;
    s16 unk13A;
    s16 unk13C;
    s16 unk13E;
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    s16 unk148;
    s16 unk14A;
    s16 unk14C;
    u8 unk14E[0x15A - 0x14E];
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    u8 unk160[0x164 - 0x160];
    s16 unk164;
    s16 unk166;
    s32 unk168;
    u8 unk16C[0x16E - 0x16C];
    u16 unk16E;
    s32 unk170;
    s16 unk174;
    u8 unk176[0x260 - 0x176];
    s32 unk260;
    u8 unk264[0x430 - 0x264];
    u8 unk430[0x40];
    u8 unk470[0x480 - 0x470];
    s32 unk480;
    u8 unk484[0x488 - 0x484];
    SaveSrc *unk488;
    u8 unk48C[0x4E2 - 0x48C];
    s16 unk4E2;
} Outer;

extern Outer *D_800CDC9C;

s32 func_8004D5C0(s32 r, s32 g, s32 b);
void func_8004D5C8(s32 a);
u8 *func_8003ECC0(char *name);
void func_80080924(s32 clut, s32 tpage, s32 a, u32 rgb);
extern char D_800CD9CC[];
extern u8 D_800BFD2B;

extern s16 D_800100B0;

extern u8 D_800C4CE8[];

extern void func_80056410(void);

typedef struct Rec6
{
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Rec6;

typedef struct Flags
{
    u8 unk0[0x50];
    u8 *unk50;
    u8 unk54[0x78 - 0x54];
    s32 unk78;
} Flags;

extern Rec6 D_801F4230[];

extern u32 D_801F5D88[];

typedef struct Dim
{
    s32 unk0;
    u8 unk4[4];
    s32 unk8;
} Dim;

typedef struct Image
{
    u8 unk0[0x20];
    Dim *unk20;
    u8 unk24[0x54 - 0x24];
    u8 *unk54;
    u8 unk58[0x78 - 0x58];
    s32 unk78;
} Image;

typedef struct Rec4
{
    u16 unk0;
    u16 unk2;
} Rec4;

extern Rec4 D_801F8630[];

extern u8 D_801F8210[];

extern s32 D_80010060;

extern s32 D_80010104;

extern s32 D_80010108;

/* Saved-game record at 0x80010100, restored by func_800A617C. */
typedef struct Pair8
{
    s32 a;
    s32 b;
} Pair8;

typedef struct SaveObj
{
    /* 0x0 */ Pair8 unk0;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ s32 unkC;
} SaveObj;

/* A saved object record (same layout as SaveObj). */
typedef SaveObj SaveRec;

typedef struct Header
{
    /* 0x000 */ u32 magic;
    /* 0x004 */ u32 version;
    /* 0x008 */ u32 size;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ u8 unk14[0x40];
    /* 0x054 */ Rec6 unk54[0x20];
    /* 0x114 */ s32 unk114[0xC0];
    /* 0x414 */ u32 unk414[0xF0];
    /* 0x7D4 */ u8 unk7D4[0x3C8];
    /* 0xB9C */ Rec4 unkB9C[0x20];
    /* 0xC1C */ s32 unkC1C;
    /* 0xC20 */ s32 unkC20;
    /* 0xC24 */ s32 unkC24;
    /* 0xC28 */ VECTOR unkC28;
    /* 0xC38 */ SVECTOR unkC38;
    /* 0xC40 */ s32 unkC40;
    /* 0xC44 */ u8 unkC44[0xC48 - 0xC44];
    /* 0xC48 */ s32 unkC48;
    /* 0xC4C */ s32 unkC4C;
    /* 0xC50 */ u32 unkC50;
    /* 0xC54 */ s32 unkC54;
    /* 0xC58 */ s32 unkC58;
    /* 0xC5C */ s32 unkC5C;
    /* 0xC60 */ s32 unkC60;
    /* 0xC64 */ s32 unkC64;
    /* 0xC68 */ s32 unkC68;
    /* 0xC6C */ u8 unkC6C[0xC0];
    /* 0xD2C */ SaveObj unkD2C[1];
} Header;

extern s32 D_800CCFCC;

extern void func_800A1528(s16 a0, s16 a1, s32 a2, s16 a3, u16 a4, s32 a5);

extern void func_800A23B0(s32 a0, s32 a1, s32 a2, s32 a3);

void func_800A2F0C(void);
s32 func_800A515C(void);
void func_800A53C0(void);
void func_800A53C8(void);
s32 func_800A54D0(void);
void func_800A5588(Flags *f);
void func_800A567C(Image *img);
void *func_800A6110(void);
void func_800A656C(void);
s32 func_800A65D8(void);
void func_800A65EC(void);

extern char D_80036E50[];
extern char D_80036E64[];
extern u8 D_801F4788[];
extern s32 D_800100B8, D_800CCFC4, D_800CCFCC, D_800CDDEC;
extern void func_8003EB94();
extern void func_80071F8C();
extern void func_8003AC8C();
extern void func_8003F114();
extern void func_80084794();
extern void func_8008552C();
extern void func_80088B58();
extern void func_80066E14();
extern void func_8006B7A0();
extern void func_80073464();
extern void func_80075468();

typedef struct U16x3
{
    u16 v[3];
} U16x3;

extern U16x3 D_800CDA4C;
extern U16x3 D_800CDA54;
extern u8 D_800C5218[];
extern u8 D_801F6F08[];
extern u16 D_801F4220[];
extern s16 D_800100B2;
extern u8 *D_800CDCC4;
extern s32 D_800CDE80[2];
extern s32 D_800CDC08[2];
extern char D_800CD9B4[];
extern char D_800CD9BC[];
extern char D_800CD9C4[];
extern void func_800A14BC(s32 r, s32 g, s32 b);
extern char *func_800A2760(s32 n);
extern void func_80062D60(void *a, char *b, char *c, s32 d);
void func_8009BC28(void *dst, void *src, s32 size);

void SetPriority(void *p, s32 pbc, s32 pbw);
extern DR_MODE D_800CE610[];
extern DR_MODE D_800CE628[];

typedef struct CalBox
{
    s16 d[4];
} CalBox;

extern CalBox D_800CD9D4;
extern CalBox D_800CD9DC;
extern char D_80036CF4[];
extern char D_80036D0C[];
extern char D_80036D30[];
extern char *D_800C4F6C[];
extern s32 D_800CDDF0;
extern s32 D_800CDDF4;
extern s32 D_800CDDF8;
extern s32 D_800CDDFC;
extern s32 D_801F4060[2][4];
extern s32 D_801F3948[4];
extern s32 D_80010098;
extern s32 D_8001009C;
extern s32 D_800100A0;
extern s32 D_800100A4;
void func_800A3618(void);

#endif /* MENU_H */
