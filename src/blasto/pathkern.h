#ifndef PATHKERN_H
#define PATHKERN_H

/*
 * pathkern.c: loader for the MODULES\*.gp script modules.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <strings.h>
#include <stdio.h>
#include "scriptapi.h"

struct GpThread;

typedef struct ScriptNode
{
    u8 unk0[8];
    struct ScriptNode *unk8;
    s32 unkC;
    s32 unk10;
} ScriptNode;

typedef struct ListNode
{
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

extern u8 *D_800CDC64;

extern u8 *D_800CCE34;

void func_8006371C();

/* One entry of a path file's directory. */
typedef struct PathEntry
{
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
    /* 0x08 */ char name[8];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} PathEntry; /* size 0x1C */

u8 *func_800622F0(u8 *a0, char *a1);

extern const char D_800350B8[];

extern const char D_800350C8[];
extern const char D_800350D4[];
extern void func_80061E6C();

s32 func_80050BAC(char *a0, s32 a1, s32 a2, s32 a3);

void func_80051B88();

void func_80067880(void);

extern char D_800CE0A8[];

extern char D_800CD000[];

void func_800639D8(struct GpThread *thread);

typedef struct Block
{
    struct Block *next;
    s32 unk4;
    s32 items[1]; /* items[0] is the number of entries */
} Block;

s32 *func_8006308C();

/* Linked game object. */
typedef struct Obj Obj;

struct Obj
{
    /* 0x00 */ Obj *next;
    /* 0x04 */ Obj *first;
    /* 0x08 */ Obj *unk8;
    /* 0x0C */ u8 unkC[0x14 - 0xC];
    /* 0x14 */ Obj *child;
    /* 0x18 */ u8 unk18[0x68 - 0x18];
    /* 0x68 */ u32 flags2;
};

#define OBJ_FLAGS(o) (*(u32 *)((u8 *)(o) + 0x48))

#define OBJ_COUNT32(o) (*(u16 *)((u8 *)(o) + 0x32))

#define OBJ_COUNT38(o) (*(u16 *)((u8 *)(o) + 0x38))

#define OBJ_COUNT(o) (*(u16 *)((u8 *)(o) + 0x4A))

typedef struct Entity Entity;

/* Global game state records (D_800CDC6C list, D_800CDC9C singleton). */
typedef struct Game6C Game6C;

struct Game6C
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ Game6C *next;
    /* 0x18 */ u8 unk18[0x78 - 0x18];
    /* 0x78 */ s32 unk78;
    /* 0x7C */ u8 unk7C[0x88 - 0x7C];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ u8 unk8C[0xA0 - 0x8C];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ u8 unkA4[0x10C - 0xA4];
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ s32 unk110;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
};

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
    /* 0x0AC */ u8 unkAC[0x110 - 0xAC];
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

/* Object that holds a pair of linked references (offsets 0x358..0x364). */
typedef struct LinkHolder
{
    /* 0x000 */ u8 unk0[0x358];
    /* 0x358 */ s32 unk358;
    /* 0x35C */ s32 unk35C;
    /* 0x360 */ u8 *unk360;
    /* 0x364 */ u8 *unk364;
} LinkHolder;

/* Node in a doubly linked child list. */
typedef struct Node Node;

struct Node
{
    /* 0x00 */ u8 unk0[0x28];
    /* 0x28 */ Node *unk28;
    /* 0x2C */ u8 unk2C[0x3C - 0x2C];
    /* 0x3C */ Node *parent;
    /* 0x40 */ Node *next;
    /* 0x44 */ Node *prev;
};

/* Asynchronous load request and its completion flag. */
typedef struct LoadReq
{
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk4[0x14 - 0x4];
    /* 0x14 */ s32 offset;
} LoadReq;

typedef struct LoadDone
{
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s32 done;
} LoadDone;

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

extern s32 D_800CCCC8;

extern s32 D_800CCCD8;

extern Game9C *D_800CDC9C;

extern void func_800529D8();

void func_80061F94(void *a);

void *func_8004E24C(u8 *a, s32 semi, s32 r, s32 g, s32 b, s32 f);

typedef struct Slot
{
    /* 0x00 */ s32 w0;
    /* 0x04 */ s32 w4;
    /* 0x08 */ s16 h8;
    /* 0x0A */ s16 type;
    /* 0x0C */ s32 wC;
} Slot; /* size 0x10 */

extern Slot D_801F6148[];

void func_800626B0();

extern char D_800CD010[];

extern char D_800CD008[];

extern char D_800CD018[];

extern char D_800CD020[];

void func_8003E838(s32 a);

