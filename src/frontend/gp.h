#ifndef GP_H
#define GP_H

/*
 * gp.c: saving and restoring $gp for code entered from interrupt callbacks.
 */

#include "frontend.h"

extern void *D_80083CF8; /* the saved $gp */

void func_8005E8F4(void);
void *func_8005E904(void);

#endif /* GP_H */
