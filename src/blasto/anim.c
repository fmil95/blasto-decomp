/*
 * anim.c: animation data loading and playback.
 */

#include "include_asm.h"
#include "anim.h"

s32 D_800CDE3C;

s32 D_800CD1C4;

Entry *D_800CDE88;

void func_80079C70(s32 a, char *b, char *c, s32 *d)
{
    char buf[64];
    s32 v;
    s32 off = a * 16;
    *(s32 *)(D_801F4134 + off) = func_8007A73C(b);
    *(s32 *)((u8 *)D_801F4138 + off) = -1;
    if (d != 0)
    {
        v = d[a];
    }
    else
    {
        sprintf(buf, D_80035660, D_800CD1BC, c, b);
        func_8009B3A0();
        v = func_80050D18(buf, 0xA0)[0x98 / 4];
    }
    *(s32 *)(D_801F4130 + off) = v;
}

void func_80079D44(void)
{
    char buf[64];
    s32 *v;
    if (D_800CD1C4 == 0)
    {
        v = 0;
        sprintf(buf, D_8003566C);
        if (func_80098AA8(buf) != 0)
        {
            v = func_80050E50(buf);
        }
        func_80079C70(0, D_800CD1C8, D_800CD1D0, v);
        func_80079C70(10, D_800CD1D4, D_800CD1D0, v);
        func_80079C70(13, D_800CD1DC, D_800CD1D0, v);
        func_80079C70(11, D_800CD1E4, D_800CD1D0, v);
        func_80079C70(2, D_800CD1EC, D_800CD1D0, v);
        func_80079C70(1, D_800CD1F4, D_800CD1D0, v);
        func_80079C70(3, D_800CD1FC, D_800CD1D0, v);
        func_80079C70(4, D_800CD204, D_800CD1D0, v);
        D_800CD1C4 = 1;
    }
    func_80050D18(0, 0);
    func_80050E50(0);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_80079E88);

void func_80079EFC(s32 a, s32 *b)
{
    *b = a ? ~*b : 0xFFFF0001;
}

void func_80079F20(s32 a, s32 b, s32 c, s32 d, s32 *e, s32 f)
{
    char buf[64];
    s32 h;
    sprintf(buf, D_800CD20C, a);
    h = func_80050BAC(buf, 0, 0, 1);
    if (h == 0)
    {
        *e = 0xFFFF0001;
        return;
    }
    func_80051B88(h, c, d, func_80079EFC, 0, e, b, 0, f, D_800CD210, 0x164, 1, 0);
    func_800516DC(0);
}

