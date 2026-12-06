/*
 * bground.c: background textures.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "bground.h"

typedef struct Quad
{
    s32 a, b, c, d;
} Quad;

s32 D_800CD02C;
s32 D_800CD030;
extern char D_800CD03C[];
extern char D_800351D8[];
extern char D_800351F4[];
extern void func_8006A0E4(Quad q);
extern void func_80067180(s32 a, s32 *b);
extern s32 *func_8003C85C(s32 pool);
extern void func_80052780(char *a, void *cb, void *b, s32 c, char *d, s32 e, s32 f, s32 g, s32 h);

void func_800671CC(char *name, s32 id)
{
    char buf[0x40];
    Quad saved;
    Quad q;
    s32 *node;

    memset((char *)&q, 0, sizeof(q));
    q.a = D_800CDC9C->unk12C;
    q.b = D_800CDC9C->unk12E;
    q.c = D_800CDC9C->unk130;
    saved = q;
    if (strcmp(name, D_800CD03C) == 0)
    {
        func_8006A0E4(saved);
        D_800CD02C = 0;
    }
    else
    {
        sprintf(buf, D_800351D8, name);
        if (D_800CD02C != id && D_800CD030 == 0)
        {
            D_800CD030 = 1;
            node = func_8003C85C(D_800CCE08);
            *node = id;
            func_80052780(buf, func_80067180, node, 1, D_800351F4, 0x128, 1, 0, 0);
        }
    }
    func_8006A0E4(saved);
}

s32 func_8006732C(void)
{
    Game6C *x = D_800CDC6C;
    s32 a = SCRIPT_ARG(0);
    Game9C *y = D_800CDC9C;

    x->unk118 = a;
    y->unk1C0 = a;
    func_800671CC(D_800BFB2C[SCRIPT_ARG(0)], SCRIPT_ARG(0));
    return 2;
}

s32 func_80067388(char *a)
{
    s32 i = 0;
    char **p;

    if (D_800BFB2C[0] != 0)
    {
        p = D_800BFB2C;
        do
        {
            if (strcmp(*p, a) == 0)
            {
                return i;
            }
            p++;
            i++;
        } while (*p != 0);
    }
    return -1;
}

s32 func_80067408(void)
{
    D_801FB411 = SCRIPT_ARG(0);
    D_801FB46D = SCRIPT_ARG(0);
    D_801FB412 = SCRIPT_ARG(1);
    D_801FB413 = SCRIPT_ARG(2);
    D_801FB46E = SCRIPT_ARG(1);
    D_801FB46F = SCRIPT_ARG(2);
    return 2;
}

s32 func_80067458(void)
{
    Game9C *g = D_800CDC9C;
    s32 a = SCRIPT_ARG(0);
    Game6C *p = D_800CDC6C;
    s32 b;
    s32 c;

    g->unk12C = a;
    g->unk2EC = (s16)a;
    b = SCRIPT_ARG(1);
    g->unk12E = b;
    g->unk2F0 = (s16)b;
    c = SCRIPT_ARG(2);
    g->unk130 = c;
    g->unk2F4 = (s16)c;
    for (; p != 0; p = p->next)
    {
        p->unk10C = SCRIPT_ARG(0);
        p->unk110 = SCRIPT_ARG(1);
        p->unk114 = SCRIPT_ARG(2);
    }
    return 2;
}

s32 func_80067504(void)
{
    Game9C *g = D_800CDC9C;
    Game6C *p = D_800CDC6C;

    g->unkA4 = SCRIPT_ARG(0);
    g->unk2F8 = SCRIPT_ARG(0);
    g->unkA8 = g->unkA4 + 0x1B58;
    for (; p != 0; p = p->next)
    {
        p->unkA0 = SCRIPT_ARG(0);
    }
    return 2;
}

s32 func_80067564(char *a)
{
    char *p;
    s32 i;

    for (i = 0, p = (char *)D_800D1200; i < 0xBE; i++, p += 0x28)
    {
        if (strncmp(p, a, 8) == 0)
        {
            return i;
        }
    }
    return -1;
}

extern Slot D_800D11EF[];
extern Slot D_800D11F8[];
extern Slot D_800D11FA[];
extern char D_80035200[];
extern char D_80035224[];
extern char D_80035240[];

s32 func_800675D0(char *a)
{
    s32 i = func_80067564(a);

    if (i == -1)
    {
        for (i = 0; i < 0xBE; i++)
        {
            if (D_800D11FA[i].v == 0)
            {
                strncpy((char *)&D_800D1200[i], a, 8);
                break;
            }
        }
    }
    if (i == 0xBE)
    {
        func_8009BEA4(D_80035200);
    }
    D_800D11FA[i].v++;
    return i;
}

void func_800676A4(char *a)
{
    s32 i = func_80067564(a);

    if (i >= 0)
    {
        D_800D11FA[i].v--;
        if (D_800D11FA[i].v == 0)
        {
            *(u8 *)&D_800D1200[i] = 0;
            D_800D11F8[i].v = 0;
            *(u8 *)&D_800D11EF[i] = 0;
        }
        if (D_800D11FA[i].v < 0)
        {
            func_8009BF14(D_80035224);
        }
    }
    else
    {
        func_8009BF14(D_80035240);
    }
}
