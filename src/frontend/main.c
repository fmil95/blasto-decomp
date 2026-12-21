/*
 * FRONTEND: main loop and menus (the first object of FRONTEND.EXE).
 */

#include "main.h"
#include "gp.h"
#include "../engine/heap.h"
#include "../engine/memcard.h"
#include "../engine/script.h"
#include "audio.h"
#include "cardai.h"
#include "cd.h"
#include "display.h"
#include "draw.h"
#include "lfs.h"
#include "movie.h"
#include "pad.h"
#include "sound.h"
#include "soundsys.h"
#include "system.h"
#include "texload.h"
#include "text.h"
#include "texture.h"

/* ---- .rodata: strings referenced from .data (in address order, around the
 * literals of the C functions) -------------------------------------------- */
#ifdef PLATFORM_PC
/* The controller screen strcpy()s its swim labels over these two (through
 * D_80078C80/84). PS1 .rodata is RAM; on PC const data is read-only. */
char D_80034800[] = "NULBXXXXXXXXX";
char D_80034810[] = "NULAXXXXXXXXX";
#else
const char D_80034800[] = "NULBXXXXXXXXX";
const char D_80034810[] = "NULAXXXXXXXXX";
#endif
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

#ifdef PLATFORM_PC
/* skip_intros=1 in blasto.ini: no logos or intro movie on the first run, as
 * when the front end comes back from a game (frontend_pc.c). */
int pc_skip_intros(void);
#endif

/* Show the full-screen picture `name` (a TIM), fading out of the previous
 * one once it has been up for two seconds; NULL just fades out the last
 * one. Skipped once the front end has run before. */
