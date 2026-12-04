/*
 * pad.c: controller input.
 */

#include "frontend.h"

/* Callees in this file and elsewhere. */
s32 func_800536EC(s32 i, s32 *out);
s32 func_80053AD8(s32 i);
void func_80053794(s32 i);

/* Data defined elsewhere. */
extern s32 D_800836A4;
extern u8 D_80084518[];
extern u8 D_80084519[];
extern s32 D_80083CC0[];
extern s32 D_80083CC8[];
extern u8 D_8008453A[];
extern s32 D_8008455C;
extern u8 D_8008451A[];
extern u8 D_8008451B[];
extern u8 D_8008451C[];
extern u8 D_8008451D[];
extern u8 D_8008451E[];
extern u8 D_8008451F[];
extern s32 D_80083C28[];
extern s32 D_80083C30[];
extern s32 D_80010008;
extern s32 D_80084560;
extern s32 D_80084564;

/* Small data placed by the bss blob (or another file); tentative definitions
 * keep the %gp_rel accesses here. */
s32 D_80083C10;
s32 D_80083C68;
s32 D_80083CA4;
s32 D_80083BFC;
s32 D_80083CF0;
s32 D_80083C6C;
s32 D_80083B60;
s32 D_80083B64;
s32 D_80083B68;
s32 D_80083B6C;
s32 D_80083B70;
s32 D_80083B74;
s32 D_80083BDC;
s32 D_80083CAC;
s32 D_80083CB0;
s32 D_80083CB4;
s32 D_80083CB8;

/* Small data owned by this file, in address order. */
s32 D_80083748 = 0;
s32 D_8008374C = 0;
s32 D_80083750 = 0;
s32 D_80083754 = -1;

void func_800536A0(s32 a, s32 b)
{
    D_80083B60 = a;
    D_80083B64 = b;
}
void func_800536B0(s32 a, s32 b, s32 c, s32 d)
{
    D_80083B68 = a;
    D_80083B6C = b;
    D_80083B70 = c;
    D_80083B74 = d;
}
void func_800536C8(s32 i, s32 a, s32 b)
{
    D_80083CC0[i] = a;
    D_80083CC8[i] = b;
}
s32 func_800536EC(s32 i, s32 *out)
{
    s8 *p;

    func_80053794(i);
    out[0] = D_80083CC0[i];
    out[1] = D_80083CC8[i];
    out[2] = -0x100;
    p = (s8 *)(&D_80083B60)[i];
    if (p[0] == 0 && p[1] == 0x12)
    {
        out[2] = ~p[3] & 0xC;
    }
}
void func_80053794(s32 i)
{
    s8 *p;

    p = (s8 *)(&D_80083B60)[i];
    if (p[0] == 0 && p[1] == 0x12)
    {
        D_80083CC0[i] += p[4] * 2;
        D_80083CC8[i] += ((s8 *)(&D_80083B60)[i])[5] * 2;
        if (D_80083CC0[i] >= D_80083B6C)
        {
            D_80083CC0[i] = D_80083B6C - 1;
        }
        if (D_80083CC0[i] < D_80083B68)
        {
            D_80083CC0[i] = D_80083B68;
        }
        if (D_80083CC8[i] >= D_80083B74)
        {
            D_80083CC8[i] = D_80083B74 - 1;
        }
        if (D_80083CC8[i] < D_80083B70)
        {
            D_80083CC8[i] = D_80083B70;
        }
    }
}

