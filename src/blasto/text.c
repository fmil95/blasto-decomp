/*
 * text.c: on-screen text and fades.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "text.h"

const char D_800366A8[] = "0123456789ABCDEF";
const char D_800366BC[] = "";

u16 D_800CD996;

u16 D_800CDBD0;

s32 D_800CD9A8;

u8 D_800CDE08;

s16 D_800CD990;

s8 D_800CD99C;

s32 D_800CDBC0;

s16 D_800CDBCC;

s32 D_800CDBD4;

s32 D_800CDDE0;

void *D_800CD98C;

s16 D_800CD992;

s16 D_800CD994;

s32 D_800CDCFC;
s16 D_800CDEB4;
char *D_800CD914;
char *D_800CD920;
s16 D_800CDBB4;
u8 D_800CDBE8;

void func_800A07E0(s32 port, u8 *state, s16 *next)
{
    char name[0x20];
    char title[0x68];
    u8 *data;
    u8 isNew;
    CardDirEntry *entry;
    u8 *old;
    u8 *save;
    TextCardBlockHeader *header;
    SaveHeader *file;
    u8 *buf;
    s32 total;
    u8 blocks;
    s16 status;

    D_800CDCFC += 4 - (D_800CDCFC & 3);
    isNew = 0;
    strcpy(name, D_800CD914);
    for (entry = D_801F3968; entry->unk18 != 0xAAAAA; entry++)
    {
        if (strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    if (entry->unk18 == 0xAAAAA)
    {
        entry = NULL;
        isNew = 1;
        if (D_800CDBF0[port != 0].unk1 <= 0)
        {
            *state = 7;
            return;
        }
    }
    if (entry != NULL)
    {
        old = func_8009BD2C(entry->unk18, 0, 1);
        save = func_8009BD2C(D_800CDCFC + 0x24 + entry->unk18, 0, 1);
        if (func_8009D80C(entry, old, entry->unk18, port) < 0)
        {
            *state = 1;
            return;
        }
        header = (TextCardBlockHeader *)(old + 0x200);
        func_8009BC28(save, old, 0x200);
        func_8009BC28(save + 0x200, header, 0x2C);
        header = (TextCardBlockHeader *)(save + 0x200);
        func_800A0C7C((SaveHeader *)(save + 0x22C));
        buf = save;
        data = save;
        header->count = 1;
        header->unkC = ((SaveHeader *)(save + 0x22C))->slot;
        header->unkD = ((SaveHeader *)(save + 0x22C))->slot;
        header->size = ((SaveHeader *)(save + 0x22C))->size + 0x2C;
    }
    else
    {
        old = func_8009BD2C(D_800CDCFC + 0x250, 0, 1);
        save = NULL;
        header = (TextCardBlockHeader *)(old + 0x200);
        header->size = 0x2C;
        header->count = 0;
        header->magic = 0xBABEFACE;
        buf = old;
        data = old;
        header->unkC = D_800CDEB4;
        file = (SaveHeader *)((u8 *)header + header->size);
        header->unkD = D_800CDEB4;
        header->unk26 = 0;
        header->unk27 = 1;
        header->unkE = 0;
        func_800A0C7C(file);
        header->size += file->size;
        header->count++;
    }
    header->unk8 = 9;
    header->unk1C = BOOT_PARAMS->unk18;
    header->unk1E = BOOT_PARAMS->unk1C;
    header->unk20 = BOOT_PARAMS->unk20;
    header->unk22 = BOOT_PARAMS->unk24;
    header->unk24 = BOOT_PARAMS->unkB2;
    header->unk25 = BOOT_PARAMS->unk2C;
    header->unk27 = BOOT_PARAMS->unk28;
    if (header->unk26 == 0)
    {
        header->unk26 = BOOT_PARAMS->unkB4;
    }
    if (header->unkE == 0)
    {
        header->unkE = BOOT_PARAMS->unkAC;
    }
    func_8009BC28(header->buttons, BOOT_PARAMS->unk30, 12);
    total = header->size + 0x200;
    if (total & 0x7F)
    {
        total = ((total >> 7) + 1) << 7;
    }
    blocks = total / 0x2000 + ((total & 0x1FFF) ? 1 : 0);
    if (blocks < 2)
    {
        blocks = 1;
    }
    if (isNew)
    {
        bzero(buf, 0x200);
        buf[0] = 'S';
        buf[1] = 'C';
        buf[2] = 0x11;
        buf[3] = blocks;
        strcpy(title, (char *)func_80052990(D_800CD978, D_800CD980));
        func_8009DB0C(buf, title);
    }
    strcpy(title, D_800CD920);
    strcat(title, D_800CD984);
    strcat(title, D_800C4BA4[D_800CDEB4]);
    func_800A25D8((u8 *)title, buf + 4);
    status = func_8009D914(entry, name, data, total, port);
    if (status >= 0)
    {
        *state = 17;
        D_800CDBB4 = 1;
    }
    else if (status == -12)
    {
        *state = 7;
        D_800CDBE8 = 1;
    }
    else
    {
        *state = 1;
    }
    if (save != NULL)
    {
        func_8009BD9C(save);
    }
    func_8009BD9C(old);
}
s16 D_800CDEB4;
u8 *D_800CDCBC;
s32 D_800CDCFC;

void func_800A0C7C(SaveHeader *h)
{
    s32 sum, i;

    sum = i = 0;
    strcpy(h->name, D_800C4BA4[D_800CDEB4]);
    h->size = D_800CDCFC + 0x24;
    for (i = 0; i < D_800CDCFC; i++)
    {
        sum += D_800CDCBC[i] + i;
    }
    h->unk1C = 0;
    h->sum = sum;
    h->magic = 0xDEADBEEF;
    h->slot = D_800CDEB4;
    h->unk20 = D_800100B0[0];
    func_8009BC28(h->data, D_800CDCBC, D_800CDCFC);
}
u8 D_800CDB8C;
u8 D_800CDD08;
u8 D_800CDD10;
s32 D_800CD924;
u8 D_800CDBB8;

s32 func_800A0D50(void)
{
    if (D_800CDB8C == 0)
    {
        if (D_800CDD08 == 0)
        {
            return 0;
        }
        if (D_800CDD10 != 0)
        {
            if (func_80061190(0, 4) != 0 || func_80061190(0, 1) != 0)
            {
                if (D_800CD924 != 0)
                {
                    func_80073464(func_8007798C(), 0, -2, -2);
                    D_800CD924 = 0;
                    D_800CDBB8 = 1;
                    return 1;
                }
            }
            else if (func_80061190(0, 8) != 0 || func_80061190(0, 2) != 0)
            {
                if (D_800CD924 != 0x10)
                {
                    func_80073464(func_8007798C(), 0, -2, -2);
                    D_800CD924 = 0x10;
                    D_800CDBB8 = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}
void func_800A0E5C(void)
{
    POLY_FT3 *t;
    POLY_G4 *g;

    func_800A5258();
    t = (POLY_FT3 *)D_800CDD98;
    setPolyFT3((POLY_FT3 *)D_800CDD98);
    D_800CDD98 += sizeof(POLY_FT3);
    SetSemiTrans(t, 1);
    setXY3(t, -10, -10, -10, -10, -10, -10);
    t->tpage = GetTPage(0, 1, 0, 0);
    addPrim((u_long *)D_800CDCC4 + 2, t);
    g = (POLY_G4 *)D_800CDD98;
    setPolyG4((POLY_G4 *)D_800CDD98);
    D_800CDD98 += sizeof(POLY_G4);
    SetSemiTrans(g, 1);
    setXY4(g, SCREEN_LEFT, 0, SCREEN_RIGHT, 0, SCREEN_LEFT, 0xF0, SCREEN_RIGHT, 0xF0);
    setRGB0(g, 0x60, 0x28, 0x28);
    setRGB1(g, 0x60, 0x28, 0x28);
    setRGB2(g, 0x60, 0x60, 0x28);
    setRGB3(g, 0x60, 0x28, 0x60);
    addPrim((u_long *)D_800CDCC4 + 2, g);
    t = (POLY_FT3 *)D_800CDD98;
    setPolyFT3((POLY_FT3 *)D_800CDD98);
    D_800CDD98 += sizeof(POLY_FT3);
    SetSemiTrans(t, 1);
    setXY3(t, -10, -10, -10, -10, -10, -10);
    t->tpage = GetTPage(0, 2, 0, 0);
    addPrim((u_long *)D_800CDCC4 + 2, t);
    func_800404DC((u_long *)(D_800D4178 + (D_800CCCC4 << 13) + 0x2000) - 1);
    ClearOTagR((u_long *)(D_800D4178 + (D_800CCCC4 << 13)), 0x800);
    D_800CDCC4 = D_800D4178 + (D_800CCCC4 << 13);
    D_800CDC18 = D_800CCCC4;
    func_800A14A0();
    D_800CDD98 = PRIM_BUFFER(D_800CCCC4);
}

void func_800A1180(s16 a0, s32 a1)
{
    if (a1 == 0)
    {
        a0 = 500;
    }
    D_800CDE0A = 0x80;
    D_800CDE09 = 0x80;
    D_800CDE08 = 0x80;
    D_800CDDE0 = a1;
    D_800CD990 = 0;
    D_800CDBC0 = 0x1000;
    D_800CD996 = 0;
    D_800CDBD4 = 0;
    D_800CDBCC = a0;
    D_800CDBD0 = 0;
    D_800CD99C = 0;
}

void func_800A11CC(FontTex *font, char *name, s32 data)
{
    char path[104];
    s32 image;
    TIM_IMAGE tim;
    TextTexImage *tex;
    u8 opened = 0;
    s32 id;

    if (data == 0)
    {
        strcpy(path, (char *)func_80052990(name, D_800CD9A0));
        image = (s32)func_80050E50(path);
        opened = 1;
    }
    else
    {
        image = data;
    }
    func_8003C574((u32 *)image);
    func_8003C580((u32 *)&tim);
    if (tim.prect->w < 128 && tim.prect->h < 128)
    {
        tex = (TextTexImage *)func_8003E538(name, (void *)image);
        font->tpage = getTPage(tim.mode & 3, 0, tex->x, tex->y);
        font->clut = getClut(((tex->clut & 0xF00) ? ((tex->clut >> 8) << 6) + 0x2C0 : 0x300), (tex->clut & 0xFF));
        font->u = (tex->x % 64) << (2 - (tim.mode & 3));
        font->v = tex->y & 0xFF;
        font->slot = -1;
        font->node = (NameNode *)tex;
    }
    else
    {
        id = func_8003DBF8();
        tim.crect->x = 0x300;
        tim.crect->y = id & 0xFF;
        font->tpage = getTPage(tim.mode & 3, 0, tim.prect->x, tim.prect->y);
        font->clut = getClut(tim.crect->x, tim.crect->y);
        font->u = (s16)(tim.prect->x % 64) << (2 - (tim.mode & 3));
        font->v = tim.prect->y & 0xFF;
        font->slot = id;
        font->node = NULL;
        LoadClut(tim.caddr, tim.crect->x, tim.crect->y);
        DrawSync(0);
        LoadImage(tim.prect, tim.paddr);
        DrawSync(0);
    }
    if (opened)
    {
        func_80050E50(NULL);
    }
}

void func_800A14A0(void)
{
    D_800CDBD0 = 0;
    D_800CD996 = 1 - D_800CD996;
}

void func_800A14BC(s32 r, s32 g, s32 b)
{
    if (r == -1 && g == -1 && b == -1)
    {
        u8 *p = D_800CD98C;

        D_800CDE08 = *(u16 *)(p + 0x1A);
        D_800CDE09 = *(u16 *)(p + 0x1C);
        D_800CDE0A = *(u16 *)(p + 0x1E);
    }
    else
    {
        D_800CDE08 = r;
        D_800CDE09 = g;
        D_800CDE0A = b;
    }
}

void func_800A1528(s16 a0, s16 a1, s32 a2, s16 a3, u16 a4, s32 a5)
{
    if (a1 != -1)
    {
        D_800CD990 = a1;
    }
    if (a2 != -1)
    {
        D_800CDBC0 = a2;
    }
    if (a0 != -1)
    {
        if (a0 < 0 || a0 > 0)
        {
            D_800CD98C = 0;
        }
        else
        {
            D_800CD98C = D_800CD988[a0];
        }
    }
    if (a3 != -1)
    {
        D_800CD992 = a3;
    }
    if ((s16)a4 != -1)
    {
        D_800CD994 = a4;
    }
    if (a5 != -1)
    {
        D_800CDBD4 = a5;
    }
    func_800A14BC(-1, -1, -1);
}

s32 func_800A15E8(s16 a0)
{
    if (a0 < 0 || a0 > 0)
    {
        return 0;
    }
    return (D_800CD988[a0]->unk10 * D_800CDBC0 * 16) >> 16;
}

s16 func_800A163C(s32 a)
{
    u8 *s;
    u8 *f;
    s32 w;
    s16 skip;
    s32 i;
    s32 cw;
    u8 c;
    s16 prop;
    s32 scale;

    s = (u8 *)a;
    w = 0;
    if (D_800CD98C == NULL)
    {
        return 0;
    }
    while ((c = *s++) != 0)
    {
        f = D_800CD98C;
        skip = 0;
        if (c == '%')
        {
            while ((u8)(*s++ - '0') < 10)
            {
            }
            s--;
            switch (*s)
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
                    s++;
                    skip = 1;
                    break;
            }
        }
        if (c == '~')
        {
            switch (*s)
            {
                case 'C':
                case 'c':
                    for (i = 0; i < 4; i++)
                    {
                        if (*s == 0)
                        {
                            break;
                        }
                        s++;
                    }
                    skip = 1;
                    break;
                case 'I':
                case 'i':
                    s++;
                    skip = 1;
                    break;
                case 'J':
                case 'j':
                    s++;
                    if (*s == '-')
                    {
                        s++;
                    }
                    for (i = 0; i < 2; i++)
                    {
                        if (*s == 0)
                        {
                            break;
                        }
                        s++;
                    }
                    skip = 1;
                    break;
            }
        }
        if (!skip)
        {
            if (D_800CD990 != 0)
            {
                if (c == ' ')
                {
                    w += (*(s16 *)(f + 0x12) * D_800CDBC0) >> 12;
                }
                else
                {
                    w += ((*(f + ((c - *(s16 *)(f + 0x16)) << 2) + 0x22) + *(s16 *)(f + 0x14)) * D_800CDBC0) >> 12;
                }
            }
            else
            {
                w += (*(s16 *)(f + 0xE) * D_800CDBC0) >> 12;
            }
        }
    }
    return w;
}

s32 func_800A180C(s32 a0, s32 a1, u8 a2)
{
    return func_800A1864(a0, a1, D_800CD9A4, a2);
}

s32 func_800A1838(void)
{
    return func_800A1864();
}

void func_800A1858(s32 arg0)
{
    D_800CD9A8 = arg0;
}

#ifdef NON_MATCHING
/* Port of the matching FRONTEND twin (func_80045F54); differs in how the variadic arguments are
 * reached (address of the fourth parameter instead of va_start) and in register allocation. */