void func_80036DF0(char *name)
{
    void *image = NULL;
    s32 loaded = 0;

#ifdef PLATFORM_PC
    if (BOOT_PARAMS->unkA8 == 0 && !pc_skip_intros())
#else
    if (BOOT_PARAMS->unkA8 == 0)
#endif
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
#ifdef PLATFORM_PC
    if (BOOT_PARAMS->unkA8 == 0 && !pc_skip_intros())
#else
    if (BOOT_PARAMS->unkA8 == 0)
#endif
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
#ifdef PLATFORM_PC
    /* the logos before the intro: Cross (Space) moves on to the next */
    func_80053FD8();
#endif
    while (elapsed < frames)
    {
        VSync(0);
        func_80047E94();
#ifdef PLATFORM_PC
        func_80053FD8();
        if (func_80053888(0, 0x40)) /* Cross, as the front end reads the pad */
        {
            break;
        }
#endif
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
        func_80049268(0x6D646C67 /* "mdlg" */, D_800794D4[cue], 0x7F, 0, 0, 0);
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

/* .sdata, in address order; the title menu's literals follow these. */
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
u8 D_800833EC = 1;
u8 D_800833ED = 0;
s8 D_800833EE = 0;

/* Front-end title menu: START/OPTIONS, then LOAD/CREDITS/SOUND/CONTROLLER,
 * or START GAME/VIEW BABES. */
s16 D_80083960;     /* pulse of the selected entry (0..15) */
s32 D_80083964;     /* idle frames (attract mode) */
s16 D_80083968;     /* sprites made so far */
Screen *D_8008396C; /* the screen to go to after the fade */
u8 D_800839F8;      /* fading out */
u8 D_800839FC;      /* fading in */
u8 D_80083A00;

#define MENU_SPRITES ((Sprite **)D_800839E8)

void func_80038578(Screen **current)
{
    Screen *screen;
    s32 loaded;
    u8 count;
    s32 next;
    s32 prev;
    s16 i;
    s16 j;
    s16 k;
    u16 n;
    Sprite *sprite;
    SpriteLayout *layout;
    s16 y2;
    s32 h;
    char *load;
    char *credits;
    char *start;
    char *options;
    char *babes;
    char *game;
    char *sound;
    char *controller;
    s32 x;

    loaded = 0;
    count = 2;
    next = 0;
    prev = 0;
    screen = *current;
    start = "START";
    options = "OPTIONS";
    load = "LOAD";
    sound = "SOUND";
    credits = "CREDITS";
    controller = "CONTROLLER";
    game = "START GAME";
    babes = "VIEW BABES";
    if (D_800833EC != 0)
    {
        k = 0x25;
        for (i = 0; i < 2; i++)
        {
            func_800565B0(D_800790B4[i].name, D_800839E0[i]);
            j = 0;
            sprite = func_80059C98(D_800790B4[i].name);
            n = D_800790B4[i].count;
            for (; j < (s16)n; j++, k++)
            {
                MENU_SPRITES[k] = sprite;
                layout = &D_8007908C[D_80083968];
                sprite->x = layout->x;
                sprite->y = layout->y;
                sprite->w = layout->w;
                sprite->h = layout->h;
                sprite->unkC = layout->unk10;
                sprite->flags = 0x10;
                if ((s16)n != 1)
                {
                    sprite->u0 = layout->unk8;
                    sprite->v0 = layout->unkA;
                    sprite->u1 = layout->unkC;
                    sprite->v1 = layout->unkE;
                    if (j + 1 < (s16)n)
                    {
                        sprite = func_80059C98(D_800790B4[i].name);
                    }
                }
                D_80083968++;
            }
        }
        loaded = 1;
        D_800833EC = 0;
        D_800833EB = 1;
    }
    if (D_800833EB != 0)
    {
        D_800839F4 = 1;
        func_80045C20(-1, -1, 0x1000, 1, -1, -1);
        D_80083964 = 0;
        D_80083960 = 0;
        if (!(u8)loaded)
        {
            D_800839FC = 1;
        }
        else
        {
            D_800833EB = 0;
        }
        if (D_800833ED == 1)
        {
            MENU_SPRITES[38]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[37]->flags &= ~SPRITE_HIDDEN;
        }
    }
    if (D_80083964++ >= 0x835)
    {
        D_800839E4 = 1;
        D_800833EC = 1;
        BOOT_PARAMS->unk8 = 1;
    }
    if (D_80083D00 != 0)
    {
        D_80083964 = 0;
    }
    switch (D_800833ED)
    {
        case 1:
            count = 5;
            break;
        case 0:
        case 2:
            count = 2;
            break;
    }
    /* j is reused as the pulse brightness offset */
    j = (D_80083960 < 8) ? D_80083960 - 4 : 12 - D_80083960;
    h = func_80045CDC(D_800798F4.id);
    switch (D_800833ED)
    {
        case 0:
            next = 0x1000;
            prev = 0x4000;
            switch (D_800833EE)
            {
                case 0:
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(start) >> 1), y2, "%j%s", j, start);
                    func_80045C20(-1, -1, -1, 1, -1, -1);
                    func_80045F54(0x100 - (func_80045D2C(options) >> 1), 0x14, "%s", options);
                    func_80045C20(-1, -1, 0x1000, 1, -1, -1);
                    break;
                case 1:
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(start) >> 1), y2, "%s", start);
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    func_80045F54(0x100 - (func_80045D2C(options) >> 1), 0x14, "%j%s", j, options);
                    func_80045C20(-1, -1, 0x1000, 1, -1, -1);
                    break;
            }
            break;
        case 1:
            next = 0x2000;
            prev = 0x8000;
            switch (D_800833EE)
            {
                case 0:
                {
                    s16 y;

                    MENU_SPRITES[38]->flags |= SPRITE_HIDDEN;
                    MENU_SPRITES[37]->flags &= ~SPRITE_HIDDEN;
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    y = 0x78 - ((s16)h >> 1);
                    func_80045F54(0x200 - func_80045D2C(load), y, "%j%s", j, load);
                    func_80045C20(-1, -1, -1, 1, -1, -1);
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(credits) >> 1), y2, "%s", credits);
                    func_80045F54(0, y, "%s", sound);
                    func_80045F54(0x100 - (func_80045D2C(controller) >> 1), 0x14, "%s", controller);
                    break;
                }
                case 2:
                {
                    s16 y;

                    y = 0x78 - ((s16)h >> 1);
                    func_80045F54(0x200 - func_80045D2C(load), y, "%s", load);
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(credits) >> 1), y2, "%s", credits);
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    func_80045F54(0, y, "%j%s", j, sound);
                    func_80045C20(-1, -1, -1, 1, -1, -1);
                    func_80045F54(0x100 - (func_80045D2C(controller) >> 1), 0x14, "%s", controller);
                    break;
                }
                case 1:
                {
                    s16 y;

                    y = 0x78 - ((s16)h >> 1);
                    func_80045F54(0x200 - func_80045D2C(load), y, "%s", load);
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(credits) >> 1), y2, "%s", credits);
                    func_80045F54(0, y, "%s", sound);
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    func_80045F54(0x100 - (func_80045D2C(controller) >> 1), 0x14, "%j%s", j, controller);
                    func_80045C20(-1, -1, -1, 1, -1, -1);
                    break;
                }
                case 3:
                {
                    s16 y;

                    MENU_SPRITES[38]->flags |= SPRITE_HIDDEN;
                    MENU_SPRITES[37]->flags &= ~SPRITE_HIDDEN;
                    y = 0x78 - ((s16)h >> 1);
                    func_80045F54(0x200 - func_80045D2C(load), y, "%s", load);
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(credits) >> 1), y2, "%j%s", j, credits);
                    func_80045C20(-1, -1, -1, 1, -1, -1);
                    func_80045F54(0, y, "%s", sound);
                    func_80045F54(0x100 - (func_80045D2C(controller) >> 1), 0x14, "%s", controller);
                    break;
                }
                case 4:
                {
                    s16 y;

                    sprite = MENU_SPRITES[37];
                    sprite->flags |= SPRITE_HIDDEN;
                    sprite = MENU_SPRITES[38];
                    sprite->flags &= ~SPRITE_HIDDEN;
                    y = 0x78 - ((s16)h >> 1);
                    func_80045F54(0x200 - func_80045D2C(load), y, "%s", load);
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(credits) >> 1), y2, "%s", credits);
                    func_80045F54(0, y, "%s", sound);
                    func_80045F54(0x100 - (func_80045D2C(controller) >> 1), 0x14, "%s", controller);
                    break;
                }
            }
            break;
        case 2:
            next = 0x1000;
            prev = 0x4000;
            switch (D_800833EE)
            {
                case 0:
                    y2 = 0xDC - h;
                    x = 0x100 - (func_80045D2C(game) >> 1);
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    func_80045F54(x, y2, "%j%s", j, game);
                    func_80045C20(-1, -1, -1, 1, -1, -1);
                    func_80045F54(0x100 - (func_80045D2C(babes) >> 1), 0x14, "%s", babes);
                    break;
                case 1:
                    y2 = 0xDC - h;
                    func_80045F54(0x100 - (func_80045D2C(game) >> 1), y2, "%s", game);
                    func_80045C20(-1, -1, -1, 0, -1, -1);
                    func_80045F54(0x100 - (func_80045D2C(babes) >> 1), 0x14, "%j%s", j, babes);
                    func_80045C20(-1, -1, -1, 1, -1, -1);
                    break;
            }
            break;
    }
    D_80083960 = (D_80083960 + 1) & 0xF;
    if (D_800839F8 != 0)
    {
        if (func_8003C2D8(7))
        {
            *current = D_8008396C;
            MENU_SPRITES[38]->flags |= SPRITE_HIDDEN;
            D_800833EB = 1;
            D_800839F8 = 0;
            MENU_SPRITES[37]->flags |= SPRITE_HIDDEN;
        }
        return;
    }
    if (D_800839FC != 0)
    {
        if (func_8003C2D8(-7))
        {
            D_800839FC = 0;
            D_800833EB = 0;
        }
        return;
    }
    if (func_80053888(0, next))
    {
        if (++D_800833EE > count - 1)
        {
            D_800833EE = 0;
        }
        goto moved;
    }
    if (func_80053888(0, prev))
    {
        if (--D_800833EE < 0)
        {
            D_800833EE = count - 1;
        }
moved:
        D_80083960 = 0;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x40) || (func_80053888(0, 0x800) && D_800833ED == 0 && D_800833EE == 0))
    {
        switch (D_800833ED)
        {
            case 0:
                switch (D_800833EE)
                {
                    case 0:
                        func_8004936C(func_8004D894(), 1, -2, -2);
                        if (BOOT_PARAMS->unkAC == 0)
                        {
                            for (i = 0; i < D_80083968; i++)
                            {
                                func_80059D54((s32)MENU_SPRITES[i + 37]);
                            }
                            func_8005814C();
                            for (i = 0; i < 2; i++)
                            {
                                func_800566B0(func_80056170((s32)D_800790B4[i].name));
                            }
                            D_800839E4 = 1;
                            D_800833EC = 1;
                            D_800833ED = 0;
                        }
                        else
                        {
                            D_800833ED = 2;
                        }
                        return;
                    case 1:
                        func_8004936C(func_8004D894(), 1, -2, -2);
                        D_800833ED = 1;
                        MENU_SPRITES[38]->flags |= SPRITE_HIDDEN;
                        D_800833EE = 3;
                        MENU_SPRITES[37]->flags &= ~SPRITE_HIDDEN;
                        return;
                }
                return;
            case 1:
                switch (D_800833EE)
                {
                    case 0:
                        D_8008396C = screen->links[0].next;
                        func_8004936C(func_8004D894(), 0, -2, -2);
                        D_800839F8 = 1;
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        return;
                    case 2:
                        D_8008396C = screen->links[1].next;
                        func_8004936C(func_8004D894(), 0, -2, -2);
                        D_80083A00 = 0;
                        D_800839F8 = 1;
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        return;
                    case 1:
                        D_8008396C = screen->links[4].next;
                        func_8004936C(func_8004D894(), 0, -2, -2);
                        D_800839F8 = 1;
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        return;
                    case 3:
                        D_8008396C = screen->links[3].next;
                        func_8004936C(func_8004D894(), 0, -2, -2);
                        D_800839F8 = 1;
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        setRGB0(&D_80083DD0[0], 0, 0, 0);
                        return;
                    case 4:
                        D_800833ED = 0;
                        D_800833EE = 0;
                        func_8004936C(func_8004D894(), 0, -2, -2);
                        MENU_SPRITES[38]->flags |= SPRITE_HIDDEN;
                        MENU_SPRITES[37]->flags |= SPRITE_HIDDEN;
                        return;
                }
                return;
            case 2:
                switch (D_800833EE)
                {
                    case 0:
                        BOOT_PARAMS->unkB0 = 0;
                        func_8004936C(func_8004D894(), 0, -2, -2);
                        break;
                    case 1:
                        BOOT_PARAMS->unkB0 = 1;
                        func_8004936C(func_8004D894(), 0, -2, -2);
                        break;
                }
                for (i = 0; i < D_80083968; i++)
                {
                    func_80059D54((s32)MENU_SPRITES[i + 37]);
                }
                func_8005814C();
                for (i = 0; i < 2; i++)
                {
                    func_800566B0(func_80056170((s32)D_800790B4[i].name));
                }
                D_800833EC = 1;
                D_800833ED = 0;
                D_800839E4 = 1;
                return;
        }
        return;
    }
    else if (func_80053888(0, 0x10) && (u32)(D_800833ED - 1) < 2)
    {
        D_800833ED = 0;
        D_800833EE = 0;
        func_8004936C(func_8004D894(), 0, -2, -2);
        MENU_SPRITES[38]->flags |= SPRITE_HIDDEN;
        MENU_SPRITES[37]->flags |= SPRITE_HIDDEN;
    }
    if (BOOT_PARAMS->unkB4 != 0)
    {
        func_800382FC();
    }
}

