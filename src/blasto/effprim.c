/*
 * effprim.c: effect primitives (functions that follow the hand-written
 * GTE routines of gtedraw.s).
 */

#include "include_asm.h"
#include "asmpath.h"
#include "scriptapi.h"

extern u8 *D_800CDC64;
extern u8 *func_8003CB50(u8 *list, s32 a, s32 b, s32 c);
extern u8 *func_8003EDE4(s32 a, s32 b);
extern void func_8003CA10(u8 *list, u8 *item);
extern s32 func_800815DC(u8 *tree, char *name);
extern s32 func_80081BF0(s32 a, s32 b, char *name, s32 c, s32 d, s32 e, s32 f);

u8 *D_800CD228;

void func_80080D50(void)
{
}

u8 *func_80080D58(s32 a, s32 b, s32 c, s32 d)
{
    u8 *p;

    for (p = D_800CD228; p != NULL; p = *(u8 **)(p + 0x14))
    {
        if (*(s32 *)(p + 0x2C) == b && *(s32 *)(p + 0x28) == a && *(s32 *)(p + 0x24) == c &&
            (d == *(s32 *)(p + 0x60) || d == 0))
        {
            return p;
        }
    }
    return NULL;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_80080DD0);
s32 func_80080F54(void)
{
    u8 *p;

    p = func_8003CB50(D_800CDC64 + 0x64, ARG(0), ARG(1), ARG(2));
    if (p != NULL)
    {
        script->result = *(s32 *)(p + 0x1C);
    }
    else
    {
        script->result = -1;
    }
    return 2;
}

s32 func_80080FB0(void)
{
    u8 *p;
    s32 v;

    p = func_8003EDE4(*(s32 *)(D_800CDC64 + 0x64), ARG(0));
    v = 0;
    if (p != NULL)
    {
        v = *(s32 *)(p + 0x1C);
    }
    script->result = v;
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_80080FF8);
s32 func_800810AC(void)
{
    func_8003CA10(D_800CDC64 + 0x64, func_8003EDE4(*(s32 *)(D_800CDC64 + 0x64), ARG(0)));
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_800810F4);
INCLUDE_ASM(BLASTO_ASM "/effprim", func_800811A8);
INCLUDE_ASM(BLASTO_ASM "/effprim", func_80081358);
INCLUDE_ASM(BLASTO_ASM "/effprim", func_800815DC);
s32 func_80081678(void)
{
    script->result = func_800815DC(D_800CDC64 - 0x10, (char *)ARGS[0].unkC);
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_800816AC);
INCLUDE_ASM(BLASTO_ASM "/effprim", func_800817E8);
INCLUDE_ASM(BLASTO_ASM "/effprim", func_80081BF0);
s32 func_80081CF0(void)
{
    script->result =
        func_80081BF0(*(s32 *)(D_800CDC64 + 0x5C), ARG(0), (char *)ARGS[1].unkC, ARG(2), ARG(3), ARG(4), ARG(5));
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_80081D58);
