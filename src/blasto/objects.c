/*
 * objects.c: object pools, object lists and their script commands.
 */

#include "include_asm.h"
#include "objects.h"

u32 *D_800CDA60;

Link *D_800CCC90;

Pool *D_800CCC84;

Pool *D_800CCC80;

u8 *D_800CDC64;

void func_8003B92C(void)
{
    Owner *o = D_800CDC9C;

    *(s32 *)((u8 *)o + 0x488) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x144) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x148) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x14C) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x150) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x124) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x126) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x128) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x12A) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x12C) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x12E) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x130) = 0;
    D_800CDE78 = 0x14;
    *(s16 *)((u8 *)o->unk54 + 0x132) = 0;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003B9D4);

s32 func_8003C388(void)
{
    func_8003C3A8(1);
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003C3A8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003C4EC);

s32 func_8003C574(u32 *arg)
{
    D_800CDA60 = arg;
    return 0;
}

u32 *func_8003C580(u32 *arg)
{
    s32 r = func_8003C4EC(D_800CDA60, arg);

    if (r == -1)
    {
        return NULL;
    }
    D_800CDA60 += r;
    return arg;
}

void func_8003C5DC(u8 *p, s32 a, s32 b)
{
    s32 v;

    p[3] = 2;
    if (a)
    {
        v = 0xE6000002;
    }
    else
    {
        v = 0xE6000000;
    }
    if (b)
    {
        v |= 1;
    }
    *(s32 *)(p + 4) = v;
    *(s32 *)(p + 8) = 0;
}

void func_8003C608(void)
{
    u32 *a;
    u32 *b;
    u32 *ot;
    s32 i;

    func_8003C5DC(D_800CDFB8 + D_800CDC18 * 12, 0, 1);
    func_8003C5DC(D_800CDFD0 + D_800CDC18 * 12, 0, 0);
    i = D_800CDC18;
    ot = D_800CDCC4;
    a = (u32 *)(D_800CDFB8 + i * 12);
    b = (u32 *)(D_800CDFD0 + i * 12);
    a[0] = (a[0] & 0xFF000000) | (ot[0x1FFC / 4] & 0xFFFFFF);
    ot[0x1FFC / 4] = (ot[0x1FFC / 4] & 0xFF000000) | ((u32)a & 0xFFFFFF);
    b[0] = (b[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
    ot[1] = (ot[1] & 0xFF000000) | ((u32)b & 0xFFFFFF);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003C710);

Pool *func_8003C79C(s32 size, s32 count)
{
    Pool *pool;
    s32 i;
    s32 off;
    u8 buf[4];

    if (size & 3)
    {
        func_8009B3A0();
    }
    pool = func_8009BD2C(0x10, 0, 1);
    pool->count = count;
    pool->size = size;
    pool->free = NULL;
    pool->mem = func_8009BD2C(count * size, 0, 1);
    i = 0;
    if (count > 0)
    {
        off = 0;
        do
        {
            func_8003C8CC(pool, (PoolItem *)(pool->mem + off));
            i++;
            off += size;
        } while (i < count);
    }
    return pool;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003C85C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003C8CC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003C968);

void func_8003CA10(void *hp, void *np)
{
    Link **h = hp;
    Link *n = np;

    if (h != NULL && *h != NULL && n != NULL)
    {
        if (n->aNext != NULL)
        {
            n->aNext->aPrev = n->aPrev;
        }
        if (n->aPrev != NULL)
        {
            n->aPrev->aNext = n->aNext;
        }
        else
        {
            *h = n->aNext;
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
            D_800CCC90 = n->next;
        }
        func_80075468(n->f18, n->f1C);
        func_8003C8CC(D_800CCC84, (PoolItem *)n);
    }
}

void func_8003CAF4(s32 **a)
{
    s32 *n;
    s32 *next;

    if (a != NULL && (n = *a) != NULL)
    {
        do
        {
            next = (s32 *)*n;
            func_8003CA10(a, n);
            n = next;
        } while (n != NULL);
        *a = NULL;
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003CB50);

void func_8003CC3C(void)
{
    Link *l;

    for (l = D_800CCC90; l != NULL; l = l->next)
    {
        l->flags |= 1;
        func_800744B0(l->f18, l->f1C, 0, 0, 2);
    }
}

s32 func_8003CCA4(void)
{
    func_8003CC3C();
    return 2;
}

void func_8003CCC4(void)
{
    Link *l;

    for (l = D_800CCC90; l != NULL; l = l->next)
    {
        l->flags &= ~1;
    }
}

s32 func_8003CD00(void)
{
    func_8003CCC4();
    return 2;
}

s32 func_8003CD20(void)
{
    s32 *n =
        (s32 *)func_8003CB50((Link **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008, *(s32 *)0x1F800024, *(s32 *)0x1F800040);

    if (n != NULL)
    {
        script->result = n[7];
    }
    else
    {
        script->result = -1;
    }
    return 2;
}

s32 func_8003CD78(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008);

    if (n != NULL)
    {
        n[8] = *(s32 *)0x1F800024;
    }
    return 2;
}

s32 func_8003CDC4(void)
{
    func_8003CAF4((s32 **)(D_800CDC64 + 0x450));
    return 2;
}

s32 func_8003CDE8(void)
{
    func_8003CA10(D_800CDC64 + 0x450, func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008));
    return 2;
}

s32 func_8003CE28(void)
{
    s32 *n =
        (s32 *)func_8003CB50((Link **)(D_800CDC64 + 0x48), *(s32 *)0x1F800008, *(s32 *)0x1F800024, *(s32 *)0x1F800040);

    if (n != NULL)
    {
        script->result = n[7];
    }
    else
    {
        script->result = -1;
    }
    return 2;
}

s32 func_8003CE80(void)
{
    func_8003CA10(D_800CDC64 + 0x450, func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)0x1F800008));
    return 2;
}

