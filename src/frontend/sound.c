/*
 * sound.c: sound effect playback on the SPU voices, XA streaming setup.
 */

#include "frontend.h"

s32 func_8004F7A4(s16 access, s16 seq, s16 data);
extern u8 D_80083B30[];
s32 D_80083BD8;
void func_8003D9C4(void *dst, void *src, s32 size);
void func_8003DB38(void *ptr);
s32 func_80050AB4(char *name, s32 b, s32 c, s32 d);
s32 func_80052948(void);
void func_800515E4(s32 a);
s32 func_800548D4(s32 a);
void func_80054944(s32 a, s32 b);
extern void *D_80083C08;
extern char D_80084438[];
extern char D_80035A28[];
typedef struct SndSlot
{
    s32 a, b, c, d, e, f;
} SndSlot;
extern SndSlot D_801BAF70[];
/* Channel-mute rule sets (16 of 0x34 bytes; D_800840FA is the same data from .ch on). */
typedef struct SndRules
{
    /* 0x00 */ u8 count;
    /* 0x01 */ u8 sel;
    /* 0x02 */ u8 ch[16];
    /* 0x12 */ u8 lo[16];
    /* 0x22 */ u8 hi[16];
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
} SndRules;
extern SndRules D_800840F8[];
typedef struct SndBank
{
    u8 x[16];
    u8 y[16];
    u8 z[20];
} SndBank;
extern SndBank D_800840FA[];
extern s32 D_8007A3D0[32];
extern char D_80083700[];
/* Tentative (common) definitions: the original accesses these gp-relative. */
s32 D_80083710;
GameState *D_80083C04;
s32 D_80083718;
s32 D_80083714;
extern char D_80035A1C[];
extern char D_800836F8[];
extern char D_800359F8[];
extern char D_80083708[];
extern char D_800359D0[];
extern char D_800359E0[];
extern char D_800359EC[];
void func_80051070(s32 a, s32 b, s32 c);
s32 func_80050A4C(s32 *entry);
void func_800511F0(s32 *entry);
void func_800523A8(u_char status, u_char *result);
void func_80052428(u_char status, u_char *result);
void func_80051D14(u_char status, u_char *result);
void func_800524EC();
void func_80052090(void);
s32 func_80052AC0(void);
s32 func_80052B74(void);
s32 func_80052E10(void);
void func_80052C24(void);
void func_80051390(void);
extern u8 D_801BA4E0[]; /* one-sector read buffer */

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

#define CD_HEAD ((CdReq *)D_800836E0)
s32 func_80051A90();
void func_80050EEC(s32 a, s32 *b);
void func_8003DC40(char *message);
void func_8005E8F4(); /* reloads $gp (used in CD callbacks) */
void *func_8005E05C(char *a);
void *func_80051268(char *name);
extern char toupper(char);
extern s32 D_801BAF74[];
extern s32 D_801BAF78[];
extern s32 D_801BAF7C[];
extern s32 D_801BAF80[];
extern s32 D_801BAF84[];
void func_80052940(s32 *a);

/* The script being executed; kept in $s7 by the dispatcher. */
typedef struct Script
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ s32 result;
} Script;

register Script *script asm("s7");

/* Small data owned by this file, in address order. */
char D_80083664[8] = "sound.c";
char D_8008366C[8] = "NULL";
char D_80083674[8] = "%s%s.VH";
char D_8008367C[6] = "TINY";
s16 D_80083682 = -1;
s32 D_80083684 = 0;
s32 D_80083688 = 0;
s32 D_8008368C = 0;
s16 D_80083690 = 0;
s16 D_80083692 = 0;
s16 D_80083694 = 0;
u8 D_80083696 = 0; /* queued sequence count */
u8 D_80083697 = 0; /* bank select */
s32 D_80083698 = 0;
s32 D_8008369C = 0;
s32 D_800836A0 = 0;
s32 D_800836A4 = 0;
s32 D_800836A8 = 0;
s32 D_800836AC = 0;
s32 D_800836B0 = 0;
s32 D_800836B4 = 0;
s32 D_800836B8 = 0;
s32 D_800836BC = 0;
s32 D_800836C0 = 0;
s32 D_800836C4 = 0;
s32 D_800836C8 = 0;
s32 D_800836CC = 0;
s32 D_800836D0 = 0;
s32 D_800836D4 = 0;
s32 D_800836D8 = 0;
s32 D_800836DC = -1;
void *D_800836E0 = 0;
s32 D_800836E4 = -1;
s32 D_800836E8 = -1;
char D_800836EC[4] = "\\%s";
char D_800836F0[4] = ";1";
s32 D_800836F4 = 0;
char D_800836F8[4] = "%s";
s32 D_800836FC = 0;

