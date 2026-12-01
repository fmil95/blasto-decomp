/*
 * FRONTEND: main loop and menus (the first object of FRONTEND.EXE).
 */

#include "frontend.h"

/* Still in the asm .sdata / rodata (until the whole object is C). */
extern char D_80034904[]; /* "LOADIN%d" */
extern char D_800833A8[]; /* "TIM" */
extern char D_800833C4[]; /* "SHELL" */

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_80036980);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", main);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003778C);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003C2D8);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/main", func_8003C4C8);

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
