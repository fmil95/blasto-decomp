/*
 * audio.c: audio file loading and ambient sound.
 */

#include "include_asm.h"
#include "audio.h"

s32 D_800CD148;

s32 D_800CDE48;

s32 D_800CD15C;

s32 D_800CD160;

s32 D_800CD124;

s32 D_800CD120;

s32 D_800CD128;

s32 D_800CD168;

s32 D_800CDCB0;

s32 D_800CDD24;

s32 D_800CD144;

s32 D_800CD140;

s32 D_800CD164;

s32 D_800CD150;

s32 D_800CDE38;

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_800766C0);

void func_80076BF8(s32 a, s32 b)
{
    s32 *p = func_8003C85C(D_800CCE08);
    s32 *q = D_800CCE34;
    p[0] = b;
    p[0x14 / 4] = 0;
    if (q != 0)
    {
        p[0x14 / 4] = q[0x40 / 4];
    }
    func_800529D8(func_800766C0, a, (s32)p);
}

void func_80076C68(char *a)
{
    D_800C1584 = 1;
    func_80076CF0(a);
}

void func_80076C94(char *a)
{
    D_800C1584 = 0;
    func_80076CF0(a);
}

s32 func_80076CBC(void)
{
    D_800C1584 = 1;
    func_80076D74(ARG(0));
    return 2;
}

void func_80076CF0(char *a)
{
    s32 v;
    func_8009B3A0();
    v = func_80079364(a);
    if (v != -1)
    {
        if (v == D_800CD168)
        {
            if (D_800C1584 == 1)
            {
                func_8007784C(-1);
            }
        }
        else
        {
            func_8009B3A0();
            func_80076D74(v);
        }
    }
}

void func_80076D74(s32 a)
{
    if (D_800C1574 != 0)
    {
        if (a != D_800C1578)
        {
            D_800C1588 = 1;
            D_800C158C = a;
            func_8009B3A0();
        }
    }
    else
    {
        func_800754D4();
        if (D_800CDCB0 != 0)
        {
            func_800738D0();
            if (D_800CDD24 != 0)
            {
                func_80071DC0(D_800CDD24);
            }
            if (strcmp(D_800C15E8 + D_800CD168 * 0x50, D_800C15E8 + a * 0x50) != 0)
            {
                func_80071CDC(D_800CDCB0);
                func_8003C8CC(D_800CDE48, D_800CDCB0);
                D_800CDCB0 = 0;
            }
        }
        D_800CDD24 = 0;
        D_800CD124 = 1;
        D_800CD128 = 0;
        D_800CD168 = -1;
        if (D_800C1590 != 0)
        {
            D_800CD15C = a;
            return;
        }
        D_800C1574 = 1;
        D_800CD15C = 0;
        D_800C1578 = a;
        func_800776C0(0, 0);
    }
}

