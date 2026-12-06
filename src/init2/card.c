/*
 * INIT2 memory card access, built on the libcard/BIOS card events (the
 * structure follows Sony's memory card sample code).
 */

#include "card.h"
#include "init2.h"

/* Software card events (I/O end, error, timeout, new card). */
long D_80069278;
long D_8006927C;
long D_80069280;
long D_80069284;
/* Hardware card events. */
long D_80069288;
long D_8006928C;
long D_80069290;
long D_80069294;

s32 D_800692CC;

void func_800580CC(void)
{
    D_80069278 = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_8006927C = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, NULL);
    D_80069280 = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80069284 = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, NULL);
    D_80069288 = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_8006928C = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, NULL);
    D_80069290 = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80069294 = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, NULL);
    EnterCriticalSection();
    InitCARD(1);
    StartCARD();
    _bu_init();
    ExitCriticalSection();
    EnableEvent(D_80069278);
    EnableEvent(D_8006927C);
    EnableEvent(D_80069280);
    EnableEvent(D_80069284);
    EnableEvent(D_80069288);
    EnableEvent(D_8006928C);
    EnableEvent(D_80069290);
    EnableEvent(D_80069294);
}

void func_8005824C(void)
{
    StopCARD();
    DisableEvent(D_80069278);
    DisableEvent(D_8006927C);
    DisableEvent(D_80069280);
    DisableEvent(D_80069284);
    DisableEvent(D_80069288);
    DisableEvent(D_8006928C);
    DisableEvent(D_80069290);
    DisableEvent(D_80069294);
    CloseEvent(D_80069278);
    CloseEvent(D_8006927C);
    CloseEvent(D_80069280);
    CloseEvent(D_80069284);
    CloseEvent(D_80069288);
    CloseEvent(D_8006928C);
    CloseEvent(D_80069290);
    CloseEvent(D_80069294);
}

/* Card state: 0 formatted, 1 unformatted, 2 bad card, 3 no card, -1 error
 * (indexes D_cardMessages). */
s32 func_8005832C(s32 port)
{
    u8 buf[128];

    func_80058484();
    _card_info(port);
    switch (func_80058410())
    {
        case 0:
            return 0;
        case 1:
            return 2;
        case 2:
            return 3;
    }
    func_80058540();
    _card_clear(port);
    func_800584CC();
    func_80058484();
    _card_load(port);
    switch (func_80058410())
    {
        case 0:
            return 0;
        case 1:
            return 2;
        case 2:
            return 3;
        case 3:
            return 1;
    }
    return -1;
}

/* Wait for a software card event; returns which one fired. */
s32 func_80058410(void)
{
    while (1)
    {
        if (TestEvent(D_80069278) == 1)
        {
            return 0;
        }
        if (TestEvent(D_8006927C) == 1)
        {
            return 1;
        }
        if (TestEvent(D_80069280) == 1)
        {
            return 2;
        }
        if (TestEvent(D_80069284) == 1)
        {
            return 3;
        }
    }
}

void func_80058484(void)
{
    TestEvent(D_80069278);
    TestEvent(D_8006927C);
    TestEvent(D_80069280);
    TestEvent(D_80069284);
}

/* Wait for a hardware card event; returns which one fired. */
s32 func_800584CC(void)
{
    while (1)
    {
        if (TestEvent(D_80069288) == 1)
        {
            return 0;
        }
        if (TestEvent(D_8006928C) == 1)
        {
            return 1;
        }
        if (TestEvent(D_80069290) == 1)
        {
            return 2;
        }
        if (TestEvent(D_80069294) == 1)
        {
            return 3;
        }
    }
}

void func_80058540(void)
{
    TestEvent(D_80069288);
    TestEvent(D_8006928C);
    TestEvent(D_80069290);
    TestEvent(D_80069294);
}

/* Is the card formatted ("MC" in block 0)? */
s32 func_80058588(s32 port)
{
    u8 buf[128];

    bzero(buf, sizeof(buf));
    func_80058540();
    _new_card();
    _card_read(port, 0, buf);
    if (func_800584CC() != 0)
    {
        return 0;
    }
    if (buf[0] == 'M' && buf[1] == 'C')
    {
        return 1;
    }
    return 0;
}

void func_80058610(s32 port)
{
    char path[16];

    sprintf(path, "bu%.2x:", port);
    format(path);
}

/* Unformat: fill every block of the card with 0xFF. */
s32 func_80058644(s32 port)
{
    u8 buf[128];
    u8 fill;
    s32 i;

    fill = 0xFF;
    for (i = sizeof(buf) - 1; i >= 0; i--)
    {
        buf[i] = fill;
    }
    for (i = 0; i < 0x400; i++)
    {
        func_80058540();
        _new_card();
        _card_write(port, i, buf);
        if (func_800584CC() != 0)
        {
            return 0;
        }
    }
    return 1;
}

/* Corrupt the "MC" signature of block 0. */
s32 func_800586D4(s32 port)
{
    u8 buf[128];

    buf[0] = buf[1] = 0xFF;
    func_80058540();
    _new_card();
    _card_write(port, 0, buf);
    return func_800584CC() == 0;
}