/* The sound / controller options screen (music and effects dials, vibration
 * and the button layout). */
u8 D_80083970;  /* music volume selected */
u8 D_80083974;  /* switch screen selected */
u8 D_80083978;  /* vibration selected */
u8 D_8008397C;  /* effects volume selected */
u8 D_80083980;  /* exit selected */
u8 D_80083984;  /* flash the highlight */
s16 D_80083988; /* frames left of the highlight */
s16 D_8008398C; /* sprites made so far */
s8 D_80083990;  /* highlighted sprite */
s8 D_80083994;  /* sprite to highlight */
s8 D_80083998;  /* effects dial position */
s8 D_8008399C;  /* music dial position */
s16 D_800839A0; /* music volume */
s16 D_800839A4; /* effects volume */

void func_80039864(Screen **current)
{
    TIM_IMAGE tim;
    Screen *screen;
    s32 *images;
    ArtEntry *art;
    Sprite *sprite;
    s16 idx;
    SpriteLayout *layout;
    s32 n;
    u16 i;
    u16 j;
    s16 count;
    u8 pos;

    screen = *current;
    if (D_80083423 != 0)
    {
        if (D_80083A00 == 0)
        {
            D_800839A0 = BOOT_PARAMS->unk18;
            D_800839A4 = BOOT_PARAMS->unk1C;
        }
        else
        {
            D_800839A0 = BOOT_PARAMS->unk20;
            D_800839A4 = (BOOT_PARAMS->unk24 << 7) / 10;
        }
        if (D_800839A0 == 0x7F)
        {
            D_800839A0 = 0x80;
        }
        if (D_800839A4 == 0x7F)
        {
            D_800839A4 = 0x80;
        }
        func_80045C20(-1, -1, 0x800, 0, -1, -1);
        func_800545EC(D_80083A00 == 0 ? D_8008339C : D_800833A4);
        func_800545F8(&tim);
        LoadClut(tim.caddr, tim.crect->x, tim.crect->y);
        DrawSync(0);
        LoadImage(tim.prect, tim.paddr);
        DrawSync(0);
        D_80083970 = 0;
        D_8008397C = 1;
        D_80083978 = 0;
        D_80083980 = 0;
        D_80083974 = 0;
        D_80083984 = 0;
        D_80083990 = -1;
        D_80083994 = -1;
        D_8008398C = 0;
        D_80083998 = -1;
        D_8008399C = -1;
        D_80083423 = 0;
        D_800839F4 = 0;
        D_800839FC = 1;
        if (D_80083A00 == 0)
        {
            n = 12;
            art = D_80078F8C;
            images = D_800839D4;
        }
        else
        {
            art = D_80078FEC;
            images = D_800839D8;
            n = 13;
        }
        for (i = 0; i < n; i++)
        {
            func_800565B0(art[i].name, images[i]);
            sprite = func_80059C98(art[i].name);
            count = art[i].count;
            for (j = 0; j < count; j++)
            {
                idx = D_8008398C;
                MENU_SPRITES[idx] = sprite;
                layout = &D_80078CD0[idx];
                if (idx < 11)
                {
                    sprite->flags |= SPRITE_HIDDEN;
                }
                else if (idx >= 11 && idx <= 12)
                {
                    sprite->flags |= SPRITE_HIDDEN;
                }
                else if (idx >= 29 && idx <= 32)
                {
                    sprite->flags |= 2;
                }
                else if (idx >= 23 && idx <= 24)
                {
                    sprite->unk10 = 8;
                    sprite->unk12 = 0x38;
                    sprite->flags |= 0x40;
                }
                sprite->x = layout->x;
                sprite->y = layout->y;
                sprite->w = layout->w;
                sprite->h = layout->h;
                sprite->unkC = layout->unk10;
                if (D_80083A00 == 1 && i == 0 && j == 0)
                {
                    sprite->x = 0x58;
                    sprite->y = 0x5A;
                    sprite->w = 0x80;
                }
                if (layout->animated)
                {
                    sprite->flags |= 0x30;
                    sprite->unk18 = layout->unk8;
                    sprite->unk1A = layout->unkA;
                    sprite->unk1C = 0;
                    sprite->unk1E = -1;
                    if (count == 1)
                    {
                        goto next;
                    }
                }
                else
                {
                    if (count == 1)
                    {
                        goto next;
                    }
                    sprite->u0 = layout->unk8;
                    sprite->v0 = layout->unkA;
                    sprite->u1 = layout->unkC;
                    sprite->v1 = layout->unkE;
                    if (D_80083A00 == 1 && i == 0 && j == 0)
                    {
                        sprite->u1 = 0x80;
                    }
                }
                if (j + 1 < count)
                {
                    sprite = func_80059C98(art[i].name);
                }
next:
                D_8008398C++;
            }
        }
    }
    D_80083988--;
    if (D_80083970 != 0)
    {
        MENU_SPRITES[0]->flags &= ~SPRITE_HIDDEN;
        if (D_80083A00 == 0)
        {
            MENU_SPRITES[8]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[7]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[1]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[10]->flags |= SPRITE_HIDDEN;
        }
        else
        {
            MENU_SPRITES[33]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[34]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[6]->flags |= SPRITE_HIDDEN;
        }
        MENU_SPRITES[11]->flags |= SPRITE_HIDDEN;
        MENU_SPRITES[12]->flags &= ~SPRITE_HIDDEN;
    }
    else if (D_8008397C != 0)
    {
        MENU_SPRITES[0]->flags |= SPRITE_HIDDEN;
        if (D_80083A00 == 0)
        {
            MENU_SPRITES[1]->flags &= ~SPRITE_HIDDEN;
            MENU_SPRITES[10]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[8]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[7]->flags |= SPRITE_HIDDEN;
        }
        else
        {
            MENU_SPRITES[33]->flags &= ~SPRITE_HIDDEN;
            MENU_SPRITES[34]->flags &= ~SPRITE_HIDDEN;
            MENU_SPRITES[6]->flags |= SPRITE_HIDDEN;
        }
        MENU_SPRITES[11]->flags |= SPRITE_HIDDEN;
        MENU_SPRITES[12]->flags &= ~SPRITE_HIDDEN;
    }
    else if (D_80083980 != 0)
    {
        MENU_SPRITES[0]->flags |= SPRITE_HIDDEN;
        if (D_80083A00 == 0)
        {
            MENU_SPRITES[1]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[10]->flags &= ~SPRITE_HIDDEN;
            MENU_SPRITES[8]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[7]->flags |= SPRITE_HIDDEN;
        }
        else
        {
            MENU_SPRITES[33]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[34]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[6]->flags &= ~SPRITE_HIDDEN;
        }
        MENU_SPRITES[1]->flags |= SPRITE_HIDDEN;
        MENU_SPRITES[11]->flags |= SPRITE_HIDDEN;
        MENU_SPRITES[12]->flags &= ~SPRITE_HIDDEN;
    }
    else if (D_80083978 != 0)
    {
        MENU_SPRITES[0]->flags |= SPRITE_HIDDEN;
        if (D_80083A00 == 0)
        {
            MENU_SPRITES[1]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[10]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[1]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[11]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[12]->flags &= ~SPRITE_HIDDEN;
            if (BOOT_PARAMS->unk28 != 0)
            {
                MENU_SPRITES[7]->flags &= ~SPRITE_HIDDEN;
                MENU_SPRITES[8]->flags |= SPRITE_HIDDEN;
            }
            else
            {
                MENU_SPRITES[8]->flags &= ~SPRITE_HIDDEN;
                MENU_SPRITES[7]->flags |= SPRITE_HIDDEN;
            }
        }
    }
    else if (D_80083974 != 0)
    {
        MENU_SPRITES[0]->flags |= SPRITE_HIDDEN;
        if (D_80083A00 == 0)
        {
            MENU_SPRITES[1]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[10]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[8]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[7]->flags |= SPRITE_HIDDEN;
        }
        else
        {
            MENU_SPRITES[33]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[34]->flags |= SPRITE_HIDDEN;
            MENU_SPRITES[6]->flags |= SPRITE_HIDDEN;
        }
        MENU_SPRITES[12]->flags |= SPRITE_HIDDEN;
        MENU_SPRITES[11]->flags &= ~SPRITE_HIDDEN;
    }
    if (D_80083A00 == 0)
    {
        if (BOOT_PARAMS->unk28 != 0)
        {
            MENU_SPRITES[9]->flags |= SPRITE_HIDDEN;
        }
        else
        {
            MENU_SPRITES[9]->flags &= ~SPRITE_HIDDEN;
        }
    }
    pos = D_800839A0 / 8;
    if (D_8008399C != pos)
    {
        if (D_8008399C != -1)
        {
            MENU_SPRITES[13 + (u8)((D_8008399C >> 2) * 2)]->flags |= SPRITE_HIDDEN;
        }
        D_8008399C = pos;
        sprite = MENU_SPRITES[13 + (pos >> 2) * 2];
        sprite->unk1C = pos % 4;
        sprite->flags &= ~SPRITE_HIDDEN;
        MENU_SPRITES[23]->unkE = pos * 128 - 0x400;
    }
    pos = D_800839A4 / 8;
    if (D_80083998 != pos)
    {
        if (D_80083998 != -1)
        {
            MENU_SPRITES[13 + (u8)((D_80083998 >> 1) | 1)]->flags |= SPRITE_HIDDEN;
        }
        D_80083998 = pos;
        sprite = MENU_SPRITES[13 + ((pos >> 1) | 1)];
        sprite->unk1C = pos % 4;
        sprite->flags &= ~SPRITE_HIDDEN;
        MENU_SPRITES[24]->unkE = pos * 128 - 0x400;
    }
    if (D_800839FC != 0)
    {
        if (func_8003C2D8(-7))
        {
            D_800839FC = 0;
        }
        func_80050898(7, 1);
        return;
    }
    if (D_800839F8 != 0)
    {
        func_80050898(7, 0);
        if (func_8003C2D8(7))
        {
            if (D_80083974 != 0)
            {
                *current = screen->links[0].next;
            }
            else
            {
                *current = screen->links[2].next;
            }
            D_80083423 = 1;
            D_800839F8 = 0;
            for (i = 0; i < D_8008398C; i++)
            {
                func_80059D54((s32)MENU_SPRITES[i]);
            }
            func_8005814C();
            if (D_800839A0 == 0x80)
            {
                D_800839A0 = 0x7F;
            }
            if (D_800839A4 == 0x80)
            {
                D_800839A4 = 0x7F;
            }
            if (D_80083A00 == 0)
            {
                n = 12;
                BOOT_PARAMS->unk18 = D_800839A0;
                BOOT_PARAMS->unk1C = D_800839A4;
                art = D_80078F8C;
            }
            else
            {
                n = 13;
                BOOT_PARAMS->unk20 = D_800839A0;
                art = D_80078FEC;
                BOOT_PARAMS->unk24 = D_800839A4 * 10 / 128;
            }
            for (i = 0; i < n; i++)
            {
                func_800566B0(func_80056170((s32)art[i].name));
            }
            if (D_80083974 != 0)
            {
                if (D_80083A00 == 0)
                {
                    D_80083A00 = 1;
                }
                else
                {
                    D_80083A00 = 0;
                }
            }
        }
        return;
    }
    if (D_80083984 != 0)
    {
        if (D_80083988 < 0)
        {
            Sprite *old = MENU_SPRITES[D_80083990];

            D_80083984 = 0;
            D_80083990 = -1;
            D_80083994 = -1;
            old->flags |= SPRITE_HIDDEN;
        }
        else if (D_80083990 != D_80083994)
        {
            if (D_80083990 != -1)
            {
                MENU_SPRITES[D_80083990]->flags |= SPRITE_HIDDEN;
            }
            D_80083990 = D_80083994;
            MENU_SPRITES[D_80083990]->flags &= ~SPRITE_HIDDEN;
        }
    }
    if (func_80053888(0, 0x1000))
    {
        if (D_8008397C != 0)
        {
            D_8008397C = 0;
            D_80083974 = 1;
        }
        else if (D_80083974 != 0)
        {
            D_80083974 = 0;
            D_80083970 = 1;
        }
        else if (D_80083970 != 0)
        {
            if (D_80083A00 == 0)
            {
                D_80083978 = 1;
            }
            else
            {
                D_80083980 = 1;
            }
            D_80083970 = 0;
        }
        else if (D_80083980 != 0)
        {
            D_8008397C = 1;
            D_80083980 = 0;
        }
        else if (D_80083978 != 0)
        {
            D_80083980 = 1;
            D_80083978 = 0;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x4000))
    {
        if (D_8008397C != 0)
        {
            D_8008397C = 0;
            D_80083980 = 1;
        }
        else if (D_80083974 != 0)
        {
            D_80083974 = 0;
            D_8008397C = 1;
        }
        else if (D_80083970 != 0)
        {
            D_80083974 = 1;
            D_80083970 = 0;
        }
        else if (D_80083980 != 0)
        {
            if (D_80083A00 == 0)
            {
                D_80083978 = 1;
            }
            else
            {
                D_80083970 = 1;
            }
            D_80083980 = 0;
        }
        else if (D_80083978 != 0)
        {
            D_80083970 = 1;
            D_80083978 = 0;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (D_80083D00 & 0x2000)
    {
        if (D_80083970 != 0)
        {
            if (D_800839A0 != 0x80)
            {
                D_80083994 = 3;
            }
            D_800839A0 += 8;
            if (D_800839A0 > 0x80)
            {
                D_800839A0 = 0x80;
            }
            else
            {
                func_8004936C(func_8004D894(), 0, -2, -2);
                if (D_80083A00 == 0)
                {
                    func_800488E8(1, D_800839A0);
                }
                else
                {
                    func_800488E8(2, D_800839A0);
                    func_8003C74C();
                }
            }
        }
        else if (D_8008397C != 0)
        {
            if (D_800839A4 != 0x80)
            {
                D_80083994 = 5;
            }
            D_800839A4 += 8;
            if (D_800839A4 > 0x80)
            {
                D_800839A4 = 0x80;
            }
            else
            {
                if (D_80083A00 == 0)
                {
                    func_800488E8(0, D_800839A4);
                    func_8004F4CC();
                }
                func_8004936C(func_8004D894(), 0, -2, -2);
            }
        }
    }
    else if (D_80083D00 & 0x8000)
    {
        if (D_80083970 != 0)
        {
            if (D_800839A0 != 0)
            {
                D_80083994 = 2;
            }
            D_800839A0 -= 8;
            if (D_800839A0 < 0)
            {
                D_800839A0 = 0;
            }
            else
            {
                func_8004936C(func_8004D894(), 0, -2, -2);
                if (D_80083A00 == 0)
                {
                    func_800488E8(1, D_800839A0);
                }
                else
                {
                    func_800488E8(2, D_800839A0);
                    func_8003C74C();
                }
            }
        }
        else if (D_8008397C != 0)
        {
            if (D_800839A4 != 0)
            {
                D_80083994 = 4;
            }
            D_800839A4 -= 8;
            if (D_800839A4 < 0)
            {
                D_800839A4 = 0;
            }
            else
            {
                if (D_80083A00 == 0)
                {
                    func_800488E8(0, D_800839A4);
                    func_8004F4CC();
                }
                func_8004936C(func_8004D894(), 0, -2, -2);
            }
        }
    }
    else if (func_80053888(0, 0x40) && (D_8008397C != 0 || D_80083970 != 0))
    {
        if (D_8008397C != 0 && D_80083A00 == 0)
        {
            func_8004F4CC();
        }
        else if (D_80083970 != 0 && D_80083A00 != 0)
        {
            func_8003C74C();
        }
    }
    else if ((func_80053888(0, 0x40) && D_80083980 != 0) || func_80053888(0, 0x800) || func_80053888(0, 0x10))
    {
        D_800839F8 = 1;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x40) && D_80083974 != 0)
    {
        D_800839F8 = 1;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x40) && D_80083978 != 0)
    {
        BOOT_PARAMS->unk28 ^= 1;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    if (D_80083994 != D_80083990)
    {
        D_80083988 = 5;
        D_80083984 = 1;
    }
}

/* Controller configuration screen: remap the buttons, then CONFIG / EXIT /
 * ANALOG (calibration). */
s8 D_800839A8;  /* selected button slot (0..11) */
s8 D_800839AC;  /* action picked for that slot */
s8 D_800839B0;  /* selected entry of the first page */
u8 D_800839B4;  /* remapping page */
s16 D_800839B8; /* sprites made so far */
s16 D_800839BC; /* small font state, restored on exit */
s16 D_800839C0;
s16 D_800839C4;
u16 D_800839C8;
s8 D_800839CC;
s32 D_800839D0;

#ifdef PLATFORM_PC
/* The selection box's draw mode. The game uses the fade's (D_80083E60) for it
 * as well; while the screen fades, func_8003C2D8 then adds the same packet to
 * the ordering table again, so the list goes from the box to the fade and
 * skips what is between them: the text only appeared after the fade. */
static DR_MODE pc_box_mode[2];
#define BOX_MODE pc_box_mode
#else
#define BOX_MODE D_80083E60
#endif

void func_8003ABC8(Screen **current)
{
    TIM_IMAGE tim;
    RECT rect;
    Screen *screen;
    Sprite *sprite;
    SpriteLayout *layout;
    POLY_FT3 *ft3;
    POLY_G4 *g4;
    s16 i;
    s16 j;
    s16 k;
    s16 count;
    s16 w;
    u16 x;
    u16 y;
    s32 h;
    s32 idx;

    screen = *current;
    if (D_80083424 != 0)
    {
        Font *font;

        do
        {
            func_80045C20(D_80079A94.id, 1, 0xE00, 1, 1, 3);
        } while (0);
        k = 35;
        /* save the small font state */
        font = &D_80079A94;
        D_800839BC = font->unk6;
        D_800839C0 = font->unk8;
        D_800839C4 = font->unkA;
        D_800839C8 = *(u16 *)&font->unkC;
        D_800839CC = font->unk5;
        D_800839D0 = D_80079A94.unk0;
        func_800545EC(D_800833A0);
        func_800545F8(&tim);
        LoadClut(tim.caddr, tim.crect->x, tim.crect->y);
        DrawSync(0);
        LoadImage(tim.prect, tim.paddr);
        DrawSync(0);
        D_800839FC = 1;
        D_80083424 = 0;
        D_800839F4 = 0;
        D_800839A8 = 7;
        D_800839B4 = 0;
        D_800839B0 = 0;
        D_800839B8 = 0;
        D_800839AC = BUTTON_MAP[7];
        for (i = 0; i < 2; i++)
        {
            func_800565B0(D_8007907C[i].name, D_800839DC[i]);
            sprite = func_80059C98(D_8007907C[i].name);
            count = D_8007907C[i].count;
            for (j = 0; j < count; j++)
            {
                MENU_SPRITES[k] = sprite;
                layout = &D_80079054[D_800839B8];
                sprite->x = layout->x;
                sprite->y = layout->y;
                sprite->w = layout->w;
                sprite->h = layout->h;
                sprite->unkC = layout->unk10;
                sprite->flags = 0;
                if (k == 36)
                {
                    sprite->flags = SPRITE_HIDDEN;
                }
                if (count != 1)
                {
                    sprite->u0 = layout->unk8;
                    sprite->v0 = layout->unkA;
                    sprite->u1 = layout->unkC;
                    sprite->v1 = layout->unkE;
                    if (j + 1 < count)
                    {
                        sprite = func_80059C98(D_8007907C[i].name);
                    }
                }
                D_800839B8++;
                k++;
            }
        }
    }
    func_80045C20(D_80079A94.id, 1, 0xE00, 1, 1, 3);
    h = func_80045CDC(D_80079A94.id);
    if (D_800839B4 == 0)
    {
        w = func_80045D2C(D_80078C90[D_800839B0]);
        rect.x = D_80078C9C[D_800839B0 + 10].x - w / 2;
        rect.y = D_80078C9C[D_800839B0 + 10].y - h;
        rect.w = w;
        rect.h = h;
    }
    else
    {
        w = func_80045D2C(D_80078C60[D_800839AC]);
        rect.x = D_80078C9C[D_800839A8].x - w / 2;
        rect.y = D_80078C9C[D_800839A8].y - h;
        rect.w = w;
        rect.h = h;
    }
    if (D_800839B0 == 1 && D_800839B4 == 0)
    {
        MENU_SPRITES[35]->flags |= SPRITE_HIDDEN;
        MENU_SPRITES[36]->flags &= ~SPRITE_HIDDEN;
    }
    else
    {
        if (D_80083C80 == 0)
        {
            setXYWH(&D_80083E00[D_80083744], rect.x - 2, rect.y - 1, rect.w + 4, rect.h + 2);
            SetDrawMode(&BOX_MODE[D_80083744], 0, 0, GetTPage(2, 3, 0, 0), NULL);
            addPrim(&D_80083C1C[5], &D_80083E00[D_80083744]);
            setXYWH(&D_80083E30[D_80083744], rect.x - 4, rect.y - 2, rect.w + 8, rect.h + 4);
            addPrim(&D_80083C1C[5], &D_80083E30[D_80083744]);
            addPrim(&D_80083C1C[5], &BOX_MODE[D_80083744]);
        }
        MENU_SPRITES[36]->flags |= SPRITE_HIDDEN;
        if (D_800839B4 == 0)
        {
            MENU_SPRITES[35]->flags &= ~SPRITE_HIDDEN;
        }
        else
        {
            MENU_SPRITES[35]->flags |= SPRITE_HIDDEN;
        }
    }
    func_80045BB4(100, 200, 200);
    for (i = 0; i < 10; i++)
    {
        x = D_80078C9C[i].x;
        y = D_80078C9C[i].y - h;
        if (i != D_800839A8)
        {
            func_80046AA0((s16)x, (s16)y, D_80078C60[BUTTON_MAP[i]], 0);
        }
        else
        {
            func_80046AA0((s16)x, (s16)y, D_80078C60[D_800839AC], 0);
        }
    }
    for (i = 10; i < 12; i++)
    {
        j = i;
        x = D_80078C9C[i].x;
        y = D_80078C9C[i].y - h;
        if (D_800839B4 == 0)
        {
            j = i + 2;
            i = 12;
        }
        func_80046AA0((s16)x, (s16)y, D_80078C60[j], 0);
    }
    if (D_800839B4 == 0)
    {
        i--;
        j += 2;
        func_80046AA0(D_80078C9C[i].x, (s16)(D_80078C9C[i].y - h), D_80078C60[j], 0);
    }
    if (BOOT_PARAMS->unkB2 == 0)
    {
        strcpy(D_80078C80, "DIVE-SWIM/JET");
        strcpy(D_80078C84, "RISE-SWIM/JET");
    }
    else
    {
        strcpy(D_80078C80, "RISE-SWIM/JET");
        strcpy(D_80078C84, "DIVE-SWIM/JET");
    }
    func_80045BB4(-1, -1, -1);

    if (D_800839FC != 0)
    {
        if (func_8003C2D8(-7))
        {
            D_800839FC = 0;
        }
    }
    else if (D_800839F8 != 0)
    {
        if (func_8003C2D8(7))
        {
            *current = screen->links[2].next;
            D_80083424 = 1;
            D_800839F8 = 0;
            for (i = 0; i < D_800839B8; i++)
            {
                func_80059D54((s32)MENU_SPRITES[35 + i]);
            }
            func_8005814C();
            for (i = 0; i < 2; i++)
            {
                func_800566B0(func_80056170((s32)D_8007907C[i].name));
            }
            func_80045C20(D_800798F4.id, 1, 0x1000, 1, 0, 1);
            D_80079A94.unk6 = D_800839BC;
            D_80079A94.unk8 = D_800839C0;
            D_80079A94.unkA = D_800839C4;
            *(u16 *)&D_80079A94.unkC = D_800839C8;
            D_80079A94.unk5 = D_800839CC;
            D_80079A94.unk0 = D_800839D0;
        }
    }
    else if (D_80083C80 != 0)
    {
        ft3 = (POLY_FT3 *)D_80083C70;
        setlen(ft3, 7);
        ((POLY_FT3 *)D_80083C70)->code = 0x24;
        D_80083C70 += sizeof(POLY_FT3);
        SetSemiTrans(ft3, 1);
        setXY3(ft3, -10, -10, -10, -10, -10, -10);
        ft3->tpage = GetTPage(2, 2, 0, 0);
        addPrim(&D_80083C1C[2], ft3);

        g4 = (POLY_G4 *)D_80083C70;
        setlen(g4, 8);
        ((POLY_G4 *)D_80083C70)->code = 0x38;
        D_80083C70 += sizeof(POLY_G4);
        SetSemiTrans(g4, 1);
        setXY4(g4, 0, 0, 0x200, 0, 0, 0xF0, 0x200, 0xF0);
        setRGB0(g4, 0xBE, 0xBE, 0xBE);
        setRGB1(g4, 0xBE, 0xBE, 0xBE);
        setRGB2(g4, 0xBE, 0xBE, 0xBE);
        setRGB3(g4, 0xBE, 0xBE, 0xBE);
        addPrim(&D_80083C1C[2], g4);

        ft3 = (POLY_FT3 *)D_80083C70;
        setlen(ft3, 7);
        ((POLY_FT3 *)D_80083C70)->code = 0x24;
        D_80083C70 += sizeof(POLY_FT3);
        SetSemiTrans(ft3, 1);
        setXY3(ft3, -10, -10, -10, -10, -10, -10);
        ft3->tpage = GetTPage(0, 2, 0, 0);
        addPrim(&D_80083C1C[2], ft3);
        func_8003CA7C();
    }
    else if (func_80053888(0, 0x4000))
    {
        if (D_800839B4 != 0)
        {
            if (D_800839AC != BUTTON_MAP[D_800839A8])
            {
                func_8003BDA4(D_800839A8, D_800839AC);
            }
            if (++D_800839A8 >= 12)
            {
                D_800839A8 = 0;
            }
            D_800839AC = BUTTON_MAP[D_800839A8];
        }
        else if (++D_800839B0 >= 3)
        {
            D_800839B0 = 0;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x1000))
    {
        if (D_800839B4 != 0)
        {
            if (D_800839AC != BUTTON_MAP[D_800839A8])
            {
                func_8003BDA4(D_800839A8, D_800839AC);
            }
            if (--D_800839A8 < 0)
            {
                D_800839A8 = 11;
            }
            D_800839AC = BUTTON_MAP[D_800839A8];
        }
        else if (--D_800839B0 < 0)
        {
            D_800839B0 = 2;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x2000) && D_800839B4 != 0)
    {
        if (D_800839A8 < 8)
        {
            if (--D_800839AC < 0)
            {
                D_800839AC = 7;
            }
        }
        else if (D_800839A8 < 10)
        {
            BOOT_PARAMS->unkB2 ^= 1;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x8000) && D_800839B4 != 0)
    {
        if (D_800839A8 < 8)
        {
            if (++D_800839AC >= 8)
            {
                D_800839AC = 0;
            }
        }
        else if (D_800839A8 < 10)
        {
            BOOT_PARAMS->unkB2 ^= 1;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x40) && D_800839A8 == 10 && D_800839B4 != 0)
    {
        for (i = 0; i < 10; i++)
        {
            BUTTON_MAP[i] = i;
        }
        BOOT_PARAMS->unkB2 = 0;
        func_8004936C(func_8004D894(), 1, -2, -2);
    }
    else if (func_80053888(0, 0x40) && D_800839A8 == 11 && D_800839B4 != 0)
    {
        D_800839B4 = 0;
        func_8004936C(func_8004D894(), 1, -2, -2);
    }
    else if (func_80053888(0, 0x40) && D_800839B4 == 0)
    {
        if (D_800839B0 == 1)
        {
            D_800839F8 = 1;
        }
        else if (D_800839B0 == 0)
        {
            D_800839B4 = 1;
        }
        else if (D_800839B0 == 2)
        {
            D_80083C80 = 1;
        }
        func_8004936C(func_8004D894(), 1, -2, -2);
    }
    else if (func_80053888(0, 0x800) || func_80053888(0, 0x10))
    {
        if (D_800839B4 != 0 && D_800839A8 != 10 && D_800839A8 != 11 && D_800839AC != BUTTON_MAP[D_800839A8])
        {
            func_8003BDA4(D_800839A8, D_800839AC);
        }
        D_800839F8 = 1;
        func_8004936C(func_8004D894(), 1, -2, -2);
    }
}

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
        func_8003D9C4((void *)PRIM_BUFFERS, D_80083C18, D_80083C48);
        BOOT_PARAMS->unk60 = 1;
        BOOT_PARAMS->unk64 = D_80083CFC;
        func_8003DB38(D_80083C18);
        D_800839E4 = 1;
    }
    *current = screen->links[2].next;
    func_80045C20(D_800798F4.id, 1, 0x1000, 1, 0, 1);
}

