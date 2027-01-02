/*
 * effects2.c: the status display effects and the scripted effect objects.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "effects.h"
#include "world.h"
#include "spadstack.h"
#include <inline_c.h>

s16 D_800CD432;
s16 D_800CD434;
s16 D_800CD51C;
s16 D_800CD51E;
s32 D_800CD52C;
s16 D_800CD520;
s16 D_800CD522;
s32 D_800CD530;
s32 D_800CD538;
s32 D_800CD53C;
s32 D_800CD534;

extern u8 D_800C4303;
extern u8 D_800C43CA;
extern u8 D_800C43CB;

u8 *D_800CDB04;

/* Where the object is. */
#define FX_POS ((s32 *)(o + 0x1F4))

/* Per-frame effect update for an object, by its effect type. */
void func_80091244(u8 *o)
{
    s32 type;
    s32 shift;
    s32 i;
    s32 tm;
    s32 e;
    s32 pad[8]; // FAKE: unused, but the original frame has it
    u8 *c;

    type = o[0x3AC];
    shift = 0;
    switch (type)
    {
        case 0x01:
        case 0x02:
        case 0x0B:
        case 0x15:
            D_800CDB04 = o;
            SetSpadStack(SPAD_STACK_TOP);
            func_8008FB78(D_800CDB04);
            ResetSpadStack();
            break;
        case 0x64:
            D_800CDB04 = o;
            SetSpadStack(SPAD_STACK_TOP);
            func_80091198((s32)D_800CDB04, 3);
            ResetSpadStack();
            break;
        case 0x06:
        case 0x1C:
            e = func_8008810C(5, FX_POS, 0);
            func_80087A90(e, 0x1E);
            func_80087CB0(e, 0x1E, 0x14, 0x78);
            func_80083C44(0xA, FX_POS, 1, 0);
            break;
        case 0x03:
        case 0x0C:
            func_800879F0(o[0x3F0], FX_POS);
            if ((s16)func_80090A3C(o) == 0)
            {
                for (i = 1; i < 4; i++)
                {
                    func_800877C4(1, (*(s32 *)(o + 0x3F0) << (i * 8)) & 0xFF);
                }
            }
            func_80087A90(o[0x3F0], *(s16 *)(o + 0x39A) = (*(s16 *)(o + 0x39A) += (type == 0xC) ? 2 : 4));
            func_80087CB0(o[0x3F0], 0x96, *(s16 *)(o + 0x394) * 5, *(s16 *)(o + 0x394) * 5);
            break;
        case 0x1F:
            func_800879F0(*(s32 *)(o + 0x3F0), FX_POS);
            e = func_8008810C(5, FX_POS, 0);
            func_80087A90(e, 0x1E);
            func_80087CB0(e, 0, 0, 0x78);
            func_80083C44(0xA, FX_POS, 2, 0);
            break;
        case 0x1E:
            func_800879F0(*(s32 *)(o + 0x3F0), FX_POS);
            e = func_8008810C(5, FX_POS, 0);
            func_80087A90(e, 0x1E);
            func_80087CB0(e, 0x82, 0x78, 0);
            func_80083C44(0xA, FX_POS, 2, 0);
            break;
        case 0x19:
        case 0x1A:
            func_800879F0(*(s32 *)(o + 0x3F0), FX_POS);
            if (!(*(s32 *)(D_800CDC9C + 0x60) & 1))
            {
                e = func_8008810C(5, FX_POS, 0);
                func_80087A90(e, 0x1E);
                if (type == 0x1A)
                {
                    func_80087CB0(e, 0x32, 0x32, 0xC8);
                }
                else
                {
                    func_80087CB0(e, 0x82, 0x78, 0);
                }
            }
            else
            {
                func_80083C44(0xA, FX_POS, 2, 0);
            }
            break;
        case 0x05:
            e = func_8008810C(0xD, FX_POS, 0);
            func_80087A90(e, 0x14);
            tm = *(s32 *)(D_800CDC9C + 0x60) * 0x31;
            func_80087CB0(e, tm & 0xFF, (tm + 0x50) & 0xFF, (tm + 0xA0) & 0xFF);
            break;
        case 0x12:
        case 0x13:
            D_800CDB04 = o;
            SetSpadStack(SPAD_STACK_TOP);
            func_8008FB78(D_800CDB04);
            ResetSpadStack();
            if (*(u16 *)(o + 0x39A) & 2)
            {
                func_800878C0(*(s32 *)(o + 0x3F0));
                *(s32 *)(o + 0x3F0) = 0;
                *(s16 *)(o + 0x39A) = (*(u16 *)(o + 0x39A) & ~2) | 4;
            }
        case 0x0D:
        case 0x0E:
        case 0x0F:
        case 0x10:
        case 0x11:
            func_800879F0(o[0x3F1], FX_POS);
            func_800879F0(o[0x3F0], FX_POS);
            if (!(*(u16 *)(o + 0x39A) & 4))
            {
                if (type == 0xE)
                {
                    shift = 1;
                }
                e = func_8008810C(5, FX_POS, 0);
                func_80087A90(e, 0x1E >> shift);
                func_80087CB0(e, o[0x3AF], o[0x3AE], o[0x3AD]);
            }
            break;
        case 0x1D:
            if (!(*(s32 *)(o + 0xC8) & 0x20))
            {
                D_800CDB04 = *(u8 **)(o + 0x54);
                if (D_800CDB04 != NULL && *(s16 *)(D_800CDB04 + 0x47E) != 0)
                {
                    PushMatrix();
                    SetSpadStack(SPAD_STACK_TOP);
                    func_8008CDB0(D_800CDB04);
                    ResetSpadStack();
                    PopMatrix();
                }
            }
            break;
        case 0x04:
        case 0x1B:
            if (!(*(s32 *)(o + 0xC8) & 0x20) &&
                (*(u8 **)(o + 0x54) != NULL || *(u8 **)(o + 0x58) != NULL || *(u8 **)(o + 0x5C) != NULL))
            {
                D_800CDB04 = o;
                PushMatrix();
                SetSpadStack(SPAD_STACK_TOP);
                c = *(u8 **)(D_800CDB04 + 0x54);
                if (c != NULL && *(s16 *)(c + 0x47E) != 0)
                {
                    func_8008CDB0(c);
                }
                c = *(u8 **)(D_800CDB04 + 0x58);
                if (c != NULL && *(s16 *)(c + 0x47E) != 0)
                {
                    func_8008CDB0(c);
                }
                c = *(u8 **)(D_800CDB04 + 0x5C);
                if (c != NULL && *(s16 *)(c + 0x47E) != 0)
                {
                    func_8008CDB0(c);
                }
                ResetSpadStack();
                PopMatrix();
            }
            func_80083C44(0xA, FX_POS, 2, 0);
            break;
        case 0x07:
            if (!(*(s32 *)(D_800CDC9C + 0x60) & 3))
            {
                func_80083C44(9, FX_POS, 2, 0);
            }
        case 0x08:
            func_800879F0(*(s32 *)(o + 0x3F0), FX_POS);
            break;
        case 0x17:
            func_80083C44(0xA, FX_POS, 2, 0);
            break;
        case 0x0A:
            e = func_8008810C(5, FX_POS, 0);
            func_80087A90(e, 0x1C);
            func_80087CB0(e, 0, 0x78, 0x78);
            func_800879F0(o[0x3F0], FX_POS);
            func_800879F0(o[0x3F1], FX_POS);
            break;
        case 0x14:
            func_800879F0(o[0x3F0], FX_POS);
            func_800879F0(o[0x3F1], FX_POS);
            if (!(*(s32 *)(D_800CDC9C + 0x60) & 3))
            {
                e = func_8008810C(8, FX_POS, 0);
                func_80087A90(e, 0x10);
                func_80087CB0(e, 0, 0, 0x96);
            }
            break;
    }
}

