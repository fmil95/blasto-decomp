#ifndef SOUND_H
#define SOUND_H

/*
 * sound.c: sound effect playback on the SPU voices, XA streaming setup, and
 * the file loading queue (CD reads).
 */

#include "frontend.h"

typedef struct SndSlot
{
    s32 a, b, c, d, e, f;
} SndSlot;

/* The channel-mute rule sets (D_800840F8) from .ch on. */
typedef struct SndBank
{
    u8 x[16];
    u8 y[16];
    u8 z[20];
} SndBank;

/* An open file (see func_80050AB4). */
typedef struct CdEntry
{
    /* 0x00 */ char name[0x40];
    /* 0x40 */ CdlFILE file;
    /* 0x58 */ s32 pos;
    /* 0x5C */ s32 start;
} CdEntry;

/* A queued CD read request (list head in D_800836E0). */
typedef struct CdReq
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 *entry;
    /* 0x0C */ s32 offset;
    /* 0x10 */ s32 size;
    /* 0x14 */ void (*cb2)(s32, s32);
    /* 0x18 */ s32 unk18;
    /* 0x1C */ void (*cb)(s32, s32);
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 busy;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ struct CdReq *next;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
} CdReq;

/* ---- .sdata ------------------------------------------------------------- */
extern s16 D_80083682;
extern s32 D_8008368C;
extern s16 D_80083690;
extern s16 D_80083692;
extern s16 D_80083694;
extern u8 D_80083696;     /* queued sequence count */
extern u8 D_80083697;     /* bank select */
extern char D_80083664[]; /* "sound.c" */
extern char D_8008366C[]; /* "NULL" */
extern char D_80083674[]; /* "%s%s.VH" */
extern char D_8008367C[]; /* "TINY" */
extern s32 D_80083684;
extern s32 D_80083688;
extern s32 D_80083698;
extern s32 D_8008369C;
extern s32 D_800836A0;
extern s32 D_800836A4;
extern s32 D_800836A8;
extern s32 D_800836AC;
extern s32 D_800836B0;
extern s32 D_800836B4;
extern s32 D_800836B8;
extern s32 D_800836BC;
extern s32 D_800836C0;
extern s32 D_800836C4;
extern s32 D_800836C8;
extern s32 D_800836CC;
extern s32 D_800836D0;
extern s32 D_800836D4;
extern s32 D_800836D8;
extern s32 D_800836DC;
extern void *D_800836E0;
extern s32 D_800836E4;
extern s32 D_800836E8;
extern char D_800836EC[]; /* "\\%s" */
extern char D_800836F0[]; /* ";1" */
extern s32 D_800836F4;
extern char D_800836F8[]; /* "%s" */
extern s32 D_800836FC;

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083BD8;

/* ---- defined by the data blobs ------------------------------------------ */
extern const char D_800359D0[];
extern const char D_800359E0[];
extern const char D_800359EC[];
extern const char D_800359F8[];
extern const char D_80035A1C[];
extern const char D_80035A28[];
extern char D_80084438[];
extern u8 D_801BA4E0[]; /* one-sector read buffer */
extern SndSlot D_801BAF70[];
extern s32 D_801BAF74[];
extern s32 D_801BAF78[];
extern s32 D_801BAF7C[];
extern s32 D_801BAF80[];
extern s32 D_801BAF84[];
extern SndBank D_800840FA[];

void func_80050898(s32 a, s32 b);
u8 func_800508D8(s32 a);
void func_800508EC(s32 a);
u8 func_80050910(void);
void func_8005091C(void);
void func_80050940(s16 a, s16 b);
void func_80050950(void);
void func_80050978(s32 a, s32 b, s32 *c, s32 *d, s32 *e);
void func_800509D4(s32 a, s32 b, s32 c, s32 d, s32 e);
u8 func_80050A24(s32 a);
s32 func_80050A4C(s32 *entry);
void *func_80050A58(void);
s32 func_80050AB4(char *name, s32 b, s32 c, s32 d);
void *func_80050C20(char *name, s32 a1);
s32 func_80050CD4(char *name, s32 a1);
s32 func_80050D58(s32 name);
u_long *func_80050E10(s32 name);
void func_80050EEC(s32 a, s32 *b);
void func_80050F00(s32 name, void *b, s32 c, s32 d, s32 *done, s32 f);
void func_80050FEC(s32 a, s32 *entry);
void func_80051038(s32 a, s32 b);
void func_80051070(s32 entry, s32 b, s32 c);
void func_800511F0(s32 *entry);
void func_80051248(void);
void *func_80051268(char *name);
s32 func_800512F8(void);
s32 func_80051304(char *name);
void func_80051348(char *file, s32 line, char *func);
void func_80051390(void);
void func_80051530(void);
void func_800515E4(s32 a);
CdReq *func_80051924(s32 a0, u8 *entry, s32 offset, s32 size, void (*cb2)(s32, s32), s32 a5, s32 a6, s32 buf, s32 dst,
                     void (*cb)(s32, s32), s32 a10, s32 a11, s32 a12, s32 a13, s32 pad);
s32 func_80051A90(s32 entry, s32 offset, s32 size, void (*cb)(s32, s32), s32 a4, s32 a5, s32 buf,
                  void (*done)(s32, s32), s32 a8, s32 a9, s32 a10, s32 close, s32 pad);
void func_80051D14(u_char status, u_char *result);
void func_80051FB4(u_char status, u_char *result);
void func_80052090(void);
void func_800523A8(u_char status, u_char *result);
void func_80052428(u_char status, u_char *result);
void func_800524EC(u8 *entry, s32 offset);
void func_800525D8(char *name, void (*cb)(s32, s32), s32 arg, s32 size);
void func_80052688(char *name, void (*cb)(s32, s32), s32 arg, s32 unused, s32 file, s32 line, s32 pad, s32 buf, s32 a8);
void func_800527D0(void);
void func_800527D8(void);
s32 func_80052888(void);
s32 func_80052898(char *a, char *b);
void func_800528E0(s32 a, s32 b, s32 c);
void func_80052940(s32 *a);
s32 func_80052948(void);
s32 func_80052AC0(void);
void func_80052B00(char *fmt, ...);
s32 func_80052B18(s32 a);
s32 func_80052B74(void);
s32 func_80052BAC(void);

#endif /* SOUND_H */
