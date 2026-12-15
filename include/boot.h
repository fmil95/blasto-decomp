#ifndef BOOT_H
#define BOOT_H

#include "common.h"

/*
 * Parameter block at a fixed RAM address, used to pass state from one
 * executable to the next. SCUS_944.12 clears it, fills in the defaults and
 * the name of the next executable (FRONTEND), then loads and runs it.
 */
typedef struct BootParams
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ char exeName[12]; /* next executable, without "\" and ".EXE;1" */
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 unk30[12];
    /* 0x3C */ u8 unk3C[0x60 - 0x3C];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68[2][4]; /* analog calibration: per stick, min x, max x, min y, max y */
    /* 0x88 */ s32 unk88[4];    /* analog centre: left x, y, right x, y */
    /* 0x98 */ s32 unk98[4];
    /* 0xA8 */ s32 unkA8; /* the front end has started once */
    /* 0xAC */ s16 unkAC;
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ s16 unkB0; /* run BABES.EXE instead of BLASTO.EXE */
    /* 0xB2 */ s16 unkB2;
    /* 0xB4 */ s16 unkB4;
    /* 0xB6 */ s16 unkB6;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;
} BootParams; /* size 0xC0 */

#ifdef PLATFORM_PC
/* Kept by the platform layer, so it survives switching executables. */
extern __declspec(dllimport) BootParams psx_boot_params;
#define BOOT_PARAMS (&psx_boot_params)
#else
#define BOOT_PARAMS ((BootParams *)0x80010000)
#endif

#endif /* BOOT_H */
