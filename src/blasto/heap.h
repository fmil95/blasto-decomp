#ifndef HEAP_H
#define HEAP_H

/*
 * heap.c: heap, debug messages and fatal errors.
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

void *func_800A67A4(void *dst, s32 c, u32 size);

typedef struct Block
{
    struct Block *next;
    struct Block *prev;
    u32 size;
} Block;

typedef struct Node
{
    u8 unk0[0x1C];
    struct Node *next;
    u8 unk20[0x64 - 0x20];
    void *unk64;
} Node;

typedef struct Outer
{
    u8 unk0[0x48];
    Node *unk48;
    u8 unk4C[0x54 - 0x4C];
    Inner *unk54;
    u8 unk58[0x60 - 0x58];
    s32 frame;
    u8 unk64[0x90 - 0x64];
    s32 unk90;
    u8 unk94[0x122 - 0x94];
    s16 unk122;
    u8 unk124[0x15C - 0x124];
    s16 unk15C;
    s16 unk15E;
    u8 unk160[0x166 - 0x160];
    s16 unk166;
    u8 unk168[0x480 - 0x168];
    s32 unk480;
} Outer;

extern Outer *D_800CDC9C;

extern u8 D_801FCA98[];

extern const char D_800361BC[];

extern const char D_800361E8[];

extern const char D_8003622C[];

extern const char D_80036274[];

extern const char D_8003629C[];

extern const char D_800362B8[];

extern const char D_800362CC[];

extern const char D_800362E4[];

extern s32 D_800CDC4C;

extern s32 D_800CCFC8;

void func_8009B398(void);
void func_8009B3A0(void);
void func_8009B3A8(Block *b, u32 size);
void func_8009B400(void);
s32 func_8009B408(void);
u32 func_8009B540(void);
u32 func_8009B56C(void);
u32 func_8009B5AC(void);
void func_8009B604(void *ptr);
void *func_8009B950(u32 size, s32 fromLargest);
void func_8009BC28(void *dst, void *src, s32 size);
void func_8009BD24(void);
void *func_8009BD2C(u32 size, s32 b, s32 clear);
void func_8009BD9C(void *ptr);
void *func_8009BDC0(u32 count, u32 size);
void *func_8009BDEC(void *ptr, u32 size);
void func_8009BEA4(char *a0);
void func_8009BF14(char *a0);
void *func_8009BFAC(void *ptr);
s32 func_8009C24C(void **a, void **b, void **c, void **d);

#endif /* HEAP_H */
