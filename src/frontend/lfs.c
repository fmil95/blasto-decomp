/*
 * lfs.c: the BLASTO.LFS directory table and lookups into BLASTO.DAT.
 */

#include "lfs.h"
#include <ctype.h>
#include "../engine/heap.h"
#include "sound.h"

s32 D_80083C08;       /* BLASTO.DAT file handle */
LfsEntry *D_80083CD8; /* root of the LFS table */
s32 D_80083944 = 0;   /* end offset of the last looked-up entry */

const char D_80035B6C[] = "BLSTPLAS"; /* a particle sprite (D_8007A8D0) */

/* Loads the LFS table and opens the data file. */
void func_8005DF50(void)
{
    D_80083CD8 = (LfsEntry *)func_80050E10((s32) "BLASTO.LFS");
    D_80083C08 = func_80050AB4("BLASTO.DAT", 0, 0, 1);
}

/* Finds a name in one directory of the table. */
LfsEntry *func_8005DF98(LfsEntry *dir, char *name)
{
    while (dir->offset != 0 || dir->size != 0)
    {
        if (strcmp(name, dir->name) == 0)
        {
            return dir;
        }
        dir++;
    }
    return NULL;
}

/* Upper-cases a string in place. */
void func_8005E004(char *s)
{
    if (s != NULL)
    {
        while (*s != 0)
        {
            *s = toupper(*s);
            s++;
        }
    }
}

/* Resolves a backslash-separated path to its table entry. */
LfsEntry *func_8005E05C(char *path)
{
    char buf[64];
    LfsEntry *dir = D_80083CD8;
    char *sep;

    func_8005E004(path);
    while ((sep = strchr(path, '\\')) != NULL)
    {
        *sep = 0;
        if (path != sep)
        {
            dir = func_8005DF98(dir, path);
            if (dir == NULL)
            {
                *sep = '\\';
                func_8003D13C();
            }
            else if (dir->offset >= 0)
            {
                func_8003D13C();
            }
            else
            {
                dir = D_80083CD8 - dir->offset;
            }
        }
        *sep = '\\';
        path = sep;
        path++;
    }
    dir = func_8005DF98(dir, path);
    D_80083944 = dir->offset + dir->size;
    return dir;
}

/* Returns the data offset of a file. */
s32 func_8005E148(char *path)
{
    char buf[64];
    LfsEntry *dir = D_80083CD8;
    char *sep;

    func_8005E004(path);
    while ((sep = strchr(path, '\\')) != NULL)
    {
        *sep = 0;
        if (path != sep)
        {
            dir = func_8005DF98(dir, path);
            if (dir == NULL)
            {
                *sep = '\\';
                func_8003D13C();
            }
            else if (dir->offset >= 0)
            {
                func_8003D13C();
            }
            else
            {
                dir = D_80083CD8 - dir->offset;
            }
        }
        *sep = '\\';
        path = sep + 1;
    }
    return func_8005DF98(dir, path)->offset;
}

/* Returns the size of a file, or 0 if it does not exist. */
s32 func_8005E220(char *path)
{
    char buf[64];
    LfsEntry *dir = D_80083CD8;
    char *sep;

    func_8005E004(path);
    while ((sep = strchr(path, '\\')) != NULL)
    {
        *sep = 0;
        if (path != sep)
        {
            dir = func_8005DF98(dir, path);
            if (dir == NULL)
            {
                *sep = '\\';
                func_8003D13C();
            }
            else if (dir->offset >= 0)
            {
                func_8003D13C();
            }
            else
            {
                dir = D_80083CD8 - dir->offset;
            }
        }
        *sep = '\\';
        path = sep + 1;
    }
    dir = func_8005DF98(dir, path);
    if (dir == NULL)
    {
        return 0;
    }
    return dir->size;
}

/* Returns the path of the file that follows the given one in its directory,
 * or NULL at the end of the directory. */
char *func_8005E304(char *path)
{
    LfsEntry *e = func_8005E05C(path);
    LfsEntry *next = e + 1;
    s32 i;

    if (next->size == 1 && next->offset == 0x18)
    {
        return NULL;
    }
    strcpy(D_800845A8, path);
    for (i = strlen(D_800845A8) - 1; i != 0; i--)
    {
        if (D_800845A8[i] == '\\' || i == 0)
        {
            D_800845A8[i + 1] = 0;
            break;
        }
    }
    if (i >= 0)
    {
        strcat(D_800845A8, next->name);
    }
    return D_800845A8;
}

/* Returns the extension of a file name, or NULL. */
char *func_8005E3E8(char *name)
{
    s32 i;

    for (i = strlen(name) - 1; i >= 0; i--)
    {
        if (name[i] == '.')
        {
            return name + i + 1;
        }
    }
    return NULL;
}

/* Returns the file name of a path, without directory and extension. */
char *func_8005E448(char *path)
{
    s32 i;

    for (i = strlen(path) - 1; i >= 0; i--)
    {
        if (path[i] == '\\' || i == 0)
        {
            if (strlen(path) - i > 60)
            {
                func_8003D13C();
            }
            strcpy(D_800845E8, path + i + 1);
            break;
        }
    }
    for (i = strlen(D_800845E8) - 1; i >= 0; i--)
    {
        if (D_800845E8[i] == '.')
        {
            D_800845E8[i] = 0;
            break;
        }
    }
    return D_800845E8;
}

/* Returns the string after the next double NUL, or NULL at "END". */
char *func_8005E53C(char *s)
{
    char *q = s + 2;

    for (;;)
    {
        if (*s == 0 && q[-1] == 0)
        {
            if (strncmp(q, D_80083948, 3) == 0)
            {
                return NULL;
            }
            return q;
        }
        q++;
        s++;
    }
}

/* Splits text into NUL-terminated upper-case lines, up to "END". */
void func_8005E5B4(char *s)
{
    while (strncmp(s, D_80083948, 3) != 0)
    {
        if (*s == '\r' || *s == '\n')
        {
            *s = 0;
        }
        if (*s >= 'a' && *s <= 'z')
        {
            *s -= 0x20;
        }
        s++;
    }
}

char D_80083948[8] = "END";