s32 func_8007A008(void)
{
    s32 i;
    script->result = 0;
    for (i = 0; i < 5; i++)
    {
        if (D_801F4138[i][0] != -1)
        {
            script->result = 1;
        }
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007A04C);

s32 func_8007A228(s32 *a)
{
    s32 i = a[0x2C8 / 4];
    s32 best = D_800C1CF8[i].w;
    s32 x;
    if (i == -1)
    {
        return 0;
    }
    if (*(s16 *)((u8 *)a + 0x3E4) <= 0)
    {
        return 0;
    }
    x = *(s32 *)(D_800C1CC4 + i * 100);
    if (x != 0)
    {
        x = func_8008B8B8(x);
        if (best < x)
        {
            best = x;
        }
    }
    x = *(s32 *)(D_800C1CD4 + a[0x2C8 / 4] * 100);
    if (x != 0)
    {
        x = func_8008B8B8(x);
        if (best < x)
        {
            best = x;
        }
    }
    return best / 10;
}

s32 func_8007A334(s32 i, s32 v)
{
    return D_801F413C[i][0] = v;
}

s32 func_8007A350(s32 i)
{
    return D_801F413C[i][0];
}

s32 func_8007A368(s32 i)
{
    s32 v = D_801F413C[i][0];
    D_801F413C[i][0] = 1;
    return v;
}

s32 func_8007A390(s32 i)
{
    s32 v = D_801F413C[i][0];
    D_801F413C[i][0] = 0;
    return v;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007A3B4);

void func_8007A5E0(s32 *a)
{
    a[0x2D0 / 4] = -1;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007A5EC);

void func_8007A734(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007A73C);

void func_8007A814(s32 *a, s32 b)
{
    a[0x298 / 4] = -1;
    func_8007A8A4(a, b);
}

void func_8007A838(s32 *a, s32 b)
{
    a[0x298 / 4] = -1;
    func_8007A98C(a, b);
}

void func_8007A85C(s32 *a, s32 b)
{
    a[0x2A0 / 4] = -1;
    func_8007AD84(a, b);
}

void func_8007A880(s32 *a, s32 b)
{
    a[0x2A0 / 4] = -1;
    func_8007AE04(a, b);
}

s32 func_8007A8A4(s32 *a, s32 b)
{
    s32 c = b;
    s32 v = c;
    s32 x;
    s32 t;
    s32 *child;
    if (a == D_800CDC9C->p54 && a[0x60 / 4] != 0)
    {
        b = D_800C3BF0[v];
    }
    if (a[0x298 / 4] != c)
    {
        x = func_8007B3E8(a, b);
        t = x << 8;
        if (t >= 0)
        {
            a[0x294 / 4] = -1;
            *(s16 *)((u8 *)a + 0x290) = 0;
            a[0x2A8 / 4] = t;
            a[0x2A4 / 4] = (a[0x2A4 / 4] >> 8) << 8;
            func_8007B478(a, 0, t);
            a[0x298 / 4] = c;
            v = c;
        }
        else
        {
            v = a[0x298 / 4];
            a[0x294 / 4] = 3;
        }
    }
    child = (s32 *)a[0x60 / 4];
    if (child != 0)
    {
        v = func_8007A8A4(child, c);
    }
    return v;
}

s32 func_8007A98C(s32 *a, s32 b)
{
    s32 c = b;
    s32 v = c;
    s32 x;
    s32 t;
    s32 *child;
    if (a == D_800CDC9C->p54 && a[0x60 / 4] != 0)
    {
        b = D_800C3BF0[v];
    }
    if (a[0x298 / 4] != c)
    {
        x = func_8007B3E8(a, b);
        t = x << 8;
        if (t >= 0)
        {
            a[0x294 / 4] = -1;
            *(s16 *)((u8 *)a + 0x290) = 0;
            a[0x2A4 / 4] = t;
            func_8007B478(a, 0);
            a[0x298 / 4] = c;
            v = c;
        }
        else
        {
            v = a[0x298 / 4];
            a[0x294 / 4] = 3;
        }
    }
    child = (s32 *)a[0x60 / 4];
    if (child != 0)
    {
        v = func_8007A98C(child, c);
    }
    return v;
}

s32 func_8007AA64(s32 *a, s32 c, s32 d)
{
    s32 b = c;
    s32 v = c;
    s32 x;
    s32 t;
    s32 *child;
    if (a == D_800CDC9C->p54 && a[0x60 / 4] != 0)
    {
        b = D_800C3BF0[v];
    }
    if (a[0x298 / 4] != c)
    {
        x = func_8007B3E8(a, b) + d;
        t = x << 8;
        if (t >= 0)
        {
            a[0x294 / 4] = -1;
            *(s16 *)((u8 *)a + 0x290) = 0;
            a[0x2A4 / 4] = t;
            func_8007B478(a, 0);
            a[0x298 / 4] = c;
            v = c;
        }
        else
        {
            func_8009B3A0();
            v = a[0x298 / 4];
            a[0x294 / 4] = 3;
        }
    }
    child = (s32 *)a[0x60 / 4];
    if (child != 0)
    {
        v = func_8007AA64(child, c, d);
    }
    return v;
}

void func_8007AB54(s32 *a, s32 b, s32 c, s32 d)
{
    s32 v = b;
    s32 x;
    if (a[0x60 / 4] != 0)
    {
        if (a == D_800CDC9C->p54)
        {
            v = D_800C3BF0[b];
        }
        x = func_8007B3E8(a, v);
        func_8007B098(a, x, func_8007B40C(a, v), c, d, 0);
        func_8007AB54((s32 *)a[0x60 / 4], b, c, d);
        return;
    }
    x = func_8007B3E8(a, b);
    func_8007B098(a, x, func_8007B40C(a, b), c, d, 0);
}

void func_8007AC6C(s32 *a, s32 b, s32 c, s32 d)
{
    s32 v = b;
    if (a[0x60 / 4] != 0)
    {
        if (a == D_800CDC9C->p54)
        {
            v = D_800C3BF0[b];
        }
        func_8007B098(a, func_8007B3E8(a, v), func_8007B40C(a, v), c, d, 1);
        func_8007AC6C((s32 *)a[0x60 / 4], b, c, d);
        return;
    }
    func_8007B098(a, func_8007B3E8(a, b), func_8007B40C(a, b), c, d, 1);
}

s32 func_8007AD84(s32 *a, s32 b)
{
    s32 x;
    s32 t;
    if (a[0x2A0 / 4] != b)
    {
        x = func_8007B430(a);
        t = x << 8;
        if (t >= 0)
        {
            a[0x29C / 4] = -1;
            a[0x2B0 / 4] = t;
            a[0x2A0 / 4] = b;
            a[0x2AC / 4] = (a[0x2AC / 4] >> 8) << 8;
            return b;
        }
        a[0x29C / 4] = 3;
        return a[0x2A0 / 4];
    }
    return a[0x2A0 / 4];
}

s32 func_8007AE04(s32 *a, s32 b)
{
    s32 x;
    s32 t;
    if (a[0x2A0 / 4] != b)
    {
        x = func_8007B430(a);
        t = x << 8;
        if (t >= 0)
        {
            a[0x29C / 4] = -1;
            a[0x2AC / 4] = t;
            a[0x2A0 / 4] = b;
            return b;
        }
        a[0x29C / 4] = 3;
        return a[0x2A0 / 4];
    }
    return a[0x2A0 / 4];
}

void func_8007AE74(s32 *a, s32 b, s32 c, s32 d)
{
    s32 v = func_8007B430(a);
    func_8007B1D4(a, v, func_8007B454(a, b), c, d, 0);
}

void func_8007AEEC(s32 *a, s32 b, s32 c, s32 d)
{
    s32 v = func_8007B430(a);
    func_8007B1D4(a, v, func_8007B454(a, b), c, d, 1);
}

s32 func_8007AF68(s32 *a, s32 lo, s32 hi, s32 c)
{
    s32 top = (hi + 1) << 8;
    s32 v;
    s32 r = 0;
    if (a[0x2A4 / 4] >= top)
    {
        a[0x2A4 / 4] = a[0x2A4 / 4] - (((hi - lo) + 1) << 8);
        r = 1;
    }
    if (a[0x2A4 / 4] < (lo << 8))
    {
        a[0x2A4 / 4] = a[0x2A4 / 4] + (((hi - lo) + 1) << 8);
        r = 1;
    }
    v = a[0x2A4 / 4] + 0x100;
    a[0x2A8 / 4] = v;
    if (c == 0 && v >= top)
    {
        a[0x2A8 / 4] = v - (((hi - lo) + 1) << 8);
        r = 1;
    }
    return r;
}

s32 func_8007B000(s32 *a, s32 lo, s32 hi, s32 c)
{
    s32 top = (hi + 1) << 8;
    s32 v;
    s32 r = 0;
    if (a[0x2AC / 4] >= top)
    {
        a[0x2AC / 4] = a[0x2AC / 4] - (((hi - lo) + 1) << 8);
        r = 1;
    }
    if (a[0x2AC / 4] < (lo << 8))
    {
        a[0x2AC / 4] = a[0x2AC / 4] + (((hi - lo) + 1) << 8);
        r = 1;
    }
    v = a[0x2AC / 4] + 0x100;
    a[0x2B0 / 4] = v;
    if (c == 0 && v >= top)
    {
        a[0x2B0 / 4] = v - (((hi - lo) + 1) << 8);
        r = 1;
    }
    return r;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007B098);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007B1D4);

