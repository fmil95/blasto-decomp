/*
 * text.c: the on-screen text / font system (printf-style drawing).
 */

#include "frontend.h"
#include <stdarg.h>

/* The whole original frontend keeps the running script in $s7 (see draw.c),
 * so this TU must not allocate it either. */
typedef struct Script
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ s32 result;
} Script;

register Script *script asm("s7");

void *func_8003DAC8(u32 size, s32 b, s32 clear);
void func_8003DB38(void *ptr);
void func_80055D34(s32 id);
void func_800566B0(s32 image);
const char D_800351C4[] = "0123456789ABCDEF";
extern void *D_80083AEC[2];
extern u8 D_80083CBD;
extern u8 D_80083CBE;
extern Font *D_800840D8[8];
s32 func_80055C70(void);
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
s16 func_80045D2C(char *text);
void func_80045F54(s32 x, s32 y, char *fmt, ...);
/* Small data owned by this file, in address order. */
s16 D_80083570 = 0;
s16 D_80083572 = 0;
u16 D_80083574 = 1;
s16 D_80083576 = 0;
const char *D_80083578 = D_800351C4;
u8 D_8008357C = 1;
char D_80083580[4] = "TIM";
char D_80083584[4] = "%c";
s32 D_80083588 = 0;
char D_8008358C[8] = "%j%s";
Font *D_80083AE0;
s32 D_80083AE4;
s16 D_80083AF4;
s16 D_80083AF8;
s32 D_80083AFC;
s32 D_80083C9C;
u8 D_80083CBC;

void func_80045638(s32 a, s32 b)
{
    s16 lines = a;
    s16 i;

    if (b == 0)
    {
        lines = 500;
    }
    D_80083C9C = b;
    D_80083CBE = 0x80;
    D_80083CBD = 0x80;
    D_80083CBC = 0x80;
    for (i = 0; i < 8; i++)
    {
        D_800840D8[i] = 0;
    }
    D_80083AE0 = 0;
    D_80083570 = 0;
    D_80083AE4 = 0x1000;
    D_80083576 = 0;
    D_80083AFC = 0;
    if (D_80083C9C != 0)
    {
        for (i = 0; i < 2; i++)
        {
            D_80083AEC[i] = func_8003DAC8(lines * 0x28, 0, 1);
        }
    }
    D_80083AF4 = lines;
    D_80083AF8 = 0;
    D_8008357C = 0;
}

void func_80045754(void)
{
    s32 i;

    if (D_80083C9C != 0)
    {
        for (i = 0; i < 2; i++)
        {
            if (D_80083AEC[i] != 0)
            {
                func_8003DB38(D_80083AEC[i]);
            }
        }
    }
    D_8008357C = 1;
}

/* Loads a font image (from `data`, or the TIM file `name`) and sets up its texture page and CLUT. */
void func_800457C0(Font *font, char *name, s32 data)
{
    char path[104];
    s32 image;
    TIM_IMAGE tim;
    TexImage *tex;
    u8 opened = 0;
    s32 id;

    if (data == 0)
    {
        strcpy(path, (char *)func_80052898(name, D_80083580));
        image = func_80050D58((s32)path);
        opened = 1;
    }
    else
    {
        image = data;
    }
    func_800545EC((void *)image);
    func_800545F8(&tim);
    if (tim.prect->w < 128 && tim.prect->h < 128)
    {
        tex = func_800565B0(name, image);
        font->unk6 = getTPage(tim.mode & 3, 0, tex->x, tex->y);
        font->unk8 = getClut(((tex->clut & 0xF00) ? ((tex->clut >> 8) << 6) + 0x2C0 : 0x300), (tex->clut & 0xFF));
        font->unkA = (tex->x % 64) << (2 - (tim.mode & 3));
        *(s16 *)&font->unkC = tex->y & 0xFF; /* unkC and unkD as one halfword */
        font->unk5 = -1;
        font->unk0 = (s32)tex;
    }
    else
    {
        id = func_80055C70();
        tim.crect->x = 0x300;
        tim.crect->y = id & 0xFF;
        font->unk6 = getTPage(tim.mode & 3, 0, tim.prect->x, tim.prect->y);
        font->unk8 = getClut(tim.crect->x, tim.crect->y);
        font->unkA = (s16)(tim.prect->x % 64) << (2 - (tim.mode & 3));
        *(s16 *)&font->unkC = tim.prect->y & 0xFF;
        font->unk5 = id;
        font->unk0 = 0;
        LoadClut(tim.caddr, tim.crect->x, tim.crect->y);
        DrawSync(0);
        LoadImage(tim.prect, tim.paddr);
        DrawSync(0);
    }
    if (opened)
    {
        func_80050D58(0);
    }
}

