#ifndef MEMCARD_H
#define MEMCARD_H

/*
 * memcard.c: memory card access (events, directory, file read / write /
 * delete).
 */

#include "engine.h"

/* State of a memory card slot. */
typedef struct CardSlot
{
    /* 0x0 */ s8 unk0; /* func_800435A0 result */
    /* 0x1 */ s8 unk1; /* free blocks? */
    /* 0x2 */ s8 status;
    /* 0x3 */ u8 unk3;
} CardSlot;

/* A directory entry of a memory card (libcard). */
typedef struct CardDirEntry
{
    /* 0x00 */ char name[0x18];
    /* 0x18 */ s32 unk18; /* 0xAAAAA after the last entry */
    /* 0x1C */ u8 unk1C[0x28 - 0x1C];
} CardDirEntry;

/* ---- .sdata ------------------------------------------------------------- */
extern char D_8008353C[]; /* "*" */

/* ---- small .bss (COMMON) ------------------------------------------------ */
/* Software card events (end of I/O, error, timeout, new card). */
extern s32 D_80083A88;
extern s32 D_80083A8C;
extern s32 D_80083A90;
extern s32 D_80083A94;
/* Hardware card events. */
extern s32 D_80083A98;
extern s32 D_80083A9C;
extern s32 D_80083AA0;
extern s32 D_80083AA4;

/* ---- defined by the data blobs ------------------------------------------ */
extern CardSlot D_80083BB0[2];
extern CardDirEntry D_801BACF0[]; /* the directory of the card being read */
#ifdef PLATFORM_PC
/* cardPaths is an anonymous struct defined after its uses: reach it under
 * another name the linker maps onto it. */
extern u8 pcalias_cardPaths[];
#pragma comment(linker, "/alternatename:_pcalias_cardPaths=_cardPaths")
#endif
#ifdef PLATFORM_PC
#define D_800797E8 ((char **)((u8 *)pcalias_cardPaths + 0x0))
#else
extern char *D_800797E8[2];       /* "bu00:", "bu10:" */
#endif

/* Shift-JIS punctuation and the ASCII characters they stand for. */
extern u16 D_800797FC[34];
extern u8 D_80079840[33];

/* Shift-JIS ranges for digits, upper and lower case letters: pairs of
 * (first Shift-JIS code, first ASCII character). */
#ifdef PLATFORM_PC
#define D_800797F0 ((u16 *)((u8 *)pcalias_cardPaths + 0x8))
#else
extern u16 D_800797F0[];
#endif
#ifdef PLATFORM_PC
#define D_800797F2 ((u16 *)((u8 *)pcalias_cardPaths + 0xA))
#else
extern u16 D_800797F2[];
#endif

void func_80042C48(void);
void func_80042DDC(void);
s16 func_80042ECC(void);
void func_80042F40(void);
s16 func_80042F88(void);
void func_80042FFC(void);
CardSlot *func_80043044(s32 port);
s16 func_800431F8(s32 port);
s16 func_80043344(s32 port);
s16 func_8004344C(s32 port);
s32 func_8004355C(s32 port);
s16 func_800435A0(s32 port);
s16 func_8004361C(s32 port);
void func_80043698(s32 port);
s16 func_800436D0(CardDirEntry *dir, s32 port, s32 *freeBlocks);
s16 func_8004380C(CardDirEntry *entry, s32 port, u8 *buf);
s32 func_80043838(CardDirEntry *entry, s32 port);
void func_800438A0(s32 port, u8 mode);
s16 func_800439A4(CardDirEntry *entry, u8 *buf, s32 size, s32 port);
s16 func_80043AAC(CardDirEntry *entry, char *name, void *data, s32 size, s32 port);
void func_80043CA4(u8 *icon, char *name);
u8 func_80043D08(u16 *src, char *dst, u8 *header);
u8 func_80043DE4(u32 c);
void func_80043EB0(char *src, u8 *dst);
s32 func_80043F2C(u8 c);

#endif /* MEMCARD_H */
