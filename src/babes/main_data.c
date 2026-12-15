/*
 * main_data.c: read-only and initialised data of the BABES main object.
 *
 * BABES.EXE has its own main (still asm, debug code removed); its data is the
 * same as src/blasto/main.c's.
 */

#include "../blasto/main.h"

/* Read-only data (.rodata): src/blasto/main.c's, without the three Blasto
 * model files (so the names past D_80034904 are at other addresses here). */

/* Level change movies. */
const char D_80034800[] = "SWPTOEND";
const char D_8003480C[][12] = {
    "SP3TOSWP", "SEW2SPIR", "CIT2SEWR", "SWP2DES1", "DES2SWM3", "DES2SWM2",
    "DES2SWM1", "DES2ANT2", "DES2ANT1", "DESRTSWM", "DESRTANT",
};
/* Colour steps of the screen fade (r, g, b, unused). */
const u8 D_80034890[8][4] = {{0, 0, 0, 0},     {96, 92, 88, 0}, {110, 20, 20, 0}, {20, 96, 20, 0},
                             {20, 20, 110, 0}, {20, 96, 96, 0}, {96, 20, 96, 0},  {96, 96, 20, 0}};
const char D_800348B0[] = "LEVEL1\\PRELOAD\\ASPLAT.TIM";
const char D_800348CC[] = "LEVEL1\\BOF\\ANT.BOF";
const char D_800348E0[] = "LEVEL1\\BLO\\BARB.BLO";
const char D_800348F4[] = "MODULES\\%s.gp";
const char D_80034904[] = "LEVEL1\\TIM\\DEMO.TIM";
const char D_80034960[] = "LOADIN%d";
const char D_8003496C[] = "CheckForRemoveableLevels";
const char D_80034988[] = "SetupGame";
const char D_80034994[] = "BFNTSMSM";
const char D_80034958[] = "FRONTEND";

/* The CPU exception names, then the report format: exception.c prints them. */
const char D_800349AC[] = "External Interrupt";
const char D_800349C0[] = "Address read error";
const char D_800349D4[] = "Address write error";
const char D_800349E8[] = "Command bus error";
const char D_800349FC[] = "Data bus error";
const char D_80034A0C[] = "System call";
const char D_80034A18[] = "Break point";
const char D_80034A24[] = "Undefined command";
const char D_80034A38[] = "Co-processor not mounted";
const char D_80034A54[] = "Math overflow";
const char D_80034A64[] = "'%s' at address %x [%x]\n";

extern char X_800CCAB0[];
extern char X_800CCAB8[];
extern char X_800CCAC0[];
extern char X_800CCAC8[];
extern char X_800CCAD0[];
extern char X_800CCAD8[];
extern char X_800CCAE0[];
extern char X_800CCAE8[];
extern char X_800CCAF4[];
extern char X_800CCAFC[];
extern char X_800CCB04[];
extern char X_800CCB0C[];
extern char X_800CCB14[];
extern char X_800CCB1C[];
extern char X_800CCB24[];
extern char X_800CCB2C[];
extern char X_800CCB34[];
extern char X_800CCB3C[];
extern char X_800CCB44[];
extern char X_800CCB4C[];
extern char X_800CCB54[];
extern char X_800CCB5C[];
extern char X_800CCB64[];
extern char X_800CCB6C[];
extern char X_800CCB74[];
extern char X_800CCB7C[];
extern char X_800CCB84[];
extern char X_800CCB8C[];
extern char X_800CCB94[];
extern char X_800CCB9C[];
extern char X_800CCBA4[];
extern char X_800CCBAC[];
extern char X_800CCBB4[];
extern char X_800CCBBC[];
extern char X_800CCBC4[];
extern char X_800CCBCC[];

char *D_800BFB2C[9] = {X_800CCAE8, X_800CCAE0, X_800CCAD8, X_800CCAD0, X_800CCAC8,
                       X_800CCAC0, X_800CCAB8, X_800CCAB0, 0};
char *D_800BFB50[51] = {X_800CCAE0,
                        X_800CCAD8,
                        X_800CCAD0,
                        X_800CCB8C,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB7C,
                        (char *)D_8003480C[10],
                        (char *)D_8003480C[9],
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB74,
                        X_800CCB84,
                        X_800CCB6C,
                        X_800CCB64,
                        X_800CCB84,
                        X_800CCB5C,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB54,
                        X_800CCB84,
                        X_800CCB4C,
                        X_800CCB44,
                        (char *)D_8003480C[8],
                        (char *)D_8003480C[7],
                        (char *)D_8003480C[6],
                        (char *)D_8003480C[5],
                        (char *)D_8003480C[4],
                        X_800CCB3C,
                        X_800CCB34,
                        (char *)D_8003480C[3],
                        X_800CCB84,
                        X_800CCB2C,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB24,
                        X_800CCB1C,
                        X_800CCB14,
                        (char *)D_8003480C[2],
                        (char *)D_8003480C[1],
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB0C,
                        X_800CCB04,
                        X_800CCAFC,
                        (char *)D_8003480C[0],
                        X_800CCAF4,
                        (char *)D_80034800,
                        0};
char *D_800BFC1C[13] = {X_800CCBCC, X_800CCBC4, X_800CCBBC, X_800CCBB4, X_800CCBAC, X_800CCBA4, X_800CCB9C,
                        X_800CCB94, 0,          0,          0,          0,          0};
PadMap D_800BFC50[14] = {
    {0x8000, 0x10006}, {0x1000, 0x10008}, {0x4000, 0x10009}, {0x2000, 0x10007}, {0x0010, 0x1000B},
    {0x0040, 0x1000D}, {0x0080, 0x1000A}, {0x0020, 0x1000C}, {0x0100, 0x1000E}, {0x0800, 0x1000F},
    {0x0004, 0x10010}, {0x0008, 0x10012}, {0x0001, 0x10011}, {0x0002, 0x10013},
};
s32 D_800BFCC0[6] = {0, 100, 100, 0x646464, 0, 36};
