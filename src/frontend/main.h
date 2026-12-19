#ifndef MAIN_H
#define MAIN_H

/*
 * main.c: main loop and menus (the first object of FRONTEND.EXE).
 */

#include "frontend.h"
#include "draw.h"
#include "texture.h"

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

/* Cheats: a button sequence (code, 0-terminated) toggles flag in
 * BootParams.unkB8; letter is shown while the cheat is on. */
typedef struct Cheat
{
    /* 0x00 */ char letter;
    /* 0x04 */ s32 flag;
    /* 0x08 */ u16 code[16];
    /* 0x28 */ s32 progress;
} Cheat; /* size 0x2C */

typedef struct TextPos
{
    s16 x;
    s16 y;
} TextPos;

/* ---- .rodata: strings referenced from .data ------------------------------ */
#ifdef PLATFORM_PC
extern char D_80034800[]; /* written by the controller screen */
extern char D_80034810[];
#else
extern const char D_80034800[];
extern const char D_80034810[];
#endif
extern const char D_80034820[];
extern const char D_80034830[];
extern const char D_80034840[];
extern const char D_8003484C[];
extern const char D_8003485C[];
extern const char D_80034868[];
extern const char D_80034874[];
extern const char D_80034880[];
extern const char D_8003488C[];
extern const char D_80034898[];
extern const char D_800348A4[];
extern const char D_800348B0[];
extern const char D_800348BC[];
extern const char D_800348C8[];
extern const char D_800348D4[];
extern const char D_800348E0[];
extern const char D_800348EC[];
extern const char D_800348F8[];
extern const char D_80034988[];
extern const char D_80034994[];
extern const char D_800349A0[];
extern const char D_800349AC[];
extern const char D_800349B8[];
extern const char D_800349C4[];
extern const char D_800349D0[];
extern const char D_80034A98[];
extern const char D_80034AB4[];
extern const char D_80034AD4[];
extern const char D_80034AF8[];
extern const char D_80034B1C[];

/* ---- .sdata (in address order) ------------------------------------------- */
extern void *D_80083340;
extern char D_80083344[]; /* "ANALOG" */
extern char D_8008334C[]; /* "EXIT" */
extern char D_80083354[]; /* "CONFIG" */
extern char D_8008335C[]; /* "DONE" */
extern char D_80083364[]; /* "DEFAULT" */
extern char D_8008336C[]; /* "SHOOT" */
extern char D_80083374[]; /* "SPECIAL" */
extern char D_8008337C[]; /* "S_GLASS" */
extern char D_80083384[]; /* "S_DIAL" */
extern char D_8008338C[]; /* "S_ARROW" */
extern char D_80083394[]; /* "S_MONO" */
extern void *D_8008339C;
extern void *D_800833A0;
extern void *D_800833A4;
extern char D_800833A8[]; /* "TIM" */
extern char D_800833AC[]; /* "BABES" */
extern char D_800833B4[]; /* "BLASTO" */
extern s32 D_800833BC;
extern s32 D_800833C0;
extern char D_800833C4[]; /* "SHELL" */
extern char D_800833CC[]; /* "M_MESS2" */
extern char D_800833D4[]; /* "M_MESS1" */
extern char D_800833DC[]; /* "L_SCEA" */
extern char D_800833E4[]; /* "L_SISA" */
extern u8 D_800833EB;
/* The title menu: reload its sprites, which menu, and the selected entry. */
extern u8 D_800833EC;
extern u8 D_800833ED; /* 0: START/OPTIONS, 1: options, 2: START GAME/VIEW BABES */
extern s8 D_800833EE;
extern u8 D_80083423;
extern u8 D_80083424;
extern char D_80083428[]; /* "FINAL1" */
extern char D_80083430[]; /* "FINAL2" */
extern char D_80083438[]; /* "FINAL3" */
extern char D_80083440[]; /* "FINAL4" */
extern char D_80083448[]; /* "FINAL5" */
extern char D_80083450[]; /* "FINAL6" */
extern char D_80083458[]; /* "FINAL7" */
extern char D_80083460[]; /* "FINAL8" */
extern char D_80083468[]; /* "FINAL9" */
extern s32 D_80083470;
extern u8 D_80083474;
extern u8 D_80083475;

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern u_long *D_800839F0; /* background image (TIM) */
extern u8 D_800839F4;      /* draw the overlay instead of flipping the background */
extern u8 D_800839E4;      /* leave the front end */
extern void *D_800839E8;
extern u_long *D_800839EC; /* control panel picture */
extern s32 D_80083C80;     /* calibration step (low byte), 0x100 once initialised */
extern s32 *D_800839D4;
extern s32 *D_800839D8;
extern s32 *D_800839DC;
extern s32 *D_800839E0;
extern void *D_80083CA8;

/* The title menu (func_80038578). */
extern s16 D_80083960;     /* pulse of the selected entry (0..15) */
extern s32 D_80083964;     /* idle frames (attract mode) */
extern s16 D_80083968;     /* sprites made so far */
extern Screen *D_8008396C; /* the screen to go to after the fade */
extern u8 D_800839F8;      /* fading out */
extern u8 D_800839FC;      /* fading in */
extern u8 D_80083A00;