void func_8009191C(void)
{
    D_800CD51C = -3;
    if (D_800CD51E >= -2)
    {
        D_800CD51E = -3;
    }
    D_800CD520 = 0;
    D_800CD522 = 0;
    D_800CD52C = 0;
    D_800CD530 = 0;
    D_800CD534 = 0;
    D_800CD538 = 0;
    D_800CD53C = 0;
    func_8008BB14();
    func_8008B460();
}

void func_8009197C(s32 a, u8 *o, s32 c, u8 *vec, s32 *e, s32 f)
{
    if (o)
    {
        if (*(s32 *)(o + 0x3F0) == 0)
        {
            *(s32 *)(o + 0x3F0) = func_8008810C(c, e, o);
            func_80087A90(*(s32 *)(o + 0x3F0), 3);
            func_80087CB0(*(s32 *)(o + 0x3F0), vec[0], vec[1], vec[2]);
            func_80087584(*(s32 *)(o + 0x3F0), 0);
        }
        else
        {
            if ((*(s32 *)(D_800CDC9C + 0x60) & 7) == 0)
            {
                func_80062E50(func_80062D60(a, D_800CD5D8, D_800CD554, 0), 3, vec[0], vec[1], vec[2]);
            }
            func_80087A90(*(s32 *)(o + 0x3F0), f + 3);
        }
    }
}