s32 func_8007B2E8(void)
{
    s16 *p;
    if (ARG(0) == 0)
    {
        p = (s16 *)((u8 *)D_800C1CF8 + D_800CDC64[0x2B8 / 4] * 100);
    }
    else
    {
        p = (s16 *)((u8 *)D_800C1CFA + D_800CDC64[0x2B8 / 4] * 100);
    }
    script->result = *p;
    *p = ARG(1);
    return 2;
}

s32 func_8007B388(s32 *a)
{
    return D_800C1CF8[a[0x2C8 / 4]].x;
}

s32 func_8007B3B8(s32 *a)
{
    return D_800C1CF8[a[0x2C8 / 4]].y;
}

s32 func_8007B3E8(s32 *a, s32 b)
{
    return func_80079934(a[0x2C8 / 4]) - 1;
}

s32 func_8007B40C(s32 *a, s32 b)
{
    return func_80079974(a[0x2C8 / 4]) - 1;
}

s32 func_8007B430(s32 *a)
{
    return func_80079934(a[0x2E0 / 4]) - 1;
}

s32 func_8007B454(s32 *a, s32 b)
{
    return func_80079974(a[0x2E0 / 4]) - 1;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007B478);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007B818);

s32 func_8007B9D4(void)
{
    s32 i = 0x1EDC;
    do
    {
        (&D_800C1CB0)[i] = 0;
        i -= 0x64;
    } while (i >= 0);
    return 2;
}

