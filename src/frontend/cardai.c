/*
 * cardai.c: the memory card screens (load, save, delete, format).
 */

#include "frontend.h"

s16 func_800435A0(s32 port);
u8 func_80042420(s32 port);

typedef struct CardFile
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 checksum;
    /* 0x1C */ u8 valid;
} CardFile;
void func_80045F54(s32 x, s32 y, char *text);
u8 func_8003F554(s8 step);

extern ArtEntry D_80079750[9];

/* This object's .sdata, defined at the end of the file. */
extern char *D_800834A4;
extern char D_800834A8[];
extern char *D_800834B0;
extern char D_800834B4[];
extern char D_800834BC[];
extern s32 D_800834C4;
extern char D_800834C8[];
extern char *D_800834D0;
extern char D_800834D4[];
extern char *D_800834DC;
extern char *D_800834E0;
extern char *D_800834E4;
extern char *D_800834E8;
extern char *D_800834EC;
extern char *D_800834F0;
extern s32 D_800834F4;
extern s32 D_800834F8;
extern u8 D_800834FC[4];
extern char D_80083500[];
extern char D_80083508[];
extern char D_80083510[];
extern char D_80083514[];
extern u8 D_80083517;
extern u8 D_80083518;
extern u8 D_80083519;
extern char D_8008351C[];
extern char D_80083524[];
extern char D_80083528[];
extern char D_8008352C[];
extern char D_80083534[];

/* ---- small .bss (COMMON) ------------------------------------------------ */
s16 D_80083A68;
s8 D_80083A6C; /* card check delay */
s16 D_80083A70;
s16 D_80083A74;
u8 D_80083A54;
u8 D_80083A7C;
u8 D_80083BA8;
void *D_80083C18;
s32 D_80083C48;
u8 D_80083C4C;
u8 D_80083C54;
s32 *D_80083CA0; /* the memory card pictures */
s16 D_80083D0C;

/* ---- .rodata (the strings, still all used from asm) ---------------------- */
const char D_80034CF0[] = "BASCUS-94412-Blasto";
const char D_80034D04[] = "M_CARD2C";
const char D_80034D10[] = "M_CARD2B";
const char D_80034D1C[] = "M_CARD2A";
const char D_80034D28[] = "M_CARD1C";
const char D_80034D34[] = "M_CARD1B";
const char D_80034D40[] = "M_SWITCH";
const char D_80034D4C[] = "M_OVERLY";
const char D_80034D58[] = "PRESS # TO CANCEL";
const char D_80034D6C[] = "PRESS # TO EXIT";
const char D_80034D7C[] = "MORE.....";
const char D_80034D88[] = "DON'T REMOVE";
const char D_80034D98[] = "MEMORY CARD";
const char D_80034DA4[] = "BFNTSMSM";
const char D_80034DB0[] = "cardai.c";
const char D_80034DBC[] = "LoadMemCardFiles";
const char D_80034DD0[] = "Accessing";
const char D_80034DDC[] = "Memory Card Slot %d";
const char D_80034DF0[] = "Japanese Game";
const char D_80034E00[] = "Unknown Game Type";
const char D_80034E14[] = "NO MEMORY CARD IN";
const char D_80034E28[] = "MEMORY CARD SLOT %d";
const char D_80034E3C[] = "Insert a Memory Card";
const char D_80034E54[] = "Or Press # to Exit";
const char D_80034E68[] = "Memory Card is Full.";
const char D_80034E80[] = "Insert another memory card";
const char D_80034E9C[] = "or delete other saved games.";
const char D_80034EBC[] = "Press X For Delete Menu";
const char D_80034ED4[] = "need %d block to save";
const char D_80034EEC[] = "currently have %d blocks free";
const char D_80034F0C[] = "Press X to delete";
const char D_80034F20[] = "Press # to return to previous screen";
const char D_80034F48[] = "Delete %s+";
const char D_80034F54[] = "Press X to Delete";
const char D_80034F68[] = "Are you sure you want";
const char D_80034F80[] = "to delete %s+";
const char D_80034F90[] = "Deleting";
const char D_80034F9C[] = "No Games To Load";
const char D_80034FB0[] = "Memory Card in";
const char D_80034FC0[] = "is formatted";
const char D_80034FD0[] = "Press X to Continue";
const char D_80034FE4[] = "Can't Format Card";
const char D_80034FF8[] = "Card might be bad";
const char D_8003500C[] = "OverWrite %s";
const char D_8003501C[] = "with %s+";
const char D_80035028[] = "Press X to Overwrite";
const char D_80035040[] = "Are you sure you";
const char D_80035054[] = "want to overwrite+";
const char D_80035068[] = "Save Completed";
const char D_80035078[] = "Load Completed";
const char D_80035088[] = "Press X to Start";
const char D_8003509C[] = "Press X to load";
const char D_800350AC[] = "Save %s+";
const char D_800350B8[] = "(ONE MEMORY CARD BLOCK REQUIRED)";
const char D_800350DC[] = "Press X to Save";
const char D_800350EC[] = "Data In %s";
const char D_800350F8[] = "is bad.  Cannot Load";

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003E198);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003E514);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003EA54);

