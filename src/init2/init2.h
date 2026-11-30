#ifndef INIT2_H
#define INIT2_H

#include "common.h"
#include "psyq.h"

/* ---- gfx.c ----------------------------------------------------------- */

/* One display buffer: drawing/display environments plus its ordering table. */
typedef struct DisplayBuffer
{
    /* 0x0000 */ DRAWENV draw;
    /* 0x005C */ DISPENV disp;
    /* 0x0070 */ u_long ot[0x400];
} DisplayBuffer; /* size 0x1070 */

/* Bevelled window: textured gradient background and four shaded edges. */
typedef struct Window
{
    /* 0x00 */ POLY_GT4 bg;
    /* 0x34 */ POLY_F4 edge[4];
    /* 0x94 */ DR_TWIN texWindow[2]; /* set / reset the texture window */
    /* 0xAC */ u_long ot[8];
} Window; /* size 0xCC */

/* Bevelled textured icon. */
typedef struct Icon
{
    /* 0x00 */ POLY_FT4 image;
    /* 0x28 */ POLY_F4 edge[4];
    /* 0x88 */ u_long ot[6];
} Icon; /* size 0xA0 */

/* Window with an icon in it. */
typedef struct Dialog
{
    /* 0x000 */ Window window;
    /* 0x0CC */ Icon icon;
    /* 0x16C */ u_long ot[3];
} Dialog; /* size 0x178 */

extern DisplayBuffer D_80082818[2];
extern DisplayBuffer *D_800692C4; /* current display buffer */
extern u_short D_800692D0;        /* texture page of the 640x256 image at (640, 256) */

void func_80058E34(void);
void func_80058FB0(void);
void func_80058FB8(Window *w, RECT *r, s32 bevel, s32 sunken);
void func_8005946C(Icon *icon, RECT *r, s32 bevel, s32 sunken, RECT *tex);
void func_80059908(Dialog *d, RECT *r, s32 bevel, s32 sunken, RECT *tex);
void func_800599DC(Dialog *d, RECT *r, s32 bevel, s32 sunken, RECT *tex);
void func_80059ACC(Window *w, s32 depth);
void func_80059B04(Dialog *d, s32 depth);
void func_80059B3C(Dialog *d, s32 depth);
void func_80059B74(void);
void func_80059BCC(void);
void func_80059BF4(void);

#endif /* INIT2_H */
