/*
 * music.c: music sequence control.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "music.h"

s32 D_800CD69C;
s16 D_800CD6A0;
s16 D_800CD6A2;

INCLUDE_ASM(BLASTO_ASM "/music", func_80096AE8);

void func_80097BDC(s32 idx, s16 val)
{
    if (val >= 0x80)
    {
        val = 0x7F;
    }
    if (val < 0)
    {
        val = 0;
    }
    D_800CDB10[idx] = val;
}

u8 func_80097C1C(s32 i)
{
    return D_800CDB10[i];
}

void func_80097C30(u8 a0)
{
    if (a0 >= 0x80)
    {
        a0 = 0x7F;
    }
    D_800CD69C = a0;
}

u8 func_80097C54(void)
{
    return *(u8 *)&D_800CD69C;
}

void func_80097C60(void)
{
    s32 i;
    s32 *p;
    for (i = 15, p = &D_800C4880; i >= 0; i--)
    {
        *p-- = 0;
    }
}

void func_80097C84(s16 a0, s16 a1)
{
    D_800CD6A0 = a0;
    D_800CD6A2 = a1;
}

s32 func_80097C94(void)
{
    return func_80096AE8(-1, 0, 0);
}

void func_80097CBC(s32 slot, s32 i, s32 *a, s32 *b, s32 *c)
{
    *a = D_800CE108[slot].a[i];
    *b = D_800CE108[slot].b[i];
    *c = D_800CE108[slot].c[i];
}

void func_80097D18(s32 slot, s32 i, u8 a, u8 b, s32 c)
{
    D_800CE108[slot].a[i] = a;
    D_800CE108[slot].b[i] = b;
    D_800CE108[slot].c[i] = c;
}

u8 func_80097D68(s32 i)
{
    return D_800CE108[i].unk0;
}
