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
extern char D_800548A8[]; /* "~c555Offset ~c777%d~c555/~c777%d\n" */
extern char D_800548CC[]; /* " ~c060%s\n" */
extern char D_80054A1C[]; /* "Dongle Found\n" */
extern char D_80054A2C[]; /* "~c666Key [%c]\n\n" */
extern char D_80054A3C[]; /* " ~c555Name of Title     ~c080%s\n" */
extern char D_80054A60[]; /* " ~c555Company Name      ~c080%s\n" */
extern char D_80054A84[]; /* " ~c555Name of Person    ~c080%s\n" */
extern char D_80054AA8[]; /* " ~c555Date              ~c080%s\n" */
extern char D_80054ACC[]; /* "Dongle Not Found\n" */
extern char D_800548D8[]; /* "~c080 %s\n" */
extern char D_800548E4[]; /* "~c555Size         ~c080%d bytes\n" */
extern char D_80054908[]; /* "~c555Head         ~c080%d\n" */
extern char D_80054924[]; /* "~c555Attr (HEX)   ~c080%x\n\n" */
extern char D_80054940[]; /* "~c555Magic        ~c080%c%c\n" */
extern char D_80054960[]; /* "~c555Type (HEX)   ~c080%x\n" */
extern char D_8005497C[]; /* "~c555Block Entry  ~c080%d\n" */
extern char D_80054998[]; /* "~c555Title (ASCII)\n~c080%s\n" */
extern char D_800549B4[]; /* "~pInvalid Kanji Text!!!\n" */
extern Window D_80069A74; /* file details */
extern Window D_80069B40;
extern char D_80054874[]; /* "Dongle File Read OK\n" */
extern char D_8005488C[]; /* "Error Reading Dongle File\n" */
extern s32 D_800692C8;
/* The 22 sprites cut from the sprite sheet: 0 background, 8 "no card",
 * 9 confirm, 10-12 main menu items, 13-18 make dongle, 19-20 file list,
 * 21 "dongle not found". */
extern POLY_FT4 D_800692D8[22];
extern RECT D_800669F4[22];   /* sprite positions on screen */
extern RECT D_80066AA4[22];   /* sprite texture coordinates */
extern u_long D_80034814[];   /* sprite sheet pixels (256x256, 4-bit) */
extern DongleInfo D_80066B54; /* dongle being edited */
extern char D_800549D0[];     /* "~c080%c%c~c444/~c080%c%c~c444/~c080%c%c" */
extern char D_800549F8[];     /* "~c444Dongle ~c880%d~c444/~c660%d" */
extern POLY_F4 D_80069648;    /* file list cursor */
extern POLY_F4 D_80069660;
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
void func_80056AE8(void);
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
    AddPrim(&D_800692C4->ot[0x50], &D_800692D8[0]);
}

void func_80055F78(void)
{
    func_80059ACC(&D_80069810, 0x32);
    func_80057340(&D_800692D8[8]);
    AddPrim(&D_800692C4->ot[0x28], &D_800692D8[8]);
}

void func_80055FCC(void)
{
    func_80059ACC(&D_800698DC, 0x32);
    switch (D_800691A0)
    {
        case 0:
            func_80057340(&D_800692D8[10]);
            break;
        case 1:
            func_80057340(&D_800692D8[11]);
            break;
        case 2:
            func_80057340(&D_800692D8[12]);
            break;
    }
    AddPrim(&D_800692C4->ot[0x28], &D_800692D8[10]);
    AddPrim(&D_800692C4->ot[0x1E], &D_800692D8[11]);
    AddPrim(&D_800692C4->ot[0x14], &D_800692D8[12]);
}

void func_800560AC(void)
{
    func_80059B04(&D_80069C0C, 0x32);
    AddPrim(&D_800692C4->ot[0x28], &D_800692D8[13]);
    AddPrim(&D_800692C4->ot[0x23], &D_800692D8[14]);
    AddPrim(&D_800692C4->ot[0x1E], &D_800692D8[15]);
    AddPrim(&D_800692C4->ot[0x14], &D_800692D8[16]);
    AddPrim(&D_800692C4->ot[0xF], &D_800692D8[17]);
    AddPrim(&D_800692C4->ot[0xA], &D_800692D8[18]);
}

