/*
 * Movie (STR) playback.
 */

#include "frontend.h"
#include <libpress.h>

/* MDEC decoding state. */
typedef struct DecEnv
{
    /* 0x00 */ u_long *buf[2]; /* run-level buffers */
    /* 0x08 */ s8 index;
    /* 0x09 */ u8 unk9[0x34 - 0x9];
    /* 0x34 */ u_long *table;
} DecEnv;

u_long *func_80045100(DecEnv *env, u8 b);
s32 func_80044820(u8 a);
void func_80044720(void);
void func_80045434(void);
s16 func_80044BAC(u8 a);

/* ---- small .bss (COMMON) ------------------------------------------------ */
u8 D_80083AC4; /* frames dropped */
u8 D_80083AC8; /* playback enabled */
s16 D_80083ACC;
s32 D_80083AD0; /* VSync counter */

/* ---- .rodata (the movie files, used from the asm .data) ------------------- */
const char D_80035110[] = "\\LEVEL1\\MOVIES\\ENDINGN.STR;1";
const char D_80035130[] = "\\LEVEL1\\MOVIES\\ENDING.STR;1";
const char D_8003514C[] = "\\LEVEL1\\MOVIES\\BLASTINT.STR;1";
const char D_8003516C[] = "\\LEVEL1\\MOVIES\\BOSCINT.STR;1";
const char D_8003518C[] = "\\LEVEL1\\MOVIES\\EXIT.STR;1";
const char D_800351A8[] = "\\LEVEL1\\MOVIES\\INT.STR;1";

/* ---- .sdata ------------------------------------------------------------- */
u8 D_80083540 = 1;
s8 D_80083541 = 0; /* CD ready (-2: error) */
s16 D_80083542 = 0;
s16 D_80083544 = 0;
s16 D_80083546 = 0;
s16 D_80083548 = 0;
s16 D_8008354A = 0;
s16 D_8008354C = 0;
s16 D_8008354E = 0;
u8 D_80083550 = 0;
u8 D_80083551 = 0;
u8 D_80083552 = 0;
s16 D_80083554 = 320;
s16 D_80083556 = 240;
s16 D_80083558 = 1;
s32 D_8008355C = 1;
u8 D_80083560 = 0;
u8 D_80083561 = 1;
void (*D_80083564)(s32) = NULL;
s32 D_80083568 = 0;
u8 D_8008356C = 1;

/* Set the per-frame callback (called once with -1 now). */
void func_80044038(s32 n, void (*callback)(s32))
{
    D_80083568 = n;
    D_80083564 = callback;
    callback(-1);
}

void func_80044060(s32 a, s32 b, s32 c, s32 d)
{
    D_80083544 = a;
    D_80083546 = b;
    D_80083548 = c;
    D_8008354A = d;
}

/* Set the movie size. */
void func_80044078(s32 w, s32 h)
{
    D_80083554 = w;
    D_80083556 = h;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044088);

/* Play `movie` to the end. */
s32 func_80044370(Movie *movie)
{
    s32 result;

    if (!D_80083AC8)
    {
        return 0;
    }
    result = func_80044820(movie->unkE);
    func_80044720();
    if (D_80083542 & 0x10)
    {
        func_80045434();
    }
    SetDispMask(1);
    return result;
}

s16 func_800443DC(Movie *movie, s32 frames, u8 stop)
{
    if (stop)
    {
        D_80083542 |= 4;
        if (D_80083561)
        {
            return 1;
        }
    }
    if (func_80044BAC(movie->unkE) == 0)
    {
        if (D_80083542 & 0x10)
        {
            func_80045434();
        }
        func_80044720();
        if (movie->unk12 && !stop)
        {
            func_80044088(movie, frames);
            return D_80083ACC;
        }
        return -1;
    }
    return D_80083ACC;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800444AC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800445BC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044720);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044820);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044BAC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044D78);

/* VSync callback. */
void func_80044E28(void)
{
    D_80083AD0++;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044E40);

/* MDEC: decode the next frame's bitstream. */
void func_8004507C(DecEnv *env, u8 b)
{
    u_long *addr = func_80045100(env, b);

    if (addr == NULL)
    {
        D_80083AC4++;
        return;
    }
    env->index = env->index == 0;
    DecDCTvlc2(addr, env->buf[env->index], env->table);
    StFreeRing(addr);
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80045100);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_8004533C);

/* Wait for the CD and start streaming. */
#ifdef NON_MATCHING
/* The original reloads D_80083541 on every pass of the wait (it is set from
 * the CdSync callback, so it was probably declared volatile). */
s32 func_800453E0(void)
{
    s32 ok = 1;

    while (!D_80083541)
    {
    }
    if (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT) == 0)
    {
        ok = 0;
    }
    return ok;
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800453E0);
#endif

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80045434);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800454E0);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80045580);

/* CdSync callback. */
void func_800455FC(u8 status)
{
    if (status == CdlComplete)
    {
        CdSyncCallback(NULL);
        D_80083541 = 1;
    }
    else
    {
        D_80083541 = -2;
    }
}
