#ifndef EFFECTS_H
#define EFFECTS_H

/*
 * effects.c: visual effects and particles with their script commands.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <rand.h>
#include "scriptapi.h"

struct PlayerEntity;
struct LevelCell;

/* Four bytes with no alignment, copied as a unit. */
typedef struct Rgb4
{
    u8 r, g, b, cd;
} Rgb4;

extern Rgb4 D_800CD238;
extern s32 D_800BFCD4[];
extern s32 D_800BFD38[];
extern u8 D_800BFD24[];

/* Screen-space box set up by func_8008A2D0. */
typedef struct FxBox
{
    /* 0x00 */ s16 x, y, w, h;
    /* 0x08 */ u8 r, g, b, pad;
    /* 0x0C */ s16 unkC, unkE, unk10, unk12;
} FxBox;

typedef struct Entry
{
    /* 0x00 */ s32 pos[3];
    /* 0x0C */ s32 flags;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 packed;
} Entry;

extern s32 D_800CDE80;

extern u8 *D_800CDC64;

extern s32 D_800CD3F8[];
extern char D_800CD3E8[];
extern s32 D_800CD3F0[];

s32 func_8007798C(void);

void func_80078044(s32 a, s32 b, s32 c, s32 d);

extern MATRIX D_801F4788;

void func_80083030(s32 a, s32 b);

s32 func_800752C4(s32 a, s32 b, s32 c);

void func_8007514C(s32 a, s32 b, s32 c, s32 d, s32 e);

void func_80073464(s32 a, s32 b, s32 c, s32 d);

void func_80090C8C(SVECTOR *a, s32 b, SVECTOR *c, s32 d);

extern s32 D_800C47AC[];

void func_8003D328(s32 a, s32 b);

s32 func_8003E738(s32 a);

extern u8 D_800C3F7E[];

extern u8 D_800C3F7F[];

extern u8 D_800C429C[];

s32 func_8007C378(u8 *o, s32 v);

s32 func_8007C3F8(u8 *o, s32 v);

extern s32 D_800CDC30, D_800CDC34;

extern char D_800CDEA4[];

s32 func_8004D5C0(s32 a, s32 b, s32 c);

void func_8004D5C8(s32 a);

void func_8009BC28(s32 a, char *b, s32 c);
void func_8006371C(u8 *a, s32 b, s32 c);

void func_8007DAE8(void *a, s32 b, s32 c, s32 d);

void func_8007E00C(void *a, s32 b, s32 c, s32 d);

void func_8006F2EC(void *a, s32 b, s32 c, s32 d);

void func_8006DEA8(struct LevelCell *cell, s32 unused);

void func_8006CC20(struct LevelCell *cell, s32 unused);

typedef struct Slot
{
    u8 pad[0xE];
    s16 flag;
} Slot;

typedef struct Slots
{
    u8 pad[0x20];
    Slot slot;
} Slots;

extern Slots D_800CE0A8;

u8 *func_800589CC(u8 *o, s32 b);

void func_8008B584(void);

extern u8 *D_800CDCC4;

extern s32 D_800CD560[];

u8 *func_8003F728(s32 a, void *b);

s32 func_8003DEC4(void *s);

extern s32 D_800CD468[];

extern s32 D_800CD5E0[];

extern s32 D_800CD464[];

void func_80095A90(s32 a, SVECTOR *v, s32 b, u8 *c, s32 d);

extern s32 D_800CD584[];

extern s32 D_800CD554[];

s32 func_8007C2F8(u8 *o, s32 v);

extern s32 D_800CD5D8[];

s32 func_8008B548(s32 a);

extern s32 D_800CD60C[];

extern s32 D_800CD5AC[];

void func_80081D58(s32 a, s32 b, s32 c, s32 d, s32 e);

s32 func_80062D60(s32 a, void *b, void *c, s32 d);

void func_80062E50();

typedef struct Quad
{
    s32 v[4];
} Quad;

typedef struct Bytes8
{
    u8 b[8];
} Bytes8;

extern Bytes8 D_800CD2EC;

extern Bytes8 D_800CD2F4;

void func_80084424(s32 a, s32 *v);

void func_80078204(u8 *o, s32 a, s32 b);

void func_800837D0(u8 *c, u8 *out, s32 d);

extern u8 D_800C42BA[];

extern u8 D_800D2F98[];

void func_8009BD9C(s32 a);

s16 func_80083C44(s32 type, s32 *pos, s32 count, s32 scale);

s32 func_800844E4(s32 a, s32 b, s32 c, s32 d);

