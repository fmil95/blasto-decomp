/*
 * actor.c: actor behaviour: movement, AI and script commands on the current actor.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "actor.h"

s32 D_800CCDCC;

typedef struct Slot
{
    /* 0x0 */ s32 a;
    /* 0x4 */ s32 b;
    /* 0x8 */ s32 c;
    /* 0xC */ s32 d;
} Slot;

typedef struct Ring
{
    /* 0x000 */ u8 pad0[0x32C];
    /* 0x32C */ Slot slots[16];
    /* 0x42C */ s32 head;
} Ring;

#define CUR_SLOT ((Slot *)(((Ring *)D_800CDC9C)->head * 0x10 + (s32)D_800CDC9C + 0x32C))

typedef struct Actor
{
    /* 0x000 */ u8 pad0[0xD0];
    /* 0x0D0 */ s32 f0D0;
    /* 0x0D4 */ u8 pad0D4[0x114 - 0xD4];
    /* 0x114 */ s32 v114[4];
    /* 0x124 */ u8 pad124[0x16C - 0x124];
    /* 0x16C */ s32 f16C;
    /* 0x170 */ s32 f170;
    /* 0x174 */ s32 f174[3];
    /* 0x180 */ u8 pad180[0x184 - 0x180];
    /* 0x184 */ s32 pos[3];
    /* 0x190 */ u8 pad190[0x1F4 - 0x190];
    /* 0x1F4 */ s32 f1F4[3];
    /* 0x200 */ u8 pad200[0x224 - 0x200];
    /* 0x224 */ s32 f224;
    /* 0x228 */ s32 f228;
    /* 0x22C */ s32 f22C;
    /* 0x230 */ u8 pad230[0x2B4 - 0x230];
    /* 0x2B4 */ s32 f2B4;
    /* 0x2B8 */ u8 pad2B8[0x37C - 0x2B8];
    /* 0x37C */ u32 flags;
    /* 0x380 */ u32 flags2;
    /* 0x384 */ s16 f384;
} Actor;

u8 *D_800CDE90;

u16 D_800CDDB8;

s32 func_80040678(s32 a)
{
    s32 r;

    func_8007A3B4(0, 0);
    r = func_8007A5EC(D_800CDC9C->unk54, 0, 0);
    if (r == 1)
    {
        func_8007A814(D_800CDC9C->unk54, a);
    }
    return r;
}

void func_800406F4(void)
{
    func_8007A8A4(*(s32 *)((u8 *)D_800CDC9C + 0x54), 0);
}

void func_80040720(s32 a)
{
    func_8007A8A4(D_800CDC9C->unk54, a);
}

void func_80040750(s32 a)
{
    func_8007A98C(D_800CDC9C->unk54, a);
}

s32 func_80040780(s32 *p, s32 lo, s32 hi)
{
    if (hi < *p)
    {
        *p = hi;
    }
    if (*p < lo)
    {
        *p = lo;
    }
    return *p;
}

void func_800407BC(u8 *p, s32 a, s32 mask, s32 c)
{
    if ((a & mask) == 0)
    {
        func_8006371C(p, c, 0);
    }
    *(s32 *)(p + 0x380) |= mask;
}

void func_80040810(void)
{
    Owner *o = D_800CDC9C;

    if (*(s32 *)((u8 *)o + 0x90) == 2)
    {
        *(s32 *)((u8 *)o->unk54 + 0x224) = *(s32 *)((u8 *)o->unk54 + 0x224) * 2500 / 4096;
        *(s32 *)((u8 *)o->unk54 + 0x22C) = *(s32 *)((u8 *)o->unk54 + 0x22C) * 2500 / 4096;
        *(s16 *)((u8 *)o->unk54 + 0x384) = *(s16 *)((u8 *)o->unk54 + 0x384) * 2800 / 4096;
    }
}