/* Read the card directory into `dir` (at most 10 files). */
s32 func_8005872C(s32 port, struct DIRENTRY *dir)
{
    char path[128];

    sprintf(path, "bu%.2x:*", port);
    D_800692CC = 0;
    if (firstfile(path, dir) == dir)
    {
        do
        {
            D_800692CC++;
            dir++;
        } while (nextfile(dir) == dir && D_800692CC < 10);
    }
    return D_800692CC;
}

void func_800587BC(struct DIRENTRY *dir, s32 n)
{
    u8 header[0x200];
    s32 i;

    FntPrint("There are %d files on the memory card\n", n);
    for (i = 0; i < n; i++)
    {
        FntPrint("%s  %d  %d\n", dir->name, dir->size, dir->head);
        func_80058858(0, dir->name, header);
        func_80058A30(header);
        dir++;
    }
}

/* Read the 512-byte header (first sector) of a file. */
s32 func_80058858(s32 port, char *name, u8 *header)
{
    char path[64];
    long fd;
    long n;

    sprintf(path, "bu%.2x:%s", port, name);
    fd = open(path, O_RDONLY);
    if (fd < 0)
    {
        printf("ERROR: The file could not be opened\n");
        return 0;
    }
    n = read(fd, header, 0x200);
    if (n != 0x200)
    {
        printf("ERROR: During reading   Read: [%d]\n", n);
        close(fd);
        return 0;
    }
    close(fd);
    return 1;
}

s32 func_80058918(s32 port, char *name, u8 *header)
{
    char path[64];
    long fd;

    sprintf(path, "bu%.2x:%s", port, name);
    fd = open(path, O_WRONLY);
    if (fd < 0)
    {
        FntPrint("ERROR: Could not open file\n");
        return 0;
    }
    if (write(fd, header, 0x200) < 0x200)
    {
        FntPrint("ERROR: during writing\n");
        close(fd);
        return 0;
    }
    close(fd);
    return 1;
}

/* Read the 128 blocks of a card. */
void func_800589D4(s32 port, u8 *buf)
{
    s32 i;

    for (i = 0; i < 0x80; i++)
    {
        func_80058D7C(port, i, &buf[i * 0x80]);
    }
}

void func_80058A30(u8 *header)
{
    FntPrint("Magic: [%c%c]   Type: [%d]\n", header[0], header[1], header[2]);
}

/* Does the file exist? */
s32 func_80058A64(s32 port, char *name)
{
    char path[64];
    long fd;

    sprintf(path, "bu%.2x:%s", port, name);
    fd = open(path, O_WRONLY);
    if (fd >= 0)
    {
        close(fd);
        return 1;
    }
    close(fd);
    return 0;
}

void func_80058AC4(s32 port, char *name)
{
    char path[64];

    sprintf(path, "bu%.2x:%s", port, name);
    erase(path);
}

/* Create a file of `blocks` 8 KB blocks and write `data` to it. Returns the
 * number of bytes written, 0 on error. */
s32 func_80058AFC(s32 port, char *name, s32 blocks, void *data)
{
    char path[64];
    char *error;
    long fd;
    long size;
    long n;

    sprintf(path, "bu%.2x:%s", port, name);
    fd = open(path, O_WRONLY);
    if (fd >= 0)
    {
        error = "ERROR: The file already exists!\n";
        goto close_file;
    }
    fd = open(path, (blocks << 16) | O_CREAT);
    if (fd == -1)
    {
        error = "ERROR: Could not create file.\n";
        goto fail;
    }
    close(fd);
    fd = open(path, O_WRONLY);
    if (fd >= 0)
    {
        size = blocks << 13;
        printf("before write\n");
        n = write(fd, data, size);
        printf("after write\n");
        if (n != size)
        {
            error = "ERROR: Failed when writing data!\n";
close_file:
            FntPrint(error);
            close(fd);
            return 0;
        }
        close(fd);
        return n;
    }
    error = "ERROR: Could not open file\n";
fail:
    FntPrint(error);
    return 0;
}

s32 func_80058C44(s32 port, char *name, s32 blocks, void *data)
{
    char path[64];
    char *error;
    long fd;
    long size;
    long n;

    sprintf(path, "bu%.2x:%s", port, name);
    fd = open(path, O_RDONLY);
    if (fd >= 0)
    {
        size = blocks << 13;
        n = read(fd, data, size);
        if (n != size)
        {
            error = "ERROR: Failed when reading data!\n";
            goto fail;
        }
        close(fd);
        goto done;
    }
    error = "ERROR: Could not open file\n";
fail:
    printf(error);
    close(fd);
    return 0;

done:
    close(fd);
    printf("File Read OK\n");
    return n;
}

/* Free blocks on the card (15 minus the blocks used by each file). */
s32 func_80058D2C(void)
{
    s32 i;
    s32 used = 0;

    for (i = 0; i < D_800692CC; i++)
    {
        used += D_80095BD0[i].blocks;
    }
    return 15 - used;
}

s32 func_80058D7C(s32 port, s32 block, u8 *buf)
{
    func_80058540();
    _card_read(port, block, buf);
    return func_800584CC() != 0;
}

s32 func_80058DD8(s32 port, s32 block, u8 *buf)
{
    func_80058540();
    _card_write(port, block, buf);
    return func_800584CC() != 0;
}
