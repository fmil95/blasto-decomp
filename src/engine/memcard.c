/*
 * Memory card access (events, directory, file read / write / delete).
 * Shared by FRONTEND.EXE and the game.
 */

#include "engine.h"
#include <kernel.h>

extern char *D_800797E8[2]; /* "bu00:", "bu10:" */
extern char D_8008353C[];   /* "*" */

s32 func_80050D58(s32 handle);
s32 func_800545EC(void *tim);
TIM_IMAGE *func_800545F8(TIM_IMAGE *image);
u16 func_80043F2C(u8 c);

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
s16 func_80042ECC(void)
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
s16 func_80042F88(void)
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

/* Check the card in `port`: whether there is one, whether it is formatted,
 * and how many blocks are free. */
#ifdef NON_MATCHING
/* Same logic; the original shares more of the case tails and keeps -1 in
 * $s3 for the whole function. */
CardSlot *func_80043044(s32 port)
{
    s32 count;
    CardSlot *slot;
    u8 retry = 1;
    s16 result;
    s16 i;

    VSync(0);
    VSync(0);
    VSync(0);
    i = port != 0;
    slot = &D_80083BB0[i];
    result = func_800435A0(port);
    if (result == 1 || result == -3)
    {
        slot->unk0 = result;
        result = func_800431F8(port);
        switch (result)
        {
            case -2:
                slot->unk0 = 0;
                /* fallthrough */
            case -4:
                slot->status = result;
                slot->unk1 = -1;
                break;
            case 1:
                slot->status = result;
                do
                {
                    VSync(0);
                    result = func_800436D0(D_801BACF0, port, &count);
                    if (result >= 0)
                    {
                        retry = 0;
                        slot->unk3 = result;
                        slot->unk1 = count;
                    }
                    else
                    {
                        switch (result)
                        {
                            case -3:
                                func_80043344(port);
                                break;
                            case -2:
                                retry = 0;
                                slot->unk0 = 0;
                                /* fallthrough */
                            case -5:
                                retry = 0;
                                slot->status = result;
                                slot->unk1 = -1;
                                break;
                            case -1:
                                retry = 0;
                                break;
                        }
                    }
                } while (retry);
                break;
        }
        return slot;
    }
    slot->status = -2;
    slot->unk0 = result;
    slot->unk1 = -1;
    return slot;
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043044);
#endif

/* Check that the card in `port` is formatted: 1 ok, -4 not formatted,
 * -2 no card, -5 error. */
s16 func_800431F8(s32 port)
{
    u8 buf[0x80];

    func_80042F40();
    _card_info(port);
    switch (func_80042ECC())
    {
        case 1:
            return -5;
        case 2:
            return -2;
        case 0:
        case 3:
            func_80042FFC();
            _card_clear(port);
            if (func_80042F88() != 0)
            {
                return -5;
            }
            func_80042FFC();
            _card_read(port, 0, buf);
            switch (func_80042F88())
            {
                case 1:
                    return -5;
                case 2:
                    return -2;
                case 0:
                case 3:
                    if (buf[0] == 'M' && buf[1] == 'C')
                    {
                        return func_80043344(port);
                    }
                    return -4;
            }
            return -1;
    }
    return -1;
}

/* Load the card's directory: 1 ok, -3 new card, -2 no card, -5 error. */
s16 func_80043344(s32 port)
{
    func_80042F40();
    _card_info(port);
    switch (func_80042ECC())
    {
        case 1:
            return -5;
        case 2:
            return -2;
        case 3:
            func_80042FFC();
            _card_clear(port);
            if (func_80042F88() != 0)
            {
                return -5;
            }
            /* fallthrough */
        case 0:
            func_80042F40();
            _card_load(port);
            switch (func_80042ECC())
            {
                case 0:
                    return 1;
                case 1:
                    return -5;
                case 2:
                    return -2;
                case 3:
                    return -3;
            }
            return -1;
    }
    return -1;
}

/* Free blocks on the card in `port` (or an error code). */
s16 func_8004344C(s32 port)
{
    struct DIRENTRY dir;
    char path[8];
    s32 used = 0;
    s32 i = port != 0;

    strcpy(path, D_800797E8[i]);
    strcat(path, D_8008353C);
    func_80042F40();
    _card_info(port);
    switch (func_80042ECC())
    {
        case 0:
            if (firstfile(path, &dir))
            {
                do
                {
                    used += dir.size >> 13;
                } while (nextfile(&dir));
            }
            return 15 - used;
        case 1:
            return -5;
        case 2:
            return -2;
        case 3:
            return -3;
    }
    return -5;
}

