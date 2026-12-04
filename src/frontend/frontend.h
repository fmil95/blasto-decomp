#ifndef FRONTEND_H
#define FRONTEND_H

#include "common.h"
#include "psyq.h"
#include "../engine/engine.h"
#include "boot.h"

/* The button remapping table of the boot parameter block (BootParams.unk30). */
#define BUTTON_MAP ((u8 *)0x80010030)

/* ---- main.c ------------------------------------------------------------ */

/* Drawing and display environments of the front end (two of each). */
extern DRAWENV D_801BEC68[2];
extern DISPENV D_801BED20[2];

/* NULL-terminated table of names, and the value for each (D_801BBC60). */
extern char *D_800791AC[];
extern s32 D_801BBC60[];
extern s16 D_800794D4[]; /* sound for each menu cue */

void func_80036980(s32 r, s32 g, s32 b);
void func_80036A08(void);
void func_80037710(s32 start, s32 frames);
void func_800379AC(void);
char *func_80037A34(char **names);
s32 func_80037C14(char *name);
void func_8003828C(s32 cue);
void func_8003BDA4(s16 slot, s16 value);
void func_8003C73C(s32 a, s32 b, s32 c, ...);
s32 func_8003C7CC(void);
s32 func_8003C7D4(void);
void func_8003C89C(void);

/* Rendering: two ordering tables of 0x800 entries, the current one, and the
 * primitive buffers (one per display buffer, from 0x80010100; their size
 * D_24700 comes from the link). */
extern s32 D_80083744; /* current display buffer (0 / 1) */
extern u_long D_80087F18[2][0x800];
extern u_long *D_80083C1C; /* current ordering table */
extern u8 *D_80083C70;     /* next free primitive */
extern char D_24700[];
extern POLY_FT4 D_80083D30[2][2]; /* per buffer: drawn on top of everything */

/* A screen of the front end: its update function is called every frame
 * with a pointer to the current screen, which it may replace. */
struct Screen;

/* Where a screen can switch to (the third entry is where "back" goes). */
typedef struct ScreenLink
{
    /* 0x0 */ struct Screen *next;
    /* 0x4 */ s32 unk4;
} ScreenLink;

typedef struct Screen
{
    /* 0x0 */ s32 unk0;
    /* 0x4 */ ScreenLink *links;
    /* 0x8 */ void (*update)(struct Screen **current);
} Screen;

extern Screen D_800791A0;
extern Screen D_80079164; /* main menu */

/* Full-screen fade: a flat quad per buffer and the blending mode for it. */
extern POLY_F4 D_80083DD0[2];
extern DR_MODE D_80083E60[2];

/* ---- elsewhere in FRONTEND ---------------------------------------------- */

extern s32 D_80083780; /* the screen has been shown once */
extern s32 D_8008377C;
extern s32 D_8008361C;

extern u8 D_8008BF18[]; /* heap */
extern s32 D_80083784;
extern s32 D_80083BDC;
extern s32 D_800836B0;
extern s32 D_800836B4;
extern s32 D_80083768;
extern s32 D_8008376C;
extern s32 D_80083BD8;
extern s32 D_80083C50;
extern s32 D_80083CE8;

void RunExecutable(char *name);
void func_80036FD4(void);
void func_8003778C(Screen *screen);
u8 func_8003C2D8(s8 step);
void func_8003C4C8(void);
void func_80042C48(void);
void func_80045B98(void);
void func_8004C184(void);
void func_80051248(void);
void func_800527D0(void);
void func_8005325C(s32 w, s32 h);
void func_800535D0(u_long *ot);
void func_80053974(void);
void func_80053FD8(void);
s32 func_80054814(s32 size, s32 count);
void func_80055B58(void);
void func_80056E8C(void);
void func_80056EB8(void);
void func_8005814C();
void func_8005DF50(void);
void func_8005E64C(void);
void func_8005E904(void);
void func_80046E48(s32 mode);
void func_80047E94(void);
void func_800488E8(s32 channel, s16 volume);
s32 func_80049268(s32 id, s16 sound, s16 volume, s16 a, s16 b, s32 c);
void func_8004C5A0(char *name);
void func_8004CB9C(char *name);
s32 func_80050D58(s32 handle);
s32 func_80052898(char *name, char *type);
void func_80052DC0();
s32 func_80052E04(void);
void *func_800568B0(s32 handle);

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

extern LevelInfo D_80079D08[];
extern s32 D_8008363C; /* current level */
extern s32 D_80083C0C;
extern s16 D_800794E8[];
s32 func_8004EA98(s32 count, s32 *used, s32 c);
void func_800493E0(s32 a, s32 b, s32 c, s32 d);
void func_800497D8();

