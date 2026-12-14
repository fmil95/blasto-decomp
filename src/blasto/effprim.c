/*
 * effprim.c: effect primitives (functions that follow the hand-written
 * GTE routines of gtedraw.s).
 */

#include "include_asm.h"
#include "asmpath.h"
#include "scriptapi.h"

/* A textured effect attached to an object's model (pool D_800CD224). */
typedef struct EffNode
{
    /* 0x00 */ struct EffNode *next;
    /* 0x04 */ struct EffNode *prev;
    /* 0x08 */ struct EffNode *lnext;
    /* 0x0C */ struct EffNode *lprev;
    /* 0x10 */ u8 *owner;
    /* 0x14 */ u8 *link;
    /* 0x18 */ SVECTOR v[3];
    /* 0x30 */ s32 x;
    /* 0x34 */ s32 y;
    /* 0x38 */ s32 z;
    /* 0x3C */ u8 pad3C[4];
    /* 0x40 */ u8 d[6];
    /* 0x46 */ u8 hi;
    /* 0x47 */ u8 kind;
    /* 0x48 */ u8 *ent;
} EffNode;

extern u8 *D_800CDC64;
extern void *D_800CCC80;
extern char D_800CD234[];
extern u8 *func_8003CB50(u8 *list, s32 a, s32 b, s32 c);
extern u8 *func_8003EDE4(s32 a, s32 b);
extern void func_8003CA10(u8 *list, u8 *item);
extern u8 *func_8003ECC0(char *name);
extern s32 func_8003E738(char *name);
extern s32 func_8003E0F8(char *name);
extern void func_8003E638(s32 a);
extern void func_80077FF0(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_80077F74(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_80073464(s32 a, s32 b, s32 c, s32 d);
extern void func_800817E8(EffNode *n, u8 *tex, s32 *s);
extern s32 func_80081BF0(EffNode *n, s32 kind, char *name, s32 a, s32 b, s32 c, s32 d);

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

s32 func_80080FF8(void)
{
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;

    a = ARG(2);
    b = ARG(3);
    c = ARG(4);
    d = ARG(0);
    e = ARG(1);
    func_80077FF0(a, b, c, d, e);
    func_80077F74(a, b, c, d, e);
    func_80073464(d, (s16)e, -2, -2);
    return 2;
}

s32 func_800810AC(void)
{
    func_8003CA10(D_800CDC64 + 0x64, func_8003EDE4(*(s32 *)(D_800CDC64 + 0x64), ARG(0)));
    return 2;
}

s32 func_800810F4(void)
{
    u8 *p;
    s32 a;
    s32 b;
    s32 c;

    p = func_8003EDE4(*(s32 *)(D_800CDC64 + 0x64), ARG(0));
    if (p != NULL)
    {
        a = ARG(1);
        b = ARG(2);
        c = ARG(3);
        func_80077FF0(a, b, c, *(s32 *)(p + 0x18), *(s32 *)(p + 0x1C));
        func_80077F74(a, b, c, *(s32 *)(p + 0x18), *(s32 *)(p + 0x1C));
    }
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_800811A8);
INCLUDE_ASM(BLASTO_ASM "/effprim", func_80081358);
s32 func_800815DC(u8 *o, char *name)
{
    u8 *n;

    if (name == NULL)
    {
        return 0;
    }
    if (func_8003E738(name) == 0)
    {
        return 0;
    }
    n = func_8003C85C(D_800CCC80);
    if (n == NULL)
    {
        func_8003E638(func_8003E0F8(name));
        return 0;
    }
    strncpy((char *)n, name, 8);
    *(u8 **)(n + 8) = *(u8 **)(o + 0x70);
    *(u8 **)(o + 0x70) = n;
    return 1;
}

s32 func_80081678(void)
{
    script->result = func_800815DC(D_800CDC64 - 0x10, (char *)ARGS[0].unkC);
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_800816AC);
INCLUDE_ASM(BLASTO_ASM "/effprim", func_800817E8);
s32 func_80081BF0(EffNode *n, s32 kind, char *name, s32 a, s32 b, s32 c, s32 d)
{
    s32 s[4];
    s32 count;
    u8 *tex;

    count = 0;
    if (strcmp(name, D_800CD234) == 0)
    {
        tex = NULL;
    }
    else
    {
        tex = func_8003ECC0(name);
    }
    s[2] = a;
    s[3] = b;
    s[0] = c;
    s[1] = d;
    for (; n != NULL; n = n->next)
    {
        if (n->hi == kind && n->kind == 3)
        {
            func_800817E8(n, tex, s);
            count++;
        }
    }
    return count;
}

s32 func_80081CF0(void)
{
    script->result =
        func_80081BF0(*(EffNode **)(D_800CDC64 + 0x5C), ARG(0), (char *)ARGS[1].unkC, ARG(2), ARG(3), ARG(4), ARG(5));
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/effprim", func_80081D58);
