#ifndef PARTICLE_H
#define PARTICLE_H

/*
 * particle.c: particle effects.
 */

#include "frontend.h"
#include "texture.h"

/* A particle effect description (D_8007A8D0, 0x1C bytes). */
typedef struct ParticleDef
{
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 size;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 life;
    /* 0x06 */ u8 life2;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 r;
    /* 0x0A */ u8 g;
    /* 0x0B */ u8 b;
    /* 0x0C */ u8 colorJitter;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s8 unkE;
    /* 0x0F */ s8 unkF;
    /* 0x10 */ u16 frames; /* columns << 8 | rows */
    /* 0x12 */ s16 unk12;  /* colour fade step */
    /* 0x14 */ s32 flags;
    /* 0x18 */ char *sprite;
} ParticleDef; /* size 0x1C */

/* One particle (0x2C bytes). */
typedef struct Particle
{
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 unk2[6];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 u;
    /* 0x16 */ s16 v;
    /* 0x18 */ s16 r;
    /* 0x1A */ s16 g;
    /* 0x1C */ s16 b;
    /* 0x1E */ s16 size;
    /* 0x20 */ s16 size2;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u16 life;
    /* 0x28 */ u16 life2;
    /* 0x2A */ s16 unk2A;
} Particle; /* size 0x2C */

/* A particle emitter slot (handle = index, 1..32). */
typedef struct Emitter
{
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ s16 retries;
    /* 0x12 */ s16 type;
    /* 0x14 */ Particle *particles;
    /* 0x18 */ u16 flags;
    /* 0x1A */ s16 count;
    /* 0x1C */ TexInfo *sprite;
    /* 0x20 */ u16 clut;
    /* 0x22 */ u16 tpage;
    /* 0x24 */ s16 w;
    /* 0x26 */ s16 h;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
} Emitter; /* size 0x2C */

/* The player object (fields used here). */
typedef struct Player
{
    /* 0x000 */ u8 unk0[0x1F8];
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ u8 unk1FC[0x27C - 0x1FC];
    /* 0x27C */ s32 unk27C;
} Player;

/* ---- .sdata ------------------------------------------------------------- */
/* Sprite names of the particle types. */
extern char D_800838E8[7]; /* "FEATHR" */
extern char D_800838F0[5]; /* "TINY" */
extern char D_800838F8[5]; /* "FISH" */
extern char D_80083900[6]; /* "SHEIK" */
extern char D_80083908[8]; /* "EYEBOSS" */
extern char D_80083910[6]; /* "JELLY" */
extern char D_80083918[7]; /* "EYEBOT" */
extern char D_80083920[7]; /* "ASPLAT" */
extern char D_80083928[8]; /* "TRWHITE" */
extern char D_80083930[6]; /* "SMOKE" */
extern char D_80083938[7]; /* "BUBBLE" */
/* Bit n set: emitter n + 1 in use. */
extern u32 D_80083940;

/* ---- defined by the data blobs ------------------------------------------ */
#ifdef PLATFORM_PC
/* particleData is an anonymous struct defined after its uses: reach it under
 * another name the linker maps onto it. */
extern u8 pcalias_particleData[];
#pragma comment(linker, "/alternatename:_pcalias_particleData=_particleData")
#endif
#ifdef PLATFORM_PC
#define D_8007A8D0 ((ParticleDef *)((u8 *)pcalias_particleData + 0x0))
#else
extern ParticleDef D_8007A8D0[];
#endif
extern Emitter D_801BB664[];   /* indexed by handle; [0] unused */
extern Emitter D_801BB690[32]; /* = &D_801BB664[1] */

void func_8005C124(s32 slot, Emitter *e, ParticleDef *def);
void func_8005C17C(void);
void func_8005C1F4(Particle *p, POLY_FT4 *prim, s32 d);
s32 func_8005C2B4(s32 slot, Emitter *e, ParticleDef *def);
s32 func_8005C624(s32 a, s32 b);
s32 func_8005C668(s32 type, VECTOR *pos, s32 count, s32 spread);
void func_8005CE48(s32 id, VECTOR *pos);
void func_8005CEC4(s32 id, s32 value);
void func_8005CF08(s32 id, s32 r, s32 g, s32 b);
POLY_FT4 *func_8005D07C(ParticleDef *t, Emitter *e, Particle *p, s32 semi);
s32 func_8005DDD8(void);
s32 func_8005DE40(void);
s32 func_8005DE80(void);
s32 func_8005DEBC(void);
s32 func_8005DF08(void);
s32 func_8005DF38(void);

#endif /* PARTICLE_H */
