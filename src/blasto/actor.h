#ifndef ACTOR_H
#define ACTOR_H

/*
 * actor.c: actor behaviour: movement, AI and script commands on the current actor.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

typedef struct Owner
{
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ struct Entry *list;
    /* 0x4C */ u8 pad4C[0x54 - 0x4C];
    /* 0x54 */ s32 unk54;
} Owner;

typedef struct Entry
{
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ struct Entry *next;
    /* 0x020 */ u8 pad20[0x138 - 0x20];
    /* 0x138 */ s32 ref[3];
} Entry;

extern Owner *D_800CDC9C;

extern void func_8005B710(void *a, s32 b, s32 c);

extern void func_8003FBF8(void *a, s32 b);

extern void func_8004D5E0(void *a, void *b);

extern void func_8004D6A4(s32 a);

extern void func_80066900(s32 a);

extern void func_8007A8A4(s32 a, s32 b);

extern void func_80041C48(s32 a, s32 b);

extern void func_8005B520(s32 a, s32 b, s32 c, s32 d, s32 e);

extern void func_8007A98C(s32 a, s32 b);

extern u8 *func_800589CC(void *p, s32 n);

extern void func_8004BE8C(u8 *p);

extern void func_8004127C(s32 a, s32 b);

extern void func_80062D60(s32 a, u8 *b, u8 *c, s32 d);

extern u8 D_800CCD68[];

extern u8 D_800CCD70[];

extern void func_8007A3B4(s32 a, s32 b);

extern s32 func_8007A5EC(s32 a, s32 b, s32 c);

extern void func_8007A814(s32 a, s32 b);

extern void func_80092290(u8 *p);

extern void func_80091244(u8 *p);

extern s32 D_801F43A0[];

extern s32 D_801F43A4;

extern s32 D_801F43A8;

extern s32 D_801F43AC;

extern s32 D_801F43B0;

extern s32 func_80080D58(s32 a, s32 b, s32 c, s32 d);

extern void func_80062540(s32 a, s32 b, s32 c, s32 *d, s32 e);

extern void func_8006371C(void *a, s32 b, u32 c);

#define AXIS_NEAR(i, lim) ((a[i] - b[i] >= 0 ? a[i] - b[i] : b[i] - a[i]) < (lim))

s32 func_80040678(s32 a);
void func_800406F4(void);
void func_80040720(s32 a);
void func_80040750(s32 a);
s32 func_80040780(s32 *p, s32 lo, s32 hi);
void func_800407BC(u8 *p, s32 a, s32 mask, s32 c);
void func_80040810(void);
s32 func_800408F4(u8 *a, u8 *b);
void func_80041130(void);
s32 func_80041810(s32 a, s32 b, s32 range);
s32 func_80041AA4(s32 *a, s32 *b);
s32 func_80041B8C(s32 *a, s32 *b);
void func_80041CCC(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 func_80041D04(s32 a, s32 b, s32 t);
s32 func_80041D28(s32 a, s32 b, s32 t);
void func_80041DA0(s32 *d, s32 *a, s32 *b, s32 t0, s32 t1);
void func_80041E30(s16 *d, s16 *a, s32 *b, s32 t0, s32 t1);
void func_80041EC0(s16 *d, s16 *a, s16 *b, s32 t);
void func_80042D9C(s16 *p);
void func_8004B548(u8 *p);
void func_8004B5A4(u8 *p);
void func_8004B62C(void);
void func_8004BE14(u8 *p);
void func_8004BE64(u8 *p);
s32 func_8004D378(u8 *p);
s32 func_8004D560(void);
void func_8004D588(void);
void func_8004D5A8(void);
void func_8004D5B0(void);
void func_8004D5B8(void);
void func_8004D5C0(void);
void func_8004D5C8(void);
void func_8004D5D0(void);
void func_8004D5D8(void);
void func_8004DA68(u8 *a, s32 b);

#endif /* ACTOR_H */
