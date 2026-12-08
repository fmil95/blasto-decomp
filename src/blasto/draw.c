/*
 * draw.c: sprite and primitive drawing helpers.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "draw.h"

s32 D_800CDD20;
s32 D_800CDED0;
s32 D_800CDCC8;
s32 D_800CDE28;
s32 D_800CCC94;
s32 D_800CCC98;
s32 D_800CCC9C;

void func_8003EE40(void)
{
    POLY_FT4 p;

    func_8007CC08();
    D_800CDD20++;
    func_80061268();
    if (++D_800CDED0 == 6)
    {
        D_800CDED0 = 0;
        ResetRCnt(RCntCNT1);
    }
    if (D_800CCC94 != 0 && D_800CCC98 != 0)
    {
        if ((D_800CDCC8 | D_800CDE28) == 0)
        {
            D_800CDCC8 = -0x2DA;
            D_800CDE28 = -0x50;
        }
        if (D_800CDCC8 > 0x200)
        {
            D_800CDCC8 = 0x200;
        }
        if (D_800CDE28 > 0x200)
        {
            D_800CDE28 = 0x200;
        }
        if (D_800CCC9C < 0x100)
        {
            D_800CCC9C = (D_800CCC9C + 1) & 0x3F;
        }
        SetPolyFT4(&p);
        setRGB0(&p, 0x64, 0x64, 0x64);
        p.tpage = GetTPage(1, 0, 0, 0x100);
        p.clut = GetClut(0, 0x1FF);
        setUVWH(&p, (D_800CCC9C & 0xC) << 4, ((D_800CCC9C & 0x10) << 2) + 0x80, 0x3F, 0x3F);
        setXYWH(&p, D_800CDE28, 0x32, 0x5C, 0x40);
        DrawPrim(&p);
        setXYWH(&p, D_800CDCC8, 0x32, 0x5C, 0x40);
        setUVWH(&p, (D_800CCC9C & 0xC) << 4, (D_800CCC9C & 0x10) << 2, 0x3F, 0x3F);
        DrawPrim(&p);
        p.tpage = GetTPage(1, 0, 0x80, 0x100);
        setXYWH(&p, 0x180, 0xC0, 0x5C, 0x20);
        setUVWH(&p, (D_800CCC9C >> 4) << 6, (D_800CCC9C & 0xE) << 4, 0x3F, 0x1F);
        DrawPrim(&p);
        D_800CDE28++;
        D_800CDCC8 += 2;
    }
    else
    {
        D_800CDE28 = 0;
        D_800CDCC8 = 0;
    }
}
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003F114);
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003F728);
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003FBF8);

s32 func_80040038(u8 *o)
{
    s32 v = *(s32 *)(o + 0xCC);
    s32 h;

    if (v == 0 || v == 0x29A)
    {
        h = func_8008810C(0x27, (s32 *)(o + 0x1F4), 0);
        *(s32 *)(o + 0xCC) = h;
        if (h == 0)
        {
            *(s32 *)(o + 0xCC) = 0x29A;
        }
        else
        {
            func_80087CB0(h, 0x3C, 0x3C, 0x3C);
        }
        *(s32 *)(o + 0xDC) = 1;
        *(s32 *)(o + 0xD0) = *(s32 *)(o + 0x1F8);
        return *(s32 *)(o + 0xCC);
    }
    return 0;
}

s32 func_800400C0(void)
{
    script->result = func_80040038(D_800CDC64 - 0x10);
    return 2;
}