void func_80050898(s32 a, s32 b)
{
    s16 v = (s16)b;

    if (v > 127)
    {
        v = 127;
    }
    if (v < 0)
    {
        v = 0;
    }
    D_80083B30[a] = v;
}
u8 func_800508D8(s32 a)
{
    return D_80083B30[a];
}
void func_800508EC(s32 a)
{
    if ((u8)a >= 0x80)
    {
        a = 0x7F;
    }
    D_8008368C = (u8)a;
}
u8 func_80050910(void)
{
    return D_8008368C;
}

void func_8005091C(void)
{
    s32 i;

    for (i = 15; i >= 0; i--)
    {
        D_8007A3D0[i] = 0;
    }
}
void func_80050940(s16 a, s16 b)
{
    D_80083690 = a;
    D_80083692 = b;
}
void func_80050950(void)
{
    func_8004F7A4(-1, 0, 0);
}
void func_80050978(s32 a, s32 b, s32 *c, s32 *d, s32 *e)
{
    *c = D_800840FA[a].x[b];
    *d = D_800840FA[a].y[b];
    *e = D_800840FA[a].z[b];
}
void func_800509D4(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    D_800840FA[a].x[b] = c;
    D_800840FA[a].y[b] = d;
    D_800840FA[a].z[b] = e;
}
u8 func_80050A24(s32 a)
{
    return D_800840F8[a].count;
}
s32 func_80050A4C(s32 *entry)
{
    return entry[0x11];
}

void *func_80050A58(void)
{
    u8 *p = (u8 *)func_800548D4(D_80083BD8);

    func_8003D9C4(p, D_80083C08, 0x60);
    func_8003D9C4(p + 0x40, (u8 *)D_80083C08 + 0x40, 0x18);
    return p;
}
static inline s32 EntrySetPos(s32 e, s32 pos)
{
    *(s32 *)(e + 0x58) = 0;
    *(s32 *)(e + 0x5C) = pos;
    return e;
}

static inline s32 EntryOpened(s32 e)
{
    s32 n = D_80083698;

    *(s32 *)(e + 0x58) = 0;
    *(s32 *)(e + 0x5C) = 0;
    D_80083698 = n + 1;
    return e;
}