/* Initialised data (.data) of this file. */
extern const char D_80035764[];
extern const char D_80035770[];
extern const char D_8003577C[];
extern const char D_80035788[];
extern const char D_80035794[];
extern const char D_800357A0[];
extern char X_800CD288[];
extern char X_800CD290[];
extern char X_800CD298[];
extern char X_800CD2A0[];
extern char X_800CD2A8[];
extern char X_800CD2B0[];
extern char X_800CD2B8[];
extern char X_800CD2C0[];
extern char X_800CD2C8[];
extern char X_800CD2D0[];
extern char X_800CD2D8[];
extern char X_800CD304[];
extern char X_800CD30C[];
extern char X_800CD314[];
extern char X_800CD31C[];
extern char X_800CD324[];
extern char X_800CD32C[];
extern char X_800CD334[];
extern char X_800CD33C[];
extern char X_800CD344[];
extern char X_800CD34C[];
extern char X_800CD354[];
extern char X_800CD35C[];
extern char X_800CD364[];
extern char X_800CD36C[];
extern char X_800CD374[];
extern char X_800CD37C[];
extern char X_800CD384[];
extern char X_800CD388[];
extern char X_800CD390[];
extern char X_800CD398[];
extern char X_800CD39C[];
extern char X_800CD3A4[];
extern char X_800CD3AC[];
extern char X_800CD3B4[];
extern char X_800CD3BC[];
extern char X_800CD3C4[];
extern char X_800CD3CC[];
extern char X_800CD3D4[];

typedef struct
{
    u8 m0[10];
    u16 m1[1];
    u8 m2[4];
} T_D_800C42B0;

