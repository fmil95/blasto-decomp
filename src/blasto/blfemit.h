#ifndef BLFEMIT_H
#define BLFEMIT_H

/*
 * blfemit.c, blfemit2.c: drawing the faces of the models that are cut at a height.
 */

#include <inline_c.h>

#include "blasto.h"
#include "scriptapi.h"
#include "world.h"

extern u_long *D_800CDCC4; /* the ordering table of this frame */
extern MATRIX D_800C14AC;
extern s32 D_800CDD8C; /* how far away the fading starts */

/* The ordering table's entry for a depth. */
#ifdef PLATFORM_PC
#define OT_ENTRY(depth) ((u_long *)((u32)D_800CDCC4 + OT_SLOT((depth) << 1)))
#else
#define OT_ENTRY(depth) (D_800CDCC4 + ((depth) >> 1 & 2047))
#endif

#define SCREEN_DEPTH    (*(s32 *)getScratchAddr(1)) /* the mean of its corners' depths, for the ordering table */
#define TURN            (*(s32 *)getScratchAddr(2)) /* over 0: its front is seen */
#define CORNER_DEPTH(n) (*(s32 *)getScratchAddr((4 + (n))))
#define AWAY            (*(s32 *)getScratchAddr(7))  /* how much farther it is than where fading starts */
#define FOG_WORD        (*(s32 *)getScratchAddr(11)) /* D_800CDEA4: func_8006B7A0 copies it there */
#define CORNER_FADE(n, amount)                                                                                         \
    amount = (CORNER_DEPTH(n) - distance) * 4;                                                                         \
    if (amount >= 4096)                                                                                                \
        amount = 4095;                                                                                                 \
    if (amount < 0)                                                                                                    \
        amount = 0;
#define FADE_CORNERS(primitive, face, amount, first, second, third)                                                    \
    {                                                                                                                  \
        s32 fog;                                                                                                       \
        gte_ldrgb(first);                                                                                              \
        CORNER_FADE(0, amount)                                                                                         \
        if (!(face->colours[0].cd & 2))                                                                                \
        {                                                                                                              \
            fog = FOG_WORD;                                                                                            \
            gte_SetFarColor(fog & 0xFF, fog >> 8 & 0xFF, fog >> 16 & 0xFF);                                            \
        }                                                                                                              \
        else                                                                                                           \
            gte_SetFarColor(0, 0, 0);                                                                                  \
        gte_lddp(amount);                                                                                              \
        gte_dpcs();                                                                                                    \
        CORNER_FADE(1, amount)                                                                                         \
        gte_strgb(&primitive->r0);                                                                                     \
        gte_ldrgb(second);                                                                                             \
        gte_lddp(amount);                                                                                              \
        gte_dpcs();                                                                                                    \
        CORNER_FADE(2, amount)                                                                                         \
        gte_strgb(&primitive->r1);                                                                                     \
        gte_ldrgb(third);                                                                                              \
        gte_lddp(amount);                                                                                              \
        gte_dpcs();                                                                                                    \
        gte_strgb(&primitive->r2);                                                                                     \
    }
#define FADE_COLOURS(primitive, face, amount)                                                                          \
    FADE_CORNERS(primitive, face, amount, &face->colours[0], &face->colours[1], &face->colours[2])
#define FADE_OWN_COLOURS(primitive, face, amount)                                                                      \
    FADE_CORNERS(primitive, face, amount, &primitive->r0, &primitive->r1, &primitive->r2)

#endif
