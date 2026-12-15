/*
 * pathkern.c: loader for the MODULES\*.gp script modules.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "pathkern.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

s32 D_800CCFD8;

s32 D_800CCFDC;

u8 *D_800CCFF4;

u8 *D_800CCFF0;

s32 D_800CCFD4;

u8 *D_800CDDB0;

s32 D_800CCFE0;

u8 *D_800CCFE4;

s32 *D_800CCFE8;

s32 D_800CD030;

s32 D_800CD02C;

s32 D_800CCFEC;

s32 D_800CDD94;
s32 D_800CDEEC;

s32 D_800CD00C;

s32 D_800CDCDC;

s32 D_800CDC48;

u8 *func_80062114(char *a0, char *a1)
{
    char buf[256];
    u8 *o = func_80061FF8(a0, a1);

    if (o == NULL)
    {
        return NULL;
    }
    if (!(*(s32 *)(o + 0x44) & 3))
    {
        sprintf(buf, D_800350B8, *(u8 **)(o + 8) + 0x14);
        if (*(s32 *)(*(u8 **)(o + 8) + 0x24) == 0)
        {
            *(s32 *)(*(u8 **)(o + 8) + 0x24) = func_80050BAC(buf, 0, 0, 1);
        }
        *(s32 *)(o + 0x44) |= 2;
        func_80051B88(*(s32 *)(*(u8 **)(o + 8) + 0x24), *(s32 *)(o + 0x24), *(s32 *)(o + 0x28), func_800620D4, 0, o, 0,
                      0, func_80067880, D_800350C8, 0x137, 0, 1);
    }
    return o;
}

void func_80062210(u8 *a0, ListNode *a1)
{
    ListNode *n;
    ListNode *p;

    func_80061F18((u8 *)a1);
    n = a1->next;
    if (n != NULL)
    {
        n->prev = a1->prev;
    }
    p = a1->prev;
    if (p != NULL)
    {
        p->next = a1->next;
    }
    else
    {
        *(ListNode **)(a0 + 8) = a1->next;
    }
    func_8009BD9C((s32)a1);
}

u8 *func_80062294(char *a0)
{
    u8 *p = D_800CCFE4;

    if (p != NULL)
    {
        do
        {
            if (strcmp(p + 0x14, a0) == 0)
            {
                return p;
            }
            p = *(u8 **)p;
        } while (p != NULL);
    }
    return NULL;
}

#ifdef NON_MATCHING
u8 *func_800622F0(u8 *data, char *name)
{
    char buf[0x58];
    u8 *g;
    u8 *it;
    u8 *n;
    PathEntry *e;
    u8 *m;
    s32 i;

    g = (u8 *)func_8009BDC0(0x28, 1);
    e = (PathEntry *)(data + 0x20);
    for (i = 0; i < *(s32 *)(data + 0xC); i++)
    {
        it = (u8 *)func_8009BDC0(0x48, 1);
        do
        {
            n = *(u8 **)(g + 8);
            *(u8 **)it = n;
            if (n != NULL)
            {
                *(u8 **)(n + 4) = it;
            }
            *(u8 **)(g + 8) = it;
            *(u8 **)(it + 8) = g;
            *(s32 *)(it + 0x24) = e[i].offset;
            *(s32 *)(it + 0x28) = e[i].size;
        } while (0);
        *(s32 *)(it + 0x2C) = e[i].unk10;
        *(s32 *)(it + 0x30) = e[i].unk14;
        *(s32 *)(it + 0x18) = e[i].unk18;
        strncpy((char *)it + 0x10, e[i].name, 8);
        if (strcmp((char *)it + 0x10, D_800CCFF8) == 0)
        {
            *(u8 **)(g + 0xC) = it;
        }
    }
    if (*(u8 **)(g + 0xC) == NULL)
    {
        func_8009BEA4(D_800350D4);
    }
    strcpy((char *)g + 0x14, name);
    n = D_800CCFE4;
    *(u8 **)g = n;
    if (n != NULL)
    {
        *(u8 **)(n + 4) = g;
    }
    D_800CCFE4 = g;
    m = *(u8 **)(g + 0xC);
    func_80061E6C(m, data + *(s32 *)(m + 0x24), data + *(s32 *)(m + 0x24) + *(s32 *)(m + 0x2C));
    return g;
}
#else
INCLUDE_ASM(BLASTO_ASM "/pathkern", func_800622F0);
#endif

void func_80062474(u8 *a0)
{
    if (*(s32 *)(a0 + 0x10) == 0)
    {
        while (*(s32 *)(a0 + 8) != 0)
        {
            func_80062210(a0, *(ListNode **)(a0 + 8));
        }
        if (*(u8 **)a0 != NULL)
        {
            *(u8 **)(*(u8 **)a0 + 4) = *(u8 **)(a0 + 4);
        }
        if (*(u8 **)(a0 + 4) != NULL)
        {
            **(u8 ***)(a0 + 4) = *(u8 **)a0;
        }
        else
        {
            D_800CCFE4 = *(u8 **)a0;
        }
        func_8009BD9C((s32)a0);
    }
}

void func_80062520(u8 *a0, char *a1)
{
    func_800622F0(a0, a1);
}

s32 *func_80062540(a, b, c, d, e)
s32 *a;
s32 b;
s32 c;
s32 *d;
s32 e;
{
    s32 *n;
    s32 i;

    n = func_8003C85C(D_800CCFDC);
    if (a[3] != 0)
    {
        ((s32 *)a[3])[1] = (s32)n;
    }
    n[0] = a[3];
    n[1] = 0;
    n[2] = b;
    a[3] = (s32)n;
    n[3] = c;
    for (i = 0; i < e; i++)
    {
        n[4 + i] = d[i];
    }
    func_8006371C(a, 0, 0);
    return n;
}

void *func_80062610(ScriptNode *a0)
{
    void **p = (void **)a0->unkC;

    if (p == NULL)
    {
        return NULL;
    }
    while (*p != NULL)
    {
        p = (void **)*p;
    }
    return p;
}

void func_80062648(u8 *a0, ListNode *a1)
{
    ListNode *n = a1->next;
    ListNode *p;

    if (n != NULL)
    {
        n->prev = a1->prev;
    }
    p = a1->prev;
    if (p != NULL)
    {
        p->next = a1->next;
    }
    else
    {
        *(ListNode **)(a0 + 0xC) = a1->next;
    }
    func_8003C8CC(D_800CCFDC);
}

void func_800626B0(p, type, c, d) s32 *p;
s32 type;
s16 c;
s32 d;
{
    s32 i;
    Slot *s;

    if (type == 8 || type == 9)
    {
        type = 7;
    }
    if (type == 0x17 || type == 0x18 || type == 0x15 || type == 0xE)
    {
        type = 0x11;
    }
    for (i = 0; i < 0xDC; i++)
    {
        if (D_801F6148[i].w0 == 0)
        {
            break;
        }
    }
    s = &D_801F6148[i];
    *(Pair *)s = *(Pair *)p;
    s->h8 = c;
    s->wC = d;
    s->type = type;
}

void func_80062750(void)
{
}

void func_80062758(s32 *a0)
{
    if (a0 != NULL)
    {
        *a0 = 0;
    }
}

u8 *func_8006276C(void *a, s32 type, s32 c)
{
    s32 *p = a;
    s32 k;
    Slot *s;
    s32 i;

    if (type == 8 || type == 9)
    {
        type = 7;
    }
    if (type == 0x17 || type == 0x18 || type == 0x15 || type == 0xE)
    {
        type = 0x11;
    }
    k = p[0];
    s = D_801F6148;
    for (i = 0; i < 0xDC; i++, s++)
    {
        if (D_801F6148[i].w0 == k && D_801F6148[i].w4 == p[1] && D_801F6148[i].h8 == c && D_801F6148[i].type == type)
        {
            return (u8 *)s;
        }
    }
    return NULL;
}

void func_80062834(head, key, val) ListBlock **head;
s32 key;
s32 val;
{
    ListBlock *b;

    b = *head;
    if (b != NULL && b->count != 8)
    {
        b->vals[b->count] = val;
        (*head)->keys[(*head)->count++] = key;
    }
    else
    {
        b = func_8003C85C(D_800CCFE0);
        b->keys[0] = key;
        b->vals[0] = val;
        b->count = 1;
        if (*head != NULL)
        {
            (*head)->prev = b;
        }
        b->prev = NULL;
        b->next = *head;
        *head = b;
    }
}

s32 func_80062904(u8 **a0)
{
    u8 *b = *a0;
    s32 r;
    s32 n;
    u8 *next;

    if (b == NULL)
    {
        return 0;
    }
    n = *(s32 *)(b + 8) - 1;
    *(s32 *)(b + 8) = n;
    r = *(s32 *)(b + n * 4 + 0xC);
    if (n == 0)
    {
        next = *(u8 **)b;
        if (next != NULL)
        {
            *(s32 *)(next + 4) = 0;
        }
        *a0 = *(u8 **)b;
        func_8003C8CC(D_800CCFE0, b);
    }
    return r;
}

s32 func_80062988(Block **a0, s32 a1)
{
    Block *b = *a0;
    s32 i = ~a1;
    s32 c;
    s32 *q;

    if (b == NULL)
    {
        return 0;
    }
    while (b != NULL)
    {
        c = b->items[0];
        if (i < c)
        {
            break;
        }
        b = b->next;
        i -= c;
    }
    q = b->items;
    return q[q[0] - i];
}

u8 *func_800629E4(Block **a0, s32 a1)
{
    Block *b = *a0;
    s32 i = ~a1;
    s32 off;
    u8 *r;

    if (b == NULL)
    {
        return NULL;
    }
    while (b != NULL)
    {
        s32 c = b->items[0];

        if (i < c)
        {
            break;
        }
        b = b->next;
        i -= c;
    }
    off = (b->items[0] - i) * 4;
    r = *(u8 **)((u8 *)b + off + 0x28);
    if (r == NULL)
    {
        r = (u8 *)b + (off + 8);
    }
    return r;
}

void func_80062A54(u8 *a0)
{
    u8 *p;
    u8 *c;
    u8 *n;

    if (a0 == (u8 *)script)
    {
        script = *(Script **)script;
    }
    p = *(u8 **)a0;
    if (p != NULL)
    {
        *(u8 **)(p + 4) = *(u8 **)(a0 + 4);
    }
    p = *(u8 **)(a0 + 4);
    if (p != NULL)
    {
        *(u8 **)p = *(u8 **)a0;
    }
    else
    {
        D_800CCFF0 = *(u8 **)a0;
    }
    if (*(s32 *)(a0 + 0x10) == 0)
    {
        p = *(u8 **)(a0 + 8);
        if (p != NULL)
        {
            *(u8 **)(p + 0xC) = *(u8 **)(a0 + 0xC);
        }
        p = *(u8 **)(a0 + 0xC);
        if (p != NULL)
        {
            *(u8 **)(p + 8) = *(u8 **)(a0 + 8);
        }
        else
        {
            p = *(u8 **)(a0 + 0x34);
            *(u8 **)p = *(u8 **)(a0 + 8);
        }
    }
    else
    {
        p = *(u8 **)(a0 + 8);
        if (p != NULL)
        {
            *(u8 **)(p + 0xC) = *(u8 **)(a0 + 0xC);
        }
        p = *(u8 **)(a0 + 0xC);
        if (p != NULL)
        {
            *(u8 **)(p + 8) = *(u8 **)(a0 + 8);
        }
        else
        {
            p = *(u8 **)(a0 + 0x10);
            *(u8 **)(p + 0x14) = *(u8 **)(a0 + 8);
        }
    }
    while (*(u8 **)(a0 + 0x14) != NULL)
    {
        func_80062A54(*(u8 **)(a0 + 0x14));
    }
    c = *(u8 **)(a0 + 0x18);
    while (c != NULL)
    {
        n = *(u8 **)(c + 0x10);
        func_800632C4(c);
        c = n;
    }
    while (*(s32 *)(a0 + 0x1C) != 0)
    {
        func_80062904((u8 **)(a0 + 0x1C));
    }
    while (*(s32 *)(a0 + 0x20) != 0)
    {
        func_80062904((u8 **)(a0 + 0x20));
    }
    func_80061F94(*(ScriptNode **)(a0 + 0x24));
    func_8003C8CC(D_800CCFD4, a0);
}

s32 func_80062C04(list, a, idx, val, owner)
s32 *list;
s32 *a;
s32 idx;
s32 val;
s32 *owner;
{
    s32 *n;
    s32 *p;
    s32 *q;

    n = func_8003C85C(D_800CCFD4);
    if (D_800CCFF0 == NULL)
    {
        n[0] = 0;
        D_800CCFF0 = (u8 *)n;
    }
    else
    {
        p = (s32 *)D_800CCFF0;
        while (p[0] != 0)
        {
            p = (s32 *)p[0];
        }
        q = (s32 *)p[0];
        n[0] = (s32)q;
        if (q != NULL)
        {
            q[1] = (s32)n;
        }
        p[0] = (s32)n;
        n[1] = (s32)p;
    }
    if (owner == NULL)
    {
        q = (s32 *)list[0];
        if (q != NULL)
        {
            q[3] = (s32)n;
            q = (s32 *)list[0];
        }
        n[2] = (s32)q;
        list[0] = (s32)n;
    }
    else
    {
        q = (s32 *)owner[5];
        if (q != NULL)
        {
            q[3] = (s32)n;
            q = (s32 *)owner[5];
        }
        n[2] = (s32)q;
        owner[5] = (s32)n;
    }
    n[4] = (s32)owner;
    n[9] = (s32)a;
    n[10] = idx;
    if (val <= 0xFFFFF)
    {
        n[11] = *(u16 *)(a[7] + idx * 20 + 0x10) + val;
    }
    else
    {
        n[11] = val;
    }
    n[13] = (s32)list;
    func_80061F70(n[9]);
    return (s32)n;
}

s32 func_80062D60(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 *p;

    if (a2 != 0)
    {
        p = func_8006308C(a1, a2);
    }
    else
    {
        p = func_80062F9C(a1);
    }
    if (p == NULL)
    {
        return 0;
    }
    return func_80062C04(a0, p[0], p[1], 0, a3);
}

void func_80062DDC(u8 *a0, s32 n, s32 *args)
{
    s32 i;

    if (a0 != NULL)
    {
        for (i = 0; i < n; i++)
        {
            args++;
            func_80062834(a0 + 0x20, args[-1], 0);
        }
    }
}

void func_80062E50(u8 *a0, s32 a1, ...)
{
    func_80062DDC(a0, a1, &a1 + 1);
}

void func_80062E80(void)
{
    s32 t;
    Script *cur;

    t = func_8004D5C0(0xFF, 0xFF, 0xFF);
    for (script = (Script *)D_800CCFF0; script != NULL;)
    {
        if (!(script->flags & 1))
        {
            func_800639D8((u8 *)script);
        }
        cur = script;
        script = *(Script **)script;
        if (cur->flags & 1)
        {
            func_80062A54((u8 *)cur);
        }
    }
    func_8004D5C8(t);
}

Obj *func_80062F0C(s32 a, void *k)
{
    SearchNode *n = (SearchNode *)a;
    s32 *key = k;
    SearchNode *r;

    for (; n != NULL; n = n->next)
    {
        if (key[0] == n->key0 && key[1] == n->key1)
        {
            return (Obj *)n;
        }
        if (n->child != NULL)
        {
            r = (SearchNode *)func_80062F0C((s32)n->child, key);
            if (r != NULL)
            {
                return (Obj *)r;
            }
        }
    }
    return NULL;
}
u8 *D_800CDD18;

s32 *func_80062F9C(char *name)
{
    u8 *n;
    u8 *c;
    s32 i;

    for (n = D_800CCFE4; n != NULL; n = *(u8 **)n)
    {
        for (c = *(u8 **)(n + 8); c != NULL; c = *(u8 **)c)
        {
            if (*(u8 **)(c + 0x1C) != NULL)
            {
                for (i = 0; *(s32 *)(*(u8 **)(c + 0x1C) + i * 0x14) != 0; i++)
                {
                    if (strcmp(*(u8 **)(c + 0x1C) + i * 0x14, name) == 0)
                    {
                        D_800CDD18 = c;
                        D_800CDD1C = i;
                        return (s32 *)&D_800CDD18;
                    }
                }
            }
        }
    }
    return 0;
}
s32 *func_8006308C(char *name, char *sub)
{
    u8 *n;
    u8 *c;
    s32 i;

    for (n = D_800CCFE4; n != NULL; n = *(u8 **)n)
    {
        for (c = *(u8 **)(n + 8); c != NULL; c = *(u8 **)c)
        {
            if (*(u8 **)(c + 0x1C) != NULL)
            {
                for (i = 0; *(s32 *)(*(u8 **)(c + 0x1C) + i * 0x14) != 0; i++)
                {
                    if (strcmp(*(u8 **)(c + 0x1C) + i * 0x14, name) == 0 &&
                        (sub == NULL || strcmp(sub, *(u8 **)(c + 0x1C) + i * 0x14 + 8) == 0))
                    {
                        D_800CDD18 = c;
                        D_800CDD1C = i;
                        return (s32 *)&D_800CDD18;
                    }
                }
            }
        }
    }
    return 0;
}
s32 *func_800631AC(s32 *key, char *sub)
{
    u8 *n;
    u8 *c;
    s32 i;

    for (n = D_800CCFE4; n != NULL; n = *(u8 **)n)
    {
        for (c = *(u8 **)(n + 8); c != NULL; c = *(u8 **)c)
        {
            if (*(u8 **)(c + 0x1C) != NULL)
            {
                for (i = 0; *(s32 *)(*(u8 **)(c + 0x1C) + i * 0x14) != 0; i++)
                {
                    if (*(s32 *)(*(u8 **)(c + 0x1C) + i * 0x14) == *key &&
                        (sub == NULL || strcmp(sub, *(u8 **)(c + 0x1C) + i * 0x14 + 8) == 0))
                    {
                        D_800CDD18 = c;
                        D_800CDD1C = i;
                        return (s32 *)&D_800CDD18;
                    }
                }
            }
        }
    }
    return 0;
}

void func_800632C4(u8 *a0)
{
    u8 *t;
    u8 *u;

    if (a0 == NULL)
    {
        return;
    }
    if (*(s32 *)(a0 + 0x64) > 0xFFFF)
    {
        t = *(u8 **)(a0 + 8);
        if (t != NULL)
        {
            *(u8 **)(t + 0xC) = *(u8 **)(a0 + 0xC);
        }
        t = *(u8 **)(a0 + 0xC);
        if (t != NULL)
        {
            *(u8 **)(t + 8) = *(u8 **)(a0 + 8);
        }
        else
        {
            D_800CCFF4 = *(u8 **)(a0 + 8);
        }
    }
    t = *(u8 **)a0;
    if (t != NULL)
    {
        *(u8 **)(t + 4) = *(u8 **)(a0 + 4);
    }
    t = *(u8 **)(a0 + 4);
    if (t != NULL)
    {
        *(u8 **)t = *(u8 **)a0;
    }
    else
    {
        *(u8 **)(*(u8 **)(a0 + 0x4C) + 4) = *(u8 **)a0;
    }
    if (*(s32 *)(a0 + 0x28) != 0)
    {
        t = *(u8 **)(a0 + 0x10);
        if (t != NULL)
        {
            *(u8 **)(t + 0x14) = *(u8 **)(a0 + 0x14);
        }
        t = *(u8 **)(a0 + 0x14);
        if (t != NULL)
        {
            *(u8 **)(t + 0x10) = *(u8 **)(a0 + 0x10);
        }
        else
        {
            *(u8 **)(*(u8 **)(a0 + 0x28) + 0x18) = *(u8 **)(a0 + 0x10);
        }
    }
    func_80061F94(*(ScriptNode **)(a0 + 0x3C));
    u = *(u8 **)(a0 + 0x18);
    if (u != NULL)
    {
        *(u8 **)(u + 4) = *(u8 **)(a0 + 0x1C);
    }
    t = *(u8 **)(a0 + 0x1C);
    if (t != NULL)
    {
        *(u8 **)t = *(u8 **)(a0 + 0x18);
    }
    else
    {
        D_800CDDB0 = *(u8 **)(a0 + 0x18);
    }
    func_8003C8CC(D_800CCFD8, a0);
}

u8 *func_80063440(u8 *a0, ScriptInst *n, s32 a2, s32 *va)
{
    ScriptInst *r;
    u16 cnt;

    if (n != NULL)
    {
        if (!(n->unk68 & 2) || *(s16 *)&n->unk4A == 0)
        {
            r = (ScriptInst *)func_80062C04(n->unk4C, n->unk3C, n->unk40, n->unk44, 0);
            if (a2 != 0)
            {
                func_80062DDC((u8 *)r, a2, va);
            }
            cnt = n->unk4A;
            r->unk32 = cnt;
            if (cnt != 0)
            {
                n->unk68 |= 2;
            }
            if (!(n->unk68 & 1))
            {
                func_800632C4((u8 *)n);
            }
            return (u8 *)r;
        }
        return NULL;
    }
    return NULL;
}

void func_80063528(u8 *a0, s32 id, s32 a2, ...)
{
    ScriptInst *n;
    ScriptInst *next;
    s32 *ap = &a2 + 1;

    if (id > 0xFFFF)
    {
        n = (ScriptInst *)D_800CCFF4;
    }
    else
    {
        n = ((ScriptInst *)a0)->prev;
    }
    for (; n != NULL; n = next)
    {
        if (id > 0xFFFF)
        {
            next = n->unk8;
        }
        else
        {
            next = n->next;
        }
        if (n->unk64 == id && *(s16 *)((u8 *)n + 0x4A) == 0)
        {
            func_80063440(a0, n, a2, ap);
        }
    }
}

void func_800635FC(u8 *a0, s32 id, s32 n, s32 *args)
{
    u8 *cur;
    u8 *next;
    u8 *obj;
    s32 i;

    if (id > 0xFFFF)
    {
        cur = D_800CCFF4;
    }
    else
    {
        cur = *(u8 **)(a0 + 4);
    }
    while (cur != 0)
    {
        if (id > 0xFFFF)
        {
            next = *(u8 **)(cur + 8);
        }
        else
        {
            next = *(u8 **)cur;
        }
        if (*(s32 *)(cur + 0x64) == id && *(s16 *)(cur + 0x4A) == 0)
        {
            obj = func_80063440(a0, (ScriptInst *)cur, 0, 0);
            if (obj != 0)
            {
                for (i = 0; i < n; i++)
                {
                    func_80062834((u8 **)(obj + 0x20), args[i], 0);
                }
            }
        }
        cur = next;
    }
}

/* Runs script `id` on a with no argument, or with the one argument c. */
void func_8006371C(u8 *a, s32 id, s32 c)
{
    if (c != 0)
    {
        func_80063528(a, id, 1, c);
    }
    else
    {
        func_80063528(a, id, 0);
    }
}

