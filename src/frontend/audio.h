#ifndef AUDIO_H
#define AUDIO_H

/*
 * audio.c: the music system (sequences, .SEP channels, VAB transfer).
 */

#include "frontend.h"

/* Per-level table (0x50 bytes each). */
typedef struct LevelInfo
{
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u8 unk14[0x50 - 0x14];
} LevelInfo;

/* A four-character id, as the sound data stores it. */
#define ID4(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))

typedef struct SongEntry
{
    /* 0x00 */ char name[0xC];
    /* 0x0C */ s32 ids[8];
    /* 0x2C */ s32 count;
    /* 0x30 */ char mmd[0xC];
    /* 0x3C */ char vab[0xC];
    /* 0x48 */ s16 unk48[4];
} SongEntry; /* size 0x50; D_80079D08 views it from vab on */

/* ---- .rodata: string literals of audio.c, in address order -------------- */
extern const char D_80035614[];
extern const char D_80035624[];
extern const char D_80035634[];
extern const char D_80035660[];
extern const char D_80035670[];
extern const char D_8003569C[];
extern const char D_800356C4[];
extern const char D_800356D8[];
extern const char D_800356E4[];
extern const char D_800356F0[];
extern const char D_8003571C[];
extern const char D_80035734[];
extern const char D_80035740[];

/* ---- .sdata ------------------------------------------------------------- */
extern char D_800835E8[]; /* "audio.c" */
extern s32 D_800835F0;
extern s32 D_800835F4;
extern s32 D_800835F8;
extern s32 D_800835FC;
extern s32 D_80083600;
extern s32 D_80083604;
extern s32 D_80083608;
extern s32 D_8008360C;
extern s32 D_80083610;
extern s32 D_80083614;
extern s32 D_80083618;
extern s32 D_8008361C;
extern u8 D_80083620;
extern u8 D_80083621;
extern u8 D_80083622;
extern u8 D_80083623;
extern s32 D_80083624;
extern const char *D_80083628[2];
extern s32 D_80083630;
extern s32 D_80083634;
extern s32 D_80083638;
extern s32 D_8008363C; /* current level */
extern s32 D_80083640;
extern s32 D_80083644;
extern char D_80083648[8];
/* Referenced before its definition with an unknown size (not small data). */
extern char D_80083650[];
extern char D_80083658[4];
extern char D_8008365C[4];
extern char D_80083660[4];

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083CE0;
extern s32 D_80083C0C;
extern s32 D_80083C5C;
extern s32 D_80083C74;
extern s32 D_80083CDC;
extern s32 D_80083B08;
extern s32 D_80083B0C;
extern s32 D_80083B10;
extern s32 D_80083B14;
extern s32 D_80083B18;
extern s32 D_80083B1C;
extern s32 D_80083B20;
extern s32 D_80083B24;
extern s32 D_80083CE8;

/* ---- defined by the data blobs ------------------------------------------ */
#ifdef PLATFORM_PC
#define D_80079D08 ((LevelInfo *)((u8 *)D_80079CCC + 0x3C))
#else
extern LevelInfo D_80079D08[];
#endif
#ifdef PLATFORM_PC
#define D_80079D14 ((s16 *)((u8 *)D_80079CCC + 0x48))
#else
extern s16 D_80079D14[]; /* D_80079D08[].unkC */
#endif
#ifdef PLATFORM_PC
#define D_80079D16 ((s16 *)((u8 *)D_80079CCC + 0x4A))
#else
extern s16 D_80079D16[]; /* D_80079D08[].unkE */
#endif
#ifdef PLATFORM_PC
#define D_80079D18 ((s16 *)((u8 *)D_80079CCC + 0x4C))
#else
extern s16 D_80079D18[]; /* D_80079D08[].unk10 */
#endif
#ifdef PLATFORM_PC
#define D_80079D1A ((s16 *)((u8 *)D_80079CCC + 0x4E))
#else
extern s16 D_80079D1A[]; /* D_80079D08[].unk12 */
#endif
extern SongEntry D_80079CCC[];
extern s32 *D_80079C74[];
#ifdef PLATFORM_PC
#define D_80079C94 (*(s32 *)((u8 *)&D_80079C74 + 0x20))
#else
extern s32 D_80079C94;
#endif
#ifdef PLATFORM_PC
#define D_80079C98 (*(s32 *)((u8 *)&D_80079C74 + 0x24))
#else
extern s32 D_80079C98;
#endif
#ifdef PLATFORM_PC
#define D_80079C9C (*(s32 *)((u8 *)&D_80079C74 + 0x28))
#else
extern s32 D_80079C9C;
#endif
#ifdef PLATFORM_PC
#define D_80079CA0 (*(s32 *)((u8 *)&D_80079C74 + 0x2C))
#else
extern s32 D_80079CA0;
#endif
#ifdef PLATFORM_PC
#define D_80079CA4 (*(s32 *)((u8 *)&D_80079C74 + 0x30))
#else
extern s32 D_80079CA4;
#endif
#ifdef PLATFORM_PC
#define D_80079CA8 ((s32 *)((u8 *)D_80079C74 + 0x34))
#else
extern s32 D_80079CA8[];
#endif
#ifdef PLATFORM_PC
#define D_80079CAC (*(s32 *)((u8 *)&D_80079C74 + 0x38))
#else
extern s32 D_80079CAC;
#endif
/* Music loader state; declared as arrays because the original code keeps
 * their addresses in registers. */
