/*
 * drawblf.c: BLF background drawing.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "drawblf.h"

s32 D_800CDC30;

typedef struct BlfInfo
{
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ s32 count;
} BlfInfo;

typedef struct BlfNode
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct BlfNode *next;
    /* 0x18 */ u8 pad18[0x78 - 0x18];
    /* 0x78 */ s32 type;
    /* 0x7C */ u8 pad7C[0x88 - 0x7C];
    /* 0x88 */ s32 val;
} BlfNode;

BlfNode *D_800CDC6C;

typedef struct BlfObj
{
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ BlfInfo *info;
    /* 0x24 */ u8 pad24[0x5C - 0x24];
    /* 0x5C */ s16 *tbl;
    /* 0x60 */ u8 *items;
} BlfObj;

extern s16 func_800675D0(u8 *item);
extern void func_800676A4(u8 *item);
extern void *func_8009BD2C(s32 size, s32 a, s32 b);

void func_8006776C(BlfObj *obj)
{
    s32 i;

    obj->tbl = func_8009BD2C(obj->info->count * 2, 0, 1);
    for (i = 0; i < obj->info->count; i++)
    {
        obj->tbl[i] = func_800675D0(obj->items + i * 8);
    }
}

void func_80067804(BlfObj *obj)
{
    s32 i;

    for (i = 0; i < obj->info->count; i++)
    {
        func_800676A4(obj->items + i * 8);
    }
    func_8009BD9C(obj->tbl);
}

s32 func_80067880(void)
{
    return 1000000;
}

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006788C);

void func_80067F78(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_8006788C, a, (s32)b);
}

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80067FC4);

void func_8006833C(s32 a)
{
    func_8009BC28(D_801F7300, a, 0x100);
}

s32 func_80068368(void *a)
{
    func_8003C8CC(D_800CCE08);
    if (a != 0)
    {
        func_8009BD9C(a);
    }
    return 0;
}

extern u8 *func_8003B5A0(s32 id);

s32 func_800683B0(s32 unused, s32 *args)
{
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 d;
    u8 *n;
    u8 *g;
    u8 *player;

    x = args[1];
    y = args[2];
    n = func_8003B5A0(args[3]);
    if (n != NULL)
    {
        if (*(s32 *)(n + 0x84) == 1)
        {
            g = *(u8 **)(n + 0x20);
            player = *(u8 **)((u8 *)D_800CDC9C + 0x54);
            dy = (*(s32 *)(player + 0x1FC) + *(s32 *)(n + 0x70) - *(s32 *)(g + 0x14)) / *(s32 *)(g + 0x20);
            dx = (*(s32 *)(player + 0x1F4) + *(s32 *)(n + 0x68) - *(s32 *)(g + 0xC)) / *(s32 *)(g + 0x18);
            dy = y - dy;
            dx = x - dx;
            d = dy * dy + dx * dx;
            if (d < 7)
            {
                return 0x1F36 - d;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
s32 func_800684DC(s32 unused, s32 *args)
{
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 d;
    u8 *n;
    u8 *g;
    u8 *player;

    x = args[1];
    y = args[2];
    n = func_8003B5A0(args[3]);
    if (n != NULL)
    {
        g = *(u8 **)(n + 0x20);
        player = *(u8 **)((u8 *)D_800CDC9C + 0x54);
        dy = (*(s32 *)(player + 0x1FC) + *(s32 *)(n + 0x70) - *(s32 *)(g + 0x14)) / *(s32 *)(g + 0x20);
        dx = (*(s32 *)(player + 0x1F4) + *(s32 *)(n + 0x68) - *(s32 *)(g + 0xC)) / *(s32 *)(g + 0x18);
        dy--;
        dx--;
        dy = y - dy;
        dx = x - dx;
        d = dy * dy + dx * dx;
        if (d < 7)
        {
            return 0x1F42 - d;
        }
        return 0;
    }
    return 0;
}
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_800685F8);

void func_8006885C(s32 a, s32 b)
{
    func_800529D8(func_800685F8, a, b);
}

typedef struct BlfGrid
{
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s32 h;
} BlfGrid;

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006888C);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80068910);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80068AE4);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80068BC4);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80068C98);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80068DB8);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80068E78);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80068F54);

void func_800694E0(s32 a, s32 *b)
{
    b[4] = 0;
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80068F54, a, (s32)b);
}

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80069530);

typedef struct BlfCmd
{
    /* 0x00 */ u32 *dst;
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ s32 id;
    /* 0x10 */ s32 pad10;
    /* 0x14 */ s32 val;
} BlfCmd;

s32 D_800CD074;
s32 D_800CD090;

extern u8 *func_8003B5A0(s32 id);
extern u8 *func_8006CA64(s32 x, s32 y, u8 *obj);

void func_80069804(s32 a, BlfCmd *b)
{
    u32 *dst;
    s32 x;
    s32 y;
    u8 *obj;
    u8 *r;
    u32 m;
    u32 w;
    s32 t;

    dst = b->dst;
    x = b->x;
    y = b->y;
    obj = func_8003B5A0(b->id);
    D_800CD090 = b->val;
    func_8003C8CC(D_800CCE08, b);
    if (obj != 0)
    {
        r = func_8006CA64(x, y, obj);
        if (*(s16 *)(r + 0x24) == x && *(s16 *)(r + 0x28) == y)
        {
            goto found;
        }
        if (a != 0)
        {
            func_8009BD9C((void *)a);
        }
    }
    D_800CD074 -= 1;
    return;
found:
    m = 0xFFFFFF;
    *(s32 *)(obj + 0x108) -= 1;
    if (*(s32 *)(obj + 0x108) < 0)
    {
        *(s32 *)(obj + 0x108) = 0;
    }
    if (a == 0)
    {
        w = *dst & m;
        t = D_800CD074;
        *dst = w | 0x5000000;
        D_800CD074 = t - 1;
    }
    else
    {
        *(s32 *)(obj + 0x9C) += 1;
        *dst = (*dst & m) | 0x7000000;
    }
}

void func_80069954(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80069804, a, (s32)b);
}

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_800699A0);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80069AC4);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80069CD8);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_80069F2C);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006A0E4);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006A110);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006ADDC);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006B390);
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006B7A0);

s32 func_8006C9FC(void)
{
    func_8006F5A8(D_800CDC9C->unk234);
    return 2;
}

s32 func_8006CA28(void)
{
    D_800CDC30 = SCRIPT_ARG(0);
    D_800CDC34 = SCRIPT_ARG(1);
    return 2;
}

s32 func_8006CA4C(void)
{
    D_800CDC30 = D_800CDC34;
    return 2;
}

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006CA64);

s32 func_8006CB70(void)
{
    BlfNode *n;

    n = D_800CDC6C;
    script->result = -1;
    for (; n != NULL; n = n->next)
    {
        if (strcmp((char *)0x1F80000C, D_800BFB50[n->type]) == 0)
        {
            script->result = n->val;
            if (D_800CDEFC >= 2)
            {
                n->val = *(s32 *)0x1F800024;
            }
        }
    }
    return 2;
}

void func_8006CC10(void)
{
}

void func_8006CC18(void)
{
}

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006CC20);

void func_8006DE88(void)
{
}

void func_8006DE90(void)
{
}

void func_8006DE98(void)
{
}

void func_8006DEA0(void)
{
}

INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006DEA8);
