#ifndef SCRIPTAPI_H
#define SCRIPTAPI_H

/*
 * The script interpreter state seen by the script commands. The running
 * script lives in $s7: a file that includes this header gets a global
 * register variable, so the compiler does not allocate $s7 either (only
 * include it where the original code did, it changes register allocation).
 */

#include "blasto.h"

typedef struct ScriptEntry
{
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
} ScriptEntry; /* size 0x14 */

typedef struct ScriptData
{
    /* 0x00 */ u8 unk0[0x8];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC[0x1C - 0xC];
    /* 0x1C */ ScriptEntry *entries;
} ScriptData;

typedef struct Script Script;

struct Script
{
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ Script *parent;
    /* 0x14 */ u8 unk14[0x1C - 0x14];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20[0x24 - 0x20];
    /* 0x24 */ ScriptData *data;
    /* 0x28 */ s32 index;
    /* 0x2C */ u8 unk2C[0x30 - 0x2C];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ u8 unk32[0x34 - 0x32];
    /* 0x34 */ u8 *unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 result;
    /* 0x44 */ u8 *unk44;
    /* 0x48 */ u32 flags;
};

typedef struct ScriptFlagBits
{
    s32 b0 : 1;
    s32 b1 : 1;
    s32 rest : 30;
} ScriptFlagBits;

#ifdef PLATFORM_PC
/* No global register variables on PC: an ordinary global instead. */
extern Script *script;
#else
register Script *script asm("s7");
#endif

typedef struct ScriptArg
{
    /* 0x00 */ s32 type;
    /* 0x04 */ void *ptr;
    /* 0x08 */ s32 value;
    /* 0x0C */ u8 unkC[0x1C - 0xC];
} ScriptArg; /* size 0x1C */

#define SCRIPT_ARGS   ((ScriptArg *)SCRATCHPAD_ADDR(0))
#define SCRIPT_ARG(i) (SCRIPT_ARGS[i].value)
#define ARGS          SCRIPT_ARGS
#define ARG(i)        SCRIPT_ARG(i)

/* Store an output value through the pointer argument (short or word). */
#define SCRIPT_OUT(v)                                                                                                  \
    do                                                                                                                 \
    {                                                                                                                  \
        if (*(s32 *)SCRATCHPAD_ADDR(0) == 2)                                                                                   \
        {                                                                                                              \
            **(s16 **)SCRATCHPAD_ADDR(0x4) = (v);                                                                                \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            **(s32 **)SCRATCHPAD_ADDR(0x4) = (v);                                                                                \
        }                                                                                                              \
    } while (0)

#endif /* SCRIPTAPI_H */