#ifdef PLATFORM_PC
#define D_80079CB0 ((s32 *)((u8 *)D_80079C74 + 0x3C))
#else
extern s32 D_80079CB0[];
#endif
#ifdef PLATFORM_PC
#define D_80079CB4 ((s32 *)((u8 *)D_80079C74 + 0x40))
#else
extern s32 D_80079CB4[];
#endif
#ifdef PLATFORM_PC
#define D_80079CB8 ((s32 *)((u8 *)D_80079C74 + 0x44))
#else
extern s32 D_80079CB8[];
#endif
#ifdef PLATFORM_PC
#define D_80079CBC (*(s32 *)((u8 *)&D_80079C74 + 0x48))
#else
extern s32 D_80079CBC;
#endif
#ifdef PLATFORM_PC
#define D_80079CC4 (*(s32 *)((u8 *)&D_80079C74 + 0x50))
#else
extern s32 D_80079CC4;
#endif
#ifdef PLATFORM_PC
#define D_80079CC8 (*(s32 *)((u8 *)&D_80079C74 + 0x54))
#else
extern s32 D_80079CC8;
#endif
#ifdef PLATFORM_PC
#define D_80079CD8 ((s32 *)((u8 *)D_80079CCC + 0xC))
#else
extern s32 D_80079CD8[];
#endif
#ifdef PLATFORM_PC
#define D_80079CE0 ((s32 *)((u8 *)D_80079CCC + 0x14))
#else
extern s32 D_80079CE0[];
#endif
#ifdef PLATFORM_PC
#define D_80079CE8 ((s32 *)((u8 *)D_80079CCC + 0x1C))
#else
extern s32 D_80079CE8[];
#endif
#ifdef PLATFORM_PC
#define D_80079CFC ((u8 *)((u8 *)D_80079CCC + 0x30))
#else
extern u8 D_80079CFC[];
#endif
extern s8 D_8007A3AC[]; /* pairs read as s16 */
extern s16 D_8007A3C0[];
extern s32 D_80083BE8[];
extern s32 D_80083D20;
extern s32 D_801BA4C0[];
extern s32 D_801BA4BC[]; /* D_801BA4C0[-1] */

void func_8004C09C(s32 a, s16 b);
void func_8004C184(void);
void func_8004C1A4(s32 song);
void func_8004C5A0(char *name);
void func_8004C5C8(s32 base, s32 *req);
void func_8004CB00(s32 a, s32 b);
void func_8004CB70(char *name);
void func_8004CB9C(char *name);
s32 func_8004CBC4(void);
void func_8004CBF8(char *name);
void func_8004CC7C(s32 a);
void func_8004CDC0(void);
void func_8004CE5C(s32 base, s32 arg1);
void func_8004D574(s32 a, s32 b);
void func_8004D5C8(s32 a, s32 b);
void func_8004D5FC(void);
void func_8004D688(s32 a);
s32 func_8004D718(void);
void func_8004D754(s32 a);
s32 func_8004D7D0(void);
s32 func_8004D80C(void);
s32 func_8004D844(void);
s32 func_8004D894(void);
void func_8004D8E4(void);
void func_8004DC30(s32 a, s16 b, s32 c);
s32 func_8004DCA8(s32 a, s32 b);
s32 func_8004DD78(void);
void func_8004DDAC(s32 a, s32 b, s32 c, s32 d);
void func_8004DE7C(s32 x, s32 y, s32 z, s32 a, s32 b);
void func_8004DEF8(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_8004DF4C(s32 a, s32 b, s32 c, s32 d);
void func_8004DFC0(s32 *a, s32 b, s32 c, s32 d);
s16 func_8004E10C(s32 a, s32 b, s32 c);
s16 func_8004E168(s32 obj, s32 id, s32 flags);
s32 func_8004E388(s32 chance, s32 id, s16 *sounds, s32 count, s32 *used, s32 c, s32 force, s32 stream, s32 x, s32 y,
                  s32 z, s32 vol, s32 e);
void func_8004E72C(s32 chance, s32 id, s16 *sounds, s32 count, s32 *used, s32 c, s32 force);
void func_8004E8DC(s32 chance, s32 id, s16 *sounds, s32 count, s32 *used, s32 c, s32 x, s32 y, s32 z);
s32 func_8004EA98(s32 count, s32 *used, s32 c);
s32 func_8004EB78(void);
s32 func_8004EBAC(void);
s32 func_8004EBE4(void);
s32 func_8004EC24(void);
s32 func_8004EC6C(void);
s32 func_8004ECB0(void);
s32 func_8004ECE0(void);
s32 func_8004ED1C(void);
s32 func_8004ED64(void);
s32 func_8004ED8C(void);
s32 func_8004EDB8(void);
s32 func_8004EDE8(void);
s32 func_8004EE10(void);
s32 func_8004EE34(void);
s32 func_8004EE60(void);
s32 func_8004EEDC(void);
void func_8004EFAC(void);
s32 func_8004F040(void);
s32 func_8004F060(void);
s32 func_8004F08C(void);
s32 func_8004F0C8(void);
s32 func_8004F110(void);
s32 func_8004F154(void);
s32 func_8004F178(void);
s32 func_8004F19C(void);
s32 func_8004F1C0(void);
s32 func_8004F1E0(void);
s32 func_8004F200(void);
s32 func_8004F230(void);
s32 func_8004F26C(void *name);
s32 func_8004F2E8(void);
s32 func_8004F320(s32 a);
void func_8004F368(s32 a, char *b, char *dst);
void func_8004F3B8(void);
void func_8004F3F0(s32 a);
s32 func_8004F440(void);
s32 func_8004F468(void);
void func_8004F47C(void);
void func_8004F4CC(void);
s32 func_8004F51C(void);
s32 func_8004F678(void);
s32 func_8004F718(void);
s32 func_8004F73C(void);
s32 func_8004F760(void);
s32 func_8004F784(void);

#endif /* AUDIO_H */