EmitDef D_800C3C50[29] = {
    {0x78, 0, 0xA, 3, 0xA, 0x32, 0, 1, 0, 0x80, 0x80, 0x80, 0x32, 3, -10, 0, {0, 0, 2, 0}, 425, X_800CD2D8},
    {0xA, 0xF, 0x14, 0x14, 0x1E, 0x1E, 0, 0, 0, 0x96, 0x96, 0x96, 0x50, 3, 1, 0, {2, 2, 0x19, 0}, 513, D_80035764},
    {0x14, 0, 0x3C, 0x46, 0x96, 0x1E, 0, 2, 2, 0x96, 0x1E, 0x32, 0x32, 4, 10, 0, {2, 2, 0xA, 0}, 1, X_800CD2D0},
    {0x14, 0, 0x50, 0x50, 0x96, 0x1E, 0, 0xA, 0xA, 0x28, 0x96, 0x5A, 0x32, 4, 10, 0, {2, 2, 0xA, 0}, 1, X_800CD2D0},
    {0x28, 0, 0x32, 0x96, 0xC8, 0x1E, 0, 0x64, 0x64, 0x28, 0x96, 0x5A, 0x32, 4, 10, 0, {2, 2, 0xD, 0}, 33, X_800CD2D0},
    {0x14, 0xC, 0xA, 0x14, 0x1E, 0x50, 0, 0, 0, 0x80, 0x80, 0x80, 0x50, 0, -6, 0, {2, 2, 9, 0}, 97, D_80035764},
    {0x23, 0, 0x3C, 0x78, 0x96, 0xC8, 0xC8, 0xF, 0xF, 0x64, 0x64, 0x64, 0x32, 0, 10, 0, {0, 0, 0xA, 0}, 7, X_800CD2C8},
    {0x23, 0, 0x3C, 0x78, 0x96, 0x64, 0x64, 0xA, 0xA, 0x64, 0x64, 0x64, 0x32, 0, 10, 0, {0, 0, 0xA, 0}, 7, X_800CD2C8},
    {0x23, 0, 0x3C, 0x78, 0x96, 0x32, 0x32, 5, 5, 0x1E, 0x14, 0xA, 0x4B, 0, 10, 0, {0, 0, 0xA, 0}, 6, X_800CD2C8},
    {0x1E, 0, 6, 0, 0x19, 0x5A, 0, 0, 0xA, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, {2, 2, 5, 0}, 681, X_800CD2D0},
    {0xA, 0, 6, 0, 0xA, 0x41, 0, 0, 2, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, {2, 2, 0x14, 0}, 41, X_800CD2D0},
    {0x14, 0, 1, 1, 4, 0x37, 0, 0x32, 0x1E, 0x82, 0x69, 0x45, 0x19, 4, -1, 0, {2, 2, 0xA, 0}, 169, X_800CD2D0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x50, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2C0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x50, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2B8},
    {0x14, 0, 5, 5, 0x96, 0x3C, 0, 0x32, 0x32, 0xC8, 0xC8, 0xC8, 0x1E, 0, 10, 0, {2, 2, 0x19, 0}, 33, D_80035764},
    {0x14, 0, 0xA, 0x32, 0x46, 0xF, 0, 2, 2, 0x14, 0x78, 0x14, 0x32, 4, 5, 0, {2, 2, 0xA, 0}, 1025, X_800CD2D0},
    {0xD, 0, 0x19, 0x2D, 0x32, 0x78, 0, 0x32, 0x32, 0, 0x3C, 0xB4, 0x1E, 0, 8, 0, {2, 2, 0xA, 0}, 33, D_80035764},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2B0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2A8},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x6E, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2A0},
    {0xA, 0, 0x14, 0x14, 0x96, 0x28, 0, 0xA, 0xA, 0x14, 0x64, 0x50, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 33, X_800CD2D0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD298},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x6E, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD290},
    {0x14, 0, 0x19, 0x3C, 0x96, 0x3C, 0, 0x32, 0, 0x20, 0x40, 0x58, 0xF, 4, 10, 0, {2, 2, 3, 0}, 2593, D_80035764},
    {0x14, 0, 0xA, 0x1E, 0x96, 0x1E, 0, 8, 8, 0x20, 0x40, 0x58, 0xF, 4, 5, 0, {2, 2, 5, 0}, 1569, D_80035764},
    {0xE, 0, 3, 0xF, 0x82, 0x3C, 0, 0x3C, 0, 0x20, 0x40, 0x58, 0xF, 4, 3, 0, {2, 2, 6, 0}, 2593, D_80035764},
    {0x28, 0, 0x14, 0, 4, 0x32, 0, 0x8C, 0xA, 0x14, 0x80, 0x4E, 0x32, 3, -2, 0, {0, 0, 4, 0}, 169, X_800CD2D8},
    {0x1E, 0, 6, 0, 0x19, 0x5A, 0, 0x8C, 0xA, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, {2, 2, 5, 0}, 681, X_800CD2D0},
    {0x78,
     0,
     0x50,
     0x13,
     0x14,
     0x64,
     0x32,
     0x14,
     0x14,
     0x80,
     0x80,
     0x80,
     0x19,
     5,
     2,
     3,
     {2, 2, 2, 0},
     1153,
     X_800CD288},
};

