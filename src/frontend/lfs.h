#ifndef LFS_H
#define LFS_H

/*
 * lfs.c: the BLASTO.LFS directory table and lookups into BLASTO.DAT.
 */

#include "frontend.h"

/* An entry of the LFS table. A directory has a negative offset: its entries
 * start -offset entries into the table. A table ends with a zero entry. */
typedef struct LfsEntry
{
    char name[16];
    s32 offset;
    s32 size;
} LfsEntry;

/* ---- .rodata ------------------------------------------------------------ */
extern const char D_80035B6C[]; /* "BLSTPLAS", a particle sprite */

/* ---- .sdata ------------------------------------------------------------- */
extern s32 D_80083944;    /* end offset of the last looked-up entry */
extern char D_80083948[]; /* "END" */

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083C08;       /* BLASTO.DAT file handle */
extern LfsEntry *D_80083CD8; /* root of the LFS table */

/* ---- defined by the data blobs ------------------------------------------ */
extern char D_800845A8[64];
extern char D_800845E8[64];

void func_8005DF50(void);
LfsEntry *func_8005DF98(LfsEntry *dir, char *name);
void func_8005E004(char *s);
LfsEntry *func_8005E05C(char *path);
s32 func_8005E148(char *path);
s32 func_8005E220(char *path);
char *func_8005E304(char *path);
char *func_8005E3E8(char *name);
char *func_8005E448(char *path);
char *func_8005E53C(char *s);
void func_8005E5B4(char *s);

#endif /* LFS_H */