/* A loaded font: header followed by its glyph table. */
typedef struct TxFont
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
    /* 0x020 */ struct
    {
        u8 u;
        u8 v;
        u8 w;
        u8 h;
    } glyphs[(0x1A0 - 0x20) / 4];
} TxFont; /* size 0x1A0 */

#define TFONT               ((TxFont *)D_800CD98C)
#define FONT_GLYPH(font, i) ((font)->glyphs[i])

extern POLY_FT4 *D_800CDBC8[2];
extern u8 D_800CDE0A;
extern s32 strlen(char *s);

/* Fetches the next int-sized argument after the format. */
#define text_arg(ap) (*(*(ap))++)

/* printf-style text drawing at (x, y) in the current font and colour. */
/* Old-style definition: blasto.h declares it without a prototype and
 * callers pass anywhere from zero to five arguments. */
s32 func_800A1864(x, y, fmt, a3)
s32 x;
s32 y;
char *fmt;
s32 a3;
{
    char num[100];
    char buf[100];
    POLY_FT4 tmp;
    POLY_FT4 shadow;
    s32 *ap;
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
    ap = &a3;
    if (TFONT == 0)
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
                v = text_arg(&ap);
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
                *--p = text_arg(&ap);
                i = 1;
                break;
            case 'S':
            case 's':
                p = (char *)text_arg(&ap);
                i = strlen(p);
                break;
            case 'J':
            case 'j':
                sv = text_arg(&ap);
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

    if (D_800CDDE0 != 0)
    {
        prim = D_800CDBC8[D_800CD996];
        prim += D_800CDBD0;
    }
    r = D_800CDE08;
    g = D_800CDE09;
    b = D_800CDE0A;
    grey = (r + g + b) / 3;
    u = TFONT->unkA;
    tv = TFONT->unkC;
    p = buf;
    while (*p != 0 && D_800CDBD0 < D_800CDBCC)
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
                    jy = jy * D_800CDBC0 >> 12;
                }
                break;
            case ' ':
                if (D_800CD990 != 0)
                {
                    x += TFONT->unk12 * D_800CDBC0 >> 12;
                }
                else
                {
                    x += TFONT->unkE * D_800CDBC0 >> 12;
                }
                break;
            default:
                if (ch < TFONT->unk16 || ch >= TFONT->unk16 + TFONT->unk18)
                {
                    break;
                }
                i = ch - TFONT->unk16;
                w = FONT_GLYPH(TFONT, i).w * D_800CDBC0 >> 12;
                h = FONT_GLYPH(TFONT, i).h * D_800CDBC0 >> 12;
                if (D_800CDDE0 == 0)
                {
                    prim = &tmp;
                    if (D_800CD9A8 == 0)
                    {
                        prim = (POLY_FT4 *)D_800CDD98;
                        setPolyFT4(D_800CDD98);
                        D_800CDD98 += sizeof(POLY_FT4);
                    }
                }
                setPolyFT4(prim);
                setSemiTrans(prim, D_800CD992);
                setUVWH(prim, u + FONT_GLYPH(TFONT, i).u, tv + FONT_GLYPH(TFONT, i).v, FONT_GLYPH(TFONT, i).w - 1,
                        FONT_GLYPH(TFONT, i).h - 1);
                setRGB0(prim, r, g, b);
                sx = x;
                if (D_800CD990 == 0)
                {
                    sx = x + (((TFONT->unkE * D_800CDBC0 >> 12) - (FONT_GLYPH(TFONT, i).w * D_800CDBC0 >> 12)) >> 1);
                }
                setXYWH(prim, sx, y + jy, w - 1, h - 1);
                prim->clut = TFONT->unk8;
                prim->tpage = (TFONT->unk6 & 0xFF9F) | ((D_800CD994 & 3) << 5);
                if (D_800CD9A8 == 0)
                {
                    addPrim((u32 *)D_800CDCC4 + (D_800CDBD4 & 0x7FF), prim);
                }
                if (D_800CD9A8 != 0)
                {
                    prim = &shadow;
                    func_8009BC28(prim, &tmp, sizeof(POLY_FT4));
                }
                else
                {
                    src = prim;
                    if (D_800CDDE0 == 0)
                    {
                        prim = (POLY_FT4 *)D_800CDD98;
                        setPolyFT4(D_800CDD98);
                        D_800CDD98 += sizeof(POLY_FT4);
                    }
                    else
                    {
                        prim++;
                    }
                    func_8009BC28(prim, src, sizeof(POLY_FT4));
                }
                setXYWH(prim, sx - (w + 7) / 8, y + jy + (h + 15) / 16, w - 1, h - 1);
                setRGB0(prim, grey, grey, grey);
                setSemiTrans(prim, 1);
                prim->tpage = (TFONT->unk6 & 0xFF9F) | 0x40;
                if (D_800CD9A8 != 0)
                {
                    DrawPrim(prim);
                    DrawPrim(&tmp);
                }
                else
                {
                    addPrim((u32 *)D_800CDCC4 + ((D_800CDBD4 + 1) & 0x7FF), prim);
                }
                if (D_800CD9A8 == 0)
                {
                    D_800CDBD0 += 2;
                }
                jy = -jy;
                if (D_800CDDE0 != 0)
                {
                    prim++;
                }
                if (D_800CD990 != 0)
                {
                    x += (FONT_GLYPH(TFONT, i).w + TFONT->unk14) * D_800CDBC0 >> 12;
                }
                else
                {
                    x += TFONT->unkE * D_800CDBC0 >> 12;
                }
                break;
        }
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/text", func_800A1864);
#endif

