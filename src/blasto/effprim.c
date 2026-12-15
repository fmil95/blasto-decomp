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

/* An effect object instance (pool D_800CD220), linked on D_800CD228. */
typedef struct EffObj
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct EffObj *next;
    /* 0x18 */ struct EffObj *prev;
    /* 0x1C */ struct EffObj *lnext;
    /* 0x20 */ struct EffObj *lprev;
    /* 0x24 */ u8 *actor;
    /* 0x28 */ s32 kind;
    /* 0x2C */ s32 sub;
    /* 0x30 */ s32 count;
    /* 0x34 */ u8 pad34[0x44 - 0x34];
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ VECTOR pos;
    /* 0x60 */ u8 *map;
    /* 0x64 */ u8 pad64[0x68 - 0x64];
    /* 0x68 */ u8 *parent;
    /* 0x6C */ EffNode *nodes;
    /* 0x70 */ u8 *names;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ u8 pad78[0x7C - 0x78];
    /* 0x7C */ void *game;
} EffObj;

Pool *D_800CD220;
Pool *D_800CD224;

extern void *D_800CDC9C;
extern char D_800CD22C[];
extern s32 *func_8006308C(u8 *entry, char *name);
extern void func_800878C0(s32 h);
extern void func_80063878(EffObj *e);
extern void func_8003CAF4(s32 *p);
extern void func_8003C8CC(Pool *pool, void *item);
extern void func_8003D2B8(u8 *list, void *pool);
void func_800811A8(EffObj *e);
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
extern u8 D_800D11E0[];
extern s32 func_80081BF0(EffNode *n, s32 kind, char *name, s32 a, s32 b, s32 c, s32 d);

EffObj *D_800CD228;

void func_80080D50(void)
{
}

EffObj *func_80080D58(s32 a, s32 b, u8 *actor, u8 *map)
{
    EffObj *p;

    for (p = D_800CD228; p != NULL; p = p->next)
    {
        if (p->sub == b && p->kind == a && p->actor == actor && (map == p->map || map == NULL))
        {
            return p;
        }
    }
    return NULL;
}

EffObj *func_80080DD0(s32 a, s32 b, VECTOR *v, u8 *parent, u8 *actor, u8 *map)
{
    EffObj *e;
    u8 *s;
    s32 *r;

    s = NULL;
    e = func_8003C85C(D_800CD220);
    e->game = D_800CDC9C;
    if (parent != NULL)
    {
        s = *(u8 **)(map + 0x44) + (a * 8 - 8);
    }
    if (actor != NULL)
    {
        s = *(u8 **)(*(u8 **)(actor + 0x64) + 0x5C) + (a * 8 - 8);
    }
    r = func_8006308C(s, D_800CD22C);
    if (r != NULL)
    {
        func_80062C04(e, r[0], r[1], 0, 0);
    }
    e->sub = b;
    e->kind = a;
    if (v != NULL)
    {
        e->pos = *v;
    }
    e->parent = parent;
    e->actor = actor;
    e->unk44 = 1;
    e->unk74 = 0;
    e->map = map;
    e->next = D_800CD228;
    if (D_800CD228 != NULL)
    {
        D_800CD228->prev = e;
    }
    D_800CD228 = e;
    if (parent != NULL)
    {
        e->lnext = *(EffObj **)(parent + 0x2C);
        if (e->lnext != NULL)
        {
            e->lnext->lprev = e;
        }
        *(EffObj **)(parent + 0x2C) = e;
    }
    if (actor != NULL)
    {
        e->lnext = *(EffObj **)(actor + 0x38);
        if (e->lnext != NULL)
        {
            e->lnext->lprev = e;
        }
        *(EffObj **)(actor + 0x38) = e;
    }
    return e;
}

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

