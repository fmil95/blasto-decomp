#ifndef GP_H
#define GP_H

/*
 * gp.c: saving and restoring $gp for code entered from interrupt callbacks.
 */

#include "blasto.h"

extern void *D_800CDE6C; /* the saved $gp */

void func_8007CC08(void);
void *func_8007CC18(void);

#endif /* GP_H */