FxDef D_800C3F7C[40] = {
    {2, 2, 5, 5, {12, 0}, (s32)X_800CD3D4, 537},
    {4, 4, 5, 5, {0, 1}, (s32)X_800CD3CC, 537},
    {2, 2, 5, 5, {0, 262145}, (s32)D_800357A0, 1},
    {0, 0, 5, 5, {43646978, 131072}, (s32)X_800CD3C4, 1281},
    {0, 0, 5, 5, {0, 131072}, (s32)X_800CD3C4, 1025},
    {0, 0, 5, 5, {393235, 131072}, (s32)X_800CD3C4, 3089},
    {4, 2, 5, 5, {327695, -131072}, (s32)X_800CD3BC, 97},
    {0, 0, 5, 5, {655367, 262145}, (s32)D_80035794, 97},
    {4, 2, 5, 5, {983048, -131070}, (s32)X_800CD3BC, 2129},
    {0, 0, 5, 5, {983048, 262144}, (s32)D_80035794, 2129},
    {4, 2, 5, 5, {983048, 2}, (s32)X_800CD3B4, 2073},
    {2, 2, 5, 5, {43646982, 327681}, (s32)D_80035788, 3073},
    {4, 2, 5, 5, {0, 2}, (s32)X_800CD3AC, 531},
    {4, 2, 5, 5, {1310726, 1}, (s32)X_800CD3A4, 2073},
    {0, 0, 5, 5, {0, 524289}, (s32)X_800CD39C, 65},
    {1, 4, 5, 5, {0, 0}, (s32)X_800CD398, 1},
    {4, 2, 5, 5, {43646982, 2}, (s32)X_800CD390, 2579},
    {0, 0, 5, 5, {43646983, 0}, (s32)X_800CD388, 2051},
    {2, 2, 5, 0xA, {0, 0}, (s32)X_800CD384, 5},
    {4, 2, 5, 5, {0, 0}, (s32)X_800CD37C, 533},
    {4, 2, 5, 0x19, {0, 0}, (s32)X_800CD374, 5},
    {2, 2, 5, 5, {0, 0}, (s32)X_800CD36C, 5},
    {0, 0, 5, 5, {0, 262145}, (s32)D_8003577C, 65},
    {4, 2, 5, 8, {0, 2}, (s32)X_800CD364, 531},
    {4, 2, 5, 5, {0, 0}, (s32)X_800CD35C, 3},
    {4, 2, 5, 5, {0, 0}, (s32)X_800CD354, 537},
    {4, 2, 5, 5, {0, 2}, (s32)X_800CD34C, 531},
    {0, 0, 0xA, 5, {327705, 131072}, (s32)X_800CD3C4, 2065},
    {4, 4, 5, 5, {0, 1}, (s32)D_80035770, 537},
    {2, 2, 5, 5, {0, 524289}, (s32)D_80035788, 1025},
    {0, 0, 5, 5, {43646977, -1179648}, (s32)X_800CD344, 65},
    {0, 0, 5, 5, {43646977, 917504}, (s32)X_800CD344, 65},
    {0, 0, 5, 5, {0, 0}, (s32)X_800CD33C, 1},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD334, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD32C, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD324, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD31C, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD314, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD30C, 65},
    {0, 0, 5, 5, {0, 0}, (s32)X_800CD304, 4096},
};

#ifdef PLATFORM_PC
/* The effect type records (D_800C42AC on, 0x28 bytes each) run on from these
 * two tables into effects_data.c's D_800C42C0, as the PS1 .data does. MSVC
 * would order (and place) the three apart; grouped sections .data$fx1..3 are
 * merged in name order, so they stay one block. */
#pragma data_seg(".data$fx1")
__declspec(align(8)) /* D_800C42F4, an object of 64 bytes or more, is 8-aligned 0x58 on */
#endif
u8 D_800C429C[20] = {0xFF, 0, 0, 0, 0xE6, 0xE6, 0, 0, 0x64, 0x64, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 0};
#ifdef PLATFORM_PC
#pragma data_seg(".data$fx2")
#endif
T_D_800C42B0 D_800C42B0 = {
    {0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01}, {0x0100}, {0x00, 0x01, 0x00, 0x01}};
#ifdef PLATFORM_PC
#pragma data_seg()
#endif