void func_8005615C(void)
{
    func_80059B04(&D_80069D84, 0x32);
}

void func_80056184(void)
{
    func_80059B04(&D_80069EFC, 0x32);
    AddPrim(&D_800692C4->ot[0x28], &D_800692D8[19]);
    AddPrim(&D_800692C4->ot[0x1E], &D_800692D8[20]);
}

void func_800561E4(void)
{
    func_80059B04(&D_8006A074, 0x32);
}

/* Hex view: 13 lines of 16 bytes of the file being viewed. */
void func_8005620C(s32 offset)
{
    char hex[8];
    u8 ascii[17];
    s32 line;
    s32 i;

    ascii[16] = 0;
    FntLoad(640, 0);
    D_80069274 = FntOpen(57, 80, 525, 112, 2, 1024);
    FntPrint(D_80069274, D_800548A8, offset, 0x2000);
    for (line = 0; line < 13; line++)
    {
        FntPrint(D_80069274, D_800691D0);
        for (i = 0; i < 16; i++)
        {
            sprintf(hex, D_800691D8, D_8007D598[offset]);
            FntPrint(D_80069274, D_800691E0, hex);
            ascii[i] = D_8007D598[offset];
            if (ascii[i] < 0x14)
            {
                ascii[i] = ' ';
            }
            offset++;
        }
        FntPrint(D_80069274, D_800548CC, ascii);
    }
    FntFlush(D_80069274);
}

/* File list screen: names on the left, details of the selected file on
 * the right (its title also in Kanji). */
void func_80056368(void)
{
    char line[80];
    s32 i;

    FntLoad(640, 0);
    D_80069268 = FntOpen(52, 72, 196, 126, 2, 500);
    D_8006926C = FntOpen(262, 72, 304, 86, 2, 256);
    func_80059ACC(&D_800699A8, 30);
    func_80059ACC(&D_80069A74, 30);
    func_80059ACC(&D_80069B40, 30);
    for (i = 0; i < D_800692CC; i++)
    {
        sprintf(line, D_800548D8, D_8007F598[i].name);
        FntPrint(D_80069268, line);
    }
    if (D_800692CC > 0)
    {
        FntPrint(D_8006926C, D_800548E4, D_8007F598[D_800691A4].size);
        FntPrint(D_8006926C, D_80054908, D_8007F598[D_800691A4].head);
        FntPrint(D_8006926C, D_80054924, D_8007F598[D_800691A4].attr);
        FntPrint(D_8006926C, D_80054940, D_80095BD0[D_800691A4].magic[0], D_80095BD0[D_800691A4].magic[1]);
        FntPrint(D_8006926C, D_80054960, D_80095BD0[D_800691A4].iconType);
        FntPrint(D_8006926C, D_8005497C, D_80095BD0[D_800691A4].blocks);
        FntPrint(D_8006926C, D_80054998, D_80095BD0[D_800691A4].data);
        if (D_80095BD0[D_800691A4].data[0] == 0x82)
        {
            KanjiFntPrint(D_80069270, D_800691E4, D_80095BD0[D_800691A4].data);
        }
        else
        {
            KanjiFntPrint(D_80069270, D_800549B4);
        }
    }
    KanjiFntFlush(D_80069270);
    FntFlush(D_80069268);
    FntFlush(D_8006926C);
    func_8005663C();
}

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

/* Check dongle screen: show the dongle on the card if it matches. */
void func_800569BC(void)
{
    DongleFile file;
    s32 font;

    FntLoad(640, 0);
    D_800691C0 = D_800691BC - '0';
    if (func_80059D30(0, &D_80066BBC, D_800691C0) == 0)
    {
        printf(D_80054A1C);
        font = FntOpen(155, 110, 330, 56, 2, 255);
        FntPrint(font, D_80054A2C, D_800691BC);
        FntPrint(font, D_80054A3C, D_80066BBC.title);
        FntPrint(font, D_80054A60, D_80066BBC.company);
        FntPrint(font, D_80054A84, D_80066BBC.person);
        FntPrint(font, D_80054AA8, D_80066BBC.date);
        FntFlush(font);
        return;
    }
    printf(D_80054ACC);
    DrawPrim(&D_800692D8[21]);
}