s32 func_8007B9F8(void)
{
    s32 v = func_8007B818((void *)0x1F80000C);
    D_800CDC64[0xB4 / 4] = v;
    script->result = v;
    return 2;
}

s32 func_8007BA30(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].z = ARG(0);
    return 2;
}

s32 func_8007BA74(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].w = ARG(0);
    return 2;
}

s32 func_8007BAB8(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].d = ARG(0);
    return 2;
}

s32 func_8007BAFC(void)
{
    func_800799B0(D_800CDC64[0xB4 / 4], ARG(0), ARG(1), ARG(2));
    return 2;
}

s32 func_8007BB40(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].x = ARG(0);
    return 2;
}

s32 func_8007BB84(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].y = ARG(0);
    return 2;
}

s32 func_8007BBC8(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].e = (ARG(0) << 12) / 360;
    return 2;
}

s32 func_8007BC30(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].b = ARG(0);
    return 2;
}

s32 func_8007BC74(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].c = ARG(0);
    return 2;
}

s32 func_8007BCB8(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].a = ARG(0);
    return 2;
}

s32 func_8007BCFC(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].v = ARG(0);
    return 2;
}

s32 func_8007BD40(void)
{
    s32 a = ARG(0);
    s32 *e;
    u8 *slot;
    if (a >= 2)
    {
        a = 1;
    }
    slot = D_800C1CB8 + D_800CDC64[0xB4 / 4] * 100;
    e = (s32 *)(slot + a * 16);
    e[3] = ARG(1);
    if (D_800CDEFC == 5)
    {
        e[0] = ARG(2);
        e[1] = ARG(3);
        e[2] = ARG(4);
    }
    else
    {
        e[0] = 0;
        e[1] = 0;
        e[2] = 0;
    }
    return 2;
}

s32 func_8007BDF8(void)
{
    s32 a = ARG(0);
    if (a >= 2)
    {
        a = 1;
    }
    script->result = *(s32 *)((u8 *)D_800C1CC4 + a * 16 + D_800CDC64[0x2B8 / 4] * 100);
    return 2;
}

s32 func_8007BE5C(s32 *a)
{
    s32 i;
    s32 r;
    if (a == 0)
    {
        r = 0;
    }
    else
    {
        i = a[0x2C8 / 4];
        if (i == -1)
        {
            r = 0;
        }
        else
        {
            r = D_800C1CF8[i].d;
        }
    }
    return r;
}

