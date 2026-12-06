#ifndef DONGLE_H
#define DONGLE_H

#include "common.h"

/* The original calls the PC file server without libsn.h's prototypes in
 * scope (PCopen gets only two arguments), so they are declared without. */
extern int PCinit();
extern int PCopen();
extern int PCread();
extern int PCclose();

/* Text fields of a dongle (space padded). */
typedef struct DongleInfo
{
    /* 0x00 */ char title[21];
    /* 0x15 */ char company[21];
    /* 0x2A */ char person[21];
    /* 0x3F */ char date[9]; /* "DD/MM/YY" */
} DongleInfo;                /* size 0x48 */

/* A [DONGLE] record of the PC-side text file. */
typedef struct DongleRecord
{
    /* 0x00 */ DongleInfo info;
    /* 0x48 */ char key[2];
} DongleRecord;

/* The dongle as saved on the memory card (a standard save file block). */
typedef struct DongleFile
{
    /* 0x000 */ char magic[2]; /* "SC" */
    /* 0x002 */ u8 iconType;
    /* 0x003 */ u8 blocks;
    /* 0x004 */ u8 title[0x60]; /* Shift-JIS */
    /* 0x064 */ char tag[0x64]; /* "DONGLE" */
    /* 0x0C8 */ char name[0x64];
    /* 0x12C */ char company[0x64];
    /* 0x190 */ char person[0x64];
    /* 0x1F4 */ char date[0x1E0C];
} DongleFile; /* size 0x2000 */

extern DongleInfo D_80066BBC; /* blank template */
extern s32 D_80069228;        /* a dongle file was found on the card */
extern DongleFile D_80080808;
extern char D_800848F8[0xFA00]; /* dongle text file loaded over the PC link */

s32 func_80059C18(s32 port, DongleInfo *info, s32 key);
s32 func_80059D30(s32 port, DongleInfo *info, s32 key);
s32 func_80059DC0(s32 port);
void func_80059E94(DongleInfo *info, DongleFile *file, s32 key);
s32 func_80059F28(DongleInfo *info, DongleFile *file, s32 key);
s32 func_80059FC0(char *path);
s32 func_8005A028(void);
s32 func_8005A06C(DongleInfo *info, s32 *key, s32 n);
s32 func_8005A0F8(DongleRecord *record, char *text, s32 n);

#endif /* DONGLE_H */
