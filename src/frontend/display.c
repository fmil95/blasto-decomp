/*
 * display.c: display buffers (draw/display environments, frame swap).
 */

#include "frontend.h"

/* Callees in this file and elsewhere. */
void func_8003D13C(void);

/* Data defined elsewhere. */
extern u16 D_801BEC7C;
extern s32 D_8008377C;
extern s32 D_80083780;

/* Small data owned by this file, in address order. */
s32 D_80083744 = 0;

void func_800531E0(s32 a0, s32 a1)
{
    SetDefDrawEnv(&D_801BEC68[0], a0, a1, 0x200, 0x100);
    ((u8 *)&D_801BEC68[0])[0x74] = 1;
    ((u8 *)&D_801BEC68[0])[0x18] = 1;
    ((u8 *)&D_801BEC68[0])[0x72] = 1;
    ((u8 *)&D_801BEC68[0])[0x16] = 1;
    PutDrawEnv(&D_801BEC68[0]);
    DrawSync(0);
}
void func_8005325C(s32 w, s32 h)
{
    s32 y;
    u16 tp;

    y = (h != 0x1E0) << 8;
    ResetGraph(0);
    InitGeom();
    SetGeomOffset(w / 2, h / 2);
    SetGeomScreen(h);
    func_800531E0(0, 0);
    func_800531E0(0x200, 0);
    func_800531E0(0, 0x100);
    func_800531E0(0x200, 0x100);
    SetDefDrawEnv(&D_801BEC68[0], 0, 0, w, h);
    SetDefDispEnv(&D_801BED20[0], 0, y, w, h);
    SetDefDrawEnv(&D_801BEC68[1], 0, y, w, h);
    SetDefDispEnv(&D_801BED20[1], 0, 0, w, h);
    D_801BEC68[1].isbg = 1;
    D_801BEC68[0].isbg = 1;
    D_801BEC68[1].dtd = 1;
    D_801BEC68[0].dtd = 1;
    tp = GetTPage(0, 1, 0, 0);
    D_801BEC68[1].tpage = tp;
    D_801BEC68[0].tpage = tp;
    func_8003D13C();
    func_8003D13C();
}
void func_800533DC(s32 w, s32 h)
{
    s32 isNTSC;
    s32 d;
    u16 tp;

    isNTSC = 0;
    d = 0;
    if (h != 0x1E0)
    {
        isNTSC = 0x100;
    }
    func_800531E0(0, d);
    func_800531E0(0, 0x100);
    SetDefDrawEnv(&D_801BEC68[0], 0, 0, w, h);
    SetDefDispEnv(&D_801BED20[0], 0, isNTSC, w, h);
    SetDefDrawEnv(&D_801BEC68[1], 0, isNTSC, w, h);
    SetDefDispEnv(&D_801BED20[1], 0, 0, w, h);
    ((u8 *)&D_801BEC68[0])[0x74] = 1;
    ((u8 *)&D_801BEC68[0])[0x18] = 1;
    ((u8 *)&D_801BEC68[0])[0x72] = 1;
    ((u8 *)&D_801BEC68[0])[0x16] = 1;
    tp = GetTPage(0, 1, 0, 0);
    *(u16 *)((u8 *)&D_801BEC68[0] + 0x70) = tp;
    D_801BEC7C = tp;
}
void func_80053500(u_long *ot)
{
    D_801BEC68[0].isbg = 1;
    DrawSync(0);
    VSync(0);
    D_8008377C = 0;
    D_80083780 = 0;
    PutDrawEnv(&D_801BEC68[D_80083744]);
    if (D_80083780 == 0)
    {
        PutDispEnv(&D_801BED20[D_80083744]);
    }
    DrawOTag(ot);
    D_80083744 = D_80083744 == 0;
}

void func_800535D0(u_long *ot)
{
    D_801BEC68[0].isbg = 1;
    DrawSync(0);
    VSync(0);
    D_8008377C = 0;
    D_80083780 = 0;
    PutDrawEnv(&D_801BEC68[D_80083744]);
    if (D_80083780 == 0)
    {
        PutDispEnv(&D_801BED20[D_80083744]);
    }
    DrawOTag(ot);
    D_80083744 = D_80083744 == 0;
}
