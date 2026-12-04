/*
 * Movie (STR) playback.
 */

#include "frontend.h"
#include <libpress.h>

/* The whole original frontend keeps the running script in $s7 (see draw.c),
 * so this TU must not allocate it either. */
typedef struct Script
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ s32 result;
} Script;

register Script *script asm("s7");

/* MDEC decoding state. */
typedef struct DecEnv
{
    /* 0x00 */ u_long *buf[2]; /* run-level buffers */
    /* 0x08 */ s8 index;
    /* 0x09 */ u8 unk9[0xC - 0x9];
    /* 0x0C */ u_long *unkC; /* sector decode block */
    /* 0x10 */ s16 unk10;
    /* 0x12 */ RECT rect[2]; /* where the two frames go in VRAM */
    /* 0x22 */ s8 rectIndex;
    /* 0x23 */ u8 unk23;
    /* 0x24 */ s16 x;
    /* 0x26 */ s16 y;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ u_long *unk2C; /* 64K scratch */
    /* 0x30 */ volatile u8 done;
    /* 0x31 */ u8 unk31[0x34 - 0x31];
    /* 0x34 */ u_long *table;
} DecEnv;

extern DecEnv D_80083FC0;
extern u_long *D_80083FC4; /* run-level decode buffer 1 */
extern u_long *D_80083FCC; /* run-level decode buffer 2 */
extern u_long *D_80083FF4; /* frame header block */
extern u8 D_80083FE2;      /* the decoded frame index */
extern s8 D_80083FC8;      /* which run-level buffer feeds DecDCTin */
extern u8 D_800835AC;      /* stream stalled (retry needed) */
extern s16 D_8008378C;     /* frames left */
extern s32 D_80083790;     /* quant pending */
extern s32 D_80083784;     /* decode error count */
extern s16 D_80083FD0;     /* block height */
extern s16 D_80083FE8;     /* slice height */
extern s16 D_80083FEA;     /* frame height in slices */
extern u_long *D_80083FEC; /* sector ring buffer */
extern u8 D_80083FF1;
extern RECT D_80083FE4; /* rect of the next decoded slice */
extern s32 D_801BB4E8;
extern RECT D_80083AAC;
u8 func_800453E0(void);
s32 func_80045580(s32 pos, CdlCB callback);
void func_800455FC(u8 status);

u_long *func_80045100(DecEnv *env, u8 b);
void func_80044E40(void);
void func_80044E28(void);
s32 func_80044820(u8 a);
void func_80044720(void);
void func_80045434(void);
s16 func_80044BAC(u8 a);
s32 func_80044D78(void (*decoded)(), u8 mode, void (*callback)());
void func_8004507C(DecEnv *env, u8 b);
s32 func_800444AC(DecEnv *env, u8 a1, u8 a2);
void func_800445BC(DecEnv *env, u16 dx, u16 dy, u8 mode);
s32 func_800454E0(s32 pos);

/* ---- small .bss (COMMON) ------------------------------------------------ */
u8 D_80083AC4; /* frames dropped */
u8 D_80083AC8; /* playback enabled */
s16 D_80083ACC;
s32 D_80083AD0; /* VSync counter */
u32 D_80083AA8; /* frames read */
u32 D_80083AB4; /* frame count limit */
u16 D_80083AC0; /* frame count of the movie */
s32 D_80083AB8; /* movie size in sectors */
s32 D_80083ABC; /* movie end position */
s32 D_80083AD4; /* decode block base size */
s16 D_80083AD8; /* sectors per block */
u8 D_800835AC;  /* stream stalled (retry needed) */

/* ---- .rodata (the movie files, referenced from .data) -------------------- */
const char D_80035110[] = "\\LEVEL1\\MOVIES\\ENDINGN.STR;1";
const char D_80035130[] = "\\LEVEL1\\MOVIES\\ENDING.STR;1";
const char D_8003514C[] = "\\LEVEL1\\MOVIES\\BLASTINT.STR;1";
const char D_8003516C[] = "\\LEVEL1\\MOVIES\\BOSCINT.STR;1";
const char D_8003518C[] = "\\LEVEL1\\MOVIES\\EXIT.STR;1";
const char D_800351A8[] = "\\LEVEL1\\MOVIES\\INT.STR;1";

/* ---- .sdata ------------------------------------------------------------- */
volatile u8 D_80083540 = 1; /* frame ready (set by the MDEC callback) */
/* Written from the CdSync callback (interrupt), so every wait re-reads it. */
volatile s8 D_80083541 = 0; /* CD ready (-2: error) */
s16 D_80083542 = 0;
s16 D_80083544 = 0;
s16 D_80083546 = 0;
s16 D_80083548 = 0;
s16 D_8008354A = 0;
u16 D_8008354C = 0;
u16 D_8008354E = 0;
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