/* Per-frame update of the status display effects for a player. */
void func_80091A7C(u8 *p)
{
    s32 e[3];
    u8 col[4];
    s32 pos[3];
    VECTOR at;
    VECTOR v;
    s32 drawn;
    s32 bits;
    s32 mask;
    s16 id;
    u32 w;
    u32 r;
    s32 y;
    s16 h;
    u8 *o;
    u8 *t;

    o = *(u8 **)(p + 0x360);
    drawn = 0;
    if (o == NULL)
    {
        return;
    }
    if (D_800CD52C != *(s32 *)(D_800CDC9C + 0x60))
    {
        if (D_800CD52C == *(s32 *)(D_800CDC9C + 0x60) - 1)
        {
            D_800CD51C = -2;
            if (D_800CD51E >= 0)
            {
                D_800CD51E = -1;
            }
            func_8008BB14();
            func_8008B460();
        }
        else
        {
            if (D_800CD51C < 0)
            {
                D_800CD51C++;
            }
            if (D_800CD51E < 0)
            {
                D_800CD51E++;
            }
        }
    }
    if (D_800CD432 == 4)
    {
        func_8008D12C();
    }
    if (D_800CD432 == 0 || D_800CD51C > 0)
    {
        if (o[0x3F3] != 0)
        {
            func_8008BB14();
        }
        if (o[0x3F0] == 0)
        {
            pos[0] = -10;
            pos[1] = 0xAA;
            pos[2] = 0x19;
            bits = 0;
            if (o[0x3F2] == 0)
            {
                bits = (func_8008810C(4, pos, o) & 0xFF) << 16;
            }
            mask = bits;
            if (o[0x3F1] == 0)
            {
                mask |= (func_8008810C(6, pos, o) & 0xFF) << 8;
            }
            w = *(u32 *)(o + 0x3F0);
            if (!(w & 0xFF))
            {
                r = w | (mask | (func_8008810C(7, pos, o) & 0xFF));
            }
            else
            {
                r = w | mask;
            }
            *(u32 *)(o + 0x3F0) = r;
            func_80087A90(r & 0xFF, 8);
            func_80087A90(o[0x3F1], 10);
            func_80087584(o[0x3F0], 0);
            func_80087584(o[0x3F1], 0);
            func_80087584(o[0x3F2], 0);
            drawn = 1;
            if (o[0x3F0] == 0)
            {
                return;
            }
        }
        if (D_800CD51C != 0 || drawn != 0)
        {
            func_80090448(*(s32 *)(o + 0x3F0));
        }
        return;
    }
    switch (D_800CD432)
    {
        case 3:
        case 6:
            if (D_800CD534 != 0 && D_800CD51E > 0)
            {
                e[0] = -20;
                e[1] = 0xFA;
                e[2] = 0;
                if (D_800CD432 == 6)
                {
                    col[0] = 0;
                    col[1] = 0;
                    col[2] = 0x96;
                }
                else
                {
                    col[0] = 0x64;
                    col[1] = 0x64;
                    col[2] = 0x64;
                }
                func_8009197C((s32)p, o, 6, col, e, D_800CD51E >> 2);
            }
            break;
        case 5:
            if (D_800CD51E > 0)
            {
                e[0] = -20;
                e[1] = 0x96;
                col[0] = 0x91;
                col[2] = 0x64;
                e[2] = 0;
                col[1] = 0;
                func_8009197C((s32)p, o, 4, col, e, D_800CD51E);
            }
            break;
        case 7:
            e[0] = -20;
            e[2] = 0;
            e[1] = 0x96;
            if (D_800CD51E < 0)
            {
                h = D_800C43CA + D_800CD51E;
                t = *(u8 **)(o + 0x28);
                if (t != NULL)
                {
                    y = (h << 12) / 30;
                    *(s16 *)(t + 0x258) = y;
                    *(s16 *)(t + 0x256) = y;
                    *(s16 *)(t + 0x254) = y;
                    *(s32 *)(t + 0x1FC) = D_800C43CB + D_800CD51E * 3;
                }
            }
            else if (D_800CD51E != 0)
            {
                e[1] = 0x96;
                col[0] = 0x91;
                col[1] = 0x78;
                e[0] = -20;
                e[2] = 0;
                col[2] = 0;
                func_8009197C((s32)p, o, 4, col, e, D_800CD51E);
            }
            break;
        case 2:
            if (o[0x3F3] == 0)
            {
                v.vx = 0;
                v.vz = 0;
                v.pad = 0;
                v.vy = D_800C4303;
                at = v;
                id = func_8008810C(0xE, (s32 *)&at, o);
                *(u32 *)(o + 0x3F0) |= id << 24;
                func_80087584(id, 0);
                func_80087A90(id, 0x32);
                if (!(D_800CDE80 & 0x20))
                {
                    func_800877C4(1, id);
                }
            }
            if (D_800CD51E == -2)
            {
                if (D_800CDE80 & 0x20)
                {
                    func_800877C4(0, o[0x3F3]);
                }
                func_80087CB0(o[0x3F3], D_800CD434 != 2 ? (D_800CD434 != 0 ? 0x9D : 0xB7) : 0x6C,
                              D_800CD434 != 2 ? (D_800CD434 != 0 ? 0xB7 : 0x6C) : 0x9E, D_800CD434 == 2 ? 0x9E : 0x6C);
                return;
            }
            func_800877C4(1, o[0x3F3]);
            break;
    }
}

void func_80091FF4(s32 a, s16 b)
{
    func_8008BAC8(a, b);
}

