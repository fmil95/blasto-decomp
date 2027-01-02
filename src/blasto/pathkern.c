/*
 * pathkern.c: loader for the MODULES\*.gp script modules.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "pathkern.h"
#include "world.h"

const char D_800350B8[] = "MODULES\\%s.gp";
const char D_800350C8[] = "pathkern.c";
const char D_800350D4[] = "No COMMON section!\n";
const char D_800350E8[] = "indirect reference via invalid ptr!";
const char D_8003510C[] = "indirect reference via NULL ptr!";
const char D_80035130[] = "Non-temporary Command Indirection!!  Use NewThread";
const char D_80035164[] = "Unable to remove module from own thread\n";
const char D_80035190[] = "Module or section doesn't exist!\n";
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#ifdef PLATFORM_PC
#include "psxpc.h"
#endif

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

/* A loaded path file. */
typedef struct PathFile
{
    /* 0x00 */ struct PathFile *next;
    /* 0x04 */ struct PathFile *prev;
    /* 0x08 */ struct PathItem *items;
    /* 0x0C */ struct PathItem *main;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ char name[0x14];
} PathFile; /* size 0x28 */

/* One directory entry of a loaded path file. */
typedef struct PathItem
{
    /* 0x00 */ struct PathItem *next;
    /* 0x04 */ struct PathItem *prev;
    /* 0x08 */ PathFile *file;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ char name[8];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 pad1C[8];
    /* 0x24 */ s32 offset;
    /* 0x28 */ s32 size;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 pad34[0x14];
} PathItem; /* size 0x48 */

/* Header of a path file: the directory follows. */
typedef struct PathHeader
{
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 count;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ PathEntry entries[1];
} PathHeader;

u8 *func_800622F0(u8 *data, char *name)
{
    char unused[0x50];
    PathHeader *hdr = (PathHeader *)data;
    u8 *entries = data + 0x20;
    PathFile *file;
    PathFile *next;
    PathItem *it;
    PathItem *n;
    PathEntry *e;
    PathItem *m;
    s32 i;

    file = (PathFile *)func_8009BDC0(0x28, 1);
    for (i = 0; i < hdr->count; i++)
    {
        it = (PathItem *)func_8009BDC0(0x48, 1);
        e = (PathEntry *)entries + i;
        n = file->items;
        it->next = n;
        if (n != NULL)
        {
            n->prev = it;
        }
        file->items = it;
        it->file = file;
        it->offset = e->offset;
        it->size = e->size;
        it->unk2C = e->unk10;
        it->unk30 = e->unk14;
        it->unk18 = e->unk18;
        strncpy(it->name, e->name, 8);
        if (strcmp(it->name, D_800CCFF8) == 0)
        {
            file->main = it;
        }
    }
    if (file->main == NULL)
    {
        func_8009BEA4(D_800350D4);
    }
    strcpy(file->name, name);
    next = (PathFile *)D_800CCFE4;
    file->next = next;
    if (next != NULL)
    {
        next->prev = file;
    }
    D_800CCFE4 = (u8 *)file;
    m = file->main;
    func_80061E6C((u8 *)m, data + m->offset, data + m->offset + m->unk2C);
    return (u8 *)file;
}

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
    func_8003C8CC(D_800CCFDC REG_ARG_NEXT(a1));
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
            func_800639D8((struct GpThread *)(u8 *)script);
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

extern s32 (*D_800BFEA4[])(void);
extern s32 D_800CCAA4;
extern s32 D_800CDC48;
extern s32 D_800CDCDC;
extern u8 *func_80061F10(const char *message);
extern s32 func_80052CAC(u8 *record);

/* A call argument in the scratchpad; the characters of a name or a text take the place of the end. */
typedef struct GpArgument
{
    s32 kind;
    void *address;
    s32 value;
    union
    {
        char text[16];
        s32 words[4];
    } tail;
} GpArgument;

#define GP_ARGS      ((GpArgument *)SCRATCHPAD_ADDR(0))
#define ARG_TYPE(i)  (GP_ARGS[i].kind)
#define ARG_PTR(i)   (GP_ARGS[i].address)
#define ARG_WORDS(i) (GP_ARGS[i].tail.words)

#define COMMON_POSITION 0x100000
#define script_word(at)                                                                                                \
    ((at) >= COMMON_POSITION ? thread->section->module->common->code[(at) - COMMON_POSITION]                           \
                             : thread->section->code[at])
#define variable_owner(operand) (*(u8 **)(D_800CDC64 + ((operand) & 0xFFFF)))
#define variable_address(operand)                                                                                      \
    ((operand) & 0xFFFF0000 ? variable_owner(operand) + (((u32)(operand) >> 16) + 16) : D_800CDC64 + (operand))
#define variable_address_checked(operand)                                                                              \
    ((operand) & 0xFFFF0000                                                                                            \
         ? (variable_owner(operand) != 0 ? (GAME->pointers_unchecked != 0 || func_80052CAC(variable_owner(operand))    \
                                                ? variable_owner(operand) + (((u32)(operand) >> 16) + 16)              \
                                                : func_80061F10(D_800350E8))                                           \
                                         : func_80061F10(D_8003510C))                                                  \
         : D_800CDC64 + (operand))

/* Runs a script until it waits or ends. An instruction is one word: the number of its native (13 bits), then either
     - bit 13 set: the kind of its one argument (2 bits), which is the word's upper half; or
     - how many arguments it has (from bit 22), how many values it takes off the stack at the end (from bit 27), and the kinds of
       the first two arguments; the kinds of the others, eight to a word, and the arguments themselves stand behind it.
   The arguments are put in the scratchpad for the native, each with its kind (ARGUMENT_NUMBER ...).  What the native answers tells
   where to go on (GP_NEXT ...). */
void func_800639D8(GpThread *thread)
{
    s32 stop = 0;
    s32 (**native)();
    s32 number, code, operand, immediate, place, words, result;
    u32 kinds;

    if (thread->suspended != 0)
    {
        return;
    }
    if (thread->asleep && --thread->sleep_time > 0)
    {
        return;
    }
    if (thread->other_owner != 0)
    {
        D_800CDC64 = (u8 *)thread->other_owner + 16;
    }
    else
    {
        D_800CDC64 = (u8 *)thread->owner + 16;
    }
    do
    {
        code = script_word(thread->position);
        native = &D_800BFEA4[code & 0x1FFF];
        if (code & 0x2000)
        {
            kinds = (code >> 14 & 3) + 1;
            D_800CDC48 = 0;
            D_800CDEFC = 1;
            immediate = 1;
        }
        else
        {
            kinds = code >> 14 & 0xFF;
            immediate = 0;
            D_800CDC48 = (u32)code >> 27;
            D_800CDEFC = code >> 22 & 0x1F;
        }
        ((GpThread *)script) = thread;
        D_800CCAA4++;
        if (D_800CDEFC < 3)
        {
            D_800CDCDC = thread->position + 1;
        }
        else
        {
            words = ((D_800CDEFC - 2) >> 3) + 2; /* the instruction, and one more for each eight kinds */
            D_800CDCDC = thread->position + words;
        }
        for (number = 0; number < D_800CDEFC; number++)
        {
            if (((number - 2) & 7) == 0)
            {
                kinds = script_word(thread->position + ((number - 2) >> 3) + 1);
            }
            if (!immediate)
            {
                operand = script_word(D_800CDCDC);
            }
            else
            {
                if ((kinds & 0xF) == ARGUMENT_PLACE)
                {
                    operand = code & 0xFFFF0000;
                }
                else
                {
                    operand = code >> 16;
                }
                D_800CDCDC--;
            }
            ARG_TYPE(number) = kinds & 0xF;
            place = D_800CDCDC;
            switch (kinds & 0xF)
            {
                case ARGUMENT_SHORT:
                    GP_ARGS[number].value = operand < 0
                                                ? (s16)func_80062988((Block **)&((GpThread *)script)->stack, operand)
                                                : *(s16 *)variable_address_checked(operand);
                    ARG_PTR(number) = (void *)variable_address(operand);
                    break;
                case ARGUMENT_INT:
                    GP_ARGS[number].value = operand < 0 ? func_80062988((Block **)&((GpThread *)script)->stack, operand)
                                                        : *(s32 *)variable_address_checked(operand);
                    if (operand >= 0)
                    {
                        ARG_PTR(number) = (void *)variable_address(operand);
                    }
                    else
                    {
                        ARG_PTR(number) = func_800629E4((Block **)&((GpThread *)script)->stack, operand);
                    }
                    break;
                case ARGUMENT_NAME:
                    ARG_WORDS(number)[0] = operand;
                    D_800CDCDC++;
                    ARG_WORDS(number)[1] = script_word(D_800CDCDC);
                    break;
                case ARGUMENT_TEXT:
                    ARG_WORDS(number)[0] = operand;
                    D_800CDCDC++;
                    ARG_WORDS(number)[1] = script_word(D_800CDCDC);
                    D_800CDCDC++;
                    ARG_WORDS(number)[2] = script_word(D_800CDCDC);
                    D_800CDCDC++;
                    ARG_WORDS(number)[3] = script_word(D_800CDCDC);
                    break;
                case ARGUMENT_PLACE:
                    GP_ARGS[number].value = (operand >> 16) + place;
                    ARG_PTR(number) = 0;
                    break;
                case ARGUMENT_COMMON_PLACE:
                    GP_ARGS[number].value = operand + COMMON_POSITION;
                    ARG_PTR(number) = 0;
                    break;
                case ARGUMENT_NUMBER:
                    GP_ARGS[number].value = operand;
                    ARG_PTR(number) = 0;
                    break;
                case ARGUMENT_NUMBER_2:
                    GP_ARGS[number].value = operand;
                    ARG_PTR(number) = 0;
                    break;
            }
            kinds >>= 4;
            D_800CDCDC++;
        }
        result = (*native)();
        switch (result)
        {
            case GP_AGAIN:
                stop = 1;
                break;
            case GP_WAIT:
                stop = 1;
            case GP_NEXT:
                thread->position = D_800CDCDC;
                while (D_800CDC48 > 0)
                {
                    func_80062904((u8 **)&((GpThread *)script)->stack);
                    D_800CDC48--;
                }
                break;
            default:
                if (result <= 0)
                {
                    thread->position = -result;
                    while (D_800CDC48 > 0)
                    {
                        func_80062904((u8 **)&((GpThread *)script)->stack);
                        D_800CDC48--;
                    }
                }
                break;
        }
    } while (!stop);
    if (thread->other_owner != 0 && thread->other_owner != thread->owner &&
        thread->other_owner != (ScriptOwner *)GAME->player && thread->other_owner != (ScriptOwner *)GAME)
    {
        func_80061F10(D_80035130);
    }
}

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
    p = func_80062F9C((void *)SCRATCHPAD_ADDR(0xC));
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
    *(ScriptPair *)&script->unk38 = *(ScriptPair *)SCRATCHPAD_ADDR(0xC);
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
        p = func_80062F9C((void *)SCRATCHPAD_ADDR(0xC));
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
    u8 *p = (u8 *)func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)SCRATCHPAD_ADDR(0xC));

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
        r = (ScriptInst *)func_80062D60((s32)(D_800CDC64 - 0x10), SCRATCHPAD_ADDR(0xC), 0, (s32)s);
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
    Obj *p = func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)SCRATCHPAD_ADDR(0xC));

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
        strncpy(r + 0x38, MODEL_NAME(*(char **)(e + 0x64)), 8);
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
    func_80064EBC((void *)SCRATCHPAD_ADDR(0xC), (void *)SCRATCHPAD_ADDR(0x28), SCRIPT_ARG(2));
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
    func_800626B0((void *)SCRATCHPAD_ADDR(0xC), a->unk78, SCRIPT_ARG(1), SCRIPT_ARG(2));
}

