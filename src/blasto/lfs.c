/*
 * lfs.c: BLASTO.LFS directory table and lookups.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "lfs.h"

struct Named *D_800CDE2C;

s32 D_800CDCA0;

void func_800987D8(void)
{
    D_800CDE2C = (struct Named *)func_80050F08(D_80036114);
    D_800CDCA0 = func_80050BAC(D_80036120, 0, 0, 1);
}

Named *func_80098820(Named *e, char *name)
{
    while (e->unk10 != 0 || e->unk14 != 0)
    {
        if (strcmp(name, e->name) == 0)
        {
            return e;
        }
        e++;
    }
    return 0;
}

void func_8009888C(u8 *s)
{
    if (s != 0)
    {
        while (*s != 0)
        {
            *s = toupper(*s);
            s++;
        }
    }
}

extern void func_8009B3A0(void);

/* Walk the directory components of path (split at backslashes) from the root table. */
#define WALK_PATH(e, path, p)                                                                                          \
    while (((p) = strchr(path, '\\')) != 0)                                                                            \
    {                                                                                                                  \
        *(p) = 0;                                                                                                      \
        if ((path) != (p))                                                                                             \
        {                                                                                                              \
            (e) = func_80098820(e, path);                                                                              \
            if ((e) == 0)                                                                                              \
            {                                                                                                          \
                *(p) = '\\';                                                                                           \
                func_8009B3A0();                                                                                       \
            }                                                                                                          \
            else if ((e)->unk10 >= 0)                                                                                  \
            {                                                                                                          \
                func_8009B3A0();                                                                                       \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                (e) = D_800CDE2C - (e)->unk10;                                                                         \
            }                                                                                                          \
        }                                                                                                              \
        *(p) = '\\';                                                                                                   \
        (path) = (p) + 1;                                                                                              \
    }

INCLUDE_ASM(BLASTO_ASM "/lfs", func_800988E4);

s32 func_800989D0(char *path)
{
    char buf[0x40];
    Named *e = D_800CDE2C;
    char *p;

    func_8009888C((u8 *)path);
    WALK_PATH(e, path, p);
    return func_80098820(e, path)->unk10;
}
s32 func_80098AA8(char *path)
{
    char buf[0x40];
    Named *e = D_800CDE2C;
    char *p;

    func_8009888C((u8 *)path);
    WALK_PATH(e, path, p);
    e = func_80098820(e, path);
    if (e == 0)
    {
        return 0;
    }
    return e->unk14;
}
extern char D_800CE4E8[];
extern Named *func_800988E4(char *path);

char *func_80098B8C(char *path)
{
    Named *e = func_800988E4(path);
    Named *next = e + 1;
    s32 i;

    if (next->unk14 == 1 && next->unk10 == 0x18)
    {
        return 0;
    }
    strcpy(D_800CE4E8, path);
    i = strlen(D_800CE4E8) - 1;
    for (; i != 0; i--)
    {
        if (D_800CE4E8[i] == '\\' || i == 0)
        {
            D_800CE4E8[i + 1] = 0;
            break;
        }
    }
    if (i >= 0)
    {
        strcat(D_800CE4E8, (char *)next);
    }
    return D_800CE4E8;
}
char *func_80098C70(char *s)
{
    s32 i;

    for (i = strlen(s) - 1; i >= 0; i--)
    {
        if (s[i] == '.')
        {
            return s + i + 1;
        }
    }
    return 0;
}

extern char D_800CE528[];

char *func_80098CD0(char *path)
{
    s32 i;
    char *name;

    for (i = strlen(path) - 1; i >= 0; i--)
    {
        if (path[i] == '\\' || i == 0)
        {
            if (strlen(path) - i >= 0x3D)
            {
                func_8009B3A0();
            }
            strcpy(D_800CE528, path + i + 1);
            break;
        }
    }
    name = D_800CE528;
    for (i = strlen(name) - 1; i >= 0; i--)
    {
        if (name[i] == '.')
        {
            name[i] = 0;
            break;
        }
    }
    return D_800CE528;
}
char *func_80098DC4(char *s)
{
    char *p = s + 2;
    s32 r;

    for (;;)
    {
        if (*s == 0 && p[-1] == 0)
        {
            r = strncmp(p, D_800CD6D8, 3);
            if (r == 0)
            {
                return 0;
            }
            return p;
        }
        p++;
        s++;
    }
}

void func_80098E3C(u8 *s)
{
    while (strncmp(s, D_800CD6D8, 3) != 0)
    {
        if (*s == 0xD || *s == 0xA)
        {
            *s = 0;
        }
        if ((u8)(*s - 'a') < 26)
        {
            *s -= 0x20;
        }
        s++;
    }
}
