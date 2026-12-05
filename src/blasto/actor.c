/*
 * actor.c: actor behaviour: movement, AI and script commands on the current actor.
 */

#include "include_asm.h"
#include "actor.h"

s32 D_800CCDCC;

u8 *D_800CDE90;

s16 D_800CDDB8;

s32 func_80040678(s32 a)
{
    s32 r;

    func_8007A3B4(0, 0);
    r = func_8007A5EC(D_800CDC9C->unk54, 0, 0);
    if (r == 1)
    {
        func_8007A814(D_800CDC9C->unk54, a);
    }
    return r;
}

void func_800406F4(void)
{
    func_8007A8A4(*(s32 *)((u8 *)D_800CDC9C + 0x54), 0);
}

void func_80040720(s32 a)
{
    func_8007A8A4(D_800CDC9C->unk54, a);
}

void func_80040750(s32 a)
{
    func_8007A98C(D_800CDC9C->unk54, a);
}

s32 func_80040780(s32 *p, s32 lo, s32 hi)
{
    if (hi < *p)
    {
        *p = hi;
    }
    if (*p < lo)
    {
        *p = lo;
    }
    return *p;
}

void func_800407BC(u8 *p, s32 a, s32 mask, s32 c)
{
    if ((a & mask) == 0)
    {
        func_8006371C(p, c, 0);
    }
    *(s32 *)(p + 0x380) |= mask;
}

void func_80040810(void)
{
    Owner *o = D_800CDC9C;

    if (*(s32 *)((u8 *)o + 0x90) == 2)
    {
        *(s32 *)((u8 *)o->unk54 + 0x224) = *(s32 *)((u8 *)o->unk54 + 0x224) * 2500 / 4096;
        *(s32 *)((u8 *)o->unk54 + 0x22C) = *(s32 *)((u8 *)o->unk54 + 0x22C) * 2500 / 4096;
        *(s16 *)((u8 *)o->unk54 + 0x384) = *(s16 *)((u8 *)o->unk54 + 0x384) * 2800 / 4096;
    }
}

s32 func_800408F4(u8 *a, u8 *b)
{
    s32 r = func_80080D58((s16) * (u16 *)(b + 0xE) >> 10, b[0x16], 0, 0);

    if (r != 0)
    {
        D_801F43A0[0] = *(u16 *)(b + 0x16) >> 8;
        D_801F43A4 = *(s32 *)(a + 0x1F4);
        D_801F43A8 = *(s32 *)(a + 0x1F8);
        D_801F43AC = *(s32 *)(a + 0x1FC);
        D_801F43B0 = (s32)a;
        func_80062540(r, 0, -1, D_801F43A0, 5);
    }
    return r;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_800409AC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80040A68);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80040BCC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80040CAC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80040CE8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80040DA0);

void func_80041130(void)
{
    func_8004127C(0, -0x50);
    func_80062D60(D_800CDC9C->unk54, D_800CCD68, D_800CCD70, 0);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80041178);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004127C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_800413C4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_800414A4);

s32 func_80041810(s32 a, s32 b, s32 range)
{
    s32 d = a - b;

    if (range / 2 < d)
    {
        d -= range;
    }
    if (d < -range / 2)
    {
        d += range;
    }
    return d;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80041854);

s32 func_80041AA4(s32 *a, s32 *b)
{
    if (!AXIS_NEAR(0, 0x684C) || !AXIS_NEAR(1, 0x684C) || !AXIS_NEAR(2, 0x684C))
    {
        return 0x3FFF0001;
    }
    return (a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]);
}

s32 func_80041B8C(s32 *a, s32 *b)
{
    if ((a[0] - b[0] >= 0 ? a[0] - b[0] : b[0] - a[0]) > 0x7FFF ||
        (a[2] - b[2] >= 0 ? a[2] - b[2] : b[2] - a[2]) > 0x7FFF)
    {
        return 0x3FFF0001;
    }
    return (a[0] - b[0]) * (a[0] - b[0]) + (a[2] - b[2]) * (a[2] - b[2]);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80041C48);

void func_80041CCC(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    func_8005B520(b, c, d, e, a + 0x224);
}

s32 func_80041D04(s32 a, s32 b, s32 t)
{
    return a + ((b - a) * t) / 4096;
}