s32 func_8005E220(char *name);
s32 func_8005E148(char *name);
void *func_80050C20(char *name, s32 size);

extern void *D_80083C18;
extern s32 D_80083C48;
extern s8 D_80083CFC;
void func_80045C20(s32 a, s16 b, s32 c, s16 d, s16 e, s32 f);
void func_8003F744(s16 a, void *b, s32 c);
s16 func_8003E198(u8 saving, u8 b, void *c);

s32 func_80052B18(s32 file);
void func_80050F00(s32 file, void *dst, s32 offset, s32 size, s32 *done, s32 f);
void func_800515E4(s32 a);

/* A front end picture: its name in the TIM pack and a count (frames?). */
typedef struct ArtEntry
{
    /* 0x0 */ char *name;
    /* 0x4 */ s16 count; /* sprites cut from it */
    /* 0x6 */ s16 unk6;
} ArtEntry;

extern ArtEntry D_80078F8C[12];
extern ArtEntry D_80078FEC[13];
extern ArtEntry D_8007907C[2];
extern ArtEntry D_800790B4[2];
s32 func_800545EC(void *tim);
TIM_IMAGE *func_800545F8(TIM_IMAGE *image);
void func_80037E74(s16 x, s16 y, s16 clutX, s16 clutY);
void func_80051348(char *file, s32 line, char *func);

extern POLY_F4 D_80083E00[2];
extern POLY_F4 D_80083E30[2];

extern char *D_800794F0[]; /* calibration prompts, NULL-terminated */
extern s32 D_801BB2D8[2][4];
extern s32 D_801BACE0[4];
/* Analog stick positions. */
extern s32 D_80083CAC; /* left x */
extern s32 D_80083CB0; /* left y */
extern s32 D_80083CB4; /* right x */
extern s32 D_80083CB8; /* right y */
void func_80046AA0(s32 x, s32 y, char *text, s32 d);
s32 func_80053888(s32 pad, s32 button);
s32 func_8004D894();
s16 func_8004936C(s32 a, s32 b, s32 c, s32 d);

/* Cheats: a button sequence (code, 0-terminated) toggles flag in
 * BootParams.unkB8; letter is shown while the cheat is on. */
typedef struct Cheat
{
    /* 0x00 */ char letter;
    /* 0x04 */ s32 flag;
    /* 0x08 */ u16 code[16];
    /* 0x28 */ s32 progress;
} Cheat; /* size 0x2C */

extern Cheat D_80079214[16];
extern s32 D_80083D00; /* pad buttons held */
extern s32 D_80083BC8; /* pad buttons held last frame */

u_long *func_80050E10(s32 file);

/* A loaded font. */
typedef struct Font
{
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u8 id;
    /* 0x005 */ s8 unk5;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ s16 unk8;
    /* 0x00A */ s16 unkA;
    /* 0x00C */ u8 unkC;
    /* 0x00D */ u8 unkD;
    /* 0x00E */ s16 unkE;  /* character advance */
    /* 0x010 */ s16 unk10; /* width of character 0 */
    /* 0x012 */ s16 unk12; /* width of a space */
    /* 0x014 */ s16 unk14;
    /* 0x016 */ s16 unk16; /* character code of the first glyph */
    /* 0x018 */ s16 unk18; /* number of glyphs */
    /* 0x01A */ u16 unk1A; /* default colour */
    /* 0x01C */ u16 unk1C;
    /* 0x01E */ u16 unk1E;
    /* 0x020 */ u8 unk20[0x1A0 - 0x20]; /* glyph table: {u, v, w, h}[n] */
} Font;                                 /* size 0x1A0 */

extern Font D_800798F4; /* large font */
extern Font D_80079A94; /* small font */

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

extern Movie D_80079864[6];
extern s32 D_800798DC[6]; /* their lengths */

void func_80044078(s32 w, s32 h);
void func_80044060(s32 a, s32 b, s32 c, s32 d);
void func_80044088(Movie *movie, s32 frames);
void func_80044038(s32 n, void (*callback)(s32));
void func_80046CC0(void);
s32 func_80044370(Movie *movie);
void func_80045638(s32 a, s32 b);
void func_800457C0(Font *font, char *name, s32 c);
s16 func_80045AE4(Font *font);
s32 func_80045B40(s16 id);
void func_80045A94(Font *font);
void func_80045754(void);
void func_8003F7E4(void);
void func_8004D5FC(void);
void func_8003ED0C(void);

void func_800379AC(void);
void func_80037CA4(void);
void func_80038210(void);
void func_8003C7DC(s32 arg);
void func_8003C850(s32 arg);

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

Sprite *func_80059C98(char *name);
void *func_800565B0(char *name, s32 image);

#define SPRITE_HIDDEN 0x10

#endif /* FRONTEND_H */
