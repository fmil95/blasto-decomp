#ifndef COMMON_H
#define COMMON_H

#include "include_asm.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#ifndef NULL
#define NULL 0
#endif

/* The 1 KB scratchpad (fast on-chip RAM at 0x1F800000). The PC port keeps
 * it in an ordinary buffer of the platform layer. */
#ifdef PLATFORM_PC
extern __declspec(dllimport) u8 psx_scratchpad[0x400];
#define SCRATCHPAD_ADDR(off) ((u32)psx_scratchpad + (off))
#else
#define SCRATCHPAD_ADDR(off) (0x1F800000 + (off))
#endif

/* An actor's model name (model + 0x1C). Some actors have no model; the PS1 then
 * read low RAM, which never holds a name, so the PC port gives them none. */
#ifdef PLATFORM_PC
#define MODEL_NAME(model) ((model) != NULL ? (char *)(model) + 0x1C : (char *)"")
#else
#define MODEL_NAME(model) ((char *)(model) + 0x1C)
#endif

#endif /* COMMON_H */