s32 func_80041D28(s32 a, s32 b, s32 t)
{
    s32 x = func_80041810(b, a, 0x1000) * t / 4096;

    if (x != 0)
    {
        return (a + x) & 0xFFF;
    }
    return b;
}

void func_80041DA0(s32 *d, s32 *a, s32 *b, s32 t0, s32 t1)
{
    d[0] = func_80041D04(a[0], b[0], t0);
    d[1] = func_80041D04(a[1], b[1], t1);
    d[2] = func_80041D04(a[2], b[2], t0);
}

void func_80041E30(s16 *d, s16 *a, s32 *b, s32 t0, s32 t1)
{
    d[0] = func_80041D04(a[0], b[0], t0);
    d[1] = func_80041D04(a[1], b[1], t1);
    d[2] = func_80041D04(a[2], b[2], t0);
}

void func_80041EC0(s16 *d, s16 *a, s16 *b, s32 t)
{
    d[0] = func_80041D28(a[0], b[0], t);
    d[1] = func_80041D28(a[1], b[1], t);
    d[2] = func_80041D28(a[2], b[2], t);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80041F44);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80042174);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80042288);

void func_80042D9C(s16 *p)
{
    func_80041C48(p[0], p[2]);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80042DC8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80042EF0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80044194);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80046828);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_80049EF4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004A4A0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004A5A0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004AB10);

void func_8004B548(u8 *p)
{
    u16 c;

    func_8005B710(p, 4, 0);
    c = *(u16 *)(p + 0x394);
    *(u16 *)(p + 0x394) = c + 1;
    if ((s16)c >= 0x33)
    {
        func_8003FBF8(p, 0);
    }
}

void func_8004B5A4(u8 *p)
{
    u16 c;

    func_8005B710(p, 5, 0);
    if (*(s32 *)(p + 0x11C) != 0)
    {
        func_80092290(p);
        func_8003FBF8(p, 0);
    }
    c = *(u16 *)(p + 0x394);
    *(u16 *)(p + 0x394) = c + 1;
    if ((s16)c >= 0x33)
    {
        func_8003FBF8(p, 0);
    }
    func_80091244(p);
}

void func_8004B62C(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004B634);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004BB00);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004BBC8);

void func_8004BE14(u8 *p)
{
    u8 *t = *(u8 **)(p + 0x1A8);
    s32 x;
    s32 y;
    s32 z;

    if (t != NULL && t != (u8 *)1 && *(s16 *)(t + 0x470) != 0)
    {
        x = *(s16 *)(p + 0x23C);
        y = *(s16 *)(p + 0x23E);
        z = *(s16 *)(p + 0x240);
        *(s32 *)(p + 0x1A8) = 1;
        *(s32 *)(p + 0x1AC) = x;
        *(s32 *)(p + 0x1B0) = y;
        *(s32 *)(p + 0x1B4) = z;
    }
}

void func_8004BE64(u8 *p)
{
    *(void **)(p + 0xA0) = func_8004BE8C;
    func_8004BE8C(p);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004BE8C);

s32 func_8004D378(u8 *p)
{
    s32 v;

    if (*(s32 *)(p + 0xD8) != 0)
    {
        v = *(u16 *)(func_800589CC(p, 4) + 0xE) & 0xF;
        D_800CCDCC = v;
    }
    else
    {
        v = D_800CCDCC;
    }
    return v;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004D3C4);

s32 func_8004D560(void)
{
    func_80066900(*(s32 *)0x1F800008);
    return 2;
}

void func_8004D588(void)
{
    func_8004D5D8();
}

void func_8004D5A8(void)
{
}

void func_8004D5B0(void)
{
}

void func_8004D5B8(void)
{
}

void func_8004D5C0(void)
{
}

void func_8004D5C8(void)
{
}

void func_8004D5D0(void)
{
}

void func_8004D5D8(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004D5E0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actor", func_8004D6A4);

void func_8004DA68(u8 *a, s32 b)
{
    s32 off = *(s32 *)(a + 0x9C);
    u8 *p;

    D_800CDE90 = a;
    D_800CDDB8 = 0;
    p = a + off;
    func_8004D5E0(p, p);
    func_8004D6A4(b);
}
