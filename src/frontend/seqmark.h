#ifndef SEQMARK_H
#define SEQMARK_H

/*
 * seqmark.c: the sequence marker callback (SsSetMarkCallback), which drives
 * channel muting and queued sequences from markers in the music data.
 */

#include "frontend.h"

/* A sequence of marker values played back by one marker. */
typedef struct SeqMacro
{
    s32 count;
    u8 data[16];
} SeqMacro;

/* Channel-mute rule sets (16 of 0x34 bytes). */
typedef struct SndRules
{
    /* 0x00 */ u8 count;
    /* 0x01 */ u8 sel;
    /* 0x02 */ u8 ch[16];
    /* 0x12 */ u8 lo[16];
    /* 0x22 */ u8 hi[16];
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
} SndRules;

/* ---- defined by the data blobs ------------------------------------------ */
/* Per-sequence marker parser state. */
extern u8 D_8007A450[];
extern u8 D_8007A470[];
extern u8 D_8007A490[];
extern u8 D_8007A4B0[];
extern s32 D_8007A3D0[32];
extern u8 D_80083B28[];
extern u8 D_80083B30[];
extern SeqMacro D_801BD330[];
extern SndRules D_800840F8[];

s32 func_8004F7A4(s16 access, s16 seq, s16 data);

#endif /* SEQMARK_H */
