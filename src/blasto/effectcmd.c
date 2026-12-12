/*
 * effectcmd.c: script commands of the scene effects (colour, position, flags).
 */

#include "include_asm.h"
#include "asmpath.h"
#include "effects.h"

s32 func_80081E8C(void)
{
    func_80081D58(*(s32 *)(D_800CDC64 + 0x5C), ARG(0), ARG(1), ARG(2), ARG(3));
    return 2;
}

s32 func_80081EDC(void)
{
    u8 *n;
    s32 x;
    s32 d;
    u8 col[4];

    for (n = *(u8 **)(D_800CDC64 + 0x5C); n; n = *(u8 **)n)
    {
        x = ARG(0);
        if (n[0x46] < x - 8)
        {
            continue;
        }
        if (x < n[0x46])
        {
            continue;
        }
        d = x - n[0x46];
        col[0] = ARG(1) >> d;
        col[1] = ARG(2) >> d;
        col[2] = ARG(3) >> d;
        if (n[0x47] == 1)
        {
            col[3] = (*(u8 **)(n + 0x48))[0x23];
            *(s32 *)(*(u8 **)(n + 0x48) + 0x20) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x24) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x28) = *(s32 *)col;
        }
        if (n[0x47] == 3)
        {
            col[3] = (*(u8 **)(n + 0x48))[0x23];
            *(s32 *)(*(u8 **)(n + 0x48) + 0x20) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x24) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x28) = *(s32 *)col;
        }
    }
    return 2;
}

s32 func_8008200C(void)
{
    Rgb4 c;
    u8 *n;

    c = D_800CD238;
    script->result = 0;
    for (n = *(u8 **)(D_800CDC64 + 0x5C); n; n = *(u8 **)n)
    {
        if (n[0x46] == ARG(0))
        {
            if (n[0x47] == 1)
            {
                c = *(Rgb4 *)(*(u8 **)(n + 0x48) + 0x20);
            }
            if (n[0x47] == 3)
            {
                c = *(Rgb4 *)(*(u8 **)(n + 0x48) + 0x20);
            }
            if (n[0x47] != 0x14)
            {
                script->result = -1;
                break;
            }
        }
    }
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = c.r;
    }
    else
    {
        *(s32 *)ARGS[1].ptr = c.r;
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = c.g;
    }
    else
    {
        *(s32 *)ARGS[2].ptr = c.g;
    }
    if (ARGS[3].type == 2)
    {
        *(s16 *)ARGS[3].ptr = c.b;
    }
    else
    {
        *(s32 *)ARGS[3].ptr = c.b;
    }
    return 2;
}

s32 func_800821B0(void)
{
    s32 x;
    s32 y;
    s32 z;
    s32 count;
    s32 ox;
    s32 oy;
    s32 oz;
    u8 *e;
    u8 *p;

    z = 0;
    y = 0;
    x = 0;
    count = 0;
    oz = 0;
    oy = 0;
    p = *(u8 **)(D_800CDC64 + 0x14);
    ox = 0;
    if (p)
    {
        ox = *(s32 *)(p + 0x1F4);
        oy = *(s32 *)(p + 0x1F8);
        oz = *(s32 *)(p + 0x1FC);
    }
    for (e = *(u8 **)(D_800CDC64 + 0x5C); e; e = *(u8 **)e)
    {
        if (e[0x46] == ARG(0))
        {
            count++;
            x += *(s32 *)(e + 0x30) + (*(s16 *)(e + 0x18) + *(s16 *)(e + 0x20) + *(s16 *)(e + 0x28)) / 3;
            y += *(s32 *)(e + 0x34) + (*(s16 *)(e + 0x1A) + *(s16 *)(e + 0x22) + *(s16 *)(e + 0x2A)) / 3;
            z += *(s32 *)(e + 0x38) + (*(s16 *)(e + 0x1C) + *(s16 *)(e + 0x24) + *(s16 *)(e + 0x2C)) / 3;
        }
    }
    if (count == 0)
    {
        script->result = 0;
        return 2;
    }
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = ox + x / count;
    }
    else
    {
        *(s32 *)ARGS[1].ptr = ox + x / count;
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = oy + y / count;
    }
    else
    {
        *(s32 *)ARGS[2].ptr = oy + y / count;
    }
    if (ARGS[3].type == 2)
    {
        *(s16 *)ARGS[3].ptr = oz + z / count;
    }
    else
    {
        *(s32 *)ARGS[3].ptr = oz + z / count;
    }
    script->result = -1;
    return 2;
}
s32 func_800824A4(void)
{
    s32 x;
    s32 y;
    s32 z;
    s32 found;
    s32 ox;
    s32 oy;
    s32 oz;
    s32 n;
    u8 *e;
    u8 *p;

    z = 0;
    y = 0;
    x = 0;
    found = 0;
    oz = 0;
    oy = 0;
    p = *(u8 **)(D_800CDC64 + 0x14);
    n = ARG(1);
    ox = 0;
    if (p)
    {
        ox = *(s32 *)(p + 0x1F4);
        oy = *(s32 *)(p + 0x1F8);
        oz = *(s32 *)(p + 0x1FC);
    }
    for (e = *(u8 **)(D_800CDC64 + 0x5C); e; e = *(u8 **)e)
    {
        if (e[0x46] == ARG(0) && --n == -1)
        {
            found++;
            x += *(s32 *)(e + 0x30) + (*(s16 *)(e + 0x18) + *(s16 *)(e + 0x20) + *(s16 *)(e + 0x28)) / 3;
            y += *(s32 *)(e + 0x34) + (*(s16 *)(e + 0x1A) + *(s16 *)(e + 0x22) + *(s16 *)(e + 0x2A)) / 3;
            z += *(s32 *)(e + 0x38) + (*(s16 *)(e + 0x1C) + *(s16 *)(e + 0x24) + *(s16 *)(e + 0x2C)) / 3;
            break;
        }
    }
    if (!found)
    {
        script->result = 0;
        return 2;
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = ox + x;
    }
    else
    {
        *(s32 *)ARGS[2].ptr = ox + x;
    }
    if (ARGS[3].type == 2)
    {
        *(s16 *)ARGS[3].ptr = oy + y;
    }
    else
    {
        *(s32 *)ARGS[3].ptr = oy + y;
    }
    if (ARGS[4].type == 2)
    {
        *(s16 *)ARGS[4].ptr = oz + z;
    }
    else
    {
        *(s32 *)ARGS[4].ptr = oz + z;
    }
    script->result = -1;
    return 2;
}

