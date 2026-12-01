#ifndef FRONTEND_H
#define FRONTEND_H

#include "common.h"
#include "psyq.h"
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

/* ---- elsewhere in FRONTEND (still asm) --------------------------------- */

extern s32 D_80083780; /* the screen has been shown once */
extern s32 D_8008377C;
extern s32 D_8008361C;

void func_8003D13C(void);
void func_80046E48(s32 mode);
void func_80047E94(void);
void func_800488E8(s32 channel, s16 volume);
void func_80049268(s32 id, s32 sound, s32 volume, s32 a, s32 b, s32 c);
void func_8004C5A0(char *name);
void func_8004CB9C(char *name);
s32 func_80050D58(s32 handle);
s32 func_80052898(char *name, char *type);
void func_80052DC0();
s32 func_80052E04(void);
void func_800568B0(s32 handle);

#endif /* FRONTEND_H */
