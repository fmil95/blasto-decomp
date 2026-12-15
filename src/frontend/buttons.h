#ifndef BUTTONS_H
#define BUTTONS_H

/*
 * buttons.c: controller button tables.
 */

#include "frontend.h"

/* ---- defined by the data blobs ------------------------------------------ */
#ifdef PLATFORM_PC
/* particleData is an anonymous struct defined after its uses: reach it under
 * another name the linker maps onto it. */
extern u8 pcalias_particleData[];
#pragma comment(linker, "/alternatename:_pcalias_particleData=_particleData")
#endif
#ifdef PLATFORM_PC
#define D_8007ABFC ((u8 *)((u8 *)pcalias_particleData + 0x32C))
#else
extern u8 D_8007ABFC[];      /* pad button bit for each button slot */
#endif
extern u8 D_801BBE68[0x100]; /* remapped buttons for each combination */
extern u16 D_801BB480[7];

void func_8005E918(void);

#endif /* BUTTONS_H */