/* Start movie playback: retry CdSearchFile up to 3 times, seek, then start
 * the MDEC stream. */
void func_80044088(Movie *movie, s32 name) /* name: the STR file name (char *) */
{
    CdlFILE file;
    Movie local;
    s16 tries;
    u8 isLocal;
    s32 hasName;
    u16 flags;
    u8 mode;
    s32 pos;
    s32 sectors;

    isLocal = 0;
    D_80083541 = 1;
    hasName = name != 0;
    D_80083542 = 0;
    if (movie == NULL)
    {
        if (!(u8)hasName)
        {
            goto open;
        }
        movie = &local;
        isLocal = 1;
    }
    if ((u8)hasName)
    {
        for (tries = 0; tries < 3; tries++)
        {
            if (CdSearchFile(&file, (char *)name) != NULL)
            {
                D_80083AC8 = 1;
                break;
            }
            func_8003D13C();
            CdControlB(CdlStop, NULL, NULL);
            CdReadyCallback(NULL);
            CdReadCallback(NULL);
            CdSyncCallback(NULL);
            VSync(0);
        }
        if (tries >= 3)
        {
            func_8003D13C();
            D_80083AC8 = 0;
            return;
        }
        movie->pos = CdPosToInt(&file.pos);
        /* XA-style 2336-byte sectors if the size fits them exactly */
        if (file.size == file.size / 2336 * 2336)
        {
            movie->sectors = file.size / 2336;
        }
        else
        {
            movie->sectors = (file.size + 2047) / 2048;
        }
    }
open:
    if (!func_800454E0(movie->pos))
    {
        D_80083AC8 = 0;
        return;
    }
    flags = D_80083542;
    D_8008355C = 1;
    D_80083542 = flags | 0x80;
    pos = movie->pos;
    sectors = movie->sectors;
    D_80083AB4 = pos;
    D_80083AB8 = sectors;
    D_80083ABC = pos + sectors;
    D_80083AC0 = movie->frames;
    mode = 1;
    if (!isLocal)
    {
        if (movie->unkF)
        {
            D_80083542 |= 8;
        }
        if (movie->unk13)
        {
            D_80083542 |= 0x100;
        }
        if (movie->unk10)
        {
            D_80083542 |= 0x20;
        }
        if (movie->unk11)
        {
            D_80083542 |= 0x10;
        }
        D_8008354C = movie->x;
        D_8008354E = movie->y;
        mode = movie->unkE;
    }
    else
    {
        D_80083542 |= 8;
        D_8008354C = 0;
        D_8008354E = 0;
        movie->unk13 = 1;
        D_80083542 |= 0x100;
    }
    D_80083AC4 = 0;
    if (!(u8)func_800444AC(&D_80083FC0, mode, movie->unk13))
    {
        CdSyncCallback(NULL);
        func_80044720();
        D_80083AC8 = 0;
        return;
    }
    func_800445BC(&D_80083FC0, D_8008354C, D_8008354E, mode);
    D_80083540 = 1;
    D_80083561 = 0;
    D_80083AD0 = 0;
    D_80083568 = 0;
    D_80083564 = NULL;
}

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

/* Allocate the decode buffers for a stream (DecEnv setup: ring and table
 * allocations, sizes from the mode flags, DecDCTvlcBuild). */
s32 func_800444AC(DecEnv *env, u8 a1, u8 a2)
{
    s32 t;
    u_long *tbl;

    env->buf[0] = func_8003DAC8(0xF000, 0, 1);
    if (env->buf[0] == NULL)
    {
        return 0;
    }
    env->buf[1] = func_8003DAC8(0xF000, 0, 1);
    if (env->buf[1] == NULL)
    {
        return 0;
    }
    D_80083AD8 = (a2 & 0xFF) != 0 ? 2 : 0x10;
    if ((a1 & 0xFF) != 0)
    {
        t = 0x180;
    }
    else
    {
        t = 0x100;
    }
    env->unkC = func_8003DAC8((D_80083AD4 = t << 1) * D_80083AD8, 0, 1);
    if (env->unkC == NULL)
    {
        return 0;
    }
    env->unk2C = func_8003DAC8(0x10000, 0, 1);
    if (env->unk2C == NULL)
    {
        return 0;
    }
    env->table = func_8003DAC8(0x11000, 0, 1);
    if (env->table == NULL)
    {
        return 0;
    }
    env->index = 0;
    env->unk10 = 0;
    env->done = 0;
    tbl = env->table;
    DecDCTvlcBuild((u_short *)tbl);
    return 1;
}

