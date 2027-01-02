#ifndef GEOMETRY_H
#define GEOMETRY_H

/*
 * geometry.c: vectors, angles and collision geometry.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <strings.h>
#include <stdio.h>
#include "scriptapi.h"

struct PlayerEntity;

#define F64(o) (*(s32 *)(D_800CDC64 + (o)))

#define F9C(o) (*(s32 *)(D_800CDC9C + (o)))

#define H54 (*(u8 **)(D_800CDC9C + 0x54))

#define SCRATCH0 ARG(0)

#define SCRATCH1 ARG(1)

#define STR0 ((char *)SCRATCHPAD_ADDR(0xC))

#define STR1 ((char *)SCRATCHPAD_ADDR(0x28))

extern u8 *D_800CDC64;
extern s16 D_800C1CD8[][50];

extern u8 *D_800CDC9C;

s32 func_80041B8C(void *a0, void *a1);

void func_8004E1AC(s32 a0, s32 a1);

void func_80055978(u8 a0, void *a1, s32 a2, u8 *a3);

void func_8009B3A0(void);

s32 func_80041810(s32 a0, s32 a1, s32 a2);

extern const char D_8003505C[];

extern void func_8009BF14(char *msg);

typedef struct ShapePos
{
    s16 x;
    s16 y;
    s16 z;
} ShapePos;

typedef struct ShapeDef
{
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ ShapePos pos;
    /* 0x0E */ s16 unkE[3];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18[9];
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 unk22[0x42];
} ShapeDef; /* size 0x64 */

extern ShapeDef D_800C1CE8[];

void func_8005DA28(u8 *a0);

extern const VECTOR D_8003504C;

u8 *func_8005F288(u8 *a0, void *a1, void *a2);

extern char D_800CCFA8[];

extern char D_800CCFB4[];

extern char D_800CCFBC[];

s32 func_8007B3E8(u8 *a0, s32 a1);

s32 func_8007B40C(u8 *a0, s32 a1);

s32 func_8007A8A4(u8 *a0, s32 a1);

s32 func_8007A838(u8 *a0, s32 a1);

s32 func_8004B634(u8 *a, u8 *b, s32 mode);

s32 func_80041AA4();

s32 func_8007A98C(u8 *a0, s32 a1);

void func_8005B520(s32 a0, s32 a1, s32 a2, s32 a3, u8 *a4);

void func_80055CFC(u8 *a0, s32 a1);

void func_8003FBF8(u8 *a0, s32 a1);

s32 func_8005B73C(struct PlayerEntity *entity, s32 mask,
                  s32 (*contact)(struct PlayerEntity *mover, struct PlayerEntity *hit, s32 mode));

extern s32 func_80041CCC();

extern s32 func_80062904(u8 **a0);

extern s32 func_8007A814();

s32 func_8005D930(void);
s32 func_8005D998(void);
s32 func_8005DA00(void);
s32 func_8005DBEC(void);
s32 func_8005DC28(void);
s32 func_8005DCA0(void);
s32 func_8005DD0C(void);
s32 func_8005DD34(void);
s32 func_8005DD54(void);
s32 func_8005DD74(void);
s32 func_8005DF08(void);
s32 func_8005DF2C(void);
s32 func_8005DF4C(void);
s32 func_8005DF94(void);
s32 func_8005DFE8(void);
s32 func_8005E018(void);
s32 func_8005E0B0(void);
s32 func_8005E0D0(void);
s32 func_8005E0F0(void);
s32 func_8005E110(void);
s32 func_8005E130(void);
s32 func_8005E154(void);
s32 func_8005E19C(void);
s32 func_8005E1C4(void);
s32 func_8005E1E8(void);
s32 func_8005E230(void);
s32 func_8005E258(void);
s32 func_8005E2C4(void);
s32 func_8005E348(void);
s32 func_8005E368(void);
s32 func_8005E3F8(void);
s32 func_8005E454(void);
s32 func_8005E4E4(void);
s32 func_8005E51C(void);
s32 func_8005E548(void);
s32 func_8005E578(void);
s32 func_8005E648(void);
s32 func_8005E694(void);
s32 func_8005E6E0(void);
s32 func_8005E72C(void);
s32 func_8005E778(void);
s32 func_8005E800(void);
s32 func_8005EB84(void);
s32 func_8005EC08(void);
s32 func_8005EC9C(void);
void func_8005EE74(u8 *a0);
void func_8005EF64(u8 *a0);
void func_8005EF8C(u8 *a0, s32 a1);
u8 *func_8005EFD4(u8 *a0, u8 *a1, s32 a2, s32 a3);
s32 func_8005F16C(void);
s32 func_8005F1D0(void);
s32 func_8005F1FC(void);
s32 func_8005F388(void);
s32 func_8005F3BC(void);
s32 func_8005F3F4(void);
s32 func_8005F440(void);
s32 func_8005F568(VECTOR *a0, SVECTOR *a1, SVECTOR *a2);
s32 func_8005F600(void);
s32 func_8005F854(void);
s32 func_8005F8A0(void);
s32 func_8005F8C8(void);
s32 func_8005F8F0(void);
s32 func_8005F918(void);
s32 func_8005F940(void);
s32 func_8005F97C(void);
s32 func_8005F990(void);
s32 func_8005FB08(void);
s32 func_8005FB30(void);
s32 func_8005FC64(void);
void func_8005FD60(void);
s32 func_8005FD68(void);
s32 func_8005FD78(void);
s32 func_8005FDA8(void);
s32 func_8005FDE0(void);
s32 func_8005FE3C(void);
s32 func_8005FEA8(void);
s32 func_8005FF14(void);
s32 func_8005FF80(void);
s32 func_8005FFEC(void);
s32 func_80060078(void);
s32 func_800600CC(void);
s32 func_8006015C(void);
s32 func_800601B4(void);
s32 func_800601E8(void);
s32 func_80060230(void);
s32 func_800603EC(void);
s32 func_8006043C(void);
s32 func_800604C0(void);
s32 func_8006054C(void);

#define PITCH() (func_80041810(v.vy, *(s16 *)(D_800CDC64 + 0x22E), 0x1000) / ARG(6))

extern u8 D_800CCFB0[];

extern u8 *func_80062D60(u8 *o, void *name, void *tbl, s32 c);

#endif /* GEOMETRY_H */
