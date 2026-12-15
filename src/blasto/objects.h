#ifndef OBJECTS_H
#define OBJECTS_H

/*
 * objects.c: object pools, object lists and their script commands.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

typedef struct OwnerBody
{
    /* 0x000 */ u8 pad0[0x1F4];
    /* 0x1F4 */ VECTOR pos;
} OwnerBody;

typedef struct Owner
{
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ struct Entry *list;
    /* 0x4C */ u8 pad4C[0x54 - 0x4C];
    /* 0x54 */ OwnerBody *unk54;
    /* 0x58 */ u8 pad58[0x60 - 0x58];
    /* 0x60 */ s32 frame;
} Owner;

typedef struct Entry
{
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ struct Entry *next;
    /* 0x020 */ u8 pad20[0x38 - 0x20];
    /* 0x038 */ struct Part *parts;
    /* 0x03C */ u8 pad3C[0x64 - 0x3C];
    /* 0x064 */ struct Model *model;
    /* 0x068 */ u8 pad68[0x70 - 0x68];
    /* 0x070 */ void *h70;
    /* 0x074 */ void *h74;
    /* 0x078 */ void *h78;
    /* 0x07C */ u8 pad7C[0x138 - 0x7C];
    /* 0x138 */ s32 ref[3];
} Entry;

extern Owner *D_800CDC9C;

extern void func_8009B3A0(void);

extern void *func_8009BD2C(s32 size, s32 a, s32 b);

extern void func_8003C8CC(Pool *pool, PoolItem *item);

typedef struct Link
{
    /* 0x00 */ struct Link *aNext;
    /* 0x04 */ struct Link *aPrev;
    /* 0x08 */ struct Link *next;
    /* 0x0C */ struct Link *prev;
    /* 0x10 */ u32 flags;
    /* 0x14 */ u8 pad14[0x4];
    /* 0x18 */ s32 f18;
    /* 0x1C */ s16 f1C;
    /* 0x1E */ u8 pad1E[2];
    /* 0x20 */ s32 f20;
    /* 0x24 */ s32 f24;
} Link;

extern s32 *func_8003EDE4(s32 *n, s32 id);

extern struct NameNode *func_8003E0F8(char *name);

extern void func_800744B0(s32 a, s32 b, s32 c, s32 d, s32 e);

extern void func_80078204(u8 *a, s32 b, s32 c);

extern s32 func_80073464(s32 a, s32 b, s32 c, s32 d);

extern void func_8003E638(struct NameNode *p);

extern struct NameNode *func_8003E738(char *name);

extern s32 D_800CDE78;

extern void func_80075468(s32 a, s32 b);

extern struct Link *func_8003CB50(struct Link **h, s32 a, s32 b, s32 id);

extern u32 *D_800CDCC4;

extern u8 D_800CDFB8[];

extern u8 D_800CDFD0[];

extern void func_8003C3A8(s32 arg);

void func_8003B92C(void);
s32 func_8003C388(void);
s32 func_8003C574(u32 *arg);
u32 *func_8003C580(u32 *arg);
void func_8003C5DC(u8 *p, s32 a, s32 b);
void func_8003C608(void);
Pool *func_8003C79C(s32 size, s32 count);
void func_8003CA10(void *hp, void *np);
void func_8003CAF4(s32 **a);
void func_8003CC3C(void);
s32 func_8003CCA4(void);
void func_8003CCC4(void);
s32 func_8003CD00(void);
s32 func_8003CD20(void);
s32 func_8003CD78(void);
s32 func_8003CDC4(void);
s32 func_8003CDE8(void);
s32 func_8003CE28(void);
s32 func_8003CE80(void);
s32 func_8003CEC0(void);
s32 func_8003CF2C(void);
s32 func_8003CF70(void);
s32 func_8003CFB4(void);
s32 func_8003CFFC(void);
s32 func_8003D044(void);
s32 func_8003D090(void);
s32 func_8003D0DC(void);
s32 func_8003D124(void);
void func_8003D2B8(PoolItem *n, Pool *pool);
s32 func_8003D328(u8 *a, char *name);
s32 func_8003D3C0(void);
void func_8003D4BC(void);
void func_8003D4C4(void);

typedef struct ScriptHdr
{
    u32 flags;
    u32 *a;
    u32 *b;
    u32 *c;
    u32 *d;
} ScriptHdr;
typedef struct Tbl16
{
    u8 b[16];
} Tbl16;

extern const Tbl16 D_80034AB4;
extern u16 D_800CCCAC[];

extern u8 *func_80057800();
extern void func_8004DE64();
extern void func_8005504C();
extern void func_80085534();
extern void func_80054F94();
extern void func_80077EA4(s32 a, s32 b, s32 c, s32 d);
extern s16 func_80074638();
extern void func_8003C710(s32 level, s32 col, s32 bit, s32 *x, s32 *y);

