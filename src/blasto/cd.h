#ifndef CD_H
#define CD_H

/*
 * cd.c: CD-ROM access and asynchronous file loads.
 */

#include "blasto.h"
#include "psyq.h"

typedef struct Owner
{
    /* 0x00 */ u8 unk0[0x48];
    /* 0x48 */ u32 flags;
} Owner;

typedef struct Script
{
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ Owner *volatile owner;
    /* 0x14 */ u8 unk14[0x40 - 0x14];
    /* 0x40 */ s32 result;
} Script;

typedef struct Entry
{
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u32 flags;
    /* 0x10 */ u8 b10;
    /* 0x11 */ u8 b11;
    /* 0x12 */ u8 b12;
    /* 0x13 */ u8 b13;
    /* 0x14 */ u8 unk14[4];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 unk1A[0x28 - 0x1A];
} Entry; /* size 0x28 */

typedef struct Handle
{
    /* 0x00 */ struct Handle *prev;
    /* 0x04 */ struct Handle *next;
    /* 0x08 */ u8 sym;
    /* 0x09 */ u8 sym2;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 bits[5];
    /* 0x10 */ s32 *unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
} Handle;

typedef struct Flags
{
    /* 0x00 */ u8 unk0[0x50];
    /* 0x50 */ u8 *flags;
} Flags;

typedef struct Body
{
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ struct Body *next;
    /* 0x20 */ u8 unk20[0x24 - 0x20];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 unk28[0x48 - 0x28];
    /* 0x48 */ Flags *unk48;
    /* 0x4C */ u8 unk4C[0x60 - 0x4C];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ Pad64 *unk64;
    /* 0x68 */ u8 unk68[0x110 - 0x68];
    /* 0x110 */ u32 unk110;
    /* 0x114 */ u32 unk114;
    /* 0x118 */ u8 unk118[0x1E4 - 0x118];
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ u8 unk1F0[0x1F4 - 0x1F0];
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ u8 unk200[0x204 - 0x200];
    /* 0x204 */ u16 unk204;
    /* 0x206 */ s16 unk206;
    /* 0x208 */ u8 unk208[0x20A - 0x208];
    /* 0x20A */ s16 unk20A;
    /* 0x20C */ u8 unk20C[0x20E - 0x20C];
    /* 0x20E */ s16 unk20E;
    /* 0x210 */ u8 unk210[0x214 - 0x210];
    /* 0x214 */ s32 unk214;
    /* 0x218 */ s32 unk218;
    /* 0x21C */ s32 unk21C;
    /* 0x220 */ u8 unk220[0x224 - 0x220];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ s32 unk228;
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ u8 unk230[0x35C - 0x230];
    /* 0x35C */ s32 unk35C;
    /* 0x360 */ u8 unk360[0x364 - 0x360];
    /* 0x364 */ s32 unk364;
    /* 0x368 */ u8 unk368[0x3EE - 0x368];
    /* 0x3EE */ s16 unk3EE;
    /* 0x3F0 */ u8 unk3F0[0x470 - 0x3F0];
    /* 0x470 */ s16 unk470;
    /* 0x472 */ u8 unk472[0x47C - 0x472];
    /* 0x47C */ s16 unk47C;
    /* 0x47E */ u8 unk47E[0x482 - 0x47E];
    /* 0x482 */ s16 unk482;
} Body;

typedef struct Chain
{
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ struct Chain *next;
    /* 0x0C */ u8 unkC[8];
    /* 0x14 */ struct Chain *child;
    /* 0x18 */ u8 unk18[0x32 - 0x18];
    /* 0x32 */ u16 unk32;
} Chain;

typedef struct FileBuf
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ CdlFILE file;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
} FileBuf;

typedef struct Level
{
    /* 0x00 */ u8 unk0[0x38];
    /* 0x38 */ Flags *unk38;
    /* 0x3C */ u8 *unk3C;
    /* 0x40 */ Handle *unk40;
    /* 0x44 */ u8 unk44[0x50 - 0x44];
    /* 0x50 */ Entry *entries;
    /* 0x54 */ u8 unk54[0x1E4 - 0x54];
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ u8 unk1F0[0x22C - 0x1F0];
    /* 0x22C */ u16 unk22C;
    /* 0x22E */ u16 unk22E;
    /* 0x230 */ u16 unk230;
} Level;

typedef struct Node
{
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ NodeSrc *unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ void (*unk14)(s32, s32);
    /* 0x18 */ s32 unk18;
    /* 0x1C */ void (*unk1C)(s32, s32);
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ struct Node *next;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
} Node;

typedef struct Entry24
{
    /* 0x00 */ void *unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} Entry24; /* size 0x18 */

