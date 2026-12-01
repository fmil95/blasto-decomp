/*
 * Memory card access (events, directory, file read / write / delete).
 * Shared by FRONTEND.EXE and the game.
 */

#include "engine.h"
#include <kernel.h>

/* ---- small .bss (COMMON) ------------------------------------------------ */
/* Software card events (end of I/O, error, timeout, new card). */
s32 D_80083A88;
s32 D_80083A8C;
s32 D_80083A90;
s32 D_80083A94;
/* Hardware card events. */
s32 D_80083A98;
s32 D_80083A9C;
s32 D_80083AA0;
s32 D_80083AA4;

/* Open and enable the card events, clear the slot states. */
void func_80042C48(void)
{
    u8 i;

    EnterCriticalSection();
    D_80083A88 = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_80083A8C = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, NULL);
    D_80083A90 = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80083A94 = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, NULL);
    D_80083A98 = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_80083A9C = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, NULL);
    D_80083AA0 = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80083AA4 = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, NULL);
    ExitCriticalSection();
    EnableEvent(D_80083A88);
    EnableEvent(D_80083A8C);
    EnableEvent(D_80083A90);
    EnableEvent(D_80083A94);
    EnableEvent(D_80083A98);
    EnableEvent(D_80083A9C);
    EnableEvent(D_80083AA0);
    EnableEvent(D_80083AA4);
    for (i = 0; i < 2; i++)
    {
        D_80083BB0[i].unk0 = 0;
    }
}

/* Stop the card and close its events. */
void func_80042DDC(void)
{
    StopCARD();
    EnterCriticalSection();
    DisableEvent(D_80083A88);
    DisableEvent(D_80083A8C);
    DisableEvent(D_80083A90);
    DisableEvent(D_80083A94);
    DisableEvent(D_80083A98);
    DisableEvent(D_80083A9C);
    DisableEvent(D_80083AA0);
    DisableEvent(D_80083AA4);
    ExitCriticalSection();
    CloseEvent(D_80083A88);
    CloseEvent(D_80083A8C);
    CloseEvent(D_80083A90);
    CloseEvent(D_80083A94);
    CloseEvent(D_80083A98);
    CloseEvent(D_80083A9C);
    CloseEvent(D_80083AA0);
    CloseEvent(D_80083AA4);
}

/* Wait for a software card event: 0 done, 1 error, 2 timeout, 3 new card. */
s32 func_80042ECC(void)
{
    while (1)
    {
        if (TestEvent(D_80083A88) == 1)
        {
            return 0;
        }
        if (TestEvent(D_80083A8C) == 1)
        {
            return 1;
        }
        if (TestEvent(D_80083A90) == 1)
        {
            return 2;
        }
        if (TestEvent(D_80083A94) == 1)
        {
            return 3;
        }
    }
}

/* Clear pending card events. */
void func_80042F40(void)
{
    TestEvent(D_80083A88);
    TestEvent(D_80083A8C);
    TestEvent(D_80083A90);
    TestEvent(D_80083A94);
}

/* Wait for a hardware card event: 0 done, 1 error, 2 timeout, 3 new card. */
s32 func_80042F88(void)
{
    while (1)
    {
        if (TestEvent(D_80083A98) == 1)
        {
            return 0;
        }
        if (TestEvent(D_80083A9C) == 1)
        {
            return 1;
        }
        if (TestEvent(D_80083AA0) == 1)
        {
            return 2;
        }
        if (TestEvent(D_80083AA4) == 1)
        {
            return 3;
        }
    }
}

/* Clear pending card events. */
void func_80042FFC(void)
{
    TestEvent(D_80083A98);
    TestEvent(D_80083A9C);
    TestEvent(D_80083AA0);
    TestEvent(D_80083AA4);
}

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043044);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_800431F8);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043344);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_8004344C);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_8004355C);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_800435A0);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_8004361C);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043698);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_800436D0);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_8004380C);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043838);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_800438A0);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_800439A4);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043AAC);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043CA4);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043D08);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043DE4);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043EB0);

/* ---- .sdata ------------------------------------------------------------- */
char D_8008353C[] = "*";

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043F2C);
