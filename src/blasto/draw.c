/*
 * draw.c: sprite and primitive drawing helpers.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "draw.h"

s32 D_800CDD20;
s32 D_800CDED0;
s32 D_800CDCC8;
s32 D_800CDE28;
s32 D_800CCC94;
s32 D_800CCC98;
s32 D_800CCC9C;

void func_8003EE40(void)
{
    POLY_FT4 p;

    func_8007CC08();
    D_800CDD20++;
    func_80061268();
    if (++D_800CDED0 == 6)
    {
        D_800CDED0 = 0;
        ResetRCnt(RCntCNT1);
    }
    if (D_800CCC94 != 0 && D_800CCC98 != 0)
    {
        if ((D_800CDCC8 | D_800CDE28) == 0)
        {
            D_800CDCC8 = -0x2DA;
            D_800CDE28 = -0x50;
        }
        if (D_800CDCC8 > 0x200)
        {
            D_800CDCC8 = 0x200;
        }
        if (D_800CDE28 > 0x200)
        {
            D_800CDE28 = 0x200;
        }
        if (D_800CCC9C < 0x100)
        {
            D_800CCC9C = (D_800CCC9C + 1) & 0x3F;
        }
        SetPolyFT4(&p);
        setRGB0(&p, 0x64, 0x64, 0x64);
        p.tpage = GetTPage(1, 0, 0, 0x100);
        p.clut = GetClut(0, 0x1FF);
        setUVWH(&p, (D_800CCC9C & 0xC) << 4, ((D_800CCC9C & 0x10) << 2) + 0x80, 0x3F, 0x3F);
        setXYWH(&p, D_800CDE28, 0x32, 0x5C, 0x40);
        DrawPrim(&p);
        setXYWH(&p, D_800CDCC8, 0x32, 0x5C, 0x40);
        setUVWH(&p, (D_800CCC9C & 0xC) << 4, (D_800CCC9C & 0x10) << 2, 0x3F, 0x3F);
        DrawPrim(&p);
        p.tpage = GetTPage(1, 0, 0x80, 0x100);
        setXYWH(&p, 0x180, 0xC0, 0x5C, 0x20);
        setUVWH(&p, (D_800CCC9C >> 4) << 6, (D_800CCC9C & 0xE) << 4, 0x3F, 0x1F);
        DrawPrim(&p);
        D_800CDE28++;
        D_800CDCC8 += 2;
    }
    else
    {
        D_800CDE28 = 0;
        D_800CDCC8 = 0;
    }
}
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003F114);
INCLUDE_ASM(BLASTO_ASM "/draw", func_8003F728);
typedef struct DSub
{
    u8 unk0[0x1C];
    u8 unk1C[0x38 - 0x1C];
    s16 unk38;
    u8 unk3A[0x48 - 0x3A];
    s32 unk48;
    u8 unk4C[0x54 - 0x4C];
    s32 unk54;
    s32 unk58;
} DSub;

typedef struct DMap
{
    u8 unk0[0x50];
    u8 *unk50;
} DMap;

typedef struct DCnt
{
    u8 unk0[0x14];
    s32 unk14;
} DCnt;

typedef struct DObj
{
    u8 unk0[0x14];
    struct DObj *next;
    struct DObj *prev;
    struct DObj *unk1C;
    struct DObj *unk20;
    struct DObj *parent;
    struct DObj *child;
    u8 unk2C[0x38 - 0x2C];
    u8 *unk38;
    u8 unk3C[0x48 - 0x3C];
    DMap *unk48;
    u8 unk4C[0x50 - 0x4C];
    DCnt *unk50;
    u8 unk54[0x64 - 0x54];
    DSub *unk64;
    u8 unk68[0x70 - 0x68];
    void *unk70;
    void *unk74;
    void *unk78;
    void **unk7C;
    u8 unk80[0xCC - 0x80];
    s32 unkCC;
    u8 unkD0[0x374 - 0xD0];
    s32 unk374;
    u8 unk378[0x3EC - 0x378];
    s16 unk3EC;
    u8 unk3EE[0x3F0 - 0x3EE];
    s32 unk3F0;
    u8 unk3F4[0x45C - 0x3F4];
    s32 unk45C;
    s32 unk460;
    u8 unk464[0x470 - 0x464];
    s16 unk470;
} DObj;

typedef struct DGame
{
    u8 unk0[0x44];
    DObj *unk44;
    DObj *unk48;
    u8 unk4C[0x170 - 0x4C];
    s32 unk170;
} DGame;

extern DGame *D_800CDC9C;
extern s32 D_800CDE4C;
extern s32 D_800CCC80;
extern void func_8006371C();
extern void func_80063878();
extern void func_800667A0();
extern void func_800539B8();
extern u8 *func_80054A9C();
extern void func_8005504C();
extern s32 func_800550F8();
extern void func_80054F94();
extern void func_80085534();
extern void func_800811A8();
extern void func_800878C0();
extern void func_800878E8();
extern void func_8003D2B8();
extern void func_8003CAF4();
extern void func_8003C8CC();
extern void func_8009BD9C();

void func_8003FBF8(DObj *o, s32 mode)
{
    u8 *r;
    u8 *q;

    if (mode == 0 || mode == 2)
    {
        o->unk470 = 1;
        if (o->unk50 == NULL || o->unk50->unk14 == 0x7FFFFFFF)
        {
            func_8006371C(o, 0x2B, 0);
            if (o->unk3EC != 0)
            {
                o->unk48->unk50[o->unk3EC] = 1;
            }
        }
        if (o->unk460 != 0)
        {
            func_8003CAF4(&o->unk460);
        }
        if (mode == 2 && o->next != NULL)
        {
            func_8003FBF8(o->next, 2);
        }
        if (o->child != NULL)
        {
            func_8003FBF8(o->child, 2);
        }
        return;
    }
    if (o->unk374++ < 2)
    {
        return;
    }
    if (o->unk3EC != 0 && o->unk48 != NULL && o->unk50 != NULL && D_800CDC9C->unk170 < o->unk50->unk14)
    {
        o->unk48->unk50[o->unk3EC] = 1;
    }
    func_80063878(o);
    func_800667A0(o);
    if (o->unk64 != NULL)
    {
        func_800539B8(o);
        o->unk64->unk48 = D_800CDC9C->unk170;
        o->unk64->unk38--;
        if (o->unk64->unk54 != 0)
        {
            if (o->unk64->unk38 == 0 && (q = func_80054A9C(o->unk64->unk1C)) != NULL && q[0xA] == 0)
            {
                func_8005504C(o->unk64);
            }
        }
        else if (o->unk64->unk58 != 0 && o->unk64->unk38 == 0)
        {
            r = func_80054A9C(o->unk64->unk1C);
            if (r != NULL && r[0xA] == 0 && func_800550F8(o->unk64->unk1C) != 0)
            {
                func_80054F94(o->unk64);
                func_80085534(o->unk64, o->unk48);
                r[9] = 0;
            }
        }
    }
    if (o->unk7C != NULL)
    {
        func_8009BD9C(*o->unk7C);
    }
    if (o->unk78 != NULL)
    {
        func_8009BD9C(o->unk78);
    }
    if (o->next != NULL)
    {
        o->next->prev = o->prev;
    }
    if (o->prev != NULL)
    {
        o->prev->next = o->next;
    }
    else if (o->parent != NULL)
    {
        o->parent->child = o->next;
    }
    else
    {
        D_800CDC9C->unk44 = o->next;
    }
    while (o->unk38 != NULL)
    {
        func_800811A8(o->unk38);
    }
    func_800878C0(o->unk3F0);
    if (o->unkCC != 0x29A)
    {
        func_800878E8(o->unkCC);
    }
    if (o->unk45C != 0)
    {
        func_8003D2B8(o->unk45C, D_800CCC80);
    }
    if (o->unk460 != 0)
    {
        func_8003CAF4(&o->unk460);
    }
    if (o->unk1C != NULL)
    {
        o->unk1C->unk20 = o->unk20;
    }
    if (o->unk20 != NULL)
    {
        o->unk20->unk1C = o->unk1C;
    }
    else
    {
        D_800CDC9C->unk48 = o->unk1C;
    }
    if (o->unk70 != NULL)
    {
        func_8009BD9C(o->unk70);
    }
    if (o->unk74 != NULL)
    {
        func_8009BD9C(o->unk74);
    }
    func_8003C8CC(D_800CDE4C, o);
}

s32 func_80040038(u8 *o)
{
    s32 v = *(s32 *)(o + 0xCC);
    s32 h;

    if (v == 0 || v == 0x29A)
    {
        h = func_8008810C(0x27, (s32 *)(o + 0x1F4), 0);
        *(s32 *)(o + 0xCC) = h;
        if (h == 0)
        {
            *(s32 *)(o + 0xCC) = 0x29A;
        }
        else
        {
            func_80087CB0(h, 0x3C, 0x3C, 0x3C);
        }
        *(s32 *)(o + 0xDC) = 1;
        *(s32 *)(o + 0xD0) = *(s32 *)(o + 0x1F8);
        return *(s32 *)(o + 0xCC);
    }
    return 0;
}

s32 func_800400C0(void)
{
    script->result = func_80040038(D_800CDC64 - 0x10);
    return 2;
}