s32 func_80050AB4(char *name, s32 b, s32 c, s32 d)
{
    char buf[0x40];
    s32 p;
    u8 *f;
    u32 i;
    char *q;

    if (strncmp(name, D_800359D0, 12) != 0 && strcmp(name, D_800359E0) != 0 && strcmp(name, D_800359EC) != 0)
    {
        strcpy(buf, name);
        f = func_8005E05C(buf);
        if (f == 0)
        {
            return 0;
        }
        p = (s32)func_80050A58();
        strcpy((char *)p, buf);
        *(s32 *)(p + 0x44) = *(s32 *)(f + 0x14);
        return EntrySetPos(p, *(s32 *)(f + 0x10));
    }
    sprintf(buf, D_800836EC, name);
    for (i = 0, q = buf; i < strlen(buf); i++, q++)
    {
        *q = toupper(*q);
    }
    strcat(buf, D_800836F0);
    p = (s32)func_80051268(buf);
    strcpy((char *)p, name);
    if (p == 0 || p == -1)
    {
        return 0;
    }
    return EntryOpened(p);
}
void *func_80050C20(char *name, s32 a1)
{
    char buf[0x40];
    s32 entry;
    s32 r;

    if (D_800836F4 != 0)
    {
        func_8003DB38((void *)D_800836F4);
    }
    D_800836F4 = 0;
    if (name == 0)
    {
        return 0;
    }
    sprintf(buf, (char *)D_800836F8, name);
    entry = func_80050AB4(buf, 0, 0, 1);
    if (entry == 0)
    {
        return 0;
    }
    r = (s32)func_8003DAC8(a1, 1, 1);
    D_800836F4 = r;
    func_80051070(entry, r, a1);
    func_800511F0(&entry);
    return (void *)D_800836F4;
}
s32 func_80050CD4(char *name, s32 a1)
{
    s32 entry;
    char buf[0x50];

    if (name == 0)
    {
        return 0;
    }
    sprintf(buf, (char *)D_800836F8, name);
    entry = func_80050AB4(buf, 0, 0, 1);
    if (entry == 0)
    {
        return 0;
    }
    func_80051070(entry, a1, func_80050A4C((s32 *)entry));
    func_800511F0(&entry);
    return a1;
}
s32 func_80050D58(s32 name)
{
    char buf[0x50];
    s32 entry;
    s32 size;

    if (D_800836FC != 0)
    {
        func_8003DB38((void *)D_800836FC);
    }
    D_800836FC = 0;
    if (name == 0)
    {
        return 0;
    }
    sprintf(buf, (char *)D_800836F8, (char *)name);
    entry = func_80050AB4(buf, 0, 0, 1);
    if (entry == 0)
    {
        return 0;
    }
    size = func_80050A4C((s32 *)entry);
    D_800836FC = (s32)func_8003DAC8(size, 1, 1);
    func_80051070(entry, D_800836FC, size);
    func_800511F0(&entry);
    return D_800836FC;
}
u_long *func_80050E10(s32 name)
{
    char buf[0x40];
    char msg[0x40];
    s32 entry;
    s32 size;
    u_long *r;

    if (name == 0)
    {
        return 0;
    }
    sprintf(buf, (char *)D_800836F8, (char *)name);
    entry = func_80050AB4(buf, 0, 0, 1);
    if (entry == 0)
    {
        D_800836A4 = 0;
        return 0;
    }
    size = func_80050A4C((s32 *)entry);
    if (size == 0)
    {
        sprintf(msg, D_800359F8, (char *)name);
        func_8003DC40(msg);
    }
    D_800836A4 = size;
    r = func_8003DB5C(size, 1);
    func_80051070(entry, (s32)r, size);
    func_800511F0(&entry);
    return r;
}
void func_80050EEC(s32 a, s32 *b)
{
    *b = a != 0 ? 1 : -1;
}
void func_80050F00(s32 name, void *b, s32 c, s32 d, s32 *done, s32 f)
{
    char buf[0x40];
    s32 entry;

    *done = 0;
    if (name == 0)
    {
        *done = -1;
        return;
    }
    sprintf(buf, (char *)D_800836F8, (char *)name);
    entry = func_80050AB4(buf, 0, 0, 1);
    if (entry == 0)
    {
        *done = -1;
        return;
    }
    func_80051A90(entry, c, d, (s32)func_80050EEC, 0, (s32)done, (s32)b, 0, f, (s32)D_80083700, 0x1AE, 1, 0);
    func_800515E4(0);
}
void func_80050FEC(s32 a, s32 *entry)
{
    void *src = (void *)*(s32 *)(entry + 1);
    s32 size = entry[2];

    if (a != 0)
    {
        func_8003D9C4(src, (void *)a, size);
    }
    *entry = 0;
    func_8003DB38(entry);
}
void func_80051038(s32 a, s32 b)
{
    func_8003D9C4((void *)*(s32 *)b, (void *)(a + *(s32 *)((s32)D_800836E0 + 0x40)), *(s32 *)(b + 4));
}
void func_80051070(s32 entry, s32 b, s32 c)
{
    s32 h;
    s32 *p;

    if (b == 0)
    {
        return;
    }
    func_80051348(D_80083700, 0x1D6, D_80083708);
    if ((s32)func_8003D308() < c + 0x2000)
    {
        func_80051A90(entry, -1, c, 0, 0, 0, b, 0, 0, (s32)D_80083700, 0x1DA, 0, 0);
        func_80051348(D_80083700, 0x1DB, D_80083708);
        return;
    }
    h = (s32)func_8003DAC8(c + 0x1000, 0, 1);
    p = (s32 *)func_800548D4(D_800836B4);
    p[0] = b;
    p[1] = c;
    func_80051A90(entry, -1, c, (s32)func_80051038, 0, (s32)p, h, 0, 0, (s32)D_80083700, 0x1E8, 0, 1);
    while (D_800836E0 != 0)
    {
        func_800515E4(0);
    }
    func_8003DB38((void *)h);
    func_80054944(D_800836B4, (s32)p);
}
void func_800511F0(s32 *entry)
{
    if (entry != 0 && *entry != 0)
    {
        D_80083698--;
        func_80054944(D_80083BD8, *entry);
        *entry = 0;
    }
}
void func_80051248(void)
{
    CdInit();
}
void *func_80051268(char *name)
{
    u8 pad[8];
    u8 *p = (u8 *)func_800548D4(D_80083BD8);

    *(s32 *)(p + 0x58) = 0;
    if (CdSearchFile((CdlFILE *)(p + 0x40), name) == 0)
    {
        func_80054944(D_80083BD8, (s32)p);
        D_800836E4 = -1;
        return 0;
    }
    func_80051348(D_80083700, 0x225, D_80035A1C);
    D_800836E4 = -1;
    return p;
}
s32 func_800512F8(void)
{
    return D_800836E0 == 0;
}
s32 func_80051304(char *name)
{
    CdlFILE f;
    u8 pad[0x40];

    if (CdSearchFile(&f, name) == 0)
    {
        D_800836E4 = -1;
        return 0;
    }
    return CdPosToInt(&f.pos);
}
void func_80051348(char *file, s32 line, char *func)
{
    while (func_80052948() != 0 || D_800836E0 != 0)
    {
        func_800515E4(0);
    }
}
void func_80051390(void)
{
    CdReq *best;
    CdReq *bestPrev;
    CdReq *prev;
    CdReq *r;
    CdReq *old;
    CdReq *head;
    s32 bestPri;
    s32 pri;

    prev = 0;
    bestPrev = 0;
    if ((best = D_800836E0) != 0)
    {
        old = best;
        best = best->next;
        func_80054944(D_800836B0, (s32)old);
        D_800836E0 = best;
        if (best != 0)
        {
            bestPri = 0;
            for (r = best; r != 0; prev = r, r = r->next)
            {
                pri = 0;
                if (r->unk20 > 0 && (r == D_800836E0 || (pri = r->unk20) >= bestPri))
                {
                    bestPri = pri;
                    best = r;
                    bestPrev = prev;
                }
                if (r->unk20 < 0 && (r == D_800836E0 || (pri = ((s32(*)(s32, s32))r->unk20)(0, r->unk24)) >= bestPri))
                {
                    bestPri = pri;
                    best = r;
                    bestPrev = prev;
                }
            }
            if (best != D_800836E0)
            {
                if (bestPrev != 0)
                {
                    bestPrev->next = best->next;
                }
                head = D_800836E0;
                D_800836E0 = best;
                best->next = head;
            }
            if (CD_HEAD != 0 && CD_HEAD->unk30 == 0 && CD_HEAD->size != 0)
            {
                if (CD_HEAD->unk3C != 0)
                {
                    CD_HEAD->unk30 = (s32)func_8003DAC8(CD_HEAD->size + 0x1000, 0, 1);
                }
                else
                {
                    CD_HEAD->unk30 = (s32)func_8003DAC8(CD_HEAD->size, 0, 1);
                }
                CD_HEAD->unk2C = CD_HEAD->unk30;
            }
        }
    }
}
void func_80051530(void)
{
    s32 next = *(s32 *)((s32)D_800836E0 + 0x34);
    s32 v = *(s32 *)((s32)D_800836E0 + 0x2C);
    GameState *gs;
    s32 *p;

    func_8003D9C4(D_800836E0, (u8 *)D_800836E0 + 0x48, 0x48);
    p = D_800836E0;
    gs = D_80083C04;
    p[0x34 / 4] = next;
    p[0x2C / 4] = v;
    p[0x30 / 4] = v;
    if (gs != 0)
    {
        if (gs->frame < D_80083710 + 0x5A)
        {
            CdInit();
        }
        D_80083710 = D_80083C04->frame;
    }
    else
    {
        CdInit();
    }
    D_800836E4 = -1;
    D_800836E8 = -1;
    D_800836D4 = 0;
    *(s32 *)((s32)D_800836E0 + 0x28) = 0;
}
void func_800515E4(s32 a)
{
    char msg[0x40];
    u_char res[8];
    CdlLOC loc;
    CdReq *r;
    s32 state;

    for (r = D_800836E0; r != 0; r = r->next)
    {
    }
    if (D_800836D4 != 0)
    {
        func_80051530();
    }
    if (func_80052E04() != 0 && D_80083C04->frame - D_80083714 < 900)
    {
        D_800836E4 = -1;
        D_800836E8 = -1;
        return;
    }
    if (func_80052E10() != 0 && D_800836E0 != 0)
    {
        if (func_80052E04() == 0 || *(s32 *)((u8 *)D_80083C04 + 0x328) == 0)
        {
            func_80052C24();
            D_800836E4 = -1;
            D_800836E8 = -1;
        }
        return;
    }
    D_80083714 = D_80083C04->frame;
    for (;;)
    {
        if (D_800836E0 == 0)
        {
            return;
        }
        if (CD_HEAD->busy == 0 && CD_HEAD->unk4 == 2)
        {
            while (1)
            {
                if (D_800836E0 == 0)
                {
                    return;
                }
                if (CD_HEAD->unk18 == 0 || ((s32(*)(s32, s32))CD_HEAD->unk18)(CD_HEAD->unk30, CD_HEAD->unk24) == 0)
                {
                    break;
                }
                func_80051390();
            }
        }
        if (CD_HEAD->busy == 1)
        {
            return;
        }
        if (CD_HEAD->busy != 2)
        {
            break;
        }
        if (CD_HEAD->unk44 != 0)
        {
            func_800511F0((s32 *)&CD_HEAD->entry);
        }
        func_80051390();
    }
    if (CD_HEAD->busy == 0 && CD_HEAD->unk4 == 2 && D_80083C04->frame >= 0x15 && func_80052AC0() == 0 &&
        func_80052B74() == 0 && (s32)func_8003D308() <= 0xFDE7)
    {
        return;
    }
    state = CD_HEAD->unk4;
    CD_HEAD->busy = 1;
    switch (state)
    {
        default:
            D_800836DC = 1;
            CD_HEAD->busy = 2;
            func_800515E4(0);
            return;
        case 5:
        case 6:
        case 7:
            if (CdSync(1, res) == CdlComplete)
            {
                func_80052090();
                return;
            }
            break;
        case 2:
            func_800524EC(CD_HEAD->entry, CD_HEAD->offset, 1);
            return;
        case 4:
            if (CdSync(1, res) == CdlComplete)
            {
                CdSyncCallback(func_800523A8);
                CdIntToPos(D_800836E4, &loc);
                CdControl(CdlSeekL, (u_char *)&loc, res);
                return;
            }
            break;
    }
    CD_HEAD->busy = 0;
}
CdReq *func_80051924(s32 a0, u8 *entry, s32 offset, s32 size, void (*cb2)(s32, s32), s32 a5, s32 a6, s32 buf, s32 dst,
                     void (*cb)(s32, s32), s32 a10, s32 a11, s32 a12, s32 a13, s32 pad)
{
    CdReq *n;
    CdReq *p;

    EnterCriticalSection();
    n = (CdReq *)func_800548D4(D_800836B0);
    p = D_800836E0;
    if (p == 0)
    {
        D_800836E0 = n;
        if (buf == 0)
        {
            if (pad != 0)
            {
                buf = (s32)func_8003DAC8(size + 0x1000, 0, 1);
            }
            else
            {
                buf = (s32)func_8003DAC8(size, 0, 1);
            }
            dst = buf;
        }
    }
    else
    {
        while (p->next != 0)
        {
            p = p->next;
        }
        p->next = n;
    }
    n->next = 0;
    n->unk4 = a0;
    n->entry = entry;
    n->offset = offset;
    n->size = size;
    n->cb2 = cb2;
    n->unk18 = a5;
    n->cb = cb;
    n->unk20 = a10;
    n->unk24 = a6;
    n->busy = 0;
    n->unk30 = buf;
    n->unk2C = dst;
    n->unk38 = 0;
    n->unk3C = pad;
    n->unk44 = a13;
    n->unk0 = D_80083718;
    func_8003D9C4((u8 *)n + 0x48, n, 0x48);
    ExitCriticalSection();
    func_800515E4(0);
    return n;
}
s32 func_80051A90(s32 entry, s32 offset, s32 size, void (*cb)(s32, s32), s32 a4, s32 a5, s32 buf,
                  void (*done)(s32, s32), s32 a8, s32 a9, s32 a10, s32 close, s32 pad)
{
    s32 dst;
    s32 pos;
    s32 first;
    s32 skip;
    s32 end;
    s32 n;

    if (entry == 0)
    {
        *(s32 *)-1 = 0;
    }
    if (offset == -1)
    {
        offset = *(s32 *)((u8 *)entry + 0x58);
    }
    dst = buf;
    if (size == 0)
    {
        for (;;)
        {
        }
    }
    if (CdPosToInt((CdlLOC *)((u8 *)entry + 0x40)) + (offset + *(s32 *)((u8 *)entry + 0x5C)) / 2048 == D_800836E8)
    {
        if (dst == 0)
        {
            if (pad != 0)
            {
                buf = (s32)func_8003DAC8(size + 0x1000, 0, 1);
            }
            else
            {
                buf = (s32)func_8003DAC8(size, 0, 1);
            }
            dst = buf;
        }
        pos = offset + *(s32 *)((u8 *)entry + 0x5C);
        first = pos / 2048;
        skip = pos % 2048;
        if (first != (pos + size - 1) / 2048)
        {
            end = 0x800;
        }
        else
        {
            end = skip + size;
        }
        n = end - skip;
        func_8003D9C4((void *)buf, D_801BA4E0 + skip, n);
        if ((offset + *(s32 *)((u8 *)entry + 0x5C)) / 2048 == (offset + *(s32 *)((u8 *)entry + 0x5C) + size - 1) / 2048)
        {
            if (cb != 0)
            {
                cb(dst, a5);
            }
            *(s32 *)((u8 *)entry + 0x58) += size;
            if (close != 0)
            {
                func_800511F0((s32 *)&entry);
            }
            return 0;
        }
        buf += n;
        offset += n;
        size -= n;
    }
    func_80051924(2, (u8 *)entry, offset, size, cb, a4, a5, buf, dst, done, a8, a9, a10, close, pad);
    func_800515E4(0);
    return 0;
}
void func_80051D14(u_char status, u_char *result)
{
    s32 first;
    s32 n;
    s32 code;
    s32 pos;
    s32 x;
    s32 count;
    CdlLOC loc;

    func_8005E8F4();
    first = (CD_HEAD->offset + ((CdEntry *)CD_HEAD->entry)->start) / 2048;
    n = (CD_HEAD->offset + ((CdEntry *)CD_HEAD->entry)->start + CD_HEAD->size - 1) / 2048 + 1;
    code = status;
    if (code == CdlComplete)
    {
        CdReadCallback(0);
        if (CD_HEAD == 0)
        {
            return;
        }
        switch (CD_HEAD->unk4)
        {
            case 5:
                D_800836E8 = D_800836E4 - 1;
                pos = CD_HEAD->offset + ((CdEntry *)CD_HEAD->entry)->start;
                n = pos - pos / 2048 * 2048;
                count = (CD_HEAD->offset + ((CdEntry *)CD_HEAD->entry)->start + CD_HEAD->size - 1) / 2048 + 1;
                count -= pos / 2048;
                if (count >= 2)
                {
                    func_8003D9C4((void *)CD_HEAD->unk30, D_801BA4E0 + n, 0x800 - n);
                    CD_HEAD->busy = 0;
                    CD_HEAD->unk30 += 0x800 - n;
                    if (count >= 3)
                    {
                        CD_HEAD->unk4 = 6;
                    }
                    else
                    {
                        CD_HEAD->unk4 = 7;
                    }
                    return;
                }
                func_8003D9C4((void *)CD_HEAD->unk30, D_801BA4E0 + n, CD_HEAD->size);
                if (CD_HEAD->cb2 != 0)
                {
                    CD_HEAD->cb2(CD_HEAD->unk2C, CD_HEAD->unk24);
                }
                CD_HEAD->busy = code;
                return;
            case 6:
                CD_HEAD->unk4 = 7;
                CD_HEAD->busy = 0;
                CD_HEAD->unk30 += (n - first - 2) * 2048;
                return;
            case 7:
                D_800836E8 = D_800836E4 - 1;
                x = CD_HEAD->offset + ((CdEntry *)CD_HEAD->entry)->start + CD_HEAD->size;
                n = x - x / 2048 * 2048;
                if (n == 0)
                {
                    n = 0x800;
                }
                func_8003D9C4((void *)CD_HEAD->unk30, D_801BA4E0, n);
                if (CD_HEAD->cb2 != 0)
                {
                    CD_HEAD->cb2(CD_HEAD->unk2C, CD_HEAD->unk24);
                }
                CD_HEAD->busy = code;
                return;
        }
    }
    else
    {
        D_800836D4 = 1;
        D_800836D8 = code;
        D_800836E4 = -1;
        D_800836E8 = -1;
        CD_HEAD->busy = 0;
        CdReadCallback(0);
    }
}
void func_80051FB4(u_char status, u_char *result)
{
    CdReq *r;

    func_8005E8F4();
    if (status == CdlComplete)
    {
        CdReadCallback(0);
        r = D_800836E0;
        if (r != 0 && r->unk4 == 5)
        {
            s32 pos;

            r->busy = status;
            pos = r->offset + *(s32 *)(r->entry + 0x5C);
            D_800836E8 = -1;
            r->unk40 = pos % 2048;
            if (r->cb2 != 0)
            {
                r->cb2(r->unk2C, r->unk24);
            }
        }
    }
    else
    {
        D_800836D4 = 1;
        D_800836D8 = status;
        D_800836E4 = -1;
        D_800836E8 = -1;
        ((CdReq *)D_800836E0)->busy = 0;
        CdReadCallback(0);
    }
}
void func_80052090(void)
{
    u_char res[8];
    CdlLOC loc;
    s32 first;
    s32 end;
    s32 count;

    if (CD_HEAD->entry == 0)
    {
        return;
    }
    if (CD_HEAD->offset == -1)
    {
        CD_HEAD->offset = *(s32 *)(CD_HEAD->entry + 0x58);
    }
    if (CD_HEAD->size == 0)
    {
        CD_HEAD->size = *(s32 *)(CD_HEAD->entry + 0x44) - CD_HEAD->offset;
    }
    first = (CD_HEAD->offset + *(s32 *)(CD_HEAD->entry + 0x5C)) / 2048;
    end = (CD_HEAD->offset + *(s32 *)(CD_HEAD->entry + 0x5C) + CD_HEAD->size - 1) / 2048 + 1;
    switch (CD_HEAD->unk4)
    {
        case 5:
            CdReadCallback(0);
            CdIntToPos(D_800836E4, &loc);
            CdControl(CdlSetloc, (u_char *)&loc, res);
            if (CD_HEAD->unk3C != 0)
            {
                D_800836AC++;
                CdReadCallback(func_80051FB4);
                CdRead(end - first, (u_long *)CD_HEAD->unk30, CdlModeSpeed);
                D_800836E4 = CdPosToInt((CdlLOC *)(CD_HEAD->entry + 0x40)) + first + end;
                D_800836E8 = -1;
            }
            else
            {
                D_800836A8++;
                CdReadCallback(func_80051D14);
                CdRead(1, (u_long *)D_801BA4E0, CdlModeSpeed);
                D_800836E4 = CdPosToInt((CdlLOC *)(CD_HEAD->entry + 0x40)) + first + 1;
                D_800836E8 = -1;
            }
            break;
        case 6:
            count = end - first;
            if (count >= 3)
            {
                CdReadCallback(0);
                CdIntToPos(D_800836E4, &loc);
                CdControl(CdlSetloc, (u_char *)&loc, res);
                CdReadCallback(func_80051D14);
                CdRead(count - 2, (u_long *)CD_HEAD->unk30, CdlModeSpeed);
            }
            else
            {
                func_80051D14(CdlComplete, 0);
            }
            D_800836E4 = CdPosToInt((CdlLOC *)(CD_HEAD->entry + 0x40)) + end - 1;
            break;
        case 7:
            CdReadCallback(0);
            CdIntToPos(D_800836E4, &loc);
            CdControl(CdlSetloc, (u_char *)&loc, res);
            CdReadCallback(func_80051D14);
            CdRead(1, (u_long *)D_801BA4E0, CdlModeSpeed);
            D_800836E4 = CdPosToInt((CdlLOC *)(CD_HEAD->entry + 0x40)) + end;
            D_800836E8 = -1;
            break;
    }
    *(s32 *)(CD_HEAD->entry + 0x58) = CD_HEAD->offset + CD_HEAD->size;
}
void func_800523A8(u_char status, u_char *result)
{
    CdReq *r;

    func_8005E8F4();
    if (status == CdlComplete)
    {
        CdSyncCallback(0);
        r = D_800836E0;
        if (r != 0)
        {
            r->busy = 0;
            r->unk4 = 5;
        }
    }
    else
    {
        r = D_800836E0;
        D_800836D4 = 1;
        D_800836D8 = status;
        D_800836E4 = -1;
        D_800836E8 = -1;
        r->busy = 0;
        CdSyncCallback(0);
    }
}
void func_80052428(u_char status, u_char *result)
{
    CdlLOC loc;
    u_char res[8];

    if (status == CdlComplete)
    {
        if (CdSync(1, res) == status)
        {
            ((CdReq *)D_800836E0)->busy = 1;
            CdSyncCallback(func_800523A8);
            CdIntToPos(D_800836E4, &loc);
            CdControl(CdlSeekL, (u_char *)&loc, res);
            return;
        }
        ((CdReq *)D_800836E0)->unk4 = 4;
        ((CdReq *)D_800836E0)->busy = 0;
        return;
    }
    D_800836D4 = 1;
    D_800836D8 = status;
    D_800836E4 = -1;
    D_800836E8 = -1;
    ((CdReq *)D_800836E0)->busy = 0;
    CdSyncCallback(0);
}
void func_800524EC(u8 *entry, s32 offset)
{
    u_char res[8];
    CdlLOC loc;
    s32 sector = (offset + *(s32 *)(((CdReq *)D_800836E0)->entry + 0x5C)) / 2048;

    if (CdSync(1, res) == CdlComplete)
    {
        entry += 0x40;
        if (sector + CdPosToInt((CdlLOC *)entry) != D_800836E4)
        {
            D_800836E4 = sector + CdPosToInt((CdlLOC *)entry);
            CdIntToPos(D_800836E4, &loc);
            CdSyncCallback(func_80052428);
            CdControl(CdlSetloc, (u_char *)&loc, res);
            return;
        }
        CdSyncCallback(0);
        func_800523A8(CdlComplete, 0);
        return;
    }
    ((CdReq *)D_800836E0)->busy = 0;
}
void func_800525D8(char *name, void (*cb)(s32, s32), s32 arg, s32 size)
{
    s32 entry;

    if (name == 0)
    {
        return;
    }
    entry = func_80050AB4(name, 0, 0, 1);
    if (entry == 0)
    {
        cb(0, arg);
        return;
    }
    func_80051A90(entry, 0, size, cb, 0, arg, 0, 0, 0, (s32)D_80083700, 0x5EB, 1, 1);
}
void func_80052688(char *name, void (*cb)(s32, s32), s32 arg, s32 unused, s32 file, s32 line, s32 pad, s32 buf, s32 a8)
{
    s32 entry;
    s32 size;
    s32 dst;

    if (name == 0)
    {
        return;
    }
    entry = func_80050AB4(name, 0, 0, 1);
    if (entry == 0)
    {
        cb(0, arg);
        return;
    }
    size = func_80050A4C((s32 *)entry);
    if (buf == 0)
    {
        if (pad != 0)
        {
            if (D_801BA4E0 != 0)
            {
                dst = (s32)func_8003DAC8(size + 0x1000, 1, 1);
            }
            else
            {
                dst = (s32)func_8003DAC8(size + 0x1000, 0, 1);
            }
        }
        else
        {
            if (D_801BA4E0 != 0)
            {
                dst = (s32)func_8003DAC8(size, 1, 1);
            }
            else
            {
                dst = (s32)func_8003DAC8(size, 0, 1);
            }
        }
    }
    else
    {
        dst = buf;
    }
    func_80051A90(entry, 0, size, cb, 0, arg, dst, 0, a8, file, line, 1, pad);
}
void func_800527D0(void)
{
}
void func_800527D8(void)
{
    CdReq *cur = D_800836E0;
    CdReq *prev = 0;

    while (cur != 0)
    {
        if (cur->busy == 0)
        {
            if (prev != 0)
            {
                prev->next = cur->next;
            }
            else
            {
                D_800836E0 = cur->next;
            }
            if (cur->cb != 0)
            {
                cur->cb(cur->unk2C, cur->unk24);
                if (cur->unk44 != 0)
                {
                    func_800511F0((s32 *)&cur->entry);
                }
                func_8003DB38(cur);
            }
        }
        prev = cur;
        cur = cur->next;
    }
}
s32 func_80052888(void)
{
    script->result = 1;
    return 2;
}
s32 func_80052898(char *a, char *b)
{
    sprintf(D_80084438, D_80035A28, b, a, b);
    return (s32)D_80084438;
}
void func_800528E0(s32 a, s32 b, s32 c)
{
    s32 i;
    SndSlot *p;

    for (i = 0; i < 0x20; i++)
    {
        if (D_801BAF70[i].a == 0)
        {
            p = &D_801BAF70[i];
            p->a = a;
            p->b = b;
            p->c = c;
            p->e = 0;
            p->d = 0;
            p->f = 0;
            return;
        }
    }
}
void func_80052940(s32 *a)
{
    *a = 0;
}
s32 func_80052948(void)
{
    s32 n = 0;
    s32 i;

    if (D_800836D4 != 0)
    {
        func_80051530();
    }
    for (i = 0; i < 0x20; i++)
    {
        if (D_801BAF70[i].a != 0 && D_801BAF70[i].e == 0)
        {
            if (D_80083C04 != 0)
            {
                s32 frame = D_80083C04->frame;

                if (frame != 0 && frame == D_801BAF70[i].f)
                {
                    continue;
                }
                D_801BAF70[i].f = frame;
            }
            n++;
            if (D_801BAF70[i].d != 0)
            {
                D_801BAF70[i].d--;
            }
            D_801BAF70[i].e = 1;
            ((void (*)(s32, s32, SndSlot *))D_801BAF70[i].a)(D_801BAF70[i].b, D_801BAF70[i].c, &D_801BAF70[i]);
            D_801BAF70[i].e = 0;
            if (D_801BAF70[i].d == 0)
            {
                func_80052940((s32 *)&D_801BAF70[i]);
            }
        }
    }
    return n;
}
s32 func_80052AC0(void)
{
    s32 used = 0;
    s32 i;
    s32 off;

    for (i = 0; i < 0x20; i++)
    {
        off = i * 0x18;
        if (D_801BAF70[i].a != 0)
        {
            used++;
        }
    }
    return used;
}

/* Searches `name` on the CD; returns its position, 0 on failure
 * (D_800836E4 is set to -1 then). */
void func_80052B00(char *fmt, ...)
{
}
s32 func_80052B18(s32 a)
{
    s32 entry;
    s32 r;

    if (a == 0)
    {
        return 0;
    }
    entry = func_80050AB4((char *)a, 1, 0, 1);
    if (entry == 0)
    {
        return 0;
    }
    r = func_80050A4C((s32 *)entry);
    func_800511F0(&entry);
    return r;
}
s32 func_80052B74(void)
{
    s32 v = (s32)D_800836E0;

    while (v != 0)
    {
        if (*(s32 *)(v + 0x30) != 0)
        {
            return 1;
        }
        v = *(s32 *)(v + 0x34);
    }
    return 0;
}
s32 func_80052BAC(void)
{
    return 2;
}
