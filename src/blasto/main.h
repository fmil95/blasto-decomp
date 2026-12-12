#ifndef MAIN_H
#define MAIN_H

/*
 * main.c: main loop, frame setup, loading screen and level/frontend start-up.
 */

#include "blasto.h"
#include "psyq.h"
#include "scriptapi.h"

extern char D_80034960[];

extern s32 D_800CDC40, D_800CDC44;
extern char *D_800BFB2C[];
extern void func_800671CC(char *name, s32 id);

extern char D_8003496C[];

typedef struct Node
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Node *next;
    /* 0x18 */ u8 pad18[0x78 - 0x18];
    /* 0x78 */ s32 id78;
    /* 0x7C */ s32 id7C;
} Node;

typedef struct OwnerBody
{
    /* 0x000 */ u8 pad0[0x1F4];
    /* 0x1F4 */ VECTOR pos;
} OwnerBody;

typedef struct Owner
{
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ struct Entry *list;
    /* 0x04C */ u8 pad4C[0x54 - 0x4C];
    /* 0x054 */ OwnerBody *unk54;
    /* 0x058 */ u8 pad58[0x60 - 0x58];
    /* 0x060 */ s32 frame;
    /* 0x064 */ u8 pad64[0xA4 - 0x64];
    /* 0x0A4 */ s32 unkA4;
    /* 0x0A8 */ s32 unkA8;
    /* 0x0AC */ u8 padAC[0x12C - 0xAC];
    /* 0x12C */ s16 rot[3];
    /* 0x132 */ u8 pad132[0x144 - 0x132];
    /* 0x144 */ s16 fadeR;
    /* 0x146 */ s16 fadeG;
    /* 0x148 */ s16 fadeB;
    /* 0x14A */ s16 fadeMode;
    /* 0x14C */ u8 pad14C[0x1C0 - 0x14C];
    /* 0x1C0 */ s32 track;
    /* 0x1C4 */ s32 prevTrack;
    /* 0x1C8 */ u8 pad1C8[0x2EC - 0x1C8];
    /* 0x2EC */ s32 rot32[3];
    /* 0x2F8 */ s32 unk2F8;
    /* 0x2FC */ s32 unk2FC;
    /* 0x300 */ s32 unk300;
    /* 0x304 */ u8 pad304[0x30C - 0x304];
    /* 0x30C */ s32 unk30C;
} Owner;

/* Checkpoint record applied by func_8003A4E0. */
typedef struct Checkpoint
{
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ struct Checkpoint *next;
    /* 0x018 */ u8 pad18[0x78 - 0x18];
    /* 0x078 */ s32 id78;
    /* 0x07C */ u8 pad7C[0x84 - 0x7C];
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u8 pad88[0xA0 - 0x88];
    /* 0x0A0 */ s32 unkA0;
    /* 0x0A4 */ u8 padA4[0x10C - 0xA4];
    /* 0x10C */ s32 rot[3];
    /* 0x118 */ s32 track;
    /* 0x11C */ VECTOR pos;
    /* 0x12C */ s32 valid;
} Checkpoint;

typedef struct Entry
{
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ struct Entry *next;
    /* 0x020 */ u8 pad20[0x138 - 0x20];
    /* 0x138 */ s32 ref[3];
} Entry;

extern Node *D_800CDC6C;

extern Owner *D_800CDC9C;

extern struct Pool *D_800CDD9C;

extern struct Pool *D_800CDE48;

extern struct Pool *func_8003C79C(s32 size, s32 count);

extern s32 func_80079614(void);

extern u8 D_800CCBD4[];

extern char *func_80052990(char *a, u8 *b);

extern void *func_80050E50(char *name);

extern s32 *func_8003E838(void *a);

extern void func_80037C1C(s32 r, s32 g, s32 b);

extern u8 D_801FB411, D_801FB412, D_801FB413;
extern DISPENV D_801FB4C4;
extern s32 D_800CCC98;

extern void func_80051440(u8 *a, s32 b, char *c);

extern u8 D_800CCBF4[];

extern void func_8003A018(Node *n);

typedef struct PadMap
{
    u32 mask;
    s32 code;
} PadMap;

extern PadMap D_800BFC50[];

extern u32 D_800CDE80;

extern u32 D_800CDC08;

extern void func_8006371C(void *a, s32 b, u32 c);

void func_800385A0(CdlFILE *fp, char *name);
void func_800385C0(void);
void func_80038984(void);
void func_80038A18(void);
void func_80039FA8(s32 id);
Node *func_8003A424(s32 id);
Node *func_8003A460(char *name);
void func_8003B468(void);
void func_8003B598(void);
Node *func_8003B5A0(s32 id);
s32 func_8003B5DC(s32 id);
void func_8003B798(void);

