/*
 * text.c: the on-screen text / font system (printf-style drawing).
 */

#include "text.h"
#include <stdarg.h>
#include "../engine/heap.h"
#include "../engine/script.h"
#include "display.h"
#include "sound.h"
#include "texture.h"

const char D_800351C4[] = "0123456789ABCDEF";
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
        id = ((s32(*)(void))func_80055C70)();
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
    ((void (*)(void))func_80045F54)();
}

void func_80045F48(s32 arg0)
{
    D_80083588 = arg0;
}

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

/* Initialised data (.data) of this file. */
/* The large font, BFNTLGSM: the header, then the glyph table ({u, v, w, h} each). */
Font D_800798F4 = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    33,
    31,
    18,
    2,
    33,
    95,
    128,
    128,
    128,
    {18,  0,   12, 31, 30,  0,   23, 31, 84,  0,   27, 31, 53,  0,   31, 31, 111, 0,   28, 31, 139, 0,   24, 31,
     163, 0,   14, 31, 177, 0,   12, 31, 189, 0,   12, 31, 201, 0,   17, 31, 218, 0,   20, 31, 0,   31,  9,  31,
     9,   31,  19, 31, 28,  31,  9,  31, 37,  31,  24, 31, 61,  31,  26, 31, 87,  31,  15, 31, 102, 31,  26, 31,
     128, 31,  24, 31, 152, 31,  23, 31, 175, 31,  22, 31, 197, 31,  20, 31, 217, 31,  23, 31, 0,   62,  25, 31,
     25,  62,  25, 31, 0,   0,   0,  0,  0,   0,   0,  0,  0,   0,   0,  0,  0,   0,   0,  0,  0,   0,   0,  0,
     0,   0,   0,  0,  0,   0,   0,  0,  50,  62,  24, 31, 74,  62,  25, 31, 99,  62,  28, 31, 127, 62,  26, 31,
     153, 62,  22, 31, 175, 62,  22, 31, 197, 62,  29, 31, 226, 62,  24, 31, 0,   93,  12, 31, 12,  93,  18, 31,
     30,  93,  27, 31, 57,  93,  18, 31, 75,  93,  25, 31, 100, 93,  24, 31, 124, 93,  26, 31, 150, 93,  27, 31,
     177, 93,  29, 31, 206, 93,  26, 31, 0,   124, 31, 31, 31,  124, 25, 31, 56,  124, 26, 31, 82,  124, 27, 31,
     109, 124, 31, 31, 140, 124, 27, 31, 167, 124, 29, 31, 196, 124, 29, 31, 0,   155, 11, 31, 11,  155, 24, 31,
     35,  155, 11, 31, 46,  155, 17, 31, 63,  155, 19, 31, 82,  155, 14, 31, 50,  62,  24, 31, 74,  62,  25, 31,
     99,  62,  28, 31, 127, 62,  26, 31, 153, 62,  22, 31, 175, 62,  22, 31, 197, 62,  29, 31, 226, 62,  24, 31,
     0,   93,  12, 31, 12,  93,  18, 31, 30,  93,  27, 31, 57,  93,  18, 31, 75,  93,  25, 31, 100, 93,  24, 31,
     124, 93,  26, 31, 150, 93,  27, 31, 177, 93,  29, 31, 206, 93,  26, 31, 0,   124, 31, 31, 31,  124, 25, 31,
     56,  124, 26, 31, 82,  124, 27, 31, 109, 124, 31, 31, 140, 124, 27, 31, 167, 124, 29, 31, 196, 124, 29, 31,
     96,  155, 11, 31, 107, 155, 12, 31, 119, 155, 11, 31, 130, 155, 17, 31, 0,   0,   0,  0,  0,   0,   0,  0}};
/* The small font, BFNTSMSM: the header, then the glyph table ({u, v, w, h} each). */
Font D_80079A94 = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    12,
    12,
    6,
    1,
    33,
    95,
    255,
    160,
    64,
    {6,   0,  6,  12, 11,  0,  9,  8,  19,  0,  12,  11, 30,  0,  11,  11, 90, 35, 7,  11, 52, 0,  9,  12, 60, 0,
     6,   8,  65, 0,  6,   12, 70, 0,  6,   12, 75,  0,  7,   9,  81,  0,  9,  12, 89, 0,  5,  12, 93, 0,  8,  7,
     100, 0,  4,  12, 103, 0,  10, 11, 112, 0,  11,  12, 0,   12, 6,   13, 5,  12, 11, 13, 15, 12, 10, 13, 24, 12,
     9,   13, 32, 12, 9,   13, 40, 12, 9,   13, 48,  12, 9,   13, 56,  12, 11, 13, 66, 12, 10, 13, 0,  0,  0,  0,
     0,   0,  0,  0,  0,   0,  0,  0,  0,   0,  0,   0,  0,   0,  0,   0,  0,  0,  0,  0,  0,  0,  0,  0,  75, 12,
     10,  13, 84, 12, 11,  13, 94, 12, 11,  13, 104, 12, 11,  13, 0,   24, 8,  13, 7,  24, 9,  13, 16, 24, 11, 13,
     26,  24, 10, 13, 36,  24, 6,  13, 41,  24, 8,   13, 48,  24, 11,  13, 58, 24, 8,  13, 65, 24, 10, 13, 74, 24,
     10,  13, 83, 24, 11,  13, 93, 24, 11,  13, 103, 24, 12,  13, 114, 24, 11, 13, 0,  35, 12, 13, 11, 35, 11, 13,
     21,  35, 10, 13, 30,  35, 11, 13, 40,  35, 13,  13, 52,  35, 11,  13, 62, 35, 12, 13, 73, 35, 12, 13, 85, 35,
     4,   11, 40, 0,  13,  12, 98, 35, 4,   11, 103, 35, 5,   11, 109, 35, 6,  11, 0,  47, 6,  8,  75, 12, 10, 13,
     84,  12, 11, 13, 94,  12, 11, 13, 104, 12, 11,  13, 0,   24, 8,   13, 7,  24, 9,  13, 16, 24, 11, 13, 26, 24,
     10,  13, 36, 24, 6,   13, 41, 24, 8,   13, 48,  24, 11,  13, 58,  24, 8,  13, 65, 24, 10, 13, 74, 24, 10, 13,
     83,  24, 11, 13, 93,  24, 11, 13, 103, 24, 12,  13, 114, 24, 11,  13, 0,  35, 12, 13, 11, 35, 11, 13, 21, 35,
     10,  13, 30, 35, 11,  13, 40, 35, 13,  13, 52,  35, 11,  13, 62,  35, 12, 13, 73, 35, 12, 13, 5,  47, 5,  11,
     9,   47, 5,  12, 13,  47, 5,  11, 17,  47, 8,   8,  0,   0,  0,   0,  0,  0,  0,  0}};