void *func_80063754(u8 *a, void *b, s32 c, s32 d, void *e, s32 f)
{
    ScriptInst *n;
    ScriptInst *o;

    n = func_8003C85C(D_800CCFD8);
    if (((ScriptInst *)a)->prev != NULL)
    {
        ((ScriptInst *)a)->prev->prev = n;
    }
    n->next = ((ScriptInst *)a)->prev;
    ((ScriptInst *)a)->prev = n;
    n->unk64 = f;
    n->unk3C = b;
    n->unk40 = c;
    n->unk44 = d;
    n->link = (ScriptInst **)D_800CDDB0;
    if (D_800CDDB0 != NULL)
    {
        *(ScriptInst ****)(D_800CDDB0 + 4) = &n->link;
    }
    D_800CDDB0 = (u8 *)&n->link;
    func_80061F70(b);
    n->unk4C = a;
    if (f > 0xFFFF)
    {
        if (D_800CCFF4 != NULL)
        {
            *(ScriptInst **)(D_800CCFF4 + 0xC) = n;
        }
        n->unk8 = (ScriptInst *)D_800CCFF4;
        D_800CCFF4 = (u8 *)n;
    }
    o = e;
    n->owner = o;
    if (o != NULL)
    {
        if (o->link != NULL)
        {
            ((ScriptInst *)o->link)->unk14 = n;
        }
        n->unk10 = (ScriptInst *)o->link;
        o->link = (ScriptInst **)n;
    }
    return n;
}

