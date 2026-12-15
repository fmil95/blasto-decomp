/*
 * buffers.c: the large uninitialised buffers of BLASTO.EXE and BABES.EXE.
 */

#include "blasto.h"
#include "main.h"

u8 D_800D4178[0x4000];   /* ordering tables, two display buffers */
u8 D_800D8178[0x119800]; /* heap */
