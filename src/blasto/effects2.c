/*
 * effects2.c: the status display effects and the scripted effect objects.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "effects.h"
#include "spadstack.h"
#include <inline_c.h>

s16 D_800CD432;
s16 D_800CD434;
s16 D_800CD51C;
s16 D_800CD51E;
s32 D_800CD52C;
s32 D_800CD534;

extern u8 D_800C4303;
extern u8 D_800C43CA;
extern u8 D_800C43CB;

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

#ifdef NON_MATCHING
extern s32 D_800CD5FC[];
extern s32 D_800CD604[];
extern s32 func_80080D58(s32 kind, s32 id, u8 *who, s32 d);
extern void func_80062540(s32 a, s32 b, s32 c, s32 *d, s32 e);

/* Explosion and impact effects when an object is destroyed. Close: only the registers
 * of the masked type ($v0) and of the switch index ($v1) differ. */
void func_80092290(u8 *o)
{
    s32 rep[5];
    s32 pad[2]; // FAKE
    u32 w;
    s32 type;
    s32 snd;
    s32 shift;
    s32 kind;
    s32 h;
    s16 a2;
    s32 e;
    s32 a;
    s32 b;
    u8 *f;

    w = *(u32 *)(o + 0x3AC);
    e = w & 0xFF;
    type = e;
    do // FAKE
    {
        snd = *(s16 *)(D_800C42BA + e * 40);
    } while (0);
    shift = 0;
    if (snd != 0x100 && D_800CCD08 == 0)
    {
        func_80078204(o, func_8007798C(), snd);
    }
    if (*(s32 *)(o + 0x11C) != 0)
    {
        f = func_800589CC(o, 2);
        kind = *(s16 *)(f + 0xE) >> 10;
        if (kind != 0 && !(*(u16 *)(f + 0xE) & 0x100))
        {
            h = func_80080D58(kind, *(u8 *)(f + 0x16), *(u8 **)(o + 0x14C), 0);
            if (h != 0)
            {
                rep[0] = *(u16 *)(f + 0x16) >> 8;
                rep[1] = *(s32 *)(o + 0x1F4);
                rep[2] = *(s32 *)(o + 0x1F8);
                rep[3] = *(s32 *)(o + 0x1FC);
                rep[4] = (s32)o;
                func_80062540(h, (s32)o, 1, rep, 5);
            }
        }
    }
    switch (type)
    {
        case 9:
            if (*(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x27C) > *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x1F8))
            {
                func_80083C44(1, (s32 *)(o + 0x1F4), 0x10, 0);
            }
            else
            {
                func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD574, D_800CD554, 0);
                func_80083C44(0, (s32 *)(o + 0x1F4), 0x10, 0);
            }
            break;
        case 10:
        case 15:
        case 18:
        case 19:
            e = (s16)func_8008810C(0xA, (s32 *)(o + 0x1F4), 0);
            if (e != 0)
            {
                func_80087CB0(e, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
                func_80087A90(e, 0x50);
            }
        case 11:
        case 20:
        case 21:
            func_80083C44((rand() & 1) ? 0xB : 1, (s32 *)(o + 0x1F4), 0x10, 0);
            e = (s16)func_8008810C(5, (s32 *)(o + 0x1F4), 0);
            if (e != 0)
            {
                func_80087A90(e, 0x5A);
                func_80087CB0(e, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
            }
            break;
        case 1:
            type = ((s32)w >> 16) & 0xFF;
            shift = ((s32)w >> 8) & 0xFF;
            e = type + shift + 1;
            func_80083C44((rand() & 1) ? 0xB : 1, (s32 *)(o + 0x1F4), e * 8, 0);
            a2 = func_8008810C(5, (s32 *)(o + 0x1F4), 0);
            func_80087CB0(a2, w >> 24, type, shift);
            func_80087A90(a2, 0x11);
            func_8008B8EC(5, (s32 *)(o + 0x1F4), 1, 0x5A, shift, type);
            break;
        case 14:
            shift = 1;
        case 4:
        case 13:
        case 27:
            func_80087A90((s16)func_8008810C(1, (s32 *)(o + 0x1F4), 0), 0x50 >> shift);
            break;
        case 7:
            func_80092018((s32)o);
            e = (s16)func_8008810C(0x11, (s32 *)(o + 0x1F4), 0);
            func_80087A90(e, 0x64);
            func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD5FC, D_800CD5AC, 0), 1, 0x1E);
            if (e != 0)
            {
                func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD604, D_800CD5AC, 0), 1, e);
            }
            func_80062E50(func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD5D0, D_800CD554, 0), 3, 0xC8, 0xC8, 0xC8);
            break;
        case 3:
            func_80083C44(5, (s32 *)(o + 0x1F4), 8, 0);
            break;
        case 6:
        case 28:
            func_80083C44(0x10, (s32 *)(o + 0x1F4), 8, 0);
            break;
        case 8:
            func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD5A4, D_800CD5AC, 0), 3, *(s32 *)(o + 0x1F4),
                          *(s32 *)(o + 0x1F8), *(s32 *)(o + 0x1FC));
            break;
        case 16:
        case 17:
            func_80083C44(5, (s32 *)(o + 0x1F4), 0x10, 0);
            func_80083C44(9, (s32 *)(o + 0x1F4), 8, 0);
            break;
        case 2:
            func_8008B8EC(5, (s32 *)(o + 0x1F4), 1, 0x5A, ((s32)w >> 8) & 0xFF, ((s32)w >> 16) & 0xFF);
            func_80083C44((rand() & 1) ? 0xB : 1, (s32 *)(o + 0x1F4), 4, 0);
            break;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects2", func_80092290);
#endif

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