/* The ending: show FINAL1..9 in turn (a button skips the rest), then go back. */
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
    D_80083C70 = PRIM_BUFFERS + ((s32)D_24700 / 2) * D_80083744;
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
        func_80049268(0x6D646C67 /* "mdlg" */, D_800794E8[cue], 0x7F, 0, 0, 0);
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

/* .sdata, continued after the title menu's literals. */
u8 D_80083423 = 1;
u8 D_80083424 = 1;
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

/* Initialised data (.data) of this file. */
char *D_80078C60[12] = {
    (char *)D_80034868, (char *)D_8003485C, (char *)D_8003484C, (char *)D_80034840, (char *)D_80034830, D_80083374,
    (char *)D_80034820, D_8008336C,         (char *)D_80034810, (char *)D_80034800, D_80083364,         D_8008335C,
};

char *D_80078C90[3] = {
    D_80083354,
    D_8008334C,
    D_80083344,
};
TextPos D_80078C9C[13] = {
    {334, 33},  {380, 65}, {180, 33}, {134, 65}, {436, 97}, {436, 129}, {436, 161},
    {436, 193}, {76, 97},  {76, 129}, {60, 179}, {60, 191}, {60, 216},
};
SpriteLayout D_80078CD0[35] = {
    {96, 88, 120, 32, 0, 96, 120, 128, 2, 0, 0},   {98, 192, 128, 32, 0, 0, 128, 32, 2, 0, 0},
    {303, 56, 32, 32, 96, 32, 128, 64, 2, 0, 0},   {399, 56, 32, 32, 96, 64, 128, 96, 2, 0, 0},
    {303, 168, 32, 32, 64, 64, 96, 96, 2, 0, 0},   {399, 160, 32, 32, 64, 32, 96, 64, 2, 0, 0},
    {439, 88, 64, 64, 0, 32, 64, 96, 2, 0, 0},     {443, 51, 57, 11, 0, 53, 57, 64, 2, 0, 0},
    {452, 103, 37, 11, 0, 65, 37, 76, 1, 0, 0},    {441, 64, 48, 52, 0, 0, 48, 52, 2, 0, 0},
    {447, 121, 47, 38, 51, 0, 98, 38, 2, 0, 0},    {24, 92, 46, 39, 0, 0, 46, 39, 2, 0, 0},
    {24, 92, 46, 39, 0, 39, 46, 78, 2, 0, 0},      {340, 41, 48, 48, 2, 2, 0, 0, 2, 1, 0},
    {340, 156, 48, 48, 2, 2, 0, 0, 2, 1, 0},       {340, 41, 48, 48, 2, 2, 0, 0, 2, 1, 0},
    {340, 156, 48, 48, 2, 2, 0, 0, 2, 1, 0},       {340, 41, 48, 48, 2, 2, 0, 0, 2, 1, 0},
    {340, 156, 48, 48, 2, 2, 0, 0, 2, 1, 0},       {340, 41, 48, 48, 2, 2, 0, 0, 2, 1, 0},
    {340, 156, 48, 48, 2, 2, 0, 0, 2, 1, 0},       {340, 41, 48, 48, 1, 1, 0, 0, 2, 1, 0},
    {340, 156, 48, 48, 1, 1, 0, 0, 2, 1, 0},       {156, 20, 16, 56, 0, 0, 0, 0, 8, 0, 0},
    {156, 120, 16, 56, 0, 0, 0, 0, 8, 0, 0},       {53, 25, 100, 52, 0, 0, 100, 52, 9, 0, 0},
    {152, 25, 113, 52, 0, 52, 113, 104, 9, 0, 0},  {53, 126, 100, 52, 0, 0, 100, 52, 9, 0, 0},
    {152, 126, 113, 52, 0, 52, 113, 104, 9, 0, 0}, {53, 25, 100, 52, 0, 0, 100, 52, 7, 0, 0},
    {152, 25, 113, 52, 0, 52, 113, 104, 7, 0, 0},  {53, 126, 100, 52, 0, 0, 100, 52, 7, 0, 0},
    {152, 126, 113, 52, 0, 52, 113, 104, 7, 0, 0}, {68, 199, 128, 19, 0, 0, 128, 19, 2, 0, 0},
    {195, 199, 69, 19, 0, 19, 69, 38, 2, 0, 0},
};
ArtEntry D_80078F8C[12] = {
    {(char *)D_800348C8, 7, 0}, {D_80083394, 4, 0},         {D_8008338C, 2, 0},         {(char *)D_800348BC, 2, 0},
    {(char *)D_800348B0, 2, 0}, {(char *)D_800348A4, 2, 0}, {(char *)D_80034898, 2, 0}, {(char *)D_8003488C, 2, 0},
    {(char *)D_80034880, 1, 0}, {(char *)D_80034874, 1, 0}, {D_80083384, 4, 0},         {D_8008337C, 4, 0},
};
ArtEntry D_80078FEC[13] = {
    {(char *)D_800348E0, 7, 0}, {D_80083394, 4, 0},         {D_8008338C, 2, 0},         {(char *)D_800348BC, 2, 0},
    {(char *)D_800348B0, 2, 0}, {(char *)D_800348A4, 2, 0}, {(char *)D_80034898, 2, 0}, {(char *)D_8003488C, 2, 0},
    {(char *)D_80034880, 1, 0}, {(char *)D_80034874, 1, 0}, {D_80083384, 4, 0},         {D_8008337C, 4, 0},
    {(char *)D_800348D4, 2, 0},
};
SpriteLayout D_80079054[2] = {
    {43, 177, 32, 32, 0, 0, 0, 0, 2, 0, 0},
    {43, 177, 32, 32, 0, 0, 0, 0, 2, 0, 0},
};
ArtEntry D_8007907C[2] = {
    {(char *)D_800348F8, 1, 0},
    {(char *)D_800348EC, 1, 0},
};