void func_80076EB8(void)
{
    char buf[64];
    char *p;
    s32 max;
    s32 n;
    if (D_800CD120 == 0)
    {
        max = 0;
        p = D_800C15DC;
        while (strcmp(p, D_800CD198) != 0)
        {
            sprintf(buf, D_80035594, p);
            n = func_80052C10(buf);
            if (max < n)
            {
                max = n;
            }
            p += 0x50;
        }
        D_800CD120 = func_8009BD2C(max, 0, 1);
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80076F54);

void func_8007766C(s32 a, s32 b)
{
    if (D_800CCE34 != 0)
    {
        D_800CDE38 = D_800CCE34[0x40 / 4];
    }
    else
    {
        D_800CDE38 = 0;
    }
    func_800529D8(func_80076F54, a, b);
}

void func_800776C0(s32 a, s32 b)
{
    D_800CDE38 = 0;
    func_800529D8(func_80076F54, a, b);
}

void func_800776F4(void)
{
    while (D_800C1590 != 0 || D_800C1574 != 0 || D_800CD15C != 0 || D_800CD160 != 0)
    {
        VSync(0);
        func_80071F8C();
        func_80052A40();
        func_800516DC(0);
    }
}

void func_80077780(s32 a)
{
    if (a == -1)
    {
        a = 90;
    }
    if (D_800CDCB0 != 0 && D_800CDD24 != 0 && D_800CD128 == 0)
    {
        func_80073B0C(D_800CDCB0, D_800C15F4[D_800CD168][0], 0, a, 3);
        D_800CD128 = 1;
    }
}

s32 func_80077810(void)
{
    s32 v;
    if (D_800CDEFC == 0)
    {
        v = -1;
    }
    else
    {
        v = ARG(0);
    }
    func_80077780(v);
    return 2;
}

void func_8007784C(s32 a)
{
    if (a == -1)
    {
        a = 90;
    }
    if (D_800CDCB0 != 0 && D_800CDD24 != 0)
    {
        func_80073B0C(D_800CDCB0, D_800C15F4[D_800CD168][0], -1, a, 3);
    }
    D_800CD128 = 0;
}

s32 func_800778C8(void)
{
    s32 v;
    if (D_800CDEFC == 0)
    {
        v = -1;
    }
    else
    {
        v = ARG(0);
    }
    func_8007784C(v);
    return 2;
}

s32 func_80077904(void)
{
    if (D_800CD164 == -1)
    {
        return 0;
    }
    return D_800C15C0[D_800CD164][0];
}

s32 func_8007793C(void)
{
    if (D_800CD164 == -1)
    {
        func_8009B3A0();
        return 0;
    }
    return D_800C15C8[D_800CD164][0];
}

s32 func_8007798C(void)
{
    if (D_800CD164 == -1)
    {
        func_8009B3A0();
        return 0;
    }
    return D_800C15B8[D_800CD164][0];
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_800779DC);

void func_80077D28(s32 a, s16 b, s32 c)
{
    s32 v = func_80077DA0(c, func_80074638(a, b, -1));
    if (v != 0)
    {
        func_80073464(a, b, v, -2);
    }
}

s32 func_80077DA0(s32 a, s32 b)
{
    s32 d = csqrt(a) >> 6;
    s32 v;
    if (D_800CDC9C->f23C == 0)
    {
        D_800CDC9C->f23C = 0xED8;
    }
    d -= 0x2BC;
    if (d <= 0)
    {
        d = 1;
    }
    v = b * D_800CDC9C->f23C / d;
    if (b < v)
    {
        v = b;
    }
    if (v < 0)
    {
        v = 0;
    }
    return v;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80077E70);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80077EA4);

void func_80077F74(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 *p = D_800CDC9C->p54;
    s32 x = a - p[0x1F4 / 4];
    s32 y = b - p[0x1F8 / 4];
    s32 z = c - p[0x1FC / 4];
    func_80077EA4(x * x + y * y + z * z, d, e, 0);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80077FF0);

void func_80078044(s32 *a, s32 b, s32 c, s32 d)
{
    func_80077FF0(a[0x1F4 / 4], a[0x1F8 / 4], a[0x1FC / 4], b, c);
    func_80077EA4(a[0x19C / 4], b, c, d);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_800780B8);

s16 func_80078204(s32 *a, s32 b, s32 c)
{
    if (a != 0)
    {
        func_80078044(a, b, c, 0);
    }
    return func_80073464(b, c, -2, -2);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80078260);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80078480);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80078824);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_800789D4);

s32 func_80078B90(s32 n, s32 *mask, s32 c)
{
    s32 i = rand() % n;
    s32 start = i;
    s32 m = *mask;
    while (((m >> i) & 1) || ((c >> i) & 1))
    {
        i++;
        if (i >= n)
        {
            i = 0;
        }
        if (i == start)
        {
            if (c == 0)
            {
                *mask = 0;
                break;
            }
            m = *mask &= c;
        }
    }
    return i;
}

