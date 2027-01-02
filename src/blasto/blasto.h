#ifndef BLASTO_H
#define BLASTO_H

/* Declarations shared by the BLASTO.EXE modules. */

#include "common.h"
#include "psyq.h"
#ifdef PLATFORM_PC
/* PsyQ's rand, also for the files that call it without including rand.h:
 * on PC those would get the C library's. */
#include <rand.h>
#endif

/*
 * Low RAM, 0x80010000-0x80034800: the boot parameter block, then the two
 * primitive buffers (D_24700 bytes, a size that comes from the link), which
 * the game also uses to load and save records. LOWRAM(addr) is the address
 * `addr` of that region; on PC the overlay owns the region as D_80010000.
 */
#ifdef PLATFORM_PC
extern u8 D_80010000[];
#define LOWRAM(addr) ((u32)D_80010000 + ((addr) - 0x80010000))
#define D_24700      ((u8 *)0x24700)
#else
#define LOWRAM(addr) (addr)
#endif
#define PRIM_BUFFERS ((u8 *)LOWRAM(0x80010100))

/*
 * Hor+ on PC (display=horplus): the screen is wider than 0x200 pixels, by
 * pc_side at each side. The game's coordinates do not move: 0 to 0x200 stay
 * the 4:3 middle, and what fills the screen goes from SCREEN_LEFT to
 * SCREEN_RIGHT. The wide view needs more primitives than fit in low RAM, so
 * it has buffers of its own (blasto_pc.c).
 */
#ifdef PLATFORM_PC
extern s32 pc_side;
extern u32 pc_prim_size;
u8 *pc_prim_buffer(s32 i);
void pc_wide_envs(void);
void pc_draw_offset(s32 i, s32 *x, s32 *y);
#define SCREEN_LEFT    (-pc_side)
#define SCREEN_RIGHT   (0x200 + pc_side)
#define PRIM_BUFFER(i) pc_prim_buffer(i)
/* The ordering table slot, in bytes, for a depth: with stable 3D the far ones
 * are in a table of their own (blasto_pc.c). */
u32 pc_ot_slot(s32 at);
void pc_far_begin(void);
/* draw_distance in blasto.ini, with stable 3D: how much further away than on the PS1 the level fades; -1: it ends as on
 * the PS1. */
extern s32 pc_far;
#define OT_SLOT(at) pc_ot_slot(at)
#define PRIM_SIZE      ((s32)pc_prim_size)
/* A width in the view, as it would be if the view were 0x200 wide. */
#define VIEW_X(x) ((x) * 0x200 / (SCREEN_RIGHT - SCREEN_LEFT))
#else
#define SCREEN_LEFT    0
#define SCREEN_RIGHT   0x200
#define OT_SLOT(at) ((at) & 0x1FFC)
#define PRIM_BUFFER(i) ((u8 *)LOWRAM(0x80010100) + (s32)D_24700 / 2 * (i))
#define PRIM_SIZE      ((s32)D_24700 / 2)
#define VIEW_X(x)      (x)
#endif

/* The 24-bit link to primitive p in an ordering-table tag (what addPrim
 * stores); on PC an offset from psx_prim_base, as in libgpu.h. */
/* Arguments the PS1 code passes by leaving them in a register: the C calls
 * with fewer arguments than the callee takes, and the callee reads what the
 * caller left in a0-a3 (checked in the disassembly of each call). PC passes
 * them; on the PS1 these expand to nothing. */
#ifdef PLATFORM_PC
#define REG_ARG(x) x
#define REG_ARG_NEXT(x) , x
#else
#define REG_ARG(x)
#define REG_ARG_NEXT(x)
#endif

/* A pointer the PS1 code reads through without checking it for NULL: there
 * a NULL reads low kernel RAM. PC reads a zeroed page instead. */
#ifdef PLATFORM_PC
extern u8 pc_null_page[];
static __inline void *pc_nullsafe(void *p)
{
    return p != 0 ? p : (void *)pc_null_page;
}
#define NULLSAFE(type, p) ((type)pc_nullsafe((void *)(p)))
#else
#define NULLSAFE(type, p) (p)
#endif

/* Whether a value that holds either a small id or a pointer is a pointer:
 * PS1 RAM addresses (0x80xxxxxx) are negative as s32, PC addresses are not,
 * but never fall in the first 64 KiB. */