void func_80063878(u8 *a0)
{
    while (*(s32 *)a0 != 0)
    {
        func_80062A54(*(u8 **)a0);
    }
    while (*(s32 *)(a0 + 4) != 0)
    {
        func_800632C4(*(u8 **)(a0 + 4));
    }
    while (*(s32 *)(a0 + 0xC) != 0)
    {
        func_80062648(a0, *(ListNode **)(a0 + 0xC));
    }
}

char *func_80063918(u8 *a0, char *a1)
{
    u8 *p;

    for (p = a0; *p != 0; p++)
    {
        if ((u32)(*p - 0x30) < 10U)
        {
            sprintf(D_800CE0A8, D_800CD000, a1, p);
            return D_800CE0A8;
        }
    }
    strcpy(D_800CE0A8, a1);
    return D_800CE0A8;
}

void func_800639A8(void)
{
}

void func_800639B0(void)
{
}

void func_800639B8(void)
{
    func_800639B0();
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and branch layout (the variable-address helpers are
 * duplicated per case). */
extern s32 (*D_800BFEA4[])(void);
extern s32 D_800CCAA4;
extern char D_800350E8[];
extern char D_8003510C[];
extern char D_80035130[];
extern u8 *func_80061F10(char *msg);
extern s32 func_80052CAC(s32 obj);

/* Code word i of a script; indices above 0xFFFFF live in the shared module. */
#define SCODE(s, i)                                                                                                    \
    ((i) > 0xFFFFF ? (*(s32 **)(*(u8 **)(*(u8 **)((u8 *)(s)->data + 0x8) + 0xC) + 0x20))[(i) - 0x100000]               \
                   : (*(s32 **)((u8 *)(s)->data + 0x20))[i])

/* Address of a script variable: a local slot, or a field of another object. */
#define SVAR(v)                                                                                                        \
    (((v) & 0xFFFF0000) ? *(u8 **)(D_800CDC64 + ((v) & 0xFFFF)) + ((u32)(v) >> 16) + 0x10 : D_800CDC64 + (v))

/* Address of a script variable, checking that a referenced object still exists. */
#define SVARCHK(v)                                                                                                     \
    (((v) & 0xFFFF0000) ? (*(s32 *)(D_800CDC64 + ((v) & 0xFFFF)) != 0                                                  \
                               ? ((*(s16 *)((u8 *)D_800CDC9C + 0x176) != 0 ||                                          \
                                   func_80052CAC(*(s32 *)(D_800CDC64 + ((v) & 0xFFFF))) != 0)                          \
                                      ? *(u8 **)(D_800CDC64 + ((v) & 0xFFFF)) + ((u32)(v) >> 16) + 0x10                \
                                      : func_80061F10(D_800350E8))                                                     \
                               : func_80061F10(D_8003510C))                                                            \
                        : D_800CDC64 + (v))

/* Run a script until a command yields: decode each command, gather its arguments, call it. */
void func_800639D8(u8 *a0)
{
    Script *s;
    s32 stop;
    s32 op;
    s32 (**fn)(void);
    s32 types;
    s32 inl;
    s32 i;
    s32 v;
    s32 r;
    ScriptArg *arg;

    s = (Script *)a0;
    stop = 0;
    if (*(s16 *)((u8 *)s + 0x32) != 0)
    {
        return;
    }
    if ((s->flags & 4) && --s->unk30 > 0)
    {
        return;
    }
    D_800CDC64 = (s->unk44 != NULL ? s->unk44 : s->unk34) + 0x10;
    do
    {
        op = SCODE(s, *(s32 *)((u8 *)s + 0x2C));
        fn = &D_800BFEA4[op & 0x1FFF];
        if (op & 0x2000)
        {
            types = ((op >> 14) & 3) + 1;
            inl = 1;
            D_800CDC48 = 0;
            D_800CDEFC = 1;
        }
        else
        {
            types = (op >> 14) & 0xFF;
            D_800CDC48 = (u32)op >> 27;
            D_800CDEFC = (op >> 22) & 0x1F;
            inl = 0;
        }
        D_800CCAA4++;
        script = s;
        if (D_800CDEFC < 3)
        {
            D_800CDCDC = *(s32 *)((u8 *)s + 0x2C) + 1;
        }
        else
        {
            D_800CDCDC = *(s32 *)((u8 *)s + 0x2C) + ((D_800CDEFC - 2) >> 3) + 2;
        }
        for (i = 0, arg = SCRIPT_ARGS; i < D_800CDEFC; i++, arg++)
        {
            if (((i - 2) & 7) == 0)
            {
                types = SCODE(s, *(s32 *)((u8 *)s + 0x2C) + ((i - 2) >> 3) + 1);
            }
            if (!inl)
            {
                v = SCODE(s, D_800CDCDC);
            }
            else
            {
                v = op >> 16;
                if ((types & 0xF) == 4)
                {
                    v = op & 0xFFFF0000;
                }
                D_800CDCDC--;
            }
            arg->type = types & 0xF;
            switch (types & 0xF)
            {
                case 2:
                    if (v < 0)
                    {
                        arg->value = (s16)func_80062988((Block **)((u8 *)s + 0x20), v);
                    }
                    else
                    {
                        arg->value = *(s16 *)SVARCHK(v);
                    }
                    arg->ptr = SVAR(v);
                    break;
                case 3:
                    if (v < 0)
                    {
                        arg->value = func_80062988((Block **)((u8 *)s + 0x20), v);
                    }
                    else
                    {
                        arg->value = *(s32 *)SVARCHK(v);
                    }
                    if (v < 0)
                    {
                        arg->ptr = func_800629E4((Block **)((u8 *)s + 0x20), v);
                    }
                    else
                    {
                        arg->ptr = SVAR(v);
                    }
                    break;
                case 5:
                    *(s32 *)((u8 *)arg + 0xC) = v;
                    D_800CDCDC++;
                    *(s32 *)((u8 *)arg + 0x10) = SCODE(s, D_800CDCDC);
                    break;
                case 7:
                    *(s32 *)((u8 *)arg + 0xC) = v;
                    D_800CDCDC++;
                    *(s32 *)((u8 *)arg + 0x10) = SCODE(s, D_800CDCDC);
                    D_800CDCDC++;
                    *(s32 *)((u8 *)arg + 0x14) = SCODE(s, D_800CDCDC);
                    D_800CDCDC++;
                    *(s32 *)((u8 *)arg + 0x18) = SCODE(s, D_800CDCDC);
                    break;
                case 4:
                    arg->value = (v >> 16) + D_800CDCDC;
                    arg->ptr = NULL;
                    break;
                case 8:
                    arg->value = v + 0x100000;
                    arg->ptr = NULL;
                    break;
                case 1:
                case 6:
                    arg->value = v;
                    arg->ptr = NULL;
                    break;
            }
            types = (u32)types >> 4;
            D_800CDCDC++;
        }
        r = (*fn)();
        switch (r)
        {
            case 1:
                stop = 1;
                break;
            case 3:
                stop = 1;
            case 2:
                *(s32 *)((u8 *)s + 0x2C) = D_800CDCDC;
                for (; D_800CDC48 > 0; D_800CDC48--)
                {
                    func_80062904((u8 **)((u8 *)script + 0x20));
                }
                break;
            default:
                if (r <= 0)
                {
                    *(s32 *)((u8 *)s + 0x2C) = -r;
                    for (; D_800CDC48 > 0; D_800CDC48--)
                    {
                        func_80062904((u8 **)((u8 *)script + 0x20));
                    }
                }
                break;
        }
    } while (stop == 0);
    if (s->unk44 != NULL && s->unk44 != s->unk34 && s->unk44 != *(u8 **)((u8 *)D_800CDC9C + 0x54) &&
        s->unk44 != (u8 *)D_800CDC9C)
    {
        func_80061F10(D_80035130);
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/pathkern", func_800639D8);
#endif

s32 func_800642EC(void)
{
    return 2;
}

void func_800642F4(void)
{
}

s32 func_800642FC(void)
{
    s32 *p;

    if (SCRIPT_ARGS[0].type != 5)
    {
        return -SCRIPT_ARG(0);
    }
    p = func_80062F9C((void *)0x1F80000C);
    if (p == NULL)
    {
        script->flags |= 1;
        return 1;
    }
    func_80061F70(p[0]);
    func_80061F94(script->data);
    script->data = (ScriptData *)p[0];
    script->index = p[1];
    return -script->data->entries[script->index].unk10;
}

s32 func_800643BC(void)
{
    if (script->result == 0)
    {
        return -SCRIPT_ARG(0);
    }
    return 2;
}

s32 func_800643E4(void)
{
    s32 t = SCRIPT_ARG(0);
    s32 v;

    if (t > 0x7FFF)
    {
        v = 0x7FFF;
    }
    else
    {
        v = t;
    }
    if (script->flags & 4)
    {
        script->flags &= ~4;
        return 2;
    }
    script->unk30 = v;
    if ((s16)v == 0)
    {
        return 2;
    }
    script->flags |= 4;
    return 1;
}

s32 func_8006445C(void)
{
    *(ScriptPair *)&script->unk38 = *(ScriptPair *)0x1F80000C;
    return 2;
}

s32 func_8006447C(void)
{
    return 2;
}

void func_80064484(Script *s)
{
    ScriptInst *r;
    s32 *p;
    s32 t;
    u8 *base;
    u32 v;

    if (SCRIPT_ARGS[0].type == 5)
    {
        p = func_80062F9C((void *)0x1F80000C);
        if (p == NULL)
        {
            return;
        }
        r = func_80063754(D_800CDC64 - 0x10, (void *)p[0], p[1], 0, s, SCRIPT_ARG(1));
    }
    else
    {
        base = D_800CDC64 - 0x10;
        t = SCRIPT_ARG(0);
        if (t <= 0xFFFFF)
        {
            t -= script->data->entries[script->index].unk10;
        }
        r = func_80063754(base, script->data, script->index, t, s, SCRIPT_ARG(1));
    }
    if (D_800CDEFC == 3)
    {
        v = r->unk68;
        v &= ~1;
        v |= SCRIPT_ARG(2) & 1;
        r->unk68 = v;
    }
}

s32 func_800645A0(void)
{
    func_80064484(0);
    return 2;
}

s32 func_800645C0(void)
{
    func_80064484(script);
    return 2;
}

s32 func_800645E0(void)
{
    if (script->unk1C == 0)
    {
        D_800CDC48 = 0;
        script->flags |= 1;
        return 1;
    }
    if (D_800CDEFC != 0)
    {
        script->result = SCRIPT_ARG(0);
    }
    D_800CDC48 += func_80062904((u8 **)((u8 *)script + 0x1C));
    return -func_80062904((u8 **)((u8 *)script + 0x1C));
}

s32 func_80064664(void)
{
    if (((volatile Script *)script)->parent != NULL)
    {
        ((volatile Script *)script)->parent->flags |= 1;
    }
    return 2;
}

s32 func_80064694(void)
{
    func_80062834((u8 *)script + 0x1C, SCRIPT_ARG(0), 0);
    return 2;
}

s32 func_800646C0(void)
{
    if (SCRIPT_ARGS[0].type == 2)
    {
        *(s16 *)SCRIPT_ARGS[0].ptr = func_80062904((u8 **)((u8 *)script + 0x1C));
    }
    else
    {
        *(s32 *)SCRIPT_ARGS[0].ptr = func_80062904((u8 **)((u8 *)script + 0x1C));
    }
    return 2;
}

s32 func_80064718(void)
{
    func_80062834((u8 *)script + 0x1C, D_800CDCDC, 0);
    func_80062834((u8 *)script + 0x1C, D_800CDC48, 0);
    D_800CDC48 = 0;
    return -SCRIPT_ARG(0);
}

void func_8006475C(void)
{
}

s32 func_80064764(void)
{
    u8 *p = (u8 *)func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)0x1F80000C);

    if (p != 0)
    {
        *(u32 *)(p + 0x48) |= 1;
    }
    return 2;
}

s32 func_800647B0(void)
{
    return 1;
}

s32 func_800647B8(void)
{
    return 2;
}

void func_800647C0(Script *s, s32 unused)
{
    ScriptInst *r;
    s32 i;
    s32 t;
    u8 *base;

    if (SCRIPT_ARGS[0].type == 5)
    {
        r = (ScriptInst *)func_80062D60((s32)(D_800CDC64 - 0x10), 0x1F80000C, 0, (s32)s);
    }
    else
    {
        base = D_800CDC64 - 0x10;
        t = SCRIPT_ARG(0);
        if (t <= 0xFFFFF)
        {
            t -= script->data->entries[script->index].unk10;
        }
        r = (ScriptInst *)func_80062C04(base, script->data, script->index, t, s);
    }
    if (r != NULL)
    {
        r->unk44 = (s32)script->unk44;
        for (i = 1; i < D_800CDEFC; i++)
        {
            func_80062834((u8 *)r + 0x20, SCRIPT_ARG(i), 0);
        }
    }
}

s32 func_800648F0(void)
{
    func_800647C0(script, 0);
    return 2;
}

s32 func_80064914(void)
{
    func_800647C0(script->parent, 0);
    return 2;
}

s32 func_80064938(void)
{
    func_800647C0(0, 0);
    return 2;
}

s32 func_8006495C(void)
{
    script->result = ((ScriptFlagBits *)&script->flags)->b1;
    script->flags &= ~2;
    return 2;
}

s32 func_8006498C(void)
{
    Obj *p = func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)0x1F80000C);

    script->result = (s32)p;
    if (p != 0)
    {
        OBJ_FLAGS(p) |= 2;
    }
    return 2;
}