/* Set the decode-frame rectangles for the next frame: the double-buffered
 * display areas when the two movie rects coincide, otherwise the movie rects
 * moved by (dx, dy), x scaled by 3/2 in 24-bit mode. */
void func_800445BC(DecEnv *env, u16 dx, u16 dy, u8 mode)
{
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    s16 *pos;

    if (D_80083544 == D_80083548 && D_80083546 == D_8008354A)
    {
        x0 = D_801BED20[D_80083744].disp.x;
        y0 = D_801BED20[D_80083744].disp.y;
        x1 = D_801BED20[D_80083744 ^ 1].disp.x;
        y1 = D_801BED20[D_80083744 ^ 1].disp.y;
        env->rectIndex = 0;
    }
    else
    {
        if (mode)
        {
            x0 = (D_80083544 + dx) * 3 >> 1;
        }
        else
        {
            x0 = D_80083544 + dx;
        }
        y0 = D_80083546 + dy;
        if (mode)
        {
            x1 = (D_80083548 + dx) * 3 >> 1;
        }
        else
        {
            x1 = D_80083548 + dx;
        }
        y1 = D_8008354A + dy;
        env->rectIndex = D_80083744;
    }
    pos = &env->x;
    env->rect[0].x = x0;
    env->rect[0].y = y0;
    env->rect[1].x = x1;
    env->rect[1].y = y1;
    env->unk28 = mode ? 24 : 16;
    env->unk31[0] = mode;
    if (env->rectIndex)
    {
        pos[0] = x1;
        pos[1] = y1;
    }
    else
    {
        pos[0] = x0;
        pos[1] = y0;
    }
}

/* Stop the movie stream: cancel the CD command, release the ring and free
 * the decode buffers. */
void func_80044720(void)
{
    if (D_80083561)
    {
        return;
    }
    CdControl(CdlPause, NULL, NULL);
    DecDCToutCallback(NULL);
    StUnSetRing();
    func_8003DB38(D_80083FC0.table);
    func_8003DB38(D_80083FEC);
    func_8003DB38(D_80083FCC);
    func_8003DB38(D_80083FC4);
    func_8003DB38(D_80083FC0.buf[0]);
    CdSync(0, NULL);
    D_80083561 = 1;
    D_80083540 = 1;
    if ((D_80083542 & 0x110) == 0x100)
    {
        D_80083744 = D_80083744 == 0 ? (s8)(D_80083FC0.rectIndex ^ 1) : (s8)D_80083FE2;
    }
}

/* Restart the MDEC stream with the func_80044E40 decoding callback, then run
 * the movie main loop (decode packets, feed the MDEC, pause handling, one
 * frame, DISPENV update). */
extern DISPENV D_800840B0[2]; /* the movie display environments */
void func_80046D20(s32 vol);
void func_8004533C(DecEnv *env);

s32 func_80044820(u8 arg)
{
    u8 mode;
    u16 dy;
    s32 result;
    s32 step;
    s32 count;
    u16 dx;
    u8 other;
    DISPENV *disp;

    count = 18;
    step = 0;
    result = 1;
    mode = arg;
    D_80083542 |= 1;
    if (!(u8)func_80044D78(func_80044E40, mode, NULL))
    {
        return 0;
    }
    func_8004507C(&D_80083FC0, mode);
    dy = D_8008354E;
    dx = D_8008354C;
    D_80083542 &= ~2;
    do
    {
        func_80053FD8();
        DecDCTin(D_80083FC0.buf[D_80083FC0.index], mode ? 3 : 2);
        DecDCTout((u_long *)((u8 *)D_80083FC0.unkC + D_80083AD4 * D_80083FC0.unk10),
                  ((D_80083FC0.unk28 << 4) * ((D_80083FC0.unk2A - 1) / 16 + 1)) >> 1);
        if (!(D_80083542 & 2))
        {
            func_8004507C(&D_80083FC0, mode);
        }
        else
        {
            D_80083542 |= 4;
        }
        if (D_80083542 & 4)
        {
            DrawSync(0);
            break;
        }
        if ((func_80053888(0, 0x40) || func_80053888(0, 0x800)) && (D_80083542 & 8) && step == 0)
        {
            step = -1;
            func_80046D20(15);
            if (func_80053888(0, 0x800))
            {
                result = 0;
            }
        }
        func_8004533C(&D_80083FC0);
        VSync(0);
        count += step;
        func_80047E94();
        other = D_80083FC0.rectIndex == 0;
        disp = &D_800840B0[other];
        SetDefDispEnv(disp, D_80083FC0.rect[other].x - (mode ? dx * 3 >> 1 : dx), D_80083FC0.rect[other].y - dy,
                      mode ? D_80083554 * 3 >> 1 : D_80083554, D_80083556);
        if (mode)
        {
            D_800840B0[other].disp.w = D_800840B0[other].disp.w * 2 / 3;
            D_800840B0[other].isrgb24 = mode;
        }
        PutDispEnv(&D_800840B0[other]);
        SetDispMask(1);
        if (D_80083AC4 >= 4)
        {
            func_8003D13C();
            D_80083542 |= 4;
        }
        func_800527D0();
    } while (count != 0);
    DrawSync(0);
    func_80047E94();
    /* mode >> 8 is always 0 */
    return result | (mode & (mode >> 8));
}