s32 func_80082698(void)
{
    u8 *n;
    s32 f;

    for (n = *(u8 **)(D_800CDC64 + 0x5C); n; n = *(u8 **)n)
    {
        if (n[0x46] == ARG(0))
        {
            if (ARG(1))
            {
                f = *(u16 *)(*(u8 **)(n + 0x48) + 0xE);
                *(u16 *)(*(u8 **)(n + 0x48) + 0xE) = f & ~0x100;
            }
            else
            {
                *(u16 *)(*(u8 **)(n + 0x48) + 0xE) |= 0x100;
            }
        }
    }
    return 2;
}

s32 func_80082728(void)
{
    s32 cnt;
    u8 *p;
    VECTOR n;
    VECTOR out;
    VECTOR v[3];

    cnt = ARG(1);
    script->result = 0;
    for (p = *(u8 **)(D_800CDC64 + 0x5C); p; p = *(u8 **)p)
    {
        if (p[0x46] == ARG(0) && --cnt == -1)
        {
            script->result = -1;
            v[0].vx = v[0].vy = v[0].vz = 0;
            v[1].vx = *(s16 *)(p + 0x20) - *(s16 *)(p + 0x18);
            v[1].vy = *(s16 *)(p + 0x22) - *(s16 *)(p + 0x1A);
            v[1].vz = *(s16 *)(p + 0x24) - *(s16 *)(p + 0x1C);
            v[2].vx = *(s16 *)(p + 0x28) - *(s16 *)(p + 0x18);
            v[2].vy = *(s16 *)(p + 0x2A) - *(s16 *)(p + 0x1A);
            v[2].vz = *(s16 *)(p + 0x2C) - *(s16 *)(p + 0x1C);
            n.vx = (v[0].vy - v[1].vy) * (v[0].vz + v[1].vz);
            n.vy = (v[0].vz - v[1].vz) * (v[0].vx + v[1].vx);
            n.vz = (v[0].vx - v[1].vx) * (v[0].vy + v[1].vy);
            n.vx += (v[1].vy - v[2].vy) * (v[1].vz + v[2].vz);
            n.vy += (v[1].vz - v[2].vz) * (v[1].vx + v[2].vx);
            n.vz += (v[1].vx - v[2].vx) * (v[1].vy + v[2].vy);
            n.vx += (v[2].vy - v[0].vy) * (v[2].vz + v[0].vz);
            n.vy += (v[2].vz - v[0].vz) * (v[2].vx + v[0].vx);
            n.vz += (v[2].vx - v[0].vx) * (v[2].vy + v[0].vy);
            if ((u32)(n.vx + 0x8000) > 0x10000 || (u32)(n.vy + 0x8000) > 0x10000 || (u32)(n.vz + 0x8000) > 0x10000)
            {
                n.vx >>= 12;
                n.vy >>= 12;
                n.vz >>= 12;
            }
            VectorNormal(&n, &out);
            out.vx = -out.vx;
            out.vy = -out.vy;
            out.vz = -out.vz;
            if (ARGS[2].type == 2)
            {
                *(s16 *)ARGS[2].ptr = out.vx;
            }
            else
            {
                *(s32 *)ARGS[2].ptr = out.vx;
            }
            if (ARGS[3].type == 2)
            {
                *(s16 *)ARGS[3].ptr = out.vy;
            }
            else
            {
                *(s32 *)ARGS[3].ptr = out.vy;
            }
            if (ARGS[4].type == 2)
            {
                *(s16 *)ARGS[4].ptr = out.vz;
            }
            else
            {
                *(s32 *)ARGS[4].ptr = out.vz;
            }
            return 2;
        }
    }
    return 2;
}

s32 func_80082A08(void)
{
    return 2;
}
