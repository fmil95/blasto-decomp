#ifndef INIT2_H
#define INIT2_H

#include "common.h"
#include "psyq.h"

/* ---- gfx.c ----------------------------------------------------------- */

/* One display buffer: drawing/display environments plus its ordering table. */
typedef struct DisplayBuffer
{
    /* 0x0000 */ DRAWENV draw;
    /* 0x005C */ DISPENV disp;
    /* 0x0070 */ u_long ot[0x400];
} DisplayBuffer; /* size 0x1070 */

/* Bevelled window: textured gradient background and four shaded edges. */
typedef struct Window
{
    /* 0x00 */ POLY_GT4 bg;
    /* 0x34 */ POLY_F4 edge[4];
    /* 0x94 */ DR_TWIN texWindow[2]; /* set / reset the texture window */
    /* 0xAC */ u_long ot[8];
} Window; /* size 0xCC */

/* Bevelled textured icon. */
typedef struct Icon
{
    /* 0x00 */ POLY_FT4 image;
    /* 0x28 */ POLY_F4 edge[4];
    /* 0x88 */ u_long ot[6];
} Icon; /* size 0xA0 */

/* Window with an icon in it. */
typedef struct Dialog
{
    /* 0x000 */ Window window;
    /* 0x0CC */ Icon icon;
    /* 0x16C */ u_long ot[3];
} Dialog; /* size 0x178 */

extern DisplayBuffer D_80082818[2];
extern DisplayBuffer *D_800692C4; /* current display buffer */
extern u_short D_800692D0;        /* texture page of the 640x256 image at (640, 256) */

void func_80058E34(void);
void func_80058FB0(void);
void func_80058FB8(Window *w, RECT *r, s32 bevel, s32 sunken);
void func_8005946C(Icon *icon, RECT *r, s32 bevel, s32 sunken, RECT *tex);
void func_80059908(Dialog *d, RECT *r, s32 bevel, s32 sunken, RECT *tex);
void func_800599DC(Dialog *d, RECT *r, s32 bevel, s32 sunken, RECT *tex);
void func_80059ACC(Window *w, s32 depth);
void func_80059B04(Dialog *d, s32 depth);
void func_80059B3C(Dialog *d, s32 depth);
void func_80059B74(void);
void func_80059BCC(void);
void func_80059BF4(void);

/* ---- dongle.c --------------------------------------------------------- */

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

/* ---- ascii.c ---------------------------------------------------------- */

s32 func_8005A39C(u8 *text, u8 *out, s32 line);
u_short func_8005A45C(u8 c);
void func_8005A5D8(char *text, u8 *out);
void func_8005A644(u8 *text, u8 *out);
s32 func_8005A6C0(u8 *text);

/* ---- card.c ------------------------------------------------------------ */

extern struct DIRENTRY D_8007F598[];
extern s32 D_800692CC; /* number of entries in D_8007F598 */

/* First sector of a save file. */
typedef struct SaveHeader
{
    /* 0x000 */ char magic[2]; /* "SC" */
    /* 0x002 */ u8 iconType;
    /* 0x003 */ u8 blocks;
    /* 0x004 */ u8 data[0x1FC];
} SaveHeader; /* size 0x200 */

extern SaveHeader D_80095BD0[]; /* headers of the files on the card */

void func_800580CC(void);
void func_8005824C(void);
s32 func_8005832C(s32 port);
s32 func_80058410(void);
void func_80058484(void);
s32 func_800584CC(void);
void func_80058540(void);
s32 func_80058588(s32 port);
void func_80058610(s32 port);
s32 func_80058644(s32 port);
s32 func_800586D4(s32 port);
s32 func_8005872C(s32 port, struct DIRENTRY *dir);
void func_800587BC(struct DIRENTRY *dir, s32 n);
s32 func_80058858(s32 port, char *name, u8 *header);
s32 func_80058918(s32 port, char *name, u8 *header);
void func_800589D4(s32 port, u8 *buf);
void func_80058A30(u8 *header);
s32 func_80058A64(s32 port, char *name);
void func_80058AC4(s32 port, char *name);
s32 func_80058AFC(s32 port, char *name, s32 blocks, void *data);
s32 func_80058C44(s32 port, char *name, s32 blocks, void *data);
s32 func_80058D2C(void);
s32 func_80058D7C(s32 port, s32 block, u8 *buf);
s32 func_80058DD8(s32 port, s32 block, u8 *buf);

/* ---- main.c ------------------------------------------------------------ */

void func_800566F8(void);
extern u8 D_8007D598[0x2000]; /* file being viewed */

#endif /* INIT2_H */