s32 func_800408F4(u8 *a, u8 *b)
{
    s32 r = func_80080D58((s16) * (u16 *)(b + 0xE) >> 10, b[0x16], 0, 0);

    if (r != 0)
    {
        D_801F43A0[0] = *(u16 *)(b + 0x16) >> 8;
        D_801F43A4 = *(s32 *)(a + 0x1F4);
        D_801F43A8 = *(s32 *)(a + 0x1F8);
        D_801F43AC = *(s32 *)(a + 0x1FC);
        D_801F43B0 = (s32)a;
        func_80062540(r, 0, -1, D_801F43A0, 5);
    }
    return r;
}

extern s32 D_801F486C;

s32 func_800409AC(u8 *a)
{
    s32 ok;

    ok = (s32)func_800589CC(a, 4);
    if (*(s32 *)(a + 0xD8) > 0 && D_801F486C < 0x2BC)
    {
        ok = 0;
    }
    if (*(s32 *)(a + 0xD0) - *(s32 *)(a + 0x1F8) >= 0x5DD || ok == 0)
    {
        *(s32 *)(a + 0x22C) = 0;
        *(s32 *)(a + 0x224) = 0;
        *(s32 *)(a + 0x228) = *(s16 *)(a + 0x154);
        *(s32 *)(a + 0x1F4) = *(s32 *)(a + 0x1E4);
        *(s32 *)(a + 0x1F8) = *(s32 *)(a + 0x1E8);
        *(s32 *)(a + 0x1FC) = *(s32 *)(a + 0x1EC);
        *(s32 *)(a + 0xD0) = *(s32 *)(a + 0x1E8);
        *(s32 *)(a + 0x114) |= 0x400;
        return 1;
    }
    return 0;
}
s32 D_800CCD08;
s32 D_800CDCC0;
extern s32 D_801F4214;

s32 func_80040A68(u8 *a)
{
    s32 type;
    u8 *e;

    e = func_800589CC(a, 1);
    type = 0;
    if (D_800CCD08 == 0)
    {
        if (*(s32 *)((u8 *)D_800CDC9C + 0x90) != 4)
        {
            if (*(s32 *)(a + 0x228) > 0 && e != NULL && *(s32 *)(a + 0x148) == 0 && D_801F4214 >= 0x801 &&
                !(*(s32 *)(a + 0x114) & 0x7800))
            {
                type = *(u16 *)(e + 0xE) & 0xF;
            }
            else
            {
                return;
            }
        }
        if (type != 6 && type != 4 && type != 7 && type != 5 && type != 0xA)
        {
            CUR_SLOT->a = *(s32 *)(a + 0x1F4);
            CUR_SLOT->b = *(s32 *)(a + 0x1F8);
            CUR_SLOT->c = *(s32 *)(a + 0x1FC);
            ((Ring *)D_800CDC9C)->slots[((Ring *)D_800CDC9C)->head].d = 1;
            ((Ring *)D_800CDC9C)->head = (((Ring *)D_800CDC9C)->head + 1) & 0xF;
            D_800CDCC0 = *(s32 *)(a + 0x1F8);
        }
    }
}
INCLUDE_ASM(BLASTO_ASM "/actor", func_80040BCC);

s32 func_80040CAC(void)
{
    s32 i;
    Ring *p;

    p = (Ring *)D_800CDC9C;
    p->head = 0;
    for (i = 0; i < 16; i++)
    {
        p->slots[i].d = 0;
        p->slots[i].c = 0;
        p->slots[i].b = 0;
        p->slots[i].a = 0;
    }
    return 2;
}
s32 func_80040CE8(void)
{
    s32 i;
    Ring *p;

    p = (Ring *)D_800CDC9C;
    p->head = 0;
    for (i = 0; i < 16; i++)
    {
        p->slots[i].d = 0;
        p->slots[i].c = 0;
        p->slots[i].b = 0;
        p->slots[i].a = 0;
    }
    CUR_SLOT->a = *(s32 *)((u8 *)D_800CDC9C->unk54 + 0x1F4);
    CUR_SLOT->b = *(s32 *)((u8 *)D_800CDC9C->unk54 + 0x1F8);
    CUR_SLOT->c = *(s32 *)((u8 *)D_800CDC9C->unk54 + 0x1FC);
    ((Ring *)D_800CDC9C)->slots[((Ring *)D_800CDC9C)->head].d = 1;
    ((Ring *)D_800CDC9C)->head = (((Ring *)D_800CDC9C)->head + 1) & 0xF;
    return 1;
}
INCLUDE_ASM(BLASTO_ASM "/actor", func_80040DA0);

