#ifndef PAD_H
#define PAD_H

/*
 * pad.c: controller input and key demos.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <strings.h>
#include <stdio.h>
#include "scriptapi.h"

#define F64(o) (*(s32 *)(D_800CDC64 + (o)))

#define F9C(o) (*(s32 *)(D_800CDC9C + (o)))

#define H54 (*(u8 **)(D_800CDC9C + 0x54))

#define SCRATCH0 ARG(0)

#define SCRATCH1 ARG(1)

typedef struct ScriptNode
{
    u8 unk0[8];
    struct ScriptNode *unk8;
    s32 unkC;
    s32 unk10;
} ScriptNode;

typedef struct Actor
{
    /* 0x000 */ u8 unk0[0x114];
    /* 0x114 */ s32 flags;
    /* 0x118 */ u8 unk118[0x3E4 - 0x118];
    /* 0x3E4 */ s16 hp;
} Actor;

extern u8 *D_800CDC64;

extern u8 *D_800CDC9C;

void func_8004BE64(void);

s32 func_80040CE8(void);

void func_80056410(s32 a0);

void func_800529D8(void (*fn)(s32, u8 *), s32 a0, u8 *a1);

extern s32 D_800CDC08[2];

extern s32 D_800CDE80[2];

extern u8 D_801F6F08[];

extern s16 D_800100B2;

extern u8 *D_800CCE34;

extern const char D_80035084[];

extern s32 D_800CCDF8;

s32 func_80050F08(char *a0);

void func_8006371C();

extern u8 D_800CE058[2][0x22];

extern u8 D_800CE07A[];

extern s32 D_800CE09C;

extern s32 D_800CE0A0;

extern s32 D_800CE0A4;

extern s32 D_801F4060[8];

u8 *func_8009BDC0(s32 a0, s32 a1);

u8 *func_8009BD2C(s32 a0, s32 a1, s32 a2);

void func_8009BC28(u8 *a0, s32 a1, s32 a2);

void func_800512E8(u8 *a0);

#define CMD(i) (((s8 **)&D_800CDAA8)[i])

extern s32 D_800CDE10[];

extern s32 D_800CDE18[];

extern s32 func_8007A334();

extern s32 func_8007A350();

extern s32 func_8007A368();

extern s32 func_8007A390();

extern s32 func_8007A5E0();

extern s32 func_8009BD9C();

s32 func_80060580(void);
s32 func_800605F8(void);
s32 func_80060638(void);
s32 func_80060664(void);
s32 func_80060684(void);
s32 func_800606B4(void);
s32 func_800606D4(void);
s32 func_8006070C(void);
s32 func_80060738(void);
s32 func_8006075C(void);
s32 func_800607A4(void);
s32 func_800607EC(void);
s32 func_80060834(void);
s32 func_80060860(void);
s32 func_80060884(void);
s32 func_800608A0(void);
s32 func_800608D4(void);
s32 func_80060908(void);
s32 func_80060934(void);
s32 func_80060960(void);
s32 func_8006098C(void);
s32 func_800609C0(void);
s32 func_800609EC(void);
s32 func_80060AB8(void);
s32 func_80060AC0(void);
s32 func_80060AC8(void);
s32 func_80060AD0(void);
s32 func_80060AD8(void);
s32 func_80060AE0(void);
s32 func_80060AE8(void);
void func_80060AF0(u8 *a0, s32 a1, s32 a2, s32 a3, u8 a4);
s32 func_80060B2C(void);
void func_80060B78(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
s32 func_80060B98(void);
s32 func_80060BD4(s32 a0, s32 a1, s32 a2, s32 a3);
s32 func_80060C6C(void);
s32 func_80060CC8(void);
void func_80060CE8(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80060D08(void);
s32 func_80060D30(void);
s32 func_80060D70(void);
s32 func_80060D90(void);
s32 func_80060DD8(void);
s32 func_80060EB0(void);
void func_80060EBC(void);
s32 func_80060EC4(Actor *a0, s32 a1, s32 a2);
s32 func_80060F48(void);
void func_80060FA8(s8 *a0, s8 *a1);
void func_80060FB8(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80060FD0(s32 i, s32 a1, s32 a2);
void func_8006109C(s32 a0);
s32 func_80061190(s32 a0, s32 a1);
s32 func_800611D0(s32 a0, s32 a1);
s32 func_80061210(s32 a0);
s32 func_8006123C(s32 a0);
void func_80061268(void);
void func_80061270(s32 a0);
void func_8006127C(void);
void func_80061D84(void);
void func_80061D8C(void);
void func_80061D94(void);
void func_80061D9C(void);
s16 func_80061E04(void);
void func_80061E6C(u8 *a0, s32 a1, s32 a2);
void func_80061F10(void);
void func_80061F70(ScriptNode *a0);
void func_80061F94(ScriptNode *a0);
void func_80062078(s32 a0, u8 *a1);

void func_80060E0C(void);

extern s32 D_801F20A8;
extern s32 D_800CCCD0;
extern s32 D_801F3948[];

extern s32 func_8007A5EC(u8 *a, s32 b, s32 c);

#endif /* PAD_H */
