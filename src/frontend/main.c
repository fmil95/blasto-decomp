/*
 * FRONTEND: main loop and menus (the first object of FRONTEND.EXE).
 */

#include "frontend.h"

/* Still in the asm .sdata / rodata (until the whole object is C). */
extern char D_80034904[]; /* "LOADIN%d" */
extern char D_800833A8[]; /* "TIM" */
extern char D_800833C4[]; /* "SHELL" */
extern char D_800833AC[]; /* "BABES" */
extern char D_800833B4[]; /* "BLASTO" */

/* Small .bss of this object (COMMON). */
u_long *D_800839F0; /* background image (TIM) */
u8 D_800839F4;      /* draw the overlay instead of flipping the background */
s32 D_80083C50;
u8 D_800839E4; /* leave the front end */

/* Clear the screen to black (the colour arguments are unused). */
#ifdef NON_MATCHING
/* Matches except addressing: the original reaches D_801BEC68[1]'s colour and
 * D_801BEC68[0].isbg through a register holding &D_801BEC68[0].isbg. */
void func_80036980(s32 r, s32 g, s32 b)
{
    setRGB0(&D_801BEC68[0], 0, 0, 0);
    D_801BEC68[0].isbg = (D_80083780 == 0);
    setRGB0(&D_801BEC68[1], 0, 0, 0);
    PutDrawEnv(&D_801BEC68[0]);
    PutDispEnv(&D_801BED20[1]);
    DrawSync(0);
    VSync(0);
    D_80083780 = 1;
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80036980);
#endif

/* Show one of the eight loading screens (LOADIN1..8), picked at random. */
void func_80036A08(void)
{
    char name[16];
    s32 image;

    sprintf(name, D_80034904, (VSync(-1) & 7) + 1);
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
    func_8003D144(D_8008BF18, 0x12E000);
    D_80083C04 = func_8003DB5C(sizeof(FrontendState), 1);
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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80036DF0);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80036FD4);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80037AB0);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80037CA4);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80037E74);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80038210);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_800382FC);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003BE34);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003BF38);

/* Fade the screen by `step` (negative: towards black). Returns 1 once the
 * fade has reached black or white. */
#ifdef NON_MATCHING
/* Matches except register allocation: the original keeps &D_80083DD0[1].r0
 * in $s0 across SetDrawMode and derives &D_80083DD0[db] from it. */
s32 func_8003C2D8(s8 step)
{
    s32 done = 0;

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
    setRGB0(&D_80083DD0[1], D_80083DD0[0].r0, D_80083DD0[0].g0, D_80083DD0[0].b0);
    SetDrawMode(&D_80083E60[D_80083744], 0, 0, GetTPage(2, 2, 0, 0), NULL);
    addPrim(D_80083C1C, &D_80083DD0[D_80083744]);
    addPrim(D_80083C1C, &D_80083E60[D_80083744]);
    return done;
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003C2D8);
#endif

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003C74C);

s32 func_8003C7CC(void)
{
    return 1;
}

s32 func_8003C7D4(void)
{
    return 0;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003C7DC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003C850);

void func_8003C89C(void)
{
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003C8A4);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003CA7C);