INCLUDE_ASM("../asm/init2/nonmatchings/init2/main", func_80056AE8);

/* Upload the sprite sheet and set up the sprites. */
void func_80056C3C(void)
{
    RECT rect;
    s32 i;
    u_short tpage;
    POLY_FT4 *p;

    rect.x = 640;
    rect.y = 256;
    rect.w = 256;
    rect.h = 256;
    LoadImage(&rect, D_80034814);
    tpage = GetTPage(2, 0, 640, 256);
    for (i = 0; i < 22; i++)
    {
        p = &D_800692D8[i];
        SetPolyFT4(p);
        setRGB0(p, 0x80, 0x80, 0x80);
        setXYWH(p, D_800669F4[i].x, D_800669F4[i].y, D_800669F4[i].w, D_800669F4[i].h);
        setUVWH(p, D_80066AA4[i].x, D_80066AA4[i].y, D_80066AA4[i].w, D_80066AA4[i].h);
        D_800692D8[i].tpage = tpage;
        SetSemiTrans(p, 0);
        SetShadeTex(p, 0);
    }
}

/* Build the windows, dialogs and highlight bars of every screen. */
void func_80056E80(void)
{
    RECT r;
    s32 x;
    s32 y;

    setRECT(&r, 0, 0, 640, 480);
    func_80058FB8(&D_80069678[0], &r, 4, 0);
    setRECT(&r, 40, 20, 560, 30);
    func_80058FB8(&D_80069678[1], &r, 1, 1);
    setRECT(&r, 150, 100, 340, 90);
    func_80058FB8(&D_80069810, &r, 1, 0);
    setRECT(&r, 130, 80, 380, 130);
    func_800599DC(&D_8006A1EC, &r, 1, 0, &D_80066AA4[5]);
    setRECT(&r, 110, 60, 400, 150);
    func_80058FB8(&D_800698DC, &r, 1, 0);
    setRECT(&r, 80, 60, 480, 170);
    func_80059908(&D_80069C0C, &r, 1, 0, &D_80066AA4[2]);
    setRECT(&r, 100, 100, 440, 75);
    func_80059908(&D_80069D84, &r, 1, 0, &D_80066AA4[2]);
    setRECT(&r, 30, 60, 580, 170);
    func_80059908(&D_80069EFC, &r, 1, 0, &D_80066AA4[2]);
    setRECT(&r, 50, 70, 200, 130);
    func_80058FB8(&D_800699A8, &r, 2, 1);
    setRECT(&r, 260, 70, 310, 90);
    func_80058FB8(&D_80069A74, &r, 2, 1);
    setRECT(&r, 260, 165, 310, 35);
    func_80058FB8(&D_80069B40, &r, 2, 1);
    D_80069270 = KanjiFntOpen(262, 167, 304, 31, 768, 0, 640, 190, 2, 100);
    setRECT(&r, 50, 60, 540, 136);
    func_80059908(&D_8006A074, &r, 1, 0, &D_80066AA4[2]);
    SetPolyF4(&D_80069648);
    setRGB0(&D_80069648, 0x80, 0x80, 0x80);
    setXYWH(&D_80069648, 52, 92, 8, 126);
    setSemiTrans(&D_80069648, 1);
    SetPolyF4(&D_80069660);
    setRGB0(&D_80069660, 0x80, 0x80, 0x80);
    setXYWH(&D_80069660, 40, 40, 8, 8);
    setSemiTrans(&D_80069660, 1);
    x = r.x + (r.w - D_80066AA4[9].w) / 2;
    y = r.y + (r.h - D_80066AA4[9].h) / 3;
    setXYWH(&D_800692D8[9], x, y, D_80066AA4[9].w, D_80066AA4[9].h);
}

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