s32 func_80053888(s32 i, s32 a)
{
    s32 v;
    s32 t;

    v = 0;

    if (((&D_80083BC8)[i] & a) == 0)
    {
        t = (&D_80083D00)[i] & a;
        v = t != 0;
    }
    return v;
}
s32 func_800538C8(s32 i, s32 a)
{
    s32 v;
    s32 t;

    v = 0;

    if (((&D_80083BC8)[i] & a) != 0)
    {
        t = (&D_80083D00)[i] & a;
        v = t == 0;
    }
    return v;
}
s32 func_80053908(s32 a)
{
    s32 v;
    s32 t;

    v = 0;

    if ((D_80083CF0 & a) == 0)
    {
        t = D_80083C6C & a;
        v = t != 0;
    }
    return v;
}
s32 func_80053934(s32 a)
{
    s32 v;
    s32 t;

    v = 0;

    if ((D_80083CF0 & a) != 0)
    {
        t = D_80083C6C & a;
        v = t == 0;
    }
    return v;
}
void func_80053960(void)
{
}
void func_80053968(s32 a)
{
    D_80083BFC = a;
}
void func_80053974(void)
{
    s32 i;

    D_80083BDC = -1;
    InitPAD(D_80084518, 0x22, D_80084518 + 0x22, 0x22);
    D_80083BFC = 0;
    func_80053960();
    func_800536A0((s32)D_80084518, (s32)(D_80084518 + 0x22));
    func_800536B0(0, 0x200, 0, 0xF0);
    func_800536B0(0, 0x200, 0, 0xF0);
    func_800536C8(0, 0x100, 0x78);
    func_800536C8(1, 0x100, 0x78);
    StartPAD();
    InitCARD(1);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    D_80084564 = 0;
    D_80084560 = 0;
    D_8008455C = 0;
    for (i = 0; i < 0x22; i++)
    {
        D_8008453A[i] = 0xFF;
        D_80084518[i] = 0xFF;
    }
    D_801BB2D8[0][0] = D_801BB2D8[1][0] = -0x7F;
    D_801BB2D8[0][1] = D_801BB2D8[1][1] = 0x7F;
    D_801BB2D8[0][3] = D_801BB2D8[1][3] = 0x7F;
    D_801BB2D8[0][2] = D_801BB2D8[1][2] = -0x7F;
}
s32 func_80053AD8(s32 i)
{
    s32 c;

    if (D_80084518[i * 0x22] == 0)
    {
        c = D_80084519[i * 0x22];
        if (c == 0x41)
        {
            return 2;
        }
        if (c == 0x12)
        {
            return 1;
        }
        if (c == 0x73)
        {
            return 3;
        }
    }
    return 0;
}

s32 func_80053B40(s32 x, s32 axis)
{
    s32 *range;
    s32 center;
    s32 hi;
    s32 lo;

    center = D_801BACE0[axis];
    range = &D_801BB2D8[(axis >> 1) & 1][(axis & 1) * 2];
    hi = range[1] - center - 40;
    x -= center;
    if (hi <= 0)
    {
        return 0;
    }
    lo = range[0] - center + 40;
    if (lo >= 0)
    {
        return 0;
    }
    if (x >= -40 && x <= 40)
    {
        x = 0;
    }
    if (x != 0)
    {
        if (x > 0)
        {
            x -= 40;
            x = x * 127 / hi;
        }
        else
        {
            x += 40;
            x = x * -127 / lo;
        }
    }
    if (x > 127)
    {
        x = 127;
    }
    if (x < -127)
    {
        x = -127;
    }
    return x;
}
s32 func_80053C70(s32 port)
{
    s32 t[5];
    s32 buttons;
    s32 i;
    s32 v;

    if (port == 1 && func_80053AD8(0) != 0)
    {
        return 0;
    }
    func_800536EC(port, &D_8008455C);
    switch (func_80053AD8(port))
    {
        case 2:
            buttons = (D_8008451A[port * 0x22] << 8) + D_8008451B[port * 0x22];
            *(s32 *)((u8 *)D_80083C04 + 0x70) = 0;
            *(s32 *)((u8 *)D_80083C04 + 0x78) = 0;
            *(s32 *)((u8 *)D_80083C04 + 0x74) = 0;
            *(s32 *)((u8 *)D_80083C04 + 0x7C) = 0;
            return buttons ^ 0xFFFF;
        case 1:
            D_80083C28[port] = (&D_8008455C)[0];
            D_80083C30[port] = (&D_8008455C)[1];
            return (&D_8008455C)[2];
        case 4:
            i = port * 0x22;
            t[0] = D_8008451B[i] & 2;
            t[1] = D_8008451B[i] & 0x10;
            t[2] = D_8008451B[i] & 0x80;
            t[3] = D_8008451B[i] & 4;
            t[4] = D_8008451B[i] & 8;
            D_8008451B[i] &= 0x61;
            D_8008451B[i] |= t[2] >> 6;
            D_8008451B[i] |= t[4] << 1;
            D_8008451B[i] |= t[3] << 5;
            D_8008451B[i] |= t[0] << 1;
            D_8008451B[i] |= t[1] >> 1;
            func_8003D13C();
        case 3:
            buttons = (D_8008451A[port * 0x22] << 8) + D_8008451B[port * 0x22];
            D_80083CAC = D_8008451E[port * 0x22] - 0x80;
            *(s32 *)((u8 *)D_80083C04 + 0x70) = func_80053B40(D_80083CAC, 0);
            v = 0x80 - D_8008451F[port * 0x22];
            D_80083CB0 = v;
            *(s32 *)((u8 *)D_80083C04 + 0x74) = func_80053B40(v, 1);
            func_8003D13C();
            func_8003D13C();
            v = D_8008451C[port * 0x22] - 0x80;
            D_80083CB4 = v;
            *(s32 *)((u8 *)D_80083C04 + 0x78) = func_80053B40(v, 2);
            v = 0x80 - D_8008451D[port * 0x22];
            D_80083CB8 = v;
            *(s32 *)((u8 *)D_80083C04 + 0x7C) = func_80053B40(v, 3);
            if (D_80010008 != 0)
            {
                *(s32 *)((u8 *)D_80083C04 + 0x70) = 0;
                *(s32 *)((u8 *)D_80083C04 + 0x78) = 0;
                *(s32 *)((u8 *)D_80083C04 + 0x74) = 0;
                *(s32 *)((u8 *)D_80083C04 + 0x7C) = 0;
            }
            return buttons ^ 0xFFFF;
        case 0:
        default:
            return 0;
    }
}
s32 D_80083D00;
s32 D_80083BC8;
s32 D_80083B58;
s32 D_80083B5C;
extern s16 D_800100B2;
extern u8 D_801BBE68[];
s32 func_80053C70(s32 port);
void func_80054484(void);
s32 func_800544FC(void);