struct PlayerEntity *func_8008E160(struct PlayerEntity *shooter, s32 weapon, s32 joint, SVECTOR *offset);

void func_80082BD4(s32 *v, s32 a);
extern const VECTOR D_8003571C; /* effprim.c */

#define ABS(x) ((x) < 0 ? -(x) : (x))

void func_80075468(s32 a, s32 b);

extern struct
{
    s16 unk0;
    u8 pad[0xE];
    s16 unk10;
    u8 pad2[0x16];
} D_800C42C0[];

extern u8 *D_800CDC9C;

extern s32 D_801F4858[3];

extern u8 D_801F4D9E[];

extern void func_8008B4BC(void);

extern struct
{
    u8 unk0[0x3C];
    s16 *unk3C;
} *D_800CDC6C;

extern s32 D_801F4860;

void func_80088430(u8 *a);

Entry *func_80087508(s32 a);

s32 func_8008A014(s32 *a);

void func_80092290(struct PlayerEntity *entity);

void func_80091244(u8 *a);

void func_800844A0(s32 a, s32 b);

void func_8008B0C4(s32 a, s32 b);

void func_8008B2AC(s32 a);

s32 func_80081E8C(void);
s32 func_80081EDC(void);
s32 func_8008200C(void);
s32 func_80082698(void);
s32 func_80082A08(void);
s32 func_80082BCC(void);
s32 func_80082F64(void);
s32 func_80082FC8(void);
s32 func_80082FD0(void);
s32 func_80083000(void);
s32 func_8008335C(void);
u8 *func_80083364(u8 *o);
s32 func_800836EC(void);
s32 func_80083C00(s32 x, s32 y);
u8 *func_80084658(u8 *a, u8 *b, u8 *c, s32 d);
s32 func_800853B4(void);
s32 func_8008541C(void);
s32 func_8008545C(void);
s32 func_80085498(void);
s32 func_800854E4(void);
s32 func_80085514(void);
void func_8008552C(void);
void func_80085AE4(u8 *o);
void func_80086430(u8 *o);
s32 func_80086474(void);
void func_8008649C(u8 *o, u8 *s, VECTOR *d);
s32 func_8008674C(void);
void func_80086798(MATRIX *m, s16 *p, s16 *q, SVECTOR *v);
void func_8008684C(s32 *a, s16 *out_a, s16 *out_b);
void func_800868B4(MATRIX *a, s16 *b, s16 *c);
void func_800868FC(MATRIX *a, s16 *b, s16 *c);
s32 func_80086944(s32 x, s32 y, s32 z);
s32 func_80086A70(void);
void func_80086C54(u8 *p, s32 a, s32 b);
s32 func_80086EC4(s32 *v);
s32 func_80086F00(s32 *v);
s32 func_80086F54(void);
s32 func_80086F9C(s32 *a, s32 *b);
s32 func_80087050(s32 *a, s32 b);
void func_80087128(s32 *a, s32 *b, s32 *c);
void func_80087168(s32 *a, s32 *b, s32 *c, s32 d);
s32 func_800871A8(s32 *a, s16 *b, long *sxy);
s32 func_800872C4(void);
s32 func_800872F0(void);
s32 func_80087320(void);
s32 func_80087360(void);
s32 func_800873D8(void);
s32 func_800874DC(void);
s32 func_80087584(s32 a, s32 b);
s32 func_80087750(s16 a, s32 b, s32 c);
s16 func_800877C4(s16 a, s32 b);
s16 func_800877F0(s16 a, s32 b, s32 c);
s16 func_80087894(s16 a, s32 b);
void func_800878C0(s32 a);
void func_800878E8(s32 a);
s32 func_80087910(s32 a, u32 idx, s32 x, s32 y, s32 z);
s32 *func_800879C8(s32 a);
s32 func_80087A58(s32 a);
s32 func_80087A90(s32 a, s32 b);
s32 func_80087B2C(s32 a);
void func_80087C0C(u8 *src, u8 *dst);
void func_80087C30(u8 *p, s32 a, s32 b, s32 c);
s32 func_80087C40(s32 a, s32 *b, s32 *c, s32 *d);
s32 func_80087CB0(s32 a, s32 b, s32 c, s32 d);
s32 func_80087D58(s32 a, s16 b);
s32 func_80087DBC(void);
u8 *func_80087DEC(u8 *a, u8 *b);
void func_80088318(u32 tp, s32 depth);
s32 func_80089640(void);
s32 func_8008968C(void);
s32 func_8008977C(void);
s32 func_800897A4(void);
s32 func_800897CC(void);
s32 func_80089808(void);
s32 func_80089844(void);
s32 func_8008992C(void);
s32 func_80089984(void);
s32 func_800899C0(void);
s32 func_800899FC(void);
s32 func_80089A28(void);
s32 func_80089A5C(void);
s32 func_8008A0D0(s32 a);
s32 func_8008A268(void);
s32 func_8008A290(void);
s32 func_8008A360(void);
s32 func_8008A388(void);
void func_8008A478(u8 *o, s32 *v, s32 c);
void func_8008A550(u8 *o, s32 type);
void func_8008A760(u8 *o);
s32 func_8008B27C(void);
s32 func_8008B3D8(void);
s32 func_8008B404(void);
s32 func_8008B424(void);
s32 func_8008B484(s32 v);
void func_8008B6E4(s32 a, s32 b, s32 c);
s32 func_8008BB7C(s32 id);
void func_8008B76C(void);
s32 func_8008B8B8(u32 i);
s32 func_8008B8EC(s32 a, s32 *b, s32 c, s32 d, s32 e, s32 f);
void func_8008B988(s32 a, s32 b);
void func_8008BAC8(s32 a, s16 b);
void func_8008BB14(void);
void func_8008BFAC(u8 *o, s32 a, s32 c);
void func_8008C050(s32 a);
void func_8008C100(s32 mod, s16 id);
extern s32 D_800CD594[];
extern s32 D_800CD59C[];
extern s32 D_800CD5A4[];
extern u32 func_8007C478(u8 *o, s32 v);
extern void func_80099670(s32 a, u8 *o);
extern s32 D_800CD56C[];
extern s32 D_800CD574[];
extern s32 D_800CD57C[];
extern s32 D_800CD150;
extern s32 D_800CCCEC;
extern s32 func_80097FE0(void);
extern void func_80097F9C(void);
extern void func_80098ED4(s32 a, s32 b);
void func_8008C6C4(u8 *o, u8 *target, s32 i);
void func_8008C7F0(s32 a, s32 b);
s32 func_8008DB64(u8 *o, s32 p, s32 n);
s32 func_8008DBC8(u8 *o, s32 p, s32 n);
void func_8008E060(u8 *o, s32 k, s32 a, s32 b);
void func_8008E118(u8 *o);
void func_8008FAAC(void);
s32 func_800910FC(s32 a, s16 *b, long *c);
void func_8009111C(SVECTOR *v, long *sxy);
void func_80091198(s32 a, s32 b);
void func_8009197C(s32 a, u8 *o, s32 c, u8 *vec, s32 *e, s32 f);
void func_80091FF4(s32 a, s16 b);
void func_800927A0(void);
void func_800927F8(s32 *px, s32 *py, s32 sx, s32 sy, s32 *obj, u8 *cam);

