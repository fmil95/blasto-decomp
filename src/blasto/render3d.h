#ifndef RENDER3D_H
#define RENDER3D_H

/*
 * render3d.c: GTE-based drawing of 3D shapes.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

extern void func_8009BC28(s32 a, s32 b, s32 c);

extern s32 D_800CDCA0;
extern u8 *D_800CDC64;
extern void func_8005045C(u8 *a, s32 b);

s32 func_8004EDD0(s8 *p);
s32 func_8004EDEC(s8 *p);
s32 func_8004EE08(s8 *p);
s32 func_8004EE24(u8 *a, s8 *b);
s32 func_8004EE60(u8 *a, s8 *b);
s32 func_8004EEA0(u8 *a, s8 *b);
void func_8004FCDC(void);
void func_8004FCE4(void);
void func_8004FCEC(void);
void func_8004FCF4(void);
void func_8004FCFC(void);
void func_8004FD04(void);
s32 func_80050B44(u8 *p);
s32 func_80050B50(void);

typedef struct ShapeEnt
{
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ union
    {
        u32 w;
        u8 b[4];
    } f4;
    /* 0x08 */ union
    {
        u32 w;
        u8 b[4];
    } f8;
    /* 0x0C */ union
    {
        u32 w;
        u8 b[4];
    } fC;
    /* 0x10 */ u8 pad10[0x28 - 0x10];
} ShapeEnt;
typedef struct Shape
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Shape *prev;
    /* 0x18 */ struct Shape *next;
    /* 0x1C */ u8 pad1C[0x3C - 0x1C];
    /* 0x3C */ s32 count;
    /* 0x40 */ u8 pad40[0x54 - 0x40];
    /* 0x54 */ void *mem54;
    /* 0x58 */ u8 pad58[0x60 - 0x58];
    /* 0x60 */ ShapeEnt *ents;
} Shape;

extern Pool *D_800CD2E4;
extern s32 D_800BFDB4[];
extern s32 D_800BFE04[];
extern u8 D_800BFD24[];

extern void func_8003DC64();
extern void func_8003C8CC();

#endif /* RENDER3D_H */
