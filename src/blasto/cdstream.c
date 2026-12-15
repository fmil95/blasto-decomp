/*
 * cdstream.c: CD-ROM streaming (XA audio).
 */

#include "include_asm.h"
#include "asmpath.h"
#include "cdstream.h"

s32 D_800CD6C4;
StreamCue *D_800CD6C8;
StreamCue *D_800CD6CC;
StreamCue *D_800CD6D0;

s32 D_800CD6B4;

s32 D_800CD6B0;

s32 D_800CD6AC;

s32 D_800CD6A8;

s32 D_800CDB18;

s32 D_800CDB1C;

s16 D_800CD6BC;

CdlCB D_800CD6C0;

s32 D_800CDB20;

s32 D_800CDB24;

s32 D_800CDB28;

s32 D_800CD6B8;

void func_80097D90(void)
{
    u8 param[8];
    CdlCB prev;

    if (D_800CD6AC == 0)
    {
        prev = CdReadyCallback((CdlCB)func_80098190);
        if (prev != (CdlCB)func_80098190)
        {
            D_800CD6C0 = prev;
        }
        param[0] = 0xC8;
        CdControlB(0xE, param, 0);
        func_8009815C();
        D_800CD6B0 = 0;
        D_800CD6B4 = 0;
        D_800CD6AC = 1;
    }
}

void func_80097E00(void)
{
    u8 param[16];

    if (D_800CD6AC != 0)
    {
        if (D_800CD6B0 != 0)
        {
            func_80097F9C();
        }
        CdReadyCallback(D_800CD6C0);
        param[0] = 0x80;
        CdControlF(0xE, param);
        D_800CD6AC = 0;
    }
}

void func_80097E5C(s32 a0, s32 a1, s32 a2, s32 a3)
{
    u8 param[8];
    s32 *p;
    u8 chan;

    if ((D_800CD6B0 != 0 || D_800CD6B4 != 0) && a2 == 0)
    {
        return;
    }
    if (D_800CD6B0 == 0 && D_800CD6B4 == 0)
    {
        D_800CDB20 = a0;
        D_800CDB24 = 0x40;
        param[0] = 1;
        chan = a1;
        param[1] = chan;
        D_800CD6A8 = 0;
        D_800CDB28 = chan;
        D_800CD6B8 = 0;
        CdControlF(0xD, param);
        func_8009836C(6, D_800CDB20);
    }
    else
    {
        p = (s32 *)D_800CDB1C;
        p[0] = a0;
        p[1] = a1;
        p[2] = a3;
        D_800CDB1C = (s32)(p + 3);
        if ((u32)D_800CDB1C > (u32)D_800CE49C)
        {
            D_800CDB1C = (s32)(D_800CE49C - 0x54);
        }
    }
}

void func_80097F38(void)
{
    u8 param[8];

    if (D_800CD6B0)
    {
        CdControlF(9, 0);
        D_800CD6B4 = 1;
        D_800CD6B0 = 0;
    }
}

void func_80097F70(void)
{
    if (D_800CD6B4)
    {
        func_8009836C(6, D_800CD6A8);
    }
}

void func_80097F9C(void)
{
    u8 param[8];

    D_800CD6B4 = 0;
    D_800CD6B0 = 0;
    CdControlF(9, 0);
    SsSetSerialVol(0, 0, 0);
    func_8009815C();
}

s32 func_80097FE0(void)
{
    return D_800CD6B0;
}

s32 func_80097FEC(void)
{
    return D_800CD6AC;
}

s32 func_80097FF8(void)
{
    return D_800CD6A8;
}

s32 func_80098004(Loc *p)
{
    return (BCD(p->minute) * 60 + BCD(p->second)) * 75 + BCD(p->sector) - 150;
}

u_char *func_80098084(s32 sector, u_char *pos)
{
    u32 n;
    u32 f;
    u32 s;
    u32 m;

    n = sector + 150;
    s = n / 75;
    m = s / 60;
    f = n - s * 75;
    s = s - m * 60;
    pos[2] = ((f / 10) << 4) + (f % 10);
    pos[1] = ((s / 10) << 4) + (s % 10);
    pos[0] = ((m / 10) << 4) + (m % 10);
    return pos;
}

void func_8009815C(void)
{
    s32 i;
    for (i = 7 * sizeof(Entry12); i >= 0; i -= sizeof(Entry12))
    {
        *(s32 *)((u8 *)D_800CE448 + i) = 0;
    }
    D_800CDB18 = (s32)D_800CE448;
    D_800CDB1C = (s32)D_800CE448;
}

