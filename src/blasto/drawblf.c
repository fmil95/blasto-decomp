/*
 * drawblf.c: BLF background drawing.
 */

#include "include_asm.h"
#include "drawblf.h"

s32 D_800CDC30;

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006776C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80067804);

s32 func_80067880(void)
{
    return 1000000;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006788C);

void func_80067F78(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_8006788C, a, (s32)b);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80067FC4);

void func_8006833C(s32 a)
{
    func_8009BC28(D_801F7300, a, 0x100);
}

s32 func_80068368(void *a)
{
    func_8003C8CC(D_800CCE08);
    if (a != 0)
    {
        func_8009BD9C(a);
    }
    return 0;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_800683B0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_800684DC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_800685F8);

void func_8006885C(s32 a, s32 b)
{
    func_800529D8(func_800685F8, a, b);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006888C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80068910);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80068AE4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80068BC4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80068C98);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80068DB8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80068E78);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80068F54);

void func_800694E0(s32 a, s32 *b)
{
    b[4] = 0;
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80068F54, a, (s32)b);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80069530);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80069804);

void func_80069954(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80069804, a, (s32)b);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_800699A0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80069AC4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80069CD8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_80069F2C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006A0E4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006A110);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006ADDC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006B390);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006B7A0);

s32 func_8006C9FC(void)
{
    func_8006F5A8(D_800CDC9C->unk234);
    return 2;
}

s32 func_8006CA28(void)
{
    D_800CDC30 = SCRIPT_ARG(0);
    D_800CDC34 = SCRIPT_ARG(1);
    return 2;
}

s32 func_8006CA4C(void)
{
    D_800CDC30 = D_800CDC34;
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006CA64);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006CB70);

void func_8006CC10(void)
{
}

void func_8006CC18(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006CC20);

void func_8006DE88(void)
{
}

void func_8006DE90(void)
{
}

void func_8006DE98(void)
{
}

void func_8006DEA0(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/drawblf", func_8006DEA8);
