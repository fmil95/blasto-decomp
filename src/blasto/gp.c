/*
 * gp.c: saving and restoring $gp for code entered from interrupt callbacks.
 * Built with -fno-delayed-branch (configure.py), like FRONTEND's gp.c.
 */

#include "gp.h"

#ifdef PLATFORM_PC
/* There is no $gp on PC: nothing to save or restore. */
void func_8007CC08(void)
{
}

void *func_8007CC18(void)
{
    return NULL;
}
#else
register void *gp asm("gp");
register void *sp asm("sp");

/* Restores the saved $gp. */
void func_8007CC08(void)
{
    gp = D_800CDE6C;
}

/* Saves $gp and returns $sp. */
void *func_8007CC18(void)
{
    D_800CDE6C = gp;
    return sp;
}
#endif