void func_800A23B0(s32 a0, s32 a1, s32 a2, s32 a3)
{
    u8 unused[8];

    func_800A1864(a0 - func_800A163C(a2) / 2, a1, D_800CD9AC, a3, a2);
}

u8 func_800A2430(u16 *src, char *dst)
{
    u8 ok = 0;
    s16 i;
    u8 c;

    for (i = 0; i < 32; i++)
    {
        c = dst[i] = func_800A250C(src[i]);
        if (c == 0)
        {
            break;
        }
        if (!ok && c != 0xFF && c != 0)
        {
            ok++;
        }
    }
    if (ok)
    {
        dst[i] = 0;
    }
    return ok;
}

u8 func_800A250C(u32 c)
{
    u8 pad[8];
    u8 result = 0xFF;
    s32 i;
    u16 s;
    u8 x;
    u32 hi;
    u32 lo;

    hi = c >> 8;
    lo = c & 0xFF;
    hi &= 0xFF;
    lo <<= 8;
    do
    {
        s = lo | hi;
        if ((s >> 8) == 0)
        {
            goto ret0;
        }
    } while (0);
    if ((u8)s == 0)
    {
ret0:
        return (c & 0xFF00) >> 16;
    }
    x = s;
    if ((u16)(s - 0x8260) < 26)
    {
        result = x - 0x1F;
    }
    else if ((u16)(s - 0x8281) < 26)
    {
        result = x - 0x20;
    }
    else
    {
        i = 0;
        if ((u16)(s - 0x824F) < 10)
        {
            result = x - 0x1F;
        }
        else
        {
            for (; i < 33; i++)
            {
                if (D_800C4E90[i] == s)
                {
                    result = D_800C4ED4[i];
                }
            }
        }
    }
    do
    {
        return result;
    } while (0);
}

