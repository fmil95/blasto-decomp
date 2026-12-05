#ifndef TEXT_H
#define TEXT_H

/*
 * text.c: the on-screen text / font system (printf-style drawing).
 */

#include "frontend.h"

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

/* One glyph of a font image: texture offset and size. */
typedef struct GlyphInfo
{
    /* 0x00 */ u8 u;
    /* 0x01 */ u8 v;
    /* 0x02 */ u8 w;
    /* 0x03 */ u8 h;
} GlyphInfo;

/* Font with its glyph table (Font.unk20) seen as GlyphInfo entries. */
typedef struct FontGlyphs
{
    /* 0x00 */ u8 head[0x20];
    /* 0x20 */ GlyphInfo glyphs[(0x1A0 - 0x20) / 4];
} FontGlyphs;

#define FONT_GLYPH(font, i) (((FontGlyphs *)(font))->glyphs[i])

/* A texture already in VRAM (func_800565B0). */
typedef struct TexImage
{
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ u32 pad1C : 16;
    /* 0x1C */ u32 x : 10; /* VRAM position */
    /* 0x1C */ u32 pad1C_26 : 6;
    /* 0x20 */ u32 y : 10;
    /* 0x20 */ u32 pad20 : 22;
    /* 0x24 */ u32 pad24 : 8;
    /* 0x24 */ u32 clut : 12; /* CLUT row and column */
    /* 0x24 */ u32 pad24_20 : 12;
} TexImage;

/* One entry of the text draw list: a textured quad (plus an outline pass). */
typedef struct TextPrim
{
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r;
    /* 0x05 */ u8 g;
    /* 0x06 */ u8 b;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 u2;
    /* 0x1D */ u8 v2;
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
    /* 0x24 */ u8 u3;
    /* 0x25 */ u8 v3;
    /* 0x26 */ u8 unk26[2];
} TextPrim; /* size 0x28 */

/* ---- .rodata ------------------------------------------------------------ */
extern const char D_800351C4[]; /* "0123456789ABCDEF" */

/* ---- .sdata ------------------------------------------------------------- */
extern s16 D_80083570;
extern s16 D_80083572;
extern u16 D_80083574;
extern s16 D_80083576;
extern const char *D_80083578;
extern u8 D_8008357C;
extern char D_80083580[4];
extern char D_80083584[4];
extern s32 D_80083588;
extern char D_8008358C[8];

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern Font *D_80083AE0;
extern s32 D_80083AE4;
extern s16 D_80083AF4;
extern s16 D_80083AF8;
extern s32 D_80083AFC;
extern s32 D_80083C9C;
extern u8 D_80083CBC;

/* ---- defined by the data blobs ------------------------------------------ */
extern Font D_800798F4; /* large font */
extern Font D_80079A94; /* small font */
extern void *D_80083AEC[2];
extern u8 D_80083CBD;
extern u8 D_80083CBE;
extern Font *D_800840D8[8];

void func_80045638(s32 a, s32 b);
void func_80045754(void);
void func_800457C0(Font *font, char *name, s32 data);
void func_80045A94(Font *font);
s16 func_80045AE4(Font *font);
s32 func_80045B40(s16 id);
void func_80045B98(void);
void func_80045BB4(s32 r, s32 g, s32 b);
void func_80045C20(s32 font, s16 a1, s32 a2, s16 a3, s16 a4, s32 a5);
s32 func_80045CDC(s32 arg0);
s16 func_80045D2C(char *text);
void func_80045EFC(s32 a, s32 b, s32 c);
void func_80045F28(void);
void func_80045F48(s32 arg0);
void func_80045F54(s32 x, s32 y, char *fmt, ...);
void func_80046AA0(s32 x, s32 y, char *text, s32 d);

#endif /* TEXT_H */
