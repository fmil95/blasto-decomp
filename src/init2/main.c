/*
 * INIT2: dongle checker. Waits for a memory card, lets the user browse and
 * inspect its files, and writes or verifies the dongle file. The screen is
 * a set of bevelled windows (gfx.c); each state has a draw and an input
 * handler.
 *
 *   D_80069194 (state)  0 no card, 1 waiting for confirmation, 2 main menu,
 *                       3 file list, 4 hex view, 5 make dongle, 6 check dongle
 */

#include "init2.h"

/* ---- .sdata (in address order; the strings and the later group become
 * literals / static locals once the rest of the file is C) ---------------- */
s32 D_80069190 = 0;
s32 D_80069194 = 0; /* state */
s32 D_80069198 = 0;
s32 D_8006919C = 2;
s32 D_800691A0 = 0; /* main menu selection */
s32 D_800691A4 = 0; /* file list selection */
s32 D_800691A8 = 0;
s32 D_800691AC = 0;
s32 D_800691B0 = 0;
s32 D_800691B4 = 0;  /* hex view offset */
s32 D_800691B8 = 0;  /* confirmed */
u8 D_800691BC = '1'; /* dongle number being edited */
s32 D_800691C0 = 0;
s32 D_800691C4 = 0;
s32 D_800691C8 = 0; /* number of [DONGLE] records */
s32 D_800691CC = 0;
char D_800691D0[] = "~c006";
char D_800691D8[] = "%.2x";
char D_800691E0[] = "%s ";
char D_800691E4[] = "%s\n";
char D_800691E8[] = "~c080%s";
s32 D_800691F0 = 0;
s32 D_800691F4 = 0x80; /* highlight brightness */
s32 D_800691F8 = 8;    /* highlight brightness step */
s32 D_800691FC = 0;    /* pad repeat delay */
s32 D_80069200 = 0;    /* previously highlighted menu item */
char D_80069204[] = "%d";

/* ---- small .bss (COMMON) ------------------------------------------------ */
s32 D_80069268;
s32 D_8006926C;
s32 D_80069270;
s32 D_80069274;

/* ---- still in the asm rodata / bss --------------------------------------- */
extern char D_80054868[]; /* "DONGLE.NFO" */
extern char D_80054874[]; /* "Dongle File Read OK\n" */
extern char D_8005488C[]; /* "Error Reading Dongle File\n" */
extern s32 D_800692C8;
extern POLY_FT4 D_800692D8;
extern POLY_FT4 D_80069418;
extern POLY_FT4 D_80069440;
extern POLY_FT4 D_80069468[3]; /* main menu items */
extern POLY_FT4 D_800694E0[6];
extern POLY_FT4 D_800695D0[2];
extern POLY_F4 D_80069648; /* file list cursor */
extern Window D_80069678[2];
extern Window D_80069810;
extern Window D_800698DC;
extern Window D_800699A8; /* file list */
extern Dialog D_80069C0C;
extern Dialog D_80069D84;
extern Dialog D_80069EFC;
extern Dialog D_8006A074;
extern Dialog D_8006A1EC;

void func_80055E4C(void);
void func_80055F20(void);
void func_80055F78(void);
void func_80055FCC(void);
void func_800560AC(void);
void func_8005615C(void);
void func_80056184(void);
void func_800561E4(void);
void func_8005620C(s32 offset);
void func_80056368(void);
void func_8005663C(void);
void func_8005678C(void);
void func_800569BC(void);
void func_80056C3C(void);
void func_80056E80(void);
void func_80057340(POLY_FT4 *p);
void func_80057390(POLY_FT4 *p);
s32 func_800573A4(void);
s32 func_800574BC(s32 key);
void func_8005759C(s32 key);
void func_800575B4(s32 key);
void func_80057664(s32 key);
void func_80057DB4(s32 key);
void func_80057E30(s32 key);
void func_80057F34(s32 key);
s32 func_80057FE4(u8 *c);
s32 func_80058038(u8 *c);
void func_8005808C(u8 *c);
void func_800580AC(u8 *c);

