/*
 * cd.c: CD-ROM access (file search, loads, XA streaming).
 */

#include "frontend.h"

/* Callees in this file and elsewhere. */
void func_80052F80(void);
void SsSetSerialVol(s32 a, s32 b, s32 c);
u_char *func_80052EA8(s32 a, u_char *b);
void func_80053190(s32 a, s32 b);
void func_80052FB4(s32 a, u_char *b);
s32 func_800512F8(s32 a, s32 b, s32 c);

/* Data defined elsewhere. */
extern char D_80084478[];
extern u8 D_800844CC[];
extern s16 D_800844D8[];

/* Small data placed by the bss blob (or another file); tentative definitions
 * keep the %gp_rel accesses here. */
s32 D_80083B38;
s32 D_80083B3C;
s32 D_80083B40;
s32 D_80083B44;
s32 D_80083B48;

/* Small data owned by this file, in address order. */
char D_80083700[8] = "cd.c";
char D_80083708[8] = "Read";
s32 D_80083710 = 0;
s32 D_80083714 = 0;
s32 D_80083718 = 1;
s32 D_8008371C = 0;
s32 D_80083720 = 0;
s32 D_80083724 = 0;
s32 D_80083728 = 0;
s32 D_8008372C = 0;
s32 D_80083730 = 0;
s32 D_80083734 = 0;
s32 D_80083738 = 0;
s16 D_8008373C = 0;
s16 D_8008373E = 0;
s32 D_80083740 = 0;

void func_80052BB4(void)
{
    u_char param[8];
    CdlCB r;

    if (D_8008372C == 0)
    {
        r = CdReadyCallback((CdlCB)func_80052FB4);
        if (r != (CdlCB)func_80052FB4)
        {
            D_80083740 = (s32)r;
        }
        param[0] = 0xC8;
        CdControlB(0xE, param, 0);
        func_80052F80();
        D_80083730 = 0;
        D_80083734 = 0;
        D_8008372C = 1;
    }
}
void func_80052C24(void)
{
    u_char param[16];

    if (D_8008372C != 0)
    {
        if (D_80083730 != 0)
        {
            func_80052DC0();
        }
        CdReadyCallback((CdlCB)D_80083740);
        param[0] = 0x80;
        CdControlF(0xE, param);
        D_8008372C = 0;
    }
}
void func_80052C80(s32 a0, s32 a1, s32 a2, s32 a3)
{
    u_char param[8];
    s32 *p;
    u8 chan;

    if ((D_80083730 != 0 || D_80083734 != 0) && a2 == 0)
    {
        return;
    }
    if (D_80083730 == 0 && D_80083734 == 0)
    {
        D_80083B40 = a0;
        D_80083B44 = 0x40;
        param[0] = 1;
        chan = a1;
        param[1] = chan;
        D_80083728 = 0;
        D_80083B48 = chan;
        D_80083738 = 0;
        CdControlF(0xD, param);
        func_80053190(6, D_80083B40);
    }
    else
    {
        p = (s32 *)D_80083B3C;
        p[0] = a0;
        p[1] = a1;
        p[2] = a3;
        D_80083B3C = (s32)(p + 3);
        if ((u32)D_80083B3C > (u32)D_800844CC)
        {
            D_80083B3C = (s32)(D_800844CC - 0x54);
        }
    }
}
void func_80052D5C(void)
{
    u_char param[8];

    if (D_80083730 != 0)
    {
        CdControlF(9, 0);
        D_80083734 = 1;
        D_80083730 = 0;
    }
}

void func_80052D94(void)
{
    if (D_80083734 != 0)
    {
        func_80053190(6, D_80083728);
    }
}
void func_80052DC0(void)
{
    u_char param[8];

    D_80083734 = 0;
    D_80083730 = 0;
    CdControlF(9, 0);
    SsSetSerialVol(0, 0, 0);
    func_80052F80();
}
s32 func_80052E04(void)
{
    return D_80083730;
}
s32 func_80052E10(void)
{
    return D_8008372C;
}
s32 func_80052E1C(void)
{
    return D_80083728;
}
s32 func_80052E28(u_char *b)
{
    return (((b[0] >> 4) * 10 + (b[0] & 0xF)) * 60 + ((b[1] >> 4) * 10 + (b[1] & 0xF))) * 75 +
           ((b[2] >> 4) * 10 + (b[2] & 0xF)) - 0x96;
}
u_char *func_80052EA8(s32 sector, u_char *pos)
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
void func_80052F80(void)
{
    s32 i;

    i = 0x54;
    do
    {
        *(u32 *)((s32)D_80084478 + i) = 0;
        i -= 0xC;
    } while (i >= 0);
    D_80083B38 = (s32)D_80084478;
    D_80083B3C = (s32)D_80084478;
}
void func_80052FB4(s32 intr, u_char *result)
{
    CdlFILTER filter;
    s32 *req;
    s32 *cur;
    s32 *next;

    if (intr == 1)
    {
        if (D_80083730 == 0)
        {
            CdControlF(CdlPause, 0);
            return;
        }
        D_80083728 += 0x20;
        if ((u32)D_80083B44 < (u32)D_80083728)
        {
            req = (s32 *)D_80083B38;
            if (req[0] != 0)
            {
                if (func_800512F8(req[0], req[1], req[2]) == 0)
                {
                    CdControlF(CdlPause, 0);
                    D_80083730 = 0;
                    func_80052F80();
                    return;
                }
                cur = (s32 *)D_80083B38;
                D_80083B44 = 0x40;
                D_80083B40 = *(const s32 *)cur;
                D_80083728 = 0;
                D_80083738 = 0;
                filter.file = 1;
                D_80083B48 = filter.chan = ((u8 *)cur)[4];
                CdControlF(CdlSetfilter, (u_char *)&filter);
                func_80053190(6, D_80083B40);
                next = (s32 *)D_80083B38;
                next[0] = 0;
                next += 3;
                D_80083B38 = (s32)next;
                if ((s32 *)D_800844CC < next)
                {
                    D_80083B38 = (s32)(D_800844CC - 0x54);
                }
            }
            else
            {
                CdControlF(CdlPause, 0);
                D_80083730 = 0;
            }
        }
        else if (D_80083738 == 0)
        {
            D_80083738 = intr;
            CdGetSector(D_800844D8, 0x10);
            D_80083B44 = D_800844D8[D_80083B48];
        }
    }
    else if (intr == 5)
    {
        if (++D_8008373C >= 6)
        {
            CdControlF(CdlPause, 0);
            D_80083730 = 0;
            func_80052F80();
            D_8008373C = 0;
        }
    }
}
void func_80053190(s32 a0, s32 a1)
{
    u_char param[8];

    func_80052EA8(a1, param);
    D_80083728 = 0;
    D_8008373C = 0;
    CdControlF(a0 & 0xFF, param);
    D_80083734 = 0;
    D_80083730 = 1;
}
