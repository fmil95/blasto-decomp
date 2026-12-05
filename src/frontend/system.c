/*
 * FRONTEND: system shutdown and screen fade-out.
 */

#include "system.h"
#include "../engine/heap.h"
#include "../engine/memcard.h"
#include "display.h"
#include "soundsys.h"

s32 D_80083CD0; /* event handle, closed on shutdown */

/* Shuts the libraries down and resets the system before running another executable. */
void func_8005E64C(void)
{
    func_800497D8();
    DrawSync(0);
    VSync(0);
    VSync(0);
    if (D_80083CD0 != 0)
    {
        EnterCriticalSection();
        DisableEvent(D_80083CD0);
        CloseEvent(D_80083CD0);
        ExitCriticalSection();
    }
    SsEnd();
    SsQuit();
    func_8003D13C();
    func_80042DDC();
    VSyncCallback(0);
    StopPAD();
    ResetGraph(3);
    StopCallback();
    _96_remove();
    _96_init();
}

void func_8005E70C(s32 a0, s32 a1, s32 a2, s32 a3, ...)
{
}

/* Fades the displayed screen out to black. */
void func_8005E718(void)
{
    POLY_F4 f4;
    POLY_FT3 ft3;
    s32 i;

    D_801BEC68[D_80083BD0 == 0].isbg = 0;
    D_801BEC68[D_80083BD0 == 0].dtd = 0;
    DrawSync(0);
    VSync(0);
    PutDispEnv(&D_801BED20[D_80083BD0]);
    PutDrawEnv(D_80083BD0 ? &D_801BEC68[0] : &D_801BEC68[1]);

    SetPolyF4(&f4);
    SetSemiTrans(&f4, 1);
    setRGB0(&f4, 8, 8, 8);
    setXY4(&f4, 0, 0, 0x200, 0, 0, 0x100, 0x200, 0x100);

    SetPolyFT3(&ft3);
    SetSemiTrans(&ft3, 1);
    ft3.tpage = GetTPage(2, 2, 0, 0);
    setXY3(&ft3, -10, -10, -10, -10, -10, -10);

    for (i = 0; i < 35; i++)
    {
        DrawPrim(&ft3);
        DrawPrim(&f4);
        DrawSync(0);
        VSync(0);
    }

    D_801BEC68[D_80083BD0 == 0].dtd = 1;
    D_801BEC68[D_80083BD0 == 0].isbg = 1;
}

void func_8005E8EC(void)
{
}