s32 func_800649D8(void)
{
    if (script->flags & 2)
    {
        script->flags &= ~2;
        return 2;
    }
    return 1;
}

s32 func_80064A0C(void)
{
    func_80062834((u8 *)script + 0x1C, (s32)script->unk44, 0);
    script->unk44 = (u8 *)SCRIPT_ARG(0);
    D_800CDC64 = script->unk44 + 0x10;
    return 2;
}

s32 func_80064A58(void)
{
    script->unk44 = (u8 *)func_80062904((u8 **)((u8 *)script + 0x1C));
    if (script->unk44 == 0)
    {
        D_800CDC64 = script->unk34 + 0x10;
    }
    else
    {
        D_800CDC64 = script->unk44 + 0x10;
    }
    return 2;
}

s32 func_80064AA4(void)
{
    return 2;
}

s32 func_80064AAC(void)
{
    s32 buf[8];
    s32 i;

    for (i = 2; i < D_800CDEFC; i++)
    {
        buf[i - 2] = SCRIPT_ARG(i);
    }
    func_80062540(SCRIPT_ARG(0), (s32)script->unk34, SCRIPT_ARG(1), buf, D_800CDEFC - 2);
    return 2;
}

void func_80064B30(u8 *p, s32 n)
{
    if (p != 0)
    {
        do
        {
            if (*(s32 *)(p + 0x1A4) == SCRIPT_ARG(0))
            {
                func_80062540((s32)p, (s32)script->unk34, SCRIPT_ARG(1), D_801F7220, n);
            }
            if (*(u8 **)(p + 0x28) != 0)
            {
                func_80064B30(*(u8 **)(p + 0x28), n);
            }
            p = *(u8 **)(p + 0x14);
        } while (p != 0);
    }
}