void func_80041130(void)
{
    func_8004127C(0, -0x50);
    func_80062D60(D_800CDC9C->unk54, D_800CCD68, D_800CCD70, 0);
}

s32 func_80041178(u8 *o, s32 idx, s32 b, s32 c)
{
    s32 r;
    s32 t;

    t = b;
    if (idx < 5)
    {
        t = 0;
    }
    func_8007A3B4(idx, t);
    r = func_8007A5EC((s32)o, idx, t);
    switch (r)
    {
        case 1:
            func_8007A814((s32)o, b);
            break;
        case -1:
            func_80040678(c);
            break;
        case -2:
            func_80040678(c);
            break;
        case 0:
            func_800406F4();
            *(Slot *)(o + 0x1F4) = *(Slot *)(o + 0x1E4);
            break;
    }
    return r;
}
INCLUDE_ASM(BLASTO_ASM "/actor", func_8004127C);

s32 D_800CDA70;

void func_800413C4(void)
{
    s32 hi;
    s32 lo;
    u8 *o;

    hi = D_800CCD08 >> 8;
    lo = D_800CCD08 & 0xFF;
    if (D_800CCD08 == 0)
    {
        D_800CDA70 = 0x78;
    }
    else
    {
        D_800CDA70 = D_800CDA70 - 1;
    }
    if (hi == 0)
    {
        if (*(s32 *)((u8 *)D_800CDC9C->unk54 + 0x60) != 0)
        {
            hi = 1;
        }
    }
    if ((lo & 0x80) == 0 && D_800CCD08 != 0)
    {
        o = (u8 *)D_800CDC9C->unk54;
        if (hi != *(u16 *)(o + 0x2C0) || lo != *(s32 *)(o + 0x298))
        {
            D_800CCD08 = 0;
            func_8004127C(hi, lo);
        }
    }
    if (D_800CDA70 <= 0)
    {
        func_80066900(4);
    }
}
INCLUDE_ASM(BLASTO_ASM "/actor", func_800414A4);

s32 func_80041810(s32 a, s32 b, s32 range)
{
    s32 d = a - b;

    if (range / 2 < d)
    {
        d -= range;
    }
    if (d < -range / 2)
    {
        d += range;
    }
    return d;
}

INCLUDE_ASM(BLASTO_ASM "/actor", func_80041854);

s32 func_80041AA4(s32 *a, s32 *b)
{
    if (!AXIS_NEAR(0, 0x684C) || !AXIS_NEAR(1, 0x684C) || !AXIS_NEAR(2, 0x684C))
    {
        return 0x3FFF0001;
    }
    return (a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]);
}

s32 func_80041B8C(s32 *a, s32 *b)
{
    if ((a[0] - b[0] >= 0 ? a[0] - b[0] : b[0] - a[0]) > 0x7FFF ||
        (a[2] - b[2] >= 0 ? a[2] - b[2] : b[2] - a[2]) > 0x7FFF)
    {
        return 0x3FFF0001;
    }
    return (a[0] - b[0]) * (a[0] - b[0]) + (a[2] - b[2]) * (a[2] - b[2]);
}

