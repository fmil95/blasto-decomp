#ifndef CARDAI_H
#define CARDAI_H

/*
 * cardai.c: the memory card screens (load, save, delete, format).
 */

#include "frontend.h"
#include "../engine/memcard.h"
#include "draw.h"
#include "texture.h"

/* A save file: this header, then the data. */
typedef struct CardFile
{
    /* 0x00 */ u32 magic; /* 0xDEADBEEF */
    /* 0x04 */ char name[0x10];
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 checksum;
    /* 0x1C */ u8 valid;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ s16 title;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21[3];
} CardFile; /* size 0x24 */

/* The save titles found on a card. */
typedef struct CardTitle
{
    /* 0x00 */ char name[0x21];
} CardTitle;

/* After the 0x200-byte icon block of the save buffer. */
typedef struct CardBlockHeader
{
    /* 0x00 */ s32 size;  /* bytes of save files */
    /* 0x04 */ s32 count; /* save files */
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 buttons[12];
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u32 magic; /* 0xBABEFACE */
} CardBlockHeader;        /* size 0x2C */

/* ---- .rodata ------------------------------------------------------------ */
extern const char D_80034CF0[];
extern const char D_80034D04[];
extern const char D_80034D10[];
extern const char D_80034D1C[];
extern const char D_80034D28[];
extern const char D_80034D34[];
extern const char D_80034D40[];
extern const char D_80034D4C[];
extern const char D_80034D58[];
extern const char D_80034D6C[];
extern const char D_80034D7C[];
extern const char D_80034D88[];
extern const char D_80034D98[];
extern const char D_80034DA4[];
extern const char D_80034DB0[];
extern const char D_80034DBC[];
extern const char D_80034DD0[];
extern const char D_80034DDC[];

/* .rodata defined after func_8003FC88 (whose literals come before it). */
extern const char D_80034E14[];
extern const char D_80034E28[];
extern const char D_80034E3C[];
extern const char D_80034E54[];
extern const char D_80034E68[];
extern const char D_80034E80[];
extern const char D_80034E9C[];
extern const char D_80034EBC[];
extern const char D_80034ED4[];
extern const char D_80034EEC[];
extern const char D_80034F0C[];
extern const char D_80034F20[];
extern const char D_80034F48[];
extern const char D_80034F54[];
extern const char D_80034F68[];
extern const char D_80034F80[];
extern const char D_80034F90[];
extern const char D_80034F9C[];
extern const char D_80034FB0[];
extern const char D_80034FC0[];
extern const char D_80034FD0[];
extern const char D_80034FE4[];
extern const char D_80034FF8[];
extern const char D_8003500C[];
extern const char D_8003501C[];
extern const char D_80035028[];
extern const char D_80035040[];
extern const char D_80035054[];
extern const char D_80035068[];
extern const char D_80035078[];
extern const char D_80035088[];
extern const char D_8003509C[];
extern const char D_800350AC[];
extern const char D_800350B8[];
extern const char D_800350DC[];
extern const char D_800350EC[];
extern const char D_800350F8[];

