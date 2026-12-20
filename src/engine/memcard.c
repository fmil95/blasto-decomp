/*
 * Memory card access (events, directory, file read / write / delete).
 * Shared by FRONTEND.EXE and the game.
 */

#include "memcard.h"
#include <kernel.h>
#include "heap.h"
#include "script.h"
#include "../frontend/sound.h"
#include "../frontend/texture.h"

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
                slot->status = result;
                slot->unk1 = -1;
                break;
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
                        slot->unk1 = count;
                        slot->unk3 = result;
                    }
                    else
                    {
                        switch (result)
                        {
                            case -2:
                                retry = 0;
                                slot->unk0 = 0;
                                slot->status = result;
                                slot->unk1 = -1;
                                break;
                            case -5:
                                retry = 0;
                                slot->status = result;
                                slot->unk1 = -1;
                                break;
                            case -3:
                                func_80043344(port);
                                break;
                            default:
                                retry = 0;
                                break;
                        }
                    }
                } while (retry);
                break;
        }
    }
    else
    {
        slot->status = -2;
        slot->unk0 = result;
        slot->unk1 = -1;
    }
    return slot;
}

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
void func_800438A0(s32 port, u8 mode)
{
    u8 buf[0x80];
    s16 i;

    switch (mode)
    {
        case 0:
            break;
        case 1:
        case 2:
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

/* Read `size` bytes of a save into `buf` (three tries). */
s16 func_800439A4(CardDirEntry *entry, u8 *buf, s32 size, s32 port)
{
    char path[0x20];
    u8 tries;
    u8 max = 3;
    s32 fd;
    s16 result;
    s32 i;

    if (buf == NULL)
    {
        return -9;
    }
    i = port != 0;
    strcpy(path, D_800797E8[i]);
    strncat(path, entry->name, 20);
    for (tries = 0; tries < max; tries++)
    {
        fd = open(path, 1);
        if (fd < 0)
        {
            result = -6;
            continue;
        }
        VSync(0);
        if (read(fd, buf, size) != size)
        {
            close(fd);
            result = -9;
            continue;
        }
        if (close(fd) != -1)
        {
            return 1;
        }
        result = -7;
    }
    return result;
}

/* Write `size` bytes of `data` (a save with its header) to the file `name`,
 * creating it if `entry` is NULL or too small (three tries). */
s16 func_80043AAC(CardDirEntry *entry, char *name, void *data, s32 size, s32 port)
{
    char path[0x20];
    s16 result = 0;
    u8 *header = data;
    s32 i = port != 0;
    u8 tries = 3;
    u8 create;
    s32 fd;

    strcpy(path, D_800797E8[i]);
    strncat(path, name, 20);
    create = entry == NULL;
    while (tries--)
    {
        if ((!create && entry->unk18 < header[3] << 13) || result < 0)
        {
#ifdef PLATFORM_PC
            /* After a failed create there is no entry: the PS1 read its
             * size from address 0x18, which the PC cannot. */
            if (D_80083BB0[i].unk1 < header[3] - (entry != NULL ? entry->unk18 >> 13 : 0))
#else
            if (D_80083BB0[i].unk1 < header[3] - (entry->unk18 >> 13))
#endif
            {
                return -12;
            }
            create = 1;
            if ((s16)func_80043838((CardDirEntry *)name, port) < 0)
            {
                return -8;
            }
        }
        if (create)
        {
            if (D_80083BB0[i].unk1 < header[3])
            {
                return -12;
            }
            fd = open(path, (header[3] << 16) | 0x200);
            if (fd < 0)
            {
                result = -10;
                func_8003D13C();
                continue;
            }
            close(fd);
        }
        fd = open(path, 2);
        if (fd >= 0)
        {
            VSync(0);
            if (write(fd, data, size) == size)
            {
                if (close(fd) == fd)
                {
                    return 1;
                }
                result = -7;
            }
            else
            {
                result = -8;
                close(fd);
            }
        }
        else
        {
            result = -6;
        }
    }
    return result;
}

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

/* Convert a Shift-JIS title to ASCII. Returns 0 if nothing printable. */
u8 func_80043D08(u16 *src, char *dst, u8 *header)
{
    u8 ok = 0;
    s16 i;
    u8 c;

    for (i = 0; i < 32; i++)
    {
        c = dst[i] = func_80043DE4(src[i]);
        if (c == 0)
        {
            break;
        }
        if (!ok && c != 0xFF && c != 0)
        {
            ok++;
        }
    }
    if (ok)
    {
        dst[i] = 0;
    }
    return ok;
}

/* One Shift-JIS character to ASCII (0xFF if unknown). */
u8 func_80043DE4(u32 c)
{
    u8 pad[8];
    u8 result = 0xFF;
    s32 i;
    u16 s;
    u8 x;
    u32 hi;
    u32 lo;

    hi = c >> 8;
    lo = c & 0xFF;
    hi &= 0xFF;
    lo <<= 8;
    do
    {
        s = lo | hi;
        if ((s >> 8) == 0)
        {
            goto ret0;
        }
    } while (0);
    if ((u8)s == 0)
    {
ret0:
        return (c & 0xFF00) >> 16; /* always 0 */
    }
    x = s;
    if ((u16)(s - 0x8260) < 26)
    {
        result = x - 0x1F;
    }
    else if ((u16)(s - 0x8281) < 26)
    {
        result = x - 0x20;
    }
    else
    {
        i = 0;
        if ((u16)(s - 0x824F) < 10)
        {
            result = x - 0x1F;
        }
        else
        {
            for (; i < 33; i++)
            {
                if (D_800797FC[i] == s)
                {
                    result = D_80079840[i];
                }
            }
        }
    }
    do
    {
        return result;
    } while (0);
}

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

/* One ASCII character to Shift-JIS (0 if it has none). */
s32 func_80043F2C(u8 c)
{
    s32 range = 0;
    u8 group = 0;
    s32 off;
    s32 ch;

    if ((u8)(c - 0x20) < 16)
    {
        group = 1;
    }
    else if ((u8)(c - 0x30) < 10)
    {
    }
    else if ((u8)(c - 0x3A) < 7)
    {
        group = 11;
    }
    else if ((u8)(c - 0x41) < 26)
    {
        range = 1;
    }
    else if ((u8)(c - 0x5B) < 6)
    {
        group = 37;
    }
    else if ((u8)(c - 0x61) < 26)
    {
        range = 2;
    }
    else if ((u8)(c - 0x7B) < 4)
    {
        group = 63;
    }
    else
    {
        return 0;
    }
    if (group == 0)
    {
        return D_800797F0[range * 2] + c - D_800797F2[range * 2];
    }
    ch = c;
    off = group + 31;
    return D_800797FC[ch - off];
}

/* Initialised data (.data) of this file. */
extern char D_8008352C[];
extern char D_80083534[];

/*
 * The two card device paths (D_800797E8), then the Shift-JIS ranges for digits, upper and
 * lower case letters (D_800797F0): on their own the paths would go to .sdata.
 */
struct
{
    char *path[2];
    u16 ranges[6];
} cardPaths = {{D_80083534, D_8008352C}, {0x824F, 0x30, 0x8260, 0x41, 0x8281, 0x61}};

/* Shift-JIS codes of the printable ASCII characters in D_80079840, used for save titles. */
u16 D_800797FC[34] = {0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196, 0x817B,
                      0x8143, 0x817C, 0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816D,
                      0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170, 0x8150, 0x0000};
u8 D_80079840[33] = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x22, 0x28, 0x29, 0x2A,
                     0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
                     0x40, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x7B, 0x7C, 0x7D, 0x7E};