/* Fields of GameState used by the pad code. */
typedef struct GamePad
{
    /* 0x000 */ u8 unk0[0x54];
    /* 0x054 */ s32 unk54;
    /* 0x058 */ u8 unk58[0x60 - 0x58];
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 unk64[0x70 - 0x64];
    /* 0x070 */ s32 stickX;
    /* 0x074 */ s32 stickY;
    /* 0x078 */ s32 stick2X;
    /* 0x07C */ s32 stick2Y;
    /* 0x080 */ u8 unk80[0x90 - 0x80];
    /* 0x090 */ s32 unk90;
    /* 0x094 */ u8 unk94[0x164 - 0x94];
    /* 0x164 */ s16 unk164;
    /* 0x166 */ u8 unk166[0x260 - 0x166];
    /* 0x260 */ s32 unk260;
    /* 0x264 */ u8 unk264[0x2B4 - 0x264];
    /* 0x2B4 */ s32 pad;
    /* 0x2B8 */ s32 padOld;
    /* 0x2BC */ s32 unk2BC;
    /* 0x2C0 */ u8 unk2C0[0x328 - 0x2C0];
    /* 0x328 */ s32 unk328;
} GamePad;

/* D_80083D00 read as a struct member (gives the original aliasing). */
typedef struct PadHeld
{
    s32 held;
} PadHeld;

#define HELD          (((PadHeld *)&D_80083D00)->held)
#define GP            ((GamePad *)D_80083C04)
#define GS(type, off) (*(type *)((u8 *)D_80083C04 + (off)))