s32 func_80064BC4(void)
{
    s32 i;
    s32 n = D_800CDEFC;

    for (i = 2; i < n; i++)
    {
        D_801F7220[i - 2] = SCRIPT_ARG(i);
    }
    func_80064B30((u8 *)D_800CDC9C->unk44, D_800CDEFC - 2);
    return 2;
}

s32 func_80064C3C(void)
{
    if (*(s32 *)(*(s32 *)((u8 *)script + 0x34) + 0xC) == 0)
    {
        return 1;
    }
    return 2;
}

s32 func_80064C60(void)
{
    s32 *r;
    s32 i;

    if (*(s32 *)(script->unk34 + 0xC) == 0)
    {
        script->result = 0;
    }
    else
    {
        r = func_80062610((ScriptNode *)script->unk34);
        if (ARGS[0].type == 2)
        {
            *(s16 *)ARGS[0].ptr = r[3];
        }
        else
        {
            *(s32 *)ARGS[0].ptr = r[3];
        }
        for (i = 1; i < D_800CDEFC; i++)
        {
            if (ARGS[i].type == 2)
            {
                *(s16 *)ARGS[i].ptr = r[3 + i];
            }
            else
            {
                *(s32 *)ARGS[i].ptr = r[3 + i];
            }
        }
        script->result = -1;
        func_80062648(script->unk34, (ListNode *)r);
    }
    return 2;
}

void func_80064D70(void)
{
    func_80062834((u8 *)script + 0x1C, SCRIPT_ARG(0), 0);
}

s32 func_80064D9C(void)
{
    s32 *p = (s32 *)func_800629E4((Block **)((u8 *)script + 0x1C), -1);

    if (--*p == 0)
    {
        return 2;
    }
    return -SCRIPT_ARG(0);
}

s32 func_80064DE8(void)
{
    u8 *d = D_800CDC64;
    u8 *o = d - 0x10;
    s32 a;

    if (SCRIPT_ARG(0) == 2)
    {
        a = *(s32 *)(d + 0x68);
        *(s16 *)(d + 0x468) = 0;
        if (a != 0)
        {
            func_8009BD9C((void *)a);
        }
        *(s32 *)(d + 0x68) = 0;
    }
    if (SCRIPT_ARG(0) == 0)
    {
        *(s16 *)(o + 0x478) = 0;
    }
    if (SCRIPT_ARG(0) == 1)
    {
        *(s32 *)(o + 0x78) =
            (s32)func_8004E24C(o, SCRIPT_ARG(1), SCRIPT_ARG(2), SCRIPT_ARG(3), SCRIPT_ARG(4), SCRIPT_ARG(5));
        *(s16 *)(o + 0x478) = 1;
    }
    return 2;
}

u8 *func_80064EBC(void *a, void *b, s32 c)
{
    u8 *lv = D_800CDC64;
    u8 *base = lv - 0x10;
    u8 *e;
    u8 *r;

    e = func_8003F728(base, a);
    *(s32 *)(e + 0x3F4) = c;
    *(u8 **)(e + 0x2C) = base;
    *(s32 *)(e + 0x1F4) = 0;
    *(s32 *)(e + 0x1F8) = 0;
    *(s32 *)(e + 0x1FC) = 0;
    *(s16 *)(e + 0x23C) = 0;
    *(s16 *)(e + 0x23E) = 0;
    *(s16 *)(e + 0x240) = 0;
    *(s32 *)(e + 0x100) = *(s32 *)(lv + 0x1E4);
    *(s32 *)(e + 0x104) = *(s32 *)(lv + 0x1E8);
    *(s32 *)(e + 0x108) = *(s32 *)(lv + 0x1EC);
    *(void **)(e + 0xA0) = func_8004BE64;
    *(s32 *)(e + 0x110) = 0;
    r = (u8 *)func_80062D60((s32)e, (s32)b, (s32)D_800CD008, 0);
    if (r != NULL)
    {
        strncpy(r + 0x38, *(char **)(e + 0x64) + 0x1C, 8);
    }
    if (*(s16 *)(lv + 0x460) != 0)
    {
        func_8003FBF8(e, 0);
    }
    script->result = (s32)e;
    return e;
}

s32 func_80064FB8(void)
{
    func_80064EBC((void *)0x1F80000C, (void *)0x1F800028, SCRIPT_ARG(2));
    return 2;
}

s32 func_80064FEC(void)
{
    *(s16 *)(D_800CDC64 + 0x46A) = SCRIPT_ARG(0);
    return 2;
}

s32 func_8006500C(void)
{
    LinkHolder *t = (LinkHolder *)SCRIPT_ARG(0);

    if (SCRIPT_ARG(2) == 0)
    {
        t->unk358 = SCRIPT_ARG(1);
        t->unk360 = D_800CDC64 - 0x10;
    }
    else
    {
        t->unk35C = SCRIPT_ARG(1);
        t->unk364 = D_800CDC64 - 0x10;
    }
    *(s16 *)(D_800CDC64 + 0x46A) = SCRIPT_ARG(0);
    return 2;
}

s32 func_80065080(void)
{
    if (SCRIPT_ARG(0) == 0)
    {
        script->result = 0;
    }
    else
    {
        script->result = rand() % SCRIPT_ARG(0);
    }
    return 2;
}

s32 *func_800650F4(s32 n)
{
    s32 *p = func_8009BDC0(n * 4 + 0x10, 1);
    s32 *head = D_800CCFE8;

    p[0] = (s32)head;
    if (head != 0)
    {
        head[1] = (s32)p;
    }
    D_800CCFE8 = p;
    p[3] = n;
    p[2] = D_800CCFEC++;
    return p;
}

void func_80065154(s32 *p)
{
    if (p[0] != 0)
    {
        ((s32 *)p[0])[1] = p[1];
    }
    if (p[1] != 0)
    {
        ((s32 *)p[1])[0] = p[0];
    }
    else
    {
        D_800CCFE8 = (s32 *)p[0];
    }
    func_8009BD9C(p);
}

s32 *func_800651B8(s32 a)
{
    s32 *p = D_800CCFE8;

    while (p != 0)
    {
        if (p[2] == a)
        {
            return p;
        }
        p = (s32 *)p[0];
    }
    return 0;
}

s32 func_800651F0(void)
{
    script->result = *(s32 *)((u8 *)func_800650F4(SCRIPT_ARG(0)) + 8);
    return 2;
}

s32 func_80065220(void)
{
    s32 *p = func_800651B8(SCRIPT_ARG(0));

    if (p != 0)
    {
        func_80065154(p);
    }
    return 2;
}

s32 func_80065258(void)
{
    s32 *p = func_800651B8(SCRIPT_ARG(0));

    if (p == 0)
    {
        return 2;
    }
    script->result = p[4 + SCRIPT_ARG(1)];
    return 2;
}

s32 func_800652AC(void)
{
    s32 *p = func_800651B8(SCRIPT_ARG(0));

    if (p == 0)
    {
        return 2;
    }
    script->result = (s32)&p[4 + SCRIPT_ARG(1)];
    return 2;
}

s32 func_800652FC(void)
{
    s32 *p = func_800651B8(ARG(0));
    s32 i;

    if (p != NULL)
    {
        for (i = 2; i < D_800CDEFC; i++)
        {
            *(s32 *)((s32)p + ((ARG(1) + i) << 2) + 8) = ARG(i);
        }
    }
    return 2;
}

void func_8006537C(Game6C *a)
{
    func_8006371C(0, 0x1002C, SCRIPT_ARG(2));
    if (a == 0)
    {
        a = D_800CDC6C;
    }
    func_800626B0((void *)0x1F80000C, a->unk78, SCRIPT_ARG(1), SCRIPT_ARG(2));
}

