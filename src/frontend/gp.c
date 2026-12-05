/*
 * gp.c: saving and restoring $gp for code entered from interrupt callbacks.
 */

#include "gp.h"

register void *gp asm("gp");
register void *sp asm("sp");

/* Restores the saved $gp. */
void func_8005E8F4(void)
{
    gp = D_80083CF8;
}

/* Saves $gp and returns $sp. */
void *func_8005E904(void)
{
    D_80083CF8 = gp;
    return sp;
}
