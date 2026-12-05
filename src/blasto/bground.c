/*
 * bground.c: background textures.
 */

#include "include_asm.h"
#include "bground.h"

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/bground", func_800671CC);

s32 func_8006732C(void)
{
    Game6C *x = D_800CDC6C;
    s32 a = SCRIPT_ARG(0);
    Game9C *y = D_800CDC9C;

    x->unk118 = a;
    y->unk1C0 = a;
    func_800671CC(D_800BFB2C[SCRIPT_ARG(0)], SCRIPT_ARG(0));
    return 2;
}

s32 func_80067388(char *a)
{
    s32 i = 0;
    char **p;

    if (D_800BFB2C[0] != 0)
    {
        p = D_800BFB2C;
        do
        {
            if (strcmp(*p, a) == 0)
            {
                return i;
            }
            p++;
            i++;
        } while (*p != 0);
    }
    return -1;
}

s32 func_80067408(void)
{
    D_801FB411 = SCRIPT_ARG(0);
    D_801FB46D = SCRIPT_ARG(0);
    D_801FB412 = SCRIPT_ARG(1);
    D_801FB413 = SCRIPT_ARG(2);
    D_801FB46E = SCRIPT_ARG(1);
    D_801FB46F = SCRIPT_ARG(2);
    return 2;
}

s32 func_80067458(void)
{
    Game9C *g = D_800CDC9C;
    s32 a = SCRIPT_ARG(0);
    Game6C *p = D_800CDC6C;
    s32 b;
    s32 c;

    g->unk12C = a;
    g->unk2EC = (s16)a;
    b = SCRIPT_ARG(1);
    g->unk12E = b;
    g->unk2F0 = (s16)b;
    c = SCRIPT_ARG(2);
    g->unk130 = c;
    g->unk2F4 = (s16)c;
    for (; p != 0; p = p->next)
    {
        p->unk10C = SCRIPT_ARG(0);
        p->unk110 = SCRIPT_ARG(1);
        p->unk114 = SCRIPT_ARG(2);
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/bground", func_80067504);

s32 func_80067564(char *a)
{
    char *p;
    s32 i;

    for (i = 0, p = D_800D1200; i < 0xBE; i++, p += 0x28)
    {
        if (strncmp(p, a, 8) == 0)
        {
            return i;
        }
    }
    return -1;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/bground", func_800675D0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/bground", func_800676A4);