extern char D_800CD028[];

void func_8009BEA4(char *s);

extern const char D_80035164[];

extern s32 D_801F7220[];

s32 *func_80062540();

extern s32 *func_8009BDC0();

u8 *func_80064EBC(void *a, void *b, s32 c);

extern s16 D_800100B6;

void func_80064484(Script *s);

void *func_80063754(u8 *a, void *b, s32 c, s32 d, void *e, s32 f);

void func_800647C0(Script *s, s32 a);

Obj *func_80062F0C(s32 a, void *b);

extern s32 *func_80062F9C();

void func_80061270(s32 a);

void func_80040DA0(s32 a);

u8 *func_8006276C(void *a, s32 b, s32 c);

extern Game6C *D_800CDC6C;

s32 func_8006665C(void *a, s32 b, u8 *c, void *d);

extern void func_8003C8CC();

extern void func_8009BD9C();

s32 func_8003ED60(void *a);

u8 *func_8003DEC4(s32 a);

void func_8006659C(Entity *a);

extern s32 D_800100B8;

u8 *func_80062114(char *a0, char *a1);
void func_80062210(u8 *a0, ListNode *a1);
void func_80062474(u8 *a0);
void func_80062520(u8 *a0, char *a1);
void *func_80062610(ScriptNode *a0);
void func_80062648(u8 *a0, ListNode *a1);
void func_80062750(void);
void func_80062758(s32 *a0);
s32 func_80062904(u8 **a0);
s32 func_80062988(Block **a0, s32 a1);
u8 *func_800629E4(Block **a0, s32 a1);
void func_80062A54(u8 *a0);
s32 func_8004D5C0(s32 a, s32 b, s32 c);
void func_8004D5C8(s32 a);
s32 func_80062D60(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80062E50(u8 *a0, s32 a1, ...);
void func_800632C4(u8 *a0);
void func_800635FC(u8 *a0, s32 id, s32 n, s32 *args);
void func_80063878(u8 *a0);
char *func_80063918(u8 *a0, char *a1);
void func_800639A8(void);
void func_800639B0(void);
void func_800639B8(void);
s32 func_800642EC(void);
void func_800642F4(void);
s32 func_800643BC(void);
s32 func_8006447C(void);
s32 func_800645A0(void);
s32 func_800645C0(void);
s32 func_800645E0(void);
s32 func_80064694(void);
s32 func_80064718(void);
void func_8006475C(void);
s32 func_80064764(void);
s32 func_800647B0(void);
s32 func_800647B8(void);
s32 func_800648F0(void);
s32 func_80064914(void);
s32 func_80064938(void);
s32 func_8006498C(void);
s32 func_800649D8(void);
s32 func_80064A0C(void);
s32 func_80064A58(void);
s32 func_80064AA4(void);
s32 func_80064AAC(void);
void func_80064B30(u8 *p, s32 n);
s32 func_80064BC4(void);
s32 func_80064C3C(void);
void func_80064D70(void);
s32 func_80064D9C(void);
s32 func_80064DE8(void);
s32 func_80064FB8(void);
s32 func_80064FEC(void);
s32 func_8006500C(void);
s32 func_80065080(void);
s32 *func_800650F4(s32 n);
void func_80065154(s32 *p);
s32 *func_800651B8(s32 a);
s32 func_800651F0(void);
s32 func_80065220(void);
s32 func_80065258(void);
s32 func_800652AC(void);
void func_8006537C(Game6C *a);
void func_800653E8(Game6C *a);
void func_80065458(Game6C *a);
void func_800654E0(Game6C *a);
s32 func_8006552C(void);
s32 func_80065558(void);
s32 func_80065584(void);
s32 func_800655B0(void);
s32 func_800655DC(void);
s32 func_80065608(void);
s32 func_80065634(void);
s32 func_80065660(void);
s32 func_8006568C(void);
s32 func_800656B4(void);
void func_800656DC(Obj *p);
void func_80065744(Obj *p);
void func_800657C0(Obj *p, s32 b, s32 c);
void func_8006581C(Obj *p);
s32 func_80065864(void);
s32 func_800658C0(void);
s32 func_80065908(void);
s32 func_80065950(void);
s32 func_8006597C(void);
s32 func_800659D8(void);
s32 func_80065A1C(void);
s32 func_80065A68(void);
void func_80065C18(Obj *a, s32 b);
s32 func_80065C74(void);
s32 func_80065CA0(void);
s32 func_80065CCC(void);
s32 func_80065D14(void);
s32 func_80065D3C(void);
s32 func_80065D54(void);
s32 func_80065D90(void);
void func_80065D98(void);
void func_80065DA0(void);
void func_80065DA8(void);
s32 func_80065E14(void);
s32 func_80065E90(void);
s32 func_80065EA8(void);
s32 func_80065EF8(void);
s32 func_80065F84(void);
s32 func_80066004(void);
s32 func_80066030(void);
s32 func_80066474(void);
s32 func_800664A0(void);
s32 func_80066514(void);
Obj *func_8006651C(char *a, s32 b);
void func_800667A0(Node *n);
s32 func_80066840(void);
s32 func_80066868(void);
s32 func_800668AC(void);
s32 func_800668D8(void);
s32 func_80066A44(void);
s32 func_80066AD8(void);
s32 func_80066BF8(void);
s32 func_80066C20(void);
s32 func_80066C28(void);
s32 func_80066C30(void);
s32 func_80066C38(void);
s32 func_80066C4C(void);
s32 func_80066C74(void);
void func_80066D08(void);
void func_800670F0(s32 a, LoadReq *b, LoadDone *c);

extern volatile s32 D_800100BC;

typedef struct Pair
{
    s32 v[2];
} Pair;
typedef struct ListBlock
{
    /* 0x00 */ struct ListBlock *next;
    /* 0x04 */ struct ListBlock *prev;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 keys[8];
    /* 0x2C */ s32 vals[8];
} ListBlock;
typedef struct SearchNode
{
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ struct SearchNode *next;
    /* 0x0C */ u8 unkC[0x14 - 0xC];
    /* 0x14 */ struct SearchNode *child;
    /* 0x18 */ u8 unk18[0x38 - 0x18];
    /* 0x38 */ s32 key0;
    /* 0x3C */ s32 key1;
} SearchNode;
typedef struct ScriptInst ScriptInst;
struct ScriptInst
{
    /* 0x00 */ ScriptInst *next;
    /* 0x04 */ ScriptInst *prev;
    /* 0x08 */ ScriptInst *unk8;
    /* 0x0C */ ScriptInst *unkC;
    /* 0x10 */ ScriptInst *unk10;
    /* 0x14 */ ScriptInst *unk14;
    /* 0x18 */ ScriptInst **link;
    /* 0x1C */ ScriptInst **unk1C;
    /* 0x20 */ u8 unk20[0x28 - 0x20];
    /* 0x28 */ ScriptInst *owner;
    /* 0x2C */ u8 unk2C[0x32 - 0x2C];
    /* 0x32 */ u16 unk32;
    /* 0x34 */ u8 unk34[0x3C - 0x34];
    /* 0x3C */ void *unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ u8 unk48[2];
    /* 0x4A */ u16 unk4A;
    /* 0x4C */ u8 *unk4C;
    /* 0x50 */ u8 unk50[0x64 - 0x50];
    /* 0x64 */ s32 unk64;
    /* 0x68 */ u32 unk68;
};
typedef struct ScriptPair
{
    s32 a;
    s32 b;
} ScriptPair;
typedef struct Quad
{
    s32 v[4];
} Quad;
typedef struct HpEntity
{
    /* 0x000 */ u8 unk0[0x3E4];
    /* 0x3E4 */ s16 hp;
} HpEntity;
typedef struct EntityLink
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ struct EntityLink *next;
    /* 0x18 */ struct EntityLink *prev;
    /* 0x1C */ u8 unk1C[0x28 - 0x1C];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 unk2C[0xA0 - 0x2C];
    /* 0xA0 */ s16 unkA0;
} EntityLink;
typedef struct NodeGroup
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ struct NodeGroup *next;
    /* 0x18 */ struct NodeGroup *prev;
    /* 0x1C */ char name[8];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ Node *unk28;
    /* 0x2C */ u8 unk2C[0x5C - 0x2C];
    /* 0x5C */ Game9C *unk5C;
    /* 0x60 */ u8 unk60[0xA4 - 0x60];
} NodeGroup;
typedef struct GroupNode
{
    /* 0x00 */ u8 unk0[0x3C];
    /* 0x3C */ NodeGroup *parent;
    /* 0x40 */ Node *next;
    /* 0x44 */ Node *prev;
} GroupNode;
extern char D_800CCFF8[];

extern s32 D_800CDD1C;
extern u32 *D_800CDCC4;
extern char *D_800BFB2C[];
extern char D_800CD034[];
extern u8 D_800C09AC[];
extern const char D_80035190[];

extern u8 *func_8003F728();
extern void func_8004BE64();
extern void func_8003FBF8();
extern void func_8004FD0C();

#endif /* PATHKERN_H */
