/*
 * pathkern.c: loader for the MODULES\*.gp script modules.
 */

#include "include_asm.h"
#include "pathkern.h"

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800622F0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80062540);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800626B0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006276C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80062834);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80062C04);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80062DDC);

void func_80062E50(u8 *a0, s32 a1, ...)
{
    func_80062DDC(a0, a1, &a1 + 1);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80062E80);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80062F0C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80062F9C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006308C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800631AC);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80063440);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80063528);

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
            obj = (u8 *)func_80063440(a0, cur, 0, 0);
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006371C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80063754);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800639D8);

s32 func_800642EC(void)
{
    return 2;
}

void func_800642F4(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800642FC);

s32 func_800643BC(void)
{
    if (script->result == 0)
    {
        return -SCRIPT_ARG(0);
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800643E4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006445C);

s32 func_8006447C(void)
{
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80064484);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80064664);

s32 func_80064694(void)
{
    func_80062834((u8 *)script + 0x1C, SCRIPT_ARG(0), 0);
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800646C0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800647C0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006495C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80064C60);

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
            func_8004E24C(o, SCRIPT_ARG(1), SCRIPT_ARG(2), SCRIPT_ARG(3), SCRIPT_ARG(4), SCRIPT_ARG(5));
        *(s16 *)(o + 0x478) = 1;
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80064EBC);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_800652FC);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80065AC4);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80065DB0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066078);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066228);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066300);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006659C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006665C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_8006696C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066AF0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066B9C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066CA0);

void func_80066D08(void)
{
    D_800CDD94 = GetClut(0x300, 0) << 16;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066D34);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/pathkern", func_80066E14);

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
