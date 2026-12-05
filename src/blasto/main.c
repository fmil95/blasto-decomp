/*
 * main.c: main loop, frame setup, loading screen and level/frontend start-up.
 */

#include "include_asm.h"
#include "main.h"

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_80037C1C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_80037CA4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_800380C8);

void func_800385A0(CdlFILE *fp, char *name)
{
    CdSearchFile(fp, name);
}

void func_800385C0(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_800385C8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_80038780);

void func_80038984(void)
{
    char buf[16];
    void *h;

    sprintf(buf, D_80034960, (VSync(-1) & 7) + 1);
    func_80037C1C(0x80, 0x5F, 0x40);
    h = func_80050E50(func_80052990(buf, D_800CCBD4));
    if (h != NULL)
    {
        func_8003E838(h);
        VSync(0);
        VSync(0);
        D_800CCC94 = 1;
    }
    func_80050E50(NULL);
}

void func_80038A18(void)
{
    Node *n;
    Node *next;
    s32 found;

    if (*(s32 *)((u8 *)D_800CDC9C + 0x2E4) != -1)
    {
        func_80051440(D_800CCBF4, 0x35A, D_8003496C);
        found = 0;
        for (n = D_800CDC6C; n != NULL; n = next)
        {
            next = n->next;
            if (n->id78 == *(s32 *)((u8 *)D_800CDC9C + 0x2E4) && *(s32 *)((u8 *)n + 0x84) > 0)
            {
                found = 1;
                func_8003A018(n);
            }
        }
        if (!found)
        {
            *(s32 *)((u8 *)D_800CDC9C + 0x2E4) = -1;
        }
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_80038ADC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_80038E14);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_80039E48);

void func_80039FA8(s32 id)
{
    Entry *e;

    for (e = D_800CDC9C->list; e != NULL; e = e->next)
    {
        if (e->ref[0] == id)
        {
            e->ref[0] = 0;
        }
        if (e->ref[1] == id)
        {
            e->ref[1] = 0;
        }
        if (e->ref[2] == id)
        {
            e->ref[2] = 0;
        }
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_8003A018);

Node *func_8003A424(s32 id)
{
    Node *n = D_800CDC6C;

    while (n != NULL)
    {
        if (n->id78 == id)
        {
            return n;
        }
        n = n->next;
    }
    return NULL;
}

Node *func_8003A460(char *name)
{
    Node *n;

    for (n = D_800CDC6C; n != NULL; n = n->next)
    {
        if (strcmp(D_800BFB50[n->id78], name) == 0)
        {
            return n;
        }
    }
    return NULL;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_8003A4E0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_8003A5F0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_8003AA70);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_8003AC8C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_8003AE68);

void func_8003B468(void)
{
    u32 cur = D_800CDE80;
    u32 prev = D_800CDC08;
    u32 diff = cur ^ prev;
    u32 pressed = diff & cur;
    u32 released = diff & prev;
    PadMap *m;

    if (pressed != 0)
    {
        func_8006371C(0, 0x10002, pressed);
    }
    if (released != 0)
    {
        func_8006371C(0, 0x10014, pressed);
    }
    if (pressed & 0xF000)
    {
        func_8006371C(0, 0x10003, pressed);
    }
    if (released & 0xF000)
    {
        func_8006371C(0, 0x10015, released);
    }
    if (D_800BFC50[0].mask != 0)
    {
        m = D_800BFC50;
        do
        {
            if (pressed & m->mask)
            {
                func_8006371C(0, m->code, pressed);
            }
            if (released & m->mask)
            {
                func_8006371C(0, m->code + 0x12, released);
            }
            m++;
        } while (m->mask != 0);
    }
}

void func_8003B598(void)
{
}

Node *func_8003B5A0(s32 id)
{
    Node *n = D_800CDC6C;

    while (n != NULL)
    {
        if (n->id7C == id)
        {
            return n;
        }
        n = n->next;
    }
    return NULL;
}

s32 func_8003B5DC(s32 id)
{
    Node *n;

    if (id == 0)
    {
        return 0;
    }
    if (id < 0)
    {
        for (n = D_800CDC6C; n != NULL; n = n->next)
        {
            if (n == (Node *)id)
            {
                return 1;
            }
        }
    }
    return func_8003B5A0(id) != NULL;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/main", func_8003B648);

void func_8003B798(void)
{
    D_800CDD9C = func_8003C79C(func_80079614(), 2);
    D_800CDE48 = func_8003C79C(func_80079770(), 1);
}
