#ifndef MAIN_H
#define MAIN_H

/*
 * main.c: main loop, frame setup, loading screen and level/frontend start-up.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

extern char D_80034960[];

extern char D_8003496C[];

typedef struct Node
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Node *next;
    /* 0x18 */ u8 pad18[0x78 - 0x18];
    /* 0x78 */ s32 id78;
    /* 0x7C */ s32 id7C;
} Node;

typedef struct Owner
{
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ struct Entry *list;
    /* 0x4C */ u8 pad4C[0x54 - 0x4C];
    /* 0x54 */ s32 unk54;
} Owner;

typedef struct Entry
{
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ struct Entry *next;
    /* 0x020 */ u8 pad20[0x138 - 0x20];
    /* 0x138 */ s32 ref[3];
} Entry;

extern Node *D_800CDC6C;

extern Owner *D_800CDC9C;

extern struct Pool *D_800CDD9C;

extern struct Pool *D_800CDE48;

extern struct Pool *func_8003C79C(s32 size, s32 count);

extern s32 func_80079614(void);

extern s32 func_80079770(void);

extern u8 D_800CCBD4[];

extern char *func_80052990(char *a, u8 *b);

extern void *func_80050E50(char *name);

extern s32 *func_8003E838(void *a);

extern void func_80037C1C(s32 x, s32 y, s32 w);

extern void func_80051440(u8 *a, s32 b, char *c);

extern u8 D_800CCBF4[];

extern void func_8003A018(Node *n);

typedef struct PadMap
{
    u32 mask;
    s32 code;
} PadMap;

extern PadMap D_800BFC50[];

extern u32 D_800CDE80;

extern u32 D_800CDC08;

extern void func_8006371C(void *a, s32 b, u32 c);

void func_800385A0(CdlFILE *fp, char *name);
void func_800385C0(void);
void func_80038984(void);
void func_80038A18(void);
void func_80039FA8(s32 id);
Node *func_8003A424(s32 id);
Node *func_8003A460(char *name);
void func_8003B468(void);
void func_8003B598(void);
Node *func_8003B5A0(s32 id);
s32 func_8003B5DC(s32 id);
void func_8003B798(void);

#endif /* MAIN_H */