SpriteLayout D_8007908C[2] = {
    {430, 177, 32, 32, 0, 0, 0, 0, 2, 0, 0},
    {430, 177, 32, 32, 0, 0, 0, 0, 2, 0, 0},
};
ArtEntry D_800790B4[2] = {
    {(char *)D_800348F8, 1, 0},
    {(char *)D_800348EC, 1, 0},
};

/* The menu screens and the links between them. */
extern Screen D_80079170;
extern Screen D_8007917C;
extern Screen D_80079188;
extern Screen D_80079194;

ScreenLink D_800790C4[5] = {
    {&D_80079188, 3}, {&D_80079170, 3}, {0, 0}, {&D_800791A0, 3}, {&D_80079194, 3},
};
ScreenLink D_800790EC[3] = {
    {&D_8007917C, 0},
    {0, 0},
    {&D_80079164, 2},
};
ScreenLink D_80079104[3] = {
    {&D_80079170, 3},
    {0, 0},
    {&D_80079164, 2},
};
ScreenLink D_8007911C[3] = {
    {0, 0},
    {0, 0},
    {&D_80079164, 2},
};
ScreenLink D_80079134[3] = {
    {0, 0},
    {0, 0},
    {&D_80079164, 2},
};
ScreenLink D_8007914C[3] = {
    {0, 0},
    {0, 0},
    {&D_80079164, 2},
};
Screen D_80079164 = {0, D_800790C4, func_80038578};
Screen D_80079170 = {0, D_800790EC, func_80039864};
Screen D_8007917C = {0, D_80079104, func_80039864};
Screen D_80079188 = {0, D_8007911C, func_8003BE34};
Screen D_80079194 = {0, D_80079134, func_8003ABC8};
Screen D_800791A0 = {0, D_8007914C, func_8003BF38};
#ifdef PLATFORM_PC
/* The cheat list (D_80079214 in main.h: 16 entries of 0x2C bytes) starts in
 * the last two words of D_800791AC and runs on through D_8007921C into
 * D_8007923C, as the PS1 link keeps them. MSVC would place them apart;
 * grouped sections .data$ch1..3 are merged in name order. 16-aligned, as the
 * distances are then multiples of any alignment MSVC gives the tables. */
