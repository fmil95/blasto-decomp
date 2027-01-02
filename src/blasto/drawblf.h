#ifndef DRAWBLF_H
#define DRAWBLF_H

/*
 * drawblf.c: BLF background drawing.
 */

#include "blasto.h"
#include "scriptapi.h"

typedef struct Entity Entity;

typedef struct Game9C
{
    /* 0x000 */ u8 unk0[0x44];
    /* 0x044 */ s32 unk44;
    /* 0x048 */ u8 *unk48;
    /* 0x04C */ u8 unk4C[0x50 - 0x4C];
    /* 0x050 */ Entity *unk50;
    /* 0x054 */ u8 *unk54;
    /* 0x058 */ u8 unk58[0xA4 - 0x58];
    /* 0x0A4 */ s32 unkA4;
    /* 0x0A8 */ s32 unkA8;
    /* 0x0AC */ u8 unkAC[0xB4 - 0xAC];
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ s32 unkB8;
    /* 0x0BC */ s32 unkBC;
    /* 0x0C0 */ u8 unkC0[0x110 - 0xC0];
    /* 0x110 */ s32 unk110;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ u8 unk120[0x12C - 0x120];
    /* 0x12C */ s16 unk12C;
    /* 0x12E */ s16 unk12E;
    /* 0x130 */ s16 unk130;
    /* 0x132 */ u8 unk132[0x1C0 - 0x132];
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ u8 unk1C4[0x234 - 0x1C4];
    /* 0x234 */ s32 unk234;
    /* 0x238 */ u8 unk238[0x2EC - 0x238];
    /* 0x2EC */ s32 unk2EC;
    /* 0x2F0 */ s32 unk2F0;
    /* 0x2F4 */ s32 unk2F4;
    /* 0x2F8 */ s32 unk2F8;
} Game9C;

/* Entry of the Game9C object list (0x50 head). */
struct Entity
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ Entity *next;
    /* 0x18 */ Entity *prev;
    /* 0x1C */ u8 unk1C[0x28 - 0x1C];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 unk2C[0xA0 - 0x2C];
    /* 0xA0 */ s16 unkA0;
};

extern Game9C *D_800CDC9C;

extern s32 D_800CDC34;

extern u8 D_801F7300[];

void func_8009BC28(void *a, s32 b, s32 c);

void func_800529D8(void *fn, s32 a, s32 b);

void func_8006788C(u8 *buf, s32 *req);

void func_80069804();

extern u8 *D_800CCE34;

void func_8003C8CC();

void func_8009BD9C(void *a);

s32 func_80067880(void);
void func_80067F78(s32 a, s32 *b);
void func_8006833C(s32 a);
s32 func_80068368(void *a REG_ARG_NEXT(void *b));
void func_8006885C(s32 a, s32 b);
void func_800694E0(s32 a, s32 *b);
void func_80069954(s32 a, s32 *b);
s32 func_8006C9FC(void);
s32 func_8006CA28(void);
s32 func_8006CA4C(void);
void func_8006CC10(void);
void func_8006CC18(void);
void func_8006DE88(void);
void func_8006DE90(void);
void func_8006DE98(void);
void func_8006DEA0(void);

/* The 0x6C-byte header of a level grid file; the offsets are from the header start. */
typedef struct BlfInfo
{
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 d;
    /* 0x08 */ s32 h;
    /* 0x0C */ s32 x0;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 z0;
    /* 0x18 */ s32 sx;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 sz;
    /* 0x24 */ u8 pad24[0x2C - 0x24];
    /* 0x2C */ s32 colOff;
    /* 0x30 */ s32 lightOff;
    /* 0x34 */ s32 nlights;
    /* 0x38 */ s32 markOff;
    /* 0x3C */ s32 nmarks;
    /* 0x40 */ s32 count;
    /* 0x44 */ s32 ptOff;
    /* 0x48 */ s32 npts;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 itemOff;
    /* 0x54 */ u8 pad54[0x6C - 0x54];
} BlfInfo;

/* A grid cell record in the level file. */
typedef struct BlfRec
{
    /* 0x00 */ s32 id;
    /* 0x04 */ s16 a[20];
    /* 0x2C */ s16 b[20];
    /* 0x54 */ u16 kind;
    /* 0x56 */ u8 pad56[0x60 - 0x56];
} BlfRec;

/* A grid cell built from a BlfRec. */
typedef struct BlfCell
{
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 weight;
    /* 0x08 */ s8 kind;
    /* 0x09 */ u8 pad9[3];
} BlfCell;

/* A placed point in the level file: position and the slot it fills. */
typedef struct BlfPoint
{
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
    /* 0x0C */ s32 id;
} BlfPoint;

/* A level light. */
typedef struct BlfLight
{
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
    /* 0x0C */ u8 padC[0xA8 - 0xC];
    /* 0xA8 */ s32 dist;
    /* 0xAC */ u8 padAC[0xB8 - 0xAC];
} BlfLight;

typedef struct BlfNode
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct BlfNode *next;
    /* 0x18 */ u8 pad18[0x30 - 0x18];
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 pad34[0x40 - 0x34];
    /* 0x40 */ VECTOR *pts;
    /* 0x44 */ u8 pad44[0x78 - 0x44];
    /* 0x78 */ s32 type;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ u8 pad80[0x88 - 0x80];
    /* 0x88 */ s32 val;
} BlfNode;