s32 func_8003CEC0(void)
{
    u8 *a = D_800CDC64 - 0x10;

    if (a != (u8 *)D_800CDC9C->unk54)
    {
        func_80078204(a, *(s32 *)0x1F800008, *(s32 *)0x1F800024);
    }
    else
    {
        func_80073464(*(s32 *)0x1F800008, *(s16 *)0x1F800024, -1, -2);
    }
    return 2;
}

s32 func_8003CF2C(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008);
    s32 r = 0;

    if (n != NULL)
    {
        r = n[7];
    }
    script->result = r;
    return 2;
}

s32 func_8003CF70(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)0x1F800008);
    s32 r = 0;

    if (n != NULL)
    {
        r = n[7];
    }
    script->result = r;
    return 2;
}

s32 func_8003CFB4(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008);

    if (n != NULL)
    {
        script->result = n[11];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

s32 func_8003CFFC(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008);

    if (n != NULL)
    {
        script->result = n[10];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

s32 func_8003D044(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008);

    if (n != NULL)
    {
        n[11] = *(s32 *)0x1F800024;
    }
    return 2;
}

s32 func_8003D090(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)0x1F800008);

    if (n != NULL)
    {
        n[10] = *(s32 *)0x1F800024;
    }
    return 2;
}

s32 func_8003D0DC(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)0x1F800008);

    if (n != NULL)
    {
        script->result = n[11];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

s32 func_8003D124(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)0x1F800008);

    if (n != NULL)
    {
        script->result = n[10];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003D16C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003D1FC);

void func_8003D2B8(PoolItem *n, Pool *pool)
{
    PoolItem *next;

    if (n != NULL)
    {
        do
        {
            next = *(PoolItem **)((u8 *)n + 8);
            if (n != NULL)
            {
                func_8003E638(func_8003E0F8((char *)n));
            }
            func_8003C8CC(pool, n);
            n = next;
        } while (n != NULL);
    }
}

s32 func_8003D328(u8 *a, char *name)
{
    s32 *item;

    if (name != NULL)
    {
        if (func_8003E738(name) == NULL)
        {
            return 0;
        }
        item = func_8003C85C(D_800CCC80);
        if (item != NULL)
        {
            strncpy((char *)item, name, 8);
            item[2] = *(s32 *)(a + 0x45C);
            *(s32 **)(a + 0x45C) = item;
            return 1;
        }
        func_8003E638(func_8003E0F8(name));
    }
    return 0;
}

s32 func_8003D3C0(void)
{
    script->result = func_8003D328(D_800CDC64 - 0x10, (char *)0x1F80000C);
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003D3F0);

void func_8003D4BC(void)
{
}

void func_8003D4C4(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/objects", func_8003D4CC);
