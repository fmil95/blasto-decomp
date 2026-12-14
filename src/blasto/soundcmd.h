#ifndef SOUNDCMD_H
#define SOUNDCMD_H

/*
 * soundcmd.c: script commands that play sounds.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <libapi.h>
#include <libcd.h>
#include <kernel.h>
#include "scriptapi.h"

extern Hdr16 *D_800CDC64;

s32 func_80078480(s32 a, s32 b, void *c, s32 d, void *e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k, s32 l, s32 m);

typedef struct Node
{
    u8 unk0[0x1C];
    struct Node *next;
    u8 unk20[0x64 - 0x20];
    void *unk64;
} Node;

typedef struct Outer
{
    u8 unk0[0x48];
    Node *unk48;
    u8 unk4C[0x54 - 0x4C];
    Inner *unk54;
    u8 unk58[0x60 - 0x58];
    s32 frame;
    u8 unk64[0x90 - 0x64];
    s32 unk90;
    u8 unk94[0x122 - 0x94];
    s16 unk122;
    u8 unk124[0x15C - 0x124];
    s16 unk15C;
    s16 unk15E;
    u8 unk160[0x166 - 0x160];
    s16 unk166;
    u8 unk168[0x260 - 0x168];
    s32 unk260;
    u8 unk264[0x2E0 - 0x264];
    s32 unk2E0;
    s32 unk2E4;
    u8 unk2E8[0x480 - 0x2E8];
    s32 unk480;
    u8 unk484[0x4E2 - 0x484];
    s16 unk4E2;
} Outer;

extern Outer *D_800CDC9C;

void func_80073360(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

void func_80097F9C(void);

void func_80098ED4(s32 a, s32 b);

extern u8 D_800C498C[];

extern u8 D_800CD6F4;

void func_80099670(s32 a, Hdr16 *b);
extern char D_800CD764[];
extern char D_800CD76C[];
extern char D_800CD774[];
extern char D_800CD77C[];
extern char D_800CD784[];
extern char D_800CD78C[];
extern char D_800CD790[];
extern char D_800CD798[];
extern char D_800CD7A0[];
extern char D_800CD7A4[];
extern char D_800CD7AC[];
extern char D_800CD7B4[];
extern char D_800CD7BC[];
extern char D_800CD7C4[];
extern char D_800CD7CC[];
extern u8 D_800CD730[];
extern u8 D_800CD734[];
extern u8 D_800CD738[];
extern u8 D_800CD73C[];
extern u8 D_800CD740[];
extern u8 D_800CD748[];
extern u8 D_800CD74C[];
extern u8 D_800CD750[];
extern u8 D_800CD754[];
extern u8 D_800CD75C[];
extern u8 D_800C49DC[];
extern s32 D_800C49EC[];
extern u8 D_800C4A04[];
extern s32 D_800C4A14[];
extern u8 D_800C4A2C[];
extern u8 D_800C4A44[];
extern u8 D_800C4A68[];
extern u8 D_800C4A78[];
extern u8 D_800C4A90[];
extern void func_8009B3A0(void);

extern u8 D_800C4AA8[];

extern u8 D_800CD7D0[];
extern s32 D_800CD134;
extern u8 D_800CD7F4[];
extern u8 D_800CD7F8[];

extern s32 D_800CD12C;

s32 func_80099EA4(s32 arg);
extern u8 D_800C4AB4[];
extern u8 D_800C4AC4[];
extern u8 D_800CD7D4[];
extern u8 D_800CD7D8[];

extern u8 D_800C4AE0[];

extern u8 D_800CD7DC[];

extern u8 D_800CD7E0[];

extern u8 D_800CD7E4[];

extern void func_800789D4(s32 a, s32 b, void *c, s32 d, void *e, s32 f, s32 g, s32 h, s32 i);

extern u8 D_800C4B08[];

extern u8 D_800CD7EC[];

extern s32 D_800CD8BC;

extern s32 D_800CD8B8;

extern s32 D_800CD8C8;

extern s32 D_800CD8C4;

s32 func_8009A4B0(s32 a, s32 b);

extern s32 func_80078B90(s32 a, s32 *b, s32 c);

extern s16 D_800C4B7C[];

extern s32 func_80097FE0(void);

extern s16 D_800C4B88[];

s32 func_800991C0(void);
void func_800991F8(void);
s32 func_800995C4(void);
s32 func_80099640(void);
void func_80099DF8(void);
s32 func_80099F84(void);
s32 func_80099FAC(void);
s32 func_8009A0D0(void);
s32 func_8009A3B0(void);
s32 func_8009A430(void);
s32 func_8009B274(void);
void func_8009B2A8(void);
void func_8009B328(s32 i);

extern s32 D_800CD6C4;
extern u8 D_800C4974[];
extern u8 D_800C4968[];
extern u8 D_800C4980[];
extern u8 D_800CD6E8;
extern u8 D_800CD6E4;
extern u8 D_800CD6EC;
extern s32 D_800CD880;
extern s32 D_800CD87C;

void func_80078824(s32 a0, s32 a1, u8 *a2, s32 a3, u8 *a4, s32 a5, s32 a6);

#endif /* SOUNDCMD_H */
