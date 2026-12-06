/*
 * objdraw.c: drawing of in-game objects with the GTE.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "objdraw.h"

INCLUDE_ASM(BLASTO_ASM "/objdraw", func_80093C60);
INCLUDE_ASM(BLASTO_ASM "/objdraw", func_80093E64);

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