void func_800653E8(Game6C *a)
{
    u8 *r;

    if (a == 0)
    {
        a = D_800CDC6C;
    }
    r = func_8006276C((void *)0x1F80000C, a->unk78, SCRIPT_ARG(1));
    script->result = (s32)r;
    if (r != 0)
    {
        *(s32 *)(r + 0xC) = SCRIPT_ARG(2);
        func_8006371C(0, 0x1002C, SCRIPT_ARG(2));
    }
}

void func_80065458(Game6C *a)
{
    u8 *r;

    if (a == 0)
    {
        a = D_800CDC6C;
    }
    r = func_8006276C((void *)0x1F80000C, a->unk78, SCRIPT_ARG(1));
    script->result = (s32)r;
    if (r != 0)
    {
        if (SCRIPT_ARGS[2].type == 2)
        {
            *(s16 *)SCRIPT_ARGS[2].ptr = *(s32 *)(r + 0xC);
            return;
        }
        *(s32 *)SCRIPT_ARGS[2].ptr = *(s32 *)(r + 0xC);
    }
}

void func_800654E0(Game6C *a)
{
    void *r;

    if (a == 0)
    {
        a = D_800CDC6C;
    }
    r = func_8006276C((void *)0x1F80000C, a->unk78, SCRIPT_ARG(1));
    script->result = (s32)r;
    func_80062758(r);
}

s32 func_8006552C(void)
{
    func_8006537C(*(void **)(D_800CDC64 + 0x38));
    return 2;
}

s32 func_80065558(void)
{
    func_800654E0(*(void **)(D_800CDC64 + 0x38));
    return 2;
}

s32 func_80065584(void)
{
    func_80065458(*(Game6C **)(D_800CDC64 + 0x38));
    return 2;
}

s32 func_800655B0(void)
{
    func_800653E8(*(Game6C **)(D_800CDC64 + 0x38));
    return 2;
}

s32 func_800655DC(void)
{
    func_8006537C(*(void **)(D_800CDC64 + 0x50));
    return 2;
}

s32 func_80065608(void)
{
    func_800654E0(*(void **)(D_800CDC64 + 0x50));
    return 2;
}

s32 func_80065634(void)
{
    func_80065458(*(Game6C **)(D_800CDC64 + 0x50));
    return 2;
}

s32 func_80065660(void)
{
    func_800653E8(*(Game6C **)(D_800CDC64 + 0x50));
    return 2;
}

s32 func_8006568C(void)
{
    func_80065458((Game6C *)(D_800CDC64 - 0x10));
    return 2;
}

s32 func_800656B4(void)
{
    func_800653E8((Game6C *)(D_800CDC64 - 0x10));
    return 2;
}

void func_800656DC(Obj *p)
{
    if (p != 0)
    {
        do
        {
            if ((Obj *)script != p)
            {
                OBJ_COUNT32(p)++;
            }
            if (p->child != 0)
            {
                func_800656DC(p->child);
            }
            p = p->unk8;
        } while (p != 0);
    }
}

void func_80065744(Obj *p)
{
    if (p != 0)
    {
        do
        {
            if ((Obj *)script != p)
            {
                OBJ_COUNT32(p)--;
            }
            if ((s16)OBJ_COUNT32(p) < 0)
            {
                OBJ_COUNT32(p) = 0;
            }
            if (p->child != 0)
            {
                func_80065744(p->child);
            }
            p = p->unk8;
        } while (p != 0);
    }
}

void func_800657C0(Obj *p, s32 b, s32 c)
{
    if (p != 0)
    {
        do
        {
            if (*(s32 *)((u8 *)p + 0x64) != b)
            {
                OBJ_COUNT(p)++;
            }
            if (c == 1)
            {
                p->flags2 |= 2;
            }
            p = p->next;
        } while (p != 0);
    }
}

void func_8006581C(Obj *p)
{
    if (p != 0)
    {
        do
        {
            p->flags2 &= ~2;
            OBJ_COUNT(p)--;
            if ((s16)OBJ_COUNT(p) < 0)
            {
                OBJ_COUNT(p) = 0;
            }
            p = p->next;
        } while (p != 0);
    }
}

s32 func_80065864(void)
{
    u8 *p;
    s32 a;

    func_800656DC(*(Obj **)(D_800CDC64 - 0x10));
    a = 0;
    p = D_800CDC64;
    if (D_800CDEFC == 1)
    {
        a = SCRIPT_ARG(0);
    }
    func_800657C0(*(Obj **)(p - 0xC), 0, a);
    return 2;
}

s32 func_800658C0(void)
{
    s32 a = 0;
    u8 *p = D_800CDC64;

    if (D_800CDEFC == 1)
    {
        a = SCRIPT_ARG(0);
    }
    func_800657C0(*(void **)(p - 0xC), 0, a);
    return 2;
}

s32 func_80065908(void)
{
    s32 a = 0;
    u8 *p = D_800CDC64;

    if (D_800CDEFC == 1)
    {
        a = SCRIPT_ARG(0);
    }
    func_800657C0(*(void **)(p - 0xC), 0x2B, a);
    return 2;
}

s32 func_80065950(void)
{
    func_8006581C(*(void **)(D_800CDC64 - 0xC));
    return 2;
}

s32 func_8006597C(void)
{
    u8 *p;
    s32 a;

    func_800656DC(*(Obj **)(D_800CDC64 - 0x10));
    a = 0;
    p = D_800CDC64;
    if (D_800CDEFC == 1)
    {
        a = SCRIPT_ARG(0);
    }
    func_800657C0(*(Obj **)(p - 0xC), 0x2B, a);
    return 2;
}

s32 func_800659D8(void)
{
    func_80065744(*(void **)(D_800CDC64 - 0x10));
    func_8006581C(*(Obj **)(D_800CDC64 - 0xC));
    return 2;
}

s32 func_80065A1C(void)
{
    Obj *p = func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)0x1F80000C);

    if (p != 0)
    {
        (*(u16 *)((u8 *)p + 0x32))++;
    }
    return 2;
}

s32 func_80065A68(void)
{
    Obj *p = func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)0x1F80000C);

    if (p != 0)
    {
        OBJ_COUNT32(p)--;
        if ((s16)OBJ_COUNT32(p) < 0)
        {
            OBJ_COUNT32(p) = 0;
        }
    }
    return 2;
}

s32 func_80065AC4(void)
{
    s32 id = ARG(0);
    s32 t;
    ScriptInst *n;
    ScriptInst *next;

    if (id > 0xFFFF)
    {
        n = (ScriptInst *)D_800CCFF4;
    }
    else
    {
        n = *(ScriptInst **)(D_800CDC64 - 0xC);
    }
    if (D_800CDEFC == 1)
    {
        t = 0;
    }
    else
    {
        t = ARG(1);
        if (t <= 0xFFFFF)
        {
            t -= script->data->entries[script->index].unk10;
        }
    }
    for (; n != NULL; n = next)
    {
        if (id > 0xFFFF)
        {
            next = n->unk8;
        }
        else
        {
            next = n->next;
        }
        if ((t == 0 || (t == n->unk44 && (void *)script->data == n->unk3C)) && id == n->unk64 &&
            (u8 *)(D_800CDC64 - 0x10) == n->unk4C)
        {
            func_800632C4((u8 *)n);
        }
    }
    return 2;
}

void func_80065C18(Obj *a, s32 b)
{
    Obj *p;
    Obj *next;

    for (p = a->first; p != 0; p = next)
    {
        next = p->next;
        if (*(s32 *)((u8 *)p + 0x64) != b)
        {
            func_800632C4((u8 *)p);
        }
    }
}

s32 func_80065C74(void)
{
    func_80065C18((Obj *)(D_800CDC64 - 0x10), 0);
    return 2;
}

s32 func_80065CA0(void)
{
    func_80065C18((Obj *)(D_800CDC64 - 0x10), 0x2B);
    return 2;
}

s32 func_80065CCC(void)
{
    Obj *p;
    Obj *next;

    for (p = ((Obj *)script->unk34)->next; p != 0; p = next)
    {
        next = p->unk8;
        if (p != (Obj *)script)
        {
            OBJ_FLAGS(p) |= 1;
        }
    }
    return 2;
}

s32 func_80065D14(void)
{
    func_80061270(SCRIPT_ARG(0));
    return 2;
}

s32 func_80065D3C(void)
{
    D_800CCCC8 = SCRIPT_ARG(0);
    return 2;
}

s32 func_80065D54(void)
{
    script->result = 0;
    if (*(s32 *)(D_800CDC64 + 0x54) != 0 && *(s32 *)(*(s32 *)(D_800CDC64 + 0x54) + 0x58) != 0)
    {
        script->result = -1;
    }
    return 2;
}

s32 func_80065D90(void)
{
    return 2;
}

void func_80065D98(void)
{
}

void func_80065DA0(void)
{
}

void func_80065DA8(void)
{
}

s32 func_80065DB0(void)
{
    *(Quad *)&D_800CDC9C->unk110 = *(Quad *)(D_800CDC64 + 0x1E4);
    func_8006371C(D_800CDC64 - 0x10, 0x1002B, 0);
    return 2;
}

s32 func_80065E14(void)
{
    s32 a = *(s32 *)(D_800CDC64 + 0x1E4) - D_800CDC9C->unk110;
    s32 b;
    s32 c;

    script->result = a * a;
    b = *(s32 *)(D_800CDC64 + 0x1E8) - D_800CDC9C->unk114;
    script->result = script->result + b * b;
    c = *(s32 *)(D_800CDC64 + 0x1EC) - D_800CDC9C->unk118;
    script->result = script->result + c * c;
    return 2;
}

