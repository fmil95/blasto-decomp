/*
 * objdraw.c: drawing of in-game objects with the GTE.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "objdraw.h"

static inline void SetQuadUV(u8 *p, s32 w, s32 h)
{
    p[0x14] = p[0xC] + w - 1;
    p[0x1D] = p[0xD] + h - 1;
    p[0x15] = p[0xD];
    p[0x1C] = p[0xC];
    p[0x24] = p[0x14];
    p[0x25] = p[0x1D];
}

void func_80093C60(u8 *p, s32 e, SVECTOR *v)
{
    u8 *t = (u8 *)e;
    s32 z;
    s32 w;
    s32 h;
    s32 c;
    s32 cx;
    s32 u;
    s32 f;
    u32 b;

    z = (func_80086C98((POLY_FT4 *)p, v, 0) >> 2) - 0x28;
    if (z > 0)
    {
        u = *(u16 *)(t + 2) & 0x3F;
        p[0xC] = (*(s32 *)(t + 4) & 0x3C00) == 0x1000 ? u << 2 : u << 1;
        p[0xD] = t[4];
        f = *(s32 *)(D_800CDC9C + 0x60) & 1;
        b = t[0];
        if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
        {
            w = b;
        }
        else
        {
            w = b >> 1;
        }
        p[0xC] += f * w;
        h = t[1] >> 1;
        p[0xD] += ((*(s32 *)(D_800CDC9C + 0x60) & 3) >> 1) * h;
        SetQuadUV(p, w, h);
        *(u16 *)(p + 0x16) =
            GetTPage((*(s32 *)(t + 4) & 0x3C00) != 0x1000, 1, *(u16 *)(t + 2) & 0x3C0, *(s32 *)(t + 4) & 0x100);
        c = (*(u32 *)(t + 8) >> 8) & 0xFFF;
        if (c & 0xF00)
        {
            cx = ((c >> 8) << 6) + 0x2C0;
        }
        else
        {
            cx = 0x300;
        }
        *(u16 *)(p + 0xE) = GetClut(cx, t[9]);
        p[4] = 0x80;
        p[5] = 0x80;
        p[6] = 0x80;
        SetSemiTrans(p, 1);
        addPrim(((z << 1) & 0x1FFC) + (s32)D_800CDCC4, p);
    }
}

void func_80093E64(s32 n, s32 x, s32 y, s32 z)
{
    SVECTOR q[4];
    u8 *tex;
    u8 *p;
    s32 h;
    s32 y1;
    s32 w;

    tex = func_8003ECC0(D_800CD4E8);
    if (tex != NULL)
    {
        h = n * 10 + 0x28;
        y1 = y + h;
        w = n * 3 + 10;
        p = D_800CDD98;
        p[3] = 9;
        D_800CDD98[7] = 0x2C;
        D_800CDD98 += 0x28;
        q[0].vx = x - w;
        q[1].vy = q[0].vy = y;
        q[1].vz = q[0].vz = z;
        q[1].vx = x + w;
        q[2].vx = x - w;
        q[3].vy = q[2].vy = y1;
        q[3].vx = x + w;
        q[3].vz = q[2].vz = z;
        func_80093C60(p, (s32)tex, q);
        p = D_800CDD98;
        p[3] = 9;
        D_800CDD98[7] = 0x2C;
        D_800CDD98 += 0x28;
        q[1].vx = q[0].vx = x;
        q[1].vy = q[0].vy = y;
        q[0].vz = z - w;
        q[1].vz = z + w;
        q[3].vx = q[2].vx = x;
        q[3].vy = q[2].vy = y1;
        q[2].vz = z - w;
        q[3].vz = z + w;
        func_80093C60(p, (s32)tex, q);
    }
}

s32 func_80093FF8(void)
{
    MATRIX m;
    VECTOR out;
    SVECTOR v;
    long flag;
    u8 *o = (u8 *)D_800CDC64;
    SVECTOR *pv = &v;
    s32 a, b;

    func_8008B324(*(s16 *)(o + 0x386));
    if (*(s16 *)(o + 0x46E) != 0)
    {
        if (*(s16 *)(o + 0x474) != 0)
        {
            return 2;
        }
        PushMatrix();
        a = *(s16 *)(o + 0x384) << 2;
        b = *(s16 *)(o + 0x388) << 2;
        SetTransMatrix((MATRIX *)(o + 0x70));
        SetRotMatrix((MATRIX *)(o + 0x70));
        func_80093E64(a, -0x28, 0x14, -0x96);
        func_80093E64(b, 0x23, 0x14, -0x96);
        if ((a | b) != 0 && (*(s32 *)(D_800CDC9C + 0x60) & 3) == 0)
        {
            func_8004FD0C(*(u8 **)(D_800CDC9C + 0x54), &m, 0);
            SetTransMatrix(&m);
            SetRotMatrix(&m);
            pv->vx = -0x28 - a;
            pv->vy = -0x1C2;
            pv->vz = -0x9B;
            RotTrans(pv, &out, &flag);
            func_80087A90(func_8008810C(0x13, (s32 *)&out, 0), a + 7);
            pv->vx = b + 0x23;
            pv->vy = -0x1C2;
            pv->vz = -0x9B;
            RotTrans(pv, &out, &flag);
            func_80087A90(func_8008810C(0x13, (s32 *)&out, 0), b + 7);
        }
        PopMatrix();
    }
    return 2;
}

s32 func_800941AC(void)
{
    MATRIX m;
    VECTOR out;
    SVECTOR v;
    long flag;
    u8 *o = (u8 *)D_800CDC64;
    MATRIX *mp;
    u8 *self = o - 0x10;
    SVECTOR *pv;
    s32 a;
    s32 n;

    PushMatrix();
    n = ARG(0);
    mp = (MATRIX *)(o + 0x70);
    SetTransMatrix(mp);
    SetRotMatrix(mp);
    a = n << 2;
    pv = &v;
    func_80093E64(a, ARG(1), ARG(2), ARG(3));
    if (a != 0 && (*(s32 *)(D_800CDC9C + 0x60) & 3) == 0)
    {
        func_8004FD0C(self, &m, 0);
        SetTransMatrix(&m);
        SetRotMatrix(&m);
        pv->vx = ARG(1);
        pv->vy = ARG(2) + (n * 16 + a) * 2;
        pv->vz = ARG(3);
        RotTrans(pv, &out, &flag);
        func_80087A90(func_8008810C(0x13, (s32 *)&out, 0), a + 7);
    }
    PopMatrix();
    return 2;
}
