/*
 * memcard.c: memory card access.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "memcard.h"

const char D_800362FC[] = "BASCUS-94412-Blasto";
const char D_80036310[] = "PRESS # TO CANCEL";
const char D_80036324[] = "PRESS # TO EXIT";
const char D_80036334[] = "MORE.....";
const char D_80036340[] = "DON'T REMOVE";

s32 D_800CDB38;

s32 D_800CDB3C;

s32 D_800CDB40;

s32 D_800CDB44;

s32 D_800CDB48;

s32 D_800CDB4C;

s32 D_800CDB50;

s32 D_800CDB54;

void func_8009CAB0(void)
{
    u8 i;

    EnterCriticalSection();
    D_800CDB38 = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, 0);
    D_800CDB3C = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, 0);
    D_800CDB40 = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    D_800CDB44 = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, 0);
    D_800CDB48 = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, 0);
    D_800CDB4C = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, 0);
    D_800CDB50 = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    D_800CDB54 = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, 0);
    ExitCriticalSection();
    EnableEvent(D_800CDB38);
    EnableEvent(D_800CDB3C);
    EnableEvent(D_800CDB40);
    EnableEvent(D_800CDB44);
    EnableEvent(D_800CDB48);
    EnableEvent(D_800CDB4C);
    EnableEvent(D_800CDB50);
    EnableEvent(D_800CDB54);
    for (i = 0; i < 2; i++)
    {
        D_800CDBF0[i].unk0 = 0;
    }
}

void func_8009CC44(void)
{
    StopCARD();
    EnterCriticalSection();
    DisableEvent(D_800CDB38);
    DisableEvent(D_800CDB3C);
    DisableEvent(D_800CDB40);
    DisableEvent(D_800CDB44);
    DisableEvent(D_800CDB48);
    DisableEvent(D_800CDB4C);
    DisableEvent(D_800CDB50);
    DisableEvent(D_800CDB54);
    ExitCriticalSection();
    CloseEvent(D_800CDB38);
    CloseEvent(D_800CDB3C);
    CloseEvent(D_800CDB40);
    CloseEvent(D_800CDB44);
    CloseEvent(D_800CDB48);
    CloseEvent(D_800CDB4C);
    CloseEvent(D_800CDB50);
    CloseEvent(D_800CDB54);
}

s16 func_8009CD34(void)
{
    while (1)
    {
        if (TestEvent(D_800CDB38) == 1)
        {
            return 0;
        }
        if (TestEvent(D_800CDB3C) == 1)
        {
            return 1;
        }
        if (TestEvent(D_800CDB40) == 1)
        {
            return 2;
        }
        if (TestEvent(D_800CDB44) == 1)
        {
            return 3;
        }
    }
}

void func_8009CDA8(void)
{
    TestEvent(D_800CDB38);
    TestEvent(D_800CDB3C);
    TestEvent(D_800CDB40);
    TestEvent(D_800CDB44);
}

s16 func_8009CDF0(void)
{
    while (1)
    {
        if (TestEvent(D_800CDB48) == 1)
        {
            return 0;
        }
        if (TestEvent(D_800CDB4C) == 1)
        {
            return 1;
        }
        if (TestEvent(D_800CDB50) == 1)
        {
            return 2;
        }
        if (TestEvent(D_800CDB54) == 1)
        {
            return 3;
        }
    }
}

void func_8009CE64(void)
{
    TestEvent(D_800CDB48);
    TestEvent(D_800CDB4C);
    TestEvent(D_800CDB50);
    TestEvent(D_800CDB54);
}

CardSlot *func_8009CEAC(s32 port)
{
    CardSlot *s;
    s16 r;
    u8 again;
    s32 freeBlocks;
    s32 i;

    again = 1;
    VSync(0);
    VSync(0);
    VSync(0);
    i = port != 0;
    s = &D_800CDBF0[i];
    r = func_8009D408(port);
    if (r == 1 || r == -3)
    {
        s->unk0 = r;
        r = func_8009D060(port);
        switch (r)
        {
            case -2:
                s->unk0 = 0;
                s->status = r;
                s->unk1 = -1;
                break;
            case -4:
                s->status = r;
                s->unk1 = -1;
                break;
            case 1:
                s->status = r;
                do
                {
                    VSync(0);
                    r = func_8009D538(D_801F3968, port, &freeBlocks);
                    if (r >= 0)
                    {
                        again = 0;
                        s->unk1 = freeBlocks;
                        s->unk3 = r;
                    }
                    else
                    {
                        switch (r)
                        {
                            case -2:
                                again = 0;
                                s->unk0 = 0;
                                s->status = r;
                                s->unk1 = -1;
                                break;
                            case -5:
                                again = 0;
                                s->status = r;
                                s->unk1 = -1;
                                break;
                            case -3:
                                func_8009D1AC(port);
                                break;
                            default:
                                again = 0;
                                break;
                        }
                    }
                } while (again);
                break;
        }
    }
    else
    {
        s->status = -2;
        s->unk0 = r;
        s->unk1 = -1;
    }
    return s;
}
s16 func_8009D060(s32 port)
{
    u8 buf[0x80];

    func_8009CDA8();
    _card_info(port);
    switch (func_8009CD34())
    {
        case 1:
            return -5;
        case 2:
            return -2;
        case 3:
        case 0:
            func_8009CE64();
            _card_clear(port);
            if (func_8009CDF0() != 0)
            {
                return -5;
            }
            func_8009CE64();
            _card_read(port, 0, buf);
            switch (func_8009CDF0())
            {
                case 1:
                    return -5;
                case 2:
                    return -2;
                case 3:
                case 0:
                    if (buf[0] == 0x4D)
                    {
                        if (buf[1] == 0x43)
                        {
                            return func_8009D1AC(port);
                        }
                        return -4;
                    }
                    return -4;
            }
            return -1;
    }
    return -1;
}

s16 func_8009D1AC(s32 port)
{
    func_8009CDA8();
    _card_info(port);
    switch (func_8009CD34())
    {
        case 1:
            return -5;
        case 2:
            return -2;
        case 3:
            func_8009CE64();
            _card_clear(port);
            if (func_8009CDF0() != 0)
            {
                return -5;
            }
        case 0:
            func_8009CDA8();
            _card_load(port);
            switch (func_8009CD34())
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

s16 func_8009D2B4(s32 port)
{
    struct DIRENTRY dir;
    char path[8];
    s32 used = 0;
    s32 i = port != 0;

    strcpy(path, D_800C4B9C[i]);
    strcat(path, D_800CD910);
    func_8009CDA8();
    _card_info(port);
    switch (func_8009CD34())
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

s32 func_8009D3C4(s32 a0)
{
    a0 = a0 != 0;
    if (format(D_800C4B9C[a0]) != 0)
    {
        return 1;
    }
    return -4;
}

s16 func_8009D408(s32 chan)
{
    s16 r;

    func_8009CDA8();
    _card_info(chan);
    r = func_8009CD34();
    switch (r)
    {
        case 0:
            return 1;
        case 1:
        case 2:
            return -2;
        case 3:
            return -3;
        default:
            return -2;
    }
}

s32 func_8009D484(s32 chan)
{
    s16 r;

    func_8009CDA8();
    _card_info(chan);
    r = func_8009CD34();
    switch (r)
    {
        case 0:
            return 1;
        case 1:
        case 2:
            return -2;
        case 3:
            return -3;
        default:
            return -2;
    }
}

void func_8009D500(s32 a0)
{
    func_8009CE64();
    _card_clear(a0);
    func_8009CDF0();
}

s16 func_8009D538(CardDirEntry *dir, s32 port, s32 *freeBlocks)
{
    char path[8];
    u8 count = 0;
    s32 used = 0;
    s32 i = port != 0;

    strcpy(path, D_800C4B9C[i]);
    strcat(path, D_800CD910);
    func_8009CDA8();
    _card_info(port);
    switch (func_8009CD34())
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

s16 func_8009D674(s32 a0, s32 a1, s32 a2)
{
    return func_8009D80C((char *)a0, (u8 *)a2, 0x200, a1);
}

s32 func_8009D6A0(char *name, s32 a1)
{
    char path[32];

    a1 = a1 != 0;
    strcpy(path, D_800C4B9C[a1]);
    strncat(path, name, 0x14);
    if (erase(path) != 0)
    {
        return 1;
    }
    return -5;
}

void func_8009D708(s32 port, u8 mode)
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
            func_8009CE64();
            _card_clear(port);
            if (func_8009CDF0() != 0)
            {
                return;
            }
            _card_write(port, 0, buf);
            func_8009CDF0();
            if (mode == 2)
            {
                for (i = 1; i < 0x400; i++)
                {
                    _card_write(port, i, buf);
                    func_8009CDF0();
                }
            }
    }
}

s16 func_8009D80C(char *name, u8 *buf, s32 size, s32 port)
{
    char path[0x20];
    u8 tries;
    u8 max = 3;
    s32 fd;
    s16 result;
    s32 i;

    if (buf == 0)
    {
        return -9;
    }
    i = port != 0;
    strcpy(path, D_800C4B9C[i]);
    strncat(path, name, 20);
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

s16 func_8009D914(CardDirEntry *entry, char *name, void *data, s32 size, s32 port)
{
    char path[0x20];
    s16 result = 0;
    u8 *header = data;
    s32 i = port != 0;
    u8 tries = 3;
    u8 create;
    s32 fd;

    strcpy(path, D_800C4B9C[i]);
    strncat(path, name, 20);
    create = entry == 0;
    while (tries--)
    {
        if ((!create && entry->unk18 < header[3] << 13) || result < 0)
        {
            if (D_800CDBF0[i].unk1 < header[3] - (entry->unk18 >> 13))
            {
                return -12;
            }
            create = 1;
            if ((s16)func_8009D6A0(name, port) < 0)
            {
                return -8;
            }
        }
        if (create)
        {
            if (D_800CDBF0[i].unk1 < header[3])
            {
                return -12;
            }
            fd = open(path, (header[3] << 16) | 0x200);
            if (fd < 0)
            {
                result = -10;
                func_8009B3A0();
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

void func_8009DB0C(u8 *dst, char *name)
{
    u32 out[5];

    func_8003C574(func_80050E50(name));
    func_8003C580(out);
    func_8009BC28(dst + 0x80, (void *)out[4], 0x80);
    func_8009BC28(dst + 0x60, (void *)out[2], 0x20);
    func_80050E50(0);
}

s32 func_8009DB70(s32 a0)
{
    s32 i;

    for (i = 0; D_800C4BA4[i].unk0 != 0; i++)
    {
        if (D_800C4BA4[i].pad[15] == a0)
        {
            return i;
        }
    }
    return -1;
}

/* Initialised data (.data) of this file. */
extern char X_800CD900[];
extern char X_800CD908[];

/* Sound ids played by the card screens, then the two card device paths (D_800C4B9C). */
struct
{
    s16 sfx[10];
    char *path[2];
} D_800C4B88 = {{38, 50, 261, 71, 57, 47, 42, 222, 103, 249}, {X_800CD908, X_800CD900}};