s32 func_80078C70(void)
{
    func_80073464(ARG(0), ARG_S16(1), -1, -2);
    return 2;
}

s32 func_80078CA4(void)
{
    func_80073464(ARG(0), ARG_S16(1), ARG_S16(2), -2);
    return 2;
}

s32 func_80078CDC(void)
{
    func_80073464(ARG(0), ARG_S16(1), ARG_S16(2), ARG_S16(3));
    return 2;
}

s32 func_80078D1C(void)
{
    func_800744B0(ARG(0), ARG_S16(1), ARG_S16(2), ARG_S16(3), ARG_S16(4));
    return 2;
}

s32 func_80078D64(void)
{
    script->result = func_80074638(ARG(0), ARG_S16(1), ARG_S16(2));
    return 2;
}

s32 func_80078DA8(void)
{
    func_80075468(ARG(0), ARG_S16(1));
    return 2;
}

s32 func_80078DD8(void)
{
    func_80073360(ARG(0), ARG_S16(1), 0x7F, 0, 0, 0);
    return 2;
}

s32 func_80078E14(void)
{
    func_800729E0(0, ARG_S16(0));
    func_800729E0(1, ARG_S16(1));
    func_800729E0(2, ARG_S16(2));
    return 2;
}

s32 func_80078E5C(void)
{
    func_80076D74(ARG(0));
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80078E84);

s32 func_80078EB0(void)
{
    func_80097BDC(ARG(0), ARG_U8(1));
    return 2;
}

s32 func_80078EE0(void)
{
    func_80097C30(*(u8 *)&ARG(0));
    return 2;
}

s32 func_80078F08(void)
{
    script->result = func_80097C54();
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80078F2C);

s32 func_80078F58(void)
{
    s32 a = ARG(0);
    s32 b = ARG(1);
    if (a < 0)
    {
        a = 0;
    }
    if (a >= 16)
    {
        a = 15;
    }
    if (b < 0)
    {
        b = 0;
    }
    if (b >= 16)
    {
        b = 15;
    }
    func_80097D18(a, b, ARG(2), ARG(3), ARG(4));
    return 2;
}

s32 func_80078FD4(void)
{
    s32 a = ARG(0);
    s32 b = ARG(1);
    s32 v0;
    s32 v1;
    s32 v2;
    if (a < 0)
    {
        a = 0;
    }
    if (a >= 16)
    {
        a = 15;
    }
    if (b < 0)
    {
        b = 0;
    }
    if (b >= 16)
    {
        b = 15;
    }
    func_80097CBC(a, b, &v0, &v1, &v2);
    switch (ARG(2))
    {
        case 0:
            script->result = v0;
            break;
        case 1:
            script->result = v1;
            break;
        case 2:
            script->result = v2;
            break;
    }
    return 2;
}

void func_800790A4(void)
{
    if (D_800C1574 != 0)
    {
        D_800C1584 = 1;
        return;
    }
    if (D_800CDCB0 != 0)
    {
        if (D_800CD124 != 0)
        {
            func_800734D8(D_800CDCB0, D_800C15F4[D_800CD168][0], -1, -2);
            D_800CD124 = 0;
            return;
        }
        func_8007784C(-1);
    }
}

s32 func_80079138(void)
{
    func_800790A4();
    return 2;
}

s32 func_80079158(void)
{
    if (D_800C1574 == 0)
    {
        func_800738D0();
    }
    return 2;
}

s32 func_80079184(void)
{
    func_80073360(ARG(0), ARG_S16(1), 0x7F, 0, 0, 0);
    return 2;
}

s32 func_800791C0(void)
{
    func_8007514C(ARG(0), ARG_S16(1), ARG_S16(2), ARG_S16(3), ARG_S16(4));
    return 2;
}