void func_80045A94(Font *font)
{
    if (font->unk0 != 0)
    {
        func_800566B0(font->unk0);
        font->unk0 = 0;
        return;
    }
    func_80055D34(font->unk5);
}

/* Registers `font` in a free font slot; returns the slot, or 0 if none is free. */
s16 func_80045AE4(Font *font)
{
    s16 i;

    for (i = 0; i < 8; i++)
    {
        if (D_800840D8[i] == 0)
        {
            D_800840D8[i] = font;
            return i;
        }
    }
    return 0;
}

s32 func_80045B40(s16 id)
{
    Font *font;

    if ((u16)id >= 8 || (font = D_800840D8[id]) == 0)
    {
        return 0;
    }
    D_800840D8[id] = 0;
    if (font == D_80083AE0)
    {
        D_80083AE0 = 0;
    }
    return 1;
}

void func_80045B98(void)
{
    D_80083AF8 = 0;
    D_80083576 = 1 - D_80083576;
}

void func_80045BB4(s32 r, s32 g, s32 b)
{
    u16 *colour;

    if (r == -1 && g == r && b == g)
    {
        colour = &D_80083AE0->unk1A;
        D_80083CBC = *colour++;
        D_80083CBD = *colour++;
        D_80083CBE = *colour;
        return;
    }
    D_80083CBC = r;
    D_80083CBD = g;
    D_80083CBE = b;
}

/* Sets the text style; -1 leaves a parameter unchanged. */
void func_80045C20(s32 font, s16 a1, s32 a2, s16 a3, s16 a4, s32 a5)
{
    if (a1 != -1)
    {
        D_80083570 = a1;
    }
    if (a2 != -1)
    {
        D_80083AE4 = a2;
    }
    if ((s16)font != -1)
    {
        if ((u16)font >= 8)
        {
            D_80083AE0 = 0;
        }
        else
        {
            D_80083AE0 = D_800840D8[(s16)font];
        }
    }
    if (a3 != -1)
    {
        D_80083572 = a3;
    }
    if (a4 != -1)
    {
        D_80083574 = a4;
    }
    if (a5 != -1)
    {
        D_80083AFC = a5;
    }
    func_80045BB4(-1, -1, -1);
}

/* Width of character 0 of font `arg0`, scaled by the current spacing. */
s32 func_80045CDC(s32 arg0)
{
    if ((u16)arg0 >= 8)
    {
        return 0;
    }
    return D_800840D8[(s16)arg0]->unk10 * D_80083AE4 * 0x10 >> 0x10;
}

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

/* Width of `text` in the current font, skipping format and control codes. */
s16 func_80045D2C(char *text)
{
    s32 width;
    u8 c;
    s16 skip;
    s32 i;

    width = 0;
    if (D_80083AE0 == 0)
    {
        return 0;
    }
    while ((c = *text++) != 0)
    {
        skip = 0;
        if (c == '%')
        {
            while ((u8)(*text++ - '0') < 10)
            {
            }
            text--;
            switch (*text)
            {
                case 'C':
                case 'D':
                case 'F':
                case 'J':
                case 'S':
                case 'U':
                case 'X':
                case 'c':
                case 'd':
                case 'f':
                case 'j':
                case 's':
                case 'u':
                case 'x':
                    text++;
                    skip = 1;
                    break;
            }
        }
        if (c == '~')
        {
            switch (*text)
            {
                case 'C':
                case 'c':
                    for (i = 0; i < 4; i++)
                    {
                        if (*text == 0)
                        {
                            break;
                        }
                        text++;
                    }
                    skip = 1;
                    break;
                case 'I':
                case 'i':
                    text++;
                    skip = 1;
                    break;
                case 'J':
                case 'j':
                    text++;
                    if (*text == '-')
                    {
                        text++;
                    }
                    for (i = 0; i < 2; i++)
                    {
                        if (*text == 0)
                        {
                            break;
                        }
                        text++;
                    }
                    skip = 1;
                    break;
            }
        }
        if (!skip)
        {
            if (D_80083570 != 0)
            {
                if (c == ' ')
                {
                    width += D_80083AE0->unk12 * D_80083AE4 >> 12;
                    continue;
                }
                width += (FONT_GLYPH(D_80083AE0, c - D_80083AE0->unk16).w + D_80083AE0->unk14) * D_80083AE4 >> 12;
            }
            else
            {
                width += D_80083AE0->unkE * D_80083AE4 >> 12;
            }
        }
    }
    return width;
}

