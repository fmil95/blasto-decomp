/*
 * display.c: display and draw environments, frame swap.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "display.h"

s32 D_800CCCC4;

void func_800400EC(s32 x, s32 y)
{
    SetDefDrawEnv(&D_801FB3F8, x, y, 0x200, 0x100);
    D_801FB46C = 1;
    D_801FB410[0] = 1;
    D_801FB46A = 1;
    D_801FB40E = 1;
    PutDrawEnv(&D_801FB3F8);
    DrawSync(0);
}

void func_80040168(s32 w, s32 h)
{
    s32 yoff = (h != 0x1E0) << 8;

    ResetGraph(0);
    InitGeom();
    SetGeomOffset(w / 2, h / 2);
    SetGeomScreen(h);
    func_800400EC(0, 0);
    func_800400EC(0x200, 0);
    func_800400EC(0, 0x100);
    func_800400EC(0x200, 0x100);
    SetDefDrawEnv(&D_801FB3F8, 0, 0, w, h);
    SetDefDispEnv((DISPENV *)D_801FB4B0, 0, yoff, w, h);
    SetDefDrawEnv(&D_801FB3F8 + 1, 0, yoff, w, h);
    SetDefDispEnv((DISPENV *)D_801FB4B0 + 1, 0, 0, w, h);
#ifdef PLATFORM_PC
    pc_wide_envs();
#endif
    D_801FB46C = 1;
    D_801FB410[0] = 1;
    D_801FB46A = 1;
    D_801FB40E = 1;
    D_801FB468 = GetTPage(0, 1, 0, 0);
    D_801FB40C = D_801FB468;
    func_8009B3A0();
    func_8009B3A0();
}

void func_800402E8(s32 w, s32 h)
{
    s32 yoff = (h != 0x1E0) << 8;

    func_800400EC(0, 0);
    func_800400EC(0, 0x100);
    SetDefDrawEnv(&D_801FB3F8, 0, 0, w, h);
    SetDefDispEnv((DISPENV *)D_801FB4B0, 0, yoff, w, h);
    SetDefDrawEnv(&D_801FB3F8 + 1, 0, yoff, w, h);
    SetDefDispEnv((DISPENV *)D_801FB4B0 + 1, 0, 0, w, h);
#ifdef PLATFORM_PC
    pc_wide_envs();
#endif
    D_801FB46C = 1;
    D_801FB410[0] = 1;
    D_801FB46A = 1;
    D_801FB40E = 1;
    D_801FB468 = GetTPage(0, 1, 0, 0);
    D_801FB40C = D_801FB468;
}

void func_8004040C(u_long *ot)
{
    u8 *e;

    D_801FB410[0] = 1;
    DrawSync(0);
    VSync(0);
    e = D_801FB410 - 0x18;
    D_800CCC94 = 0;
    D_800CCC98 = 0;
    PutDrawEnv((DRAWENV *)e + D_800CCCC4);
    if (D_800CCC98 == 0)
    {
        PutDispEnv((DISPENV *)D_801FB4B0 + D_800CCCC4);
    }
    DrawOTag(ot);
    D_800CCCC4 = D_800CCCC4 == 0;
}

void func_800404DC(u_long *ot)
{
    u8 *e;

    D_801FB410[0] = 1;
    DrawSync(0);
    VSync(0);
    e = D_801FB410 - 0x18;
    D_800CCC94 = 0;
    D_800CCC98 = 0;
    PutDrawEnv((DRAWENV *)e + D_800CCCC4);
    if (D_800CCC98 == 0)
    {
        PutDispEnv((DISPENV *)D_801FB4B0 + D_800CCCC4);
    }
    DrawOTag(ot);
    D_800CCCC4 = D_800CCCC4 == 0;
}

void func_800405AC(VECTOR *dst, s32 unused, u8 *obj, SVECTOR *src)
{
    SVECTOR copy;
    SVECTOR v;

    if (src != 0)
    {
        if (obj != 0)
        {
            memset((u8 *)&v, 0, 8);
            v.vx = src->vx;
            v.vy = src->vy;
            v.vz = src->vz;
            copy = v;
            func_8005F568(dst, &copy, obj + 0x23C);
        }
        else
        {
            dst->vx = src->vx;
            dst->vy = src->vy;
            dst->vz = src->vz;
        }
    }
}
