#ifndef PAD_H
#define PAD_H

/*
 * pad.c: controller input.
 */

#include "frontend.h"

/* ---- .sdata ------------------------------------------------------------- */
extern s32 D_80083748;
extern s32 D_8008374C;
extern s32 D_80083750;
extern s32 D_80083754;

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083C10;
extern s32 D_80083C68;
extern s32 D_80083CA4;
extern s32 D_80083BFC;
extern s32 D_80083CF0;
extern s32 D_80083C6C;
extern s32 D_80083B60;
extern s32 D_80083B64;
extern s32 D_80083B68;
extern s32 D_80083B6C;
extern s32 D_80083B70;
extern s32 D_80083B74;
extern s32 D_80083BDC;
/* Analog stick positions. */
extern s32 D_80083CAC; /* left x */
extern s32 D_80083CB0; /* left y */
extern s32 D_80083CB4; /* right x */
extern s32 D_80083CB8; /* right y */
extern s32 D_80083D00; /* pad buttons held */
extern s32 D_80083BC8; /* pad buttons held last frame */
extern s32 D_80083B58;
extern s32 D_80083B5C;

/* ---- defined by the data blobs ------------------------------------------ */
/* Analog calibration: per stick, min x, max x, min y, max y; and the centre
 * of each axis (see BootParams.unk68 / unk88). */
extern s32 D_801BB2D8[2][4];
extern s32 D_801BACE0[4];
extern u8 D_80084518[];
extern u8 D_80084519[];
extern u8 D_8008451A[];
extern u8 D_8008451B[];
extern u8 D_8008451C[];
extern u8 D_8008451D[];
extern u8 D_8008451E[];
extern u8 D_8008451F[];
extern u8 D_8008453A[];
extern s32 D_8008455C;
extern s32 D_80084560;
extern s32 D_80084564;
extern s32 D_80083CC0[];
extern s32 D_80083CC8[];
extern s32 D_80083C28[];
extern s32 D_80083C30[];
#ifdef PLATFORM_PC
#define D_80010008 (*(s32 *)((u8 *)BOOT_PARAMS + 0x8))  /* BootParams.unk8 */
#define D_800100B2 (*(s16 *)((u8 *)BOOT_PARAMS + 0xB2)) /* BootParams.unkB2 */
#else
extern s32 D_80010008; /* BootParams.unk8 */
extern s16 D_800100B2; /* BootParams.unkB2 */
#endif

void func_800536A0(s32 a, s32 b);
void func_800536B0(s32 a, s32 b, s32 c, s32 d);
void func_800536C8(s32 i, s32 a, s32 b);
s32 func_800536EC(s32 i, s32 *out);
void func_80053794(s32 i);
s32 func_80053888(s32 i, s32 a);
s32 func_800538C8(s32 i, s32 a);
s32 func_80053908(s32 a);
s32 func_80053934(s32 a);
void func_80053960(void);
void func_80053968(s32 a);
void func_80053974(void);
s32 func_80053AD8(s32 i);
s32 func_80053B40(s32 x, s32 axis);
s32 func_80053C70(s32 port);
void func_80053FD8(void);
void func_8005447C(void);
void func_80054484(void);
void func_8005448C(void);
void func_80054494(void);
s32 func_800544FC(void);

#endif /* PAD_H */
