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
    /* 0x000 */ u8 unk0[0x14];
    /* 0x014 */ s32 unk14; /* camera position */
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ u8 unk20[0x54 - 0x20];
    /* 0x054 */ s32 unk54;
    /* 0x058 */ struct Player *unk58; /* the player (FRONTEND: particle.c) */
    /* 0x05C */ s32 unk5C;
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 unk64[0x70 - 0x64];
    /* 0x070 */ s32 stickX; /* analog sticks */
    /* 0x074 */ s32 stickY;
    /* 0x078 */ s32 stick2X;
    /* 0x07C */ s32 stick2Y;
    /* 0x080 */ u8 unk80[0x90 - 0x80];
    /* 0x090 */ s32 unk90;
    /* 0x094 */ u8 unk94[0x122 - 0x94];
    /* 0x122 */ s16 unk122; /* set while a message is printed */
    /* 0x124 */ u8 unk124[0x164 - 0x124];
    /* 0x164 */ s16 unk164; /* in the memory card screens */
    /* 0x166 */ s16 unk166; /* no messages */
    /* 0x168 */ u8 unk168[0x23C - 0x168];
    /* 0x23C */ s32 unk23C;
    /* 0x240 */ u8 unk240[0x260 - 0x240];
    /* 0x260 */ s32 unk260;
    /* 0x264 */ u8 unk264[0x2B4 - 0x264];
    /* 0x2B4 */ s32 pad;    /* buttons held */
    /* 0x2B8 */ s32 padOld; /* buttons held last frame */
    /* 0x2BC */ s32 unk2BC;
    /* 0x2C0 */ u8 unk2C0[0x328 - 0x2C0];
    /* 0x328 */ s32 unk328;
    /* 0x32C */ u8 unk32C[0x4E8 - 0x32C];
} GameState; /* size 0x4E8 */

extern GameState *D_80083C04;

/* GameState fields past the declared part of the struct. */
#define GS(type, off) (*(type *)((u8 *)D_80083C04 + (off)))

#define CAM(i)  (((s32 *)D_80083C04)[5 + (i)]) /* camera position */
#define CAM_YAW (((s16 *)D_80083C04)[0x1F])    /* camera rotation around y */

/* A name and an id (D_8007950C: the save game titles). */
typedef struct NamedId
{
    /* 0x00 */ char name[0x10];
    /* 0x10 */ u8 id;
} NamedId; /* size 0x11 */

extern NamedId D_8007950C[];

#endif /* ENGINE_H */
