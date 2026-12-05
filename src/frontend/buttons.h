#ifndef BUTTONS_H
#define BUTTONS_H

/*
 * buttons.c: controller button tables.
 */

#include "frontend.h"

/* ---- defined by the data blobs ------------------------------------------ */
extern u8 D_8007ABFC[];      /* pad button bit for each button slot */
extern u8 D_801BBE68[0x100]; /* remapped buttons for each combination */
extern u16 D_801BB480[7];

void func_8005E918(void);

#endif /* BUTTONS_H */
