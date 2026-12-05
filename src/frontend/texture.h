#ifndef TEXTURE_H
#define TEXTURE_H

/*
 * texture.c: textures and VRAM.
 */

#include "frontend.h"

/* The header of a texture: where it is in VRAM and how to draw it (12 bytes,
 * returned by func_80056D38 and func_800568B0; TexEntry is the same data seen
 * as bit fields). */
typedef struct TexInfo
{
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ u16 x;    /* VRAM x (0x3C0: texture page) */
    /* 0x04 */ s32 info; /* low byte: v, 0x3C00: colour mode */
    /* 0x08 */ union
    {
        u32 word;
        struct
        {
            u32 unk8 : 8;
            u32 id : 12; /* bits 16..19 (>> 8): CLUT x */
            u32 unkA : 12;
        } bits;
    } clut;
} TexInfo;

/* VRAM texture slot (see func_800556C0 / func_800568B0). */
typedef struct TexEntry
{
    /* 0x00 */ u32 w : 8;
    /* 0x01 */ u32 h : 8;
    /* 0x02 */ u32 x : 10;
    u32 pad0 : 6;
    /* 0x04 */ u32 y : 10;
    u32 bpp : 4;
    u32 pad1 : 2;
    /* 0x06 */ u32 idx : 8;
    /* 0x07 */ u32 u : 8;
    /* 0x08 */ u32 v : 8;
    /* 0x09 */ u32 clut : 12;
    u32 level : 4;
    /* 0x0B */ u32 bits : 8;
} TexEntry;

/* A front end picture: its name in the TIM pack and a count (frames?). */
typedef struct ArtEntry
{
    /* 0x0 */ char *name;
    /* 0x4 */ s16 count; /* sprites cut from it */
    /* 0x6 */ s16 unk6;
} ArtEntry;

/* ---- .rodata ------------------------------------------------------------ */
extern const char D_80035A7C[]; /* "Out of VRAM allocating texture %d %d" */

/* ---- .sdata ------------------------------------------------------------- */
extern s32 D_80083758; /* list of loaded textures */
extern char *D_8008375C;
extern s32 D_80083760;
extern s32 D_80083764;
extern s32 D_80083768;
extern s32 D_8008376C;
extern s32 D_80083770;
extern s32 D_80083774;
extern s32 D_80083778;
extern s32 D_8008377C;
extern s32 D_80083780; /* the screen has been shown once */
extern s32 D_80083784;
extern s32 D_80083788;
extern s32 D_8008378C;
extern s32 D_80083790;
extern u16 D_80083794[4];
extern s32 D_8008379C;
extern char D_800837A0[4]; /* "TIM" */

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083C60;
extern s32 D_80083BF8;
extern s32 D_80083B80;
extern s32 D_80083C50; /* texture node pool (func_80054814) */

/* ---- defined by the data blobs ------------------------------------------ */
extern u8 D_801BB308[];
extern u8 D_8007A594[];
extern char D_800837A4[];
extern u8 D_801BB5B0[];
extern MATRIX D_80087EF8;
extern MATRIX D_801BC1A0;
extern u8 *D_801BB498[];
extern DR_MODE D_80084568[];
extern DR_MODE D_80084580[];
extern TexEntry D_80084598;

s32 func_80054564(u32 *p, u32 *out);
s32 func_800545EC(void *tim);
TIM_IMAGE *func_800545F8(TIM_IMAGE *image);
void func_80054654(s32 pkt, s32 a1, s32 flags);
void func_80054680(void);
void func_80054788(s32 a0, s32 a1, s32 a2, s32 *out0, s32 *out1);
s32 func_80054814(s32 elem, s32 count);
s32 func_800548D4(s32 mgr);
void func_80054944(s32 mgr, s32 node);
void func_800549E0(s32 mgr);
void func_80054A88(s32 a0, s32 a1);
void func_80054B6C(s32 a0);
s32 func_80054BC8(s32 list, s32 obj, s32 b, s32 id);
void func_80054CB4(void);
s32 func_80054D1C(void);
void func_80054D3C(void);
s32 func_80054D78(void);
s32 func_80054D98(void);
s32 func_80054DF0(void);
s32 func_80054E3C(void);
s32 func_80054E60(void);
s32 func_80054EA0(void);
s32 func_80054EF8(void);
s32 func_80054F38(void);
s32 func_80054FA4(void);
s32 func_80054FE8(void);
s32 func_8005502C(void);
s32 func_80055074(void);
s32 func_800550BC(void);
s32 func_80055108(void);
s32 func_80055154(void);
s32 func_8005519C(void);
s32 func_800551E4(void);
s32 func_80055274(void);
void func_80055330(s32 p, s32 mgr);
s32 func_800553A0(s32 a0, char *a1);
s32 func_80055438(void);
void func_80055468(void);
void func_80055534(void);
void func_8005553C(void);
void func_80055544(s16 lvl, s16 idx, u8 bits);
s32 func_800556C0(s32 w, s32 h, TexEntry *entry);
void func_80055B58(void);
void func_80055C68(void);
u16 func_80055C70(void);
void func_80055CDC(s32 a0);
void func_80055D34(s32 a0);
s32 func_80055D54(void);
s32 func_80055DE0(u8 *prim, s32 type, s32 abe);
s32 func_80055F3C(char *name);
s32 func_80056014(s32 obj, s16 *v);
void func_80056090(s16 *dst, s16 *src, s32 obj);
void func_80056114(s32 a0);
s32 func_80056170(s32 a0);
void func_800561D0(void);
void func_800561D8(u8 *obj, MATRIX *m, s32 flag);
void func_80056420(s32 obj);
void *func_800565B0(char *name, s32 image);
void func_800566B0(s32 a0);
s32 func_800567B0(s32 name);
void func_80056880(s32 a0, s32 *a1);
void *func_800568B0(s32 handle);

#endif /* TEXTURE_H */