typedef struct Obj
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Obj *next;
    /* 0x18 */ struct Obj *prev;
    /* 0x1C */ void *owner;
    /* 0x20 */ void *f20;
    /* 0x24 */ s32 f24;
    /* 0x28 */ u8 *tab;
    /* 0x2C */ s32 f2C;
    /* 0x30 */ s32 f30;
    /* 0x34 */ s32 f34;
    /* 0x38 */ s32 f38;
    /* 0x3C */ s32 f3C;
    /* 0x40 */ void *f40;
    /* 0x44 */ void *f44;
    /* 0x48 */ s32 f48;
    /* 0x4C */ void *f4C;
    /* 0x50 */ void *f50;
    /* 0x54 */ s32 f54;
    /* 0x58 */ s32 f58;
    /* 0x5C */ u8 pad5C[4];
    /* 0x60 */ s32 f60;
    /* 0x64 */ s32 f64;
    /* 0x68 */ u8 pad68[0x78 - 0x68];
    /* 0x78 */ s32 id;
    /* 0x7C */ s32 serial;
    /* 0x80 */ s32 f80;
    /* 0x84 */ s32 f84;
    /* 0x88 */ s32 f88;
    /* 0x8C */ s32 f8C;
    /* 0x90 */ u8 pad90[4];
    /* 0x94 */ s32 f94, f98;
    /* 0x9C */ u8 pad9C[0x108 - 0x9C];
    /* 0x108 */ s32 f108;
    /* 0x10C */ u8 pad10C[0x12C - 0x10C];
    /* 0x12C */ s32 f12C;
} Obj;
extern char D_800CCC40[];
extern char D_800CCC48[];
extern Pool *D_800CCE04, *D_800CDC2C, *D_800CCFD4, *D_800CCFD8;
extern Pool *D_800CCFDC, *D_800CCFE0, *D_800CD220, *D_800CD224, *D_800CCC84;
extern Pool *D_800CCC80, *D_800CD2E4;
extern u8 *D_800CDCC4;
extern POLY_FT4 D_800CDF68[2];
extern s32 D_800CCCC4;
extern u8 D_24700[];
extern void func_800404DC(u_long *ot);
extern void func_800528C8(void);
extern char D_80034988[], D_80034994[];
extern u8 D_800CCBE4[], D_800CCBFC[], D_800CCC04[], D_800CCC0C[], D_800CCC14[];
extern u8 D_800C4CE4[];
extern u8 D_800C4CE8;
extern s16 D_80010018, D_8001001C, D_80010020;
extern s32 D_80010024, D_80010028;
extern s32 D_800CDC4C, D_800CD148, D_800CDDAC;
extern u8 D_800CCC54[];
extern MATRIX D_800D4148, D_801F85D8;
extern u16 D_801F85DA, D_801F85DC, D_801F85DE, D_801F85E0, D_801F85E2;
extern u16 D_801F85E4, D_801F85E6, D_801F85E8;
extern VECTOR D_800BFC40;
extern void func_8009B540(void);
extern void func_8003FBF8(u8 *e, s32 a);
extern u8 *func_8003ECC0(char *name);
extern long func_8003B7E8();
extern void func_8003EE40();
extern void func_80042174();
extern void func_8004A4A0();
extern void func_8007CC18();
extern void func_80040168();
extern void func_8006127C();
extern void func_8009CAB0();
extern void func_8003DAE0();
extern void func_8003B648();
extern void func_80051340();
extern void func_800987D8();
extern void func_8003B798();
extern void func_8007627C();
extern void func_80038984();
extern void func_800380C8();
extern void func_800729E0();
extern void func_80070F40();
extern void func_800A65EC();
extern void func_8004D5B8();
extern void func_80062D60();
extern void func_80062E80();
extern u8 *func_8003F728();
extern void func_80079E88();
extern void func_8005398C();
extern void func_800A617C();
extern void func_80066D08();
extern void func_800A1180();
extern void func_800A11CC();
extern void func_80076EB8();
extern void func_8003C3A8();
extern void func_8003C8CC();
extern void func_8003CAF4();
extern void func_800512E8();
extern void func_800549A8();
extern void func_800566B8();
extern void func_800578C8();
extern char D_8003480C[];
extern char D_800CCB7C[];
extern s32 D_800CD030;
extern void func_80040CE8(void);
void func_8003A4E0(Checkpoint *r);
void func_8003A5F0(void);
extern void func_80063878();
extern void func_80067804();
extern void func_8006B390();
extern void func_8009BD9C();
extern void *func_8009BDC0(s32 size, s32 n);
extern void func_800A5588(Obj *o);

/* A colour passed by value (the background colour, see bground.c). */
typedef struct BgColor
{
    s32 r, g, b, pad;
} BgColor;

void func_8006A0E4(BgColor c);

extern s32 D_800CDCEC;
extern s32 D_800100B8;
extern s32 D_80010008;
char *func_80098B8C(char *path);
char *func_80098C70(char *s);
char *func_80098CD0(char *path);
extern char *D_800BFC1C[];
extern char D_800348B0[];
extern char D_800348CC[];
extern char D_800348E0[];
extern char D_800348F4[];
extern char D_80034904[];
extern char D_8003491C[];
extern char D_80034934[];
extern char D_8003494C[];
extern char D_800CCBD8[];
extern char D_800CCBDC[];
extern char D_800CCBE0[];
extern char D_800CCBEC[];

typedef struct Portal
{
    char nameA[12];
    char nameB[12];
    s16 kind;
    s16 radius;
} Portal;

extern Portal D_801FBE88[50];
extern s32 D_800CCD14;
extern char *D_800BFB50[];
s32 func_80055888(char *name);
void func_80067FC4(Obj *o);
void func_800516DC(s32 a);
void func_80052A40(void);
void func_8003AE68(void);

#endif /* MAIN_H */