void func_80092018(s32 arg)
{
    u8 *e;
    u8 *best = 0;
    u8 *second = 0;
    s32 r;
    s32 k;
    s32 c;
    s32 f;

    for (e = *(u8 **)(D_800CDC9C + 0x48); e != 0; e = *(u8 **)(e + 0x1C))
    {
        if (*(s16 *)(e + 0x3E4) <= 0 || *(s16 *)(e + 0x47E) == 0 || *(s32 *)(e + 0x24) != 0 ||
            (*(s32 *)(e + 0x110) & 0x4802) == 0 || (*(s32 *)(e + 0xC8) & 0x20082) != 0)
        {
            continue;
        }
        if (best == 0 || *(s32 *)(e + 0x198) < *(s32 *)(best + 0x198))
        {
            second = best;
            best = e;
        }
        else if (second == 0 || *(s32 *)(e + 0x198) < *(s32 *)(second + 0x198))
        {
            second = e;
        }
    }
    for (e = *(u8 **)(D_800CDC9C + 0x48); e != 0; e = *(u8 **)(e + 0x1C))
    {
        f = *(s32 *)(e + 0x110);
        if (f == 0x80)
        {
            continue;
        }
        c = *(s32 *)(e + 0xC8);
        k = c & 0x4000;
        if (k == 0)
        {
            if (*(s16 *)(e + 0x3E4) <= 0 || *(s32 *)(e + 0x24) != 0 || (f & 0x4802) == 0 || (c & 0x20080) != 0)
            {
                continue;
            }
        }
        if ((c & 0x4002) != 0 || *(s32 *)(e + 0x64) == 0)
        {
            if (k != 0 || (*(s16 *)(e + 0x3E4) -= 0x5DC) <= 0)
            {
                func_8006371C(e, 2, arg);
            }
            else
            {
                func_8006371C(e, 5, arg);
            }
        }
        else
        {
            r = func_80062D60((s32)e, D_800CD5F4, D_800CD554, 0);
            if (r != 0)
            {
                if (e == best || (e == second && func_8008B548(0x1E) != 0))
                {
                    func_80062E50(r, 4, arg, 1, 1, *(s16 *)(e + 0x47E));
                }
                else
                {
                    func_80062E50(r, 4, arg, 1, 0, *(s16 *)(e + 0x47E));
                }
            }
        }
    }
}

extern char D_800CD5FC[];
extern char D_800CD604[];

/* A shot hits something: its sound, the scripts of the faces it hit, and what its weapon shows there (the higher bytes of a shot
   are its colour). */