typedef struct BlfObj
{
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ BlfInfo *info;
    /* 0x24 */ s32 *unk24;
    /* 0x28 */ u8 pad28[0x2C - 0x28];
    /* 0x2C */ BlfLight *lights;
    /* 0x30 */ u8 pad30[0x34 - 0x30];
    /* 0x34 */ BlfCell *cells;
    /* 0x38 */ VECTOR *marks;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ VECTOR *pts;
    /* 0x44 */ u8 *cols;
    /* 0x48 */ u8 pad48[0x54 - 0x48];
    /* 0x54 */ u8 *bits;
    /* 0x58 */ u8 pad58[0x5C - 0x58];
    /* 0x5C */ s16 *tbl;
    /* 0x60 */ u8 *items;
    /* 0x64 */ u8 pad64[0x68 - 0x64];
    /* 0x68 */ s32 ox;
    /* 0x6C */ s32 oy;
    /* 0x70 */ s32 oz;
    /* 0x74 */ u8 pad74[0x78 - 0x74];
    /* 0x78 */ s32 type;
} BlfObj;

typedef struct BlfGrid
{
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s32 h;
} BlfGrid;

typedef struct Cell12
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Cell12;

/* One entry of a grid's flag table. */
typedef union BlfFlag
{
    u32 w;
    s8 b[4];
} BlfFlag;

typedef struct Grid
{
    u8 unk0[0x20];
    s32 *dims;
    u8 *flags;
    u8 unk28[0x30 - 0x28];
    s32 unk30;
    Cell12 *cells;
    u8 unk38[0x5C - 0x38];
    s16 *unk5C;
    u8 unk60[0x68 - 0x60];
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    u8 unk74[0x7C - 0x74];
    s32 unk7C;
    u8 unk80[0x9C - 0x80];
    s32 unk9C;
    u8 unkA0[0x104 - 0xA0];
    s32 unk104;
    s32 unk108;
} Grid;

/* An image entry in a BLF file's directory. */
typedef struct BlfImage
{
    /* 0x00 */ s16 w;
    /* 0x02 */ s16 h;
    /* 0x04 */ s16 mode;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 offset;
} BlfImage; /* size 0xC */

/* A loaded BLF file. */
/* Per-type counts in a BLF file: prims (types 1, 3, 17) and markers. */
typedef struct BlfCounts
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 n1;
    /* 0x06 */ s16 n3;
    /* 0x08 */ s16 n17;
    /* 0x0A */ s16 m1;
    /* 0x0C */ s16 m3;
    /* 0x0E */ s16 m17;
} BlfCounts;

typedef struct BlfFile
{
    /* 0x00 */ u8 *base;
    /* 0x04 */ BlfCounts hdr;
    /* 0x14 */ s32 count;
    /* 0x18 */ s32 pos;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 dir;
} BlfFile;

typedef struct BlfCmd
{
    /* 0x00 */ u32 *dst;
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ s32 id;
    /* 0x10 */ s32 pad10;
    /* 0x14 */ s32 val;
} BlfCmd;

void func_800685F8(void *a, BlfCmd *b);
void func_80068F54(void *a, BlfCmd *b);
extern const char D_800352D8[];

extern s16 func_800675D0(u8 *item);
extern void func_800676A4(u8 *item);
extern void *func_8009BD2C(s32 size, s32 a, s32 b);
extern u8 *func_8003B5A0(s32 id);
extern u8 *func_8006CA64(s32 x, s32 y, u8 *obj);
extern u32 func_8009B56C(void);
extern const char D_8003526C[];
extern void func_800A67A4(void *dst, s32 c, s32 n);
extern void func_8009B3A0();
/* A placed item tracked on a grid cell. */
typedef struct BlfItem
{
    /* 0x00 */ void *buf;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s16 x;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 y;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ u8 *unk2C;
    /* 0x30 */ void *unk30;
} BlfItem; /* size 0x34 */

extern void func_80069CD8(BlfItem *o, s32 a, Grid *g, s32 b);
s32 func_80069530(Grid *g, s32 x, s32 y);
void func_80069AC4(Grid *g, BlfFile *file, BlfFlag *f, s32 x, s32 y, s32 first, s32 last);
extern u8 D_800D11E0[];
void func_8003DC64(u32 v);
void func_800816AC(void *a);
void func_800811A8(u8 *a);
s32 func_80069F2C(BlfItem *o, s32 a, Grid *g, s32 unused);
void func_8006ADDC(Grid *g);
extern const char D_800352C0[];
void func_8009BF14(char *msg);
extern void func_80069954(s32 a, s32 *b);
extern s32 func_800699A0(s32 unused, s32 *args);
extern s32 D_800CD044;
extern s32 D_800CD048;
extern s32 D_800CD078;
extern s32 func_80051B88(s32 a, s32 b, s32 c, void (*fn)(s32, s32), s32 d, s32 e, s32 f, s32 g, s32 h, char *name,
                         s32 line, s32 i, s32 j);

/* A colour passed by value (the background colour, see bground.c). */
typedef struct BgColor
{
    s32 r, g, b, pad;
} BgColor;

extern u8 D_800CDEA5[]; /* background colour g, b (r is D_800CDEA4) */
extern u8 D_800CDEA6[];

void func_8006A0E4(BgColor c);

extern char D_800CD07C[];
extern char D_800CD080[];
extern char D_800CD088[];
extern const char D_80035278[];
extern const char D_80035284[];
extern const char D_80035290[];
extern const char D_8003529C[];
extern const char D_800352A8[];
extern const char D_800352B4[];
extern char *func_80052990(char *a, char *b);
extern s32 func_80050BAC(char *name, s32 a, s32 b, s32 c);
extern void func_80076698(char *name);
extern void func_80076C94(char *name);
extern void func_80076C68(char *name);
extern void func_800516DC(s32 a);
extern s32 func_80052BB8(void);

#endif /* DRAWBLF_H */
