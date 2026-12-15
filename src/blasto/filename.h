#ifndef FILENAME_H
#define FILENAME_H

/*
 * filename.c: level file name building and file load error messages.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

/* An open file: its name, CD directory entry and read position. */
typedef struct FileHandle
{
    /* 0x00 */ char name[0x40];
    /* 0x40 */ CdlFILE file;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
} FileHandle;

extern const char D_80034DA8[];
extern const char D_80034D80[];
extern const char D_80034D90[];
extern const char D_80034D9C[];
extern char D_800CCE40[];
extern char D_800CCE44[];
extern s32 func_80050B50(void);
extern s32 func_80051360(char *name);
extern s32 func_800988E4(char *path);

extern void *func_8009BD2C(s32 size, s32 a, s32 b);

extern void *func_8009BDC0(s32 size, s32 a);

extern void func_8003C8CC(Pool *pool, PoolItem *item);

extern void func_8009BC28(s32 a, s32 b, s32 c);

extern void func_8009BD9C(void *p);

extern char D_800CCE4C[];

extern s32 func_80050BAC(char *name, s32 a, s32 b, s32 c);

extern void func_80051168(s32 h, void *a, s32 b);

extern void func_8009BEA4(char *msg);

extern s32 func_80050B44(u8 *p);

void *func_80050D18(char *name, s32 size);
void *func_80050DCC(char *name, void *b);
void *func_80050E50(char *name);
void *func_80050F08(char *name);
void func_80050FE4(s32 a, s32 *out);
void func_800510E4(s32 a, s32 *p);
void func_800512E8(s32 *p);

extern char D_800CCE5C[];

extern void func_80051B88(s32 a, s32 b, s32 c, void (*fn)(s32, s32 *), s32 d, s32 *e, s32 f, s32 g, s32 h, char *name,
                          s32 line, s32 i, s32 j);
extern void func_800516DC(s32 a);
extern void func_80051440(char *a, s32 b, char *c);

#endif /* FILENAME_H */
