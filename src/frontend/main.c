/*
 * FRONTEND: main loop and menus (the first object of FRONTEND.EXE).
 */

#include "frontend.h"

/* This object's .sdata, defined before the last function (it has to come
 * after every function that uses it as a constant address). */
extern void *D_80083340;
extern char D_80083344[]; /* "ANALOG" */
extern char D_8008334C[]; /* "EXIT" */
extern char D_80083354[]; /* "CONFIG" */
extern char D_8008335C[]; /* "DONE" */
extern char D_80083364[]; /* "DEFAULT" */
extern char D_8008336C[]; /* "SHOOT" */
extern char D_80083374[]; /* "SPECIAL" */
extern char D_8008337C[]; /* "S_GLASS" */
extern char D_80083384[]; /* "S_DIAL" */
extern char D_8008338C[]; /* "S_ARROW" */
extern char D_80083394[]; /* "S_MONO" */
extern void *D_8008339C;
extern void *D_800833A0;
extern void *D_800833A4;
extern char D_800833A8[]; /* "TIM" */
extern char D_800833AC[]; /* "BABES" */
extern char D_800833B4[]; /* "BLASTO" */
extern s32 D_800833BC;
extern s32 D_800833C0;
extern char D_800833C4[]; /* "SHELL" */
extern char D_800833CC[]; /* "M_MESS2" */
extern char D_800833D4[]; /* "M_MESS1" */
extern char D_800833DC[]; /* "L_SCEA" */
extern char D_800833E4[]; /* "L_SISA" */
extern u8 D_800833EB;
extern u8 D_800833EC[4];
extern char D_800833F0[]; /* "START" */
extern char D_800833F8[]; /* "OPTIONS" */
extern char D_80083400[]; /* "LOAD" */
extern char D_80083408[]; /* "SOUND" */
extern char D_80083410[]; /* "CREDITS" */
extern char D_80083418[]; /* "%j%s" */
extern char D_80083420[]; /* "%s" */
extern u8 D_80083423;
extern s32 D_80083424;
extern char D_80083428[]; /* "FINAL1" */
extern char D_80083430[]; /* "FINAL2" */
extern char D_80083438[]; /* "FINAL3" */
extern char D_80083440[]; /* "FINAL4" */
extern char D_80083448[]; /* "FINAL5" */
extern char D_80083450[]; /* "FINAL6" */
extern char D_80083458[]; /* "FINAL7" */
extern char D_80083460[]; /* "FINAL8" */
extern char D_80083468[]; /* "FINAL9" */
extern s32 D_80083470;
extern u8 D_80083474;
extern u8 D_80083475;

/* Still in the asm rodata. */

/* ---- .rodata: the strings still used from asm or from the asm .data (in
 * address order, around the literals of the C functions) ------------------ */
const char D_80034800[] = "NULBXXXXXXXXX";
const char D_80034810[] = "NULAXXXXXXXXX";
const char D_80034820[] = "JUMP/SWIM/JET";
const char D_80034830[] = "BUTTON PRESS";
const char D_80034840[] = "DODGE LEFT";
const char D_8003484C[] = "CAMERA/SNIPER";
const char D_8003485C[] = "DODGE RIGHT";
const char D_80034868[] = "WALK/HOVER";
const char D_80034874[] = "S_NEEDLE";
const char D_80034880[] = "M_NEEDLE";
const char D_8003488C[] = "S_BKNOB5";
const char D_80034898[] = "S_BKNOB4";
const char D_800348A4[] = "S_BKNOB3";
const char D_800348B0[] = "S_BKNOB2";
const char D_800348BC[] = "S_BKNOB1";
const char D_800348C8[] = "S_OVERLY";
const char D_800348D4[] = "V_VERBOS";
const char D_800348E0[] = "V_OVERLY";
const char D_800348EC[] = "C_EXITON";
const char D_800348F8[] = "C_EXITOF";

/* Small .bss of this object (COMMON). */
u_long *D_800839F0; /* background image (TIM) */
u8 D_800839F4;      /* draw the overlay instead of flipping the background */
s32 D_80083C50;
u8 D_800839E4; /* leave the front end */
void *D_800839E8;
u_long *D_800839EC; /* control panel picture */
s32 D_80083C80;     /* calibration step (low byte), 0x100 once initialised */
s32 *D_800839D4;
s32 *D_800839D8;
s32 *D_800839DC;
s32 *D_800839E0;
void *D_80083CA8;

/* Clear the screen to black (the colour arguments are unused). */
void func_80036980(s32 r, s32 g, s32 b)
{
    D_801BEC68[0].isbg = (D_80083780 == 0);
    setRGB0(&D_801BEC68[0], 0, 0, 0);
    setRGB0(&D_801BEC68[1], 0, 0, 0);
    PutDrawEnv(&D_801BEC68[0]);
    PutDispEnv(&D_801BED20[1]);
    DrawSync(0);
    VSync(0);
    D_80083780 = 1;
}

/* Show one of the eight loading screens (LOADIN1..8), picked at random. */
void func_80036A08(void)
{
    char name[16];
    s32 image;

    sprintf(name, "LOADIN%d", (VSync(-1) & 7) + 1);
    func_80036980(0x80, 0x5F, 0x40);
    image = func_80050D58(func_80052898(name, D_800833A8));
    if (image != 0)
    {
        func_800568B0(image);
        VSync(0);
        VSync(0);
        D_8008377C = 1;
    }
    func_80050D58(0);
}