#ifdef PLATFORM_PC
#define PS1_PTR(x) ((u32)(x) >= 0x10000)
#else
#define PS1_PTR(x) ((s32)(x) < 0)
#endif

#ifdef PLATFORM_PC
#define OTLINK(p) psx_link(p)
#else
#define OTLINK(p) ((u32)(p) & 0xFFFFFF)
#endif

/*
 * Pointers kept in the low 24 bits of a word whose top byte holds flags (the
 * level grid's block words). On the PS1 the top byte of a RAM address is
 * always 0x80; on PC the pointer is kept as an offset from the start of the
 * overlay image (psx_prim_base), where the heap also lives. UNPTR24(0) is
 * the null value.
 */
#ifdef PLATFORM_PC
#define PTR24(p)   ((u32)((u8 *)(p) - psx_prim_base) & 0xFFFFFF)
#define UNPTR24(v) ((u32)(psx_prim_base + ((v) & 0xFFFFFF)))
#else
#define PTR24(p)   ((u32)(p) & 0xFFFFFF)
#define UNPTR24(v) (((v) & 0xFFFFFF) | 0x80000000)
#endif

extern char *D_800BFB50[];

typedef struct PoolItem
{
    /* 0x0 */ struct PoolItem *next;
    /* 0x4 */ struct PoolItem *prev;
} PoolItem;

typedef struct Pool
{
    /* 0x0 */ s32 count;
    /* 0x4 */ s32 size;
    /* 0x8 */ u8 *mem;
    /* 0xC */ PoolItem *free;
} Pool;

void *func_8003C85C();

extern s32 D_800CCC94;

typedef struct NameNode
{
    /* 0x0 */ struct NameNode *next;
    /* 0x4 */ struct NameNode *prev;
    /* 0x8 */ char name[8];
    /* 0x10 */ u8 pad10[0x18 - 0x10];
    /* 0x18 */ s32 f18;
    /* 0x1C */ u32 f1C;
    /* 0x20 */ u32 f20;
    /* 0x24 */ s32 f24;
    /* 0x28 */ s32 f28;
    /* 0x2C */ s32 f2C;
    /* 0x30 */ s32 f30;
} NameNode;

extern void func_8003D4CC(s32 a, s32 b, s32 c);

extern u8 D_801FB410[];

typedef struct Player
{
    /* 0x00 */ u8 unk0[0x394];
    /* 0x394 */ s16 unk394;
} Player;

typedef struct TreeInfo
{
    /* 0x00 */ u8 unk0[0x34];
    /* 0x34 */ s32 unk34;
} TreeInfo;

typedef struct Pad64
{
    /* 0x00 */ u8 unk0[0x58];
    /* 0x58 */ s32 unk58;
} Pad64;

typedef struct Tree
{
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ struct Tree *next;
    /* 0x18 */ struct Tree *unk18;
    /* 0x1C */ u8 unk1C[0x20 - 0x1C];
    /* 0x20 */ TreeInfo *unk20;
    /* 0x24 */ u8 unk24[0x28 - 0x24];
    /* 0x28 */ struct Tree *child;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 unk30[0x3C - 0x30];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u8 unk40[0x50 - 0x40];
    /* 0x50 */ struct Tree *unk50;
    /* 0x54 */ u8 unk54[0x84 - 0x54];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 unk88[0x3EE - 0x88];
    /* 0x3EE */ s16 unk3EE;
    /* 0x3F0 */ u8 unk3F0[0x470 - 0x3F0];
    /* 0x470 */ s16 unk470;
} Tree;

typedef struct NodeSrc
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ CdlFILE file;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
} NodeSrc;

extern s32 D_800CDEFC;

extern s32 D_800CCE08;

void func_8006F5A8(s32 a);

/* One entry (program/tone) of a sound bank. */
typedef struct BankEntry
{
    /* 0x00 */ u16 flags; /* low 5 bits: type */
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ s8 vab_tone;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12[6];
} BankEntry; /* size 0x18 */

/* A sound file loaded for streaming/playback. */
typedef struct SoundFile
{
    /* 0x00 */ s32 id;
    /* 0x04 */ char name[0x80];
    /* 0x84 */ s32 handle;
} SoundFile;