s32 func_80041C48(s32 a, s32 b)
{
    s32 r;

    if (b == 0)
    {
        if (a < 0)
        {
            return 0x400;
        }
        return 0xC00;
    }
    r = (b > 0) << 11;
    r += catan((a << 12) / b);
    if (r < 0)
    {
        r += 0x1000;
    }
    return r;
}

void func_80041CCC(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    func_8005B520(b, c, d, e, a + 0x224);
}

s32 func_80041D04(s32 a, s32 b, s32 t)
{
    return a + ((b - a) * t) / 4096;
}

s32 func_80041D28(s32 a, s32 b, s32 t)
{
    s32 x = func_80041810(b, a, 0x1000) * t / 4096;

    if (x != 0)
    {
        return (a + x) & 0xFFF;
    }
    return b;
}

void func_80041DA0(s32 *d, s32 *a, s32 *b, s32 t0, s32 t1)
{
    d[0] = func_80041D04(a[0], b[0], t0);
    d[1] = func_80041D04(a[1], b[1], t1);
    d[2] = func_80041D04(a[2], b[2], t0);
}

void func_80041E30(s16 *d, s16 *a, s32 *b, s32 t0, s32 t1)
{
    d[0] = func_80041D04(a[0], b[0], t0);
    d[1] = func_80041D04(a[1], b[1], t1);
    d[2] = func_80041D04(a[2], b[2], t0);
}

void func_80041EC0(s16 *d, s16 *a, s16 *b, s32 t)
{
    d[0] = func_80041D28(a[0], b[0], t);
    d[1] = func_80041D28(a[1], b[1], t);
    d[2] = func_80041D28(a[2], b[2], t);
}

INCLUDE_ASM(BLASTO_ASM "/actor", func_80041F44);
INCLUDE_ASM(BLASTO_ASM "/actor", func_80042174);
INCLUDE_ASM(BLASTO_ASM "/actor", func_80042288);

void func_80042D9C(s16 *p)
{
    func_80041C48(p[0], p[2]);
}

INCLUDE_ASM(BLASTO_ASM "/actor", func_80042DC8);
INCLUDE_ASM(BLASTO_ASM "/actor", func_80042EF0);
INCLUDE_ASM(BLASTO_ASM "/actor", func_80044194);
INCLUDE_ASM(BLASTO_ASM "/actor", func_80046828);
INCLUDE_ASM(BLASTO_ASM "/actor", func_80049EF4);
INCLUDE_ASM(BLASTO_ASM "/actor", func_8004A4A0);
INCLUDE_ASM(BLASTO_ASM "/actor", func_8004A5A0);
INCLUDE_ASM(BLASTO_ASM "/actor", func_8004AB10);

void func_8004B548(u8 *p)
{
    u16 c;

    func_8005B710(p, 4, 0);
    c = *(u16 *)(p + 0x394);
    *(u16 *)(p + 0x394) = c + 1;
    if ((s16)c >= 0x33)
    {
        func_8003FBF8(p, 0);
    }
}

void func_8004B5A4(u8 *p)
{
    u16 c;

    func_8005B710(p, 5, 0);
    if (*(s32 *)(p + 0x11C) != 0)
    {
        func_80092290(p);
        func_8003FBF8(p, 0);
    }
    c = *(u16 *)(p + 0x394);
    *(u16 *)(p + 0x394) = c + 1;
    if ((s16)c >= 0x33)
    {
        func_8003FBF8(p, 0);
    }
    func_80091244(p);
}

void func_8004B62C(void)
{
}

