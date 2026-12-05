/*
 * render3d.c: GTE-based drawing of 3D shapes.
 */

#include "include_asm.h"
#include "render3d.h"

Pool *D_800CDC2C;

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004DAAC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004DE64);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004DF88);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004E1AC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004E24C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004E4F4);

s32 func_8004EDD0(s8 *p)
{
    return (p[0] << 4) | ((p[3] & 7) << 1);
}

s32 func_8004EDEC(s8 *p)
{
    return (p[1] << 4) | (((u8)p[3] >> 2) & 0xE);
}

s32 func_8004EE08(s8 *p)
{
    return (p[2] << 4) | (((u8)p[3] >> 6) << 2);
}

s32 func_8004EE24(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0xC);
    }
    else
    {
        r = b[4] << ((b[7] & 3) + 3);
    }
    return r;
}

s32 func_8004EE60(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0xE);
    }
    else
    {
        r = b[5] << ((((u8)b[7] >> 2) & 7) + 3);
    }
    return r;
}

s32 func_8004EEA0(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0x10);
    }
    else
    {
        r = b[6] << (((u8)b[7] >> 5) + 3);
    }
    return r;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004EEDC);

void func_8004FCDC(void)
{
}

void func_8004FCE4(void)
{
}

void func_8004FCEC(void)
{
}

void func_8004FCF4(void)
{
}

void func_8004FCFC(void)
{
}

void func_8004FD04(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004FD0C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8004FE88);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_8005045C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/render3d", func_80050AEC);

s32 func_80050B44(u8 *p)
{
    return *(s32 *)(p + 0x44);
}

s32 func_80050B50(void)
{
    s32 p = (s32)func_8003C85C(D_800CDC2C);

    func_8009BC28(p, D_800CDCA0, 0x60);
    func_8009BC28(p + 0x40, D_800CDCA0 + 0x40, 0x18);
    return p;
}