extern u8 D_800BFD88[];
extern u8 *func_80054A9C();

typedef struct Grid
{
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s32 h;
    /* 0x0C */ s32 x0;
    /* 0x10 */ s32 pad10;
    /* 0x14 */ s32 z0;
    /* 0x18 */ s32 cw;
    /* 0x1C */ s32 pad1C;
    /* 0x20 */ s32 ch;
} Grid;

typedef struct Cell
{
    /* 0x00 */ void *data;
    /* 0x04 */ u8 pad4[0x24 - 0x4];
    /* 0x24 */ s16 x;
    /* 0x26 */ s16 pad26;
    /* 0x28 */ s16 z;
    /* 0x2C */ u8 pad2C[0x30 - 0x2C];
    /* 0x30 */ struct CellRef *refs;
} Cell;

typedef struct CellRef
{
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ struct CellRef *next;
    /* 0x0C */ u8 padC[0x48 - 0xC];
    /* 0x48 */ s32 ptr;
} CellRef;

typedef struct Level
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Level *next;
    /* 0x18 */ u8 pad18[0x20 - 0x18];
    /* 0x20 */ Grid *grid;
    /* 0x24 */ u8 *cells;
    /* 0x28 */ u8 pad28[0x2C - 0x28];
    /* 0x2C */ void *h2C;
    /* 0x30 */ u8 pad30[0x34 - 0x30];
    /* 0x34 */ void *h34;
    /* 0x38 */ void *h38;
    /* 0x3C */ void *h3C;
    /* 0x40 */ void *h40;
    /* 0x44 */ void *h44;
    /* 0x48 */ u8 pad48[0x4C - 0x48];
    /* 0x4C */ void *h4C;
    /* 0x50 */ void *h50;
    /* 0x54 */ void *h54;
    /* 0x58 */ u8 pad58[0x5C - 0x58];
    /* 0x5C */ void *h5C;
    /* 0x60 */ void *h60;
    /* 0x64 */ u8 pad64[0x68 - 0x64];
    /* 0x68 */ s32 x;
    /* 0x6C */ u8 pad6C[0x70 - 0x6C];
    /* 0x70 */ s32 z;
    /* 0x74 */ u8 pad74[0x84 - 0x74];
    /* 0x84 */ s32 state;
    /* 0x88 */ u8 pad88[0x12C - 0x88];
    /* 0x12C */ s32 unk12C;
} Level;

typedef struct Model
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Model *next;
    /* 0x18 */ u8 pad18[0x54 - 0x18];
    /* 0x54 */ void *h54;
    /* 0x58 */ u8 *data;
    /* 0x5C */ u8 *anim;
    /* 0x60 */ void *h60;
} Model;

typedef struct Piece
{
    /* 0x00 */ struct Piece *next;
    /* 0x04 */ u8 pad4[0x48 - 0x4];
    /* 0x48 */ s32 ptr;
} Piece;

typedef struct Part
{
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ struct Part *next;
    /* 0x20 */ u8 pad20[0x6C - 0x20];
    /* 0x6C */ Piece *pieces;
} Part;

typedef struct HList
{
    /* 0x00 */ struct HList *next;
    /* 0x04 */ u8 pad4[0x8 - 0x4];
    /* 0x08 */ struct HNode *first;
    /* 0x0C */ struct HNode *last;
} HList;

typedef struct HNode
{
    /* 0x00 */ struct HNode *next;
    /* 0x04 */ struct HNode **pprev;
    /* 0x08 */ HList *list;
    /* 0x0C */ u8 padC[0x1C - 0xC];
    /* 0x1C */ void *h1C;
    /* 0x20 */ void *h20;
    /* 0x24 */ u8 pad24[0x44 - 0x24];
    /* 0x44 */ s32 flags;
} HNode;

typedef struct HUser
{
    /* 0x00 */ struct HUser *next;
    /* 0x04 */ u8 pad4[0x24 - 0x4];
    /* 0x24 */ HNode *node;
} HUser;

typedef struct HItem
{
    /* 0x00 */ struct HItem *next;
    /* 0x04 */ struct HItem **pprev;
} HItem;

typedef struct Busy
{
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ s32 mode;
    /* 0x08 */ u8 pad8[0x28 - 0x8];
    /* 0x28 */ s32 busy;
} Busy;

extern Level *D_800CDC6C;
extern Busy *D_800CCE34;
extern HList *D_800CCFE4;
extern HItem *D_800CCFE8;
extern HUser *D_800CCFF0;
extern HUser *D_800CDDB0;
extern SVECTOR D_800CDF30;
s32 func_80052BB8(void);
s32 func_80052C6C(void);
s32 func_8009B540(void);
s32 func_8009B56C(void);
s32 func_8009C24C(void *h, void *a, void *b, void *c);
Cell *func_8006CA64(s32 x, s32 z, Level *l);

#endif /* OBJECTS_H */