void main(void)
{
    u8 unused[96];
    RECT rect;

    func_8005E904();
    func_8003D144((HeapBlock *)D_8008BF18, 0x12E000);
    D_80083C04 = func_8003DB5C(sizeof(GameState), 1);
    D_80083C04->unk122 = 0;
    D_80083C04->unk260 = 999;
    BOOT_PARAMS->unkBC = 0;
    func_8005325C(512, 240);
    VSyncCallback(func_80056EB8);
    setRECT(&rect, 0, 0, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    setRECT(&rect, 512, 0, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    setRECT(&rect, 0, 256, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    setRECT(&rect, 512, 256, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    func_80053974();
    func_80042C48();
    func_80055B58();
    D_800836B0 = func_80054814(0x90, 12);
    D_80083BD8 = func_80054814(0x60, 10);
    D_800836B4 = func_80054814(0x18, 12);
    D_8008376C = func_80054814(0x30, 10);
    D_80083768 = func_80054814(0xC, 20);
    D_80083C50 = func_80054814(0x34, 50);
    D_80083CE8 = func_80054814(0x2C88, 1);
    func_80051248();
    func_8005DF50();
    if (BOOT_PARAMS->unkB4 < 2 && BOOT_PARAMS->unkA8 != 0)
    {
        func_80036A08();
        func_80036980(0xFF, 0xFF, 0xFF);
        BOOT_PARAMS->unkA8 = 1;
    }
    func_8004C184();
    D_80083BDC = -1;
    func_80036FD4();
    func_80056E8C();
    setRECT(&rect, 0, 0, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    setRECT(&rect, 512, 0, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    setRECT(&rect, 0, 256, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    setRECT(&rect, 512, 256, 512, 256);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    D_80083784 = 0x124;
    func_80036A08();
    func_80036980(0xFF, 0xFF, 0xFF);
    func_8005E64C();
    RunExecutable(BOOT_PARAMS->unkB0 != 0 ? D_800833AC : D_800833B4);
    VSync(0);
}

/* Show the full-screen picture `name` (a TIM), fading out of the previous
 * one once it has been up for two seconds; NULL just fades out the last
 * one. Skipped once the front end has run before. */
void func_80036DF0(char *name)
{
    void *image = NULL;
    s32 loaded = 0;

    if (BOOT_PARAMS->unkA8 == 0)
    {
        if (name == NULL)
        {
            func_80037710(D_800833C0, 120);
            if (BOOT_PARAMS->unkA8 == 0)
            {
                while (!func_8003C2D8(7))
                {
                    func_8003C4C8();
                }
                func_8003C4C8();
            }
        }
        else
        {
            image = func_8003DB5C(func_80052B18(func_80052898(name, D_800833A8)), 1);
            func_80050F00(func_80052898(name, D_800833A8), image, 0, func_80052B18(func_80052898(name, D_800833A8)),
                          &loaded, 0);
            if (D_800833BC != 0)
            {
                func_80037710(D_800833C0, 120);
                while (!func_8003C2D8(7))
                {
                    func_800515E4(0);
                    func_8003C4C8();
                }
                func_8003C4C8();
            }
            while (loaded == 0)
            {
                func_800515E4(0);
            }
            func_800568B0((s32)image);
            while (!func_8003C2D8(-7))
            {
                func_8003C4C8();
            }
            func_8003C4C8();
            D_800833C0 = VSync(-1);
            D_800833BC++;
        }
    }
    if (image != NULL)
    {
        func_8003DB38(image);
    }
    func_80050D58(0);
}

/* The front end: set up, play the intro (first run only), run the menus,
 * then play the outro movies unless a game was chosen. */
void func_80036FD4(void)
{
    s32 movie;
    s32 played;

    func_8003D13C();
    D_800839E4 = 0;
    D_800839F4 = 0;
    ClearOTagR(D_80087F18[0], 0x800);
    ClearOTagR(D_80087F18[1], 0x800);
    func_800379AC();
    if (BOOT_PARAMS->unkB4 >= 2)
    {
        if (BOOT_PARAMS->unkB4 == 2)
        {
            func_8003D13C();
            movie = 4;
        }
        else
        {
            func_8003D13C();
            movie = 5;
        }
        func_80044078(320, 240);
        func_80044060(0, 0, 0, 0);
        func_80044088(&D_80079864[movie], D_800798DC[movie]);
        func_80044038(20, func_8003C850);
        func_80046CC0();
        func_80044370(&D_80079864[movie]);
        func_8003D13C();
    }
    func_80037E74(0x300, 0x100, 0x300, 0x1F2);
    setPolyF4(&D_80083DD0[0]);
    setRGB0(&D_80083DD0[0], 255, 255, 255);
    setXY4(&D_80083DD0[0], 0, 0, 512, 0, 0, 240, 512, 240);
    setSemiTrans(&D_80083DD0[0], 1);
    D_80083DD0[1] = D_80083DD0[0];
    D_800839EC = func_80050E10(func_80052898("BFNTCTRL", D_800833A8));
    func_80036DF0("WARNING2");
    D_800839E8 = func_8003DAC8(0x9C, 0, 1);
    D_800839D4 = func_8003DAC8(0x30, 0, 1);
    D_800839D8 = func_8003DAC8(0x34, 0, 1);
    D_800839DC = func_8003DAC8(8, 0, 1);
    D_800839E0 = func_8003DAC8(8, 0, 1);
    func_80045638(400, 1);
    func_800457C0(&D_800798F4, "BFNTLGSM", 0);
    func_800457C0(&D_80079A94, "BFNTSMSM", 0);
    D_800798F4.id = func_80045AE4(&D_800798F4);
    D_80079A94.id = func_80045AE4(&D_80079A94);
    D_800839F0 = func_80050E10(func_80052898("BLST0466", D_800833A8));
    func_80045C20(D_800798F4.id, 1, 0x1000, 1, 0, 1);
    D_8008339C = func_80050E10(func_80052898("S_SCREEN", D_800833A8));
    BOOT_PARAMS->unk60 = 0;
    func_80046E48(BOOT_PARAMS->unk28);
    D_8008361C = BOOT_PARAMS->unk24;
    if (BOOT_PARAMS->unkA8 == 0)
    {
        func_8003F7E4();
    }
    func_80037CA4();
    func_80036DF0("L_BLASTO");
    func_8003D13C();
    func_8004D5FC();
    func_80036DF0(NULL);
    if (BOOT_PARAMS->unkA8 == 0)
    {
        func_80044078(320, 240);
        func_80044060(0, 0, 0, 0);
        func_80044088(&D_80079864[0], D_800798DC[0]);
        func_80046CC0();
        func_80044038(105, func_8003C7DC);
        func_80044370(&D_80079864[0]);
    }
    func_8003C7DC(0);
    func_8003D13C();
    func_8003ED0C();
    func_8003D13C();
    D_80083340 = func_80050E10(func_80052898("M_SCREEN", D_800833A8));
    D_800833A0 = func_80050E10(func_80052898("C_SCREEN", D_800833A8));
    D_800833A4 = func_80050E10(func_80052898("V_SCREEN", D_800833A8));
    func_8003D13C();
    if (BOOT_PARAMS->unkB4 >= 2)
    {
        func_8003778C(&D_800791A0);
        BOOT_PARAMS->unkB4 = 1;
    }
    func_8003D13C();
    func_8003778C(&D_80079164);
    DrawSync(0);
    ClearOTagR(D_80087F18[0], 0x800);
    ClearOTagR(D_80087F18[1], 0x800);
    func_80038210();
    func_8003DB38(D_800839F0);
    func_80045B40(D_800798F4.id);
    func_80045A94(&D_800798F4);
    func_80045B40(D_80079A94.id);
    func_80045A94(&D_80079A94);
    func_80045754();
    func_8003DB38(D_800839E0);
    func_8003DB38(D_800839DC);
    func_8003DB38(D_800839D8);
    func_8003DB38(D_800839D4);
    func_8003DB38(D_800839E8);
    func_8003DB38(D_800839EC);
    if (BOOT_PARAMS->unk8 == 0 && BOOT_PARAMS->unk60 == 0 && BOOT_PARAMS->unkB0 == 0)
    {
        func_80044078(320, 240);
        func_80044060(0, 0, 0, 0);
        func_80044088(&D_80079864[1], D_800798DC[1]);
        func_80044038(20, func_8003C850);
        func_80046CC0();
        played = func_80044370(&D_80079864[1]);
    }
    else
    {
        played = 0;
    }
    func_8003C850(0);
    if (played != 0 && BOOT_PARAMS->unk8 == 0 && BOOT_PARAMS->unk60 == 0 && BOOT_PARAMS->unkB0 == 0)
    {
        func_80044078(320, 240);
        func_80044060(0, 0, 0, 0);
        func_80044088(&D_80079864[2], D_800798DC[2]);
        func_80046CC0();
        if (func_80044370(&D_80079864[2]) != 0)
        {
            func_80044078(320, 240);
            func_80044060(0, 0, 0, 0);
            func_80044088(&D_80079864[3], D_800798DC[3]);
            func_80046CC0();
            func_80044370(&D_80079864[3]);
        }
    }
    BOOT_PARAMS->unkA8 = 1;
    func_8003D13C();
}

const char D_80034988[] = "M_SWITCH";
const char D_80034994[] = "M_OVERLY";
const char D_800349A0[] = "M_CARD2C";
const char D_800349AC[] = "M_CARD2B";
const char D_800349B8[] = "M_CARD2A";
const char D_800349C4[] = "M_CARD1C";
const char D_800349D0[] = "M_CARD1B";

/* Wait until `frames` vblanks have passed since `start`. */
void func_80037710(s32 start, s32 frames)
{
    s32 elapsed;

    elapsed = VSync(-1) - start;
    func_80047E94();
    while (elapsed < frames)
    {
        VSync(0);
        func_80047E94();
        elapsed = VSync(-1) - start;
    }
}

/* Run `screen` (and the screens it switches to) until the front end exits. */
void func_8003778C(Screen *screen)
{
    RECT rect;
    Screen *current = screen;

    ClearOTagR(D_80087F18[0], 0x800);
    ClearOTagR(D_80087F18[1], 0x800);
    BOOT_PARAMS->unkB0 = 0;
    if (current != &D_800791A0)
    {
        rect.x = D_801BED20[D_80083744].disp.x;
        rect.y = D_801BED20[D_80083744].disp.y;
        rect.w = 512;
        rect.h = 240;
        LoadImage(&rect, D_800839F0 + 5);
        func_800535D0(D_80087F18[D_80083744] + 0x800 - 1);
        rect.x = D_801BED20[D_80083744].disp.x;
        rect.y = D_801BED20[D_80083744].disp.y;
        rect.w = 512;
        rect.h = 240;
        LoadImage(&rect, D_800839F0 + 5);
        func_800535D0(D_80087F18[D_80083744] + 0x800 - 1);
        rect.x = D_801BED20[D_80083744].disp.x;
        rect.y = D_801BED20[D_80083744].disp.y;
        rect.w = 512;
        rect.h = 240;
        LoadImage(&rect, D_800839F0 + 5);
    }
    SetDispMask(1);
    ClearOTagR(D_80087F18[D_80083744], 0x800);
    D_80083C1C = D_80087F18[D_80083744];
    func_80053FD8();
    while (D_800839E4 == 0)
    {
        current->update(&current);
        func_8003C4C8();
    }
}

/* Apply the sound settings passed in the boot parameters. */
void func_800379AC(void)
{
    func_8004CB9C(D_800833C4);
    func_8004C5A0(D_800833C4);
    func_800488E8(0, BOOT_PARAMS->unk1C);
    func_800488E8(1, BOOT_PARAMS->unk18);
    func_800488E8(2, BOOT_PARAMS->unk20);
    func_80046E48(BOOT_PARAMS->unk28);
    D_8008361C = BOOT_PARAMS->unk24;
}

/* The alphabetically first name of a NULL-terminated list. */
char *func_80037A34(char **names)
{
    char *first = *names;

    if (first != NULL)
    {
        do
        {
            if (first == NULL || strcmp(first, *names) > 0)
            {
                first = *names;
            }
            names++;
        } while (*names != NULL);
    }
    func_8003D13C();
    return first;
}

/* Load the front end's TIMs, which are packed in one file, and record where
 * each one is in memory (D_801BBC60, in the order of D_800791AC). */
void func_80037AB0(void)
{
    char path[0x80];
    char first[0x80];
    char **names;
    s32 i;
    s32 size;
    s32 base;
    void *file;

    sprintf(first, "LEVEL1\\TIM\\FRONTEND\\%s.TIM", func_80037A34(D_800791AC));
    func_8003D13C();
    size = 0;
    names = D_800791AC;
    while (*names != NULL)
    {
        sprintf(path, "LEVEL1\\TIM\\FRONTEND\\%s.TIM", *names);
        names++;
        size += 4 + func_8005E220(path);
    }
    size += 0x2800;
    base = func_8005E148(first);
    func_8003D13C();
    file = func_80050C20(first, size);
    size += 0x2800;
    D_80083CA8 = func_8003DB5C(size, 1);
    func_8003D9C4(D_80083CA8, file, size);
    func_80050C20(NULL, 0);
    for (i = 0; D_800791AC[i] != NULL; i++)
    {
        sprintf(path, "LEVEL1\\TIM\\FRONTEND\\%s.TIM", D_800791AC[i]);
        D_801BBC60[i] = (s32)D_80083CA8 + func_8005E148(path) - base;
    }
    func_8003D13C();
}

/* Value stored for `name`, 0 if it isn't in the table. */
s32 func_80037C14(char *name)
{
    s32 i;

    for (i = 0; D_800791AC[i] != NULL; i++)
    {
        if (strcmp(name, D_800791AC[i]) == 0)
        {
            return D_801BBC60[i];
        }
    }
    func_8003D13C();
    return 0;
}

/* Load the front end's pictures and look up where each one ended up. */
void func_80037CA4(void)
{
    TIM_IMAGE tim;
    u8 unused[0x64];
    u16 i;

    func_80037AB0();
    func_800545EC(D_8008339C);
    func_800545F8(&tim);
    func_80037E74(tim.prect->x, tim.prect->y, tim.crect->x, tim.crect->y);
    func_80036DF0(D_800833DC);
    for (i = 0; i < 12; i++)
    {
        if ((D_800839D4[i] = func_80037C14(D_80078F8C[i].name)) == 0)
        {
            func_8003D13C();
        }
    }
    for (i = 0; i < 13; i++)
    {
        if ((D_800839D8[i] = func_80037C14(D_80078FEC[i].name)) == 0)
        {
            func_8003D13C();
        }
    }
    for (i = 0; i < 2; i++)
    {
        if ((D_800839DC[i] = func_80037C14(D_8007907C[i].name)) == 0)
        {
            func_8003D13C();
        }
    }
    for (i = 0; i < 2; i++)
    {
        if ((D_800839E0[i] = func_80037C14(D_800790B4[i].name)) == 0)
        {
            func_8003D13C();
        }
    }
    func_80036DF0(D_800833E4);
    func_80051348("frontend.c", 1750, "LoadFrontEndArt");
}

/* Set up the overlay (two 256x240 halves of the picture at x, y in VRAM,
 * with the CLUT at clutX, clutY) and the two translucent quads. */
void func_80037E74(s16 x, s16 y, s16 clutX, s16 clutY)
{
    u8 unused[0x18];
    POLY_FT4 *p;

    p = &D_80083D30[0][0];
    setPolyFT4(p);
    setRGB0(p, 128, 128, 128);
    setXY4(p, 0, 0, 255, 0, 0, 240, 255, 240);
    setUV4(p, 0, 0, 255, 0, 0, 240, 255, 240);
    p->tpage = getTPage(1, 0, x, y);
    p->clut = getClut(clutX, clutY);
    p = &D_80083D30[0][1];
    setPolyFT4(p);
    setRGB0(p, 128, 128, 128);
    setXY4(p, 255, 0, 510, 0, 255, 240, 510, 240);
    setUV4(p, 0, 0, 255, 0, 0, 240, 255, 240);
    p->tpage = getTPage(1, 0, x + 128, y);
    p->clut = getClut(clutX, clutY);
    D_80083D30[1][0] = D_80083D30[0][0];
    D_80083D30[1][1] = D_80083D30[0][1];
    setPolyF4(&D_80083E00[0]);
    setRGB0(&D_80083E00[0], 255, 255, 255);
    setSemiTrans(&D_80083E00[0], 1);
    D_80083E00[1] = D_80083E00[0];
    setPolyF4(&D_80083E30[0]);
    setRGB0(&D_80083E30[0], 128, 128, 128);
    SetSemiTrans(&D_80083E30[0], 1);
    D_80083E30[1] = D_80083E30[0];
}

/* Free the front end's allocations. */
void func_80038210(void)
{
    if (D_800833A4 != NULL)
    {
        func_8003DB38(D_800833A4);
    }
    if (D_800833A0 != NULL)
    {
        func_8003DB38(D_800833A0);
    }
    if (D_80083340 != NULL)
    {
        func_8003DB38(D_80083340);
    }
    if (D_8008339C != NULL)
    {
        func_8003DB38(D_8008339C);
    }
    func_8003DB38(D_80083CA8);
}

/* Play the menu sound for `cue`. */
void func_8003828C(s32 cue)
{
    if (cue < 10)
    {
        if (func_80052E04() != 0)
        {
            func_80052DC0();
        }
        func_80049268('mdlg', D_800794D4[cue], 0x7F, 0, 0, 0);
    }
}

/* Show the active cheats and check the pad for cheat codes. */
void func_800382FC(void)
{
    char active[16] = "---------------";
    char text[0x50];
    s32 i;
    s32 count;
    s32 pressed;
    s32 j;

    for (i = 0, count = 0; i < 16; i++)
    {
        if (D_80079214[i].flag == 0)
        {
            break;
        }
        if (BOOT_PARAMS->unkB8 & D_80079214[i].flag)
        {
            count++;
            active[i] = D_80079214[i].letter;
        }
    }
    active[i] = '\0';
    if (count != 0)
    {
        sprintf(text, "CHEAT: %s\n", active);
        func_80045C20(D_800798F4.id, 1, 0xC00, 0, 0, 1);
        func_80046AA0(256, 150, text, 0);
        func_80045C20(D_800798F4.id, 1, 0x1000, 1, 0, 1);
    }
    pressed = D_80083D00 & ~D_80083BC8 & 0xF000;
    if (pressed != 0)
    {
        for (i = 0; i < 16; i++)
        {
            if (D_80079214[i].flag == 0)
            {
                return;
            }
            if (pressed & ~D_80079214[i].code[D_80079214[i].progress])
            {
                D_80079214[i].progress = 0;
            }
            else
            {
                D_80079214[i].progress++;
            }
            if (D_80079214[i].code[D_80079214[i].progress] == 0)
            {
                BOOT_PARAMS->unkB8 ^= D_80079214[i].flag;
                func_8003D13C();
                for (j = 0; j < 16; j++)
                {
                    D_80079214[j].progress = 0;
                }
                func_8003828C(i);
                return;
            }
        }
    }
}

const char D_80034A30[] = "CONTROLLER";
const char D_80034A3C[] = "START GAME";
const char D_80034A48[] = "VIEW BABES";
const char D_80034A54[] = "DIVE-SWIM/JET";
const char D_80034A64[] = "RISE-SWIM/JET";

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80038578);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80039864);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003ABC8);

/* Assign `value` to `slot` of the remapping table, swapping it with the
 * slot that had it. */
void func_8003BDA4(s16 slot, s16 value)
{
    u8 old = BUTTON_MAP[slot];
    s16 i;

    for (i = 0; i < 8; i++)
    {
        if (BUTTON_MAP[i] == value)
        {
            break;
        }
    }
    BUTTON_MAP[i] = old;
    BUTTON_MAP[slot] = value;
}

/* The quit screen: on confirmation, hand the saved data to the next
 * executable and leave the front end. */
void func_8003BE34(Screen **current)
{
    Screen *screen = *current;

    D_800839F4 = 0;
    func_80045C20(D_80079A94.id, 1, 0x1000, 0, 1, 3);
    func_8003F744(-1, 0, -1);
    if (func_8003E198(0, 0, D_80083340) != 0)
    {
        func_8003D9C4((void *)0x80010100, D_80083C18, D_80083C48);
        BOOT_PARAMS->unk60 = 1;
        BOOT_PARAMS->unk64 = D_80083CFC;
        func_8003DB38(D_80083C18);
        D_800839E4 = 1;
    }
    *current = screen->links[2].next;
    func_80045C20(D_800798F4.id, 1, 0x1000, 1, 0, 1);
}

/* The ending: show FINAL1..9 in turn (a button skips the rest), then go back. */
#ifdef NON_MATCHING
/* Matches except that the original uses $fp where this uses $s7 (it never
 * uses $s7, as if built with -ffixed-s7). */
void func_8003BF38(Screen **current)
{
    char *names[9] = {
        D_80083428, D_80083430, D_80083438, D_80083440, D_80083448, D_80083450, D_80083458, D_80083460, D_80083468,
    };
    Screen *screen = *current;
    s16 i;
    u8 skip;
    s32 start;
    s32 elapsed;

    D_800839F4 = 1;
    skip = 0;
    if (D_8008339C != NULL)
    {
        func_8003DB38(D_8008339C);
    }
    func_8003DB38(D_800839F0);
    for (i = 0; i < 9; i++)
    {
        D_800839F0 = (u_long *)func_80050D58(func_80052898(names[i], D_800833A8));
        if (D_800839F0 == NULL)
        {
            continue;
        }
        while (!func_8003C2D8(-7))
        {
            func_8003C4C8();
            if (func_80053888(0, 0x10) || func_80053888(0, 0x800))
            {
                skip = 1;
                break;
            }
        }
        start = VSync(-1);
        while (!skip)
        {
            func_80053888(0, 0x40);
            func_8003C4C8();
            elapsed = VSync(-1) - start;
            if (func_80053888(0, 0x40))
            {
                break;
            }
            if (func_80053888(0, 0x10) || func_80053888(0, 0x800))
            {
                skip = 1;
                break;
            }
            if (elapsed >= 480)
            {
                break;
            }
        }
        while (!func_8003C2D8(7))
        {
            func_8003C4C8();
            if (func_80053888(0, 0x10) || func_80053888(0, 0x800))
            {
                skip = 1;
            }
        }
        if (skip)
        {
            setRGB0(&D_80083DD0[0], 255, 255, 255);
            setRGB0(&D_80083DD0[1], 255, 255, 255);
            break;
        }
        func_8003C4C8();
    }
    *current = screen->links[2].next;
    func_80050D58(0);
    D_800839F0 = func_80050E10(func_80052898("BLST0466", D_800833A8));
    D_8008339C = func_80050E10(func_80052898("S_SCREEN", D_800833A8));
    SetDrawMode(&D_80083E60[D_80083744 ^ 1], 0, 0, GetTPage(2, 2, 0, 0), NULL);
    addPrim(D_80083C1C, &D_80083DD0[D_80083744 ^ 1]);
    addPrim(D_80083C1C, &D_80083E60[D_80083744 ^ 1]);
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003BF38);
/* The initialiser of its `names`. */
char *const D_80034A74[9] = {
    D_80083428, D_80083430, D_80083438, D_80083440, D_80083448, D_80083450, D_80083458, D_80083460, D_80083468,
};
#endif

const char D_80034A98[] = "REST BOTH STICKS in CENTER";
const char D_80034AB4[] = "MOVE BOTH STICKS TO MAXIMUM UP";
const char D_80034AD4[] = "MOVE BOTH STICKS TO MAXIMUM DOWN";
const char D_80034AF8[] = "MOVE BOTH STICKS TO MAXIMUM RIGHT";
const char D_80034B1C[] = "MOVE BOTH STICKS TO MAXIMUM LEFT";

/* Fade the screen by `step` (negative: towards black). Returns 1 once the
 * fade has reached black or white. */
u8 func_8003C2D8(s8 step)
{
    u8 done = 0;

    if (step < 0)
    {
        if (D_80083DD0[0].r0 + step < 0)
        {
            setRGB0(&D_80083DD0[0], 0, 0, 0);
            done = 1;
        }
        else
        {
            D_80083DD0[0].r0 += step;
            D_80083DD0[0].g0 += step;
            D_80083DD0[0].b0 += step;
        }
    }
    else if (D_80083DD0[0].r0 + step >= 256)
    {
        setRGB0(&D_80083DD0[0], 0xFF, 0xFF, 0xFF);
        done = 1;
    }
    else
    {
        D_80083DD0[0].r0 += step;
        D_80083DD0[0].g0 += step;
        D_80083DD0[0].b0 += step;
    }
    D_80083DD0[1].r0 = D_80083DD0[0].r0;
    D_80083DD0[1].g0 = D_80083DD0[0].g0;
    D_80083DD0[1].b0 = D_80083DD0[0].b0;
    SetDrawMode(&D_80083E60[D_80083744], 0, 0, GetTPage(2, 2, 0, 0), NULL);
    addPrim(D_80083C1C, &D_80083DD0[D_80083744]);
    addPrim(D_80083C1C, &D_80083E60[D_80083744]);
    return done;
}

/* End of frame: draw (or flip to) the current buffer, then start the next. */
void func_8003C4C8(void)
{
    RECT rect;

    if (D_800839F4 == 0)
    {
        addPrim(&D_80083C1C[6], &D_80083D30[D_80083744][1]);
        addPrim(&D_80083C1C[6], &D_80083D30[D_80083744][0]);
        func_8005814C();
        func_800535D0(&D_80087F18[D_80083744][0x7FF]);
    }
    else
    {
        func_8005814C();
        DrawSync(0);
        VSync(0);
        PutDrawEnv(&D_801BEC68[D_80083744]);
        PutDispEnv(&D_801BED20[D_80083744]);
        rect.x = D_801BEC68[D_80083744].clip.x;
        rect.y = D_801BEC68[D_80083744].clip.y;
        rect.w = 512;
        rect.h = 240;
        LoadImage(&rect, D_800839F0 + 5);
        DrawSync(0);
        DrawOTag(&D_80087F18[D_80083744][0x7FF]);
        D_80083744 ^= 1;
    }
    func_800527D0();
    ClearOTagR(D_80087F18[D_80083744], 0x800);
    D_80083C1C = D_80087F18[D_80083744];
    func_80053FD8();
    func_80045B98();
    D_80083C70 = (u8 *)0x80010100 + ((s32)D_24700 / 2) * D_80083744;
}

/* Debug print, empty in this build. */
void func_8003C73C(s32 a, s32 b, s32 c, ...)
{
}

/* Play one of the five dialogue cues not played yet. */
void func_8003C74C(void)
{
    s32 cue;

    if (func_80052E04() == 0)
    {
        cue = func_8004EA98(5, &D_80083470, 0);
        func_80049268('mdlg', D_800794E8[cue], 0x7F, 0, 0, 0);
        D_80083470 |= 1 << cue;
    }
}

s32 func_8003C7CC(void)
{
    return 1;
}

s32 func_8003C7D4(void)
{
    return 0;
}

void func_8003C7DC(s32 arg)
{
    if (arg == -1)
    {
        D_80083474 = 0;
    }
    else if (D_80083474 == 0)
    {
        func_800493E0(D_80083C0C, D_80079D08[D_8008363C].unkC, -2, -2);
        D_80083474 = 1;
    }
}

void func_8003C850(s32 arg)
{
    if (arg == -1)
    {
        D_80083475 = 0;
    }
    else if (D_80083475 == 0)
    {
        func_800497D8();
        D_80083475 = 1;
    }
}

void func_8003C89C(void)
{
}

/* Draw a four-pointed star around `centre`: four Gouraud triangles, bright
 * at the centre and a quarter as bright at the tips, `size` long each. */
void func_8003C8A4(s32 r, s32 g, s32 b, s16 *centre, s16 *size)
{
    POLY_G3 *p;
    s32 i;

    for (i = 0; i < 4; i++)
    {
        p = (POLY_G3 *)D_80083C70;
        setPolyG3((POLY_G3 *)D_80083C70);
        D_80083C70 += sizeof(POLY_G3);
        setRGB0(p, r, g, b);
        setRGB1(p, r >> 2, g >> 2, b >> 2);
        setRGB2(p, r >> 2, g >> 2, b >> 2);
        if ((i & 1) == 0)
        {
            p->x0 = centre[0];
            p->y0 = centre[1];
            p->x1 = centre[0];
            p->y1 = centre[1] + size[i];
            p->x2 = centre[0] + size[(i + 1) % 4];
            p->y2 = centre[1];
        }
        else
        {
            p->x0 = centre[0];
            p->y0 = centre[1];
            p->x1 = centre[0] + size[i];
            p->y1 = centre[1];
            p->x2 = centre[0];
            p->y2 = centre[1] + size[(i + 1) % 4];
        }
        addPrim(D_80083C1C + 1, p);
    }
}

/* ---- .sdata (in address order; the strings and some of the variables
 * become literals / static locals once the rest of the object is C) ------- */
void *D_80083340 = NULL;
char D_80083344[] = "ANALOG";
char D_8008334C[] = "EXIT";
char D_80083354[] = "CONFIG";
char D_8008335C[] = "DONE";
char D_80083364[] = "DEFAULT";
char D_8008336C[] = "SHOOT";
char D_80083374[] = "SPECIAL";
char D_8008337C[] = "S_GLASS";
char D_80083384[] = "S_DIAL";
char D_8008338C[] = "S_ARROW";
char D_80083394[] = "S_MONO";
void *D_8008339C = NULL;
void *D_800833A0 = NULL;
void *D_800833A4 = NULL;
char D_800833A8[] = "TIM";
char D_800833AC[] = "BABES";
char D_800833B4[] = "BLASTO";
s32 D_800833BC = 0;
s32 D_800833C0 = 0;
char D_800833C4[] = "SHELL";
char D_800833CC[] = "M_MESS2";
char D_800833D4[] = "M_MESS1";
char D_800833DC[] = "L_SCEA";
char D_800833E4[] = "L_SISA";
u8 D_800833EB = 1;
u8 D_800833EC[4] = {1};
char D_800833F0[] = "START";
char D_800833F8[] = "OPTIONS";
char D_80083400[] = "LOAD";
char D_80083408[] = "SOUND";
char D_80083410[] = "CREDITS";
char D_80083418[] = "%j%s";
char D_80083420[] = "%s";
u8 D_80083423 = 1;
s32 D_80083424 = 1;
char D_80083428[] = "FINAL1";
char D_80083430[] = "FINAL2";
char D_80083438[] = "FINAL3";
char D_80083440[] = "FINAL4";
char D_80083448[] = "FINAL5";
char D_80083450[] = "FINAL6";
char D_80083458[] = "FINAL7";
char D_80083460[] = "FINAL8";
char D_80083468[] = "FINAL9";
s32 D_80083470 = 0;
u8 D_80083474 = 0;
u8 D_80083475 = 0;

/* The analog calibration screen: shows both sticks and the range seen so
 * far, and steps through the prompts (X: next, triangle: back). */
void func_8003CA7C(void)
{
    DVECTOR pos;
    s16 cross[4] = {-32, 64, 32, -64};
    s16 range[4];
    s16 dot[4] = {-2, 4, 2, -4};
    s32 i;

    func_80045C20(D_80079A94.id, 1, 0x1400, 1, 1, 1);
    func_80046AA0(256, 64, "CALIBRATE CONTROLLER", 0);
    func_80046AA0(256, 168, D_800794F0[D_80083C80 & 0xFF], 0);
    func_80046AA0(256, 184, "THEN RELEASE CONTROLS AND PRESS X", 0);
    func_80045C20(D_80079A94.id, 1, 0x1000, 1, 1, 1);
    func_80046AA0(256, 208, "# TO GO BACK", 0);
    if (D_801BB2D8[0][0] == D_801BB2D8[0][1] || !(D_80083C80 & 0x100))
    {
        D_801BB2D8[0][0] = -40;
        D_801BB2D8[0][1] = 40;
        D_801BB2D8[0][2] = -40;
        D_801BB2D8[0][3] = 40;
        D_801BB2D8[1][0] = -40;
        D_801BB2D8[1][1] = 40;
        D_801BB2D8[1][2] = -40;
        D_801BB2D8[1][3] = 40;
        D_80083C80 |= 0x100;
    }
    pos.vx = (D_80083CAC >> 1) + 160;
    pos.vy = (-D_80083CB0 >> 2) + 128;
    func_8003C8A4(200, 200, 200, &pos.vx, dot);
    pos.vx = (D_80083CB4 >> 1) + 352;
    pos.vy = (-D_80083CB8 >> 2) + 128;
    func_8003C8A4(200, 200, 200, &pos.vx, dot);
    pos.vy = 128;
    for (i = 0; i < 2; i++)
    {
        range[0] = -D_801BB2D8[i][2] >> 2;
        range[1] = D_801BB2D8[i][1] >> 1;
        range[2] = -D_801BB2D8[i][3] >> 2;
        range[3] = D_801BB2D8[i][0] >> 1;
        pos.vx = 160 + i * 192;
        func_8003C8A4(0, 200, 0, &pos.vx, range);
        func_8003C8A4(200, 0, 0, &pos.vx, cross);
    }
    switch ((D_80083C80 & 0xFF) - 1)
    {
        case 2:
            if (D_80083CB0 < D_801BB2D8[0][2])
            {
                D_801BB2D8[0][2] = D_80083CB0;
            }
            if (D_80083CB8 < D_801BB2D8[1][2])
            {
                D_801BB2D8[1][2] = D_80083CB8;
            }
            break;
        case 1:
            if (D_80083CAC > D_801BB2D8[0][1])
            {
                D_801BB2D8[0][1] = D_80083CAC;
            }
            if (D_80083CB4 > D_801BB2D8[1][1])
            {
                D_801BB2D8[1][1] = D_80083CB4;
            }
            break;
        case 3:
            if (D_80083CB0 > D_801BB2D8[0][3])
            {
                D_801BB2D8[0][3] = D_80083CB0;
            }
            if (D_80083CB8 > D_801BB2D8[1][3])
            {
                D_801BB2D8[1][3] = D_80083CB8;
            }
            break;
        case 0:
            if (D_80083CAC < D_801BB2D8[0][0])
            {
                D_801BB2D8[0][0] = D_80083CAC;
            }
            if (D_80083CB4 < D_801BB2D8[1][0])
            {
                D_801BB2D8[1][0] = D_80083CB4;
            }
            break;
    }
    if (func_80053888(0, 0x40) != 0)
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        D_80083C80++;
        if (D_800794F0[D_80083C80 & 0xFF] == NULL)
        {
            D_80083C80 = 0;
            D_801BACE0[0] = D_80083CAC;
            D_801BACE0[1] = D_80083CB0;
            D_801BACE0[2] = D_80083CB4;
            D_801BACE0[3] = D_80083CB8;
            func_8003D9C4(BOOT_PARAMS->unk68[0], D_801BB2D8[0], 16);
            func_8003D9C4(BOOT_PARAMS->unk68[1], D_801BB2D8[1], 16);
            func_8003D9C4(BOOT_PARAMS->unk88, D_801BACE0, 16);
            BOOT_PARAMS->unk98[0] = D_80083CAC;
            BOOT_PARAMS->unk98[1] = D_80083CB0;
            BOOT_PARAMS->unk98[2] = D_80083CB4;
            BOOT_PARAMS->unk98[3] = D_80083CB8;
        }
    }
    else if (func_80053888(0, 0x10) != 0)
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        if ((D_80083C80 & 0xFF) < 5)
        {
            D_801BB2D8[0][(D_80083C80 & 0xFF) - 1] = D_801BB2D8[1][(D_80083C80 & 0xFF) - 1] =
                (D_80083C80 & 1) ? -40 : 40;
        }
        D_80083C80--;
        if ((D_80083C80 & 0xFF) > 0)
        {
            D_801BB2D8[0][(D_80083C80 & 0xFF) - 1] = D_801BB2D8[1][(D_80083C80 & 0xFF) - 1] =
                (D_80083C80 & 1) ? -40 : 40;
        }
        else
        {
            D_80083C80 = 0;
        }
    }
}
