#ifndef ANIM_H
#define ANIM_H

/*
 * anim.c: animation data loading and playback.
 */

#include "blasto.h"
#include "scriptapi.h"

extern const char D_80035660[];

extern const char D_8003566C[];

extern s32 D_801F413C[][4];

s32 func_8007A04C(s32 *, s32, char *, s32, s32, s32);

extern char D_800CD1C8[], D_800CD1D0[], D_800CD1D4[], D_800CD1DC[], D_800CD1E4[], D_800CD1EC[], D_800CD1F4[],
    D_800CD1FC[], D_800CD204[];

s32 *func_80050E50(char *);

s32 func_80098AA8(char *);

s32 func_8008B8B8(s32);

extern u8 D_800C1CC4[];

extern u8 D_800C1CD4[];

extern char D_800CD20C[];

extern char D_800CD210[];

s32 func_80050BAC(char *, s32, s32, s32);

void func_80051B88(s32, s32, s32, void (*)(s32, s32 *), s32, s32 *, s32, s32, s32, char *, s32, s32, s32);

extern u8 D_801F4130[];

extern char D_800CD1BC[];

s32 *func_80050D18(char *, s32);

s32 func_8007A73C(char *);

void func_800516DC(s32);

s32 func_8007B1D4(s32 *, s32, s32, s32, s32, s32);

extern s16 D_801F28E4[];

extern s16 D_801F28E6[];

extern s16 D_800C1CE8[];

extern s16 D_800C1CEA[];

extern s16 D_800C1CEC[];

extern s16 D_800C1CF0[];

extern s16 D_800C1CFA[];

extern s16 D_800C1CF2[];

extern s16 D_800C1CF4[];

#define SLOT_S16(sym, c) (*(s16 *)((u8 *)(sym) + (c)[0xB4 / 4] * 100))

extern u8 D_800C1CB8[];

extern u8 D_800C1CBC[];

extern u8 D_800C1CC0[];

extern u8 D_801F8AD8[];

void func_8009B3A0(void);

typedef struct
{
    s32 a;
    s32 b;
    s32 c;
} Entry;

extern s32 D_801F4138[][4];

s32 func_8007B818(char *);

typedef struct
{
    u8 pad0[0x54];
    s32 *p54;
    u8 pad58[8];
    s32 f60;
    u8 pad1a[0x90 - 0x64];
    s32 f90;
    u8 pad1b[0x23C - 0x94];
    s32 f23C;
} Ctx;

extern Ctx *D_800CDC9C;

extern u8 D_801F4134[];

s32 func_8007A3B4(s32, s32);

typedef struct
{
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    s16 v;
    s16 a;
    s16 b;
    s16 c;
    u8 d;
    u8 flag;
    u8 pad0[2];
    s16 e;
    u16 f;
    u32 g;
    u8 pad[72];
} Slot;

extern Slot D_800C1CF8[];

s32 func_8007B098(s32 *, s32, s32, s32, s32, s32);

void func_8007B478();

extern u8 D_800C3BF0[];

s32 func_80079934();

s32 func_80079974();

extern s32 *D_800CDC64;

