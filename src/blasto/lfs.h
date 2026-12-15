#ifndef LFS_H
#define LFS_H

/*
 * lfs.c: BLASTO.LFS directory table and lookups.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <libapi.h>
#include <libcd.h>
#include <kernel.h>
#include "scriptapi.h"

extern s32 func_80050F08(void *a);

extern s32 func_80050BAC(void *a, s32 b, s32 c, s32 d);

extern const u8 D_80036114[];

extern const u8 D_80036120[];

typedef struct Named
{
    char name[0x10];
    s32 unk10;
    s32 unk14;
} Named; /* size 0x18 */

extern char D_800CD6D8[];

void func_800987D8(void);
Named *func_80098820(Named *e, char *name);
void func_8009888C(u8 *s);
void func_80098E3C(u8 *s);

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
        (path) = (p);                                                                                                  \
        (path)++;                                                                                                      \
    }

extern char D_800CE4E8[];
extern char D_800CE528[];

extern void func_8009B3A0(void);
extern Named *func_800988E4(char *path);

#endif /* LFS_H */