void func_80053FD8(void)
{
    s32 i;
    s32 up;
    s32 down;
    s32 t;
    u32 b;
    s32 c;

    for (i = 0; i < 2; i++)
    {
        (&D_80083BC8)[i] = (&D_80083D00)[i];
        (&D_80083D00)[i] = func_80053C70(i);
    }
    if (D_80083CA4 == 1)
    {
        if (D_80083C04 != NULL && GP->unk328 == 0 && (D_80083D00 != 0 || ((&D_80083D00)[1] & 0x100)))
        {
            D_80083C04->unk260 = -2;
        }
        D_80083D00 = (s16)func_800544FC();
    }
    else
    {
        func_80054484();
    }
    if (D_80083C04 != NULL)
    {
        b = D_80083C04->unk164 != 0;
        if (D_80083B58 ? (c = b ^ 1) : b)
        {
            if (D_80083C04->unk164 != 0)
            {
                D_80083B5C = D_80083D00;
            }
            else
            {
                D_80083D00 |= D_80083B5C;
                D_80083BC8 |= D_80083D00;
            }
        }
        D_80083B58 = D_80083C04->unk164;
        if (D_80083C04 != NULL)
        {
            if (D_80083C04->unk260 == 999 || D_80083C04->unk164 != 0)
            {
                if ((GP != NULL ? GP->stickX : 0) < -100)
                {
                    D_80083D00 |= 0x8000;
                }
                if (GP->stickX > 100)
                {
                    D_80083D00 |= 0x2000;
                }
                if (GP->stickY > 100)
                {
                    D_80083D00 |= 0x1000;
                }
                if ((GP != NULL ? GP->stickY : 0) < -100)
                {
                    D_80083D00 |= 0x4000;
                }
            }
            if (D_80083C04 != NULL && D_80083C04->unk164 == 0 && D_80083750 == 0 && D_80083C04->frame != 0)
            {
                D_80083D00 = (D_80083D00 & 0xFF00) | D_801BBE68[D_80083D00 & 0xFF];
                if (D_80083748 != 0)
                {
                    D_80083D00 = (D_80083D00 & 0xF0F) | ((D_80083D00 & 0xF000) >> 8) | ((D_80083D00 & 0xF0) << 8);
                    (&D_80083D00)[1] = ((&D_80083D00)[1] & 0xF0F) | (((&D_80083D00)[1] & 0xF000) >> 8) |
                                       (((&D_80083D00)[1] & 0xF0) << 8);
                    D_80083D00 = (D_80083D00 & 0xFFFA) | ((D_80083D00 & 1) << 2) | ((D_80083D00 & 4) >> 2);
                    (&D_80083D00)[1] =
                        ((&D_80083D00)[1] & 0xFFFA) | (((&D_80083D00)[1] & 1) << 2) | (((&D_80083D00)[1] & 4) >> 2);
                    t = GP->stickX;
                    GP->stickX = GS(s32, 0x78);
                    GP->stick2X = t;
                    t = GP->stickY;
                    GP->stickY = GP->stick2Y;
                    GP->stick2Y = t;
                }
                if (D_800100B2 != 0 && D_80083C04->unk54 != 0 &&
                    ((GP->unk90 == 4 && *(s32 *)(D_80083C04->unk54 + 0x298) != 0) || GP->unk90 == 3))
                {
                    GS(s32, 0x74) = -GP->stickY;
                    up = D_80083D00 & 0x1000;
                    down = D_80083D00 & 0x4000;
                    D_80083D00 &= ~0x5000;
                    if (up)
                    {
                        D_80083D00 |= 0x4000;
                    }
                    if (down)
                    {
                        D_80083D00 |= 0x1000;
                    }
                }
            }
        }
    }
    GP->padOld = GP->pad;
    GP->pad = HELD;
    if (D_80083BDC >= 0 || D_8008374C != 0)
    {
        if (!(D_80083D00 & 0x20))
        {
            D_80083D00 = 0;
            return;
        }
        if (GP->unk2BC == 0)
        {
            D_80083D00 &= ~0x20;
        }
        GP->padOld = 0x20;
        GP->pad = 0x20;
    }
}
void func_8005447C(void)
{
}
void func_80054484(void)
{
}
void func_8005448C(void)
{
}
void func_80054494(void)
{
    char buf[0x40];

    sprintf(buf, "level1\\keydemos\\key%d_%d.key", *(s32 *)((s32)D_80083C04 + 0x184), 1);
    D_80083C10 = (s32)func_80050E10((s32)buf);
    D_80083C68 = D_800836A4 / 2;
    if (D_80083C10 == 0)
    {
        D_80083CA4 = 0;
    }
}
s32 func_800544FC(void)
{
    s32 v;
    s32 p;

    v = D_80083C68;
    D_80083C68 = v - 1;
    if (v < 11 || *(s16 *)((s32)D_80083C04 + 0x4E2) != 5)
    {
        *(s32 *)((s32)D_80083C04 + 0x260) = -2;
        return 0;
    }
    p = D_80083C10;
    D_80083C10 = p + 2;
    return *(s16 *)p;
}
