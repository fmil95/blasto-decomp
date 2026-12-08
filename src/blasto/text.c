/*
 * text.c: on-screen text and fades.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "text.h"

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

INCLUDE_ASM(BLASTO_ASM "/text", func_800A07E0);
s16 D_800CDEB4;
u8 *D_800CDCBC;
s32 D_800CDCFC;

#ifdef NON_MATCHING
/* Fills in a save header for the D_800CDCFC bytes at D_800CDCBC. The loop
 * entry test and the frame size differ from the original. */
void func_800A0C7C(SaveHeader *h)
{
    s32 sum = 0;
    s32 i;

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
    h->unk20 = D_800100B0;
    func_8009BC28(h->data, D_800CDCBC, D_800CDCFC);
}
#else
INCLUDE_ASM(BLASTO_ASM "/text", func_800A0C7C);
#endif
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
    setXY4(g, 0, 0, 0x200, 0, 0, 0xF0, 0x200, 0xF0);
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
    D_800CDD98 = (u8 *)0x80010100 + (s32)D_24700 / 2 * D_800CCCC4;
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

#ifdef NON_MATCHING
void func_800A11CC(FontTex *out, char *name, u32 *data)
{
    char buf[0x68];
    TIM_IMAGE tim;
    u8 loaded;
    NameNode *n;
    s32 c;
    s32 slot;
    u32 *tex;
    s32 cx;

    loaded = 0;
    if (data == NULL)
    {
        strcpy(buf, func_80052990(name, D_800CD9A0));
        tex = func_80050E50(buf);
        loaded = 1;
    }
    else
    {
        tex = data;
    }
    func_8003C574(tex);
    func_8003C580((u32 *)&tim);
    if (tim.prect->w < 0x80 && tim.prect->h < 0x80)
    {
        n = func_8003E538(name, tex);
        out->tpage = getTPage(tim.mode & 3, 0, (s32)(n->f1C >> 16), (s32)n->f20);
        c = ((u32)n->f24 >> 8) & 0xFFF;
        out->clut = getClut(((c & 0xF00) ? ((c >> 8) << 6) + 0x2C0 : 0x300), (c & 0xFF));
        out->u = ((((s32)(n->f1C >> 16)) & 0x3FF) % 64) << (2 - (tim.mode & 3));
        out->slot = -1;
        out->node = n;
        out->v = (u8)n->f20;
    }
    else
    {
        slot = func_8003DBF8();
        tim.crect->x = 0x300;
        tim.crect->y = slot & 0xFF;
        out->tpage = getTPage(tim.mode & 3, 0, tim.prect->x, tim.prect->y);
        out->clut = getClut(tim.crect->x, tim.crect->y);
        out->u = (s16)(tim.prect->x % 64) << (2 - (tim.mode & 3));
        out->slot = slot;
        out->node = NULL;
        out->v = (u8)tim.prect->y;
        LoadClut(tim.caddr, tim.crect->x, tim.crect->y);
        DrawSync(0);
        LoadImage(tim.prect, tim.paddr);
        DrawSync(0);
    }
    if (loaded)
    {
        func_80050E50(NULL);
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/text", func_800A11CC);
#endif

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

INCLUDE_ASM(BLASTO_ASM "/text", func_800A163C);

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

INCLUDE_ASM(BLASTO_ASM "/text", func_800A1864);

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