/* A music sequence (SEQ or SEP) that is open or being opened. */
typedef struct Seq
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 isSep;
    /* 0x06 */ s16 count; /* number of sequences in a SEP */
    /* 0x08 */ s32 bank;
    /* 0x0C */ s16 handle;
    /* 0x0E */ u8 unkE[2];
    /* 0x10 */ u8 data[1];
} Seq;

/* A loaded sound bank. */
typedef struct Bank
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ BankEntry *entries;
    /* 0x08 */ s32 vab;
    /* 0x0C */ u8 count;
} Bank;

s32 func_80096AE8(s16 access, s16 seq, s16 data);

#ifdef PLATFORM_PC
#define func_800B848C SsUtReverbOff
#else
void func_800B848C(void); /* libsnd (ut_roff.s) */
#endif

extern s32 *D_801F8868[16];

extern Seq *D_801F5970[6];

extern SoundFile *D_801F5930[6];

void func_80073B0C(s32 bank, s16 idx, s16 vol, s16 speed, s16 mode);

s32 func_80079364(char *);

void func_800799B0(s32, s32, s32, s32);

void func_80079B80(s32, s32, s32);

s16 *func_80079ABC(s32);

s32 func_8008810C(s32 a, s32 *v, u8 *b);

typedef struct Hdr16
{
    u8 unk0[0x10];
} Hdr16;

typedef struct Inner
{
    u8 unk0[0x60];
    s32 unk60;
    u8 unk64[0x1F4 - 0x64];
    s32 unk1F4;
    s32 unk1F8;
    s32 unk1FC;
    u8 unk200[0x23C - 0x200];
    SVECTOR unk23C;
    u8 unk244[0x364 - 0x244];
    s32 unk364;
    u8 unk368[0x3E4 - 0x368];
    s16 unk3E4;
} Inner;

typedef struct CardDirEntry
{
    char name[0x18];
    s32 unk18;
    u8 unk1C[0x28 - 0x1C];
} CardDirEntry;

void func_800A1864(s32 x, s32 y, char *fmt, ...);

extern u8 *D_800CCC74;

extern u8 D_800C42AC[];
extern s32 D_800CD150;
extern u8 *D_800CDD98;
extern s32 D_800CCD08;
extern s32 D_800CCD34;
typedef struct SndEntry
{
    u32 id : 8;
    u32 a : 12;
    u32 b : 12;
} SndEntry;
extern SndEntry D_801F28E0[];
extern s16 D_801F28E2[];
extern s32 D_800CDC18;
extern u8 D_800D4178[];
extern CardDirEntry D_801F3968[];
extern char D_800CCE54[];
extern s32 D_800CCE0C;

void func_80066900(s32 a);
s32 func_8004127C(s32 a, s32 b);
s32 func_8008CD6C(void);
void func_8008B460(void);
void func_800738D0(void);
void func_800754A4(void);
void func_800754D4(void);
s32 func_80079770(void);
void func_80067180(s32 a, s32 *b);
void func_8009CC44(void);
void func_8009C3A4(void);
void func_800618E0();
void func_80097E00(void);
void func_8008B4F8(void);
s32 func_80062C04();
void func_80097C60(void);
u8 *func_80062294(char *a0);
void func_80061F18(u8 *a0);
u8 *func_80061FF8(char *a0, char *a1);
void func_800620D4(s32 a0, u8 *a1);
void func_80062834();
void func_80073EAC(Bank *p, s16 a, s16 b, s16 c, s16 d);
s32 func_800756CC(void);
s32 func_8007574C(void);

/* Four characters packed into a little-endian word, as the sound bank ids are stored. */
#define ID4(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))

/* One entry of the per-level sound table D_800C15AC. */
typedef struct BlastoSongEntry
{
    /* 0x00 */ char name[0xC];
    /* 0x0C */ s32 ids[8];    /* sound banks, as ID4 words */
    /* 0x2C */ s32 count;     /* number of ids in use */
    /* 0x30 */ char mmd[0xC]; /* music file (%s%s.MMD) */
    /* 0x3C */ char vab[0xC]; /* VAB name (%s%s.VH / .VHB) */
    /* 0x48 */ s16 unk48[4];
} BlastoSongEntry;

extern BlastoSongEntry D_800C15AC[];

#endif /* BLASTO_H */