s32 func_80079208(void)
{
    script->result = func_800752C4(ARG(0), ARG_S16(1), ARG_S16(2));
    return 2;
}

s32 func_8007924C(void)
{
    script->result = func_80077904();
    return 2;
}

s32 func_80079270(void)
{
    script->result = func_8007793C();
    return 2;
}

s32 func_80079294(void)
{
    script->result = func_8007798C();
    return 2;
}

s32 func_800792B8(void)
{
    func_800754A4();
    return 2;
}

s32 func_800792D8(void)
{
    func_800754D4();
    return 2;
}

s32 func_800792F8(void)
{
    func_80075500(ARG_S16(0), ARG_S16(1));
    return 2;
}

s32 func_80079328(void)
{
    if ((u32)ARG(0) < 3)
    {
        script->result = func_800729C8(ARG(0));
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80079364);

s32 func_800793E0(void)
{
    s32 i;
    s32 **p;
    for (i = 0, p = D_800C1554; i < 8; i++, p++)
    {
        if (*p == 0)
        {
            return i;
        }
    }
    return -1;
}

s32 func_80079418(s32 a)
{
    s32 i;
    s32 **p;
    for (i = 0, p = D_800C1554; i < 8; i++, p++)
    {
        if (*p != 0 && **p == a)
        {
            return i;
        }
    }
    return -1;
}

void func_80079460(s32 id, char *name, char *buf)
{
    sprintf(buf, D_80035604, id & 0xFF, (id >> 8) & 0xFF, (id >> 16) & 0xFF, (u32)id >> 24, name);
}

void func_800794B0(void)
{
    D_800CD150 = 0;
    func_80063528(D_800CDC9C->p54, 0x29, 1, 0);
}

void func_800794E8(s32 a)
{
    D_800CD144 = (11 - a) * 600;
    D_800CD148 = a;
    D_800CD140 = ((12 - a) >> 2) * 180;
}

s32 func_80079538(void)
{
    func_800794E8(ARG(0));
    return 2;
}

s32 func_80079560(void)
{
    script->result = D_800CD148;
    return 2;
}

void func_80079574(void)
{
    s32 v = func_80078B90(10, D_800CD1B0, 0);
    func_80073464(0x31306C62, D_800C1C8C[v], -2, -2);
}

void func_800795C4(void)
{
    s32 v = func_80078B90(8, D_800CD1B4, 0);
    func_80073464(0x4C4C4853, D_800C1CA0[v], -2, -2);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80079614);

s32 func_80079770(void)
{
    char buf[64];
    char *p;
    char *q;
    char *base;
    s32 max = 0;
    s32 n;
    base = D_800C15AC;
    q = base + 0x3C;
    p = base;
    while (strcmp(p, D_800CD198) != 0)
    {
        sprintf(buf, D_80035610, q);
        n = func_80052C10(buf);
        if (max < n)
        {
            max = n;
        }
        q += 0x50;
        p += 0x50;
    }
    func_8009B3A0();
    return max;
}

s32 func_80079810(void)
{
    func_80076698((void *)0x1F80000C);
    return 2;
}

s32 func_80079834(void)
{
    func_80076C68((void *)0x1F80000C);
    return 2;
}

s32 func_80079858(void)
{
    func_80076C94((void *)0x1F80000C);
    return 2;
}

s32 func_8007987C(void)
{
    SsUtAllKeyOff(0);
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_8007989C);

s32 func_80079934(s32 a)
{
    s32 *p = func_8007989C(a);
    s32 v;
    if (p == 0)
    {
        v = -1;
    }
    else
    {
        v = (*p << 12) >> 20;
    }
    return v;
}

s32 func_80079974(s32 a)
{
    s32 *p = func_8007989C(a);
    s32 v;
    if (p == 0)
    {
        v = -1;
    }
    else
    {
        v = *p >> 20;
    }
    return v;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_800799B0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80079ABC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/audio", func_80079B80);