void func_800811A8(EffObj *e)
{
    EffNode *n;
    EffNode *next;

    func_800878C0(e->unk48);
    func_800878C0(e->unk4C);
    func_80063878(e);
    if (e->unk74 != 0)
    {
        func_8003CAF4(&e->unk74);
    }
    for (n = e->nodes; n != NULL; n = next)
    {
        next = n->next;
        func_8003C8CC(D_800CD224, n);
    }
    if (e->parent != NULL)
    {
        if (e->lnext != NULL)
        {
            e->lnext->lprev = e->lprev;
        }
        if (e->lprev != NULL)
        {
            e->lprev->lnext = e->lnext;
        }
        else
        {
            *(EffObj **)(e->parent + 0x2C) = e->lnext;
        }
    }
    if (e->actor != NULL)
    {
        if (e->lnext != NULL)
        {
            e->lnext->lprev = e->lprev;
        }
        if (e->lprev != NULL)
        {
            e->lprev->lnext = e->lnext;
        }
        else
        {
            *(EffObj **)(e->actor + 0x38) = e->lnext;
        }
    }
    if (e->next != NULL)
    {
        e->next->prev = e->prev;
    }
    if (e->prev != NULL)
    {
        e->prev->next = e->next;
    }
    else
    {
        D_800CD228 = e->next;
    }
    if (e->names != NULL)
    {
        func_8003D2B8(e->names, D_800CCC80);
    }
    func_8003C8CC(D_800CD220, e);
}

/* Adds a prim node of the given type to an effect object, linked into the cell list. */
void func_80081358(EffObj *e, s32 kind, u8 *prim, u8 *cell)
{
    EffNode *n;
    u8 *t;
    VECTOR unused; /* allocated but never used: the original frame is 16 bytes larger */

    n = func_8003C85C(D_800CD224);
    n->kind = kind;
    n->ent = prim;
    n->hi = *(u16 *)(prim + 0x16) >> 8;
    n->owner = (u8 *)e;
    n->v[0] = ((SVECTOR *)(prim + 8))[0];
    n->v[1] = ((SVECTOR *)(prim + 8))[1];
    n->v[2] = ((SVECTOR *)(prim + 8))[2];
    if (kind == 3 && e->map != NULL)
    {
        t = D_800D11E0 + (*(s16 **)(e->map + 0x5C))[*(u16 *)(prim + 0x36)] * 0x28;
        n->d[0] = prim[0x2C] - t[0x10];
        n->d[2] = prim[0x30] - t[0x10];
        n->d[4] = prim[0x34] - t[0x10];
        n->d[1] = prim[0x2D] - t[0x11];
        n->d[3] = prim[0x31] - t[0x11];
        n->d[5] = prim[0x35] - t[0x11];
    }
    if ((n->next = e->nodes) != NULL)
    {
        n->next->prev = n;
    }
    e->nodes = n;
    e->count++;
    n->link = cell;
    if (cell != NULL)
    {
        if ((n->lnext = *(EffNode **)(cell + 0x30)) != NULL)
        {
            n->lnext->lprev = n;
        }
        *(EffNode **)(cell + 0x30) = n;
        n->x = ((*(s32 *)(*(u8 **)(e->map + 0x20) + 0xC) +
                 *(s16 *)(cell + 0x24) * *(s32 *)(*(u8 **)(e->map + 0x20) + 0x18) + 0x100000) &
                ~0x3FFF) -
               0x100000 - *(s32 *)(e->map + 0x68);
        n->y = -*(s32 *)(e->map + 0x6C);
        n->z = ((*(s32 *)(*(u8 **)(e->map + 0x20) + 0x14) +
                 *(s16 *)(cell + 0x28) * *(s32 *)(*(u8 **)(e->map + 0x20) + 0x20) + 0x100000) &
                ~0x3FFF) -
               0x100000 - *(s32 *)(e->map + 0x70);
    }
    else
    {
        n->z = 0;
        n->y = 0;
        n->x = 0;
    }
}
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

void func_800816AC(EffNode *n)
{
    ((EffObj *)n->owner)->count--;
    if (n->link != NULL)
    {
        if (n->lnext != NULL)
        {
            n->lnext->lprev = n->lprev;
        }
        if (n->lprev != NULL)
        {
            n->lprev->lnext = n->lnext;
        }
        else
        {
            *(EffNode **)(n->link + 0x30) = n->lnext;
        }
        n->link = NULL;
    }
    if (n->owner != NULL)
    {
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
            ((EffObj *)n->owner)->nodes = n->next;
        }
        if (((EffObj *)n->owner)->nodes == NULL && ((EffObj *)n->owner)->parent == NULL &&
            ((EffObj *)n->owner)->actor == NULL)
        {
            func_800811A8((EffObj *)n->owner);
        }
    }
    func_8003C8CC(D_800CD224, n);
}