#pragma data_seg(".data$ch1")
__declspec(align(16))
#endif
char *D_800791AC[28] = {(char *)D_800348C8, D_80083394,
                        D_8008338C,         (char *)D_800348BC,
                        (char *)D_800348B0, (char *)D_800348A4,
                        (char *)D_80034898, (char *)D_8003488C,
                        (char *)D_80034880, (char *)D_80034874,
                        D_80083384,         D_8008337C,
                        (char *)D_800348E0, (char *)D_800348F8,
                        (char *)D_800348EC, (char *)D_800348D4,
                        (char *)D_800349D0, (char *)D_800349C4,
                        (char *)D_800349B8, (char *)D_800349AC,
                        (char *)D_800349A0, D_800833D4,
                        D_800833CC,         (char *)D_80034994,
                        (char *)D_80034988, 0,
                        (char *)0x42,       (char *)0x200};
#ifdef PLATFORM_PC
#pragma data_seg(".data$ch2")
#endif
u16 D_8007921C[16] = {0x1000, 0x4000, 0x1000, 0x4000, 0x8000, 0x2000, 0x1000, 0x4000,
                      0x2000, 0x8000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
#ifdef PLATFORM_PC
#pragma data_seg(".data$ch3")
#endif
u32 D_8007923C[166] = {
    0x00000000, 0x0000004F, 0x00002000, 0x10001000, 0x40004000, 0x10002000, 0x40002000, 0x80008000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000053, 0x00000100, 0x40004000, 0x80004000, 0x40002000, 0x10002000,
    0x20002000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000043, 0x00000001, 0x20002000, 0x40008000,
    0x00001000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000052, 0x00000080,
    0x20001000, 0x80002000, 0x00004000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000055, 0x00000004, 0x10002000, 0x80004000, 0x80004000, 0x10002000, 0x20004000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x0000004C, 0x00000040, 0x80008000, 0x80002000, 0x80001000, 0x40004000, 0x80008000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000045, 0x00008000, 0x40008000, 0x20008000, 0x20004000,
    0x10008000, 0x20001000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000053, 0x00004000, 0x40008000,
    0x20008000, 0x10008000, 0x40004000, 0x80004000, 0x00008000, 0x00000000, 0x00000000, 0x00000000, 0x00000021,
    0x00010000, 0x20001000, 0x80002000, 0x00004000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000};
#ifdef PLATFORM_PC
#pragma data_seg()
#endif
s16 D_800794D4[14] = {38, 50, 261, 71, 57, 47, 42, 222, 103, 249, 103, 262, 84, 48};
char *D_800794F0[7] = {(char *)0x65,
                       (char *)D_80034B1C,
                       (char *)D_80034AF8,
                       (char *)D_80034AD4,
                       (char *)D_80034AB4,
                       (char *)D_80034A98,
                       0};