typedef struct Ctx
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20[0x3C - 0x20];
    /* 0x3C */ u16 unk3C;
    /* 0x3E */ u16 unk3E;
    /* 0x40 */ u16 unk40;
    /* 0x42 */ u8 unk42[0x44 - 0x42];
    /* 0x44 */ Tree *unk44;
    /* 0x48 */ Body *unk48;
    /* 0x4C */ u8 unk4C[0x54 - 0x4C];
    /* 0x54 */ Body *unk54;
    /* 0x58 */ Player *unk58;
    /* 0x5C */ u8 unk5C[0x60 - 0x5C];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ u8 unk64[0x84 - 0x64];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 unk88[0x90 - 0x88];
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 unk94[0xB4 - 0x94];
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ s32 unkC0;
    /* 0xC4 */ u8 unkC4[0x170 - 0xC4];
    /* 0x170 */ s32 unk170;
    /* 0x174 */ u8 unk174[0x184 - 0x174];
    /* 0x184 */ s32 unk184;
    /* 0x188 */ u8 unk188[0x1C8 - 0x188];
    /* 0x1C8 */ s32 unk1C8;
    /* 0x1CC */ u8 unk1CC[0x1F0 - 0x1CC];
    /* 0x1F0 */ s32 unk1F0;
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ u8 unk200[0x260 - 0x200];
    /* 0x260 */ s32 unk260;
    /* 0x264 */ u8 unk264[0x2E0 - 0x264];
    /* 0x2E0 */ s32 unk2E0;
    /* 0x2E4 */ u8 unk2E4[0x310 - 0x2E4];
    /* 0x310 */ s32 unk310;
    /* 0x314 */ u8 unk314[0x328 - 0x314];
    /* 0x328 */ s32 unk328;
} Ctx;

#ifdef PLATFORM_PC
/* No global register variables on PC: an ordinary global instead. */
extern Script *script;
#else
register Script *script asm("s7");
#endif

#define ARG(i) (((s32 *)SCRATCHPAD_ADDR(0))[(i) * 7 + 2])

extern Level *D_800CDC64;

extern Ctx *D_800CDC9C;

extern char D_800CE008[];

extern const char D_80034DD8[];

extern Entry24 D_801F3CE8[];

s32 func_80050BAC(s32 a, s32 b, s32 c, s32 d);

s32 func_80050B44(s32 a);

void func_800512E8(void *p);

s32 func_80052A40();

void func_800516DC(s32 a);

s32 func_80051B88(s32 a, s32 b, s32 c, void (*fn)(s32, s32), s32 d, s32 e, s32 f, s32 g, s32 h, char *name, s32 line,
                  s32 i, s32 j);

void func_8007CC08(void);

extern const char D_80034DCC[];

void func_8003C8CC(s32 a, void *b);

void func_8009BD9C(void *p);

void func_80051340(void);
FileBuf *func_80051360(char *name);
s32 func_800513F0(void);
s32 func_800513FC(char *name);
void func_80051440(char *file, s32 line, char *func);
void func_800520AC(s32 a);
void func_80051E0C(u8 status, u8 *result);
void func_800525E4(u8 *a, s32 b, s32 c);
void func_80051488(void);
void func_80051628(void);
s32 func_80097FE0(void);
s32 func_80097FEC(void);
void func_80052188(void);
extern s32 D_800CCE68;
extern s32 D_800CCE30;
void func_800524A0(u8 status, u8 *result);
void func_80052520(s32 a);
void func_800526D0(s32 a, void (*fn)(s32, s32), s32 b, s32 c);
void func_800528C8(void);
void func_800528D0(void);
s32 func_80052980(void);
char *func_80052990(s32 a, s32 b);
void func_80052A38(s32 *p);
s32 func_80052BB8(void);
s32 func_80052C10(s32 a);
s32 func_80052C6C(void);
s32 func_80052CA4(void);
void func_80053180(Script *s);
s32 func_80053188(void);
s32 func_80053190(void);
void func_80053198(Chain *c0, s32 inc);
s32 func_80053230(void);
s32 func_80053264(void);
Tree *func_8005326C(Tree *head, Tree *target);
s32 func_800532DC(void);
s32 func_800532FC(void);
s32 func_80053334(void);
s32 func_80053370(void);
s32 func_800533A8(void);
s32 func_800533E0(void);
s32 func_80053418(void);
s32 func_80053450(void);
s32 func_80053490(void);
s32 func_800534CC(void);
s32 func_8005350C(void);
s32 func_80053544(void);
s32 func_8005354C(void);
s32 func_80053554(void);
s32 func_8005355C(void);
s32 func_80053564(void);
s32 func_8005356C(void);
s32 func_80053574(void);
s32 func_8005357C(void);
s32 func_80053584(void);
s32 func_8005358C(void);
s32 func_80053594(void);
s32 func_8005359C(void);
s32 func_800535A4(void);
s32 func_800535AC(void);
s32 func_800535B4(void);
s32 func_800535BC(void);
s32 func_800535C4(void);
s32 func_800535CC(void);
s32 func_800535D4(void);
s32 func_800535DC(void);
s32 func_800535E4(void);
s32 func_800535EC(void);
void func_800535F4(void);

#define NEXT14(p) (*(u8 **)((p) + 0x14))

extern u8 D_801F20E0[];
extern u8 *D_800CDC6C;
extern u8 *D_800CD228;
extern char D_800CCE7C[];
extern const char D_80034DE8[];
extern char D_800CCE80[];
extern s32 D_800CCE1C;
extern s32 D_800CCE6C;

extern s32 func_8009BD2C();
extern s32 func_8003DEC4();
extern void func_80063528();
extern u8 *func_80054A9C();

typedef struct LoadReq
{
    u8 *owner;
    void (*fn)();
    char *name;
    s32 unkC;
    s32 tag;
    s32 offset;
} LoadReq;

typedef struct LoadJob
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} LoadJob;

void func_80052DB4(u8 *data, LoadReq *req, LoadJob *job);
void func_80052F70(s32 a, s32 *b);
extern Node *D_800CCE34;

#endif /* CD_H */