typedef struct SwayDst
{
    u8 pad[8];
    struct
    {
        s16 v;
        s16 pad;
    } s[6];
} SwayDst;

typedef struct FxSlot
{
    Quad pos;
    char pad[0x18];
    s16 v;
    s16 pad2;
} FxSlot;

extern s32 D_800100B8;
extern u8 D_800C42DA;
extern u8 D_800C4CE8;
extern s32 D_800CD54C[];
extern s32 D_800CD558[];
extern char D_800CD568[];
extern char D_801F4D9C[];
extern void func_80040038(s32 a);
extern char D_800D0D70[];
extern void func_800A14BC(s32 r, s32 g, s32 b);
extern void func_800A1528(s16 a0, s16 a1, s32 a2, s16 a3, u16 a4, s32 a5);
extern void func_800A23B0(s32 x, s32 y, char *s, s32 d);
extern char D_800CD234[];
extern void func_8009BEA4(char *s);
typedef struct Vec4
{
    s32 a, b, c, d;
} Vec4;

extern Vec4 D_8003572C;
extern s32 D_800CCFA4;
extern u8 D_800CD25C[];
extern char D_800CD23C[];
extern char D_800CD244[];
extern char D_800CD24C[];
extern char D_800CD254[];
extern char D_800CD260[];
extern s32 D_800CCFC4;
extern u8 D_800CD268[];
extern u8 D_800CD270[];
extern u8 D_800CD278[];
extern u8 D_800CD280[];
extern u8 *func_8006276C(u8 *a, s32 b, s32 c);
extern void func_80081BF0();
extern FxSlot D_801F4D74[];
extern u8 *D_800CCC74;
extern char D_800D11E0[];
extern u8 *func_80057800(u8 *p);
extern void func_8003C8CC();
extern void func_8003DC64(s32 a);
extern void func_8003DCBC(s32 a);
extern char D_800D2F90[];
extern void func_8008A0F4(void);
extern u8 D_800D2FF4[];
typedef struct
{
    char *name;
    u8 pad[16];
} NameEnt;