/* ---- .sdata (defined at the end of cardai.c) ---------------------------- */
extern char *D_800834A4;
extern char D_800834A8[];
extern char *D_800834B0;
extern char D_800834B4[];
extern char D_800834BC[];
extern s32 D_800834C4;
extern char D_800834C8[];
extern char *D_800834D0;
extern char D_800834D4[];
extern char *D_800834DC;
extern char *D_800834E0;
extern char *D_800834E4;
extern char *D_800834E8;
extern char *D_800834EC;
extern char *D_800834F0;
extern u8 D_800834F4;
extern void *D_800834F8;
extern u8 D_800834FC[2];
extern s16 D_800834FE; /* selected save, -1: none */
extern char D_80083500[];
extern char D_80083508[];
extern char D_80083510[];
extern char D_80083514[];
extern u8 D_80083517;
extern u8 D_80083518;
extern u8 D_80083519;
extern char D_8008351C[];
extern char D_80083524[];
extern char D_80083528[];
extern char D_8008352C[];
extern char D_80083534[];

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s16 D_80083A40; /* sprites in D_80083A30 */
extern s8 D_80083A58;
extern u8 D_80083A64;
extern s16 D_80083A68;
extern s8 D_80083A6C; /* card check delay */
extern s16 D_80083A70;
extern s16 D_80083A74;
extern u8 D_80083A34; /* 1: saving, 0: loading */
extern u8 D_80083A44;
extern u8 D_80083A48;
extern u8 D_80083A4C;
extern u8 D_80083A50;
extern u8 D_80083A54;
extern u8 D_80083A5C;
extern u8 D_80083A60;
extern s16 D_80083A78;
extern void *D_80083A38;
extern CardFile *D_80083A3C;
extern u8 D_80083A7C;
extern u8 D_80083BA8;
extern void *D_80083C18;
extern s32 D_80083C48;
extern u8 D_80083C14;
extern u8 *D_80083C98;      /* save headers read from the card */
extern u8 *D_80083A2C;      /* the card's Blasto file */
extern Sprite **D_80083A30; /* the memory card screen sprites */
extern u8 D_80083C4C;
extern u8 D_80083C54;
extern s32 *D_80083CA0; /* the memory card pictures */
extern s16 D_80083D0C;
extern void *D_80083A80;
extern s8 D_80083BD4;
extern u8 *D_80083A1C; /* the card's Blasto file (load screen) */
extern u8 D_80083A20;
extern u8 D_80083A24;
extern u8 D_80083A28;
extern s8 D_80083CFC;
extern CardSlot *D_80083A08;
extern u8 D_80083A0C;
extern u8 D_80083A10;
extern u8 D_80083A14;
extern u8 D_80083A18;

/* ---- defined by the data blobs ------------------------------------------ */
extern ArtEntry D_80079750[9];
extern SpriteLayout D_800795FC[];
extern CardTitle D_801BC3D8[];
extern u8 D_801BED50[]; /* directory index of each save found */
#ifdef PLATFORM_PC
#define D_800100B0 ((u16 *)((u8 *)BOOT_PARAMS + 0xB0))
#else
extern u16 D_800100B0[];
#endif

/* The memory card screen states. */
extern void (*D_80079798[])(s32 port, u8 *state, s16 *next);

/* Full-screen fade of the card screens (as in main.c). */
extern POLY_F4 D_80083F18[2];
extern POLY_F4 D_80083F60[2];
extern POLY_F4 D_80083F90[2];
extern POLY_FT4 D_80083E78[2][2]; /* the card screen background */
extern DR_MODE D_80083F48[2];

s16 func_8003E198(u8 saving, u8 b, void *c);
void func_8003E514(u8 *state);
void func_8003EA54(void);
void func_8003ED0C(void);
void func_8003EDB0(void);
void func_8003EDD4(s16 *next);
void func_8003F4C4(s32 port, u8 *state, s16 *next);
u8 func_8003F554(s8 step);
void func_8003F744(s16 a, void *b, s32 c);
void func_8003F75C(s32 port, u8 *done, s16 *next);
void func_8003F7E4(void);
void func_8003F918(s32 port_, u8 *state_, s16 *next_);
s16 func_8003FA3C(s32 port, u8 state);
void func_8003FC88(u16 *src, char *dst, u8 *header);
void func_8003FE10(s32 port, u8 *state, s16 *next);
void func_8003FF54(s32 port, u8 *state);
void func_80040068(s32 port, u8 *state);
void func_80040198(s32 port, u8 *state, s16 *next);
void func_80040968(s32 port, u8 *state, s16 *next);
void func_80040AEC(s32 port, u8 *state, s16 *next);
s16 func_80040D54(CardDirEntry *entry, s32 port, s16 *next);
void func_80040E68(s32 port, u8 *state);
void func_80040EC8(s32 port, u8 *state);
void func_80040FE4(s32 port, u8 *state);
void func_800410A8(s32 port, u8 *state);
void func_80041210(s32 port, u8 *state, s16 *next);
void func_80041428(s32 port, u8 *state);
void func_80041530(s32 port, u8 *state, s16 *next);
void func_80041D3C(s32 port, u8 *state);
void func_80041E34(s32 port_, u8 *state_, s16 *next);
s16 func_800422AC(u8 *data, CardFile *file);
void func_80042320(s32 port, u8 *state);
u8 func_80042420(s32 port);
void func_80042478(s32 port, u8 *state, s16 *next);
void func_80042914(CardFile *file);
u8 func_800429E8(void);
void func_80042AF4(void);

#endif /* CARDAI_H */
