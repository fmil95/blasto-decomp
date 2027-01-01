/*
 * pad.c: controller input and key demos.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "pad.h"

const char D_80035084[] = "level1\\keydemos\\key%d_%d.key";

s8 *D_800CDAA8;

s8 *D_800CDAAC;

s32 D_800CDAB0;

s32 D_800CDAB4;

s32 D_800CDAB8;

s32 D_800CDABC;

s32 D_800CDE5C;

s32 D_800CDD80;

s32 D_800CDC7C;

s32 D_800CDC4C;

s16 *D_800CDCB8;

s32 D_800CDD70;

s32 D_800CDDEC;

s32 func_80060580(void)
{
    s32 r;

    if (D_800CDEFC == 2)
    {
        r = strncmp((char *)&ARG(0) + 4, (char *)(*(u8 **)(D_800CDC64 + 0x54) + 0x1C), ARG(1)) == 0;
    }
    else
    {
        r = strcmp((char *)&ARG(0) + 4, (char *)(*(u8 **)(D_800CDC64 + 0x54) + 0x1C)) == 0;
    }
    script->result = r;
    return 2;
}

s32 func_800605F8(void)
{
    s32 v = *(u8 *)&SCRATCH1;

    (D_800CDC9C + SCRATCH0)[0x430] = v;
    script->result = v;
    func_80056410(v);
    return 2;
}

s32 func_80060638(void)
{
    script->result = (D_800CDC9C + SCRATCH0)[0x430];
    return 2;
}

s32 func_80060664(void)
{
    *(void (**)(void))(D_800CDC64 + 0x90) = func_8004BE64;
    script->result = 0;
    return 2;
}

s32 func_80060684(void)
{
    u8 *p = D_800CDC64;

    if (*(void (**)(void))(p + 0x90) == func_8004BE64)
    {
        *(s32 *)(p + 0x90) = 0;
    }
    script->result = 0;
    return 2;
}

s32 func_800606B4(void)
{
    s32 v = SCRATCH0;

    script->result = v;
    *(s32 *)(D_800CDC64 + 0x36C) = v;
    return 2;
}

s32 func_800606D4(void)
{
    s32 v;

    *(void (**)(void))(D_800CDC64 + 0x90) = func_8004BE64;
    v = F64(0x36C) | SCRATCH0;
    script->result = v;
    F64(0x36C) = v;
    return 2;
}

s32 func_8006070C(void)
{
    s32 v = F64(0x36C) & ~SCRATCH0;

    script->result = v;
    F64(0x36C) = v;
    return 2;
}

s32 func_80060738(void)
{
    script->result = func_80040CE8();
    return 2;
}

s32 func_8006075C(void)
{
    *(s16 *)(D_800CDC64 + 0x1F4) = ARG(0);
    *(s16 *)(D_800CDC64 + 0x1F6) = ARG(1);
    *(s16 *)(D_800CDC64 + 0x1F8) = ARG(2);
    script->result = 1;
    return 2;
}

s32 func_800607A4(void)
{
    *(s16 *)(D_800CDC64 + 0x1FC) = ARG(0);
    *(s16 *)(D_800CDC64 + 0x1FE) = ARG(1);
    *(s16 *)(D_800CDC64 + 0x200) = ARG(2);
    script->result = 1;
    return 2;
}

s32 func_800607EC(void)
{
    F64(0x148) = ARG(0);
    F64(0x14C) = ARG(1);
    F64(0x150) = ARG(2);
    script->result = 1;
    return 2;
}

s32 func_80060834(void)
{
    u8 *p = D_800CDC64;
    s16 v = SCRATCH0;

    *(s16 *)(p + 0x144) = v;
    script->result = v;
    return 2;
}

s32 func_80060860(void)
{
    u8 *p = D_800CDC64;
    s32 v = SCRATCH0;

    *(s32 *)(p + 0x158) = v;
    script->result = v;
    return 2;
}

s32 func_80060884(void)
{
    script->result = (s32)D_800CDC64 - 0x10;
    return 2;
}

s32 func_800608A0(void)
{
    script->result = func_8007A3B4(SCRATCH0, SCRATCH1);
    return 2;
}

s32 func_800608D4(void)
{
    script->result = func_8007A334(SCRATCH0, SCRATCH1);
    return 2;
}

s32 func_80060908(void)
{
    script->result = func_8007A350(SCRATCH0);
    return 2;
}

s32 func_80060934(void)
{
    script->result = func_8007A368(SCRATCH0);
    return 2;
}

s32 func_80060960(void)
{
    script->result = func_8007A390(SCRATCH0);
    return 2;
}

s32 func_8006098C(void)
{
    script->result = func_8007A3B4(SCRATCH0, SCRATCH1);
    return 2;
}

s32 func_800609C0(void)
{
    script->result = func_8007A5E0(D_800CDC64 - 0x10);
    return 2;
}

s32 func_800609EC(void)
{
    script->result = func_8007A5EC(D_800CDC64 - 0x10, SCRATCH0, SCRATCH1);
    return 2;
}

s32 func_80060A28(void)
{
    u8 *g = D_800CDC9C;
    s32 v;

    switch (*(s32 *)(g + 0x90))
    {
        case 4:
            v = 3;
            break;
        case 3:
            v = 2;
            break;
        default:
            v = *(u32 *)(*(u8 **)(g + 0x54) + 0x60) != 0;
            break;
    }
    func_8007A3B4(v, 0);
    func_8007A5EC(H54, v, 0);
    script->result = v;
    return 2;
}

s32 func_80060AB8(void)
{
    return 2;
}

s32 func_80060AC0(void)
{
    return 2;
}

s32 func_80060AC8(void)
{
    return 2;
}

s32 func_80060AD0(void)
{
    return 2;
}

s32 func_80060AD8(void)
{
    return 2;
}

s32 func_80060AE0(void)
{
    return 2;
}

s32 func_80060AE8(void)
{
    return 2;
}

void func_80060AF0(u8 *a0, s32 a1, s32 a2, s32 a3, u8 a4)
{
    s32 v = (a1 & 0xFF) | ((a2 & 0xFF) << 8) | ((a3 & 0xFF) << 16);

    *(s32 *)(a0 + 0x280) = v;
    if (a4 != 0)
    {
        *(s32 *)(a0 + 0x280) = v | 0x2000000;
    }
}

s32 func_80060B2C(void)
{
    func_80060AF0(D_800CDC64 - 0x10, *(u8 *)&ARG(0), *(u8 *)&ARG(1), *(u8 *)&ARG(2), *(u8 *)&ARG(3));
    return 2;
}

void func_80060B78(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    *(s32 *)(D_800CDC9C + 0x4A4) = a0;
    *(s32 *)(D_800CDC9C + 0x4A8) = a1;
    *(s32 *)(D_800CDC9C + 0x4AC) = a2;
    *(s32 *)(D_800CDC9C + 0x4B0) = a4;
}

s32 func_80060B98(void)
{
    F9C(0x4A4) = F9C(0x494);
    F9C(0x4A8) = F9C(0x498);
    F9C(0x4AC) = F9C(0x49C);
    F9C(0x4B0) = F9C(0x4A0);
    *(s16 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x39A) = 0;
    return 1;
}

s32 func_80060BD4(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 same = 0;

    if (F9C(0x4A4) == F9C(0x494) && F9C(0x4A8) == F9C(0x498) && F9C(0x4AC) == F9C(0x49C))
    {
        same = F9C(0x4B0) == F9C(0x4A0);
    }
    F9C(0x494) = a0;
    F9C(0x498) = a1;
    F9C(0x49C) = a2;
    F9C(0x4A0) = a3;
    if (same)
    {
        func_80060B98();
    }
    return 1;
}

s32 func_80060C6C(void)
{
    script->result = F9C(0x4A4);
    func_80060B78(ARG(0), ARG(1), ARG(2), ARG(3), ARG(4));
    return 2;
}

s32 func_80060CC8(void)
{
    func_80060B98();
    return 2;
}

void func_80060CE8(s32 a0, s32 a1, s32 a2, s32 a3)
{
    *(s32 *)(D_800CDC9C + 0x4B4) = a0;
    *(s32 *)(D_800CDC9C + 0x4B8) = a1;
    *(s32 *)(D_800CDC9C + 0x4BC) = a2;
    *(s32 *)(D_800CDC9C + 0x4C0) = a3;
}

void func_80060D08(void)
{
    F9C(0x4B4) = 0x400;
    F9C(0x4B8) = 0xC00;
    F9C(0x4BC) = 0x400;
    F9C(0x4C0) = 0x100;
}

s32 func_80060D30(void)
{
    func_80060CE8(ARG(0), ARG(1), ARG(2), ARG(3));
    return 2;
}

s32 func_80060D70(void)
{
    func_80060D08();
    return 2;
}

s32 func_80060D90(void)
{
    u8 *p = *(u8 **)(D_800CDC9C + 0x58);

    script->result = *(s16 *)(p + 0x394);
    *(s16 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x394) = 9;
    *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x54) = (s32)(D_800CDC64 - 0x10);
    return 2;
}

s32 func_80060DD8(void)
{
    script->result = *(s16 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x394);
    func_80060E0C();
    return 2;
}

void func_80060E0C(void)
{
    u8 *e = D_800CDC9C;
    u8 *b;

    *(s32 *)(*(u8 **)(e + 0x58) + 0x2C) = *(s32 *)(e + 0x54);
    *(s32 *)(e + 0x14) = (*(s32 *)(*(u8 **)(e + 0x58) + 0x1F4) = *(s32 *)(*(u8 **)(*(u8 **)(e + 0x58) + 0x54) + 0x1F4));
    *(s32 *)(e + 0x18) = (*(s32 *)(*(u8 **)(e + 0x58) + 0x1F8) = *(s32 *)(*(u8 **)(*(u8 **)(e + 0x58) + 0x54) + 0x1F8));
    *(s32 *)(e + 0x1C) = (*(s32 *)(*(u8 **)(e + 0x58) + 0x1FC) = *(s32 *)(*(u8 **)(*(u8 **)(e + 0x58) + 0x54) + 0x1FC));
    D_801F20A8 = *(s32 *)(e + 0x4B0);
    b = *(u8 **)(e + 0x58);
    D_800CCCD0 = -1;
    *(u8 **)(b + 0x54) = 0;
    *(s16 *)(*(u8 **)(e + 0x58) + 0x394) = 1;
}

s32 func_80060EB0(void)
{
    script->result = 0;
    return 2;
}

void func_80060EBC(void)
{
}

s32 func_80060EC4(Actor *a0, s32 a1, s32 a2)
{
    s32 r;

    a0->hp -= a2;
    if ((u8 *)a0 == H54)
    {
        a0->flags |= 0x1000002;
    }
    r = 2;
    if (a0->hp > 0)
    {
        r = 5;
    }
    func_8006371C(a0, r, a1);
    script->result = *(s16 *)(D_800CDC64 + 0x3D4);
    return 2;
}

s32 func_80060F48(void)
{
    u8 *base = D_800CDC64;
    s32 mode = D_800CDEFC;
    u8 *p;

    if (mode == 2)
    {
        func_80060EC4((Actor *)(base - 0x10), ARG(1), ARG(0));
    }
    else
    {
        p = base - 0x10;
        func_80060EC4((Actor *)p, (s32)p, ARG(0));
    }
    return 2;
}

void func_80060FA8(s8 *a0, s8 *a1)
{
    D_800CDAA8 = a0;
    D_800CDAAC = a1;
}

void func_80060FB8(s32 a0, s32 a1, s32 a2, s32 a3)
{
    D_800CDAB0 = a0;
    D_800CDAB4 = a1;
    D_800CDAB8 = a2;
    D_800CDABC = a3;
}

void func_80060FD0(s32 i, s32 a1, s32 a2)
{
    D_800CDE10[i] = a1;
    D_800CDE18[i] = a2;
}

s32 func_80060FF4(s32 port, s32 *out)
{
    s8 *c;

    func_8006109C(port);
    out[0] = D_800CDE10[port];
    out[1] = D_800CDE18[port];
    out[2] = -0x100;
    c = CMD(port);
    if (c[0] == 0 && c[1] == 0x12)
    {
        out[2] = ~c[3] & 0xC;
    }
}

void func_8006109C(s32 a0)
{
    s8 *c = CMD(a0);

    if (c[0] == 0 && c[1] == 0x12)
    {
        D_800CDE10[a0] += c[4] * 2;
        D_800CDE18[a0] += CMD(a0)[5] * 2;
        if (D_800CDE10[a0] >= D_800CDAB4)
        {
            D_800CDE10[a0] = D_800CDAB4 - 1;
        }
        if (D_800CDE10[a0] < D_800CDAB0)
        {
            D_800CDE10[a0] = D_800CDAB0;
        }
        if (D_800CDE18[a0] >= D_800CDABC)
        {
            D_800CDE18[a0] = D_800CDABC - 1;
        }
        if (D_800CDE18[a0] < D_800CDAB8)
        {
            D_800CDE18[a0] = D_800CDAB8;
        }
    }
}

s32 func_80061190(s32 a0, s32 a1)
{
    return (D_800CDC08[a0] & a1) == 0 && (D_800CDE80[a0] & a1) != 0;
}

s32 func_800611D0(s32 a0, s32 a1)
{
    return (D_800CDC08[a0] & a1) != 0 && (D_800CDE80[a0] & a1) == 0;
}

s32 func_80061210(s32 a0)
{
    return (D_800CDE5C & a0) == 0 && (D_800CDD80 & a0) != 0;
}

s32 func_8006123C(s32 a0)
{
    return (D_800CDE5C & a0) != 0 && (D_800CDD80 & a0) == 0;
}

void func_80061268(void)
{
}

void func_80061270(s32 a0)
{
    D_800CDC7C = a0;
}

void func_8006127C(void)
{
    s32 i;

    D_800CDC4C = -1;
    InitPAD((char *)D_800CE058, 0x22, (char *)D_800CE058 + 0x22, 0x22);
    D_800CDC7C = 0;
    func_80061268();
    func_80060FA8((s8 *)D_800CE058, (s8 *)D_800CE058 + 0x22);
    func_80060FB8(0, 0x200, 0, 0xF0);
    func_80060FB8(0, 0x200, 0, 0xF0);
    func_80060FD0(0, 0x100, 0x78);
    func_80060FD0(1, 0x100, 0x78);
    StartPAD();
    InitCARD(1);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    i = 0;
    D_800CE0A4 = 0;
    D_800CE0A0 = 0;
    D_800CE09C = 0;
    do
    {
        D_800CE07A[i] = 0xFF;
        ((u8 *)D_800CE058)[i] = 0xFF;
        i++;
    } while (i < 0x22);
    D_801F4060[4] = -0x7F;
    D_801F4060[0] = -0x7F;
    D_801F4060[5] = 0x7F;
    D_801F4060[1] = 0x7F;
    D_801F4060[7] = 0x7F;
    D_801F4060[3] = 0x7F;
    D_801F4060[6] = -0x7F;
    D_801F4060[2] = -0x7F;
}

s32 func_800613E0(s32 port)
{
    s32 i = port * 0x22;

    if (((u8 *)D_800CE058)[i] == 0)
    {
        if (((u8 *)D_800CE058)[i + 1] == 0x41)
        {
            return 2;
        }
        if (((u8 *)D_800CE058)[i + 1] == 0x12)
        {
            return 1;
        }
        if (((u8 *)D_800CE058)[i + 1] == 0x73)
        {
            return 3;
        }
    }
    return 0;
}

s32 func_80061448(s32 val, s32 port)
{
    s32 c = D_801F3948[port];
    s32 *lim = (s32 *)(((port << 3) & 0x10) + (s32)D_801F4060 + ((port & 1) << 3));
    s32 hi = lim[1] - c - 0x28;
    s32 lo;

    val -= c;
    if (hi <= 0)
    {
        return 0;
    }
    lo = lim[0] - c + 0x28;
    if (lo >= 0)
    {
        return 0;
    }
    if ((u32)(val + 0x28) < 0x51)
    {
        val = 0;
    }
    if (val != 0)
    {
        if (val > 0)
        {
            val -= 0x28;
            val = val * 127 / hi;
        }
        else
        {
            val += 0x28;
            val = val * -127 / lo;
        }
    }
    if (val >= 0x80)
    {
        val = 0x7F;
    }
    if (val < -0x7F)
    {
        val = -0x7F;
    }
    return val;
}
s32 D_800CDDF0;
s32 D_800CDDF4;
s32 D_800CDDF8;
s32 D_800CDDFC;
extern s32 D_800CDCD0[];
extern s32 D_800CDCE0[];
extern s32 D_80010008;
extern void func_8009B3A0(void);

s32 func_80061578(s32 port)
{
    s32 buttons;
    s32 v;
    s32 bits[5];

    if (port == 1 && func_800613E0(0) != 0)
    {
        return 0;
    }
    func_80060FF4(port, &D_800CE09C);
    switch (func_800613E0(port))
    {
        case 2:
            buttons = (D_800CE058[port][2] << 8) + D_800CE058[port][3];
            F9C(0x70) = 0;
            F9C(0x78) = 0;
            F9C(0x74) = 0;
            F9C(0x7C) = 0;
            return buttons ^ 0xFFFF;
        case 1:
            D_800CDCD0[port] = (&D_800CE09C)[0];
            D_800CDCE0[port] = (&D_800CE09C)[1];
            return (&D_800CE09C)[2];
        case 4:
            bits[0] = D_800CE058[port][3] & 2;
            bits[1] = D_800CE058[port][3] & 0x10;
            bits[2] = D_800CE058[port][3] & 0x80;
            bits[3] = D_800CE058[port][3] & 4;
            bits[4] = D_800CE058[port][3] & 8;
            D_800CE058[port][3] &= 0x61;
            D_800CE058[port][3] |= bits[2] >> 6;
            D_800CE058[port][3] |= bits[4] << 1;
            D_800CE058[port][3] |= bits[3] << 5;
            D_800CE058[port][3] |= bits[0] << 1;
            D_800CE058[port][3] |= bits[1] >> 1;
            func_8009B3A0();
        case 3:
            buttons = (D_800CE058[port][2] << 8) + D_800CE058[port][3];
            v = D_800CE058[port][6] - 0x80;
            D_800CDDF0 = v;
            F9C(0x70) = func_80061448(v, 0);
            v = 0x80 - D_800CE058[port][7];
            D_800CDDF8 = v;
            F9C(0x74) = func_80061448(v, 1);
            func_8009B3A0();
            func_8009B3A0();
            v = D_800CE058[port][4] - 0x80;
            D_800CDDF4 = v;
            F9C(0x78) = func_80061448(v, 2);
            v = 0x80 - D_800CE058[port][5];
            D_800CDDFC = v;
            F9C(0x7C) = func_80061448(v, 3);
            if (D_80010008 != 0)
            {
                F9C(0x70) = 0;
                F9C(0x78) = 0;
                F9C(0x74) = 0;
                F9C(0x7C) = 0;
            }
            return buttons ^ 0xFFFF;
        case 0:
            break;
    }
    return 0;
}

s32 D_800CDE80[2];

s32 D_800CDC08[2];

s32 D_800CDAA0;

s32 D_800CDAA4;

s32 D_800CCFCC;

s32 D_800CCFC4;

s32 D_800CCFC8;

void func_800618E0(void)
{
    s32 i;
    s32 v;
    s32 a;
    s32 c;
    s32 t;
    u8 *g;
    u8 *g2;
    s32 u;

    for (i = 0; i < 2; i++)
    {
        D_800CDC08[i] = D_800CDE80[i];
        D_800CDE80[i] = func_80061578(i);
    }
    if (D_800CDDEC == 1)
    {
        if (D_800CDC9C != NULL && F9C(0x328) == 0 && (D_800CDE80[0] != 0 || (D_800CDE80[1] & 0x100)))
        {
            F9C(0x260) = -2;
        }
        D_800CDE80[0] = func_80061E04();
    }
    else
    {
        func_80061D8C();
    }
    if (D_800CDC9C == NULL)
    {
        goto tail;
    }
    if ((*(s16 *)(D_800CDC9C + 0x164) != 0) ^ (D_800CDAA0 != 0))
    {
        if (*(s16 *)(D_800CDC9C + 0x164) != 0)
        {
            D_800CDAA4 = D_800CDE80[0];
        }
        else
        {
            D_800CDE80[0] |= D_800CDAA4;
            D_800CDC08[0] |= D_800CDE80[0];
        }
    }
    D_800CDAA0 = *(s16 *)(D_800CDC9C + 0x164);
    if (D_800CDC9C == NULL)
    {
        goto tail;
    }
    if (F9C(0x260) == 999 || *(s16 *)(D_800CDC9C + 0x164) != 0)
    {
        if (F9C(0x70) < -100)
        {
            D_800CDE80[0] |= 0x8000;
        }
        if (F9C(0x70) > 100)
        {
            D_800CDE80[0] |= 0x2000;
        }
        if (F9C(0x74) > 100)
        {
            D_800CDE80[0] |= 0x1000;
        }
        if (F9C(0x74) < -100)
        {
            D_800CDE80[0] |= 0x4000;
        }
    }
    g = D_800CDC9C;
    if (g == NULL || *(s16 *)(g + 0x164) != 0 || D_800CCFCC != 0 || *(s32 *)(g + 0x60) == 0)
    {
        goto tail;
    }
    D_800CDE80[0] = (D_800CDE80[0] & 0xFF00) | D_801F6F08[D_800CDE80[0] & 0xFF];
    if (D_800CCFC4 != 0)
    {
        D_800CDE80[0] = (D_800CDE80[0] & 0xF0F) | ((D_800CDE80[0] & 0xF000) >> 8) | ((D_800CDE80[0] & 0xF0) << 8);
        D_800CDE80[1] = (D_800CDE80[1] & 0xF0F) | ((D_800CDE80[1] & 0xF000) >> 8) | ((D_800CDE80[1] & 0xF0) << 8);
        D_800CDE80[0] = (D_800CDE80[0] & 0xFFFA) | ((D_800CDE80[0] & 1) << 2) | ((D_800CDE80[0] & 4) >> 2);
        D_800CDE80[1] = (D_800CDE80[1] & 0xFFFA) | ((D_800CDE80[1] & 1) << 2) | ((D_800CDE80[1] & 4) >> 2);
        u = *(s32 *)(g + 0x70);
        *(s32 *)(g + 0x70) = *(s32 *)(g + 0x78);
        *(s32 *)(g + 0x78) = u;
        u = *(s32 *)(g + 0x74);
        *(s32 *)(g + 0x74) = *(s32 *)(g + 0x7C);
        *(s32 *)(g + 0x7C) = u;
    }
    if (D_800100B2 == 0 || H54 == NULL)
    {
        goto tail;
    }
    if ((F9C(0x90) == 4 && *(s32 *)(H54 + 0x298) != 0) || F9C(0x90) == 3)
    {
        F9C(0x74) = -F9C(0x74);
        v = D_800CDE80[0];
        D_800CDE80[0] &= ~0x5000;
        a = v & 0x1000;
        c = v & 0x4000;
        if (a != 0)
        {
            D_800CDE80[0] |= 0x4000;
        }
        if (c != 0)
        {
            D_800CDE80[0] |= 0x1000;
        }
    }
tail:
    g2 = D_800CDC9C;
    t = D_800CDC4C;
    F9C(0x2B8) = F9C(0x2B4);
    F9C(0x2B4) = D_800CDE80[0];
    if (t >= 0 || D_800CCFC8 != 0)
    {
        if (!(D_800CDE80[0] & 0x20))
        {
            D_800CDE80[0] = 0;
        }
        else
        {
            if (*(s32 *)(g2 + 0x2BC) == 0)
            {
                D_800CDE80[0] &= ~0x20;
            }
            *(s32 *)(g2 + 0x2B8) = 0x20;
            *(s32 *)(g2 + 0x2B4) = 0x20;
        }
    }
}

void func_80061D84(void)
{
}

void func_80061D8C(void)
{
}

void func_80061D94(void)
{
}

void func_80061D9C(void)
{
    char buf[64];

    sprintf(buf, D_80035084, F9C(0x184), 1);
    D_800CDCB8 = (s16 *)func_80050F08(buf);
    D_800CDD70 = D_800CCDF8 / 2;
    if (D_800CDCB8 == NULL)
    {
        D_800CDDEC = 0;
    }
}

s16 func_80061E04(void)
{
    s32 low = D_800CDD70 < 11;
    s16 *p;

    D_800CDD70--;
    if (low || *(s16 *)(D_800CDC9C + 0x4E2) != 5)
    {
        *(s32 *)(D_800CDC9C + 0x260) = -2;
        return 0;
    }
    p = D_800CDCB8;
    D_800CDCB8 = p + 1;
    return *p;
}

void func_80061E6C(u8 *a0, s32 a1, s32 a2)
{
    u8 *p;

    p = func_8009BDC0(0x14, *(s32 *)(a0 + 0x18) + 1);
    *(u8 **)(a0 + 0x1C) = p;
    func_8009BC28(p, a1, *(s32 *)(a0 + 0x18) * 0x14);
    p = func_8009BD2C(*(s32 *)(a0 + 0x30), 0, 1);
    *(u8 **)(a0 + 0x20) = p;
    func_8009BC28(p, a2, *(s32 *)(a0 + 0x30));
    *(s32 *)(a0 + 0x44) = (*(s32 *)(a0 + 0x44) | 1) & ~2;
}

void func_80061F10(void)
{
}

void func_80061F18(u8 *a0)
{
    s32 f;

    func_8009BD9C(*(s32 *)(a0 + 0x1C));
    *(s32 *)(a0 + 0x1C) = 0;
    func_8009BD9C(*(s32 *)(a0 + 0x20));
    *(s32 *)(a0 + 0x20) = 0;
    f = *(s32 *)(a0 + 0x44);
    f &= ~1;
    f &= ~2;
    *(s32 *)(a0 + 0x44) = f;
}

void func_80061F70(ScriptNode *a0)
{
    a0->unkC++;
    a0->unk8->unk10++;
}

void func_80061F94(ScriptNode *a0)
{
    ScriptNode *n = a0->unk8;

    a0->unkC--;
    n->unk10--;
    if (a0->unkC == 0 && (*(s32 *)((u8 *)a0 + 0x44) & 4))
    {
        func_80061F18((u8 *)a0);
    }
}

u8 *func_80061FF8(char *a0, char *a1)
{
    u8 *n = func_80062294(a0);
    u8 *p;

    if (n == NULL)
    {
        return NULL;
    }
    p = *(u8 **)(n + 8);
    if (p != NULL)
    {
        do
        {
            if (strcmp(p + 0x10, a1) == 0)
            {
                return p;
            }
            p = *(u8 **)p;
        } while (p != NULL);
    }
    return NULL;
}

void func_80062078(s32 a0, u8 *a1)
{
    s32 v = a0 + *(s32 *)(a1 + 0x34);

    func_80061E6C(a1, v, v + *(s32 *)(a1 + 0x2C));
    func_8009BD9C(a0);
    func_800512E8(*(u8 **)(a1 + 8) + 0x24);
}

void func_800620D4(s32 a0, u8 *a1)
{
    *(s32 *)(a1 + 0x34) = *(s32 *)(D_800CCE34 + 0x40);
    func_800529D8(func_80062078, a0, a1);
}