s32 func_80065E90(void)
{
    script->result = (s32)D_800CDC9C;
    return 2;
}

s32 func_80065EA8(void)
{
    *(u8 *)(D_800CDC64 + 0x360) = SCRIPT_ARG(0);
    *(u8 *)(D_800CDC64 + 0x361) = SCRIPT_ARG(1);
    *(u8 *)(D_800CDC64 + 0x362) = SCRIPT_ARG(2);
    return 2;
}

s32 func_80065EF8(void)
{
    u8 *p;
    s32 a;

    for (p = D_800CDC9C->unk48; p != 0; p = *(u8 **)(p + 0x1C))
    {
        a = *(s32 *)(p + 0x64);
        if (a != 0 && *(s16 *)(p + 0x470) == 0 && strcmp((char *)(a + 0x1C), (char *)0x1F80000C) == 0)
        {
            script->result = (s32)p;
            return 2;
        }
    }
    script->result = 0;
    return 2;
}

s32 func_80065F84(void)
{
    s32 buf[16];
    s32 i;

    for (i = 1; i < D_800CDEFC; i++)
    {
        buf[i - 1] = SCRIPT_ARG(i);
    }
    func_800635FC(D_800CDC64 - 0x10, SCRIPT_ARG(0), D_800CDEFC - 1, buf);
    return 2;
}

s32 func_80066004(void)
{
    script->result = func_8003ED60(D_800CDC64 - 0x10);
    return 2;
}

s32 func_80066030(void)
{
    u8 *p;

    script->result = 0;
    if (D_800CDC64 != (u8 *)0x10)
    {
        p = *(u8 **)(D_800CDC64 + 0x54);
        if (p != 0)
        {
            p = *(u8 **)(p + 0x58);
            if (p != 0)
            {
                script->result = p[0x92];
            }
        }
    }
    return 2;
}

s32 func_80066078(void)
{
    s32 idx = ARG(0);

    script->result = 0;
    if (D_800CDC64 != (u8 *)0x10 && *(u8 **)(D_800CDC64 + 0x54) != NULL &&
        *(u8 **)(*(u8 **)(D_800CDC64 + 0x54) + 0x58) != NULL)
    {
        idx += *(u8 *)(*(u8 **)(*(u8 **)(D_800CDC64 + 0x54) + 0x58) + 0x91);
        if (ARGS[1].type == 2)
        {
            *(s16 *)ARGS[1].ptr = ((s32 *)*(u8 **)(*(u8 **)(D_800CDC64 + 0x38) + 0x38))[idx * 4 + 0];
        }
        else
        {
            *(s32 *)ARGS[1].ptr = ((s32 *)*(u8 **)(*(u8 **)(D_800CDC64 + 0x38) + 0x38))[idx * 4 + 0];
        }
        if (ARGS[2].type == 2)
        {
            *(s16 *)ARGS[2].ptr = ((s32 *)*(u8 **)(*(u8 **)(D_800CDC64 + 0x38) + 0x38))[idx * 4 + 1];
        }
        else
        {
            *(s32 *)ARGS[2].ptr = ((s32 *)*(u8 **)(*(u8 **)(D_800CDC64 + 0x38) + 0x38))[idx * 4 + 1];
        }
        if (ARGS[3].type == 2)
        {
            *(s16 *)ARGS[3].ptr = ((s32 *)*(u8 **)(*(u8 **)(D_800CDC64 + 0x38) + 0x38))[idx * 4 + 2];
        }
        else
        {
            *(s32 *)ARGS[3].ptr = ((s32 *)*(u8 **)(*(u8 **)(D_800CDC64 + 0x38) + 0x38))[idx * 4 + 2];
        }
        script->result = -1;
    }
    return 2;
}

s32 func_80066228(void)
{
    HpEntity *p;
    u8 *r;

    p = (HpEntity *)D_800CDC9C->unk54;
    if (p != NULL)
    {
        p->hp -= SCRIPT_ARG(0);
        if (p->hp <= 0)
        {
            p->hp = -SCRIPT_ARG(0);
            if (D_800CDEFC >= 2)
            {
                func_8006371C((u8 *)p, 2, 0);
                r = (u8 *)func_80062D60((s32)p, 0x1F800028, (s32)D_800CD008, 0);
                if (r != NULL)
                {
                    func_80062E50(r, 1, SCRIPT_ARG(0));
                }
            }
        }
        else
        {
            func_8006371C((u8 *)p, 5, 0);
        }
    }
    return 2;
}

s32 func_80066300(void)
{
    MATRIX m;
    SVECTOR v;
    long flag;
    u8 *d;
    u8 *self;
    Game9C *g;
    s32 top;

    if (*(u8 **)(D_800CDC64 + 0x14) != NULL)
    {
        func_8004FD0C(*(u8 **)(D_800CDC64 + 0x14), &m, 0);
        PushMatrix();
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        v.vx = *(s32 *)(D_800CDC64 + 0x1E4);
        v.vy = *(s32 *)(D_800CDC64 + 0x1E8);
        v.vz = *(s32 *)(D_800CDC64 + 0x1EC);
        RotTrans(&v, (VECTOR *)(D_800CDC64 + 0x1E4), &flag);
        PopMatrix();
        *(u16 *)(D_800CDC64 + 0x22C) += *(u16 *)(*(u8 **)(D_800CDC64 + 0x14) + 0x23C);
        *(u16 *)(D_800CDC64 + 0x22E) += *(u16 *)(*(u8 **)(D_800CDC64 + 0x14) + 0x23E);
        *(u16 *)(D_800CDC64 + 0x230) += *(u16 *)(*(u8 **)(D_800CDC64 + 0x14) + 0x240);
        if (*(u8 **)(D_800CDC64 + 4) != NULL)
        {
            *(s32 *)(*(u8 **)(D_800CDC64 + 4) + 0x18) = *(s32 *)(D_800CDC64 + 8);
        }
        if (*(u8 **)(D_800CDC64 + 8) != NULL)
        {
            *(s32 *)(*(u8 **)(D_800CDC64 + 8) + 0x14) = *(s32 *)(D_800CDC64 + 4);
        }
        else
        {
            *(s32 *)(*(u8 **)(D_800CDC64 + 0x14) + 0x28) = *(s32 *)(D_800CDC64 + 4);
        }
        d = D_800CDC64;
        g = D_800CDC9C;
        self = d - 0x10;
        *(s32 *)(d + 0x14) = 0;
        *(s32 *)(d + 8) = 0;
        top = g->unk44;
        *(s32 *)(d + 4) = top;
        if (top != 0)
        {
            *(u8 **)(*(u8 **)&g->unk44 + 0x18) = self;
        }
        *(u8 **)&D_800CDC9C->unk44 = D_800CDC64 - 0x10;
    }
    return 2;
}

s32 func_80066474(void)
{
    script->result = (s32)func_8003DEC4(SCRIPT_ARG(0));
    return 2;
}

s32 func_800664A0(void)
{
    s32 a = (s32)func_80062294((void *)0x1F80000C);

    if (a != 0)
    {
        if (script->data->unk8 == a)
        {
            func_800639B0();
            func_8009BEA4(D_80035164);
        }
        func_80062474((u8 *)a);
    }
    return 2;
}

s32 func_80066514(void)
{
    return 2;
}

Obj *func_8006651C(char *a, s32 b)
{
    u8 *p;

    for (p = (u8 *)D_800CDC9C->unk50; p != 0; p = *(u8 **)(p + 0x14))
    {
        if (*(s32 *)(p + 0x24) == b && strcmp((char *)(p + 0x1C), a) == 0)
        {
            return (Obj *)p;
        }
    }
    return 0;
}

void func_8006659C(Entity *e)
{
    EntityLink *a = (EntityLink *)e;

    if (a->unkA0 != 0)
    {
        func_8006371C((u8 *)a, 2, 0);
        return;
    }
    func_80063878((u8 *)a);
    if (a->unk28 != 0)
    {
        func_8009B3A0();
        func_800639B0();
    }
    if (a->next != NULL)
    {
        a->next->prev = a->prev;
    }
    if (a->prev != NULL)
    {
        a->prev->next = a->next;
    }
    else
    {
        D_800CDC9C->unk50 = (Entity *)a->next;
    }
    func_8009BD9C(a);
}
s32 func_8006665C(void *a, s32 b, u8 *c, void *d)
{
    GroupNode *n = (GroupNode *)c;

    if (n->parent != NULL)
    {
        return (s32)n->parent;
    }
    if ((n->parent = (NodeGroup *)func_8006651C(a, b)) == NULL)
    {
        strncpy((n->parent = (NodeGroup *)func_8009BDC0(0xA4, 1))->name, a, 8);
        n->parent->unk24 = b;
        if ((n->parent->next = (NodeGroup *)D_800CDC9C->unk50) != NULL)
        {
            n->parent->next->prev = n->parent;
        }
        D_800CDC9C->unk50 = (Entity *)n->parent;
        n->parent->unk5C = D_800CDC9C;
        if (d != NULL && *(u8 *)d != 0)
        {
            func_80062D60((s32)n->parent, (s32)d, (s32)D_800CCFF8, 0);
        }
        script->result = -1;
    }
    else
    {
        script->result = 0;
    }
    if ((n->next = n->parent->unk28) != NULL)
    {
        n->next->prev = (Node *)n;
    }
    n->parent->unk28 = (Node *)n;
    return (s32)n->parent;
}