void main(void)
{
    u8 unused[16];
    s32 first = 1;

    ResetCallback();
    PadInit(0);
    func_800580CC();
    func_80058E34();
    func_80056C3C();
    func_80056E80();
    while (1)
    {
        DrawSync(0);
        switch (func_8005832C(0))
        {
            case 3:
                D_80069194 = 0;
                D_800691B8 = 0;
                first = 1;
                break;
            case 1:
            case 2:
                if (D_800691B8 == 0)
                {
                    D_80069194 = 1;
                    break;
                }
            case 0:
                if (first == 1)
                {
                    D_80069194 = 2;
                    D_800691B0 = 0;
                    D_800692C8 = 0;
                    func_800566F8();
                    if (func_80059FC0(D_80054868) != 0)
                    {
                        printf(D_80054874);
                        D_800691C8 = func_8005A028();
                    }
                    else
                    {
                        printf(D_8005488C);
                    }
                    D_800691A4 = 0;
                }
                first = 0;
                break;
        }
        func_80059BCC();
        func_80055E4C();
        func_80059BF4();
        switch (D_80069194)
        {
            case 3:
                func_80056368();
                break;
            case 5:
                func_8005678C();
                break;
            case 6:
                func_800569BC();
                break;
            case 4:
                func_8005620C(D_800691B4);
                break;
        }
        func_800574BC(func_800573A4());
        func_80059B74();
    }
}

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80055E4C);

void func_80055F20(void)
{
    func_80059ACC(&D_80069678[0], 0x82);
    func_80059ACC(&D_80069678[1], 0x64);
    AddPrim(&D_800692C4->ot[0x50], &D_800692D8);
}

void func_80055F78(void)
{
    func_80059ACC(&D_80069810, 0x32);
    func_80057340(&D_80069418);
    AddPrim(&D_800692C4->ot[0x28], &D_80069418);
}

void func_80055FCC(void)
{
    func_80059ACC(&D_800698DC, 0x32);
    switch (D_800691A0)
    {
        case 0:
            func_80057340(&D_80069468[0]);
            break;
        case 1:
            func_80057340(&D_80069468[1]);
            break;
        case 2:
            func_80057340(&D_80069468[2]);
            break;
    }
    AddPrim(&D_800692C4->ot[0x28], &D_80069468[0]);
    AddPrim(&D_800692C4->ot[0x1E], &D_80069468[1]);
    AddPrim(&D_800692C4->ot[0x14], &D_80069468[2]);
}

void func_800560AC(void)
{
    func_80059B04(&D_80069C0C, 0x32);
    AddPrim(&D_800692C4->ot[0x28], &D_800694E0[0]);
    AddPrim(&D_800692C4->ot[0x23], &D_800694E0[1]);
    AddPrim(&D_800692C4->ot[0x1E], &D_800694E0[2]);
    AddPrim(&D_800692C4->ot[0x14], &D_800694E0[3]);
    AddPrim(&D_800692C4->ot[0xF], &D_800694E0[4]);
    AddPrim(&D_800692C4->ot[0xA], &D_800694E0[5]);
}

void func_8005615C(void)
{
    func_80059B04(&D_80069D84, 0x32);
}

void func_80056184(void)
{
    func_80059B04(&D_80069EFC, 0x32);
    AddPrim(&D_800692C4->ot[0x28], &D_800695D0[0]);
    AddPrim(&D_800692C4->ot[0x1E], &D_800695D0[1]);
}

void func_800561E4(void)
{
    func_80059B04(&D_8006A074, 0x32);
}

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_8005620C);

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80056368);

/* Highlight the selected line of the file list. */
void func_8005663C(void)
{
    RECT r;

    r.h = 8;
    r.x = D_800699A8.bg.x0 + 2;
    r.y = D_800699A8.bg.y0 + 2 + D_800691A4 * 8;
    r.w = D_800699A8.bg.x3 - D_800699A8.bg.x0 - 4;
    setXYWH(&D_80069648, r.x, r.y, r.w, r.h);
    DrawPrim(&D_80069648);
}

/* Re-read the card directory, file headers and dongle file. */
void func_800566F8(void)
{
    s32 i;

    func_8005872C(0, D_8007F598);
    for (i = 0; i < D_800692CC; i++)
    {
        func_80058858(0, D_8007F598[i].name, (u8 *)&D_80095BD0[i]);
    }
    func_80059DC0(0);
}

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_8005678C);

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_800569BC);

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80056AE8);

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80056C3C);

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80056E80);

