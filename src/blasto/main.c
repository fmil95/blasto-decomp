/*
 * main.c: main loop, frame setup, loading screen and level/frontend start-up.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "main.h"

extern void func_8009B540(void);
extern char D_800CCC40[];
extern char D_800CCC48[];
extern void func_8003FBF8(u8 *e, s32 a);
extern Pool *D_800CCE04, *D_800CDC2C, *D_800CCFD4, *D_800CCFD8;
extern Pool *D_800CCFDC, *D_800CCFE0, *D_800CD220, *D_800CD224, *D_800CCC84;
extern Pool *D_800CCC80, *D_800CD2E4;
Pool *D_800CDE4C;
Pool *D_800CDF04;
Pool *D_800CDC94;
Pool *D_800CDD0C;

INCLUDE_ASM(BLASTO_ASM "/main", func_80037C1C);
INCLUDE_ASM(BLASTO_ASM "/main", func_80037CA4);
INCLUDE_ASM(BLASTO_ASM "/main", func_800380C8);

void func_800385A0(CdlFILE *fp, char *name)
{
    CdSearchFile(fp, name);
}

void func_800385C0(void)
{
}

INCLUDE_ASM(BLASTO_ASM "/main", func_800385C8);
INCLUDE_ASM(BLASTO_ASM "/main", func_80038780);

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

INCLUDE_ASM(BLASTO_ASM "/main", func_80038ADC);
INCLUDE_ASM(BLASTO_ASM "/main", func_80038E14);
void func_80039E48(void)
{
    u8 *e;
    u8 *next;
    Node *n;
    Node *nn;

    for (e = (u8 *)D_800CDC9C->list; e != NULL; e = next)
    {
        u8 *o = (u8 *)D_800CDC9C;

        next = *(u8 **)(e + 0x1C);
        if (e == *(u8 **)(o + 0x54) || e == *(u8 **)(o + 0x58) || e == *(u8 **)(*(u8 **)(o + 0x54) + 0x60))
        {
            continue;
        }
        if (strcmp(*(char **)(e + 0x64) + 0x1C, D_800CCC40) != 0 || *(s16 *)((u8 *)D_800CDC9C + 0x4E2) <= 0)
        {
            if (strcmp(*(char **)(e + 0x64) + 0x1C, D_800CCC48) == 0)
            {
                if (*(s16 *)((u8 *)D_800CDC9C + 0x4E2) > 0)
                {
                    continue;
                }
                *(s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x364) = 0;
                *(s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x35C) = 0;
            }
            if (*(s16 *)(e + 0x470) == 0)
            {
                func_8003FBF8(e, 0);
            }
        }
    }
    for (n = D_800CDC6C; n != NULL; n = nn)
    {
        nn = n->next;
        if (*(s32 *)((u8 *)n + 0x84) > 0)
        {
            func_8003A018(n);
        }
    }
}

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

INCLUDE_ASM(BLASTO_ASM "/main", func_8003A018);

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

INCLUDE_ASM(BLASTO_ASM "/main", func_8003A4E0);
INCLUDE_ASM(BLASTO_ASM "/main", func_8003A5F0);
INCLUDE_ASM(BLASTO_ASM "/main", func_8003AA70);
INCLUDE_ASM(BLASTO_ASM "/main", func_8003AC8C);
INCLUDE_ASM(BLASTO_ASM "/main", func_8003AE68);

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

void func_8003B648(void)
{
    char buf[64];

    func_8009B540();
    D_800CCE04 = func_8003C79C(0x90, 0xC);
    D_800CDC2C = func_8003C79C(0x60, 6);
    D_800CCE08 = (s32)func_8003C79C(0x18, 0xC);
    D_800CDE4C = func_8003C79C(0x490, 0x14);
    D_800CCFD4 = func_8003C79C(0x4C, 0x28);
    D_800CCFD8 = func_8003C79C(0x6C, 0x32);
    D_800CCFDC = func_8003C79C(0x30, 0xA);
    D_800CCFE0 = func_8003C79C(0x4C, 0x28);
    D_800CD220 = func_8003C79C(0xC0, 0x18);
    D_800CD224 = func_8003C79C(0x4C, 0x50);
    D_800CCC84 = func_8003C79C(0x30, 0xA);
    D_800CCC80 = func_8003C79C(0xC, 0x19);
    D_800CD2E4 = func_8003C79C(0x64, 0x18);
    D_800CDF04 = func_8003C79C(0x130, 2);
    D_800CDC94 = func_8003C79C(0x1450, 2);
    D_800CDD0C = func_8003C79C(0x34, 0x14);
}

void func_8003B798(void)
{
    D_800CDD9C = func_8003C79C(func_80079614(), 2);
    D_800CDE48 = func_8003C79C(func_80079770(), 1);
}