void func_80079C70(s32 a, char *b, char *c, s32 *d);
void func_80079D44(void);
void func_80079EFC(s32 a, s32 *b);
void func_80079F20(s32 a, s32 b, s32 c, s32 d, s32 *e, s32 f);
s32 func_8007A008(void);
s32 func_8007A228(s32 *a);
s32 func_8007A334(s32 i, s32 v);
s32 func_8007A350(s32 i);
s32 func_8007A368(s32 i);
s32 func_8007A390(s32 i);
void func_8007A5E0(s32 *a);
void func_8007A734(void);
void func_8007A814(s32 *a, s32 b);
void func_8007A838(s32 *a, s32 b);
void func_8007A85C(s32 *a, s32 b);
void func_8007A880(s32 *a, s32 b);
s32 func_8007A8A4(s32 *a, s32 b);
s32 func_8007A98C(s32 *a, s32 b);
s32 func_8007AA64(s32 *a, s32 c, s32 d);
void func_8007AB54(s32 *a, s32 b, s32 c, s32 d);
void func_8007AC6C(s32 *a, s32 b, s32 c, s32 d);
s32 func_8007AD84(s32 *a, s32 b);
s32 func_8007AE04(s32 *a, s32 b);
void func_8007AE74(s32 *a, s32 b, s32 c, s32 d);
void func_8007AEEC(s32 *a, s32 b, s32 c, s32 d);
s32 func_8007AF68(s32 *a, s32 lo, s32 hi, s32 c);
s32 func_8007B000(s32 *a, s32 lo, s32 hi, s32 c);
s32 func_8007B2E8(void);
s32 func_8007B388(s32 *a);
s32 func_8007B3B8(s32 *a);
s32 func_8007B3E8(s32 *a, s32 b);
s32 func_8007B40C(s32 *a, s32 b);
s32 func_8007B430(s32 *a REG_ARG_NEXT(s32 b));
s32 func_8007B454(s32 *a, s32 b);
s32 func_8007B9D4(void);
s32 func_8007B9F8(void);
s32 func_8007BA30(void);
s32 func_8007BA74(void);
s32 func_8007BAB8(void);
s32 func_8007BAFC(void);
s32 func_8007BB40(void);
s32 func_8007BB84(void);
s32 func_8007BBC8(void);
s32 func_8007BC30(void);
s32 func_8007BC74(void);
s32 func_8007BCB8(void);
s32 func_8007BCFC(void);
s32 func_8007BD40(void);
s32 func_8007BDF8(void);
s32 func_8007BE5C(s32 *a);
s32 func_8007BEA0(void);
s32 func_8007C130(void);
s32 func_8007C16C(void);
s32 func_8007C210(void);
s32 func_8007C2B4(void);
s32 func_8007C2F8(s32 *a, s32 b);
s32 func_8007C378(s32 *a, s32 b);
s32 func_8007C3F8(s32 *a, s32 b);
s32 func_8007C478(s32 *a, s32 b);
s32 func_8007C4F8(void);
s32 func_8007C52C(void);
s32 func_8007C560(void);
s32 func_8007C594(void);
s32 func_8007C5C8(void);
void func_8007C630(s32 *a, s32 v);
s32 func_8007C644(void);
s32 func_8007C664(s32 *a);
s32 func_8007C678(s32 *a);
s32 func_8007C6BC(void);
s32 func_8007C6E8(void);
s32 func_8007C6F0(void);
s32 func_8007C6F8(void);
s32 func_8007C700(void);
s32 func_8007CA34(void);
s32 func_8007CA90(void);
s32 func_8007CAF4(void);
s32 func_8007CB48(void);
void func_8007CB94(void);
u8 func_8007CBE4(s32 a);

extern s32 D_801F4168;
extern u8 D_801F3958[];
extern const char D_8003569C[];
extern void func_8009BEA4(char *msg);
typedef struct Row
{
    /* 0x00 */ s16 v[50];
} Row;

extern Row D_800C1CD8[];

typedef struct AnimObj
{
    u8 pad0[0x2B8];
    s32 key;
    s32 pad2BC;
    s32 cur;
    s32 loop;
    s32 frame;
    u8 pad2CC[0x384 - 0x2CC];
    s16 time;
} AnimObj;

typedef struct AnimSetSub
{
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} AnimSetSub;

typedef struct AnimSet
{
    char name[0x10];
    AnimSetSub sub[2];
    u8 pad30[8];
    s16 f38;
    s16 f3A;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    u8 pad4C[4];
    s16 f50;
    s16 f52;
    s16 f54;
    s16 f56;
#ifdef PLATFORM_PC
    /* One word, as GCC lays it out: MSVC would start a u32 bit-field after
     * the bytes in a new word and make the struct 0x68 bytes. */
    u32 f58 : 8;
    u32 f59 : 8;
#else
    u8 f58;
    u8 f59;
#endif
    u32 f5A : 11;
    u32 f5B : 5;
    s16 f5C;
    s16 f5E;
    u32 f60 : 11;
    u32 f61 : 6;
    u32 f62 : 4;
} AnimSet;
#ifdef PLATFORM_PC
typedef char AnimSet_size_check[sizeof(AnimSet) == 0x64 ? 1 : -1];
#endif

extern AnimSet D_800C1CB0[];

#endif /* ANIM_H */