/* Look up the memory card pictures. */
void func_8003ED0C(void)
{
    u8 unused[0x68];
    u16 i;

    D_80083CA0 = func_8003DAC8(0x24, 0, 1);
    for (i = 0; i < 9; i++)
    {
        if ((D_80083CA0[i] = func_80037C14(D_80079750[i].name)) == 0)
        {
            func_8003D13C();
        }
    }
    func_80051348((char *)D_80034DB0, 1271, (char *)D_80034DBC);
}

void func_8003EDB0(void)
{
    func_8003DB38(D_80083CA0);
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003EDD4);

void func_8003F4C4(s32 port, u8 *state, s16 *next)
{
    if (D_800834FC[0])
    {
        if (func_8003F554(-7))
        {
            D_800834FC[0] = 0;
            D_800834FC[1] = 1;
            *state = 0;
        }
    }
    else if (D_800834FC[1])
    {
        if (func_8003F554(7))
        {
            D_800834FC[0] = 1;
            D_800834FC[1] = 0;
            *next = 1;
        }
    }
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003F554);

void func_8003F744(s16 a, void *b, s32 c)
{
    D_80083D0C = a;
    D_80083C18 = b;
    D_80083C48 = c;
    D_80083BA8 = 0;
}

void func_8003F75C(s32 port, u8 *done)
{
    s16 status;

    D_80083C4C = 0;
    D_80083C54 = 0;
    D_80083A54 = 0;
    status = func_800435A0(0);
    if (status == 1 || status == -3)
    {
        D_80083C4C = 1;
    }
    if (D_80083C4C)
    {
        D_80083A7C = 1;
        if (!D_80083C54)
        {
            D_800834C4 = 0;
        }
    }
    *done = 1;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003F7E4);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003F918);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003FA3C);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003FC88);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003FE10);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003FF54);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040068);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040198);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040968);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040AEC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040D54);

void func_80040E68(s32 port, u8 *state)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, (char *)D_80034F9C);
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040EC8);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040FE4);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_800410A8);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041210);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041428);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041530);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041D3C);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041E34);

/* Check a save file's checksum. */
u8 func_800422AC(u8 *data, CardFile *file)
{
    s16 i;
    s32 sum = 0;
    s32 count = file->size - 0x24;

    for (i = 0; i < count; i++)
    {
        sum += data[i] + i;
    }
    if (sum == file->checksum)
    {
        file->valid = 1;
    }
    return file->valid;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80042320);

u8 func_80042420(s32 port)
{
    u8 changed = 0;

    if (D_80083A6C < 0)
    {
        D_80083A6C = 20;
        if (func_800435A0(port) < 0)
        {
            changed = 1;
            BOOT_PARAMS->unk2C = 0;
        }
    }
    return changed;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80042478);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80042914);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_800429E8);

/* ---- .sdata (in address order) ------------------------------------------ */
char *D_800834A4 = (char *)D_80034CF0; /* "BASCUS-94412-Blasto" */
char D_800834A8[] = "Blasto";
char *D_800834B0 = D_800834A8;
char D_800834B4[] = "M_MESS2";
char D_800834BC[] = "M_MESS1";
s32 D_800834C4 = 0;
char D_800834C8[] = "Reading";
char *D_800834D0 = D_800834C8;
char D_800834D4[] = "Saving";
char *D_800834DC = D_800834D4;
char *D_800834E0 = (char *)D_80034D58;
char *D_800834E4 = (char *)D_80034D6C;
char *D_800834E8 = (char *)D_80034D7C;
char *D_800834EC = (char *)D_80034D88;
char *D_800834F0 = (char *)D_80034D98;
s32 D_800834F4 = 0;
s32 D_800834F8 = 0;
u8 D_800834FC[4] = {1, 0, 0xFF, 0xFF};
char D_80083500[] = "BLOCKS";
char D_80083508[] = "TITLE";
char D_80083510[] = "%d";
char D_80083514[] = "%s";
u8 D_80083517 = 1;
u8 D_80083518 = 1;
u8 D_80083519 = 1;
char D_8008351C[] = "BLOGO";
char D_80083524[] = "TIM";
char D_80083528[] = " - ";
char D_8008352C[] = "bu10:";
char D_80083534[] = "bu00:";
