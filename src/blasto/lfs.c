/*
 * lfs.c: BLASTO.LFS directory table and lookups.
 */

#include "include_asm.h"
#include "lfs.h"

struct Named *D_800CDE2C;

s32 D_800CDCA0;

void func_800987D8(void)
{
    D_800CDE2C = (struct Named *)func_80050F08(D_80036114);
    D_800CDCA0 = func_80050BAC(D_80036120, 0, 0, 1);
}

Named *func_80098820(Named *e, char *name)
{
    while (e->unk10 != 0 || e->unk14 != 0)
    {
        if (strcmp(name, e->name) == 0)
        {
            return e;
        }
        e++;
    }
    return 0;
}

void func_8009888C(u8 *s)
{
    if (s != 0)
    {
        while (*s != 0)
        {
            *s = toupper(*s);
            s++;
        }
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/lfs", func_800988E4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/lfs", func_800989D0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/lfs", func_80098AA8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/lfs", func_80098B8C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/lfs", func_80098C70);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/lfs", func_80098CD0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/lfs", func_80098DC4);

void func_80098E3C(u8 *s)
{
    while (strncmp(s, D_800CD6D8, 3) != 0)
    {
        if (*s == 0xD || *s == 0xA)
        {
            *s = 0;
        }
        if ((u8)(*s - 'a') < 26)
        {
            *s -= 0x20;
        }
        s++;
    }
}
