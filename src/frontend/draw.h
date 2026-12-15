#ifndef DRAW_H
#define DRAW_H

/*
 * draw.c: sprites, ordering tables and the drawing helpers.
 */

#include "frontend.h"

/* A sprite of the front end (func_80059C98). */
typedef struct Sprite
{
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s32 flags; /* 0x10: hidden, 0x20: animated */
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ u8 u0;
    /* 0x21 */ u8 v0;
    /* 0x22 */ u8 u1;
    /* 0x23 */ u8 v1;
    /* 0x24 */ char name[0x10];
    /* 0x34 */ struct Sprite *next;
} Sprite; /* size 0x38 */

#define SPRITE_HIDDEN 0x10

/* Where and how a sprite is cut from its picture and drawn. */
typedef struct SpriteLayout
{
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 animated;
    /* 0x13 */ u8 unk13;
} SpriteLayout; /* size 0x14 */

/* A sprite slot (62 of them, handle = index + 1). */
typedef struct
{
    /* 0x00 */ s32 pos[3];
    /* 0x0C */ s32 flags;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s32 unk14 : 16;
    /* 0x14 */ s32 unk16 : 10;
    /* 0x14 */ s32 gen : 6; /* bumped on every allocation */
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ u8 layout;
    /* 0x1D */ u8 u;
    /* 0x1E */ u8 v;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 r;
    /* 0x22 */ u8 g;
    /* 0x23 */ u8 b;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s16 pos2[4][4]; /* [i][3]: tpage, clut, width, height */
} SpriteSlot;                  /* size 0x48 */

/* How a slot is cut and animated. */
typedef struct
{
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6; /* frames */
    /* 0x08 */ s16 unk8; /* frame delay */
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s32 image;
    /* 0x10 */ s32 flags;
} SlotLayout; /* size 0x14 */

typedef struct
{
    s32 unk0;
    u8 unk4[0x10];
} LayoutEntry;

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern u32 D_8008388C; /* slots 1-32 in use */
extern u32 D_80083890; /* slots 33-62 in use */
extern s32 D_800837AC; /* Sprite list */
extern s32 D_800837B0;
extern s32 D_80083894;
extern s32 D_800838B0;
extern s32 D_800838B4;
extern s32 D_800838C0;
extern s32 D_800838C4;
extern s32 D_800838C8;
extern s32 D_800838CC;
extern s32 D_800838D4;
extern s32 D_800838DC;

/* ---- defined by the data blobs ------------------------------------------ */
extern SpriteSlot D_80086D40[];
extern SpriteSlot D_80086D88[]; /* D_80086D40 + 1 */
extern u8 D_80086DA4[][0x48];   /* D_80086D40[1].layout */
extern SlotLayout D_8007A5B0[];
#ifdef PLATFORM_PC
#define D_8007A5B1 ((u8(*)[0x14])((u8 *)D_8007A5B0 + 0x1))
#else
extern u8 D_8007A5B1[][0x14];    /* D_8007A5B0[i].h */
#endif
#ifdef PLATFORM_PC
#define D_8007A5B2 ((u8(*)[0x14])((u8 *)D_8007A5B0 + 0x2))
#else
extern u8 D_8007A5B2[][0x14];    /* D_8007A5B0[i].unk2 */
#endif
#ifdef PLATFORM_PC
#define D_8007A5B3 ((u8(*)[0x14])((u8 *)D_8007A5B0 + 0x3))
#else
extern u8 D_8007A5B3[][0x14];    /* D_8007A5B0[i].unk3 */
#endif
#ifdef PLATFORM_PC
#define D_8007A5BC ((LayoutEntry *)((u8 *)D_8007A5B0 + 0xC))
#else
extern LayoutEntry D_8007A5BC[]; /* D_8007A5B0[i].image */
#endif
extern char D_80083824[];
extern char D_80083898[];
extern char D_800838A0[];
extern char D_800838A8[];
extern char D_800838B8[];
extern char D_800838D0[];
extern u8 D_800838D8[];
#ifdef PLATFORM_PC
#define D_80079A98 (*(u8 *)((u8 *)&D_80079A94 + 0x4))
#else
extern u8 D_80079A98; /* D_80079A94.id (the small font) */
#endif

s32 func_8005718C(s32 a0);
s32 func_80057208(s32 a0, s32 a1);
void func_80057264(void);
void func_8005733C(u8 *a0, u8 *a1);
s32 func_800573D4(s16 a0, s32 a1, s32 a2);
s16 func_80057448(s16 a0, s32 a1);
s16 func_80057474(s16 a0, s32 a1, s32 a2);
s16 func_80057518(s16 a0, s32 a1);
void func_80057544(s32 a0);
void func_8005756C(s32 a0);
s32 func_80057594(s32 a0, u32 a1, s32 a2, s32 a3, s32 a4);
s32 func_8005764C(s32 a0);
s32 func_80057674(s32 a0, s32 *a1);
s32 func_800576DC(s32 a0);
s32 func_80057714(s32 a0, s32 a1);
s32 func_800577B0(s32 a0);
void func_800577E8(SpriteSlot *s, s32 amount, s32 scale, POLY_FT4 *p);
void func_80057890(s32 a0, s32 a1);
void func_800578B4(s32 a0, s32 a1, s32 a2, s32 a3);
s32 func_800578C4(s32 a0, s32 a1, s32 a2, s32 a3);
s32 func_80057934(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80057998(s32 a0);
s32 func_800579DC(s32 a0, s16 a1);
s32 func_80057A40(void);
s32 func_80057A70(s32 a0, s32 a1);
s32 func_80057AF8(SpriteSlot *s, SlotLayout *l, s32 *flags);
s32 func_80057D90(s32 id, s32 *pos, s32 a2);
void func_80057F9C(u32 abr, s32 z);
void func_80058068(s32 a0);
void func_800580B4(Sprite *s);
void func_8005814C(void);
void func_800587DC(MATRIX *m);
s32 func_800592C4(void);
s32 func_80059310(void);
s32 func_80059400(void);
s32 func_80059428(void);
s32 func_80059450(void);
s32 func_8005948C(void);
s32 func_800594C8(void);
s32 func_800595B0(void);
s32 func_80059608(void);
s32 func_80059644(void);
s32 func_80059680(void);
s32 func_800596AC(void);
s32 func_800596E0(void);
s32 func_80059750(void);
Sprite *func_80059C98(char *name);
s32 func_80059D54(s32 a0);
void func_80059D78(void);
s32 func_80059DBC(void);
s32 func_80059EEC(void);
s32 func_80059F14(void);
s32 func_80059F54(void);
s32 func_80059FE4(void);
s32 func_8005A00C(void);
void func_8005A0FC(s32 a0, s32 a1, s32 a2);
void func_8005A1D4(u8 *o, s32 event);
void func_8005A3E4(u8 *o);
s32 func_8005A58C(s32 n, s32 y, s32 shift, s32 c);
void func_8005AB44(void);
void func_8005AD48(s32 value, s32 max);
s32 func_8005AF00(void);
void func_8005AF30(s32 a0);
void func_8005AFA8(s32 a0);
s32 func_8005B05C(void);

#endif /* DRAW_H */
