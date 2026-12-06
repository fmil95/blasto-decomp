/*
 * draw.c: sprite and primitive drawing helpers.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "draw.h"

INCLUDE_ASM(BLASTO_ASM "/draw", func_8003EE40);
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003F114);
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003F728);
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003FBF8);
extern void func_80087CB0(s32 a, s32 b, s32 c, s32 d);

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
extern u8 *D_800CDC64;
extern s32 func_80040038(u8 *p);

s32 func_800400C0(void)
{
    script->result = func_80040038(D_800CDC64 - 0x10);
    return 2;
}