void func_800A25D8(u8 *str, u8 *out)
{
    u8 *end = str + strlen((char *)str);
    u16 v;

    while (str < end)
    {
        v = func_800A2654(*str++);
        *out++ = v >> 8;
        *out++ = v;
    }
    *out++ = 0;
    *out = 0;
}

s32 func_800A2654(u8 c)
{
    s32 range = 0;
    u8 group = 0;
    s32 off;
    s32 ch;

    if ((u8)(c - 0x20) < 16)
    {
        group = 1;
    }
    else if ((u8)(c - 0x30) < 10)
    {
    }
    else if ((u8)(c - 0x3A) < 7)
    {
        group = 11;
    }
    else if ((u8)(c - 0x41) < 26)
    {
        range = 1;
    }
    else if ((u8)(c - 0x5B) < 6)
    {
        group = 37;
    }
    else if ((u8)(c - 0x61) < 26)
    {
        range = 2;
    }
    else if ((u8)(c - 0x7B) < 4)
    {
        group = 63;
    }
    else
    {
        return 0;
    }
    if (group == 0)
    {
        return D_800C4E84[range * 2] + c - D_800C4E86[range * 2];
    }
    ch = c;
    off = group + 31;
    return D_800C4E90[ch - off];
}

s32 func_800A2760(s32 key)
{
    s32 *p;
    s32 off;

    if (D_800C4EFC != 0)
    {
        p = &D_800C4EFC;
        off = 0;
        do
        {
            if (*(s32 *)((u8 *)D_800C4EF8 + off) == key)
            {
                return *p;
            }
            p += 2;
            off += 8;
        } while (*p != 0);
    }
    return 0;
}