/* Pulse the brightness of a highlighted item between 50 and 200. */
void func_80057340(POLY_FT4 *p)
{
    if (D_800691F4 + D_800691F8 < 50 || D_800691F4 + D_800691F8 > 200)
    {
        D_800691F8 = -D_800691F8;
    }
    D_800691F4 += D_800691F8;
    setRGB0(p, D_800691F4, D_800691F4, D_800691F4);
}

void func_80057390(POLY_FT4 *p)
{
    setRGB0(p, 0x80, 0x80, 0x80);
}

/* Read the pad and return a key code (99 = nothing), with a short repeat
 * delay. */
s32 func_800573A4(void)
{
    u_long pad;
    s32 key;

    if (D_800691FC > 0)
    {
        if (++D_800691FC >= 5)
        {
            D_800691FC = 0;
        }
        return 99;
    }
    pad = PadRead(1);
    key = 99;
    if (pad & 0x100)
    {
        key = 0;
    }
    if (pad & 0x1000)
    {
        key = 1;
    }
    if (pad & 0x4000)
    {
        key = 2;
    }
    if (pad & 0x8000)
    {
        key = 3;
    }
    if (pad & 0x2000)
    {
        key = 4;
    }
    if (pad & 0x10)
    {
        key = 5;
    }
    if (pad & 0x80)
    {
        key = 6;
    }
    if (pad & 0x40)
    {
        key = 7;
    }
    if (pad & 0x20)
    {
        key = 8;
    }
    if (pad & 0x100)
    {
        key = 9;
    }
    if (pad & 0x800)
    {
        key = 10;
    }
    if (pad & 0x4)
    {
        key = 11;
    }
    if (pad & 0x1)
    {
        key = 12;
    }
    if (pad & 0x8)
    {
        key = 13;
    }
    if (pad & 0x2)
    {
        key = 14;
    }
    if (key != 99)
    {
        D_800691FC = 1;
    }
    return key;
}

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_800574BC);

void func_8005759C(s32 key)
{
    if (key == 8)
    {
        D_800691B8 = 1;
    }
}

void func_800575B4(s32 key)
{
    switch (key)
    {
        case 1:
            if (D_800691A0 > 0)
            {
                D_800691A0--;
            }
            break;
        case 2:
            if (D_800691A0 < 2)
            {
                D_800691A0++;
            }
            break;
        case 7:
            if (D_800691A0 == 0)
            {
                D_80069194 = 5;
            }
            if (D_800691A0 == 1)
            {
                D_80069194 = 6;
            }
            if (D_800691A0 == 2)
            {
                D_80069194 = 3;
            }
            break;
    }
}

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80057664);

void func_80057DB4(s32 key)
{
    switch (key)
    {
        case 5:
            D_80069194 = 2;
            break;
        case 3:
            func_8005808C(&D_800691BC);
            break;
        case 4:
            func_800580AC(&D_800691BC);
            break;
    }
}

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80057E30);

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80057F34);

/* Previous character of the editable set ' ', 'A'-'Z', '0'-'9'. */
s32 func_80057FE4(u8 *c)
{
    if ((*c >= 'B' && *c <= 'Z') || (*c >= '1' && *c <= '9'))
    {
        *c = *c - 1;
    }
    else if (*c == 'A')
    {
        *c = ' ';
    }
    else if (*c == '0')
    {
        *c = 'Z';
    }
    return 0;
}

/* Next character of the editable set. */
s32 func_80058038(u8 *c)
{
    if ((*c >= 'A' && *c <= 'Y') || (*c >= '0' && *c <= '8'))
    {
        *c = *c + 1;
    }
    else if (*c == ' ')
    {
        *c = 'A';
    }
    else if (*c == 'Z')
    {
        *c = '0';
    }
    return 0;
}

void func_8005808C(u8 *c)
{
    if (*c > '0')
    {
        *c = *c - 1;
    }
}

void func_800580AC(u8 *c)
{
    if (*c < '9')
    {
        *c = *c + 1;
    }
}
