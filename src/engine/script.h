#ifndef SCRIPT_H
#define SCRIPT_H

/*
 * The script interpreter's state. The dispatcher (in the game) keeps the
 * running script in $s7, and the whole original front end leaves that
 * register alone: a file that includes this header gets the global register
 * variable below, so the compiler does not allocate $s7 either. Only include
 * it in files that need that (it changes register allocation).
 */

#include "common.h"

/* The script being executed. Only read, never saved. */
typedef struct Script
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ s32 result;
} Script;

#ifdef PLATFORM_PC
/* No global register variables on PC: an ordinary global instead. */
extern Script *script;
#else
register Script *script asm("s7");
#endif

/* Script call arguments, kept in the scratchpad. */
typedef struct ScriptArg
{
    /* 0x00 */ s32 type; /* 2: short */
    /* 0x04 */ void *ptr;
    /* 0x08 */ s32 value;
    /* 0x0C */ u8 unkC[0x1C - 0xC];
} ScriptArg; /* size 0x1C */

#define ARGS   ((ScriptArg *)SCRATCHPAD_ADDR(0x0))
#define ARG(i) (ARGS[i].value)

#endif /* SCRIPT_H */