s32 func_8007BEA0(void)
{
    s32 a = ARG(0);
    s32 t;
    if (a >= 2)
    {
        a = 1;
    }
    if (ARGS[1].type == 2)
    {
        t = a * 16;
        t += D_800CDC64[0x2B8 / 4] * 100;
        *(s16 *)ARGS[1].ptr = *(s32 *)(D_800C1CB8 + t);
    }
    else
    {
        t = a * 16;
        t += D_800CDC64[0x2B8 / 4] * 100;
        *(s32 *)ARGS[1].ptr = *(s32 *)(D_800C1CB8 + t);
    }
    if (ARGS[2].type == 2)
    {
        t = a * 16;
        t += D_800CDC64[0x2B8 / 4] * 100;
        *(s16 *)ARGS[2].ptr = *(s32 *)(D_800C1CBC + t);
    }
    else
    {
        t = a * 16;
        t += D_800CDC64[0x2B8 / 4] * 100;
        *(s32 *)ARGS[2].ptr = *(s32 *)(D_800C1CBC + t);
    }
    if (ARGS[3].type == 2)
    {
        t = a * 16;
        t += D_800CDC64[0x2B8 / 4] * 100;
        *(s16 *)ARGS[3].ptr = *(s32 *)(D_800C1CC0 + t);
    }
    else
    {
        t = a * 16;
        t += D_800CDC64[0x2B8 / 4] * 100;
        *(s32 *)ARGS[3].ptr = *(s32 *)(D_800C1CC0 + t);
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007C0B0);

s32 func_8007C130(void)
{
    func_80079B80(D_800CDC64[0xB4 / 4], ARG(0), ARG(1));
    return 2;
}

s32 func_8007C16C(void)
{
    s32 *c = D_800CDC64;
    SLOT_S16(D_800C1CE8, c) = ARG(0);
    SLOT_S16(D_800C1CEA, c) = ARG(1);
    SLOT_S16(D_800C1CEC, c) = ARG(2);
    return 2;
}

s32 func_8007C210(void)
{
    s32 *c = D_800CDC64;
    SLOT_S16(D_800C1CF0, c) = ARG(0);
    SLOT_S16(D_800C1CF2, c) = ARG(1);
    SLOT_S16(D_800C1CF4, c) = ARG(2);
    return 2;
}

s32 func_8007C2B4(void)
{
    D_800C1CF8[D_800CDC64[0xB4 / 4]].flag = ARG(0);
    return 2;
}

s32 func_8007C2F8(s32 *a, s32 b)
{
    s32 i = a[0x2C8 / 4];
    if (i != -1)
    {
        if (b < (s32)((D_800C1CF8[i].g >> 17) & 0xF))
        {
            return D_801F28E0[(b * 2 + (D_800C1CF8[i].f & 0x7FF)) * 2];
        }
    }
    return 0;
}

s32 func_8007C378(s32 *a, s32 b)
{
    s32 i = a[0x2C8 / 4];
    if (i != -1)
    {
        if (b < (s32)((D_800C1CF8[i].g >> 17) & 0xF))
        {
            return D_801F28E2[(b * 2 + (D_800C1CF8[i].f & 0x7FF)) * 2];
        }
    }
    return 0;
}

s32 func_8007C3F8(s32 *a, s32 b)
{
    s32 i = a[0x2C8 / 4];
    if (i != -1)
    {
        if (b < (s32)((D_800C1CF8[i].g >> 17) & 0xF))
        {
            return D_801F28E4[(b * 2 + (D_800C1CF8[i].f & 0x7FF)) * 2];
        }
    }
    return 0;
}

s32 func_8007C478(s32 *a, s32 b)
{
    s32 i = a[0x2C8 / 4];
    if (i != -1)
    {
        if (b < (s32)((D_800C1CF8[i].g >> 17) & 0xF))
        {
            return D_801F28E6[(b * 2 + (D_800C1CF8[i].f & 0x7FF)) * 2];
        }
    }
    return 0;
}

s32 func_8007C4F8(void)
{
    script->result = func_8007C2F8(D_800CDC64 - 4, ARG(0));
    return 2;
}

s32 func_8007C52C(void)
{
    script->result = func_8007C378(D_800CDC64 - 4, ARG(0));
    return 2;
}

s32 func_8007C560(void)
{
    script->result = func_8007C3F8(D_800CDC64 - 4, ARG(0));
    return 2;
}

s32 func_8007C594(void)
{
    script->result = func_8007C478(D_800CDC64 - 4, ARG(0));
    return 2;
}

s32 func_8007C5C8(void)
{
    s16 *p = func_80079ABC(D_800CDC64[0xB4 / 4]);
    p[0] = ARG(1);
    p[1] = ARG(2);
    p[2] = ARG(3);
    p[3] = ARG(4);
    return 2;
}

void func_8007C630(s32 *a, s32 v)
{
    if (a != 0)
    {
        a[0xC8 / 4] = v;
    }
}

s32 func_8007C644(void)
{
    D_800CDC64[0xB8 / 4] = *(s32 *)0x1F800008;
    return 2;
}

s32 func_8007C664(s32 *a)
{
    if (a != 0)
    {
        return a[0xC8 / 4];
    }
    return 0;
}

s32 func_8007C678(s32 *a)
{
    s32 i;
    s32 r;
    if (a == 0)
    {
        r = 0;
    }
    else
    {
        i = a[0x2C8 / 4];
        if (i == -1)
        {
            r = 0;
        }
        else
        {
            r = D_800C1CF8[i].v;
        }
    }
    return r;
}

s32 func_8007C6BC(void)
{
    script->result = func_8007C664(D_800CDC64 - 4);
    return 2;
}

s32 func_8007C6E8(void)
{
    return 2;
}

s32 func_8007C6F0(void)
{
    return 2;
}

s32 func_8007C6F8(void)
{
    return 2;
}

s32 func_8007C700(void)
{
    D_800CDE3C++;
    return 0;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007C718);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007C800);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007C968);