/* Initialised data (.data) of this file. */
extern char X_800368FC[];
extern char X_80036944[];
extern char X_8003699C[];
extern char X_800369D4[];
extern char X_80036A18[];
extern char X_80036A74[];
extern char X_80036AA8[];
extern char X_80036AE4[];
extern char X_80036B10[];
extern char X_80036B48[];
extern char X_80036B74[];
extern char X_80036BA8[];
extern char X_80036BD8[];
extern char X_80036C18[];

u16 D_800C4E90[33] = {0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196,
                      0x817B, 0x8143, 0x817C, 0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148,
                      0x8197, 0x816D, 0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170, 0x8150};
u8 D_800C4ED4[33] = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x22, 0x28, 0x29, 0x2A,
                     0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
                     0x40, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x7B, 0x7C, 0x7D, 0x7E};
/* {key, name} pairs; a key of 0 ends the table. func_800A2760 stops at a name
 * of 0, which for the last pair is the word after the table: on the PS1
 * menu.c's D_800C4F6C[0] (0). On PC the table holds that word itself. */
#ifdef PLATFORM_PC
s32 D_800C4EF8[30] = {
#else
s32 D_800C4EF8[29] = {
#endif
    0,  (s32)X_80036C18, 1,  (s32)X_80036BD8, 2,  (s32)X_80036BA8, 7,  (s32)X_80036B74, 8,  (s32)X_80036B48,
    9,  (s32)X_80036B10, 12, (s32)X_80036AE4, 14, (s32)X_80036AA8, 15, (s32)X_80036A74, 17, (s32)X_80036A18,
    23, (s32)X_800369D4, 24, (s32)X_8003699C, 6,  (s32)X_80036944, 21, (s32)X_800368FC, 0,
};