void func_800653E8(Game6C *a)
{
    u8 *r;

    if (a == 0)
    {
        a = D_800CDC6C;
    }
    r = func_8006276C((void *)SCRATCHPAD_ADDR(0xC), a->unk78, SCRIPT_ARG(1));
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
    r = func_8006276C((void *)SCRATCHPAD_ADDR(0xC), a->unk78, SCRIPT_ARG(1));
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
    r = func_8006276C((void *)SCRATCHPAD_ADDR(0xC), a->unk78, SCRIPT_ARG(1));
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
    Obj *p = func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)SCRATCHPAD_ADDR(0xC));

    if (p != 0)
    {
        (*(u16 *)((u8 *)p + 0x32))++;
    }
    return 2;
}

s32 func_80065A68(void)
{
    Obj *p = func_80062F0C(*(s32 *)(D_800CDC64 - 0x10), (void *)SCRATCHPAD_ADDR(0xC));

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
        if (a != 0 && *(s16 *)(p + 0x470) == 0 && strcmp((char *)(a + 0x1C), (char *)SCRATCHPAD_ADDR(0xC)) == 0)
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
                r = (u8 *)func_80062D60((s32)p, SCRATCHPAD_ADDR(0x28), (s32)D_800CD008, 0);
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
    s32 a = (s32)func_80062294((void *)SCRATCHPAD_ADDR(0xC));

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
    script->result = func_8006665C((void *)SCRATCHPAD_ADDR(0xC), SCRIPT_ARG(1), D_800CDC64 - 0x10, (void *)SCRATCHPAD_ADDR(0x44));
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
    p->x0 = SCREEN_LEFT;
    p->y0 = 0;
    p->x1 = SCREEN_RIGHT;
    p->y1 = 0;
    p->x2 = SCREEN_LEFT;
    p->y2 = 0x100;
    p->x3 = SCREEN_RIGHT;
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
    if (strcmp((char *)SCRATCHPAD_ADDR(0xC), D_800CD028) == 0)
    {
        *(u8 **)(D_800CDC64 + 0x94) = 0;
    }
    else
    {
        b = func_8003DEC4((s32)SCRATCHPAD_ADDR(0xC));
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
    if (*(u8 *)SCRATCHPAD_ADDR(0xC) != 0)
    {
        name = (char *)SCRATCHPAD_ADDR(0xC);
    }
    r = func_80062114(name, (char *)SCRATCHPAD_ADDR(0x28));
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
    if (*(u8 *)SCRATCHPAD_ADDR(0xC) != 0)
    {
        name = (char *)SCRATCHPAD_ADDR(0xC);
    }
    r = func_80061FF8(name, (char *)SCRATCHPAD_ADDR(0x28));
    if (r != 0)
    {
        func_80061F18(r);
    }
    return 2;
}

s32 func_80066BF8(void)
{
    script->result = (s32)func_80062F9C((void *)SCRATCHPAD_ADDR(0xC));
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

extern s32 D_800CDD94;
extern s32 D_800CDEEC;

/* Fills in one tile of the backdrop, a half transparent textured polygon of 64 x 32: `column` (0 to 96) and `row` (0 to 224)
   say where its picture is in video memory, x and y where it goes on the screen. */
__inline__ void func_80066D34(POLY_FT4 *tile, s32 column, s32 row, s32 x, s32 y)
{
    s32 u = (column & 32) << 1;

    WORD(tile->u0) = u | row << 8 | D_800CDD94;
    WORD(tile->u1) = (u ? 127 : 64) | row << 8 | getTPage(1, 1, column + 512 & 0x3C0, 0) << 16;
    WORD(tile->u2) = u | (row == 224 ? 255 << 8 : (row + 32) << 8);
    WORD(tile->u3) = (u ? 127 : 64) | (row == 224 ? 255 << 8 : (row + 32) << 8);
    WORD(tile->r0) = D_800CDEEC;
    WORD(tile->x0) = (x & 0xFFFF) | y << 16;
    WORD(tile->x1) = (x + 64 & 0xFFFF) | y << 16;
    WORD(tile->x2) = (x & 0xFFFF) | (y + 32) << 16;
    WORD(tile->x3) = (x + 64 & 0xFFFF) | (y + 32) << 16;
}

extern s32 D_800CD02C;
extern s32 D_800CDEEC;

/* Draws the picture behind the level as 9 rows of 9 tiles, scrolled by x and y; the picture is a table of 6 rows of 16 tiles.
   Not under water, and not with the picture "BLACK". */
void func_80066E14(u_long *ordering_table, s32 buffer, s32 x, s32 y)
{
    s32 row, place, brightness;
    u_long *far_end;
#ifdef PLATFORM_PC
    static s32 lastFrame, lastX, lastY;
    s32 frame = GAME->frames;
    s32 dx = 0;
    s32 dy = 0;
    s32 more = psx_tween_enabled() ? 0x40 : 0; /* what the picture halfway from the last step shows at the edges */

    if (frame == lastFrame + 1)
    {
        dx = ((x - lastX + 0x200) & 0x3FF) - 0x200; /* 16 tiles go around */
        dy = y - lastY;
    }
    lastFrame = frame;
    lastX = x;
    lastY = y;
#endif

    if (strcmp(D_800BFB2C[D_800CD02C], D_800CD034) != 0 && GAME->player->surface_height >= GAME->camera->position.vy)
    {
        far_end = ((u_long *)D_800CDCC4) + 2016;
        brightness = GAME->backdrop_brightness;
        D_800CDEEC = 44 << 24 | brightness << 16 | brightness << 8 | brightness;
#ifdef PLATFORM_PC
        for (row = more != 0 ? -1 : 0; row < (more != 0 ? 10 : 9); row++)
#else
        for (row = 0; row < 9; row++)
#endif
        {
            s32 number = row + (y >> 5);
            u8(*tiles)[16] = ((u8(*)[6][16])D_800C09AC)[D_800CD02C];
            u8 *line;
            s32 column, top, lower;

            if (number < 3)
            {
                line = tiles[0];
            }
            else if ((lower = number - 3) < 6)
            {
                line = tiles[lower];
            }
            else
            {
                line = tiles[5];
            }
            top = row * 32 - (y & 31);
            column = (x >> 6) + GAME->backdrop_column & 15;
#ifdef PLATFORM_PC
            /* Hor+: more tiles at each side */
            place = -((pc_side + more + 0x3F) >> 6);
            column = (column + place) & 15;
            for (; place * 64 - (x & 63) < SCREEN_RIGHT + more; place++, column = column + 1 & 15)
#else
            for (place = 0; place < 9; place++, column = column + 1 & 15)
#endif
            {
                POLY_FT4 *tile = (POLY_FT4 *)D_800CDD98;

                setPolyFT4((POLY_FT4 *)D_800CDD98);
                D_800CDD98 += sizeof(POLY_FT4);
                func_80066D34(tile, (line[column] & 3) << 5, (line[column] >> 2) << 5, place * 64 - (x & 63), top);
#ifdef PLATFORM_PC
                psx_tween_moved(&tile->x0, 4, 8, -dx, -dy);
#endif
                addPrim(far_end + line[column], tile);
            }
        }
    }
}
void func_800670F0(s32 a, LoadReq *b, LoadDone *c)
{
    s32 v = b->state;
    s32 off = b->offset;

    D_800CD030 = 0;
    if (v < 0)
    {
        func_8003C8CC(D_800CCE08 REG_ARG_NEXT(b));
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

/* Initialised data (.data) of this file. */

s32 func_8003C388(void);
s32 func_8003CCA4(void);
s32 func_8003CD00(void);
s32 func_8003CD20(void);
s32 func_8003CD78(void);
s32 func_8003CDC4(void);
s32 func_8003CDE8(void);
s32 func_8003CE28(void);
s32 func_8003CE80(void);
s32 func_8003CEC0(void);
s32 func_8003CF2C(void);
s32 func_8003CF70(void);
s32 func_8003CFB4(void);
s32 func_8003CFFC(void);
s32 func_8003D044(void);
s32 func_8003D090(void);
s32 func_8003D0DC(void);
s32 func_8003D124(void);
s32 func_8003D16C(void);
s32 func_8003D1FC(void);
s32 func_8003D3C0(void);
s32 func_8003D4BC(void);
s32 func_8003D4C4(void);
s32 func_8003ED40(void);
s32 func_800400C0(void);
s32 func_80040CAC(void);
s32 func_8004D560(void);
s32 func_80050AEC(void);
s32 func_80052980(void);
s32 func_80052CA4(void);
s32 func_80053188(void);
s32 func_80053190(void);
s32 func_80053230(void);
s32 func_800532FC(void);
s32 func_80053334(void);
s32 func_80053370(void);
s32 func_800533A8(void);
s32 func_800533E0(void);
s32 func_80053418(void);
s32 func_80053450(void);
s32 func_80053490(void);
s32 func_800534CC(void);
s32 func_8005350C(void);
s32 func_800535EC(void);
s32 func_800535F4(void);
s32 func_80054998(void);
s32 func_800549A0(void);
s32 func_800549E0(void);
s32 func_800549E8(void);
s32 func_800549F0(void);
s32 func_80055878(void);
s32 func_80055970(void);
s32 func_800559F4(void);
s32 func_800559FC(void);
s32 func_80055A04(void);
s32 func_80055A0C(void);
s32 func_80055A14(void);
s32 func_80055A1C(void);
s32 func_80055A24(void);
s32 func_80055A2C(void);
s32 func_80055A34(void);
s32 func_80055BD4(void);
s32 func_80055C40(void);
s32 func_80055C60(void);
s32 func_80055CB0(void);
s32 func_80055D58(void);
s32 func_800576C4(void);
s32 func_800576DC(void);
s32 func_800579AC(void);
s32 func_800579BC(void);
s32 func_8005800C(void);
s32 func_800588EC(void);
s32 func_80058944(void);
s32 func_8005899C(void);
s32 func_800589A4(void);
s32 func_800589AC(void);
s32 func_800589B4(void);
s32 func_800589BC(void);
s32 func_800589C4(void);
s32 func_8005D530(void);
s32 func_8005D564(void);
s32 func_8005D578(void);
s32 func_8005D598(void);
s32 func_8005D5C8(void);
s32 func_8005D614(void);
s32 func_8005D61C(void);
s32 func_8005D624(void);
s32 func_8005D62C(void);
s32 func_8005D634(void);
s32 func_8005D6A0(void);
s32 func_8005D714(void);
s32 func_8005D780(void);
s32 func_8005D8A4(void);
s32 func_8005D930(void);
s32 func_8005D998(void);
s32 func_8005DA00(void);
s32 func_8005DBEC(void);
s32 func_8005DC28(void);
s32 func_8005DCA0(void);
s32 func_8005DD0C(void);
s32 func_8005DD34(void);
s32 func_8005DD54(void);
s32 func_8005DD74(void);
s32 func_8005DD94(void);
s32 func_8005DF08(void);
s32 func_8005DF2C(void);
s32 func_8005DF4C(void);
s32 func_8005DF94(void);
s32 func_8005DFE8(void);
s32 func_8005E018(void);
s32 func_8005E0B0(void);
s32 func_8005E0D0(void);
s32 func_8005E0F0(void);
s32 func_8005E110(void);
s32 func_8005E130(void);
s32 func_8005E154(void);
s32 func_8005E19C(void);
s32 func_8005E1C4(void);
s32 func_8005E1E8(void);
s32 func_8005E230(void);
s32 func_8005E258(void);
s32 func_8005E2C4(void);
s32 func_8005E348(void);
s32 func_8005E368(void);
s32 func_8005E3F8(void);
s32 func_8005E454(void);
s32 func_8005E4E4(void);
s32 func_8005E51C(void);
s32 func_8005E548(void);
s32 func_8005E578(void);
s32 func_8005E5DC(void);
s32 func_8005E648(void);
s32 func_8005E694(void);
s32 func_8005E6E0(void);
s32 func_8005E72C(void);
s32 func_8005E778(void);
s32 func_8005E800(void);
s32 func_8005EB84(void);
s32 func_8005EC08(void);
s32 func_8005EC9C(void);
s32 func_8005EDF0(void);
s32 func_8005F074(void);
s32 func_8005F16C(void);
s32 func_8005F1D0(void);
s32 func_8005F1FC(void);
s32 func_8005F388(void);
s32 func_8005F3BC(void);
s32 func_8005F3F4(void);
s32 func_8005F440(void);
s32 func_8005F600(void);
s32 func_8005F854(void);
s32 func_8005F8A0(void);
s32 func_8005F8C8(void);
s32 func_8005F8F0(void);
s32 func_8005F918(void);
s32 func_8005F940(void);
s32 func_8005F97C(void);
s32 func_8005F990(void);
s32 func_8005F9DC(void);
s32 func_8005FB08(void);
s32 func_8005FB30(void);
s32 func_8005FC64(void);
s32 func_8005FCD0(void);
s32 func_8005FD60(void);
s32 func_8005FD68(void);
s32 func_8005FD78(void);
s32 func_8005FDA8(void);
s32 func_8005FDE0(void);
s32 func_8005FE3C(void);
s32 func_8005FEA8(void);
s32 func_8005FF14(void);
s32 func_8005FF80(void);
s32 func_8005FFEC(void);
s32 func_80060078(void);
s32 func_800600CC(void);
s32 func_8006015C(void);
s32 func_800601B4(void);
s32 func_800601E8(void);
s32 func_80060230(void);
s32 func_800603EC(void);
s32 func_8006043C(void);
s32 func_800604C0(void);
s32 func_8006054C(void);
s32 func_80060580(void);
s32 func_800605F8(void);
s32 func_80060638(void);
s32 func_80060664(void);
s32 func_80060684(void);
s32 func_800606B4(void);
s32 func_800606D4(void);
s32 func_8006070C(void);
s32 func_80060738(void);
s32 func_8006075C(void);
s32 func_800607A4(void);
s32 func_800607EC(void);
s32 func_80060834(void);
s32 func_80060860(void);
s32 func_80060884(void);
s32 func_800608A0(void);
s32 func_800608D4(void);
s32 func_80060908(void);
s32 func_80060934(void);
s32 func_80060960(void);
s32 func_8006098C(void);
s32 func_800609C0(void);
s32 func_800609EC(void);
s32 func_80060A28(void);
s32 func_80060AB8(void);
s32 func_80060AC0(void);
s32 func_80060AC8(void);
s32 func_80060AD0(void);
s32 func_80060AD8(void);
s32 func_80060AE0(void);
s32 func_80060AE8(void);
s32 func_80060B2C(void);
s32 func_80060C6C(void);
s32 func_80060CC8(void);
s32 func_80060D30(void);
s32 func_80060D70(void);
s32 func_80060D90(void);
s32 func_80060DD8(void);
s32 func_80060EBC(void);
s32 func_80060F48(void);
s32 func_8006732C(void);
s32 func_80067408(void);
s32 func_80067458(void);
s32 func_80067504(void);
s32 func_8006C9FC(void);
s32 func_8006CA28(void);
s32 func_8006CA4C(void);
s32 func_8006CB70(void);
s32 func_8006F540(void);
s32 func_8006F574(void);
s32 func_8006F66C(void);
s32 func_8006F684(void);
s32 func_8006F6B0(void);
s32 func_8006F6E4(void);
s32 func_8006F708(void);
s32 func_8006F72C(void);
s32 func_8006F74C(void);
s32 func_8006F76C(void);
s32 func_8006F790(void);
s32 func_8006F7B4(void);
s32 func_8006F804(void);
s32 func_8006F854(void);
s32 func_8006F874(void);
s32 func_8006F894(void);
s32 func_8006F8B8(void);
s32 func_8006F904(void);
s32 func_8006F924(void);
s32 func_8006F944(void);
s32 func_8006F94C(void);
s32 func_8006F96C(void);
s32 func_8006F98C(void);
s32 func_8006F9D4(void);
s32 func_8006F9DC(void);
s32 func_8006F9E4(void);
s32 func_8006F9EC(void);
s32 func_8006FA14(void);
s32 func_8006FA1C(void);
s32 func_8006FA24(void);
s32 func_8006FA2C(void);
s32 func_8006FA64(void);
s32 func_8006FA94(void);
s32 func_8006FAC8(void);
s32 func_8006FAFC(void);
s32 func_8006FB2C(void);
s32 func_8006FB34(void);
s32 func_8006FB68(void);
s32 func_8006FB9C(void);
s32 func_8006FBCC(void);
s32 func_8006FBFC(void);
s32 func_8006FC30(void);
s32 func_8006FC88(void);
s32 func_8006FCB8(void);
s32 func_8006FCE8(void);
s32 func_8006FD18(void);
s32 func_8006FD48(void);
s32 func_8006FD78(void);
s32 func_8006FD80(void);
s32 func_8006FD88(void);
s32 func_8006FDC0(void);
s32 func_8006FDF8(void);
s32 func_8006FE00(void);
s32 func_8006FE08(void);
s32 func_8006FE40(void);
s32 func_8006FE48(void);
s32 func_8006FE50(void);
s32 func_8006FE58(void);
s32 func_8006FE60(void);
s32 func_8006FE9C(void);
s32 func_8006FED8(void);
s32 func_8006FEE0(void);
s32 func_8006FEE8(void);
s32 func_8006FEF0(void);
s32 func_8006FEF8(void);
s32 func_8006FF34(void);
s32 func_8006FF70(void);
s32 func_8006FFB4(void);
s32 func_8007001C(void);
s32 func_80070058(void);
s32 func_80070094(void);
s32 func_800700D0(void);
s32 func_800700D8(void);
s32 func_800700E0(void);
s32 func_80070148(void);
s32 func_80070150(void);
s32 func_80070158(void);
s32 func_80070160(void);
s32 func_80070168(void);
s32 func_80070170(void);
s32 func_80070178(void);
s32 func_80070180(void);
s32 func_80070188(void);
s32 func_80070190(void);
s32 func_80070198(void);
s32 func_800701A0(void);
s32 func_800701A8(void);
s32 func_800701B0(void);
s32 func_800701C8(void);
s32 func_80070204(void);
s32 func_80070240(void);
s32 func_80070284(void);
s32 func_800702EC(void);
s32 func_80070328(void);
s32 func_80070364(void);
s32 func_8007036C(void);
s32 func_80070374(void);
s32 func_8007037C(void);
s32 func_80070384(void);
s32 func_8007038C(void);
s32 func_80070394(void);
s32 func_8007039C(void);
s32 func_800703A4(void);
s32 func_800703AC(void);
s32 func_80070408(void);
s32 func_80070464(void);
s32 func_800704EC(void);
s32 func_8007054C(void);
s32 func_80070554(void);
s32 func_800705B0(void);
s32 func_8007060C(void);
s32 func_80070668(void);
s32 func_800706AC(void);
s32 func_80070708(void);
s32 func_80070764(void);
s32 func_8007076C(void);
s32 func_80070774(void);
s32 func_8007077C(void);
s32 func_80070784(void);
s32 func_8007078C(void);
s32 func_80070794(void);
s32 func_8007079C(void);
s32 func_800707A4(void);
s32 func_800707AC(void);
s32 func_800707B4(void);
s32 func_800707BC(void);
s32 func_800707C4(void);
s32 func_80070840(void);
s32 func_80070848(void);
s32 func_80070850(void);
s32 func_80070858(void);
s32 func_80070860(void);
s32 func_80070868(void);
s32 func_80070870(void);
s32 func_80070878(void);
s32 func_800708D8(void);
s32 func_800708E0(void);
s32 func_800708E8(void);
s32 func_800708F0(void);
s32 func_800708F8(void);
s32 func_80070900(void);
s32 func_80070908(void);
s32 func_80070910(void);
s32 func_80070918(void);
s32 func_80070920(void);
s32 func_80070928(void);
s32 func_80070930(void);
s32 func_80070938(void);
s32 func_80070940(void);
s32 func_80070948(void);
s32 func_80070950(void);
s32 func_80070978(void);
s32 func_80070980(void);
s32 func_80070988(void);
s32 func_80070990(void);
s32 func_80070998(void);
s32 func_800709A0(void);
s32 func_800709A8(void);
s32 func_800709B0(void);
s32 func_800709E4(void);
s32 func_80070A18(void);
s32 func_80070A20(void);
s32 func_80070A48(void);
s32 func_80070A50(void);
s32 func_80070A58(void);
s32 func_80070A60(void);
s32 func_80070A68(void);
s32 func_80070A70(void);
s32 func_80070AAC(void);
s32 func_80070ACC(void);
s32 func_80070AE4(void);
s32 func_80070AFC(void);
s32 func_80070B14(void);
s32 func_80070B44(void);
s32 func_80076CBC(void);
s32 func_80077810(void);
s32 func_800778C8(void);
s32 func_80077E70(void);
s32 func_80078C70(void);
s32 func_80078CA4(void);
s32 func_80078CDC(void);
s32 func_80078D1C(void);
s32 func_80078D64(void);
s32 func_80078DA8(void);
s32 func_80078DD8(void);
s32 func_80078E14(void);
s32 func_80078E5C(void);
s32 func_80078E84(void);
s32 func_80078EB0(void);
s32 func_80078EE0(void);
s32 func_80078F2C(void);
s32 func_80078F58(void);
s32 func_80078FD4(void);
s32 func_80079138(void);
s32 func_80079158(void);
s32 func_80079184(void);
s32 func_800791C0(void);
s32 func_80079208(void);
s32 func_8007924C(void);
s32 func_80079270(void);
s32 func_80079294(void);
s32 func_800792B8(void);
s32 func_800792D8(void);
s32 func_800792F8(void);
s32 func_80079328(void);
s32 func_80079538(void);
s32 func_80079560(void);
s32 func_80079810(void);
s32 func_80079834(void);
s32 func_80079858(void);
s32 func_8007987C(void);
s32 func_8007A008(void);
s32 func_8007B2E8(void);
s32 func_8007B9D4(void);
s32 func_8007B9F8(void);
s32 func_8007BA30(void);
s32 func_8007BA74(void);
s32 func_8007BAB8(void);
s32 func_8007BAFC(void);
s32 func_8007BB40(void);
s32 func_8007BB84(void);
s32 func_8007BBC8(void);
s32 func_8007BC30(void);
s32 func_8007BC74(void);
s32 func_8007BCB8(void);
s32 func_8007BCFC(void);
s32 func_8007BD40(void);
s32 func_8007BDF8(void);
s32 func_8007BEA0(void);
s32 func_8007C0B0(void);
s32 func_8007C130(void);
s32 func_8007C16C(void);
s32 func_8007C210(void);
s32 func_8007C2B4(void);
s32 func_8007C4F8(void);
s32 func_8007C52C(void);
s32 func_8007C560(void);
s32 func_8007C594(void);
s32 func_8007C5C8(void);
s32 func_8007C644(void);
s32 func_8007C6BC(void);
s32 func_8007C6E8(void);
s32 func_8007C6F0(void);
s32 func_8007C6F8(void);
s32 func_8007C718(void);
s32 func_8007C800(void);
s32 func_8007C968(void);
s32 func_8007CA34(void);
s32 func_8007CA90(void);
s32 func_8007CAF4(void);
s32 func_8007CB48(void);
s32 func_80080F54(void);
s32 func_80080FB0(void);
s32 func_80080FF8(void);
s32 func_800810AC(void);
s32 func_800810F4(void);
s32 func_80081678(void);
s32 func_80081CF0(void);
s32 func_80081E8C(void);
s32 func_80081EDC(void);
s32 func_8008200C(void);
s32 func_800821B0(void);
s32 func_800824A4(void);
s32 func_80082698(void);
s32 func_80082728(void);
s32 func_80082A08(void);
s32 func_80082A10(void);
s32 func_80082BCC(void);
s32 func_80082EC0(void);
s32 func_80082F64(void);
s32 func_80082FC8(void);
s32 func_80082FD0(void);
s32 func_80083000(void);
s32 func_8008361C(void);
s32 func_800853B4(void);
s32 func_8008541C(void);
s32 func_8008545C(void);
s32 func_80085498(void);
s32 func_800854E4(void);
s32 func_80085514(void);
s32 func_80085CE4(void);
s32 func_80085E34(void);
s32 func_80086474(void);
s32 func_8008674C(void);
s32 func_80086A70(void);
s32 func_80086F54(void);
s32 func_800872C4(void);
s32 func_800872F0(void);
s32 func_80087320(void);
s32 func_80087360(void);
s32 func_800873D8(void);
s32 func_800874DC(void);
s32 func_80087DBC(void);
s32 func_80089640(void);
s32 func_8008968C(void);
s32 func_8008977C(void);
s32 func_800897A4(void);
s32 func_800897CC(void);
s32 func_80089808(void);
s32 func_80089844(void);
s32 func_8008992C(void);
s32 func_80089984(void);
s32 func_800899C0(void);
s32 func_800899FC(void);
s32 func_80089A28(void);
s32 func_80089A5C(void);
s32 func_80089ACC(void);
s32 func_8008A138(void);
s32 func_8008A268(void);
s32 func_8008A290(void);
s32 func_8008A2D0(void);
s32 func_8008A360(void);
s32 func_8008A388(void);
s32 func_8008B27C(void);
s32 func_8008B3D8(void);
s32 func_8008B404(void);
s32 func_8008B684(void);
s32 func_8008BA34(void);
s32 func_80092D44(void);
s32 func_80093AD0(void);
s32 func_80093B10(void);
s32 func_80093B28(void);
s32 func_80093BAC(void);
s32 func_80093C10(void);
s32 func_80093C38(void);
s32 func_80093FF8(void);
s32 func_800941AC(void);
s32 func_80094430(void);
s32 func_800944B8(void);
s32 func_8009465C(void);
s32 func_8009497C(void);
s32 func_800949C0(void);
s32 func_80094EA8(void);
s32 func_80094F4C(void);
s32 func_800957BC(void);
s32 func_80095800(void);
s32 func_80095830(void);
s32 func_80095888(void);
s32 func_800958B8(void);
s32 func_80095930(void);
s32 func_800959F4(void);
s32 func_80095A88(void);
s32 func_80095B34(void);
s32 func_80095C48(void);
s32 func_800961DC(void);
s32 func_800962AC(void);
s32 func_800966DC(void);
s32 func_800969EC(void);
s32 func_8009858C(void);
s32 func_80098784(void);
s32 func_800987AC(void);
s32 func_800991C0(void);
s32 func_800995C4(void);
s32 func_80099640(void);
s32 func_80099F84(void);
s32 func_80099FAC(void);
s32 func_8009A0D0(void);
s32 func_8009A2D4(void);
s32 func_8009A3B0(void);
s32 func_8009A430(void);
s32 func_8009B274(void);
s32 func_800A515C(void);
s32 func_800A53D0(void);
s32 func_800A54D0(void);
s32 func_800A65D8(void);

s32 (*D_800BFEA4[706])(void) = {func_800656B4,
                                func_8006568C,
                                func_8003D1FC,
                                func_8003D16C,
                                func_8003D124,
                                func_8003D0DC,
                                func_8003CF70,
                                func_8003CE80,
                                func_8003CE28,
                                func_800668AC,
                                func_80065660,
                                func_80065634,
                                func_80065608,
                                func_800655DC,
                                func_8008361C,
                                func_80092D44,
                                func_8005D998,
                                func_8005D714,
                                func_80080FB0,
                                func_800810F4,
                                func_800810AC,
                                func_80080F54,
                                func_80080FF8,
                                func_80081678,
                                func_80082728,
                                func_800824A4,
                                func_80082698,
                                func_800821B0,
                                func_80081CF0,
                                func_8008200C,
                                func_80081EDC,
                                func_80081E8C,
                                func_80066840,
                                func_800961DC,
                                func_800962AC,
                                func_800400C0,
                                func_80065CA0,
                                func_80065908,
                                func_8006597C,
                                func_80066A44,
                                func_80095B34,
                                func_8003D090,
                                func_8003D044,
                                func_8003CFFC,
                                func_8003CFB4,
                                func_8003CDC4,
                                func_8003CD78,
                                func_8003CF2C,
                                func_8007C594,
                                func_8007C52C,
                                func_8007C560,
                                func_8007C4F8,
                                func_800959F4,
                                func_80095A88,
                                func_80087320,
                                func_80082F64,
                                func_8003CDE8,
                                func_8003CD20,
                                func_8003CEC0,
                                func_8003D3C0,
                                func_8008B3D8,
                                func_80089ACC,
                                func_800958B8,
                                func_80095800,
                                func_800941AC,
                                func_80093BAC,
                                func_8008BA34,
                                func_80093FF8,
                                func_80095930,
                                func_80066078,
                                func_80066030,
                                func_8008674C,
                                func_800655B0,
                                func_80065584,
                                func_80065558,
                                func_8006552C,
                                func_80082EC0,
                                func_80066868,
                                func_80055C40,
                                func_80055BD4,
                                func_8007BDF8,
                                func_80066300,
                                func_80066004,
                                func_80086474,
                                func_80085E34,
                                func_80085CE4,
                                func_80050AEC,
                                func_80065EA8,
                                func_80065E14,
                                func_80065DB0,
                                func_80065D90,
                                func_80065D54,
                                func_800969EC,
                                func_8007BEA0,
                                func_80093B28,
                                func_80093AD0,
                                func_800944B8,
                                func_800949C0,
                                func_80093C38,
                                func_80093C10,
                                func_800958B8,
                                func_80095888,
                                func_80093B10,
                                func_80094430,
                                func_80064BC4,
                                func_80053334,
                                func_800532FC,
                                func_80064FEC,
                                func_80060F48,
                                func_80060EBC,
                                func_8006500C,
                                func_80064DE8,
                                func_8006054C,
                                func_80060AE8,
                                func_80060AC0,
                                func_80060AB8,
                                func_80060AD8,
                                func_80060AE0,
                                func_80060AC8,
                                func_80060AD0,
                                func_80060DD8,
                                func_80060D90,
                                func_800604C0,
                                func_8006043C,
                                func_800603EC,
                                func_80060230,
                                func_800601E8,
                                func_800601B4,
                                func_8006015C,
                                func_800600CC,
                                func_80060078,
                                func_8005FF80,
                                func_8005FF14,
                                func_8005FEA8,
                                func_8005FE3C,
                                func_8005FFEC,
                                func_8005FDE0,
                                func_8005FDA8,
                                func_8005FD78,
                                func_8005FD68,
                                func_8005FD60,
                                func_8005FCD0,
                                func_8005FC64,
                                func_8005FB30,
                                func_8005FB08,
                                func_8005F9DC,
                                func_8005F990,
                                func_8005F97C,
                                func_8005F918,
                                func_8005F8F0,
                                func_8005F8C8,
                                func_8005F8A0,
                                func_8005F854,
                                func_8007C6BC,
                                func_8007C644,
                                func_8005F600,
                                func_8005F440,
                                func_8005F3F4,
                                func_8005F3BC,
                                func_8005F388,
                                func_80064FB8,
                                func_8005F1FC,
                                func_8005F1D0,
                                func_8005F16C,
                                func_80060860,
                                func_80060834,
                                func_800607EC,
                                func_800607A4,
                                func_8006075C,
                                func_80040CAC,
                                func_80060738,
                                func_80060A28,
                                func_800609EC,
                                func_800609C0,
                                func_8006098C,
                                func_80060960,
                                func_80060934,
                                func_800608D4,
                                func_80060908,
                                func_800608A0,
                                func_80060884,
                                func_8005E72C,
                                func_8005E548,
                                func_8005E51C,
                                func_80060D70,
                                func_80060D30,
                                func_80060CC8,
                                func_80060C6C,
                                func_80060B2C,
                                func_8006070C,
                                func_800606D4,
                                func_800606B4,
                                func_80060684,
                                func_80060664,
                                func_80060638,
                                func_800605F8,
                                func_80060580,
                                func_8005F074,
                                func_8005EC9C,
                                func_8005EDF0,
                                func_8005EB84,
                                func_8005E800,
                                func_8005E778,
                                func_8005E6E0,
                                func_8005E694,
                                func_8005E648,
                                func_8005E548,
                                func_8005E51C,
                                func_8005E4E4,
                                func_8005E454,
                                func_8005E3F8,
                                func_8005E368,
                                func_8005E348,
                                func_8005E2C4,
                                func_8005E258,
                                func_8007B2E8,
                                func_8005E110,
                                func_8005E0F0,
                                func_8005E0D0,
                                func_8005E0B0,
                                func_8005E230,
                                func_8005E1E8,
                                func_8005E1C4,
                                func_8005E19C,
                                func_8005E154,
                                func_8005E130,
                                func_8005DD94,
                                func_8005E018,
                                func_8005DFE8,
                                func_8005DF94,
                                func_8005DF4C,
                                func_8005DF2C,
                                func_8005DF08,
                                func_8005DBEC,
                                func_8005DCA0,
                                func_8005DC28,
                                func_8005DD74,
                                func_8005DD54,
                                func_8005DD34,
                                func_8005DD0C,
                                func_8005D930,
                                func_8005D634,
                                func_8005D62C,
                                func_8005D624,
                                func_8005D61C,
                                func_8005D614,
                                func_8005D5C8,
                                func_8007A008,
                                func_8005D6A0,
                                func_8005DA00,
                                func_800708E8,
                                func_800708E0,
                                func_800708D8,
                                func_80070878,
                                func_80070870,
                                func_80070868,
                                func_80070860,
                                func_80070858,
                                func_80070850,
                                func_80070848,
                                func_80070840,
                                func_800707C4,
                                func_800707BC,
                                func_800707B4,
                                func_800707AC,
                                func_800707A4,
                                func_8007079C,
                                func_80070794,
                                func_8007078C,
                                func_80070784,
                                func_8007077C,
                                func_80070774,
                                func_8007076C,
                                func_80070764,
                                func_80070708,
                                func_800706AC,
                                func_80070668,
                                func_8007060C,
                                func_800705B0,
                                func_80070554,
                                func_8007054C,
                                func_800704EC,
                                func_80070464,
                                func_80070408,
                                func_800703AC,
                                func_80070978,
                                func_80070980,
                                func_80070988,
                                func_80070990,
                                func_80070998,
                                func_800709A0,
                                func_800709A8,
                                func_800709B0,
                                func_800709E4,
                                func_80070A18,
                                func_80070A48,
                                func_80070A50,
                                func_80070A58,
                                func_80070A60,
                                func_80070A68,
                                func_80070AE4,
                                func_80070AFC,
                                func_80070A70,
                                func_80070AAC,
                                func_80070ACC,
                                func_800703A4,
                                func_8007039C,
                                func_80070394,
                                func_8007038C,
                                func_80070948,
                                func_80070384,
                                func_80070940,
                                func_80070938,
                                func_8007037C,
                                func_80070930,
                                func_80070374,
                                func_8007036C,
                                func_80070364,
                                func_80070328,
                                func_800702EC,
                                func_80070284,
                                func_80070240,
                                func_80070204,
                                func_800701C8,
                                func_80070928,
                                func_80070920,
                                func_80070918,
                                func_80070910,
                                func_80070908,
                                func_80070900,
                                func_800708F8,
                                func_800708F0,
                                func_800701B0,
                                func_800701A8,
                                func_800701A0,
                                func_80070198,
                                func_80070190,
                                func_80070188,
                                func_80070180,
                                func_80070178,
                                func_80070170,
                                func_80070168,
                                func_80070160,
                                func_80070158,
                                func_80070150,
                                func_80070148,
                                func_800700E0,
                                func_800700D8,
                                func_800700D0,
                                func_80070094,
                                func_80070058,
                                func_8007001C,
                                func_8006FFB4,
                                func_8006FF70,
                                func_8006FF34,
                                func_8006FEF8,
                                func_8006FEF0,
                                func_8006FEE8,
                                func_8006FEE0,
                                func_8006FED8,
                                func_8006FE9C,
                                func_8006FE60,
                                func_8006FE58,
                                func_8006FE50,
                                func_8006FE48,
                                func_8006FE40,
                                func_8006FE08,
                                func_8006FE00,
                                func_8006FDF8,
                                func_8006FDC0,
                                func_8006FD88,
                                func_8006FD80,
                                func_8006FD78,
                                func_8006FD48,
                                func_8006FD18,
                                func_8006FCE8,
                                func_8006FCB8,
                                func_8006FC88,
                                func_8006FC30,
                                func_8006FBFC,
                                func_8006FBCC,
                                func_8006FB9C,
                                func_8006FB68,
                                func_8006FB34,
                                func_8006FB2C,
                                func_8006FAFC,
                                func_8006FAC8,
                                func_8006FA94,
                                func_8006FA64,
                                func_8006FA2C,
                                func_8006FA24,
                                func_8006FA1C,
                                func_8006FA14,
                                func_8006F9EC,
                                func_8006F9E4,
                                func_8006F9DC,
                                func_8006F9D4,
                                func_8006F98C,
                                func_8006F96C,
                                func_8006F94C,
                                func_8006F944,
                                func_8006F924,
                                func_8006F904,
                                func_8006F8B8,
                                func_8006F894,
                                func_8006F874,
                                func_8006F854,
                                func_8006F804,
                                func_8006F7B4,
                                func_8006F790,
                                func_8006F76C,
                                func_8006F74C,
                                func_8006F72C,
                                func_8006F708,
                                func_8006F6E4,
                                func_8006F6B0,
                                func_8006F684,
                                func_8006F66C,
                                func_80070B44,
                                func_80070A20,
                                func_80070B14,
                                func_80070950,
                                func_8005F940,
                                func_8003ED40,
                                func_800535F4,
                                func_8005350C,
                                func_800534CC,
                                func_80053490,
                                func_80053450,
                                func_80053418,
                                func_800533E0,
                                func_80053370,
                                func_800533A8,
                                func_80053370,
                                func_80064AA4,
                                func_8007CB48,
                                func_8007CAF4,
                                func_8007CA90,
                                func_8007CA34,
                                func_8007C968,
                                func_8007C800,
                                func_8007C718,
                                func_8007C6F8,
                                func_8007C6F0,
                                func_8007C6E8,
                                func_8007BAB8,
                                func_8007C5C8,
                                func_8007BB84,
                                func_8007BB40,
                                func_8007C2B4,
                                func_8007C210,
                                func_8007C16C,
                                func_8007C130,
                                func_8007C0B0,
                                func_8007BCFC,
                                func_8007BD40,
                                func_8007BCB8,
                                func_8007BC74,
                                func_8007BC30,
                                func_8007BBC8,
                                func_8007BAFC,
                                func_8007BA74,
                                func_8007BA30,
                                func_8007B9F8,
                                func_8007B9D4,
                                func_8008B404,
                                func_80066CA0,
                                func_80066C74,
                                func_80066C4C,
                                func_800A515C,
                                func_80065950,
                                func_800658C0,
                                func_80066C38,
                                func_800576C4,
                                func_800872F0,
                                func_80094EA8,
                                func_80095C48,
                                func_80066C30,
                                func_80066C20,
                                func_80066C28,
                                func_80066BF8,
                                func_80066B9C,
                                func_80066AF0,
                                func_8008A388,
                                func_80077E70,
                                func_800874DC,
                                func_80087360,
                                func_8003C388,
                                func_80067504,
                                func_80067458,
                                func_8006CB70,
                                func_800778C8,
                                func_80077810,
                                func_80079560,
                                func_80079538,
                                func_80085514,
                                func_8005800C,
                                func_800873D8,
                                func_80086F54,
                                func_800854E4,
                                func_80085498,
                                func_800668D8,
                                (s32(*)(void))func_80065DA8,
                                func_8009A430,
                                func_8009A3B0,
                                func_8009A2D4,
                                func_80099FAC,
                                func_80099F84,
                                func_800995C4,
                                func_800645C0,
                                func_8009B274,
                                func_800987AC,
                                func_80098784,
                                func_80078D1C,
                                func_8007987C,
                                func_80079858,
                                func_80079834,
                                func_80079810,
                                func_80079208,
                                func_800791C0,
                                func_80066228,
                                func_8005D780,
                                func_8005D598,
                                func_8005899C,
                                func_800589C4,
                                func_800589BC,
                                func_800589B4,
                                func_800589AC,
                                func_800589A4,
                                func_800966DC,
                                func_8004D560,
                                func_800A54D0,
                                func_800A53D0,
                                func_8003D4C4,
                                (s32(*)(void))func_8003D4BC,
                                (s32(*)(void))func_80065D98,
                                func_80066AD8,
                                func_80067408,
                                func_800A65D8,
                                func_8005EC08,
                                func_8006696C,
                                func_8009465C,
                                func_800579BC,
                                func_80054998,
                                func_80083000,
                                func_80082FD0,
                                func_80082FC8,
                                func_80082BCC,
                                func_80082A10,
                                func_80082A08,
                                func_80086A70,
                                func_800664A0,
                                func_800659D8,
                                func_80065864,
                                func_80066474,
                                func_80065F84,
                                func_80065EF8,
                                func_80094F4C,
                                func_80095830,
                                func_8009497C,
                                func_800957BC,
                                func_8008B684,
                                func_800872C4,
                                func_80053190,
                                func_80053188,
                                func_80055878,
                                func_800535EC,
                                func_80065E90,
                                (s32(*)(void))func_80065DA0,
                                func_80065D3C,
                                func_80065D14,
                                func_8006F574,
                                func_8006F540,
                                func_8006C9FC,
                                func_8008A2D0,
                                func_8008A360,
                                func_8008A290,
                                func_8008A268,
                                func_8008A138,
                                func_80089A5C,
                                func_80089984,
                                func_8008992C,
                                func_8008B27C,
                                func_80089844,
                                func_80089808,
                                func_800897CC,
                                func_800897A4,
                                func_8008977C,
                                func_8008968C,
                                func_800899C0,
                                func_80089A28,
                                func_80087DBC,
                                func_800899FC,
                                func_80089640,
                                func_8008541C,
                                func_8008545C,
                                func_800853B4,
                                func_80065CCC,
                                func_80065C74,
                                func_80065AC4,
                                func_800652AC,
                                func_800652FC,
                                func_80065258,
                                func_80065220,
                                func_800651F0,
                                func_8006CA4C,
                                func_8006CA28,
                                func_80065080,
                                func_80065A68,
                                func_80065A1C,
                                func_80053230,
                                func_800576DC,
                                func_8005E5DC,
                                func_8005E578,
                                func_800588EC,
                                func_80058944,
                                func_80055A2C,
                                func_80055A24,
                                func_80055A1C,
                                func_80055A14,
                                func_80055A0C,
                                func_80055A04,
                                func_800559FC,
                                func_800559F4,
                                func_80055A34,
                                func_80099640,
                                func_8009A0D0,
                                func_80078DA8,
                                func_80078D64,
                                func_80078CDC,
                                func_80078CA4,
                                func_80078DD8,
                                func_800792D8,
                                func_800792B8,
                                func_800792F8,
                                func_80078E5C,
                                func_80052980,
                                func_80078F2C,
                                func_80078F58,
                                func_80078FD4,
                                func_80078F58,
                                func_80078EE0,
                                func_80078EB0,
                                func_80078E84,
                                func_80079328,
                                func_80055D58,
                                func_800991C0,
                                func_8009858C,
                                func_80079294,
                                func_80079270,
                                func_8007924C,
                                func_80079184,
                                func_80079158,
                                func_80079138,
                                func_80076CBC,
                                func_8003CD00,
                                func_8003CCA4,
                                func_80078C70,
                                func_80078E14,
                                func_80064C60,
                                func_80064C3C,
                                func_80064AAC,
                                func_80064A58,
                                func_80064A0C,
                                func_800649D8,
                                func_8006498C,
                                func_8006495C,
                                func_80064938,
                                func_80064938,
                                func_80064914,
                                func_80064914,
                                func_800648F0,
                                func_800648F0,
                                func_80066514,
                                func_800647B8,
                                func_800643BC,
                                func_800647B0,
                                func_80064764,
                                (s32(*)(void))func_8006475C,
                                func_80064718,
                                func_800646C0,
                                func_80064694,
                                func_80064664,
                                func_800645E0,
                                func_800645A0,
                                func_8006447C,
                                func_8006445C,
                                func_800643E4,
                                func_800642FC,
                                (s32(*)(void))func_800642F4,
                                func_800642EC,
                                func_8006732C,
                                func_80055970,
                                func_800549A0,
                                func_80055CB0,
                                func_80055C60,
                                func_800549E8,
                                func_800549F0,
                                func_80052CA4,
                                func_8005D8A4,
                                func_800549E0,
                                func_800579AC,
                                func_8005D578,
                                func_8005D564,
                                func_8005D530,
                                0};
u8 D_800C09AC[768] = {
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x1D, 0x15,
    0x1E, 0xB,  0x1F, 0x1D, 0,    1,    2,    3,    0x15, 0x1E, 0x1D, 8,    9,    0xA,  0x16, 0x14, 0x1B, 0xF,  0x18,
    0x1A, 4,    5,    6,    7,    0x1C, 0x1B, 0x1A, 0xC,  0xD,  0xE,  0x1B, 0x1A, 0x17, 0x13, 0x14, 0x1C, 0x14, 0x14,
    0x1A, 0x1B, 0x14, 0x14, 0x1B, 0x10, 0x11, 0x12, 0x14, 0x14, 0x1C, 0x1B, 0x14, 0x14, 0x1B, 0x1C, 0x14, 0x14, 0x14,
    0x1A, 0x1C, 0x14, 0x1B, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14,
    0x14, 0x14, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1D,
    0xB,  0,    1,    2,    3,    0xB,  0x1D, 0xB,  8,    9,    0xA,  0xB,  0x1D, 0xB,  0xB,  0x1E, 0x1C, 4,    5,
    6,    7,    0x1E, 0x1C, 0xF,  0xC,  0xD,  0xE,  0x1C, 0x1E, 0xF,  0x1C, 0x15, 0x13, 0x1F, 0x1A, 0x13, 0x13, 0x13,
    0x13, 0x1F, 0x10, 0x11, 0x12, 0x1A, 0x13, 0x1F, 0x14, 0x19, 0x1A, 0x13, 0x13, 0x13, 0x13, 0x13, 0x1A, 0x13, 0x1A,
    0x13, 0x13, 0x13, 0x13, 0x13, 0x18, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13,
    0x13, 0x13, 0x13, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19,
    0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x12, 0,    1,    2,    3,    0x18, 0x18, 0x18, 0x1C, 8,    9,
    0xA,  0xB,  0x1C, 0x1A, 0x13, 0x1B, 4,    5,    6,    7,    0x1C, 0x10, 0x11, 0x1F, 0xC,  0xD,  0xE,  0xF,  0x1F,
    0x16, 0x1D, 0x1F, 0x1F, 0x1F, 0x1F, 0x17, 0x1D, 0x14, 0x15, 0x17, 0x1F, 0x1D, 0x1F, 0x1F, 0x17, 0x1F, 0x1F, 0x1F,
    0x17, 0x1F, 0x1D, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,
    0x1F, 0x1F, 0x1F, 0x1F, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16,
    0x16, 0xB,  8,    0x15, 9,    0x14, 0xD,  0,    1,    2,    8,    7,    9,    8,    0xD,  0x14, 0xA,  0xF,  0xC,
    0x10, 0x11, 3,    0x13, 4,    5,    6,    0xC,  3,    3,    3,    0xC,  3,    0xE,  3,    0x11, 3,    3,    3,
    3,    3,    3,    3,    0x11, 3,    0x10, 3,    0x12, 3,    3,    0x13, 3,    3,    0x12, 3,    3,    0x13, 3,
    3,    3,    0x13, 3,    3,    3,    3,    3,    3,    3,    3,    3,    3,    3,    3,    3,    3,    3,    3,
    3,    3,    3,    3,    3,    0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D, 0x1D,
    0x1D, 0x1D, 0x1D, 0x1C, 0,    1,    2,    0x1C, 0x1C, 0x19, 0x1C, 0x1D, 0x19, 0x1A, 0x1B, 0x19, 0x1C, 0x1C, 0x1C,
    0x1D, 4,    5,    6,    0x1D, 0xC,  0xD,  0xE,  0xF,  0x1D, 0x1E, 0x1F, 0x1D, 0x1D, 0x1D, 0x1D, 0x19, 8,    9,
    0xA,  0x1D, 0x10, 0x11, 0x12, 0x13, 0x1C, 0x1D, 0x1D, 0x1C, 0x19, 0x1C, 7,    3,    7,    0xB,  0xB,  3,    0x14,
    0x15, 0x16, 0x17, 3,    7,    0xB,  3,    7,    0xB,  0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18,
    0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12,
    0x12, 0x12, 0x12, 0x17, 0x1F, 0x12, 0x1D, 0x12, 0x12, 0,    1,    2,    3,    0x12, 0x1F, 0x13, 0x12, 0x1D, 0x1E,
    0x1E, 0x16, 0xC,  0xD,  0x12, 0x1E, 4,    5,    6,    7,    0x12, 0x12, 0x1E, 0x1F, 0x14, 0x15, 0x1D, 0x12, 0x10,
    0x11, 0xF,  0x12, 8,    9,    0xA,  0xB,  0x1D, 0x1F, 0x12, 0x12, 0x18, 0x19, 0x1A, 0xE,  0x1B, 0xE,  0xE,  0x1A,
    0xE,  0xE,  0xE,  0x1B, 0xE,  0x1A, 0xE,  0xE,  0x1B, 0xE,  0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C,
    0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0};
u16 D_800C0CAC[1024] = {
    0x0FFF, 0x0FAD, 0x0F8B, 0x0F71, 0x0F5B, 0x0F48, 0x0F37, 0x0F27, 0x0F18, 0x0F0A, 0x0EFC, 0x0EF0, 0x0EE4, 0x0ED8,
    0x0ECD, 0x0EC2, 0x0EB8, 0x0EAD, 0x0EA4, 0x0E9A, 0x0E91, 0x0E88, 0x0E7F, 0x0E76, 0x0E6E, 0x0E65, 0x0E5D, 0x0E55,
    0x0E4D, 0x0E45, 0x0E3E, 0x0E36, 0x0E2F, 0x0E28, 0x0E21, 0x0E1A, 0x0E13, 0x0E0C, 0x0E05, 0x0DFE, 0x0DF8, 0x0DF1,
    0x0DEB, 0x0DE4, 0x0DDE, 0x0DD8, 0x0DD1, 0x0DCB, 0x0DC5, 0x0DBF, 0x0DB9, 0x0DB3, 0x0DAE, 0x0DA8, 0x0DA2, 0x0D9C,
    0x0D97, 0x0D91, 0x0D8C, 0x0D86, 0x0D81, 0x0D7B, 0x0D76, 0x0D71, 0x0D6B, 0x0D66, 0x0D61, 0x0D5C, 0x0D57, 0x0D52,
    0x0D4D, 0x0D48, 0x0D43, 0x0D3E, 0x0D39, 0x0D34, 0x0D2F, 0x0D2A, 0x0D25, 0x0D20, 0x0D1C, 0x0D17, 0x0D12, 0x0D0E,
    0x0D09, 0x0D04, 0x0D00, 0x0CFB, 0x0CF6, 0x0CF2, 0x0CED, 0x0CE9, 0x0CE4, 0x0CE0, 0x0CDC, 0x0CD7, 0x0CD3, 0x0CCE,
    0x0CCA, 0x0CC6, 0x0CC2, 0x0CBD, 0x0CB9, 0x0CB5, 0x0CB1, 0x0CAC, 0x0CA8, 0x0CA4, 0x0CA0, 0x0C9C, 0x0C98, 0x0C93,
    0x0C8F, 0x0C8B, 0x0C87, 0x0C83, 0x0C7F, 0x0C7B, 0x0C77, 0x0C73, 0x0C6F, 0x0C6B, 0x0C67, 0x0C63, 0x0C5F, 0x0C5C,
    0x0C58, 0x0C54, 0x0C50, 0x0C4C, 0x0C48, 0x0C44, 0x0C41, 0x0C3D, 0x0C39, 0x0C35, 0x0C32, 0x0C2E, 0x0C2A, 0x0C26,
    0x0C23, 0x0C1F, 0x0C1B, 0x0C18, 0x0C14, 0x0C10, 0x0C0D, 0x0C09, 0x0C05, 0x0C02, 0x0BFE, 0x0BFA, 0x0BF7, 0x0BF3,
    0x0BF0, 0x0BEC, 0x0BE9, 0x0BE5, 0x0BE2, 0x0BDE, 0x0BDB, 0x0BD7, 0x0BD4, 0x0BD0, 0x0BCD, 0x0BC9, 0x0BC6, 0x0BC2,
    0x0BBF, 0x0BBB, 0x0BB8, 0x0BB4, 0x0BB1, 0x0BAE, 0x0BAA, 0x0BA7, 0x0BA3, 0x0BA0, 0x0B9D, 0x0B99, 0x0B96, 0x0B93,
    0x0B8F, 0x0B8C, 0x0B89, 0x0B85, 0x0B82, 0x0B7F, 0x0B7C, 0x0B78, 0x0B75, 0x0B72, 0x0B6E, 0x0B6B, 0x0B68, 0x0B65,
    0x0B61, 0x0B5E, 0x0B5B, 0x0B58, 0x0B55, 0x0B51, 0x0B4E, 0x0B4B, 0x0B48, 0x0B45, 0x0B41, 0x0B3E, 0x0B3B, 0x0B38,
    0x0B35, 0x0B32, 0x0B2E, 0x0B2B, 0x0B28, 0x0B25, 0x0B22, 0x0B1F, 0x0B1C, 0x0B19, 0x0B15, 0x0B12, 0x0B0F, 0x0B0C,
    0x0B09, 0x0B06, 0x0B03, 0x0B00, 0x0AFD, 0x0AFA, 0x0AF7, 0x0AF4, 0x0AF1, 0x0AED, 0x0AEA, 0x0AE7, 0x0AE4, 0x0AE1,
    0x0ADE, 0x0ADB, 0x0AD8, 0x0AD5, 0x0AD2, 0x0ACF, 0x0ACC, 0x0AC9, 0x0AC6, 0x0AC3, 0x0AC0, 0x0ABD, 0x0ABA, 0x0AB8,
    0x0AB5, 0x0AB2, 0x0AAF, 0x0AAC, 0x0AA9, 0x0AA6, 0x0AA3, 0x0AA0, 0x0A9D, 0x0A9A, 0x0A97, 0x0A94, 0x0A91, 0x0A8E,
    0x0A8C, 0x0A89, 0x0A86, 0x0A83, 0x0A80, 0x0A7D, 0x0A7A, 0x0A77, 0x0A74, 0x0A72, 0x0A6F, 0x0A6C, 0x0A69, 0x0A66,
    0x0A63, 0x0A60, 0x0A5D, 0x0A5B, 0x0A58, 0x0A55, 0x0A52, 0x0A4F, 0x0A4C, 0x0A4A, 0x0A47, 0x0A44, 0x0A41, 0x0A3E,
    0x0A3B, 0x0A39, 0x0A36, 0x0A33, 0x0A30, 0x0A2D, 0x0A2B, 0x0A28, 0x0A25, 0x0A22, 0x0A1F, 0x0A1D, 0x0A1A, 0x0A17,
    0x0A14, 0x0A12, 0x0A0F, 0x0A0C, 0x0A09, 0x0A06, 0x0A04, 0x0A01, 0x09FE, 0x09FB, 0x09F9, 0x09F6, 0x09F3, 0x09F0,
    0x09EE, 0x09EB, 0x09E8, 0x09E5, 0x09E3, 0x09E0, 0x09DD, 0x09DB, 0x09D8, 0x09D5, 0x09D2, 0x09D0, 0x09CD, 0x09CA,
    0x09C8, 0x09C5, 0x09C2, 0x09BF, 0x09BD, 0x09BA, 0x09B7, 0x09B5, 0x09B2, 0x09AF, 0x09AC, 0x09AA, 0x09A7, 0x09A4,
    0x09A2, 0x099F, 0x099C, 0x099A, 0x0997, 0x0994, 0x0992, 0x098F, 0x098C, 0x098A, 0x0987, 0x0984, 0x0982, 0x097F,
    0x097C, 0x097A, 0x0977, 0x0974, 0x0972, 0x096F, 0x096C, 0x096A, 0x0967, 0x0964, 0x0962, 0x095F, 0x095C, 0x095A,
    0x0957, 0x0955, 0x0952, 0x094F, 0x094D, 0x094A, 0x0947, 0x0945, 0x0942, 0x093F, 0x093D, 0x093A, 0x0938, 0x0935,
    0x0932, 0x0930, 0x092D, 0x092B, 0x0928, 0x0925, 0x0923, 0x0920, 0x091D, 0x091B, 0x0918, 0x0916, 0x0913, 0x0910,
    0x090E, 0x090B, 0x0909, 0x0906, 0x0903, 0x0901, 0x08FE, 0x08FC, 0x08F9, 0x08F6, 0x08F4, 0x08F1, 0x08EF, 0x08EC,
    0x08E9, 0x08E7, 0x08E4, 0x08E2, 0x08DF, 0x08DC, 0x08DA, 0x08D7, 0x08D5, 0x08D2, 0x08D0, 0x08CD, 0x08CA, 0x08C8,
    0x08C5, 0x08C3, 0x08C0, 0x08BE, 0x08BB, 0x08B8, 0x08B6, 0x08B3, 0x08B1, 0x08AE, 0x08AC, 0x08A9, 0x08A6, 0x08A4,
    0x08A1, 0x089F, 0x089C, 0x089A, 0x0897, 0x0894, 0x0892, 0x088F, 0x088D, 0x088A, 0x0888, 0x0885, 0x0882, 0x0880,
    0x087D, 0x087B, 0x0878, 0x0876, 0x0873, 0x0871, 0x086E, 0x086B, 0x0869, 0x0866, 0x0864, 0x0861, 0x085F, 0x085C,
    0x085A, 0x0857, 0x0854, 0x0852, 0x084F, 0x084D, 0x084A, 0x0848, 0x0845, 0x0843, 0x0840, 0x083D, 0x083B, 0x0838,
    0x0836, 0x0833, 0x0831, 0x082E, 0x082C, 0x0829, 0x0827, 0x0824, 0x0821, 0x081F, 0x081C, 0x081A, 0x0817, 0x0815,
    0x0812, 0x0810, 0x080D, 0x080A, 0x0808, 0x0805, 0x0803, 0x0800, 0x07FE, 0x07FB, 0x07F9, 0x07F6, 0x07F4, 0x07F1,
    0x07EE, 0x07EC, 0x07E9, 0x07E7, 0x07E4, 0x07E2, 0x07DF, 0x07DD, 0x07DA, 0x07D7, 0x07D5, 0x07D2, 0x07D0, 0x07CD,
    0x07CB, 0x07C8, 0x07C6, 0x07C3, 0x07C1, 0x07BE, 0x07BB, 0x07B9, 0x07B6, 0x07B4, 0x07B1, 0x07AF, 0x07AC, 0x07AA,
    0x07A7, 0x07A4, 0x07A2, 0x079F, 0x079D, 0x079A, 0x0798, 0x0795, 0x0793, 0x0790, 0x078D, 0x078B, 0x0788, 0x0786,
    0x0783, 0x0781, 0x077E, 0x077C, 0x0779, 0x0776, 0x0774, 0x0771, 0x076F, 0x076C, 0x076A, 0x0767, 0x0764, 0x0762,
    0x075F, 0x075D, 0x075A, 0x0758, 0x0755, 0x0752, 0x0750, 0x074D, 0x074B, 0x0748, 0x0746, 0x0743, 0x0740, 0x073E,
    0x073B, 0x0739, 0x0736, 0x0734, 0x0731, 0x072E, 0x072C, 0x0729, 0x0727, 0x0724, 0x0722, 0x071F, 0x071C, 0x071A,
    0x0717, 0x0715, 0x0712, 0x070F, 0x070D, 0x070A, 0x0708, 0x0705, 0x0702, 0x0700, 0x06FD, 0x06FB, 0x06F8, 0x06F5,
    0x06F3, 0x06F0, 0x06EE, 0x06EB, 0x06E8, 0x06E6, 0x06E3, 0x06E1, 0x06DE, 0x06DB, 0x06D9, 0x06D6, 0x06D3, 0x06D1,
    0x06CE, 0x06CC, 0x06C9, 0x06C6, 0x06C4, 0x06C1, 0x06BF, 0x06BC, 0x06B9, 0x06B7, 0x06B4, 0x06B1, 0x06AF, 0x06AC,
    0x06A9, 0x06A7, 0x06A4, 0x06A2, 0x069F, 0x069C, 0x069A, 0x0697, 0x0694, 0x0692, 0x068F, 0x068C, 0x068A, 0x0687,
    0x0684, 0x0682, 0x067F, 0x067C, 0x067A, 0x0677, 0x0674, 0x0672, 0x066F, 0x066C, 0x066A, 0x0667, 0x0664, 0x0662,
    0x065F, 0x065C, 0x065A, 0x0657, 0x0654, 0x0652, 0x064F, 0x064C, 0x0649, 0x0647, 0x0644, 0x0641, 0x063F, 0x063C,
    0x0639, 0x0636, 0x0634, 0x0631, 0x062E, 0x062C, 0x0629, 0x0626, 0x0623, 0x0621, 0x061E, 0x061B, 0x0619, 0x0616,
    0x0613, 0x0610, 0x060E, 0x060B, 0x0608, 0x0605, 0x0603, 0x0600, 0x05FD, 0x05FA, 0x05F8, 0x05F5, 0x05F2, 0x05EF,
    0x05EC, 0x05EA, 0x05E7, 0x05E4, 0x05E1, 0x05DF, 0x05DC, 0x05D9, 0x05D6, 0x05D3, 0x05D1, 0x05CE, 0x05CB, 0x05C8,
    0x05C5, 0x05C3, 0x05C0, 0x05BD, 0x05BA, 0x05B7, 0x05B4, 0x05B2, 0x05AF, 0x05AC, 0x05A9, 0x05A6, 0x05A3, 0x05A1,
    0x059E, 0x059B, 0x0598, 0x0595, 0x0592, 0x058F, 0x058C, 0x058A, 0x0587, 0x0584, 0x0581, 0x057E, 0x057B, 0x0578,
    0x0575, 0x0572, 0x0570, 0x056D, 0x056A, 0x0567, 0x0564, 0x0561, 0x055E, 0x055B, 0x0558, 0x0555, 0x0552, 0x054F,
    0x054C, 0x0549, 0x0546, 0x0544, 0x0541, 0x053E, 0x053B, 0x0538, 0x0535, 0x0532, 0x052F, 0x052C, 0x0529, 0x0526,
    0x0523, 0x0520, 0x051D, 0x051A, 0x0517, 0x0514, 0x0511, 0x050D, 0x050A, 0x0507, 0x0504, 0x0501, 0x04FE, 0x04FB,
    0x04F8, 0x04F5, 0x04F2, 0x04EF, 0x04EC, 0x04E9, 0x04E5, 0x04E2, 0x04DF, 0x04DC, 0x04D9, 0x04D6, 0x04D3, 0x04D0,
    0x04CC, 0x04C9, 0x04C6, 0x04C3, 0x04C0, 0x04BD, 0x04B9, 0x04B6, 0x04B3, 0x04B0, 0x04AD, 0x04A9, 0x04A6, 0x04A3,
    0x04A0, 0x049D, 0x0499, 0x0496, 0x0493, 0x0490, 0x048C, 0x0489, 0x0486, 0x0482, 0x047F, 0x047C, 0x0479, 0x0475,
    0x0472, 0x046F, 0x046B, 0x0468, 0x0465, 0x0461, 0x045E, 0x045B, 0x0457, 0x0454, 0x0450, 0x044D, 0x044A, 0x0446,
    0x0443, 0x043F, 0x043C, 0x0438, 0x0435, 0x0431, 0x042E, 0x042A, 0x0427, 0x0423, 0x0420, 0x041C, 0x0419, 0x0415,
    0x0412, 0x040E, 0x040B, 0x0407, 0x0404, 0x0400, 0x03FC, 0x03F9, 0x03F5, 0x03F1, 0x03EE, 0x03EA, 0x03E6, 0x03E3,
    0x03DF, 0x03DB, 0x03D8, 0x03D4, 0x03D0, 0x03CC, 0x03C9, 0x03C5, 0x03C1, 0x03BD, 0x03BA, 0x03B6, 0x03B2, 0x03AE,
    0x03AA, 0x03A6, 0x03A2, 0x039F, 0x039B, 0x0397, 0x0393, 0x038F, 0x038B, 0x0387, 0x0383, 0x037F, 0x037B, 0x0377,
    0x0373, 0x036F, 0x036B, 0x0366, 0x0362, 0x035E, 0x035A, 0x0356, 0x0352, 0x034D, 0x0349, 0x0345, 0x0341, 0x033C,
    0x0338, 0x0334, 0x0330, 0x032B, 0x0327, 0x0322, 0x031E, 0x031A, 0x0315, 0x0311, 0x030C, 0x0308, 0x0303, 0x02FE,
    0x02FA, 0x02F5, 0x02F0, 0x02EC, 0x02E7, 0x02E2, 0x02DE, 0x02D9, 0x02D4, 0x02CF, 0x02CA, 0x02C5, 0x02C0, 0x02BB,
    0x02B6, 0x02B1, 0x02AC, 0x02A7, 0x02A2, 0x029D, 0x0298, 0x0293, 0x028D, 0x0288, 0x0283, 0x027D, 0x0278, 0x0272,
    0x026D, 0x0267, 0x0262, 0x025C, 0x0256, 0x0250, 0x024B, 0x0245, 0x023F, 0x0239, 0x0233, 0x022D, 0x0226, 0x0220,
    0x021A, 0x0213, 0x020D, 0x0206, 0x0200, 0x01F9, 0x01F2, 0x01EB, 0x01E4, 0x01DD, 0x01D6, 0x01CF, 0x01C8, 0x01C0,
    0x01B9, 0x01B1, 0x01A9, 0x01A1, 0x0199, 0x0190, 0x0188, 0x017F, 0x0176, 0x016D, 0x0164, 0x015A, 0x0151, 0x0146,
    0x013C, 0x0131, 0x0126, 0x011A, 0x010E, 0x0102, 0x00F4, 0x00E6, 0x00D7, 0x00C7, 0x00B6, 0x00A3, 0x008D, 0x0073,
    0x0051, 0x0000};
