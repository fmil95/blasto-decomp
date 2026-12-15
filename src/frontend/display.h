#ifndef DISPLAY_H
#define DISPLAY_H

/*
 * display.c: display buffers (draw/display environments, frame swap), and
 * the rendering state shared by the drawing code.
 */

#include "frontend.h"

/* ---- .sdata ------------------------------------------------------------- */
extern s32 D_80083744; /* current display buffer (0 / 1) */

/* ---- defined by the data blobs ------------------------------------------ */

/* Drawing and display environments of the front end (two of each). */
extern DRAWENV D_801BEC68[2];
extern DISPENV D_801BED20[2];
extern u16 D_801BEC7C; /* D_801BEC68[0].tpage */

extern s32 D_80083BD0; /* buffer being displayed (0 / 1) */

/* Rendering: two ordering tables of 0x800 entries, the current one, and the
 * primitive buffers (one per display buffer, from 0x80010100; their size
 * D_24700 comes from the link). */
extern u_long D_80087F18[2][0x800];
extern u_long *D_80083C1C; /* current ordering table */
extern u8 *D_80083C70;     /* next free primitive */
#ifdef PLATFORM_PC
/* The primitive buffers are an ordinary array of the front end. */
#define D_24700 ((char *)0x24700)
extern u8 D_80010100[0x24700];
#define PRIM_BUFFERS D_80010100
#else
extern char D_24700[];
#define PRIM_BUFFERS ((u8 *)0x80010100)
#endif

void func_800531E0(s32 a0, s32 a1);
void func_8005325C(s32 w, s32 h);
void func_800533DC(s32 w, s32 h);
void func_80053500(u_long *ot);
void func_800535D0(u_long *ot);

#endif /* DISPLAY_H */