/* Prints one character at the text cursor. */
void func_80045EFC(s32 a, s32 b, s32 c)
{
    func_80045F54(a, b, D_80083584, c & 0xFF);
}

void func_80045F28(void)
{
    ((void (*)())func_80045F54)();
}

void func_80045F48(s32 arg0)
{
    D_80083588 = arg0;
}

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
/* Fetches the next int-sized variadic argument. */
static inline s32 func_arg(va_list *ap)
{
    s32 *arg = *ap;

    *ap = arg + 1;
    return *arg;
}

/* printf-style text drawing at (x, y) in the current font and colour. */
void func_80045F54(s32 x, s32 y, char *fmt, ...)
{
    char num[100];
    char buf[100];
    POLY_FT4 tmp;
    POLY_FT4 shadow;
    va_list ap;
    char *out;
    char *p;
    POLY_FT4 *prim;
    POLY_FT4 *src;
    s16 len;
    s32 width;
    u32 v;
    s32 sv;
    u8 neg;
    u8 c;
    s32 ch;
    u8 r;
    u8 g;
    u8 b;
    u8 u;
    u8 tv;
    s32 jy;
    s32 grey;
    s32 i;
    s32 w;
    s32 h;
    s32 sx;

    prim = 0;
    va_start(ap, fmt);
    if (D_80083AE0 == 0)
    {
        return;
    }
    len = 0;
    out = buf;
    jy = 0;
    while ((c = *fmt) != 0 && len < 99)
    {
        if (c != '%')
        {
            *out++ = *fmt++;
            len++;
            continue;
        }
        width = 0;
        if ((c = *++fmt) == '%')
        {
            *out++ = *fmt++;
            len++;
            continue;
        }
        while ((u8)(c - '0') < 10)
        {
            width = width * 10 + (c - '0');
            c = *++fmt;
        }
        if (width <= 0)
        {
            width = 1;
        }
        p = num + sizeof(num);
        if (c != 0)
        {
            fmt++;
        }
        switch (c)
        {
            case 'D':
            case 'd':
                v = func_arg(&ap);
                neg = 0;
                if ((s32)v < 0)
                {
                    v = -v;
                    neg = 1;
                }
                i = 0;
                goto digit;
more:
                if (v == 0)
                {
                    goto sign;
                }
digit:
                *--p = v % 10 + '0';
                i++;
                v /= 10;
                if (i != 0)
                {
                    goto more;
                }
                goto digit;
sign:
                if (neg)
                {
                    *--p = '-';
                    i++;
                }
                break;
            case 'C':
            case 'c':
                *--p = func_arg(&ap);
                i = 1;
                break;
            case 'S':
            case 's':
                p = (char *)func_arg(&ap);
                i = strlen(p);
                break;
            case 'J':
            case 'j':
                sv = func_arg(&ap);
                i = 4;
                if (sv < 0)
                {
                    sv = -sv;
                    i = 5;
                    *--p = sv % 10 + '0';
                    *--p = sv / 10 % 10 + '0';
                    *--p = '-';
                }
                else
                {
                    *--p = sv % 10 + '0';
                    *--p = sv / 10 % 10 + '0';
                }
                *--p = 'J';
                *--p = '~';
                break;
            default:
                i = 0;
                break;
        }
        if (i < width)
        {
            do
            {
                *out++ = ' ';
                if (++len >= 99)
                {
                    break;
                }
            } while (i < --width);
        }
        while (--i != -1 && len < 99)
        {
            *out++ = *p++;
            len++;
        }
    }
    *out = 0;

    if (D_80083C9C != 0)
    {
        prim = D_80083AEC[D_80083576];
        prim += D_80083AF8;
    }
    r = D_80083CBC;
    g = D_80083CBD;
    b = D_80083CBE;
    grey = (r + g + b) / 3;
    u = D_80083AE0->unkA;
    tv = D_80083AE0->unkC;
    p = buf;
    while (*p != 0 && D_80083AF8 < D_80083AF4)
    {
        ch = *p++;
        switch (ch)
        {
            case '~':
                c = *p++;
                if (c == 'j' || c == 'J')
                {
                    if (*p == '-')
                    {
                        jy = '0' - ((p[1] - '0') * 10 + p[2]);
                        p += 3;
                    }
                    else
                    {
                        jy = (p[0] - '0') * 10 + p[1] - '0';
                        p += 2;
                    }
                    jy = jy * D_80083AE4 >> 12;
                }
                break;
            case ' ':
                if (D_80083570 != 0)
                {
                    x += D_80083AE0->unk12 * D_80083AE4 >> 12;
                }
                else
                {
                    x += D_80083AE0->unkE * D_80083AE4 >> 12;
                }
                break;
            default:
                if (ch < D_80083AE0->unk16 || ch >= D_80083AE0->unk16 + D_80083AE0->unk18)
                {
                    break;
                }
                i = ch - D_80083AE0->unk16;
                w = FONT_GLYPH(D_80083AE0, i).w * D_80083AE4 >> 12;
                h = FONT_GLYPH(D_80083AE0, i).h * D_80083AE4 >> 12;
                if (D_80083C9C == 0)
                {
                    prim = &tmp;
                    if (D_80083588 == 0)
                    {
                        prim = (POLY_FT4 *)D_80083C70;
                        setPolyFT4(D_80083C70);
                        D_80083C70 += sizeof(POLY_FT4);
                    }
                }
                setPolyFT4(prim);
                setSemiTrans(prim, D_80083572);
                setUVWH(prim, u + FONT_GLYPH(D_80083AE0, i).u, tv + FONT_GLYPH(D_80083AE0, i).v,
                        FONT_GLYPH(D_80083AE0, i).w - 1, FONT_GLYPH(D_80083AE0, i).h - 1);
                setRGB0(prim, r, g, b);
                sx = x;
                if (D_80083570 == 0)
                {
                    sx = x +
                         (((D_80083AE0->unkE * D_80083AE4 >> 12) - (FONT_GLYPH(D_80083AE0, i).w * D_80083AE4 >> 12)) >>
                          1);
                }
                setXYWH(prim, sx, y + jy, w - 1, h - 1);
                prim->clut = D_80083AE0->unk8;
                prim->tpage = (D_80083AE0->unk6 & 0xFF9F) | ((D_80083574 & 3) << 5);
                if (D_80083588 == 0)
                {
                    addPrim(D_80083C1C + (D_80083AFC & 0x7FF), prim);
                }
                if (D_80083588 != 0)
                {
                    prim = &shadow;
                    func_8003D9C4(prim, &tmp, sizeof(POLY_FT4));
                }
                else
                {
                    src = prim;
                    if (D_80083C9C == 0)
                    {
                        prim = (POLY_FT4 *)D_80083C70;
                        setPolyFT4(D_80083C70);
                        D_80083C70 += sizeof(POLY_FT4);
                    }
                    else
                    {
                        prim++;
                    }
                    func_8003D9C4(prim, src, sizeof(POLY_FT4));
                }
                setXYWH(prim, sx - (w + 7) / 8, y + jy + (h + 15) / 16, w - 1, h - 1);
                setRGB0(prim, grey, grey, grey);
                setSemiTrans(prim, 1);
                prim->tpage = (D_80083AE0->unk6 & 0xFF9F) | 0x40;
                if (D_80083588 != 0)
                {
                    DrawPrim(prim);
                    DrawPrim(&tmp);
                }
                else
                {
                    addPrim(D_80083C1C + ((D_80083AFC + 1) & 0x7FF), prim);
                }
                if (D_80083588 == 0)
                {
                    D_80083AF8 += 2;
                }
                jy = -jy;
                if (D_80083C9C != 0)
                {
                    prim++;
                }
                if (D_80083570 != 0)
                {
                    x += (FONT_GLYPH(D_80083AE0, i).w + D_80083AE0->unk14) * D_80083AE4 >> 12;
                }
                else
                {
                    x += D_80083AE0->unkE * D_80083AE4 >> 12;
                }
                break;
        }
    }
}

/* Prints a string centred on x. */
void func_80046AA0(s32 x, s32 y, char *text, s32 d)
{
    s32 pad[2];

    func_80045F54(x - func_80045D2C(text) / 2, y, D_8008358C, d, text);
}
