/*
 * boot.c: boot loader: CD and graphics start-up and shut-down.
 */

#include "include_asm.h"
#include "boot.h"

s32 D_800CDE20;

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/boot", func_8009C3AC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/boot", func_8009C4A0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/boot", func_8009C5FC);

void func_8009C7AC(void)
{
    ResetCallback();
    CdInit();
    ResetGraph(3);
    CdSetDebug(0);
    SetGraphDebug(0);
    InitPAD(&D_800CDB30, 1, &D_800CDB30 + 1, 1);
}

void func_8009C808(void)
{
    func_800738D0();
    DrawSync(0);
    VSync(0);
    VSync(0);
    if (D_800CDE20 != 0)
    {
        EnterCriticalSection();
        DisableEvent(D_800CDE20);
        CloseEvent(D_800CDE20);
        ExitCriticalSection();
    }
    SsEnd();
    SsQuit();
    func_8009B3A0();
    func_8009CC44();
    VSyncCallback(0);
    StopPAD();
    ResetGraph(3);
    StopCallback();
    _96_remove();
    _96_init();
}

void func_8009C8C8(s32 a0, s32 a1, s32 a2, volatile s32 a3)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/boot", func_8009C8D4);

void func_8009CAA8(void)
{
}