extern NameEnt D_800C3F88[];
extern unsigned int strlen(const char *s);
extern char *strcpy(char *d, const char *s);
extern u8 *func_8009BD2C(s32 size, s32 a, s32 b);
extern char D_800CD420[];
extern char D_800CD428[];
extern s16 func_80074638();
extern u8 *func_8008DED0(s32 *a, s32 *b, s16 c, s16 mask, s32 mode);
extern u32 D_800CDC08;
extern s32 D_800CD5D0[];
extern Quad D_801F4878[];
extern s32 D_800CD5F4[];

typedef struct FxEnt
{
    s32 pos[3];
    s32 flags;
    u16 unk10;
    s16 unk12;
    s32 scale : 16;
    s32 life : 10;
    s32 gen : 6;
    s16 cellW;
    s16 cellH;
    u8 kind;
    u8 u;
    u8 v;
    u8 unk1F;
    u8 unk20;
    u8 rgb[3];
    u8 *owner;
    u8 pad28[6];
    u16 tpage;
    u8 pad30[6];
    u16 clut;
    u8 pad38[6];
    s16 w;
    u8 pad40[6];
    s16 h;
} FxEnt;

typedef struct FxDef
{
    u8 w;
    u8 h;
    u8 tw;
    u8 th;
    s32 unk4[2];
    s32 name;
    s32 flags;
} FxDef;

extern FxDef D_800C3F7C[];
extern FxEnt D_800D2FD8[];
s32 func_80087E74(FxEnt *e, FxDef *def, s32 *flags);
u8 *func_8003ECC0(char *name);

typedef struct EmitDef
{
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 size;
    /* 0x02 */ u8 spread_y;
    /* 0x03 */ u8 rise;
    /* 0x04 */ u8 speed;
    /* 0x05 */ u8 life;
    /* 0x06 */ u8 life2;
    /* 0x07 */ u8 spread_x;
    /* 0x08 */ u8 spread_z;
    /* 0x09 */ u8 r;
    /* 0x0A */ u8 g;
    /* 0x0B */ u8 b;
    /* 0x0C */ u8 shade;
    /* 0x0D */ u8 spin;
    /* 0x0E */ s8 gravity;
    /* 0x0F */ s8 drag;
    /* 0x10 */ u8 pad10[0x14 - 0x10];
    /* 0x14 */ s32 flags;
    /* 0x18 */ char *texture;
} EmitDef;

extern EmitDef D_800C3C50[];

typedef struct Particle
{
    /* 0x00 */ u16 angle;
    /* 0x02 */ u16 pad2;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s16 ox;
    /* 0x0A */ s16 oy;
    /* 0x0C */ s16 oz;
    /* 0x0E */ s16 padE;
    /* 0x10 */ s16 vx;
    /* 0x12 */ s16 vz;
    /* 0x14 */ s32 pad14;
    /* 0x18 */ s16 r;
    /* 0x1A */ s16 g;
    /* 0x1C */ s16 b;
    /* 0x1E */ s16 size;
    /* 0x20 */ s16 size2;
    /* 0x22 */ s16 vy2;
    /* 0x24 */ s16 vy;
    /* 0x26 */ u16 life;
    /* 0x28 */ u16 life2;
    /* 0x2A */ s16 spin;
} Particle;

typedef struct Emitter
{
    /* 0x00 */ s32 pos[4];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 type;
    /* 0x14 */ Particle *parts;
    /* 0x18 */ u16 flags;
    /* 0x1A */ s16 count;
    /* 0x1C */ u8 pad1C[0x28 - 0x1C];
    /* 0x28 */ s16 kind;
    /* 0x2A */ s16 timer;
} Emitter;

extern Emitter D_801F4DA0[];

typedef struct Sprite
{
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0B */ u8 padB;
    /* 0x0C */ u16 depth;
    /* 0x0E */ s16 angle;
    /* 0x10 */ s16 cx;
    /* 0x12 */ s16 cy;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s16 rows;
    /* 0x1A */ s16 cols;
    /* 0x1C */ s16 frame;
    /* 0x1E */ s16 pad1E;
    /* 0x20 */ u8 u0;
    /* 0x21 */ u8 v0;
    /* 0x22 */ u8 u1;
    /* 0x23 */ u8 v1;
    /* 0x24 */ char name[0x10];
    /* 0x34 */ struct Sprite *next;
} Sprite;

#endif /* EFFECTS_H */
