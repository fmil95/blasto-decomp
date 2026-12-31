#ifndef MAPS_H
#define MAPS_H

/*
 * maps.c: map screen.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <rand.h>
#include "scriptapi.h"

struct PlayerEntity;

extern u8 *D_800CDC64;

extern u8 D_801FB3F8[];

extern u8 D_801FB40C[];

extern u8 D_801FB40E[];

struct PlayerEntity *func_8008E160(struct PlayerEntity *shooter, s32 weapon, s32 joint, SVECTOR *offset);

extern u8 *D_800CDC9C;

void func_80092290(struct PlayerEntity *entity);

void func_80091244(u8 *a);

extern void func_800927F8(s32 *px, s32 *py, s32 sx, s32 sy, s32 *obj, u8 *cam);

void func_80092920(s32 *obj, u8 *cam);
void func_80092AD0(s32 a, s32 b);
void func_80092B98(s32 n, s32 *obj);
void func_80092D94(POLY_FT4 *p, s32 x, s32 y, s32 u, s32 v, s32 h);
s32 func_80093AD0(void);
s32 func_80093B28(void);
s32 func_80093BAC(void);
s32 func_80093C10(void);
s32 func_80093C38(void);

#endif /* MAPS_H */