/* The sound / controller options screen (func_80039864). */
extern u8 D_80083970;  /* music volume selected */
extern u8 D_80083974;  /* switch screen selected */
extern u8 D_80083978;  /* vibration selected */
extern u8 D_8008397C;  /* effects volume selected */
extern u8 D_80083980;  /* exit selected */
extern u8 D_80083984;  /* flash the highlight */
extern s16 D_80083988; /* frames left of the highlight */
extern s16 D_8008398C; /* sprites made so far */
extern s8 D_80083990;  /* highlighted sprite */
extern s8 D_80083994;  /* sprite to highlight */
extern s8 D_80083998;  /* effects dial position */
extern s8 D_8008399C;  /* music dial position */
extern s16 D_800839A0; /* music volume */
extern s16 D_800839A4; /* effects volume */

/* The controller configuration screen (func_8003ABC8). */
extern s8 D_800839A8;  /* selected button slot (0..11) */
extern s8 D_800839AC;  /* action picked for that slot */
extern s8 D_800839B0;  /* selected entry of the first page */
extern u8 D_800839B4;  /* remapping page */
extern s16 D_800839B8; /* sprites made so far */
extern s16 D_800839BC; /* small font state, restored on exit */
extern s16 D_800839C0;
extern s16 D_800839C4;
extern u16 D_800839C8;
extern s8 D_800839CC;
extern s32 D_800839D0;

/* ---- defined by the data blobs ------------------------------------------ */

/* NULL-terminated table of names, and the value for each (D_801BBC60). */
extern char *D_800791AC[];
extern s32 D_801BBC60[];
extern s16 D_800794D4[]; /* sound for each menu cue */
#ifdef PLATFORM_PC
#define D_800794E8 ((s16 *)((u8 *)D_800794D4 + 0x14))
#else
extern s16 D_800794E8[];
#endif

extern Screen D_800791A0;
extern Screen D_80079164; /* main menu */

extern u8 D_8008BF18[]; /* heap */

extern POLY_FT4 D_80083D30[2][2]; /* per buffer: drawn on top of everything */

/* Full-screen fade: a flat quad per buffer and the blending mode for it. */
extern POLY_F4 D_80083DD0[2];
extern DR_MODE D_80083E60[2];
extern POLY_F4 D_80083E00[2];
extern POLY_F4 D_80083E30[2];

extern ArtEntry D_80078F8C[12];
extern ArtEntry D_80078FEC[13];
extern ArtEntry D_8007907C[2];
extern ArtEntry D_800790B4[2];
extern SpriteLayout D_8007908C[];
extern SpriteLayout D_80078CD0[];
extern SpriteLayout D_80079054[];

extern char *D_80078C60[12]; /* action names, then the two editable ones (D_80078C80) */
#ifdef PLATFORM_PC
#define D_80078C80 (*(char * *)((u8 *)&D_80078C60 + 0x20))
#else
extern char *D_80078C80;     /* the two editable action names */
#endif
#ifdef PLATFORM_PC
#define D_80078C84 (*(char * *)((u8 *)&D_80078C60 + 0x24))
#else
extern char *D_80078C84;
#endif
extern char *D_80078C90[3]; /* "CONFIG", "EXIT", "ANALOG" */
extern TextPos D_80078C9C[];

extern char *D_800794F0[]; /* calibration prompts, NULL-terminated */
#ifdef PLATFORM_PC
#define D_80079214 ((Cheat *)((u8 *)D_800791AC + 0x68))
#else
extern Cheat D_80079214[16];
#endif

void func_80036980(s32 r, s32 g, s32 b);
void func_80036A08(void);
void func_80036DF0(char *name);
void func_80036FD4(void);
void func_80037710(s32 start, s32 frames);
void func_8003778C(Screen *screen);
void func_800379AC(void);
char *func_80037A34(char **names);
void func_80037AB0(void);
s32 func_80037C14(char *name);
void func_80037CA4(void);
void func_80037E74(s16 x, s16 y, s16 clutX, s16 clutY);
void func_80038210(void);
void func_8003828C(s32 cue);
void func_800382FC(void);
void func_80038578(Screen **current);
void func_80039864(Screen **current);
void func_8003ABC8(Screen **current);
void func_8003BDA4(s16 slot, s16 value);
void func_8003BE34(Screen **current);
void func_8003BF38(Screen **current);
u8 func_8003C2D8(s8 step);
void func_8003C4C8(void);
void func_8003C73C(s32 a, s32 b, s32 c, ...);
void func_8003C74C(void);
s32 func_8003C7CC(void);
s32 func_8003C7D4(void);
void func_8003C7DC(s32 arg);
void func_8003C850(s32 arg);
void func_8003C89C(void);
void func_8003C8A4(s32 r, s32 g, s32 b, s16 *centre, s16 *size);
void func_8003CA7C(void);

#endif /* MAIN_H */