/* Recomputes a type-3 node's UVs, tpage and clut from its texture entry and the scroll/scale values. */
#ifdef NON_MATCHING
/* Matches but for scheduling of the divisor loads and register allocation. */
void func_800817E8(EffNode *n, u8 *tex, s32 *s)
{
    EffObj *o;
    u8 *t;
    u8 *a;
    u8 *p;
    s32 tw;
    s32 dw, dh, u, v, w, h, c, cx, cy;

    if (tex != NULL)
    {
        return;
    }
    o = (EffObj *)n->owner;
    if (o->map != NULL)
    {
        t = D_800D11E0 + (*(s16 **)(o->map + 0x5C))[*(u16 *)(n->ent + 0x36)] * 0x28;
        if (!(t[0xF] & 1))
        {
            return;
        }
    }
    else
    {
        if (o->actor == NULL)
        {
            return;
        }
        a = *(u8 **)(o->actor + 0x64);
        if (a == NULL)
        {
            return;
        }
        t = *(u8 **)(a + 0x60);
        if (t == NULL)
        {
            return;
        }
        t += *(u16 *)(n->ent + 0x36) * 0x28;
    }
    dw = t[0x12] - 1;
    dh = t[0x13] - 1;
    tw = t[0];
    u = t[7] + s[2] * tw / 4096;
    if ((*(u32 *)(t + 4) & 0x3C00) == 0x1000)
    {
        u *= 2;
    }
    v = t[8] + s[3] * t[1] / 4096;
    w = (((*(u32 *)(t + 4) & 0x3C00) == 0x1000) ? tw * 2 - 1 : tw - 1) * s[0] / 4096;
    h = (t[1] - 1) * s[1] / 4096;
    n->ent[0x2C] = u + w * n->d[0] / dw;
    n->ent[0x2D] = v + h * n->d[1] / dh;
    n->ent[0x30] = u + w * n->d[2] / dw;
    n->ent[0x31] = v + h * n->d[3] / dh;
    n->ent[0x34] = u + w * n->d[4] / dw;
    n->ent[0x35] = v + h * n->d[5] / dh;
    *(u16 *)(n->ent + 0x32) =
        GetTPage((*(u32 *)(t + 4) & 0x3C00) != 0x1000, 1, *(u16 *)(t + 2) & 0x3C0, *(u32 *)(t + 4) & 0x300);
    p = n->ent;
    c = (*(u32 *)(t + 8) >> 8) & 0xFFF;
    if (c & 0xF00)
    {
        *(u16 *)(p + 0x2E) = GetClut(((c >> 8) << 6) + 0x2C0, c & 0xFF);
    }
    else
    {
        *(u16 *)(p + 0x2E) = GetClut(0x300, c);
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/effprim", func_800817E8);
#endif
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

void func_80081D58(EffNode *n, s32 kind, s32 r, s32 g, s32 b)
{
    for (; n != NULL; n = n->next)
    {
        if (n->hi == kind)
        {
            if (n->kind == 1)
            {
                n->ent[0x20] = r;
                n->ent[0x21] = g;
                n->ent[0x22] = b;
                n->ent[0x24] = r;
                n->ent[0x25] = g;
                n->ent[0x26] = b;
                n->ent[0x28] = r;
                n->ent[0x29] = g;
                n->ent[0x2A] = b;
            }
            if (n->kind == 3)
            {
                n->ent[0x20] = r;
                n->ent[0x21] = g;
                n->ent[0x22] = b;
                n->ent[0x24] = r;
                n->ent[0x25] = g;
                n->ent[0x26] = b;
                n->ent[0x28] = r;
                n->ent[0x29] = g;
                n->ent[0x2A] = b;
            }
        }
    }
}

/* Read-only data (.rodata) of this file: two zero vectors (effects.c resets
 * an object's position from the first). */
const VECTOR D_8003571C = {0, 0, 0, 0};
const VECTOR D_8003572C = {0, 0, 0, 0};
