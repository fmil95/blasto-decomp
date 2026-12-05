#ifndef MOVIE_H
#define MOVIE_H

/*
 * movie.c: movie (STR) playback.
 */

#include "frontend.h"

/* An FMV (STR) to play. */
typedef struct Movie
{
    /* 0x00 */ s32 pos;     /* CD position, filled in from the file name */
    /* 0x04 */ s32 sectors; /* file size in sectors */
    /* 0x08 */ u16 frames;
    /* 0x0A */ u16 x;
    /* 0x0C */ u16 y;
    /* 0x0E */ u8 unkE; /* 24-bit mode */
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12; /* play again on error */
    /* 0x13 */ u8 unk13;
} Movie; /* size 0x14 */

/* MDEC decoding state. */
typedef struct DecEnv
{
    /* 0x00 */ u_long *buf[2]; /* run-level buffers */
    /* 0x08 */ s8 index;
    /* 0x09 */ u8 unk9[0xC - 0x9];
    /* 0x0C */ u_long *unkC; /* sector decode block */
    /* 0x10 */ s16 unk10;
    /* 0x12 */ RECT rect[2]; /* where the two frames go in VRAM */
    /* 0x22 */ s8 rectIndex;
    /* 0x23 */ u8 unk23;
    /* 0x24 */ s16 x;
    /* 0x26 */ s16 y;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ u_long *unk2C; /* 64K scratch */
    /* 0x30 */ volatile u8 done;
    /* 0x31 */ u8 unk31[0x34 - 0x31];
    /* 0x34 */ u_long *table;
} DecEnv;

/* ---- .rodata (the movie files, referenced from .data) -------------------- */
extern const char D_80035110[]; /* "\\LEVEL1\\MOVIES\\ENDINGN.STR;1" */
extern const char D_80035130[]; /* "\\LEVEL1\\MOVIES\\ENDING.STR;1" */
extern const char D_8003514C[]; /* "\\LEVEL1\\MOVIES\\BLASTINT.STR;1" */
extern const char D_8003516C[]; /* "\\LEVEL1\\MOVIES\\BOSCINT.STR;1" */
extern const char D_8003518C[]; /* "\\LEVEL1\\MOVIES\\EXIT.STR;1" */
extern const char D_800351A8[]; /* "\\LEVEL1\\MOVIES\\INT.STR;1" */

/* ---- .sdata ------------------------------------------------------------- */
extern volatile u8 D_80083540; /* frame ready (set by the MDEC callback) */
/* Written from the CdSync callback (interrupt), so every wait re-reads it. */
extern volatile s8 D_80083541; /* CD ready (-2: error) */
extern s16 D_80083542;
extern s16 D_80083544;
extern s16 D_80083546;
extern s16 D_80083548;
extern s16 D_8008354A;
extern u16 D_8008354C;
extern u16 D_8008354E;
extern u8 D_80083550;
extern u8 D_80083551;
extern u8 D_80083552;
extern s16 D_80083554;
extern s16 D_80083556;
extern s16 D_80083558;
extern s32 D_8008355C;
extern u8 D_80083560;
extern u8 D_80083561;
extern void (*D_80083564)(s32);
extern s32 D_80083568;
extern u8 D_8008356C;

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern u8 D_80083AC4; /* frames dropped */
extern u8 D_80083AC8; /* playback enabled */
extern s16 D_80083ACC;
extern s32 D_80083AD0; /* VSync counter */
extern u32 D_80083AA8; /* frames read */
extern u32 D_80083AB4; /* frame count limit */
extern u16 D_80083AC0; /* frame count of the movie */
extern s32 D_80083AB8; /* movie size in sectors */
extern s32 D_80083ABC; /* movie end position */
extern s32 D_80083AD4; /* decode block base size */
extern s16 D_80083AD8; /* sectors per block */
/* Stream stalled (retry needed). soundsys.c defines it as an s16. */
extern u8 D_800835AC;

/* ---- defined by the data blobs ------------------------------------------ */
extern DecEnv D_80083FC0;
extern u_long *D_80083FC4; /* run-level decode buffer 1 */
extern u_long *D_80083FCC; /* run-level decode buffer 2 */
extern u_long *D_80083FF4; /* frame header block */
extern u8 D_80083FE2;      /* the decoded frame index */
extern s8 D_80083FC8;      /* which run-level buffer feeds DecDCTin */
extern s16 D_80083FD0;     /* block height */
extern s16 D_80083FE8;     /* slice height */
extern s16 D_80083FEA;     /* frame height in slices */
extern u_long *D_80083FEC; /* sector ring buffer */
extern u8 D_80083FF1;
extern RECT D_80083FE4; /* rect of the next decoded slice */
extern s32 D_801BB4E8;
extern RECT D_80083AAC;
extern DISPENV D_800840B0[2]; /* the movie display environments */

/* The movies of the front end, and their lengths. */
extern Movie D_80079864[6];
extern s32 D_800798DC[6];

void func_80044038(s32 n, void (*callback)(s32));
void func_80044060(s32 a, s32 b, s32 c, s32 d);
void func_80044078(s32 w, s32 h);
void func_80044088(Movie *movie, s32 name);
s32 func_80044370(Movie *movie);
s16 func_800443DC(Movie *movie, s32 frames, u8 stop);
s32 func_800444AC(DecEnv *env, u8 a1, u8 a2);
void func_800445BC(DecEnv *env, u16 dx, u16 dy, u8 mode);
void func_80044720(void);
s32 func_80044820(u8 arg);
s16 func_80044BAC(u8 mode);
s32 func_80044D78(void (*decoded)(void), u8 mode, void (*callback)(void));
void func_80044E28(void);
void func_80044E40(void);
void func_8004507C(DecEnv *env, u8 b);
u_long *func_80045100(DecEnv *env, u8 mode);
void func_8004533C(DecEnv *env);
u8 func_800453E0(void);
void func_80045434(void);
s32 func_800454E0(s32 pos);
s32 func_80045580(s32 pos, CdlCB callback);
void func_800455FC(u8 status);

#endif /* MOVIE_H */