s32 func_8007CA34(void)
{
    s32 x = ARG(0);
    D_800CDE88[D_800CDE3C].a = x;
    D_800CDE88[D_800CDE3C].c = ARG(1);
    D_800CDE88[D_800CDE3C].b = ARG(2);
    func_8007C700();
    return 2;
}

s32 func_8007CA90(void)
{
    s32 x = ARG(0);
    D_800CDE88[D_800CDE3C].a = x;
    D_800CDE88[D_800CDE3C].c = ARG(1);
    D_800CDE88[D_800CDE3C].b = -ARG(2);
    func_8007C700();
    return 2;
}

s32 func_8007CAF4(void)
{
    s32 x = ARG(0);
    s32 y;
    D_800CDE88[D_800CDE3C].a = x;
    y = ARG(1);
    D_800CDE88[D_800CDE3C].b = 0xFFFF;
    D_800CDE88[D_800CDE3C].c = y;
    func_8007C700();
    return 2;
}

s32 func_8007CB48(void)
{
    D_800CDE88[D_800CDE3C].a = -0x65;
    D_800CDE88[D_800CDE3C].c = 0;
    D_800CDE88[D_800CDE3C].b = 0;
    func_8007C700();
    func_8009B3A0();
    return 2;
}

void func_8007CB94(void)
{
    s32 i;
    for (i = 0; i < 256; i++)
    {
        D_801F8AD8[i] = rcos((i * 16) & 0xFF0) >> 5;
    }
}

u8 func_8007CBE4(s32 a)
{
    s32 v = (s16)a;
    s32 r;
    if (v > 0)
    {
        r = (u32)(a << 16) >> 18;
    }
    else
    {
        r = -v >> 2;
    }
    return r;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007CC08);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/anim", func_8007CC18);
