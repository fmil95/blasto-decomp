/*
 * texture.c: VRAM allocation and named textures.
 */

#include "include_asm.h"
#include "texture.h"

NameNode *D_800CCC70;

u32 D_800CCC88;

Pool *D_800CDD0C;

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003D648);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003DAE0);

void func_8003DBF0(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003DBF8);

void func_8003DC64(u32 v)
{
    if (v & 0xFF00)
    {
        D_801F4088[v & 0xFF] &= ~(1 << ((s32)v >> 8));
    }
    else
    {
        D_801F4088[v] = 0;
    }
}

void func_8003DCBC(u32 v)
{
    func_8003DC64(v);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003DCDC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003DD68);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003DEC4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003DF9C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003E018);

void func_8003E09C(u8 *p)
{
    if (*(u8 **)(p + 0x28) != NULL)
    {
        func_8003E09C(*(u8 **)(p + 0x28));
    }
    if (*(u8 **)(p + 0x14) != NULL)
    {
        func_8003E09C(*(u8 **)(p + 0x14));
    }
    *(s16 *)(p + 0x470) = 1;
}

NameNode *func_8003E0F8(char *name)
{
    NameNode *n;

    for (n = D_800CCC70; n != NULL; n = n->next)
    {
        if (strncmp(n->name, name, 8) == 0)
        {
            return n;
        }
    }
    return NULL;
}

void func_8003E158(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003E160);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003E3A8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003E538);

void func_8003E638(NameNode *n)
{
    if (n == NULL)
    {
        return;
    }
    n->f18--;
    if (n->f18 > 0)
    {
        return;
    }
    n->f18 = 0;
    if (n->f28 != 0 || n->f30 != 0)
    {
        return;
    }
    if ((n->f1C & 0x3FF0000) && (n->f20 & 0x3FF))
    {
        func_8003D4CC(((u32)n->f24 >> 20) & 0xF, ((u8 *)n)[0x22], ((u8 *)n)[0x27]);
        func_8003DCBC((u32)n->f24 >> 8 & 0xFFF);
    }
    if (n->next != NULL)
    {
        n->next->prev = n->prev;
    }
    if (n->prev != NULL)
    {
        n->prev->next = n->next;
    }
    else
    {
        D_800CCC70 = n->next;
    }
    func_8003C8CC(D_800CDD0C, (PoolItem *)n);
}

NameNode *func_8003E738(char *name)
{
    char buf[0x68];
    NameNode *n = func_8003E0F8(name);

    if (n != NULL)
    {
        n->f18++;
    }
    else
    {
        strcpy(buf, func_80052990(name, D_800CCCB8));
        if (func_80052C10(buf) == 0)
        {
            return NULL;
        }
        n = func_8003E538(name, 0);
        func_80052780(buf, func_8003E808, n, 1, D_800CCCBC, 0x915, 1, 0, 0);
    }
    return n;
}

void func_8003E808(s32 a, s32 *p)
{
    s32 v;

    if (a != 0)
    {
        v = D_800CCE34[0x10];
        p[0xC] = a;
        p[0xA] = 2;
        p[0xB] = v;
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003E838);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003EB94);

u8 *func_8003ECC0(char *name)
{
    NameNode *n;

    for (n = D_800CCC70; n != NULL; n = n->next)
    {
        if (strncmp(n->name, name, 8) == 0)
        {
            if (n->f28 == 0)
            {
                return (u8 *)n + 0x1C;
            }
            return NULL;
        }
    }
    func_8009B3A0();
    return NULL;
}

s32 func_8003ED40(void)
{
    func_8009B3A0();
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/texture", func_8003ED60);

s32 *func_8003EDE4(s32 *n, s32 id)
{
    for (; n != NULL; n = (s32 *)n[0])
    {
        if (n[8] == id)
        {
            return n;
        }
    }
    return NULL;
}

void func_8003EE14(void)
{
    if (D_800CCC88)
    {
        D_800CCC88 = 0;
    }
}

void func_8003EE30(void)
{
}

void func_8003EE38(void)
{
}
