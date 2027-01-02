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
void func_8004FCDC(void *actor);
void func_8004FCE4(void *actor);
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
    /* 0x1C */ char name[0x18];
    /* 0x34 */ s32 f34;
    /* 0x38 */ s32 f38;
    /* 0x3C */ s32 count;
    /* 0x40 */ s32 f40;
    /* 0x44 */ s32 f44;
    /* 0x48 */ s32 f48;
    /* 0x4C */ s32 f4C;
    /* 0x50 */ s32 f50;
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

extern char D_800CCDDC[];
extern s32 D_800CD8D8;
extern u8 *D_800CDC9C;
void *func_8009BD2C(s32 size, s32 a, s32 b);
void *func_8009BDC0(s32 size, s32 a);
typedef struct TexEnt
{
    /* 0x00 */ u32 w : 8;
    u32 h : 8;
    u32 x : 10;
    u32 pad0 : 6;
    /* 0x04 */ u32 y : 10;
    u32 mode : 4;
    u32 pad1 : 18;
    /* 0x08 */ u32 v : 8;
    u32 clut : 12;
    u32 pad2 : 12;
    /* 0x0C */ u32 cx : 10;
    u32 cy : 10;
    u32 mode2 : 4;
#ifdef PLATFORM_PC
    /* In the last byte of the word, as GCC places it: MSVC would start a
     * u8 after bit-fields in a new word and move everything below by 4. */
    u32 flags : 8;
#else
    u8 flags;
#endif
    /* 0x10 */ u8 u0;
    /* 0x11 */ u8 v0;
    /* 0x12 */ u8 w0;
    /* 0x13 */ u8 h0;
    /* 0x14 */ u16 tpage;
    /* 0x16 */ u16 clutid;
    /* 0x18 */ u16 count;
    /* 0x1A */ u8 pad1A[0x28 - 0x1A];
} TexEnt;
#ifdef PLATFORM_PC
typedef char TexEnt_size_check[sizeof(TexEnt) == 0x28 ? 1 : -1];
#endif

typedef struct TexDesc
{
    /* 0x0 */ u16 w;
    /* 0x2 */ s16 h;
    /* 0x4 */ s16 mode;
    /* 0x6 */ s16 idx;
    /* 0x8 */ s32 off;
} TexDesc;

extern TexEnt D_800D11E0[];
extern s32 func_8003DCDC(void);
extern s32 func_8003DBF8(void);
extern s32 func_8003D648();

void func_8004DAAC(u8 *ents, u8 *data, s32 count, s32 b, s32 c);
void func_8004DA68();

/* A lit vertex record: position, three normals and a colour. */
typedef struct LitVert
{
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ s16 pad;
    /* 0x08 */ SVECTOR n[3];
    /* 0x20 */ u8 r;
    /* 0x21 */ u8 g;
    /* 0x22 */ u8 b;
    /* 0x23 */ u8 code;
} LitVert; /* size 0x24 */

typedef struct S32x3
{
    s32 v[3];
} S32x3;

extern const S32x3 D_80034D1C; /* {1, 3, 16} */
extern u8 D_800BFD34[];

#endif /* RENDER3D_H */
