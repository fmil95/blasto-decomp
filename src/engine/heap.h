#ifndef HEAP_H
#define HEAP_H

/*
 * heap.c: the heap (a free list of blocks), memory copies and the debug
 * message / fatal error handlers.
 */

#include "engine.h"

/* A free block of the heap; allocated blocks have a one-word header
 * (0xAA << 24 | size) in front of them. */
typedef struct HeapBlock
{
    /* 0x0 */ struct HeapBlock *next;
    /* 0x4 */ struct HeapBlock *prev;
    /* 0x8 */ u32 size;
} HeapBlock;

/* ---- .sdata ------------------------------------------------------------- */
extern s32 D_80083488;
extern s32 D_8008348C;
extern s32 D_80083490;
extern s32 D_80083494;
extern s32 D_80083498;
extern s32 D_8008349C;
extern s32 D_800834A0; /* blocks moved by func_8003DD48 */

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern HeapBlock *D_80083C44; /* the free list */

/* ---- defined by the data blobs ------------------------------------------ */
extern u8 D_801BFC50[]; /* end of the executable's .bss */

/* memset (hand-written assembly). */
void *func_8005EAD0(void *dst, s32 c, u32 size);

void func_8003D10C(char *message);
void func_8003D12C(void);
void func_8003D134(void);
void func_8003D13C(void);
void func_8003D144(HeapBlock *heap, u32 size);
void func_8003D19C(void);
s32 func_8003D1A4(void);
u32 func_8003D2DC(void);
u32 func_8003D308(void);
u32 func_8003D348(void);
void func_8003D3A0(void *ptr);
void *func_8003D6EC(u32 size, s32 fromLargest);
void func_8003D9C4(void *dst, void *src, s32 size);
void func_8003DAC0(void);
void *func_8003DAC8(u32 size, s32 b, s32 clear);
void func_8003DB38(void *ptr);
void *func_8003DB5C(u32 count, u32 size);
void *func_8003DB88(void *ptr, u32 size);
void func_8003DC40(char *message);
void func_8003DCB0(char *message);
void *func_8003DD48(void *ptr);
s32 func_8003DFE8(void **a, void **b, void **c, void **d);
s32 func_8003E140(s32 id);

#endif /* HEAP_H */
