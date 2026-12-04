#ifndef ENGINE_H
#define ENGINE_H

/*
 * Code shared by FRONTEND.EXE and the game executables (BLASTO.EXE,
 * BABES.EXE).
 */

#include "common.h"
#include "psyq.h"

/* The game state. */
typedef struct GameState
{
    /* 0x000 */ u8 unk0[0x54];
    /* 0x054 */ s32 unk54;
    /* 0x058 */ u8 unk58[0x60 - 0x58];
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 unk64[0x122 - 0x64];
    /* 0x122 */ s16 unk122; /* set while a message is printed */
    /* 0x124 */ u8 unk124[0x164 - 0x124];
    /* 0x164 */ s16 unk164; /* in the memory card screens */
    /* 0x166 */ s16 unk166; /* no messages */
    /* 0x168 */ u8 unk168[0x23C - 0x168];
    /* 0x23C */ s32 unk23C;
    /* 0x240 */ u8 unk240[0x260 - 0x240];
    /* 0x260 */ s32 unk260;
    /* 0x264 */ u8 unk264[0x4E8 - 0x264];
} GameState; /* size 0x4E8 */

extern GameState *D_80083C04;

/* A name and an id (D_8007950C: the save game titles). */
typedef struct NamedId
{
    /* 0x00 */ char name[0x10];
    /* 0x10 */ u8 id;
} NamedId; /* size 0x11 */

extern NamedId D_8007950C[];

/* ---- memcard.c --------------------------------------------------------- */

/* State of a memory card slot. */
typedef struct CardSlot
{
    /* 0x0 */ s8 unk0; /* func_800435A0 result */
    /* 0x1 */ s8 unk1; /* free blocks? */
    /* 0x2 */ s8 status;
    /* 0x3 */ u8 unk3;
} CardSlot;

extern CardSlot D_80083BB0[2];

/* A directory entry of a memory card (libcard). */
typedef struct CardDirEntry
{
    /* 0x00 */ char name[0x18];
    /* 0x18 */ s32 unk18; /* 0xAAAAA after the last entry */
    /* 0x1C */ u8 unk1C[0x28 - 0x1C];
} CardDirEntry;

extern CardDirEntry D_801BACF0[]; /* the directory of the card being read */

s16 func_80042ECC(void);
CardSlot *func_80043044(s32 port);
s16 func_800431F8(s32 port);
s16 func_80043344(s32 port);
s32 func_8004355C(s32 port);
s16 func_800435A0(s32 port);
s16 func_8004361C(s32 port);
void func_80043698(s32 port);
s16 func_8004344C(s32 port);
s16 func_800436D0(CardDirEntry *dir, s32 port, s32 *freeBlocks);
void func_800438A0(s32 port, u8 mode);
s16 func_8004380C(CardDirEntry *entry, s32 port, u8 *buf);
s32 func_80043838(CardDirEntry *entry, s32 port);
s16 func_800439A4(CardDirEntry *entry, u8 *buf, s32 size, s32 port);
s16 func_80043AAC(CardDirEntry *entry, char *name, void *data, s32 size, s32 port);
void func_80043CA4(u8 *icon, char *name);
u8 func_80043D08(u16 *src, char *dst, u8 *header);
void func_80043EB0(char *title, u8 *dst);

/* ---- heap.c ------------------------------------------------------------ */

/* A free block of the heap; allocated blocks have a one-word header
 * (0xAA << 24 | size) in front of them. */
typedef struct HeapBlock
{
    /* 0x0 */ struct HeapBlock *next;
    /* 0x4 */ struct HeapBlock *prev;
    /* 0x8 */ u32 size;
} HeapBlock;

void func_8003D10C(char *message);
void func_8003D12C(void);
void func_8003D134(void);
void func_8003D13C(void);
void func_8003D144(HeapBlock *heap, u32 size);
void func_8003D19C(void);
s32 func_8003D1A4(void);
u32 func_8003D2DC(void);
u32 func_8003D308(void);
u32 func_8003D348(void);
void func_8003D3A0(void *ptr);
void *func_8003D6EC(u32 size, s32 b);
void func_8003D9C4(void *dst, void *src, s32 size);
void func_8003DAC0(void);
void *func_8003DAC8(u32 size, s32 b, s32 clear);
void func_8003DB38(void *ptr);
void *func_8003DB5C(u32 count, u32 size);
void *func_8003DB88(void *ptr, u32 size);
void func_8003DC40(char *message);
void func_8003DCB0(char *message);
void *func_8003DD48(void *ptr);

#endif /* ENGINE_H */
