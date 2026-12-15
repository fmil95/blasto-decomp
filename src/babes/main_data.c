/*
 * main_data.c: initialised data (.data) of the BABES main object.
 *
 * BABES.EXE has its own main (still asm, debug code removed); its data is the
 * same as src/blasto/main.c's.
 */

#include "../blasto/main.h"

extern char X_80034800[];
extern char X_8003480C[];
extern char X_80034818[];
extern char X_80034824[];
extern char X_80034830[];
extern char X_8003483C[];
extern char X_80034848[];
extern char X_80034854[];
extern char X_80034860[];
extern char X_8003486C[];
extern char X_80034878[];
extern char X_80034884[];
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
char *D_800BFB50[51] = {X_800CCAE0, X_800CCAD8, X_800CCAD0, X_800CCB8C, X_800CCB84, X_800CCB84, X_800CCB84, X_800CCB7C,
                        X_80034884, X_80034878, X_800CCB84, X_800CCB84, X_800CCB74, X_800CCB84, X_800CCB6C, X_800CCB64,
                        X_800CCB84, X_800CCB5C, X_800CCB84, X_800CCB84, X_800CCB84, X_800CCB54, X_800CCB84, X_800CCB4C,
                        X_800CCB44, X_8003486C, X_80034860, X_80034854, X_80034848, X_8003483C, X_800CCB3C, X_800CCB34,
                        X_80034830, X_800CCB84, X_800CCB2C, X_800CCB84, X_800CCB84, X_800CCB24, X_800CCB1C, X_800CCB14,
                        X_80034824, X_80034818, X_800CCB84, X_800CCB84, X_800CCB0C, X_800CCB04, X_800CCAFC, X_8003480C,
                        X_800CCAF4, X_80034800, 0};
char *D_800BFC1C[13] = {X_800CCBCC, X_800CCBC4, X_800CCBBC, X_800CCBB4, X_800CCBAC, X_800CCBA4, X_800CCB9C,
                        X_800CCB94, 0,          0,          0,          0,          0};
PadMap D_800BFC50[14] = {
    {0x8000, 0x10006}, {0x1000, 0x10008}, {0x4000, 0x10009}, {0x2000, 0x10007}, {0x0010, 0x1000B},
    {0x0040, 0x1000D}, {0x0080, 0x1000A}, {0x0020, 0x1000C}, {0x0100, 0x1000E}, {0x0800, 0x1000F},
    {0x0004, 0x10010}, {0x0008, 0x10012}, {0x0001, 0x10011}, {0x0002, 0x10013},
};
s32 D_800BFCC0[6] = {0, 100, 100, 0x646464, 0, 36};