void func_800667A0(Node *n)
{
    if (n->parent != 0)
    {
        if (n->next != 0)
        {
            n->next->prev = n->prev;
        }
        if (n->prev != 0)
        {
            n->prev->next = n->next;
        }
        else
        {
            n->parent->unk28 = n->next;
        }
        if (n->parent->unk28 == 0)
        {
            func_8006659C((Entity *)n->parent);
        }
        n->parent = 0;
    }
}

s32 func_80066840(void)
{
    func_800667A0((Node *)(D_800CDC64 - 0x10));
    return 2;
}

s32 func_80066868(void)
{
    script->result = func_8006665C((void *)0x1F80000C, SCRIPT_ARG(1), D_800CDC64 - 0x10, (void *)0x1F800044);
    return 2;
}

s32 func_800668AC(void)
{
    *(s16 *)(D_800CDC64 + 0x90) = 0;
    func_8006659C((Entity *)(D_800CDC64 - 0x10));
    return 2;
}

s32 func_800668D8(void)
{
    func_80040DA0(D_800CD00C);
    D_800CD00C = 0;
    return 2;
}

void func_80066900(s32 a)
{
    if (D_800CD00C == 0)
    {
        D_800CD00C = a;
        func_80062D60((s32)D_800CDC9C->unk54, (s32)D_800CD010, (s32)D_800CD008, 0);
        func_80062D60((s32)D_800CDC9C, (s32)D_800CD018, (s32)D_800CD020, 0);
    }
}

s32 func_8006696C(void)
{
    POLY_F4 *p = (POLY_F4 *)D_800CDD98;

    setlen(p, 5);
    ((POLY_F4 *)D_800CDD98)->code = 0x28;
    D_800CDD98 += sizeof(POLY_F4);
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x200;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0x100;
    p->x3 = 0x200;
    p->y3 = 0x100;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0;
    addPrim(&D_800CDCC4[ARG(0)], p);
    return 2;
}

s32 func_80066A44(void)
{
    u8 *a = *(u8 **)(D_800CDC64 + 0x94);
    u8 *b;

    if (a != 0)
    {
        OBJ_COUNT38(a)--;
    }
    if (strcmp((char *)0x1F80000C, D_800CD028) == 0)
    {
        *(u8 **)(D_800CDC64 + 0x94) = 0;
    }
    else
    {
        b = func_8003DEC4((s32)0x1F80000C);
        *(u8 **)(D_800CDC64 + 0x94) = b;
        if (b != 0)
        {
            OBJ_COUNT38(b)++;
        }
    }
    return 2;
}

s32 func_80066AD8(void)
{
    script->result = D_800CCCD8;
    return 2;
}

s32 func_80066AF0(void)
{
    char *name;
    u8 *r;
    u32 v;

    name = (char *)script->data->unk8 + 0x14;
    if (*(u8 *)0x1F80000C != 0)
    {
        name = (char *)0x1F80000C;
    }
    r = func_80062114(name, (char *)0x1F800028);
    if (r == NULL)
    {
        func_800639B0();
        func_8009BEA4(D_80035190);
    }
    v = *(u32 *)(r + 0x44);
    v &= ~4;
    v |= (SCRIPT_ARG(2) & 1) << 2;
    *(u32 *)(r + 0x44) = v;
    if (v & 1)
    {
        return 2;
    }
    return 1;
}
s32 func_80066B9C(void)
{
    char *name;
    u8 *r;

    name = (char *)script->data->unk8 + 0x14;
    if (*(u8 *)0x1F80000C != 0)
    {
        name = (char *)0x1F80000C;
    }
    r = func_80061FF8(name, (char *)0x1F800028);
    if (r != 0)
    {
        func_80061F18(r);
    }
    return 2;
}

s32 func_80066BF8(void)
{
    script->result = (s32)func_80062F9C((void *)0x1F80000C);
    return 2;
}

s32 func_80066C20(void)
{
    return 2;
}

s32 func_80066C28(void)
{
    return 2;
}

s32 func_80066C30(void)
{
    return 2;
}

s32 func_80066C38(void)
{
    D_800100B6 = 1;
    return 2;
}

s32 func_80066C4C(void)
{
    D_800100B8 |= SCRIPT_ARG(0);
    return 2;
}

s32 func_80066C74(void)
{
    script->result = (D_800100B8 & SCRIPT_ARG(0)) == SCRIPT_ARG(0);
    return 2;
}

s32 func_80066CA0(void)
{
    s32 n;
    s32 ok;

    script->result = 1;
    n = SCRIPT_ARG(0);
    ok = n < 32;
    n = 1 << n;
    if (!ok)
    {
        return 2;
    }
    script->result = D_800100BC & n;
    D_800100BC |= 1 << SCRIPT_ARG(0);
    return 2;
}

void func_80066D08(void)
{
    D_800CDD94 = GetClut(0x300, 0) << 16;
}

#ifdef NON_MATCHING
void func_80066D34(u32 *p, s32 idx, s32 v, s32 x, s32 y)
{
    s32 u = (idx & 0x20) << 1;
    s32 tpage = (((idx + 0x200) & 0x3C0) >> 6) | 0xA0;
    s32 u1;

    p[3] = u | (v << 8) | D_800CDD94;
    p[5] = (v << 8) | (tpage << 16) | (u != 0 ? 0x7F : 0x40);
    do
    {
        p[7] = v != 0xE0 ? u | ((v + 0x20) << 8) : u | 0xFF00;
        u1 = u != 0 ? 0x7F : 0x40;
        p[9] = v != 0xE0 ? u1 | ((v + 0x20) << 8) : u1 | 0xFF00;
        p[2] = (x & 0xFFFF) | (y << 16);
        p[4] = ((x + 0x40) & 0xFFFF) | (y << 16);
        do
        {
            p[6] = (x & 0xFFFF) | ((y + 0x20) << 16);
            p[8] = ((x + 0x40) & 0xFFFF) | ((y + 0x20) << 16);
            p[1] = D_800CDEEC;
        } while (0);
    } while (0);
}
#else
INCLUDE_ASM(BLASTO_ASM "/pathkern", func_80066D34);
#endif
#ifdef NON_MATCHING
void func_80066E14(u8 *otbase, s32 buf, s32 x, s32 y)
{
    s32 i;
    s32 j;
    s32 row;
    u8 *tbl;
    u8 *t;
    s32 col;
    s32 y0;
    s32 x0;
    u32 c;
    u32 k;
    s32 u;
    s32 v;
    s32 vv;
    s32 tp;
    u32 *ot;
    u32 *w;

    if (strcmp(D_800BFB2C[D_800CD02C], D_800CD034) == 0)
    {
        return;
    }
    if (*(s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x27C) < *(s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x58) + 0x1F8))
    {
        return;
    }
    k = *(s32 *)((u8 *)D_800CDC9C + 0x2FC);
    D_800CDEEC = 0x2C000000 | (k << 16) | (k << 8) | k;
    ot = (u32 *)((u8 *)D_800CDCC4 + 0x1F80);
    for (i = 0; i < 9; i++)
    {
        row = i + (y >> 5);
        do
        {
            tbl = D_800C09AC + D_800CD02C * 0x60;
            t = tbl;
        } while (0);
        if (row >= 3)
        {
            t = tbl + 0x50;
            if (row - 3 < 6)
            {
                t = tbl + (row - 3) * 16;
            }
        }
        y0 = (i << 5) - (y & 0x1F);
        col = ((x >> 6) + *(s32 *)((u8 *)D_800CDC9C + 0x1E0)) & 0xF;
        for (j = 0; j < 9; j++)
        {
            do
            {
                w = (u32 *)D_800CDD98;
                setPolyFT4((POLY_FT4 *)D_800CDD98);
                D_800CDD98 += sizeof(POLY_FT4);
            } while (0);
            c = t[col];
            k = (c & 3) << 5;
            v = c >> 2;
            u = (k & 0x20) << 1;
            w[3] = u | (v << 13) | D_800CDD94;
            x0 = (j << 6) - (x & 0x3F);
            vv = v << 5;
            do
            {
                tp = ((k >> 6) | 8) | 0xA0;
            } while (0);
            w[5] = (v << 13) | ((tp << 16) | (u ? 0x7F : 0x40));
            do
            {
                w[7] = u | (vv == 0xE0 ? 0xFF00 : (vv + 0x20) << 8);
                do
                {
                    w[9] = (u ? 0x7F : 0x40) | (vv == 0xE0 ? 0xFF00 : (vv + 0x20) << 8);
                    w[2] = (x0 & 0xFFFF) | (y0 << 16);
                } while (0);
                w[4] = ((x0 + 0x40) & 0xFFFF) | (y0 << 16);
            } while (0);
            w[6] = (x0 & 0xFFFF) | ((y0 + 0x20) << 16);
            w[8] = ((x0 + 0x40) & 0xFFFF) | ((y0 + 0x20) << 16);
            w[1] = D_800CDEEC;
            addPrim(ot + t[col], w);
            col = (col + 1) & 0xF;
        }
    }
}

#else
INCLUDE_ASM(BLASTO_ASM "/pathkern", func_80066E14);
#endif

void func_800670F0(s32 a, LoadReq *b, LoadDone *c)
{
    s32 v = b->state;
    s32 off = b->offset;

    D_800CD030 = 0;
    if (v < 0)
    {
        func_8003C8CC(D_800CCE08);
        func_8009BD9C((void *)a);
        return;
    }
    D_800CD02C = v;
    if (a != 0)
    {
        func_8003E838(a + off);
    }
    c->done = 1;
    b->state = -1;
}

void func_80067180(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_800670F0, a, (s32)b);
}
