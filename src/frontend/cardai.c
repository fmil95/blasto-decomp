/*
 * cardai.c: the memory card screens (load, save, delete, format).
 */

#include "frontend.h"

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003ED0C);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003EDB0);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003EDD4);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003F4C4);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003F554);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003F744);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_8003F75C);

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

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040E68);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040EC8);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80040FE4);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_800410A8);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041210);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041428);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041530);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041D3C);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80041E34);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_800422AC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80042320);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/cardai", func_80042420);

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
s32 D_800834FC = 0xFFFF0001;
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