void func_80098190(s32 intr, u_char *result)
{
    CdlFILTER filter;
    s32 *req;
    s32 *cur;
    s32 *next;

    if (intr == 1)
    {
        if (D_800CD6B0 == 0)
        {
            CdControlF(CdlPause, 0);
            return;
        }
        D_800CD6A8 += 0x20;
        if ((u32)D_800CDB24 < (u32)D_800CD6A8)
        {
            req = (s32 *)D_800CDB18;
            if (req[0] != 0)
            {
                if (((s32(*)(s32, s32, s32))func_800513F0)(req[0], req[1], req[2]) == 0)
                {
                    CdControlF(CdlPause, 0);
                    D_800CD6B0 = 0;
                    func_8009815C();
                    return;
                }
                cur = (s32 *)D_800CDB18;
                D_800CDB24 = 0x40;
                D_800CDB20 = *(const s32 *)cur;
                D_800CD6A8 = 0;
                D_800CD6B8 = 0;
                filter.file = 1;
                D_800CDB28 = filter.chan = ((u8 *)cur)[4];
                CdControlF(CdlSetfilter, (u_char *)&filter);
                func_8009836C(6, D_800CDB20);
                next = (s32 *)D_800CDB18;
                next[0] = 0;
                next += 3;
                D_800CDB18 = (s32)next;
                if ((s32 *)D_800CE49C < next)
                {
                    D_800CDB18 = (s32)(D_800CE49C - 0x54);
                }
            }
            else
            {
                CdControlF(CdlPause, 0);
                D_800CD6B0 = 0;
            }
        }
        else if (D_800CD6B8 == 0)
        {
            D_800CD6B8 = intr;
            CdGetSector(D_800CE4A8, 0x10);
            D_800CDB24 = D_800CE4A8[D_800CDB28];
        }
    }
    else if (intr == 5)
    {
        if (++D_800CD6BC >= 6)
        {
            CdControlF(CdlPause, 0);
            D_800CD6B0 = 0;
            func_8009815C();
            D_800CD6BC = 0;
        }
    }
}

void func_8009836C(s32 cmd, s32 a1)
{
    u_char param[8];

    func_80098084(a1, param);
    D_800CD6A8 = 0;
    D_800CD6BC = 0;
    CdControlF(cmd & 0xFF, param);
    D_800CD6B4 = 0;
    D_800CD6B0 = 1;
}

void func_800983BC(s32 id, s32 b)
{
    if (b == -1)
    {
        while (D_800CDE88->id != -0x65)
        {
            func_80063528(0, 0x1002D, 2, D_800CDE88->unk8, D_800CDE88->unk4);
            D_800CDE88++;
        }
    }
    else
    {
        func_8009B3A0();
        func_80063528(0, 0x1002D, 2, D_800CDE88->unk8, D_800CDE88->unk4);
        D_800CDE88++;
        while (D_800CDE88->id != -0x65 && D_800CDE88->id == id)
        {
            func_80063528(0, 0x1002D, 2, D_800CDE88->unk8, D_800CDE88->unk4);
            D_800CDE88++;
        }
        if (D_800CDE88->id != -0x65)
        {
            func_800713AC(func_800983BC, D_800CDE88->id, D_800CDE88->unk4);
            return;
        }
    }
    D_800CD6C4 = 0;
    if (D_800CDCB0 != 0)
    {
        func_80073B0C(D_800CDCB0, D_800C15F4[D_800C1578[0]][0], -1, 0x3C, 2);
    }
}

s32 func_8009858C(void)
{
    s32 id = ARG(0);

    switch (id)
    {
        case 0:
            D_800CDE88 = D_801F5328;
            break;
        case 1:
            D_800CDE88 = D_801F5628;
            break;
        case 2:
            D_800CDE88 = D_800D0D80;
            break;
        case 3:
            D_800CDE88 = D_801F1A10;
            break;
        case 4:
            D_800CDE88 = D_801F9840;
            break;
        case 5:
            D_800CDE88 = D_801F44E0;
            break;
        case 6:
            D_800CDE88 = D_800CD6C8;
            break;
        case 7:
            D_800CDE88 = D_800CD6CC;
            break;
        case 8:
            D_800CDE88 = D_800CD6D0;
            break;
    }
    func_800713AC(func_800983BC, D_800CDE88->id, D_800CDE88->unk4);
    if (func_80073360(0x63616E64, D_800C4944[id][0], 0x7F, 0, 0, 2) == 0)
    {
        func_800713AC(0, 0, 0);
        script->result = 0;
    }
    else
    {
        script->result = 1;
        D_800CD6C4 = 1;
        if (D_800CDCB0 != 0)
        {
            s16 vol = func_8007452C(D_800CDCB0, D_800C15F4[D_800C1578[0]][0], -1);

            func_80073B0C(D_800CDCB0, D_800C15F4[D_800C1578[0]][0], (vol * 65) / 100, 10, 2);
        }
    }
    return 2;
}

s32 func_80098784(void)
{
    D_801F9A80[ARG(0)] = ARG(1);
    return 2;
}

s32 func_800987AC(void)
{
    script->result = D_801F9A80[ARG(0)];
    return 2;
}

/* Initialised data (.data) of this file. */
s16 D_800C4944[9][2] = {{0, 0}, {1, 0}, {2, 0}, {6, 0}, {3, 0}, {5, 0}, {8, 0}, {7, 0}, {9, 0}};
