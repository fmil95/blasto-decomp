/*
 * maps.c: map screen.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "maps.h"

s16 D_800CD544;

void func_80092920(s32 *obj, u8 *cam)
{
    POLY_F4 poly;
    s32 px, py;
    s32 y = 0, x = 0, done = 0;
    s32 y0, y1, x1;
    s32 x0;
    s32 *size;
    s32 idx;

    SetPolyF4(&poly);
    y1 = 3;
    y0 = 1;
    x1 = 3;
    poly.r0 = 0xFF;
    poly.g0 = 0xFF;
    poly.b0 = 0xFF;
    setSemiTrans(&poly, 1);
    do
    {
        x0 = x * 2 + 1;
        func_800927F8(&px, &py, x0, y0, obj, cam);
        if (px >= 0 && px < (size = *(s32 **)(cam + 0x20))[0] && py >= 0 && py < size[2] &&
            (idx = px + py * size[0], (*(*(u8 **)(cam + 0x54) + (idx / 8)) >> (idx & 7)) & 1))
        {
        }
        else
        {
            poly.x0 = x0;
            poly.y0 = y0;
            poly.x1 = x1;
            poly.y1 = y0;
            poly.x2 = x0;
            poly.y2 = y1;
            poly.x3 = x1;
            poly.y3 = y1;
            DrawPrim(&poly);
        }
        x++;
        x1 += 2;
        if (x == 0xC0)
        {
            y1 += 2;
            y++;
            y0 += 2;
            if (y == 0x60)
            {
                done = 1;
            }
            else
            {
                x1 = 3;
                x = 0;
            }
        }
    } while (!done);
}

void func_80092AD0(s32 a, s32 b)
{
    s32 i = a * 92;
    u8 u = *(u8 *)(D_801FB410 + i);
    u16 h = *(u16 *)(D_801FB40C + i);
    u8 w = *(u8 *)(D_801FB40E + i);

    *(u8 *)(D_801FB410 + i) = 0;
    *(u16 *)(D_801FB40C + i) = b;
    *(u8 *)(D_801FB40E + i) = 0;
    PutDrawEnv((DRAWENV *)(D_801FB3F8 + i));
    *(u8 *)(D_801FB410 + i) = u;
    *(u16 *)(D_801FB40C + i) = h;
    *(u8 *)(D_801FB40E + i) = w;
}

void func_80092B98(s32 n, s32 *obj)
{
    s32 px, py;
    s32 x, y, x0, x1, y0, y1;
    s32 *size;
    u8 *cam;
    s32 idx;
    s32 col = n - n / 3 * 3;

    x0 = col * 0x80;
    if (col == 2)
    {
        x1 = 0x180;
    }
    else
    {
        x1 = x0 + 0x80;
    }
    y0 = (n < 3) ? 0 : (n < 6) ? 0x60 : 0;
    y1 = (n < 3) ? 0x60 : 0xC0;
    for (y = y0; y < y1; y++)
    {
        for (x = x0; x < x1; x++)
        {
            func_800927F8(&px, &py, x, y, obj, *(u8 **)(D_800CDC9C + 0x488));
            if (px >= 0)
            {
                cam = *(u8 **)(D_800CDC9C + 0x488);
                size = *(s32 **)(cam + 0x20);
                if (px < size[0] && py >= 0 && py < size[2])
                {
                    idx = px + py * size[0];
                    *(u8 *)(*(u8 **)(cam + 0x54) + idx / 8) |= 1 << (idx & 7);
                }
            }
        }
    }
}

s32 func_80092D44(void)
{
    s32 n;
    u8 *cam;
    s32 v;

    n = SCRIPT_ARG(0);
    n &= 0xF;
    if ((u32)n < 9)
    {
        cam = *(u8 **)(D_800CDC9C + 0x488);
        if (cam != NULL)
        {
            v = *(s32 *)(cam + 0x78);
            D_800CD544 = n + 1;
            *(s16 *)(D_800CDC9C + 0x6E) = v + 1;
        }
    }
    return 2;
}

void func_80092D94(POLY_FT4 *p, s32 x, s32 y, s32 u, s32 v, s32 h)
{
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 0x80;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + h;
    p->x3 = x + 0x80;
    p->y3 = y + h;
    p->u0 = u;
    p->v0 = v;
    p->u1 = u - 0x80;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + h;
    p->u3 = u - 0x80;
    p->v3 = v + h;
}

INCLUDE_ASM(BLASTO_ASM "/maps", func_80092DF0);

s16 D_800CD432;
s16 D_800CD434;
s16 D_800CD436;
s16 D_800CD51A;
s16 D_800CD51C;
s16 D_800CD51E;
s16 D_800CD520;
s16 D_800CD522;

void func_80093A8C(void)
{
    func_8008B4F8();
    D_800CD432 = 0;
    D_800CD434 = 0;
    D_800CD51A = 0;
    D_800CD51C = -8;
    D_800CD51E = -8;
    D_800CD520 = 0;
    D_800CD522 = 0;
    D_800CD436 = 0;
}

s32 func_80093AD0(void)
{
    script->result = func_8008E160(D_800CDC64 - 0x10, ARG(1), ARG(0), 0);
    return 2;
}

s16 D_800CD524;

s32 func_80093B10(void)
{
    D_800CD524 = *(s32 *)0x1F800008;
    return 2;
}

s32 func_80093B28(void)
{
    s16 v[3];

    if (D_800CDEFC >= 3)
    {
        v[0] = ARG(2);
        v[1] = ARG(3);
        v[2] = ARG(4);
    }
    else
    {
        v[2] = 0;
        v[1] = 0;
        v[0] = 0;
    }
    script->result = func_8008E160(D_800CDC64 - 0x10, ARG(1), ARG(0), v);
    return 2;
}

s32 func_80093BAC(void)
{
    s16 v[3];
    u8 *o;

    v[0] = ARG(1);
    o = D_800CDC64;
    v[1] = ARG(2);
    v[2] = ARG(3);
    script->result = func_8008E160(o - 0x10, ARG(0), ARG(4), v);
    return 2;
}

s32 func_80093C10(void)
{
    func_80092290(D_800CDC64 - 0x10);
    return 2;
}

s32 func_80093C38(void)
{
    func_80091244(D_800CDC64 - 0x10);
    return 2;
}
