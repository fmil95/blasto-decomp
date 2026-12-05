/*
 * cardai.c: memory card screens.
 */

#include "include_asm.h"
#include "cardai.h"

s16 D_800CDEB4;

u8 *D_800CDCBC;

s32 D_800CDCFC;

u8 D_800CDBE8;

u8 D_800CD95C;

u8 D_800CD95D;

u8 D_800CDD08;

u8 D_800CDD10;

u8 D_800CDB90;

u8 D_800CDBB8;

s32 D_800CD924;

s16 D_800CDBAC;

s16 D_800CDBB0;

s16 D_800CDBA4;

s32 D_800CD944;

u8 D_800CDB8C;

s32 D_800CD940;

void *D_800CD958;

struct SaveHeader *D_800CDB78;

struct SaveBuf *D_800CDB74;

char *D_800CD914;

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009DBC8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009DE00);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009E078);

void func_8009E250(s32 a0, s8 *a1, s16 *a2)
{
    if (D_800CD95C != 0)
    {
        D_800CD95C = 0;
        D_800CD95D = 1;
        *a1 = 0;
        return;
    }
    if (D_800CD95D != 0)
    {
        D_800CD95C = 1;
        D_800CD95D = 0;
        *a2 = 1;
    }
}

void func_8009E298(void)
{
}

void func_8009E2A0(s16 a0, u8 *a1, s32 a2)
{
    D_800CDEB4 = a0;
    D_800CDCBC = a1;
    D_800CDCFC = a2;
    D_800CDBE8 = 0;
}

void func_8009E2B8(s32 a0, s8 *done)
{
    s16 r;

    D_800CDD08 = 0;
    D_800CDD10 = 0;
    D_800CDB90 = 0;
    r = func_8009D408(0);
    if (r == 1 || r == -3)
    {
        D_800CDD08 = 1;
    }
    if (D_800CDD08 != 0)
    {
        D_800CDBB8 = 1;
        if (D_800CDD10 == 0)
        {
            D_800CD924 = 0;
        }
    }
    *done = 1;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009E340);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009E458);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009E6A4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009E82C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009E9A0);

void func_8009EAB4(s32 a0, s8 *a1)
{
    s8 r;
    if (func_800A0788() & 0xFF)
    {
        *a1 = 2;
        return;
    }
    D_800CDB90 = 0;
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 4, D_800363F4);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 5, D_8003640C);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_80036428);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_80036448);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD944);
    if (func_80061190(0, 0x40) != 0)
    {
        r = 9;
    }
    else if (func_80061190(0, 0x10) != 0)
    {
        r = 0xD;
    }
    else
    {
        return;
    }
    *a1 = r;
    func_80073464(func_8007798C(), 0, -2, -2);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009EBE4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009F3B4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009F538);

s16 func_8009F7A0(CardDirEntry *entry, s32 port, s16 *state)
{
    SaveBuf *buf = D_800CDB74;
    SaveHeader *hdr = D_800CDB78;
    s32 *tail = (s32 *)((u8 *)buf + 0x200);
    s32 hdrSize = hdr->unk14;
    u8 *end = (u8 *)tail + buf->unk200;
    s32 size;
    s32 result;

    if (buf->unk204 == 1 && *state == 2)
    {
        func_8009D6A0((char *)entry, port);
        func_8009BD9C(D_800CDB74);
        return 1;
    }
    if ((s32)((u8 *)hdr + hdrSize) < (s32)end)
    {
        func_8009BC28(hdr, (u8 *)D_800CDB78 + D_800CDB78->unk14, end - ((u8 *)D_800CDB78 + D_800CDB78->unk14));
    }
    tail[0] -= hdrSize;
    size = tail[0] + 0x200;
    tail[1]--;
    if (size & 0x7F)
    {
        size = ((size >> 7) + 1) << 7;
    }
    result = (s16)func_8009D914(entry, D_800CD914, D_800CDB74, size, port);
    func_8009BD9C(D_800CDB74);
    return result;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009F8B4);

void func_8009FB2C(s32 a0, s8 *a1)
{
    s16 x = D_800CDBAC;

    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 5, D_80036528);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 6, D_80036368, (a0 >> 4) + 1);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 7, D_80036568);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 9, D_80036578);
    if (func_80061190(0, 0x40) != 0)
    {
        *a1 = 1;
        D_800CDB8C = 0;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

void func_8009FC3C(s32 a0, s8 *a1)
{
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 5, D_8003658C);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_800365A0);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800CD944);
    if (func_80061190(0, 0x10) != 0)
    {
        *a1 = 0xD;
        D_800CDB8C = 0;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009FD00);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_8009FE68);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_800A0080);

void func_800A018C(void)
{
}

void func_800A0194(void)
{
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_800A019C);

u8 func_800A0614(u8 *buf, SaveHeader *hdr)
{
    u8 unused[8];
    s16 i = 0;
    s32 len = hdr->unk14 - 0x24;
    s32 sum = 0;

    if (len > 0)
    {
        do
        {
            sum += buf[i] + i;
            i++;
        } while (i < len);
    }
    if (sum == hdr->unk18)
    {
        hdr->unk1C = 1;
    }
    return hdr->unk1C;
}

void func_800A0688(s32 a0, s8 *a1)
{
    if (func_800A0788() & 0xFF)
    {
        *a1 = 2;
        return;
    }
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_80036684, D_800CDB78->name);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_80036690);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD940);
    if (func_80061190(0, 0x10) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        *a1 = 0xE;
        if (D_800CD958 != 0)
        {
            func_8009BD9C(D_800CD958);
            D_800CD958 = 0;
        }
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/cardai", func_800A0788);