INCLUDE_ASM(BLASTO_ASM "/actor", func_8004B634);
s32 func_8004BB00(Actor *a, s32 *v)
{
    s32 x;
    s32 y;
    s32 z;

    if (a->flags & 0x40000)
    {
        if (a->pos[0] != 0 && a->pos[1] != 0 && a->pos[2] != 0)
        {
            a->flags2 |= 0x40000;
            x = a->pos[0];
            y = a->pos[1];
            z = a->pos[2];
            a->f174[0] = x;
            a->f1F4[0] = x;
            a->f174[1] = y;
            a->f0D0 = y;
            a->f1F4[1] = y;
            a->f174[2] = z;
            a->f1F4[2] = z;
            a->v114[0] = v[0];
            a->v114[1] = v[1];
            a->v114[2] = v[2];
            a->v114[3] = v[3];
            a->f170 = 0;
            a->f16C = 0;
            a->f228 = 0;
            return 1;
        }
    }
    return 0;
}
INCLUDE_ASM(BLASTO_ASM "/actor", func_8004BBC8);

void func_8004BE14(u8 *p)
{
    u8 *t = *(u8 **)(p + 0x1A8);
    s32 x;
    s32 y;
    s32 z;

    if (t != NULL && t != (u8 *)1 && *(s16 *)(t + 0x470) != 0)
    {
        x = *(s16 *)(p + 0x23C);
        y = *(s16 *)(p + 0x23E);
        z = *(s16 *)(p + 0x240);
        *(s32 *)(p + 0x1A8) = 1;
        *(s32 *)(p + 0x1AC) = x;
        *(s32 *)(p + 0x1B0) = y;
        *(s32 *)(p + 0x1B4) = z;
    }
}

void func_8004BE64(u8 *p)
{
    *(void **)(p + 0xA0) = func_8004BE8C;
    func_8004BE8C(p);
}

INCLUDE_ASM(BLASTO_ASM "/actor", func_8004BE8C);

s32 func_8004D378(u8 *p)
{
    s32 v;

    if (*(s32 *)(p + 0xD8) != 0)
    {
        v = *(u16 *)(func_800589CC(p, 4) + 0xE) & 0xF;
        D_800CCDCC = v;
    }
    else
    {
        v = D_800CCDCC;
    }
    return v;
}

INCLUDE_ASM(BLASTO_ASM "/actor", func_8004D3C4);

s32 func_8004D560(void)
{
    func_80066900(*(s32 *)0x1F800008);
    return 2;
}

void func_8004D588(void)
{
    func_8004D5D8();
}

void func_8004D5A8(void)
{
}

void func_8004D5B0(void)
{
}

void func_8004D5B8(void)
{
}

void func_8004D5C0(void)
{
}

void func_8004D5C8(void)
{
}

void func_8004D5D0(void)
{
}

void func_8004D5D8(void)
{
}

typedef struct Node
{
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u16 tblOff;
    /* 0x04 */ u16 child;
    /* 0x06 */ u8 end;
    /* 0x07 */ u8 pad7[0x1C - 7];
} Node;

void func_8004D5E0(void *a, void *b)
{
    u8 *base = a;
    Node *e = b;
    u8 *tbl;
    u16 *q;
    s32 i;
    s32 n;
    u8 buf[8];

    do
    {
        i = 0;
        tbl = D_800CDE90 + *(s32 *)(D_800CDE90 + 0x94) + e->tblOff;
        n = *(s32 *)tbl;
        tbl += 4;
        if (n > 0)
        {
            q = (u16 *)(tbl + 8);
            do
            {
                *(u8 *)(0x1F800000 + *q) = D_800CDDB8;
                i++;
                D_800CDDB8 = (*q = D_800CDDB8) + 1;
                q += 6;
            } while (i < n);
        }
        if (e->child != 0)
        {
            func_8004D5E0(base, base + e->child * 0x1C);
        }
    } while ((e++)->end != 0xFF);
}
INCLUDE_ASM(BLASTO_ASM "/actor", func_8004D6A4);

void func_8004DA68(u8 *a, s32 b)
{
    s32 off = *(s32 *)(a + 0x9C);
    u8 *p;

    D_800CDE90 = a;
    D_800CDDB8 = 0;
    p = a + off;
    func_8004D5E0(p, p);
    func_8004D6A4(b);
}