s32 func_8004355C(s32 port)
{
    s32 i = port != 0;

    if (format(D_800797E8[i]))
    {
        return 1;
    }
    return -4;
}

/* Ask for the card's state: 1 ok, -3 new card, -2 no card / error. */
s16 func_800435A0(s32 port)
{
    func_80042F40();
    _card_info(port);
    switch (func_80042ECC())
    {
        case 0:
            return 1;
        case 1:
        case 2:
            return -2;
        case 3:
            return -3;
    }
    return -2;
}

/* Ask for the card's state: 1 ok, -3 new card, -2 no card / error. */
s16 func_8004361C(s32 port)
{
    func_80042F40();
    _card_info(port);
    switch (func_80042ECC())
    {
        case 0:
            return 1;
        case 1:
        case 2:
            return -2;
        case 3:
            return -3;
    }
    return -2;
}

void func_80043698(s32 port)
{
    func_80042FFC();
    _card_clear(port);
    func_80042F88();
}

/* Read the directory of the card in `port` into `dir` (terminated by an
 * entry with size 0xAAAAA). Returns the number of files. */
s16 func_800436D0(CardDirEntry *dir, s32 port, s32 *freeBlocks)
{
    char path[8];
    u8 count = 0;
    s32 used = 0;
    s32 i = port != 0;

    strcpy(path, D_800797E8[i]);
    strcat(path, D_8008353C);
    func_80042F40();
    _card_info(port);
    switch (func_80042ECC())
    {
        case 0:
            if (firstfile(path, (struct DIRENTRY *)dir))
            {
                do
                {
                    used += dir->unk18 >> 13;
                    dir++;
                    count++;
                } while (nextfile((struct DIRENTRY *)dir));
            }
            dir->unk18 = 0xAAAAA;
            *freeBlocks = 15 - used;
            return count;
        case 1:
            return -5;
        case 2:
            return -2;
        case 3:
            return -3;
    }
    return -5;
}

/* Read the 0x200-byte header block of a save. */
s16 func_8004380C(CardDirEntry *entry, s32 port, u8 *buf)
{
    return func_800439A4(entry, buf, 0x200, port);
}

/* Delete a save. */
s32 func_80043838(CardDirEntry *entry, s32 port)
{
    char path[0x20];
    s32 i = port != 0;

    strcpy(path, D_800797E8[i]);
    strncat(path, entry->name, 20);
    if (erase(path))
    {
        return 1;
    }
    return -5;
}

/* Wipe the card in `port`: mode 1 the header block, mode 2 every block. */
#ifdef NON_MATCHING
/* The original tests the mode with beqz, bltz and slti (== 0, < 0, < 3);
 * this gives beqz and sltiu. */
void func_800438A0(s32 port, u8 mode)
{
    u8 buf[0x80];
    s16 i;

    if (mode > 0 && mode < 3)
    {
        for (i = 0; i < 0x80; i++)
        {
            buf[i] = 0xFF;
        }
        func_80042FFC();
        _card_clear(port);
        if (func_80042F88() != 0)
        {
            return;
        }
        _card_write(port, 0, buf);
        func_80042F88();
        if (mode == 2)
        {
            for (i = 1; i < 0x400; i++)
            {
                _card_write(port, i, buf);
                func_80042F88();
            }
        }
    }
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_800438A0);
#endif

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_800439A4);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043AAC);

/* Copy the icon (16x16, 4-bit) and its CLUT from the TIM `name`. */
void func_80043CA4(u8 *icon, char *name)
{
    TIM_IMAGE tim;

    func_800545EC((void *)func_80050D58((s32)name));
    func_800545F8(&tim);
    func_8003D9C4(icon + 0x80, tim.paddr, 0x80);
    func_8003D9C4(icon + 0x60, tim.caddr, 0x20);
    func_80050D58(0);
}

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043D08);

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043DE4);

/* Convert an ASCII title to Shift-JIS. */
void func_80043EB0(char *src, u8 *dst)
{
    char *end = src + strlen(src);
    u16 c;

    while (src < end)
    {
        c = func_80043F2C(*src++);
        *dst++ = c >> 8;
        *dst++ = c;
    }
    dst[0] = 0;
    dst[1] = 0;
}

/* ---- .sdata ------------------------------------------------------------- */
char D_8008353C[] = "*";

INCLUDE_ASM("../asm/frontend/nonmatchings/engine/memcard", func_80043F2C);
