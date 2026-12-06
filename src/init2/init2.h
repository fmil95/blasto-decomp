#ifndef INIT2_H
#define INIT2_H

#include "common.h"
#include "psyq.h"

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

#endif /* INIT2_H */