void func_80092290(PlayerEntity *entity)
{
    s32 shot = entity->weapon;
    s16 kind = shot & 0xFF;
    s32 sound = ((Weapon *)D_800C42AC)[kind].hit_sound;
    s32 half = 0;
    s32 level, charge, count;
    s16 handle;
    LevelFace *face;
    TaggedFaces *faces;
    s32 arguments[8];

    if (sound != NO_SOUND && D_800CCD08 == 0)
    {
        func_80078204((u8 *)entity, func_8007798C(), sound);
    }
    if (entity->wall_face != 0)
    {
        face = (LevelFace *)func_800589CC((u8 *)entity, TOUCHED_WALL);
        if (face->ground >> 10 != 0 && !(face->ground & FACE_OPEN))
        {
            faces = (TaggedFaces *)func_80080D58(face->ground >> 10, face->tag & 0xFF, entity->wall_entity, 0);
            if (faces != 0)
            {
                arguments[0] = face->tag >> 8;
                arguments[1] = entity->position.vx;
                arguments[2] = entity->position.vy;
                arguments[3] = entity->position.vz;
                arguments[4] = (s32)entity;
                (CallFrame *)func_80062540(&faces->scripts, &entity->scripts, 1, arguments, 5);
            }
        }
    }
    switch (kind)
    {
        case WEAPON_SPEAR:
            if (GAME->camera->surface_height > GAME->camera->position.vy)
            {
                func_80083C44(1, (s32 *)&entity->position, 16, 0);
            }
            else
            {
                (GpThread *)func_80062D60((s32)GAME->player, D_800CD574, D_800CD554, 0);
                func_80083C44(0, (s32 *)&entity->position, 16, 0);
            }
            break;
        case WEAPON_PHLEGM:
        case WEAPON_GLOW:
        case WEAPON_LIGHTNING:
        case WEAPON_BOLT:
            handle = func_8008810C(10, (s32 *)&entity->position, 0);
            if (handle != 0)
            {
                func_80087CB0(handle, (shot >> 24 & 0xFF) / 2, (shot >> 16 & 0xFF) / 2, (shot >> 8 & 0xFF) / 2);
                func_80087A90(handle, 80);
            }
        case WEAPON_PISTOL:
        case WEAPON_PLASMA:
        case WEAPON_PUFF_PISTOL:
            func_80083C44(rand() & 1 ? 11 : 1, (s32 *)&entity->position, 16, 0);
            handle = func_8008810C(5, (s32 *)&entity->position, 0);
            if (handle != 0)
            {
                func_80087A90(handle, 90);
                func_80087CB0(handle, (shot >> 24 & 0xFF) / 2, (shot >> 16 & 0xFF) / 2, (shot >> 8 & 0xFF) / 2);
            }
            break;
        case WEAPON_LASER:
            level = shot >> 16 & 0xFF;
            charge = shot >> 8 & 0xFF;
            count = level + charge + 1;
            func_80083C44(rand() & 1 ? 11 : 1, (s32 *)&entity->position, count * 8, 0);
            handle = func_8008810C(5, (s32 *)&entity->position, 0);
            func_80087CB0(handle, shot >> 24 & 0xFF, level, charge); /* as if they were a colour */
            func_80087A90(handle, 17);
            func_8008B8EC(5, (s32 *)&entity->position, 1, 90, charge, level);
            break;
        case WEAPON_SMALL_SEEKER:
            half = 1;
        case WEAPON_HEAT:
        case WEAPON_MEAT_SEEKER:
        case WEAPON_ENEMY_HEAT:
            handle = func_8008810C(1, (s32 *)&entity->position, 0);
            func_80087A90(handle, 80 >> half);
            break;
        case WEAPON_NUKE:
            func_80092018((s32)entity);
            handle = func_8008810C(17, (s32 *)&entity->position, 0);
            func_80087A90(handle, 100);
            func_80062E50((GpThread *)func_80062D60((s32)GAME, D_800CD5FC, D_800CD5AC, 0), 1, 30);
            if (handle != 0)
            {
                func_80062E50((GpThread *)func_80062D60((s32)GAME, D_800CD604, D_800CD5AC, 0), 1, handle);
            }
            func_80062E50((GpThread *)func_80062D60((s32)GAME->player, D_800CD5D0, D_800CD554, 0), 3, 200, 200, 200);
            break;
        case WEAPON_FLAME:
            func_80083C44(5, (s32 *)&entity->position, 8, 0);
            break;
        case WEAPON_FREEZE:
        case WEAPON_ENEMY_FREEZE:
            func_80083C44(16, (s32 *)&entity->position, 8, 0);
            break;
        case WEAPON_MEGA:
            func_80062E50((GpThread *)func_80062D60((s32)GAME, D_800CD5A4, D_800CD5AC, 0), 3, entity->position.vx,
                          entity->position.vy, entity->position.vz);
            break;
        case WEAPON_FIREBALL:
        case WEAPON_QUIET_FIREBALL:
            func_80083C44(5, (s32 *)&entity->position, 16, 0);
            func_80083C44(9, (s32 *)&entity->position, 8, 0);
            break;
        case WEAPON_RAPID:
            func_8008B8EC(5, (s32 *)&entity->position, 1, 90, shot >> 8 & 0xFF, shot >> 16 & 0xFF);
            func_80083C44(rand() & 1 ? 11 : 1, (s32 *)&entity->position, 4, 0);
            break;
    }
}

void func_800927A0(void)
{
    func_8008B6E4(2, 0, 1);
    func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD60C, D_800CD5AC, 0), 1, 0x29A);
}

void func_800927F8(s32 *px, s32 *py, s32 sx, s32 sy, s32 *obj, u8 *cam)
{
    s32 t;

    *px = ((obj[2] * sx) >> 12) + obj[3];
    *py = ((obj[4] * sy) >> 12) + obj[5];
    if (obj[6] & 1)
    {
        t = *px;
        *px = *py;
        *py = t;
    }
    *px -= (*(s32 **)(cam + 0x20))[3];
    *px /= (*(s32 **)(cam + 0x20))[6];
    *py -= (*(s32 **)(cam + 0x20))[5];
    *py /= (*(s32 **)(cam + 0x20))[8];
}