/* Feed the next decoded packet: restart the stream if it stalled, run the
 * VLC decode, queue the data into the MDEC and schedule the next DecDCTout
 * slice. */
s16 func_80044BAC(u8 mode)
{
    RECT unused;

    if (D_8008356C)
    {
        D_80083542 = (D_80083542 | 1) & ~2;
        if ((u8)func_80044D78(func_80044E40, mode, func_80044E28) == 0)
        {
            D_8008356C = 1;
            return -1;
        }
        D_8008356C = 0;
        D_80083ACC = (s8)D_80083FE2;
    }
    if (D_80083AD0 > 0)
    {
        GetRCnt(RCntCNT1);
        D_80083540 = 0;
        D_80083ACC = D_80083FC0.rectIndex;
        func_8004507C(&D_80083FC0, mode);
        DecDCTin(D_80083FC0.buf[D_80083FC0.index], mode ? 3 : 2);
        DecDCTout((u_long *)((u8 *)D_80083FCC + D_80083AD4 * D_80083FD0),
                  ((D_80083FE8 << 4) * ((D_80083FEA - 1) / 16 + 1)) >> 1);
        GetRCnt(RCntCNT1);
        func_8003D13C();
    }
    if ((D_80083542 & 4) || ((D_80083542 & 0x40) && D_80083AD0 == 0))
    {
        D_8008356C = 1;
        return 0;
    }
    if (D_80083AC4 >= 4)
    {
        func_8003D13C();
        D_8008356C = 1;
        return 0;
    }
    return 1;
}

/* Set up MDEC and start streaming (five tries). */
s32 func_80044D78(void (*decoded)(), u8 mode, void (*callback)())
{
    u8 tries = 5;

    DecDCTReset(0);
    DecDCToutCallback(decoded);
    StSetRing(D_80083FEC, 32);
    StSetStream(mode, D_80083558, -1, callback, NULL);
    do
    {
        if (func_800453E0())
        {
            return 1;
        }
        VSync(0);
    } while (--tries);
    return 0;
}

/* VSync callback. */
void func_80044E28(void)
{
    D_80083AD0++;
}

/* MDEC output callback: advance the slice rect, LoadImage the decoded slice
 * and kick DecDCTout for the next one. */
void func_80044E40(void)
{
    u8 n;
    s16 next;
    s32 idx;
    s32 other;
    RECT *rect;
    DecEnv *env;
    RECT tmp;

    if (D_80083FF1 && D_801BB4E8)
    {
        StCdInterrupt();
        D_801BB4E8 = 0;
    }
    n = D_80083FD0;
    next = (n + 1) % D_80083AD8;
    env = &D_80083FC0;
    idx = (s8)D_80083FE2;
    D_80083AAC = D_80083FE4;
    rect = &env->rect[idx];
    D_80083FE4.y += 16;
    env->unk10 = next;
    if (D_80083FE4.y >= rect->y + rect->h)
    {
        D_80083FE4.y = rect->y;
        D_80083FE4.x += D_80083FE8;
    }
    if (D_80083FE4.x < rect->x + rect->w)
    {
        DecDCTout((u_long *)((u8 *)D_80083FCC + D_80083AD4 * next),
                  ((D_80083FE8 << 4) * ((D_80083FEA - 1) / 16 + 1)) >> 1);
    }
    else
    {
        other = idx == 0;
        rect = &env->rect[other];
        D_80083540 = 1;
        D_80083FC0.done = 1;
        D_80083FC0.rectIndex = other;
        D_80083FE4.x = rect->x;
        D_80083542 |= 1;
        D_80083FE4.y = rect->y;
        env->unk10 = 0;
    }
    LoadImage(&D_80083AAC, (u_long *)((u8 *)env->unkC + n * D_80083AD4));
}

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
    DecDCTvlc2(addr, env->buf[env->index], (u_short *)env->table);
    StFreeRing(addr);
}

