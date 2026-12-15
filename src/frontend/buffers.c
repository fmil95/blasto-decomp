/*
 * buffers.c: the large uninitialised buffers of FRONTEND.EXE.
 */

#include "display.h"
#include "main.h"

u_long D_80087F18[2][0x800]; /* ordering tables, two display buffers */
u8 D_8008BF18[0x12E000];     /* heap */