/* Get the next STR packet: StGetNext with a 0x7FFFFF timeout, parse the
 * frame header, swap the display rectangles on overrun and hand the data to
 * the MDEC. */
u_long *func_80045100(DecEnv *env, u8 mode)
{
    RECT unused[2];
    u_long *addr;
    StHEADER *header;
    s32 timeout;
    u16 width;
    u16 height;
    s16 w;

    timeout = 0x800000;
    if (D_80083542 & 0x80)
    {
        D_80083AA8 = 0;
    }
    if (!(D_80083542 & 0x40))
    {
        while (StGetNext(&addr, (u_long **)&header))
        {
            if (--timeout == 0)
            {
                if (D_80083AA8 > D_80083AB4)
                {
                    D_80083542 |= 6;
                }
                func_8003D13C();
                return NULL;
            }
        }
    }
    else if (StGetNext(&addr, (u_long **)&header))
    {
        D_80083542 |= 6;
        return NULL;
    }
    D_80083AD0--;
    width = header->width;
    height = header->height;
    if (D_80083542 & 0x80)
    {
        /* Center the movie on the first frame. */
        if ((D_80083542 & 0x20) && D_8008354C == 0 && D_8008354E == 0)
        {
            D_8008354C = (D_80083554 - width) >> 1;
            D_8008354E = (D_80083556 - height) >> 1;
            if (D_8008354C != 0 || D_8008354E != 0)
            {
                func_800445BC(env, D_8008354C, D_8008354E, mode);
            }
        }
        D_80083542 &= ~0x80;
    }
    if (header->frameCount < D_8008355C || header->frameCount >= D_80083AC0)
    {
        D_80083542 |= 6;
    }
    D_8008355C = header->frameCount;
    if (mode)
    {
        env->rect[1].w = width * 3 >> 1;
    }
    else
    {
        env->rect[1].w = width;
    }
    w = env->rect[1].w;
    env->rect[1].h = height;
    env->rect[0].h = height;
    env->unk2A = 16;
    env->rect[1].w = w;
    env->rect[0].w = w;
    if (D_80083564 != NULL && D_80083568 == header->frameCount)
    {
        D_80083564(D_80083568);
    }
    return addr;
}

/* Wait for the frame being decoded (if it takes too long, give up on it and
 * swap the display rectangles). */
void func_8004533C(DecEnv *env)
{
    s32 timeout;

    timeout = 0x800000;
    if (env->done == 0)
    {
        do
        {
            timeout--;
            if (timeout == 0)
            {
                env->rectIndex = (env->rectIndex == 0);
                env->x = env->rect[env->rectIndex].x;
                env->y = env->rect[env->rectIndex].y;
            }
            func_800527D0();
        } while (env->done == 0);
    }
    env->done = 0;
}

/* Wait for the CD and start streaming. */
u8 func_800453E0(void)
{
    u8 ok = 1;

    while (!D_80083541)
    {
    }
    if (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT) == 0)
    {
        ok = 0;
    }
    return ok;
}

/* Clear both frame rectangles. */
void func_80045434(void)
{
    RECT rect;

    rect = D_80083FC0.rect[0];
    ClearImage(&rect, D_80083550, D_80083551, D_80083552);
    DrawSync(0);
    rect = D_80083FC0.rect[1];
    ClearImage(&rect, D_80083550, D_80083551, D_80083552);
    DrawSync(0);
}

/* Seek to `pos`, retrying until it works. */
s32 func_800454E0(s32 pos)
{
    s8 retry = 1;

    D_80083541 = 0;
    do
    {
        switch (func_80045580(pos, (CdlCB)func_800455FC))
        {
            case -5:
                break;
            case -2:
                CdSyncCallback(NULL);
                break;
            case 2:
                retry = 0;
                break;
        }
    } while (retry);
    return 1;
}

/* Start seeking to sector `pos`; `callback` is called when done. */
s32 func_80045580(s32 pos, CdlCB callback)
{
    CdlLOC loc;
    u_char param[4];

    CdIntToPos(pos, &loc);
    param[0] = CdlModeSpeed;
    if (!CdControl(CdlSetmode, param, 0))
    {
        return -5;
    }
    CdSyncCallback(callback);
    if (!CdControl(CdlSeekL, (u_char *)&loc, 0))
    {
        return -2;
    }
    return 2;
}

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
