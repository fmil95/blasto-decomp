/*
 * actor.c: actor behaviour: movement, AI and script commands on the current actor.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "actor.h"
#ifdef PLATFORM_PC
#include "psxpc.h"
#include "aim.h"
/* "Remove fall damage" (no_fall_damage=1 in blasto.ini). The game also kills whoever falls
 * for long before they land: that stays where there is nothing to land on. */
#define LANDING_HURTS(far)    ((far) && !pc_no_fall_damage())
#define FALLING_KILLS(b, far) ((far) && !(pc_no_fall_damage() && pc_floor_below((b)->unk1F4, (b)->unk1F8, (b)->unk1FC)))
#else
#define LANDING_HURTS(far)    (far)
#define FALLING_KILLS(b, far) (far)
#endif

s32 D_800CCDCC;

typedef struct Ring
{
    /* 0x000 */ u8 pad0[0x32C];
    /* 0x32C */ Slot slots[16];
    /* 0x42C */ s32 head;
} Ring;

#define CUR_SLOT ((Slot *)(((Ring *)D_800CDC9C)->head * 0x10 + (s32)D_800CDC9C + 0x32C))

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
    s32 r;

    b = NULLSAFE(u8 *, b); /* a grid cell, NULL off the grid */
    r = func_80080D58((s16) * (u16 *)(b + 0xE) >> 10, b[0x16], 0, 0);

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
s32 func_80040BCC(u8 *a, s32 *out)
{
    s32 i;
    u8 *p;
    u8 *s;
    s32 *o = out;

    i = 0;
    p = (u8 *)D_800CDC9C;
    do
    {
        s = p + ((*(s32 *)(p + 0x42C) + i) & 0xF) * 0x10;
        if (*(s32 *)(s + 0x338) != 0)
        {
            if (o != NULL)
            {
                o[0] = *(s32 *)(s + 0x32C);
                o[1] = *(s32 *)(s + 0x330);
                o[2] = *(s32 *)(s + 0x334);
            }
            *(s32 *)(a + 0x22C) = 0;
            *(s32 *)(a + 0x228) = 0;
            *(s32 *)(a + 0x224) = 0;
            *(s16 *)(a + 0x384) = 0;
            *(s32 *)(a + 0x2B4) = 0;
            *(s32 *)(a + 0x114) &= ~0x7800;
            return 1;
        }
        i++;
    } while (i < 16);
    if (o != NULL)
    {
        *(Slot *)o = *(Slot *)((u8 *)D_800CDC9C + 0x1F0);
    }
    return 0;
}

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
s32 D_800CCCCC;
s32 D_800CCD0C;
s32 D_800CCCE4;
s32 D_800CCD00;
s32 D_800CCCD0;
s32 D_800CDC78;
s32 D_800CDE78;
extern u8 *D_800CDC6C;
extern char D_800CCD60[];
extern s32 func_80060B98(void);
extern void func_80060D08(void);
extern void func_8008B584(void);
s32 func_80040BCC(u8 *a, s32 *out);

#define BODY ((ActBody *)D_800CDC9C->unk54)

void func_80040DA0(s32 a)
{
    s32 v[3];
    ActBody *b;
    u8 *p;
    u8 *q;
    s32 found;
    s32 n;

    if (D_800CDC9C->unk474 == 0)
    {
        D_800CDC9C->unk260 = D_800CDC9C->unk184;
    }
    b = BODY;
    D_800CCCCC = 0;
    D_800CCD0C = 1;
    if (b->unk60 == 0 && (q = b->unk364) != NULL && D_800CDC78 != 0x0FFFFFFF)
    {
        if (*(s16 *)(q + 0x396) < 0x5DC)
        {
            *(s16 *)(q + 0x396) = 0x5DC;
        }
        BODY->unk1F4.vy = BODY->unk1E8 = D_800CDC78;
    }
    else if (func_80040BCC((u8 *)BODY, v) != 0 && (a & 0x4E) && D_800CDC9C->unk90 != 4)
    {
        BODY->unk1E4 = v[0];
        BODY->unk1E8 = v[1];
        BODY->unk1EC = v[2];
        BODY->unk1F4.vx = v[0];
        BODY->unk1F4.vy = v[1];
        BODY->unk1F4.vz = v[2];
    }
    if (BODY->unk364 != NULL)
    {
        found = 0;
        for (p = D_800CDC6C; p != NULL; p = *(u8 **)(p + 0x14))
        {
            if (*(s32 *)(p + 0x84) == 1 && strcmp(D_800BFB50[*(s32 *)(p + 0x78)], D_800CCD60) == 0)
            {
                found = 1;
            }
        }
        if (found)
        {
            *(s16 *)(BODY->unk364 + 0x396) = 0x2EE;
            BODY->unk1F4 = D_800CDC9C->unk1F0;
        }
    }
    D_800CCD00 = BODY->unk1F4.vy;
    BODY->unk484 = 0;
    BODY->unk350 = BODY->unk352 = BODY->unk354 = 0;
    BODY->unk31C = 0;
    D_800CDE78 = D_800CDC9C->unk60 + 0x1E;
    BODY->unk154 = 0;
    BODY->unk2B4 = BODY->unk384 = 0;
    D_800CCCE4 = 0;
    D_800CCD08 = 0;
    BODY->unk224 = BODY->unk22C = 0;
    BODY->unk228 = 1;
    func_80060B98();
    func_80060D08();
    D_800CDC9C->unk328 = 0;
#ifdef PLATFORM_PC
    pc_respawned();
#else
    func_8008B584();
#endif
    b = BODY;
    if (b->unk2C4 == 1)
    {
        switch (D_800CDC9C->unk90)
        {
            case 4:
                n = 3;
                break;
            case 3:
                n = 2;
                break;
            default:
                n = b->unk60 != 0;
                break;
        }
        func_8007A3B4(n, 0);
        func_8007A5EC(D_800CDC9C->unk54, n, 0);
    }
    func_80040750(0);
    D_800CCCD0 = -1;
}

#undef BODY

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

s32 D_800CCD74;

s32 func_8004127C(s32 a, s32 b)
{
    Game *p;
    s32 r;
    s32 v;
    Obj *s;
    Obj *s2;
    Obj *s3;
    Obj *s4;
    p = (Game *)D_800CDC9C;
    r = 0;
    if (p->f474 == 0)
    {
        if (D_800CCD08 == 0)
        {
            p->obj->f288 = 0;
            s = p->obj;
            s->f2B4 = 0;
            s->f384 = 0;
            s->f22C = 0;
            s->f224 = 0;
            s2 = p->obj;
            s2->f240 = 0;
            s2->f23C = 0;
            p->f328 = 1;
            p->obj->f394 = 0;
            s3 = p->obj;
            D_800CCD08 = (a << 8) | (b & 0xFF);
            s3->fC8 |= 0x20;
            if (b >= 0)
            {
                s4 = p->obj;
                r = func_80041178((u8 *)s4, s4->f60 == 0 ? a : 1, b, 0xF);
            }
            else
            {
                D_800CCD74 = b;
            }
            return r;
        }
        if (b < 0 && D_800CCD74 == -1)
        {
            D_800CCD74 = b;
        }
        v = D_800CCD74;
        if (v < -1)
        {
            D_800CCD74 = v + 1;
            if (v + 1 >= -1)
            {
                func_8009B3A0();
                func_80066900(4);
                D_800CCD74 = 0;
            }
        }
    }
    return b;
}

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
s32 D_800CCCEC;
s32 D_800CCCCC;
s32 D_800CCD48;
extern void func_80098ED4(s32 a, s32 b);
extern void func_80095A90(s32 a, SVECTOR *v, s32 b, VECTOR *c, s32 d);
extern s32 func_800844E4(s32 a, s32 b, s32 c, s32 d);
extern s32 func_8007AD84(s32 *a, s32 b);
extern void func_8008A550(u8 *o, s32 type);

void func_800414A4(u8 *o, s32 a, s32 b)
{
    VECTOR vec;
    SVECTOR sv;
    s32 dmg;

    dmg = 0;
    if (*(s16 *)(o + 0x3E4) > 0 && D_800CCCEC == 0 && !(*(s32 *)(o + 0x114) & 2))
    {
        return;
    }
    if (*(s16 *)((u8 *)D_800CDC9C + 0x4E0) != 0)
    {
        return;
    }
    if (D_800CCD08 != 0)
    {
        return;
    }
    switch (D_800CCCEC)
    {
        case 2:
#ifdef PLATFORM_PC
            dmg += pc_panel_damage(o, 8000);
#else
            dmg += 8000;
#endif
            if (--D_800CCCCC < 0)
            {
                func_80098ED4(12, *(s16 *)(o + 0x3E4) - dmg);
                D_800CCCCC = 15;
            }
            break;
        case 1:
        case 3:
#ifdef PLATFORM_PC
            dmg += pc_panel_damage(o, 300);
#else
            dmg += 300;
#endif
            if (--D_800CCCCC < 0)
            {
                func_80098ED4(12, *(s16 *)(o + 0x3E4) - dmg);
                D_800CCCCC = 15;
            }
            break;
    }
    if (*(s32 *)((u8 *)D_800CDC9C + 0x474) == 0)
    {
        *(s16 *)(o + 0x3E4) -= dmg;
    }
    if (*(s16 *)(o + 0x3E4) <= 0 && *(u8 **)(o + 0x364) != NULL && *(s16 *)(*(u8 **)(o + 0x364) + 0x484) == 0)
    {
        sv.vx = 0;
        sv.vy = -0x1EF;
        sv.vz = -0x41;
        func_80095A90((s32)o, &sv, 1, &vec, 0);
        *(s16 *)(*(u8 **)(o + 0x364) + 0x484) = 1;
        func_800844E4((s16)func_80083C44(8, &vec, 8, 0), 0x8C, 0x8C, 0x8C);
        func_80087A90(func_8008810C(1, (s32 *)&vec, 0), 0x2F);
        func_80073464(0x78666D61, 3, -2, -2);
    }
    if ((*(s32 *)(o + 0x114) & 0xA0) == 0xA0)
    {
        if (*(s32 *)((u8 *)D_800CDC9C + 0x90) == 0)
        {
            func_8004127C(0, 5);
            func_80073464(0x31306C62, 0x27, -2, -2);
            return;
        }
        func_8004127C(a, b);
        return;
    }
    if (*(s16 *)(o + 0x3E4) > 0)
    {
        if (D_800CCD48 >= 11 && *(s32 *)(o + 0x2A0) != 14 && *(s32 *)(o + 0x298) != 8)
        {
            func_8007AD84((s32 *)o, 14);
        }
        return;
    }
    if (D_800CCCEC == 0 || *(s32 *)((u8 *)D_800CDC9C + 0x90) != 0)
    {
        func_8004127C(a, b);
        return;
    }
    switch (D_800CCCEC)
    {
        case 1:
            func_80041130();
            func_8008A550(o, 2);
            break;
        case 2:
            func_80041130();
            func_8008A550(o, 7);
            break;
        case 3:
            func_8004127C(0, 15);
            break;
    }
}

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

s32 D_800CCD5C;

void func_80041854(Act *first)
{
    Act *p;
    s32 t;
    s32 h;

    D_800CCD5C = 0;
    t = func_8004D5C0(0xC8, 0, 0);
    p = first;
    if (first != NULL)
    {
        do
        {
            if ((p->f110 & 0x120C) && p->update != (void *)func_8004BE8C)
            {
                h = p->f168;
                if (h != 0 && p->f470 == 0)
                {
                    func_8005B710(p, h, 0);
                }
            }
            p = p->next;
        } while (p != NULL);
    }
    func_8004D5C8(t);
    t = func_8004D5C0(0x1E, 0x1E, 0xC8);
    p = first;
    if (first != NULL)
    {
        do
        {
            if (p->update == (void *)func_8004BE8C && p->f470 == 0)
            {
                D_800CCFA0 = p;
                func_8005B710(p, p->f168, (s32)func_8004B634);
            }
            p = p->next;
        } while (p != NULL);
    }
    func_8004D5C8(t);
    t = func_8004D5C0(0xFF, 0xFF, 0);
    if (first != NULL)
    {
        do
        {
            if (first->f482 & 2)
            {
                first->f1E4[0] = first->f1F4[0];
                first->f1E4[1] = first->f1F4[1];
                first->f1E4[2] = first->f1F4[2];
                first->f482 &= 0xFFFD;
            }
            else if (first->f104 == 0x499602D2)
            {
                first->f100 = first->f1F4[0];
                first->f104 = first->f1F4[1];
                first->f108 = first->f1F4[2];
            }
            if (first->f470 == 0)
            {
                first->f198 = func_8005EE74(first);
                first->f1A0 = first->f19C;
                first->f19C = func_80041AA4(first->f1F4, (s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x58) + 0x1F4));
                if (first->update != NULL)
                {
                    D_800CCFA0 = first;
                    D_800CCD5C++;
                    first->update(first);
                }
            }
            else
            {
                func_8003FBF8(first, 1);
            }
            first = first->next;
        } while (first != NULL);
    }
    func_8004D5C8(t);
}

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

s16 D_800CDD58;
s16 D_800CDD40;
s32 D_800CCD34;

#ifdef PLATFORM_PC
/* "Use Mouse for regular aiming" (mouse_aim=1 in blasto.ini): the mouse turns
 * the player and tips the view as the aiming mode does, but the player goes on
 * moving and there is no reticle. It starts with the first movement of the
 * mouse and lasts while the normal camera does. */
static s32 pc_mouse_on;   /* the view and the body follow the mouse's aim */
static s32 pc_mouse_turn; /* what the mouse turns the player by in this step */
static s32 pc_mouse_body; /* underwater: how far the body was tipped in the last step */
static s32 pc_mouse_deep; /* the last step was underwater, with pc_mouse_on */
static s32 pc_mouse_side; /* the animation, for the strokes to the side */

static s32 pc_mouse_aim(void)
{
    static s32 setting = -1;

    if (setting < 0)
    {
        setting = psx_setting("mouse_aim", 1) != 0;
    }
    return setting;
}

/* The animations where the torso, and the gun with it, points where the mouse
 * does instead of as they have it: walking, running, jumping and sidesteps. With
 * the jetpack it does in all of them. */
static s32 pc_mouse_torso(s32 anim)
{
    return anim == 2 || anim == 0xB || (anim >= 0x10 && anim <= 0x16) || (anim >= 0x1A && anim <= 0x1D);
}

/* What the torso is tipped to for it (func_80046828's end), from the body, for the crosshair. */
s32 pc_mouse_elevation(void)
{
    s32 up;

    if (!pc_mouse_on)
    {
        return 0;
    }
    up = func_80041810(D_800CDD40, *(s16 *)(*(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x23C), 0x1000);
    func_80040780(&up, -0x38E, 0x38E);
    return up + 0x12C;
}
#endif

void func_80041F44(u8 *p)
{
    s32 d;
    s32 dx;
    s32 dz;
    s32 t;
    u16 v;

    D_801F72F0 = *(s32 *)((u8 *)D_800CDC9C + 0x4B4);
    D_801F8600 = *(s32 *)((u8 *)D_800CDC9C + 0x4B8);
    D_800CDD58 = 0;
    D_800CDD5C = 0;
    if (*(s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x298) != 0x20)
    {
        if (*(s32 *)((u8 *)D_800CDC9C + 0x4C4) != 0)
        {
            v = *(u16 *)(*(u8 **)(p + 0x2C) + 0x23E);
        }
        else
        {
            v = D_800CCD34;
        }
        D_800CDD42 = D_800CDD5A = v;
        D_800CDD44 = D_800CDD5C = *(u16 *)(*(u8 **)(p + 0x2C) + 0x240);
        dx = *(s32 *)(p + 0x1F4) - D_800D4168;
        dz = *(s32 *)(p + 0x1FC) - D_800D4170;
        d = csqrt((dx * dx + dz * dz) >> 12);
        D_800CDD40 = (0x1800 - func_80041C48(D_800D416C - *(s32 *)(p + 0x1F8), d + 0x4B0)) & 0xFFF;
        D_800CDD40 = (D_800CDD40 + *(s32 *)((u8 *)D_800CDC9C + 0x4A4) - 0x92) & 0xFFF;
        t = abs(D_801F20A8 * 2000 / 4096);
        if (d < t)
        {
            D_801F20A4 = func_80041D04(D_801F20A4, *(s32 *)((u8 *)D_800CDC9C + 0x4AC) - (t - d), 0x200);
        }
    }
    else
    {
        if (*(s32 *)((u8 *)D_800CDC9C + 0x4C4) != 0)
        {
            v = *(u16 *)(*(u8 **)(p + 0x2C) + 0x23E);
        }
        else
        {
            v = D_800CCD34;
        }
        D_800CDD42 = D_800CDD5A = v;
        D_801F20A8 = -0x5B8;
    }
    D_800CDD42 = D_800CDD5A = (D_800CDD42 + *(s32 *)((u8 *)D_800CDC9C + 0x4A8)) & 0xFFF;
}

void func_80042174(Act *p)
{
    u8 *t;

    p->f394 = 1;
    p->f396 = 0xD;
    p->target = *(u8 **)((u8 *)D_800CDC9C + 0x54);
    p->update = func_80042288;
    D_800BFDA4[2] = 0;
    D_800BFDA4[1] = 0;
    D_800BFDA4[0] = 0;
    func_80060BD4(0x50, 0, -0x3E8, -0x64A);
    func_80060B98();
    func_80060D08();
    *(s32 *)((u8 *)D_800CDC9C + 0x14) = *(s32 *)(p->target + 0x1F4);
    *(s32 *)((u8 *)D_800CDC9C + 0x18) = *(s32 *)(p->target + 0x1F8);
    *(s32 *)((u8 *)D_800CDC9C + 0x1C) = *(s32 *)(p->target + 0x1FC);
    p->f168 = 0x1080;
    p->f20A = 0xC8;
    p->f37C |= 0x80;
    t = *(u8 **)((u8 *)D_800CDC9C + 0x54);
    if (t != NULL)
    {
        p->f27C = *(s32 *)(t + 0x27C);
    }
    p->update(p);
}

#ifdef NON_MATCHING
/* Same logic; the shared camera tail sits after case 0 in the original and the register allocation
 * differs. */
typedef struct Foe
{
    /* 0x000 */ u8 pad0[0x1F4];
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ u8 pad200[0x206 - 0x200];
    /* 0x206 */ s16 unk206;
    /* 0x208 */ u8 pad208[0x228 - 0x208];
    /* 0x228 */ s32 unk228;
    /* 0x22C */ u8 pad22C[0x23C - 0x22C];
    /* 0x23C */ s16 unk23C;
    /* 0x23E */ s16 unk23E;
    /* 0x240 */ s16 unk240;
    /* 0x242 */ u8 pad242[0x2F2 - 0x242];
    /* 0x2F2 */ s16 unk2F2;
    /* 0x2F4 */ u8 pad2F4[0x30A - 0x2F4];
    /* 0x30A */ s16 unk30A;
    /* 0x30C */ u8 pad30C[0x394 - 0x30C];
    /* 0x394 */ s16 unk394;
    /* 0x396 */ u8 pad396[0x39C - 0x396];
    /* 0x39C */ s32 unk39C;
    /* 0x3A0 */ s32 unk3A0;
    /* 0x3A4 */ u8 pad3A4[0x470 - 0x3A4];
    /* 0x470 */ s16 unk470;
} Foe;

typedef struct Cam
{
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ Foe *target;
    /* 0x030 */ u8 pad30[0x54 - 0x30];
    /* 0x054 */ Foe *unk54;
    /* 0x058 */ u8 pad58[0x11C - 0x58];
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ u8 pad120[0x168 - 0x120];
    /* 0x168 */ s32 unk168;
    /* 0x16C */ u8 pad16C[0x1E4 - 0x16C];
    /* 0x1E4 */ VECTOR unk1E4;
    /* 0x1F4 */ VECTOR unk1F4;
    /* 0x204 */ u8 pad204[0x224 - 0x204];
    /* 0x224 */ VECTOR unk224;
    /* 0x234 */ u8 pad234[0x23C - 0x234];
    /* 0x23C */ SVECTOR unk23C;
    /* 0x244 */ u8 pad244[0x27C - 0x244];
    /* 0x27C */ s32 unk27C;
    /* 0x280 */ u8 pad280[0x380 - 0x280];
    /* 0x380 */ s32 unk380;
    /* 0x384 */ u8 pad384[0x388 - 0x384];
    /* 0x388 */ s32 unk388;
    /* 0x38C */ u8 pad38C[0x394 - 0x38C];
    /* 0x394 */ s16 unk394;
} Cam;

typedef struct CamPad
{
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ VECTOR unk14;
    /* 0x024 */ u8 pad24[0x28 - 0x24];
    /* 0x028 */ s32 unk28;
    /* 0x02C */ u8 pad2C[0x34 - 0x2C];
    /* 0x034 */ SVECTOR unk34;
    /* 0x03C */ SVECTOR unk3C;
    /* 0x044 */ u8 pad44[0x54 - 0x44];
    /* 0x054 */ Foe *unk54;
    /* 0x058 */ Foe *unk58;
    /* 0x05C */ u8 pad5C[0x60 - 0x5C];
    /* 0x060 */ s32 unk60;
    /* 0x064 */ u8 pad64[0x78 - 0x64];
    /* 0x078 */ s32 unk78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ u8 pad80[0x90 - 0x80];
    /* 0x090 */ s32 unk90;
    /* 0x094 */ u8 pad94[0x484 - 0x94];
    /* 0x484 */ s32 unk484;
    /* 0x488 */ u8 pad488[0x4A4 - 0x488];
    /* 0x4A4 */ s32 unk4A4;
    /* 0x4A8 */ u8 pad4A8[0x4AC - 0x4A8];
    /* 0x4AC */ s32 unk4AC;
    /* 0x4B0 */ s32 unk4B0;
    /* 0x4B4 */ s32 unk4B4;
    /* 0x4B8 */ s32 unk4B8;
    /* 0x4BC */ s32 unk4BC;
    /* 0x4C0 */ s32 unk4C0;
    /* 0x4C4 */ u8 pad4C4[0x4D8 - 0x4C4];
    /* 0x4D8 */ s32 unk4D8;
} CamPad;

#define CAMPAD ((CamPad *)D_800CDC9C)

extern VECTOR D_80034B6C;
extern SVECTOR D_800CCD78;
s32 D_800CCCC8;
s32 D_800CCD80;
s32 D_800CCD84;
s16 D_800CDA76;
extern VECTOR D_800CDFF8;
extern s32 D_801F20A0;
extern s32 D_801F44A0;
extern s32 D_801F44A4;
extern s32 D_801F4660;
extern s32 D_801FB4F8;
extern s32 D_801FB4FC;
extern s32 D_801FB500;
extern s32 D_801FB504;
extern void func_80096514(CamPad *p);

void func_80042288(Act *arg)
{
    Cam *c = (Cam *)arg;
    MATRIX m;
    VECTOR pos;
    SVECTOR rot2;
    SVECTOR rot;
    s32 h;
    s32 moved;
    s32 v;
    s32 sv;
    s32 d;

    pos = D_80034B6C;
    memset((u8 *)&rot, 0, sizeof(SVECTOR));
    rot.vx = 0;
    rot.vz = -100;
    rot.vy = -0x2BC000 / CAMPAD->unk28;
    rot2 = rot;
    rot = D_800CCD78;
    h = func_8006F2F4(c->unk1F4.vx, c->unk1F4.vz);
    if (h > 0xFFFFFE)
    {
        if (CAMPAD->unk90 == 4)
        {
            h = -0xFFFFFF;
        }
        else
        {
            h = 0xFFFFFF;
        }
    }
    c->unk27C = h;
    if (c->unk27C < c->unk1F4.vy)
    {
        if (!(c->unk380 & 0x80))
        {
            func_8006371C(c, 0x12, 0);
        }
        c->unk380 = (c->unk380 | 0x80) & ~0x8000;
    }
    else
    {
        if (!(c->unk380 & 0x8000))
        {
            func_8006371C(c, 0x1B, 0);
        }
        c->unk380 = (c->unk380 | 0x8000) & ~0x80;
    }
    if (c->unk394 != 0xB)
    {
        if (D_800BFDA4[0] > 0)
        {
            D_800BFDA4[0]--;
        }
        else
        {
            D_800D4168 = c->target->unk1F4;
            D_800D4170 = c->target->unk1FC;
        }
        if (D_800BFDA4[1] > 0)
        {
            D_800BFDA4[1]--;
        }
        else
        {
            D_800D416C = c->target->unk1F8 - c->target->unk206;
        }
    }
    D_801F44A0 = CAMPAD->unk4BC;
    D_801F44A4 = CAMPAD->unk4BC / 2;
    D_801F20A0 = 0;
    D_801F4660 = CAMPAD->unk4C0;
    D_801F20A4 = CAMPAD->unk4AC;
    D_801F20A8 = CAMPAD->unk4B0;
    if (c->unk394 == 9)
    {
        c->target = c->unk54;
    }
    else
    {
        c->target = CAMPAD->unk54;
    }
    switch (c->unk394)
    {
        case 0:
            D_800CDD42 = D_800CDD5A = (D_800CCD34 + 0x400) & 0xFFF;
            func_80041F44((u8 *)c);
            break;
        case 1:
#ifdef PLATFORM_PC
            if (pc_mouse_on)
            {
                /* the aiming camera (case 4), behind the player */
                D_801F72F0 = CAMPAD->unk4B4;
                D_801F8600 = CAMPAD->unk4B8;
                D_800CDD42 = D_800CDD5A = D_800CCD34 & 0xFFF;
                D_800CDD58 = (D_800CDD40 + 0x136) & 0xFFF;
                D_800CDD44 = D_800CDD5C = 0;
                D_801F20A4 = -0x3E8;
                break;
            }
#endif
            sv = CAMPAD->unk4A4;
            if (D_800BFDA4[1] == 0)
            {
                d = CAMPAD->unk54->unk228;
                if (d > 0x32)
                {
                    CAMPAD->unk4A4 = sv - (d - 0x32) * 0x1B58 / 4096;
                }
            }
            func_80041F44((u8 *)c);
            D_800CDD44 = D_800CDD5C = 0;
            CAMPAD->unk4A4 = sv;
            break;
        case 2:
            D_800CDD42 = D_800CDD5A = (D_800CCD34 - 0x155) & 0xFFF;
            func_80041F44((u8 *)c);
            break;
        case 3:
            D_800CDD5A = D_800CDD42 = (D_800CDD42 + 0x22) & 0xFFF;
            func_80041F44((u8 *)c);
            break;
        case 7:
            D_800CDD42 = D_800CDD5A = (D_800CCD34 + D_801FB4FC) & 0xFFF;
            D_800CDD44 = D_800CDD5C = D_801FB500 & 0xFFF;
            D_801F20A8 = D_801FB504;
            D_800CDD40 = D_801FB4F8 & 0xFFF;
            D_800CDD58 = (D_800CDD40 + 0x136) & 0xFFF;
            break;
        case 4:
            if (CAMPAD->unk90 != 5 && CAMPAD->unk78 == 0 && CAMPAD->unk7C == 0)
            {
                func_80096514(CAMPAD);
            }
            D_800CDD44 = D_800CDD5C = 0;
            D_801F20A4 = -0x3E8;
            break;
        case 5:
#ifdef PLATFORM_PC
            if (pc_mouse_on)
            {
                /* the aiming camera (case 4) here too */
                D_801F72F0 = CAMPAD->unk4B4;
                D_801F8600 = CAMPAD->unk4B8;
                D_800CDD42 = D_800CDD5A = D_800CCD34 & 0xFFF;
                D_800CDD58 = (D_800CDD40 + 0x136) & 0xFFF;
                D_800CDD44 = D_800CDD5C = 0;
                D_801F20A4 = -0x3E8;
                break;
            }
#endif
            D_800D416C = c->target->unk1F8 - (c->target->unk206 >> 1);
            D_801F72F0 = CAMPAD->unk4B4;
            D_801F8600 = CAMPAD->unk4B8;
            D_800CDD5C = 0;
            D_800CDD42 = D_800CDD5A = D_800CCD34;
            D_800CDD40 = D_800CDD58 = (c->target->unk23C + CAMPAD->unk4A4) & 0xFFF;
            D_800CDD44 = D_800CDD5C = c->target->unk240;
            break;
        case 6:
            D_800CDD5A = D_800CDD42 = (D_800CDD42 + 0x22) & 0xFFF;
            c->target->unk23E = c->unk388;
            c->target->unk2F2 = 0;
            c->target->unk30A = 0;
            func_80041F44((u8 *)c);
            break;
        case 9:
            if (c->unk54 == NULL)
            {
                c->target = CAMPAD->unk54;
                CAMPAD->unk58->unk394 = 1;
                return;
            }
            if (c->unk54->unk470 != 0)
            {
                if (c->target != CAMPAD->unk54)
                {
                    func_80060E0C();
                }
                return;
            }
            func_80041EC0(&CAMPAD->unk3C.vx, &CAMPAD->unk3C.vx, &c->unk54->unk23C,
                          c->unk54->unk39C == 0 ? 0x1000 : 0x1000 / c->unk54->unk39C);
            v = c->unk54->unk3A0 == 0 ? 0x1000 : 0x1000 / c->unk54->unk3A0;
            func_80041DA0((s32 *)&CAMPAD->unk14, (s32 *)&CAMPAD->unk14, (s32 *)&c->unk54->unk1F4, v, v);
            c->unk1F4.vx = c->unk54->unk1F4;
            c->unk1F4.vy = c->unk54->unk1F8;
            c->unk1F4.vz = c->unk54->unk1FC;
            D_801F20A8 = CAMPAD->unk4B0;
            return;
        case 10:
            D_801F20A4 = 0x6E;
            D_800D416C -= 0x6E;
            CAMPAD->unk54->unk23C = 0;
            func_80041F44((u8 *)c);
            break;
        case 8:
        case 11:
            func_80041F44((u8 *)c);
            break;
    }
    func_80041E30(&CAMPAD->unk34.vx, &CAMPAD->unk34.vx, &D_801F20A0, D_801F4660, D_801F4660);
    func_80041EC0(&CAMPAD->unk3C.vx, &CAMPAD->unk3C.vx, &D_800CDD40, D_801F72F0);
    func_80041EC0(&c->unk23C.vx, &c->unk23C.vx, &D_800CDD58, D_801F8600);
    RotMatrixYXZ(&c->unk23C, &m);
    TransMatrix(&m, &pos);
    ApplyMatrix(&m, &CAMPAD->unk34, &c->unk224);
    c->unk1F4.vx = D_800D4168;
    c->unk1F4.vy = D_800D416C;
    c->unk1F4.vz = D_800D4170;
    func_8005B710(c, c->unk168, 0);
    if (CAMPAD->unk4D8 != 0)
    {
        moved = 0;
        if (D_800CCD08 != 0)
        {
            D_800CCD80 = 0;
        }
        if (D_800CDFF8.vx != D_800D4168 || D_800CDFF8.vy != D_800D416C || D_800CDFF8.vz != D_800D4170 ||
            D_800CDA76 != (s16)D_800CDD42)
        {
            moved = 1;
        }
        if (D_800CCD80 != 0 && D_800CCD84 == 0 && c->unk11C == D_800CCD80 && moved == 0)
        {
            c->unk1F4 = c->unk1E4;
        }
        else
        {
            D_800CCD80 = D_800CCD84;
            D_800CCD84 = c->unk11C;
        }
        D_800CDFF8 = *(VECTOR *)&D_800D4168;
        D_800CDA76 = D_800CDD42;
    }
    if (c->unk1F4.vy <= c->unk27C + 0x12C && c->unk1F4.vy >= c->unk27C - 0x3E8)
    {
        D_801F44A0 = 0x800;
        if (c->unk27C >= c->unk1F4.vy)
        {
            c->unk1F4.vy = c->unk27C - 0x4E2;
        }
        else
        {
            c->unk1F4.vy = c->unk27C + 0x12C;
        }
    }
    func_80041DA0((s32 *)&CAMPAD->unk14, (s32 *)&CAMPAD->unk14, (s32 *)&c->unk1F4, D_801F44A0, D_801F44A4);
    CAMPAD->unk484 = 1;
    if (c->unk27C < c->unk1F4.vy)
    {
        CAMPAD->unk484 = 0;
    }
    if (CAMPAD->unk60 & 1)
    {
        CAMPAD->unk14.vy += D_800CCCC8 * D_801F44A4 / 4096;
    }
    else
    {
        v = D_800CCCC8 * D_801F44A4 / 4096;
        D_800CCCC8 /= 2;
        CAMPAD->unk14.vy -= v;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/actor", func_80042288);
#endif

s32 func_80042D9C(s16 *p)
{
    /* Callers pass the player's grid cell, which is NULL off the grid (the PS1
     * reads low RAM there). */
    p = NULLSAFE(s16 *, p);
    return func_80041C48(p[0], p[2]);
}

s32 func_80042DC8(u8 *n, s32 *pos)
{
    s32 *g = *(s32 **)(n + 0x20);
    u8 *q = *(u8 **)((u8 *)D_800CDC9C->unk54 + 0x364);

    if (q != NULL)
    {
        if (*(s16 *)(q + 0x396) <= 0)
        {
            return 1;
        }
        if (g[4] - *(s32 *)(n + 0x6C) + g[1] * g[7] + 10000 < pos[1])
        {
            return 0;
        }
    }
    else if (g[4] - *(s32 *)(n + 0x6C) + g[1] * g[7] + 10000 < pos[1])
    {
        return 0;
    }
    if (pos[0] < g[3] - *(s32 *)(n + 0x68) - 5000)
    {
        return 0;
    }
    if (pos[1] < g[4] - *(s32 *)(n + 0x6C) - 2000)
    {
        return 0;
    }
    if (pos[2] < g[5] - *(s32 *)(n + 0x70) - 5000)
    {
        return 0;
    }
    if (g[3] - *(s32 *)(n + 0x68) + g[0] * g[6] + 5000 < pos[0])
    {
        return 0;
    }
    if (g[5] - *(s32 *)(n + 0x70) + g[2] * g[8] + 5000 < pos[2])
    {
        return 0;
    }
    return 1;
}
typedef struct Pl
{
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ u8 pad30[0x60 - 0x30];
    /* 0x060 */ s32 unk60;
    /* 0x064 */ u8 pad64[0xC8 - 0x64];
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ u8 padCC[0xD0 - 0xCC];
    /* 0x0D0 */ s32 unkD0;
    /* 0x0D4 */ u8 padD4[0xD8 - 0xD4];
    /* 0x0D8 */ s32 unkD8;
    /* 0x0DC */ u8 padDC[0x114 - 0xDC];
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ s32 unk120;
    /* 0x124 */ u8 pad124[0x148 - 0x124];
    /* 0x148 */ struct Pl *unk148;
    /* 0x14C */ s32 unk14C;
    /* 0x150 */ struct Pl *unk150;
    /* 0x154 */ s16 unk154;
    /* 0x156 */ u8 pad156[0x158 - 0x156];
    /* 0x158 */ s32 unk158;
    /* 0x15C */ s32 unk15C;
    /* 0x160 */ s32 unk160;
    /* 0x164 */ u8 pad164[0x168 - 0x164];
    /* 0x168 */ s32 unk168;
    /* 0x16C */ u8 pad16C[0x1E4 - 0x16C];
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ s32 unk1F0;
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ s32 unk200;
    /* 0x204 */ s16 unk204;
    /* 0x206 */ s16 unk206;
    /* 0x208 */ s16 unk208;
    /* 0x20A */ u8 pad20A[0x20E - 0x20A];
    /* 0x20E */ s16 unk20E;
    /* 0x210 */ u8 pad210[0x224 - 0x210];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ s32 unk228;
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ u8 pad230[0x23C - 0x230];
    /* 0x23C */ s16 unk23C;
    /* 0x23E */ s16 unk23E;
    /* 0x240 */ s16 unk240;
    /* 0x242 */ u8 pad242[0x256 - 0x242];
    /* 0x256 */ s16 unk256;
    /* 0x258 */ u8 pad258[0x27C - 0x258];
    /* 0x27C */ s32 unk27C;
    /* 0x280 */ u8 pad280[0x288 - 0x280];
    /* 0x288 */ s32 unk288;
    /* 0x28C */ s32 unk28C;
    /* 0x290 */ u8 pad290[0x294 - 0x290];
    /* 0x294 */ s32 unk294;
    /* 0x298 */ s32 unk298;
    /* 0x29C */ u8 pad29C[0x2A0 - 0x29C];
    /* 0x2A0 */ s32 unk2A0;
    /* 0x2A4 */ s32 unk2A4;
    /* 0x2A8 */ s32 unk2A8;
    /* 0x2AC */ s32 unk2AC;
    /* 0x2B0 */ s32 unk2B0;
    /* 0x2B4 */ s32 unk2B4;
    /* 0x2B8 */ u8 pad2B8[0x2C0 - 0x2B8];
    /* 0x2C0 */ s32 unk2C0;
    /* 0x2C4 */ s32 unk2C4;
    /* 0x2C8 */ s32 unk2C8;
    /* 0x2CC */ u8 pad2CC[0x2E8 - 0x2CC];
    /* 0x2E8 */ s32 unk2E8;
    /* 0x2EC */ u8 pad2EC[0x2F2 - 0x2EC];
    /* 0x2F2 */ s16 unk2F2;
    /* 0x2F4 */ u8 pad2F4[0x300 - 0x2F4];
    /* 0x300 */ s32 unk300;
    /* 0x304 */ u8 pad304[0x308 - 0x304];
    /* 0x308 */ s16 unk308;
    /* 0x30A */ s16 unk30A;
    /* 0x30C */ s16 unk30C;
    /* 0x30E */ u8 pad30E[0x364 - 0x30E];
    /* 0x364 */ struct Pl *unk364;
    /* 0x368 */ u8 pad368[0x380 - 0x368];
    /* 0x380 */ s32 unk380;
    /* 0x384 */ s16 unk384;
    /* 0x386 */ u8 pad386[0x390 - 0x386];
    /* 0x390 */ s32 unk390;
    /* 0x394 */ s16 unk394;
    /* 0x396 */ s16 unk396;
    /* 0x398 */ s16 unk398;
    /* 0x39A */ u8 pad39A[0x3E6 - 0x39A];
    /* 0x3E6 */ s16 unk3E6;
    /* 0x3E8 */ u8 pad3E8[0x470 - 0x3E8];
    /* 0x470 */ s16 unk470;
    /* 0x472 */ u8 pad472[0x47C - 0x472];
    /* 0x47C */ s16 unk47C;
    /* 0x47E */ u8 pad47E[0x484 - 0x47E];
    /* 0x484 */ s16 unk484;
} Pl;

typedef struct Tri
{
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 pad4[0xA - 0x4];
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 padC[0xE - 0xC];
    /* 0x0E */ u16 flags;
    /* 0x10 */ u8 pad10[0x12 - 0x10];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u8 pad14[0x16 - 0x14];
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 pad17[0x1A - 0x17];
    /* 0x1A */ s16 unk1A;
} Tri;

typedef struct Pad
{
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ s32 unk48;
    /* 0x04C */ u8 pad4C[0x54 - 0x4C];
    /* 0x054 */ Pl *unk54;
    /* 0x058 */ Pl *unk58;
    /* 0x05C */ u8 pad5C[0x60 - 0x5C];
    /* 0x060 */ s32 unk60;
    /* 0x064 */ u8 pad64[0x6C - 0x64];
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ s32 unk74;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ u8 pad80[0x90 - 0x80];
    /* 0x090 */ s32 unk90;
    /* 0x094 */ s32 unk94;
    /* 0x098 */ u8 pad98[0x124 - 0x98];
    /* 0x124 */ s16 unk124;
    /* 0x126 */ u8 pad126[0x1EC - 0x126];
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ u8 pad1F0[0x2D0 - 0x1F0];
    /* 0x2D0 */ s32 unk2D0;
    /* 0x2D4 */ u8 pad2D4[0x328 - 0x2D4];
    /* 0x328 */ s32 unk328;
    /* 0x32C */ u8 pad32C[0x474 - 0x32C];
    /* 0x474 */ s32 unk474;
    /* 0x478 */ s32 unk478;
    /* 0x47C */ u8 pad47C[0x490 - 0x47C];
    /* 0x490 */ s32 unk490;
    /* 0x494 */ u8 pad494[0x4A4 - 0x494];
    /* 0x4A4 */ s32 unk4A4;
    /* 0x4A8 */ u8 pad4A8[0x4DE - 0x4A8];
    /* 0x4DE */ s16 unk4DE;
    /* 0x4E0 */ s16 unk4E0;
} Pad;

#define PAD    ((Pad *)D_800CDC9C)
#define ABS(x) ((x) < 0 ? -(x) : (x))

extern VECTOR D_80034B6C;
extern VECTOR D_80034B7C;

extern u8 *D_800CCF98;
extern s32 D_800CDC08;
extern s32 D_800CDC24;
extern s32 D_800CDC28;
extern s32 D_800CDE04;
extern VECTOR D_801FC408;
extern s32 D_800CDE80;
extern Tri *func_80059A3C(VECTOR *a, VECTOR *b, s32 c, s32 d);
extern Tri *func_80058A8C(s32 a, s32 b, s32 c, Tri *d);
extern s32 func_8005EFD4(Pl *a, s32 b, s32 c, s32 d);
extern void func_80078204(Pl *a, s32 b, s32 c);
extern s32 func_8007B40C(Pl *a, s32 b);
extern void func_8008FAAC(void);
extern void func_80099DF8(void);

typedef struct Zone
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct Zone *next;
    /* 0x18 */ u8 pad18[0x84 - 0x18];
    /* 0x84 */ s32 active;
} Zone;

s32 D_800CCCD0;
s32 D_800CCCD4;
s32 D_800CCCD8;
s32 D_800CCCE0;
s32 D_800CCCF0;
s32 D_800CCCF4;
s32 D_800CCD4C;
s32 D_800CCD58;
s32 D_800CDA7C;
s16 D_800CDDDC;
s16 D_800CDEE8;
extern s32 D_800C3C30[];
extern u8 D_800CCD88[];
extern u8 D_800CCD90[];
extern s32 D_800CDC08;
extern s32 D_801FB4F8;
extern s32 D_801FB4FC;
extern s32 D_801FB500;
extern s32 D_801FB504;
extern VECTOR D_801FC408;
extern void func_80060AF0(void *a, s32 b, s32 c, s32 d, s32 e);
extern s32 func_8008D53C(void);
extern void func_8008C050(s32 a);
extern void func_8007A880(void *a, s32 b);
extern s32 func_80062F0C(s32 a, u8 *b);
extern void func_80062A54(s32 a);
extern s32 func_80044194();
s32 D_800CCD14;

/* The pad words are read through a struct, so gcc reloads them after stores to other structs. */
typedef struct Buttons
{
    s32 held;
} Buttons;
#define HELD (((Buttons *)&D_800CDE80)->held)

#ifdef PLATFORM_PC
/* The swimming animations with the head out of the water. */
static s32 pc_afloat(s32 anim)
{
    return anim == 0 || anim == 9 || anim == 0xD || anim == 0xE;
}

/* The view underwater. It may be as far from where the body points as in the
 * aiming mode; when the mouse goes on, the body tips along, so that the view
 * gets everywhere. The keys that tip the body take the view with them. */
static void pc_mouse_dive(Pl *b, s32 pitch)
{
    s32 body = func_80041810(b->unk23C & 0xFFF, 0, 0x1000);
    s32 view = func_80041810(D_800CDD40 & 0xFFF, 0, 0x1000) + pitch;
    s32 over;
    s32 to;

    if (pc_mouse_deep && (((HELD | D_800CDC08) & 0x5000) || PAD->unk74 != 0))
    {
        view += func_80041810(body, pc_mouse_body, 0x1000);
    }
    func_80040780(&view, -0x3F4, 0x3F4);
    over = view - body;
    func_80040780(&over, 0x18F, 0x4AC);
    over = view - body - over;
    if (((over > 0 && pitch > 0) || (over < 0 && pitch < 0)) && b->unk298 != 5 && body >= -0x78F && body <= -0xC)
    {
        to = body + over;
        func_80040780(&to, -0x78F, -0xC); /* as far as the keys tip it */
        over -= to - body;
        body = to;
        b->unk23C = body & 0xFFF;
    }
    D_800CDD40 = (view - over / 4) & 0xFFF;
    pc_mouse_body = body;
}

/* The mouse's aim outside the aiming mode, once a step. */
static void pc_mouse_step(void)
{
    Pl *b = (Pl *)PAD->unk54;
    s32 cam = PAD->unk58->unk394;
    s32 pitch;
    s32 alt;

    /* 1 is the camera behind the player, 5 the one for swimming and 7 the one held in place; hanging from an edge is
     * no time to turn */
    if (!pc_mouse_aim() || (cam != 1 && cam != 5 && cam != 7) || PAD->unk90 == 5)
    {
        pc_mouse_on = pc_mouse_deep = 0;
        return;
    }
    psx_mouse_aim(&pc_mouse_turn, &pitch);
    if (cam != (PAD->unk90 == 4 ? 5 : 1))
    {
        pc_mouse_on = pc_mouse_deep = 0; /* a view of its own: only turn */
        return;
    }
    if (pc_mouse_turn != 0 || pitch != 0)
    {
        pc_mouse_on = 1;
    }
    if (pc_mouse_on && PAD->unk90 == 4 && !pc_afloat(b->unk298))
    {
        pc_mouse_dive(b, pitch);
        pc_mouse_deep = 1;
        return;
    }
    pc_mouse_deep = 0;
    if (pc_mouse_on && PAD->unk90 == 4)
    {
        alt = func_80041810(0x10, (D_800CDD40 + pitch) & 0xFFF, 0x1000);
        func_80040780(&alt, 0xAA, 0x3C7);
        D_800CDD40 = (0x10 - alt) & 0xFFF;
    }
    else if (pc_mouse_on)
    {
        /* as far up and down as the aiming mode goes */
        alt = func_80041810(0, (D_800CDD40 + pitch + PAD->unk4A4 - 0x13E) & 0xFFF, 0x1000);
        func_80040780(&alt, 0xAA, 0x3C7);
        D_800CDD40 = (0x13E - PAD->unk4A4 - alt) & 0xFFF;
    }
}
#endif

/* Per-frame update of the player's body: liquid, ground, falling states and the free look camera. */
void func_80042EF0(Pl *b)
{
    Tri *tile;
    Zone *z;
    Pl *p;
    s32 ret;
    s32 type;
    s32 in;
    s32 out;
    s32 h;
    s32 kind;
    s32 yaw;
    s32 pitch;
    s32 d;
    s32 step;
    s32 lim;
    s32 alt;
    s32 obj;

    func_800413C4();
    tile = (Tri *)func_800589CC(b, 1);
    if (tile != NULL)
    {
        type = tile->flags & 0xF;
        if (type == 0xF)
        {
            D_800CCCEC = 3;
        }
        if (type == 7)
        {
            D_800CCCF0 = 0xA;
        }
        if (tile->flags & 0x20)
        {
            func_80060BD4(0x50, 0, -0xC8, -0x64A);
        }
        else
        {
            func_80060BD4(0x50, 0, -0x3E8, -0x64A);
        }
    }
    if (D_800CCCF0 > 0)
    {
        D_800CCCF0--;
        tile = (Tri *)func_800589CC(b, 4);
        if (tile != NULL && (tile->flags & 0xF) == 7)
        {
            D_800CCCEC = 1;
        }
    }
    D_800CCD14 = 0;
    D_800CCCE0 = b->unk298;
    D_800CCD48++;
    func_80040A68((u8 *)b);
    if (b->unk114 & 0x400)
    {
        D_800CDA7C = 0;
    }
    if (PAD->unk60 < 0x14)
    {
        D_800CDA7C = 1;
    }
    if (D_800CDA7C != 0)
    {
        PAD->unk478 = 1;
    }
    in = 0;
    out = 0;
    for (z = (Zone *)D_800CDC6C; z != NULL; z = z->next)
    {
        if (z->active != 0)
        {
            if (func_80042DC8((u8 *)z, &PAD->unk54->unk1F4) != 0)
            {
                in = 1;
            }
            if (func_80042DC8((u8 *)z, &PAD->unk54->unk1E4) != 0)
            {
                out = 1;
            }
        }
    }
    func_8009B3A0();
    if (in == 0 && out != 0)
    {
        func_8009B3A0();
        if (b != PAD->unk58)
        {
            *(VECTOR *)&b->unk1F4 = *(VECTOR *)&b->unk1E4;
        }
    }
    if ((HELD & 3) == 3 && PAD->unk2D0 != 0)
    {
        b->unk228 = -0x96;
        HELD &= ~3;
    }
    if (D_800CCD08 == 0 && D_800CCCE4 == 0 && PAD->unk328 == 0)
    {
        h = func_8006F2F4(b->unk1F4, b->unk1FC);
        if (h > 0xFFFFFE)
        {
            if (PAD->unk90 == 4)
            {
                b->unk27C = -0xFFFFFF;
            }
            else
            {
                b->unk27C = 0xFFFFFF;
            }
        }
        else
        {
            b->unk27C = h;
        }
        if (b->unk60 != 0 && b->unkD8 != 0 && (NULLSAFE(Tri *, func_800589CC(b, 4))->flags & 0xF) == 0xA)
        {
            func_80073464(func_80077904(), 0x25, -2, -2);
            if (D_800CCCF4 == 0)
            {
                if (b->unk298 != 0xE)
                {
                    func_80040720(0xE);
                }
                b->unk1F8 = b->unk1E8;
            }
            b->unk1F4 = b->unk1E4;
            b->unk1FC = b->unk1EC;
        }
    }
    if (b->unk27C < b->unk1F8 - 0x10A && D_800CCD08 == 0 && D_800CCCE4 == 0 && PAD->unk90 != 5)
    {
        if (b->unk27C > b->unk1F8 - 0x190)
        {
            PAD->unk90 = 2;
            D_800CCCD4 = 0;
            func_800407BC((u8 *)b, b->unk380, 0x80, 0x12);
            b->unk380 &= ~0x8000;
        }
        else
        {
            PAD->unk90 = 4;
            D_800CCCD4++;
            func_800407BC((u8 *)b, b->unk380, 0x80, 0x12);
            b->unk380 &= ~0x8000;
        }
    }
    else
    {
        if (PAD->unk90 == 2)
        {
            PAD->unk90 = 0;
        }
        D_800CCCD4 = 0;
        func_800407BC((u8 *)b, b->unk380, 0x8000, 0x1B);
        b->unk380 &= ~0x80;
    }
    if (b->unk27C < b->unkD0)
    {
        PAD->unk124 = 0;
    }
    else
    {
        PAD->unk124 = 1;
    }
    func_80060AF0(b, 0, 0, 0, 0);
    if (D_800CCCE4 != 0)
    {
        func_8007A3B4(0xD, 0);
        if (PAD->unk94 > 0x46)
        {
            PAD->unk94 = PAD->unk94 * 0xE74 / 4096;
        }
        if (D_800CCCE4 < 0x1A0)
        {
            b->unk22C = 0;
            b->unk224 = 0;
            b->unk384 = 0;
            PAD->unk94 = 0;
        }
        b->unk27C = b->unk1F8 - (b->unk206 / 4 * 4 - D_800CCCE4);
        if (PAD->unk328 == 0)
        {
            if ((HELD & 0x40) && !(D_800CDC08 & 0x40))
            {
                b->unk228 = -4;
                b->unk394 = 0xA;
                b->unk398 = 0;
                b->unk390 = 0;
                func_80040720(0x14);
            }
            else
            {
                if (PAD->unk474 == 0)
                {
                    b->unk228 = 0x10;
                }
                else if (b->unk228 > 0)
                {
                    b->unk228 = 0;
                }
                func_80040720(0x15);
            }
        }
        if (D_800CCCE4 < b->unk206 / 4 && D_800CCD08 == 0)
        {
            func_80073464(0x31306C62, 0x26, -2, -2);
            func_80098ED4(-1, 0);
            if (b->unk60 != 0)
            {
                func_8004127C(0, 0xA);
                b->unk228 = 0;
                b->unk154 = 0;
            }
            else
            {
                func_8004127C(0xD, 0);
            }
            D_800CCCE4 = 0xFFFFFF;
            D_800CDC78 = b->unk1F8 - 0x1770;
        }
    }
    else if (b->unk60 != 0)
    {
        PAD->unk94 = 0x134;
    }
    else if (PAD->unk90 == 4)
    {
        PAD->unk94 = 0xF0;
    }
    else if (PAD->unk90 == 3)
    {
        PAD->unk94 = 0x134;
    }
    else
    {
        PAD->unk94 = 0x119;
    }
    if (PAD->unk90 != D_800CCCD0 && D_800CCD08 == 0 && PAD->unk328 == 0)
    {
        if (PAD->unk90 == 0 && b->unk60 != 0)
        {
            step = 1;
        }
        else
        {
            step = D_800C3C30[PAD->unk90];
        }
        func_8007A3B4(step, 0);
        obj = func_8007A5EC((s32)b, step, 0) == 1;
        if (obj)
        {
            if (PAD->unk90 == 4)
            {
                if (b->unk364 != NULL)
                {
                    func_8006371C(b->unk364, 0x1E, 0);
                }
                func_80060B98();
                func_80060D08();
            }
            if (D_800CCCD0 == 4)
            {
                obj = func_80062F0C(*(s32 *)b, D_800CCD88);
                func_8006371C(b, 0x1C, 0);
                if (obj != 0)
                {
                    func_80062A54(obj);
                }
                func_80060B98();
                func_80060D08();
            }
            switch (PAD->unk90)
            {
                case 2:
                    p = PAD->unk58;
                    if (p->unk394 != 7)
                    {
                        p->unk394 = 1;
                    }
                    if (b->unk114 & 0x400)
                    {
                        func_800406F4();
                    }
                    else
                    {
                        func_80040720(0x15);
                    }
                    break;
                case 0:
                case 1:
                    p = PAD->unk58;
                    if (p->unk394 != 7)
                    {
                        p->unk394 = 1;
                    }
                    if (D_800CCCD0 != 2)
                    {
                        if (D_800CCCD0 != 5)
                        {
                            if (!(b->unk114 & 0x400))
                            {
                                func_80040720(0x15);
                            }
                            else
                            {
                                func_800406F4();
                            }
                        }
                    }
                    else if (b->unk114 & 0x400)
                    {
                        func_800406F4();
                    }
                    break;
                case 5:
                    func_8006371C(b, 0x1B, 0);
                    p = PAD->unk58;
                    if (p->unk394 != 7)
                    {
                        p->unk394 = 1;
                    }
                    D_800CCD4C = -1;
                    if (D_800CCCD0 == 4 || D_800CCCD0 == 2)
                    {
                        func_80040720(0x22);
                    }
                    else
                    {
                        func_80040720(0x21);
                    }
                    break;
                case 3:
                    func_8006371C(b, 0x1B, 0);
                    D_801FC408.vx = 0x800;
                    p = PAD->unk58;
                    D_800CDEE8 = 0;
                    D_800CDDDC = 0;
                    if (p->unk394 != 7)
                    {
                        p->unk394 = 1;
                    }
                    func_80040720(0);
                    func_8009A4B0(0x4A, PAD->unk54->unk23E);
                    break;
                case 4:
                    if (PAD->unk328 == 0)
                    {
                        PAD->unk58->unk394 = 5;
                    }
                    D_800CDEE8 = 0;
                    D_800CDDDC = 0;
                    func_80062D60((s32)b, D_800CCD90, D_800CCD70, 0);
                    func_80073464(func_8007798C(), 0x22, -1, -2);
                    if (b->unk27C + 0x3E8 < b->unk1F8)
                    {
                        func_80040720(7);
                    }
                    else
                    {
                        func_80040720(0);
                    }
                    break;
            }
        }
        else
        {
            if (PAD->unk90 == 4)
            {
                b->unk228 /= 3;
            }
            PAD->unk90 = D_800CCCD0;
        }
    }
    D_800CCCD0 = PAD->unk90;
    if (PAD->unk328 != 0)
    {
        p = PAD->unk58;
        if (p->unk394 == 7)
        {
            p->unk394 = D_800CCD58;
        }
    }
#ifdef PLATFORM_PC
    pc_mouse_turn = 0;
    if (PAD->unk328 != 0)
    {
        pc_mouse_on = 0;
    }
#endif
    if (PAD->unk328 == 0)
    {
        if ((HELD & 4) || PAD->unk78 != 0 || (PAD->unk7C != 0 && PAD->unk58->unk394 != 9))
        {
            p = PAD->unk58;
            if (p->unk394 == 7)
            {
                if ((HELD & 4) && !(D_800CDC08 & 4))
                {
                    p->unk394 = D_800CCD58;
                }
                if (PAD->unk58->unk394 == 7)
                {
                    goto skip;
                }
            }
            {
                if (PAD->unk58->unk394 != 4)
                {
                    D_800CCD58 = PAD->unk58->unk394;
                    PAD->unk58->unk394 = 4;
                }
                if (HELD & 4)
                {
                    pitch = -(PAD->unk74 * 0x70E >> 12);
                    yaw = PAD->unk70 * 0x70E >> 12;
                    if (HELD & 0x8000)
                    {
                        yaw -= 0x38;
                    }
                    if (HELD & 0x2000)
                    {
                        yaw += 0x38;
                    }
                    if (HELD & 0x1000)
                    {
                        pitch -= 0x38;
                    }
                    if (HELD & 0x4000)
                    {
                        pitch += 0x38;
                    }
#ifdef PLATFORM_PC
                    {
                        /* the mouse moves the reticle too */
                        int mx, my;

                        psx_mouse_aim(&mx, &my);
                        yaw += mx;
                        pitch += my;
                    }
#endif
                }
                else
                {
                    pitch = -(PAD->unk7C * 0x70E >> 12);
                    yaw = PAD->unk78 * 0x70E >> 12;
                }
                d = func_80041810(b->unk23E, (s16)D_800CDD42, 0x1000);
                if ((yaw < 0 && d < 0x400) || (yaw > 0 && d > -0x400))
                {
                    D_800CDD42 += yaw;
                }
                if (PAD->unk90 != 4)
                {
                    alt = func_80041810(0, (D_800CDD40 + PAD->unk4A4 - 0x13E) & 0xFFF, 0x1000);
                    if (D_800CCCF4 == 0 && PAD->unk90 != 5)
                    {
                        func_800406F4();
                    }
                }
                else
                {
                    kind = b->unk298;
                    if (kind == 9 || kind == 0 || kind == 0xD || kind == 0xE)
                    {
                        alt = func_80041810(0xEE4, (D_800CDD40 + PAD->unk4A4) & 0xFFF, 0x1000);
                    }
                    else
                    {
                        alt = func_80041810((b->unk23C - 0x6AA) & 0xFFF, (D_800CDD40 + PAD->unk4A4) & 0xFFF, 0x1000);
                    }
                }
                if (alt < 0xAA || alt > 0x3C7)
                {
                    if (func_80041810(alt, 0x3C7, 0x1000) / 4 >= 0)
                    {
                        lim = step = func_80041810(alt, 0x3C7, 0x1000) / 4;
                    }
                    else
                    {
                        lim = -(step = func_80041810(alt, 0x3C7, 0x1000) / 4);
                    }
                    if ((func_80041810(alt, 0xAA, 0x1000) / 4 >= 0)
                            ? ((d = func_80041810(alt, 0xAA, 0x1000) / 4) < lim)
                            : (-(d = func_80041810(alt, 0xAA, 0x1000) / 4) < lim))
                    {
                        step = d;
                    }
                    D_800CDD40 += step;
                }
                if ((pitch < 0 && alt < 0x3C7) || (pitch > 0 && alt > 0xAA))
                {
                    D_800CDD40 += pitch;
                }
                D_800CDD40 &= 0xFFF;
                D_800CDD58 = (D_800CDD40 + 0x136) & 0xFFF;
                D_800CDD5A = D_800CDD42 = D_800CDD42 & 0xFFF;
            }
        }
        else
        {
            p = PAD->unk58;
            if (p->unk394 == 4)
            {
                p->unk394 = D_800CCD58;
#ifdef PLATFORM_PC
                if (pc_mouse_aim() && ((p->unk394 == 1 && PAD->unk90 <= 3) || (p->unk394 == 5 && PAD->unk90 == 4)))
                {
                    /* from the aiming mode: go on from where it looks */
                    pc_mouse_on = 1;
                    D_800CCD34 = D_800CDD42 & 0xFFF;
                }
#endif
            }
#ifdef PLATFORM_PC
            pc_mouse_step();
#endif
        }
skip:
        if (((HELD & 0x400) && !(D_800CDC08 & 0x400)) ||
            ((HELD & 4) && (((HELD & 1) && !(D_800CDC08 & 1)) || ((HELD & 0x200) && !(D_800CDC08 & 0x200)))))
        {
            p = PAD->unk58;
            if (p->unk394 != 7)
            {
                p->unk394 = 7;
                (*(VECTOR *)&D_801FB4F8).vx = D_800CDD40 & 0xFFF;
                (*(VECTOR *)&D_801FB4F8).vy = ((s16)D_800CDD42 - D_800CCD34) & 0xFFF;
                (*(VECTOR *)&D_801FB4F8).vz = (D_800CDD44 - b->unk240) & 0xFFF;
                (*(VECTOR *)&D_801FB4F8).pad = D_801F20A8;
            }
            else
            {
                p->unk394 = D_800CCD58;
            }
        }
        if (PAD->unk328 == 0 && PAD->unk90 != 5 &&
            ((b->unk298 != 7 && b->unk298 != 8 && (PAD->unk90 == 0 || PAD->unk90 == 2)) ||
             (b->unk298 != 0xA && b->unk298 != 0xC && PAD->unk90 == 4) || PAD->unk90 == 3))
        {
            ret = func_8008D53C();
            if (ret != 0)
            {
                if (D_800CCCD8 != 0 && b->unk60 == 0)
                {
                    b->unk288 = 0xE;
                }
                else
                {
                    b->unk288 = 0x1C;
                }
                func_8008C050(ret);
                func_8007A880(b, 0xC);
            }
        }
    }
    func_80044194(b);
}

#ifdef NON_MATCHING
/* Close: a few scheduling differences, one shared address and one cross-jumped tail. */
s32 D_800CCCD8;
s32 D_800CCCDC;
s32 D_800CCCF4;
s32 D_800CCCFC;
s32 D_800CCD04;
s32 D_800CCD10;
s32 D_800CCD14;
Tri *D_800CCD18;
s32 D_800CCD1C;
s32 D_800CCD20;
s32 D_800CCD24;
s32 D_800CCD38;
s32 D_800CCD44;
s32 D_800CCD4C;
s32 D_800CDA80;
s32 D_800CDC8C;
s16 D_800CDDDC;
s16 D_800CDEE8;

s32 func_80044194(Pl *b)
{
    VECTOR pos;
    VECTOR dir;
    VECTOR from;
    VECTOR to;
    VECTOR down;
    s32 ret;
    s32 f;
    Tri *t;
    Tri *hit;
    Tri *tri;
    s32 kind;
    Tri *hit2;
    Tri *tri2;
    s32 kind2;
    s32 spin;
    s32 slow;
    s32 fast;
    s32 turn;
    s32 step;
    s32 speed;
    s32 v;
    s32 a;
    s32 d;
    s32 tilt;
    s32 cur;
    s32 sway;
    s32 lean;
    s32 mag;
    s32 roll;
    s32 hold;
    s32 h;
    s32 avg;
    s32 r;

    ret = 0;
    if (PAD->unk90 != 3 && PAD->unk90 != 4)
    {
        func_8005B520(b->unk23C, b->unk23E, b->unk240, b->unk384, (s32)&b->unk224);
    }
    if (PAD->unk328 == 0)
    {
        if (PAD->unk90 != 5)
        {
            dir = D_80034B6C;
            if (PAD->unk90 != 4 && !(D_800CDC08 & 0x10) && (D_800CDE80 & 0x10))
            {
                func_8005B520(b->unk23C, D_800CCD38, b->unk240, b->unk208 + 0x1E, (s32)&dir);
                pos.vx = b->unk1F4;
                pos.vy = b->unk1F8 - 0x1CC;
                pos.vz = b->unk1FC;
                D_800CCD18 = hit = func_80059A3C(&pos, &dir, 3, 0);
                if (hit != NULL)
                {
                    tri = func_80058A8C(D_800CDE04, D_800CDC24, D_800CDC28, hit);
                    D_800CCD1C = D_800CDE04;
                    D_800CCD20 = D_800CDC24;
                    D_800CCD24 = D_800CDC28;
                    kind = (s16)tri->flags >> 10;
                    if (kind != 0 && func_80080D58(kind, tri->unk16, 0, 0) != 0)
                    {
                        func_80040750(7);
                    }
                }
                if (b->unk60 != 0 && b->unk298 != 7)
                {
                    func_8008FAAC();
                }
            }
            if ((D_800CCCD8 != 0 || PAD->unk90 == 4) && (D_800CDE80 & 0x80))
            {
                if (((PAD->unk90 == 0 && b->unk298 != 8) || (b->unk298 == 8 && b->unk294 == 3)) &&
                    func_8005EFD4(b, PAD->unk48, 2, 0x77A10) != 0)
                {
                    b->unk3E6 = 0xC8;
                    func_80040720(8);
                    D_800CDE80 &= ~0x80;
                }
                if (((PAD->unk90 == 4 && b->unk298 != 0xC) || (b->unk298 == 0xC && b->unk294 == 3)) &&
                    func_8005EFD4(b, PAD->unk48, 2, 0x9C400) != 0)
                {
                    b->unk3E6 = 0xC8;
                    func_80040720(0xC);
                    D_800CDE80 &= ~0x80;
                }
            }
        }
        b->unk154 = 0;
        b->unk28C = 0;
        switch (PAD->unk90)
        {
            case 0:
            case 1:
            case 2:
                b->unk15C = 0x1000;
                b->unk160 = b->unk158 = 0x200;
                spin = 0;
                if (D_800CDE78 < PAD->unk60 || b->unk118 != 0)
                {
                    D_800CDE78 = PAD->unk60;
                    b->unk154 = 0xC;
                }
                D_800CCCDC = 0;
                if (PAD->unk58->unk394 != 4)
                {
                    if (b->unk60 != 0)
                    {
                        fast = 0x5A;
                        slow = 0x2D;
                    }
                    else
                    {
                        fast = 0x46;
                        slow = 0x2D;
                    }
                    turn = PAD->unk70;
#ifdef PLATFORM_PC
                    if (turn != 0 || pc_mouse_turn != 0)
#else
                    if (turn != 0)
#endif
                    {
                        turn = (turn * 0x70E) >> 12;
#ifdef PLATFORM_PC
                        turn += pc_mouse_turn;
#endif
                        if (b->unk384 != 0)
                        {
                            spin = -turn;
#ifdef PLATFORM_PC
                            func_80040780(&spin, -0x50, 0x50); /* no further than the keys lean */
#endif
                        }
                        if (b->unk298 != 0x16)
                        {
                            D_800CCD34 = (D_800CCD34 + turn) & 0xFFF;
                        }
                        if (D_800CCCD8 != 0 && D_800CCD44 == 0 && b->unk2B4 == 0)
                        {
                            func_80040750(turn > 0 ? 0x18 : 0x17);
                        }
                    }
                    if (D_800CDE80 & 0x8000)
                    {
                        step = (b->unk384 == 0 ? fast : slow) / 10;
                        if (D_800CDC08 & 0x8000)
                        {
                            if (++b->unk396 > 10)
                            {
                                b->unk396 = 10;
                            }
                        }
                        else
                        {
                            b->unk396 = 1;
                        }
                        step *= b->unk396;
                        if (b->unk298 != 0x16)
                        {
                            D_800CCD34 = (D_800CCD34 - step) & 0xFFF;
                        }
                        if (D_800CCCD8 != 0 && D_800CCD44 == 0 && b->unk2B4 == 0)
                        {
                            func_80040750(0x17);
                        }
                        if (b->unk384 != 0)
                        {
                            if (D_800CCCDC != 0)
                            {
                                spin = b->unk396 * 4;
                            }
                            else
                            {
                                spin = b->unk396 * 8;
                            }
                        }
                    }
                    else if (D_800CDE80 & 0x2000)
                    {
                        step = (b->unk384 == 0 ? fast : slow) / 10;
                        if (D_800CDC08 & 0x2000)
                        {
                            if (++b->unk396 > 10)
                            {
                                b->unk396 = 10;
                            }
                        }
                        else
                        {
                            b->unk396 = 1;
                        }
                        step *= b->unk396;
                        if (b->unk298 != 0x16)
                        {
                            D_800CCD34 = (D_800CCD34 + step) & 0xFFF;
                        }
                        if (D_800CCCD8 != 0 && D_800CCD44 == 0 && b->unk2B4 == 0)
                        {
                            func_80040750(0x18);
                        }
                        if (b->unk384 != 0)
                        {
                            if (D_800CCCDC != 0)
                            {
                                spin = -(b->unk396 * 4);
                            }
                            else
                            {
                                spin = -(b->unk396 * 8);
                            }
                        }
                    }
                    if (D_800CDE80 & 8)
                    {
                        D_800CCCDC = 1;
                    }
                    if (PAD->unk74 > 0x28 && PAD->unk74 < 0x78)
                    {
                        D_800CCCDC = 1;
                    }
                    if (!(D_800CDE80 & 4) && (b->unk114 & 0x400) && D_800CCD08 == 0 && D_800CCCF4 == 0)
                    {
                        if (D_800CDE80 & 1)
                        {
                            func_80040720(D_800CCCDC != 0 ? 0x1A : 0x1C);
                        }
                        else if (D_800CDE80 & 2)
                        {
                            func_80040720(D_800CCCDC != 0 ? 0x1B : 0x1D);
                        }
                    }
                }
                b->unk240 = func_80041810(b->unk240, spin, 0x1000) * 0x7D0 / 4096;
                b->unk23C = 0;
                b->unk20E = 0;
                if (b->unk398 > 0)
                {
                    b->unk398--;
                }
                if (b->unk114 & 0x400)
                {
                    if (abs(D_801F4214) > 0x800 && (b->unk60 == 0 || (*(u16 *)(NULLSAFE(u8 *, func_800589CC(b, 1)) + 0xE) & 0xF) != 4))
                    {
                        b->unk398 = 4;
                    }
                }
                if (!(b->unk114 & 0x400))
                {
                    D_800CCD14 = 1;
                }
                else
                {
                    D_800BFDA4[1] = 0;
                }
                if (D_800CDE80 & 0x40)
                {
                    if (b->unk398 > 0 && b->unk390 == 0)
                    {
                        if (!(D_800CDC08 & 0x40))
                        {
                            if (b->unk60 != 0)
                            {
                                if (D_800BFDA4[1] == 0 && b->unk364 == NULL)
                                {
                                    D_800BFDA4[1] = 0x24;
                                }
                                b->unk390 = -0x4B;
                            }
                            else
                            {
                                if (D_800BFDA4[1] == 0 && b->unk364 == NULL)
                                {
                                    D_800BFDA4[1] = 0x19;
                                }
                                b->unk390 = -0x3C;
                            }
                            b->unk394 = 0;
                            if (D_800CCCF4 == 0 && b->unk2B4 > 0)
                            {
                                func_80040720(0x11);
                            }
                            else
                            {
                                func_80040720(0x14);
                            }
                        }
                    }
                    else
                    {
                        if (b->unk394 == 3)
                        {
                            if (b->unk60 != 0)
                            {
                                b->unk390 -= 0x2D;
                            }
                            else
                            {
                                b->unk390 -= 0x1E;
                            }
                        }
                        if (!(D_800CDC08 & 0x40))
                        {
                            D_800CCD04 = 1;
                        }
                    }
                }
                else
                {
                    D_800CCD04 = 0;
                }
                if (PAD->unk58->unk394 != 4)
                {
                    if (D_800CCCF4 != 0)
                    {
                        if (ABS(D_800CCCFC - b->unk2B4) < 0x1000 || PAD->unk2D0 != 0)
                        {
                            if ((D_800CDE80 & 0x1000) || PAD->unk74 > 0x28)
                            {
                                b->unk2B4 += 0x55;
                            }
                            else if ((D_800CDE80 & 0x4000) || PAD->unk74 < -0x28)
                            {
                                b->unk2B4 -= 0x55;
                            }
                            else
                            {
                                b->unk2B4 = 0;
                            }
                        }
                    }
                    else
                    {
                        if (D_800CDE80 & 0x1000)
                        {
                            b->unk2B4 += 0x55;
                        }
                        else if (D_800CDE80 & 0x4000)
                        {
                            b->unk2B4 -= 0x55;
                        }
                        else
                        {
                            b->unk2B4 = 0;
                        }
                        lean = PAD->unk74;
                        if (abs(lean) > 0x28)
                        {
                            b->unk2B4 = (lean * 0x119400 / 0x80000) << D_800CCCDC;
                        }
                    }
                }
                switch (PAD->unk490)
                {
                    case 0:
                        D_800CDC8C = 0;
                        break;
                    case 1:
                        if (b->unk298 != 3)
                        {
                            D_800CDC8C = 0;
                        }
                        break;
                    case 2:
                        break;
                }
                if (D_800CDC8C != 0 && D_800CCCF4 == 0 && b->unk298 == 0x11 && PAD->unk478 == 0 && PAD->unk1EC == 0)
                {
                    if (b->unk2B4 > 0)
                    {
                        if (func_800409AC((u8 *)b) != 0)
                        {
                            func_80040720(2);
                        }
                        if (b->unk298 == 2 && b->unk2C0 == 0 && (b->unk2A4 >> 8) < func_8007B40C(b, 2) - 5)
                        {
                            b->unk2B4 = 0;
                        }
                    }
                    else
                    {
                        if (b->unk2B4 == 0)
                        {
                            func_800409AC((u8 *)b);
                        }
                        if (b->unk298 == 2 && b->unk2C0 == 0)
                        {
                            func_800406F4();
                        }
                    }
                    if (b->unk148 != 0)
                    {
                        D_800CDC8C = 0;
                    }
                }
                else
                {
                    D_800CDC8C = 0;
                    if (b->unk118 != 0 && b->unk148 == 0)
                    {
                        D_800CDC8C = 1;
                    }
                }
                if (PAD->unk58->unk394 != 4 && ((D_800CDE80 & 0x4000) || PAD->unk74 < -0x28) && (D_800CDE80 & 0x40) &&
                    !(D_800CDC08 & 0x40) && b->unk298 != 0x20 && D_800CCCF4 == 0)
                {
                    if (b->unk60 != 0)
                    {
                        if (func_80040678(0x20) != 0)
                        {
                            b->unk206 = 0x320;
                            func_8006371C((void *)b->unk60, 0xA, (u32)b);
                            b->unk60 = 0;
                        }
                    }
                    else
                    {
                        func_80040720(0x20);
                    }
                }
                if (b->unk1F8 - b->unkD0 < -0xFA && D_800CCD08 == 0 && D_800CCCF4 == 0 && b->unk298 != 0x20 &&
                    D_800CCCE4 == 0)
                {
                    if (++D_800CCD10 >= 5)
                    {
                        func_80040720(0x15);
                        D_800CCCF4 = 1;
                        D_800CCD10 = 0;
                    }
                }
                return ret;
            case 4:
                b->unk160 = 0xA00;
                b->unk15C = 0xA00;
                b->unk158 = 0xA00;
                b->unk240 = 0;
                D_800CCD00 = b->unk1F8;
                if (PAD->unk58->unk394 != 4)
                {
                    if (!(D_800CDC08 & 0x10) && (D_800CDE80 & 0x10))
                    {
                        to = D_80034B6C;
                        if (b->unk298 == 0 || b->unk298 == 9)
                        {
                            func_8005B520(b->unk23C, b->unk23E, b->unk240, b->unk208 + 0x64, (s32)&to);
                        }
                        else
                        {
                            func_8005B520(b->unk23C + 0x400, b->unk23E, b->unk240, b->unk208 + 0x64, (s32)&to);
                        }
                        from.vx = b->unk1F4;
                        from.vy = b->unk1F8;
                        from.vz = b->unk1FC;
                        D_800CCD18 = hit2 = func_80059A3C(&from, &to, 3, 0);
                        if (hit2 != NULL)
                        {
                            tri2 = func_80058A8C(D_800CDE04, D_800CDC24, D_800CDC28, hit2);
                            D_800CCD1C = D_800CDE04;
                            D_800CCD20 = D_800CDC24;
                            D_800CCD24 = D_800CDC28;
                            kind2 = (s16)tri2->flags >> 10;
                            if (kind2 != 0 && func_80080D58(kind2, tri2->unk16, 0, 0) != 0)
                            {
                                func_80040750(0xA);
                            }
                        }
                    }
                    turn = PAD->unk70 / 3;
#ifdef PLATFORM_PC
                    turn += pc_mouse_turn;
#endif
                    if (turn != 0)
                    {
                        D_800CCD34 = (D_800CCD34 + turn) & 0xFFF;
                    }
                    if (PAD->unk58->unk394 != 4)
                    {
                        if (D_800CDE80 & 0x8000)
                        {
                            D_800CCD34 = (D_800CCD34 - 0x28) & 0xFFF;
                        }
                        if (D_800CDE80 & 0x2000)
                        {
                            D_800CCD34 = (D_800CCD34 + 0x28) & 0xFFF;
                        }
                    }
                }
                b->unk20E = b->unk206 / 2;
                if (b->unk298 == 9 || b->unk298 == 0 || b->unk298 == 0xD || b->unk298 == 0xE)
                {
                    func_8006371C(b, 0x1C, 0);
                    b->unk20E = 0;
                    b->unk154 = 0;
                    if (PAD->unk58->unk394 != 4)
                    {
                        if (D_800CDE80 & 0x10)
                        {
                            b->unk294 = 2;
                        }
                        if (b->unk27C + 0x190 < b->unk1F8)
                        {
                            if (D_800CDE80 & 1)
                            {
                                if (b->unk298 != 0xD)
                                {
                                    if (!(D_800CDC08 & 1))
                                    {
                                        func_80078204(b, 0x78666D61, 0x29);
                                        D_800CDDDC = 0x64;
                                    }
                                    else
                                    {
                                        D_800CDDDC = 0x28;
                                    }
                                    func_80040720(0xD);
                                }
                            }
                            else if ((D_800CDE80 & 2) && b->unk298 != 0xE)
                            {
                                if (!(D_800CDC08 & 2))
                                {
                                    func_80078204(b, 0x78666D61, 0x29);
                                    D_800CDDDC = -0x64;
                                }
                                else
                                {
                                    D_800CDDDC = -0x28;
                                }
                                func_80040720(0xE);
                            }
                        }
                        if (((D_800CDE80 & 0x1040) && PAD->unk58->unk394 != 4) || PAD->unk74 > 0x50)
                        {
                            if ((b->unk114 & 0x7000) || (t = NULL, b->unk11C != 0))
                            {
                                from = D_80034B6C;
                                down = D_80034B7C;
                                func_8005B520(0, b->unk23E, 0, b->unk208 + 0x64, (s32)&from);
                                from.vx = b->unk1F4 + from.vx;
                                from.vy = b->unk27C - 0x12C;
                                from.vz = b->unk1FC + from.vz;
                                t = func_80059A3C(&from, &down, 4, 0);
                                if (t != NULL)
                                {
                                    t = func_80058A8C(D_800CDE04, D_800CDC24, D_800CDC28, t);
                                    if (t->unk2 < 0xB54)
                                    {
                                        t = NULL;
                                    }
                                }
                            }
                            if (t != NULL)
                            {
                                b->unk23C = 0;
                                avg = (t->unkA + t->unk12 + t->unk1A) / 3;
                                h = *(s32 *)(D_800CCF98 + 0x6C) - 0x2EE;
                                b->unk2B4 = 0x100;
                                b->unk384 = 0x100;
                                b->unk1F8 = avg - h;
                                b->unk390 = 0;
                                b->unk22C = 0;
                                b->unk228 = 0;
                                b->unk224 = 0;
                                PAD->unk90 = 5;
                                func_80078204(b, 0x78666D61, 0x28);
                                func_80099DF8();
                                return ret;
                            }
                            b->unk2B4 += 8;
                        }
                        else if ((D_800CDE80 & 0x4000) && PAD->unk58->unk394 != 4)
                        {
                            b->unk2B4 -= 8;
                        }
                        else
                        {
                            b->unk2B4 /= 2;
                        }
                        if (PAD->unk74 != 0)
                        {
                            b->unk2B4 = PAD->unk74;
                        }
                        func_80040780(&b->unk2B4, -0xBC, 0xBC);
                        if ((D_800CDE80 & 0x43) == 0x40 && (b->unk298 != 0 || b->unk294 == 2))
                        {
                            b->unk23C -= 0xCC;
                            b->unk2B4 += 0x80;
                        }
                        else
                        {
                            cur = b->unk23C;
                            v = abs(cur);
                            if (v > 0x2D)
                            {
                                b->unk23C = func_80041810(cur, 0, 0x1000) >= 0 ? cur - 0x2D : cur + 0x2D;
                            }
                            else
                            {
                                b->unk23C = 0;
                            }
                        }
                    }
                    else
                    {
                        b->unk2B4 /= 2;
                    }
                    b->unk23C &= 0xFFF;
                    func_8005B520(0, b->unk23E, b->unk240, b->unk384, (s32)&b->unk224);
                    return ret;
                }
                else
                {
                    func_8006371C(b, 0x13, 0);
                    if (b->unk23C == 0)
                    {
                        b->unk23C = 0xFF4;
                    }
                    if (PAD->unk58->unk394 != 4)
                    {
                        if (b->unk27C + 0x190 < b->unk1F8)
                        {
                            if (D_800CDE80 & 1)
                            {
                                if (b->unk298 != 0x10)
                                {
                                    if (!(D_800CDC08 & 1))
                                    {
                                        func_80078204(b, 0x78666D61, 0x29);
                                        D_800CDDDC = 0x6E;
                                    }
                                    else
                                    {
                                        D_800CDDDC = 0x28;
                                    }
                                    func_80040720(0x10);
                                }
                            }
                            else if ((D_800CDE80 & 2) && b->unk298 != 0x11)
                            {
                                if (!(D_800CDC08 & 2))
                                {
                                    func_80078204(b, 0x78666D61, 0x29);
                                    D_800CDDDC = -0x6E;
                                }
                                else
                                {
                                    D_800CDDDC = -0x28;
                                }
                                func_80040720(0x11);
                            }
                        }
                        if ((D_800CDE80 & 0x4000) && PAD->unk74 >= -0x28)
                        {
                            if (D_800CDA80 != 0)
                            {
                                D_800CDA80--;
                            }
                        }
                        else
                        {
                            D_800CDA80 = 3;
                        }
                        if (((D_800CDA80 != 0 && (D_800CDE80 & 0x4000)) || PAD->unk74 < -0x28) && (D_800CDE80 & 0x40) &&
                            !(D_800CDC08 & 0x40))
                        {
                            if (b->unk298 != 5)
                            {
                                func_80040720(5);
                            }
                        }
                        if (b->unk298 != 5)
                        {
                            if (D_800CDE80 & 0x1000)
                            {
                                b->unk23C -= 0x38;
                                if (b->unk23C < 0x871)
                                {
                                    b->unk23C = 0x871;
                                }
                            }
                            else if (D_800CDE80 & 0x4000)
                            {
                                b->unk23C += 0x22;
                                if (b->unk23C > 0xFF4)
                                {
                                    b->unk23C = 0xFF4;
                                }
                            }
                        }
                        if (D_800CDE80 & 0x40)
                        {
                            if (D_800CDE80 & 8)
                            {
                                b->unk2B4 = b->unk2B4 * 0x7E9 / 4096;
                            }
                            else
                            {
                                b->unk2B4 += 8;
                            }
                            D_800CCCDC = 0;
                        }
                        else
                        {
                            if (D_800CDE80 & 8)
                            {
                                b->unk2B4 = b->unk2B4 * 0x7E9 / 4096;
                            }
                            else
                            {
                                b->unk2B4 = b->unk2B4 * 0xFD2 / 4096;
                            }
                            D_800CCCDC = 1;
                            if (b->unk1F8 < b->unk27C + 0x320)
                            {
                                if (b->unk23C > 0xAAA)
                                {
                                    b->unk23C += 0xB;
                                }
                                b->unk154 = -2;
                            }
                        }
                        if (PAD->unk74 > 0)
                        {
                            b->unk23C -= PAD->unk74 * 0x30 / 128;
                            if (b->unk23C < 0x871)
                            {
                                b->unk23C = 0x871;
                            }
                        }
                        else
                        {
                            b->unk23C -= PAD->unk74 * 0x30 / 128;
                            if (b->unk23C > 0xFF4)
                            {
                                b->unk23C = 0xFF4;
                            }
                        }
                    }
                    else
                    {
                        b->unk2B4 /= 2;
                    }
                    b->unk154 = 0;
                    b->unk23C &= 0xFFF;
                    func_8005B520((b->unk23C + 0x400) & 0xFFF, b->unk23E, b->unk240, b->unk384, (s32)&b->unk224);
                    return ret;
                }
            case 5:
                b->unk158 = 0x200;
                b->unk160 = 0x200;
                b->unk15C = 0x1000;
                b->unk240 = 0;
                b->unk23C = 0;
                b->unk20E = 0;
                b->unk28C = 1;
                if (PAD->unk58->unk394 != 4)
                {
                    if (PAD->unk74 > 0x64 || (D_800CDE80 & 0xB000) == 0x1000 ||
                        ((D_800CDE80 & 0x40) && !(D_800CDC08 & 0x40)))
                    {
                        func_80099DF8();
                        func_80040720(0x22);
                        b->unk384 = 0;
                        b->unk2B4 = 0;
                        b->unk390 = 0;
                        b->unk22C = 0;
                        b->unk228 = 0;
                        b->unk224 = 0;
                    }
                    if (b->unk298 == 0x21 && b->unk294 == 2)
                    {
                        if ((PAD->unk70 < 0 || (D_800CDE80 & 0x8001)) && D_800CCD4C != 0x23)
                        {
                            D_800CCD4C = -1;
                            func_80040750(0x23);
                        }
                        if ((PAD->unk70 > 0 || (D_800CDE80 & 0x2002)) && D_800CCD4C != 0x24)
                        {
                            D_800CCD4C = -1;
                            func_80040750(0x24);
                        }
                    }
                    if (PAD->unk74 < -0x64 || (D_800CDE80 & 0xE000) == 0x4000 ||
                        (b->unkD0 - b->unk1F8 < 0x64 && b->unk298 != 0x22))
                    {
                        PAD->unk90 = 0;
                        b->unk394 = 0;
                        func_80040750(0x14);
                        b->unk2B4 = 0;
                        b->unk390 = 0;
                        b->unk22C = 0;
                        b->unk228 = 0;
                        b->unk224 = 0;
                        func_8005B520(0, b->unk23E, 0, -0xC8, (s32)&b->unk224);
                    }
                }
                return ret;
            case 3:
                speed = b->unk224 * b->unk224 + b->unk22C * b->unk22C;
                hold = 0;
                b->unk160 = 0xED8;
                b->unk15C = 0xED8;
                b->unk158 = 0xED8;
                if (D_800CCD08 == 0)
                {
                    D_800CDC78 = b->unk1F8;
                }
                roll = 0;
                turn = PAD->unk70 / 3;
#ifdef PLATFORM_PC
                turn += pc_mouse_turn;
#endif
                tilt = 0;
                if (turn != 0)
                {
                    D_800CCD34 = (D_800CCD34 + turn) & 0xFFF;
                }
                if (PAD->unk58->unk394 != 4)
                {
                    if (D_800CDE80 & 0x8000)
                    {
                        D_800CCD34 = (D_800CCD34 - 0x28) & 0xFFF;
                    }
                    if (D_800CDE80 & 0x2000)
                    {
                        D_800CCD34 = (D_800CCD34 + 0x28) & 0xFFF;
                    }
                    if (D_800CDE80 & 0x1000)
                    {
                        D_801FC408.vx -= 0x5B;
                        if (D_801FC408.vx < 0x1B0)
                        {
                            D_801FC408.vx = 0x1B0;
                        }
                        if (speed < 0xE10)
                        {
                            func_8005B520(0, b->unk23E, 0, 8, (s32)&b->unk224);
                        }
                        tilt = 7;
                        roll = 7;
                    }
                    else if (D_800CDE80 & 0x4000)
                    {
                        D_801FC408.vx += 0x5B;
                        if (D_801FC408.vx > 0xC00)
                        {
                            D_801FC408.vx = 0xC00;
                        }
                        if (speed < 0xE10)
                        {
                            func_8005B520(0x800, b->unk23E, 0, 8, (s32)&b->unk224);
                        }
                        tilt = 7;
                        roll = 7;
                    }
                    else if ((D_800CDE80 & 8) || D_801FC408.vx < 0x400)
                    {
                        D_801FC408.vx -= func_80041810(D_801FC408.vx, 0x400, 0x1000) / 6;
                    }
                    else if (!(D_800CDE80 & 0x40))
                    {
                        D_801FC408.vx -= func_80041810(D_801FC408.vx, 0x800, 0x1000) / 8;
                    }
                    if (PAD->unk74 != 0)
                    {
                        D_801FC408.vx = (0x800 - PAD->unk74 * 8) & 0xFFF;
                    }
                    if (D_800CDEE8 == 0)
                    {
                        if (D_800CDE80 & 1)
                        {
                            D_800CDDDC = 0x82;
                            D_800CDEE8 = 0x17;
                            hold = 0xB;
                        }
                        else if (D_800CDE80 & 2)
                        {
                            D_800CDDDC = -0x82;
                            D_800CDEE8 = -0x17;
                            hold = 0xB;
                        }
                    }
                    else
                    {
                        if (D_800CDEE8 == 1 && !(D_800CDE80 & 1))
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        if (D_800CDEE8 == -1 && !(D_800CDE80 & 2))
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        if (D_800CDEE8 < 0 && (D_800CDE80 & 3) == 1)
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        if (D_800CDEE8 > 0 && (D_800CDE80 & 3) == 2)
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        hold = 0xB;
                        if (D_800CDEE8 < 0)
                        {
                            b->unk22C = 0;
                            b->unk224 = 0;
                            func_8005B520(0, (b->unk23E - 0x400) & 0xFFF, b->unk240, D_800CDDDC, (s32)&b->unk224);
                            D_800CDDDC = -0x41 - (-D_800CDDDC - 0x41) * 0xF0A / 4096;
                            if (D_800CDEE8 < -1)
                            {
                                D_800CDEE8++;
                            }
                            tilt = 9;
                            roll = 6;
                        }
                        else if (D_800CDEE8 > 0)
                        {
                            b->unk22C = 0;
                            b->unk224 = 0;
                            func_8005B520(0, (b->unk23E - 0x400) & 0xFFF, b->unk240, D_800CDDDC, (s32)&b->unk224);
                            D_800CDDDC = (D_800CDDDC - 0x41) * 0xF0A / 4096 + 0x41;
                            tilt = 6;
                            if (D_800CDEE8 > 1)
                            {
                                D_800CDEE8--;
                            }
                            roll = 9;
                        }
                    }
                    if (D_800CDE80 & 0xC)
                    {
                        b->unk396--;
                        if (b->unk154 > 0)
                        {
                            b->unk154--;
                        }
                        if (D_800CDDDC == 0 && !(D_800CDE80 & 0x40))
                        {
                            b->unk22C = 0;
                            b->unk224 = 0;
                        }
                        if ((D_800CDE80 & 0x40) && speed < 0x1324 && b->unk228 > -0x46)
                        {
                            if (tilt + roll == 0)
                            {
                                roll = 0xF;
                                tilt = 0xF;
                            }
                            if (D_800CDE80 & 0x4000)
                            {
                                func_8005B520(0x800, b->unk23E, b->unk240, 0xF, (s32)&b->unk224);
                            }
                            else
                            {
                                func_8005B520(0x800, b->unk23E, b->unk240, -0xF, (s32)&b->unk224);
                            }
                        }
                        else
                        {
                            b->unk228 = b->unk228 * 0xE10 / 4096;
                            if (tilt + roll == 0)
                            {
                                roll = 7;
                                tilt = 7;
                            }
                        }
                        a = 0;
                        if (!(D_800CDE80 & 0x40))
                        {
                            a = (D_801FC408.vx - 0x600) * 0x7D0 / 4096 & 0xFFF;
                        }
                    }
                    else
                    {
                        if (D_800CDE80 & 0x40)
                        {
                            b->unk154 = 0;
                            if (D_801FC408.vx < 0x400 && b->unk228 > 0)
                            {
                                b->unk228 /= 2;
                            }
                            if (b->unk228 > -0x47 && speed < 0xE10)
                            {
                                func_8005B520((D_801FC408.vx + 0x400) & 0xFFF, b->unk23E, b->unk240, -0x14,
                                              (s32)&b->unk224);
                                if (b->unk228 < -0x46)
                                {
                                    b->unk228 = -0x46;
                                }
                            }
                            if (tilt + roll == 0)
                            {
                                roll = 0xA;
                                tilt = 0xA;
                            }
                        }
                        else
                        {
                            b->unk154 = 0xB - hold;
                        }
                        a = (D_801FC408.vx - 0x800) * 0x3E8 / 4096 & 0xFFF;
                    }
                    r = func_80041810(b->unk23C, a, 0x1000);
                    b->unk240 = 0;
                    b->unk23C = (b->unk23C - r / 3) & 0xFFF;
                    d = (func_80041C48(b->unk224, b->unk22C) - b->unk23E) & 0xFFF;
                    if (speed > 0x640 || abs(b->unk228) > 0x1E)
                    {
                        if (b->unk228 * b->unk228 < speed)
                        {
                            if (d > 0x200 && d < 0x600)
                            {
                                func_80040720(0xC);
                            }
                            else if (d > 0x600 && d < 0xA00)
                            {
                                if (b->unk294 == 2)
                                {
                                    func_80040720(5);
                                }
                            }
                            else if (d > 0xA00 && d < 0xE00)
                            {
                                func_80040720(0xB);
                            }
                            else if (b->unk294 == 2)
                            {
                                func_80040720(6);
                            }
                        }
                        else if (b->unk228 > 0)
                        {
                            if (b->unk294 == 2)
                            {
                                func_80040720(4);
                            }
                            if (tilt + roll == 0)
                            {
                                roll = 3;
                                tilt = 3;
                            }
                        }
                        else if (b->unk294 == 2)
                        {
                            func_80040720(3);
                        }
                    }
                    else if (b->unk294 == 2)
                    {
                        func_80040720(0);
                    }
                    if (b->unk364 != NULL)
                    {
                        if (tilt > 0)
                        {
                            b->unk364->unk394 = func_80041D04(b->unk364->unk394, tilt, 0x7D0);
                        }
                        if (roll > 0)
                        {
                            b->unk364->unk398 = func_80041D04(b->unk364->unk398, roll, 0x7D0);
                        }
                    }
                    if (b->unk364 == NULL || (b->unk114 & 0x400))
                    {
                        D_800CDC78 = 0x0FFFFFFF;
                        b->unk396 = 0;
                        func_800406F4();
                        PAD->unk90 = 0;
                    }
                }
                else
                {
                    b->unk396--;
                    if (b->unk154 > 0)
                    {
                        b->unk154--;
                    }
                    b->unk228 = b->unk228 * 0xE10 / 4096;
                    b->unk364->unk394 = func_80041D04(b->unk364->unk394, 5, 0x7D0);
                    b->unk364->unk398 = func_80041D04(b->unk364->unk398, 5, 0x7D0);
                }
                return ret;
        }
    }
    return ret;
}
#else
INCLUDE_ASM(BLASTO_ASM "/actor", func_80044194);
#endif

#ifdef NON_MATCHING
/* Close: a few register choices (the -1 constant kept in $s0, case 9's counter), one
 * not cross-jumped call and some scheduling differences. */
s32 D_800CCCD4;
s32 D_800CCCE0;
s32 D_800CCCF8;
s32 D_800CCD28;
s32 D_800CCD2C;
s32 D_800CCD30;
s32 D_800CCD3C;
s32 D_800CCD40;
s32 D_800CCD98;
s32 D_800CDA84;
extern u8 D_800CCD88[];
extern s32 D_800CD150;
extern s32 func_80049EF4();
extern s32 func_8007AB54();
extern s32 func_8007AC6C();
extern s32 func_8007AEEC(Pl *a, s32 b, s32 c, s32 d);
extern s32 func_8007AE04(Pl *a, s32 b);
extern void func_80097F9C(void);
extern void func_800991F8(Pl *b);
extern s32 func_8007B3E8(u8 *a0, s32 a1);
extern s32 func_8004D3C4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);

s32 func_80046828(Pl *b)
{
    VECTOR from;
    VECTOR to;
    s32 rx;
    s32 ry;
    s32 lim;
    s32 snd;
    s32 d;
    s32 dy;
    s32 k;
    s32 s;
    s32 avg;
    s32 ok;
    s32 n;
    s32 spd;
    s32 diff;
    s32 r;
    s32 a;
    s32 q;
    s16 h;
    Tri *t;
    Tri *tri;
    Pl *p;

    func_80040780(&b->unk2B4, -PAD->unk94, PAD->unk94);
    D_800CCCF4 = 0;
    switch (PAD->unk90)
    {
        case 4:
            if (b->unk2C4 == 1 || PAD->unk328 != 0)
            {
                b->unk2E8 = 0;
                b->unk300 = 0;
                D_800CCD38 = D_800CCD34;
            }
            else
            {
                if (PAD->unk58->unk394 != 4)
                {
                    b->unk300 = 0;
                    b->unk2E8 = 0;
#ifdef PLATFORM_PC
                    if (pc_mouse_on && pc_afloat(b->unk298))
                    {
                        b->unk2E8 = 0x13;
                    }
#endif
                }
                else
                {
                    b->unk2E8 = 0x13;
                    b->unk2B4 = 0;
                    if (b->unk294 == 2)
                    {
                        b->unk300 = 0xF;
                    }
                }
                D_800CCD40 = 0;
                D_800CCD44 = 0;
                b->unk23E = (b->unk23E + func_80041810(D_800CCD34, b->unk23E, 0x1000) / 3) & 0xFFF;
            }
            d = func_80041810(D_800CCD34, D_800CCD38, 0x1000);
            if (d != 0)
            {
                D_800CCD38 = (D_800CCD38 + d) & 0xFFF;
            }
            else
            {
                D_800CCD38 = D_800CCD34;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 5:
            if (b->unk2C4 == 1 || PAD->unk328 != 0)
            {
                D_800CCD38 = D_800CCD34;
            }
            else
            {
                switch (b->unk298)
                {
                    case 0x17:
                    case 0x18:
                        b->unk2E8 = 0x13;
                        b->unk300 = 0xF;
                        if (D_800CCD40 > 0x1E || (func_80041810(D_800CCD34, b->unk23E, 0x1000) >= 0
                                                      ? func_80041810(D_800CCD34, b->unk23E, 0x1000)
                                                      : -func_80041810(D_800CCD34, b->unk23E, 0x1000)) > 0x155)
                        {
                            if (D_800CCD44 == 0)
                            {
                                D_800CCD40 = 0;
                                D_800CCD44 = 1;
                            }
                        }
                        if (D_800CCD3C != D_800CCD38)
                        {
                            D_800CCD40 = 0;
                        }
                        else
                        {
                            D_800CCD40++;
                        }
                        D_800CCD3C = D_800CCD38;
                        break;
                    case 0x20:
                        D_800CCD40 = 0;
                        D_800CCD44 = 0;
                        D_800CCD34 = b->unk23E;
                        b->unk23E = (b->unk23E + func_80041810(D_800CCD34, b->unk23E, 0x1000) / 3) & 0xFFF;
                        break;
                    case 0x1F:
                        D_800CCD40 = 0;
                        D_800CCD44 = 0;
                        b->unk23E = (b->unk23E + func_80041810(D_800CCD34, b->unk23E, 0x1000) / 3) & 0xFFF;
                        break;
                    default:
                        if (PAD->unk58->unk394 != 4)
                        {
                            if (b->unk294 == 2)
                            {
#ifdef PLATFORM_PC
                                if (b->unk298 == 0 || (pc_mouse_on && pc_mouse_torso(b->unk298)))
#else
                                if (b->unk298 == 0)
#endif
                                {
                                    b->unk300 = 0xF;
                                }
                                else
                                {
                                    b->unk300 = 0;
                                }
                            }
                            b->unk2E8 = 0x13;
                        }
                        else
                        {
                            b->unk2E8 = 0x13;
                            b->unk2B4 = 0;
                            if (b->unk294 == 2)
                            {
                                b->unk300 = 0xF;
                            }
                        }
                        D_800CCD40 = 0;
                        D_800CCD44 = 0;
                        b->unk23E = (b->unk23E + func_80041810(D_800CCD34, b->unk23E, 0x1000) / 3) & 0xFFF;
                        break;
                }
            }
            d = func_80041810(D_800CCD34, D_800CCD38, 0x1000);
            if (d != 0)
            {
                D_800CCD38 = (D_800CCD38 + d) & 0xFFF;
            }
            else
            {
                D_800CCD38 = D_800CCD34;
            }
            break;
        case 3:
            b->unk300 = 0xF;
#ifdef PLATFORM_PC
            if (PAD->unk58->unk394 != 4 && !pc_mouse_on)
#else
            if (PAD->unk58->unk394 != 4)
#endif
            {
                b->unk300 = 0;
            }
            else
            {
                b->unk2E8 = 0x13;
            }
            D_800CCD40 = 0;
            b->unk23E = (b->unk23E + func_80041810(D_800CCD34, b->unk23E, 0x1000) / 4) & 0xFFF;
            d = func_80041810(D_800CCD34, D_800CCD38, 0x1000);
            if (d != 0)
            {
                D_800CCD38 = (D_800CCD38 + d) & 0xFFF;
            }
            else
            {
                D_800CCD38 = D_800CCD34;
            }
            break;
    }

    if (D_800CCCD8 == 0)
    {
        D_800CCD28 = 0;
        D_800CCD30 = 0;
    }
    switch (b->unk2A0)
    {
        case 0:
            b->unk288 = 0;
            b->unk2AC = b->unk2A4;
            b->unk2B0 = b->unk2A8;
            break;
        case 0xE:
            D_800CCD30 = 0;
            D_800CCD48 = 0;
            b->unk288 = 0xE;
            if (func_8007AEEC(b, 0xE, 0x100, 0x100) == 3)
            {
                b->unk288 = 0;
                func_8007AE04(b, 0);
            }
            break;
        case 0xC:
            D_800CCD30 = 0;
            if (func_8007AEEC(b, 0xC, 0x119, 0x100) == 3)
            {
                b->unk288 = 0;
                func_8007AE04(b, 0);
            }
            break;
        case 0xD:
            D_800CCD30 = 0;
            if (D_800CCCD8 != 0 && b->unk60 == 0)
            {
                b->unk288 = 0xE;
            }
            else
            {
                b->unk288 = 0x1C;
            }
            if (func_8007AEEC(b, 0xD, 0x119, 0x100) == 3)
            {
                b->unk288 = 0;
                func_8007AE04(b, 0);
            }
            break;
    }

    D_800CCCD8 = 0;
    if (D_800CCD08 == 0)
    {
        b->unk256 = 0x1000;
    }
    switch (PAD->unk90)
    {
        case 0:
        case 1:
        case 2:
        case 5:
            if (b->unk2C4 == 1 || (u16)b->unk2C0 == 4)
            {
                func_80049EF4(b);
            }
            else
            {
                switch (b->unk298)
                {
                    case 0:
                    case 0x17:
                    case 0x18:
                        snd = b->unk2A4;
                        b->unk384 = 0;
                        D_800CCCD8 = 1;
                        if (D_800CCD44 != 0)
                        {
                            if (b->unk298 == 0x17)
                            {
                                func_8007AB54(b, 0x17, 0x80, 0x40);
                                if (b->unk60 != 0)
                                {
                                    func_8004D3C4(0, snd, b->unk2A4, 0x253, (s32)b, 0x100);
                                    func_8004D3C4(0, snd, b->unk2A4, 0x257, (s32)b, 0x200);
                                }
                                else
                                {
                                    func_8004D3C4(0, snd, b->unk2A4, 0x5B, (s32)b, 0x200);
                                    func_8004D3C4(1, snd, b->unk2A4, 0x5E, (s32)b, 0x100);
                                    func_8004D3C4(0, snd, b->unk2A4, 0x62, (s32)b, 0x200);
                                    func_8004D3C4(1, snd, b->unk2A4, 0x65, (s32)b, 0x100);
                                }
                            }
                            if (b->unk298 == 0x18)
                            {
                                func_8007AB54(b, 0x18, 0x80, 0x40);
                                if (b->unk60 != 0)
                                {
                                    func_8004D3C4(0, snd, b->unk2A4, 0x264, (s32)b, 0x100);
                                    func_8004D3C4(0, snd, b->unk2A4, 0x268, (s32)b, 0x200);
                                }
                                else
                                {
                                    func_8004D3C4(0, snd, b->unk2A4, 0xBB, (s32)b, 0x200);
                                    func_8004D3C4(1, snd, b->unk2A4, 0xBE, (s32)b, 0x100);
                                    func_8004D3C4(0, snd, b->unk2A4, 0xC3, (s32)b, 0x200);
                                    func_8004D3C4(1, snd, b->unk2A4, 0xC6, (s32)b, 0x100);
                                }
                            }
                            diff = func_80041810(D_800CCD34, b->unk23E, 0x1000);
                            if (b->unk294 == 3 || ABS(diff) < 0x71)
                            {
                                s = func_8007798C();
                                func_80078260(0, s, func_8004D378((u8 *)b) | 0x100);
                                func_800406F4();
                                D_800CCD44 = 0;
                            }
                            if (diff < -0x200)
                            {
                                b->unk23E = (D_800CCD34 + 0x200) & 0xFFF;
                            }
                            if (diff > 0x200)
                            {
                                b->unk23E = (D_800CCD34 - 0x200) & 0xFFF;
                            }
                        }
                        else
                        {
                            func_8007AB54(b, 0, 0x80, 0x2A);
                            if (b->unk294 == 3 && b->unk60 == 0 && PAD->unk58->unk394 != 4 && D_800CCD30++ > 0x3C &&
                                PAD->unk328 == 0 && func_800513F0(0, 0, 0) != 0)
                            {
                                func_8007A3B4(0xB, D_800CCD2C);
                                r = func_8007A5EC((s32)b, 0xB, D_800CCD2C);
                                if (r != 0)
                                {
                                    if (r == 1)
                                    {
                                        func_8007A814((s32)b, D_800CCD2C);
                                    }
                                    D_800CCD30 = 0;
                                    D_800CCD2C = rand() % 9;
                                }
                            }
                        }
                        if (b->unk294 == 2)
                        {
                            b->unk390 = 0;
                        }
                        if ((b->unk114 & 0x7800) == 0x800 && b->unk2B4 > 0 && D_800CCCE4 == 0)
                        {
                            tri = NULLSAFE(Tri *, func_800589CC(b, 2));
                            func_800589CC(b, 1);
                            if (tri->unk2 > 0xAF0 || D_801F4214 < 0xAF0)
                            {
                                tri = NULL;
                            }
                            if (PAD->unk90 == 2)
                            {
                                from = D_80034B6C;
                                to = D_80034B7C;
                                func_8005B520(b->unk23C, b->unk23E, b->unk240, b->unk208 - 0x78, (s32)&from);
                                from.vx = b->unk1F4 + from.vx;
                                from.vy = b->unk27C - 0x12C;
                                from.vz = b->unk1FC + from.vz;
                                t = func_80059A3C(&from, &to, 4, 0);
                                if (t != NULL)
                                {
                                    t = func_80058A8C(D_800CDE04, D_800CDC24, D_800CDC28, t);
                                    if (t->unk2 < 0xB54)
                                    {
                                        t = NULL;
                                    }
                                }
                                if (t != NULL)
                                {
                                    b->unk23C = 0;
                                    avg = (t->unkA + t->unk12 + t->unk1A) / 3;
                                    dy = *(s32 *)(D_800CCF98 + 0x6C) - 0x2EE;
                                    b->unk2B4 = 0x100;
                                    b->unk384 = 0x100;
                                    b->unk1F8 = avg - dy;
                                    b->unk390 = 0;
                                    b->unk22C = 0;
                                    b->unk228 = 0;
                                    b->unk224 = 0;
                                    PAD->unk90 = 5;
                                    func_80099DF8();
                                }
                                else if (tri != NULL)
                                {
                                    func_80040720(9);
                                }
                            }
                            else if (tri != NULL)
                            {
                                func_80040720(9);
                            }
                        }
                        else if (b->unk2B4 > 0)
                        {
                            if (PAD->unk90 == 2)
                            {
                                func_80040720(0x1E);
                            }
                            else
                            {
                                func_80040720(D_800CCCDC != 0 ? 3 : 4);
                            }
                        }
                        if (b->unk2B4 < 0)
                        {
                            func_80040720(PAD->unk74 < -0x73 ? 6 : 0x1F);
                        }
                        break;
                    case 7:
                        b->unk384 = 0;
                        func_8007AB54(b, 7, 0x80, 0x40);
                        if (D_800CCD18 != NULL)
                        {
                            t = func_80058A8C(D_800CCD1C, D_800CCD20, D_800CCD24, D_800CCD18);
                            d = func_80041810(D_800CCD34 & 0xFFF, (func_80042D9C((s16 *)t) + 0x800) & 0xFFF, 0x1000);
                            D_800CCD34 = (D_800CCD34 - d / 4) & 0xFFF;
                            if (b->unk60 != 0)
                            {
                                ok = b->unk294 == 3;
                            }
                            else
                            {
                                ok = b->unk2A4 == (func_8007B3E8((u8 *)b, 7) + 5) << 8;
                            }
                            if (ok)
                            {
                                func_800408F4((u8 *)b, (u8 *)t);
                            }
                        }
                        if (b->unk294 == 3)
                        {
                            func_800406F4();
                        }
                        break;
                    case 9:
                        snd = b->unk2A4;
                        if (b->unk294 == -1)
                        {
                            D_800CDA84 = (func_80042D9C((s16 *)func_800589CC(b, 2)) + 0x800) & 0xFFF;
                        }
                        n = 6;
                        if (b->unk11C == 0 && b->unk294 != -1)
                        {
                            n = D_800CCD98 - 1;
                        }
                        D_800CCD98 = n;
                        if (b->unk11C != 0)
                        {
                            b->unk384 = b->unk2B4 / 5;
                            d = func_80041810(D_800CCD34 & 0xFFF, D_800CDA84, 0x1000);
                            D_800CCD34 -= d / 4;
                            if (b->unk294 == 3)
                            {
                                func_800408F4((u8 *)b, func_800589CC(b, 2));
                            }
                        }
                        else if (D_800CCD98 >= 4)
                        {
                            b->unk384 = b->unk2B4 / 5;
                        }
                        else
                        {
                            b->unk384 = b->unk384 / 2;
                        }
                        func_8007AB54(b, 9, 0x80, 0x40);
                        if ((PAD->unk60 & 1) && b->unk11C != 0 && b->unk14C == 0)
                        {
                            b->unk1F4 = b->unk1E4;
                            b->unk1F8 = b->unk1E8;
                            b->unk1FC = b->unk1EC;
                        }
                        if (b->unk294 == 2 && (b->unk2B4 <= 0 || D_800CCD98 == 0))
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, snd, b->unk2A4, 0x17F, (s32)b, 0x100);
                        func_8004D3C4(0, snd, b->unk2A4, 0x189, (s32)b, 0x200);
                        break;
                    case 8:
                        snd = b->unk2A4;
                        b->unk288 = 0;
                        func_8007AB54(b, 8, 0x100, 0x40);
                        func_8004D3C4(1, snd, b->unk2A4, 0xD7, 0x78666D61, 0x35);
                        func_8004D3C4(0, snd, b->unk2A4, 0xDE, 0x78666D61, 0x35);
                        if (b->unk294 == 3)
                        {
                            func_800406F4();
                        }
                        break;
                    case 3:
                        snd = b->unk2A4;
                        b->unk384 = b->unk2B4 / 10;
                        func_8007AB54(b, 3, 0x80, 0x80);
                        if (b->unk2B4 <= 0 || b->unk11C != 0)
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, snd, b->unk2A4, 0x391, (s32)b, 0x100);
                        if (b->unk294 == 3)
                        {
                            func_80040750(0xB);
                        }
                        break;
                    case 4:
                        snd = b->unk2A4;
                        b->unk384 = b->unk2B4 / 5;
                        func_8007AB54(b, 4, 0x80, 0x80);
                        if (b->unk2B4 <= 0 || b->unk11C != 0)
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, snd, b->unk2A4, 0x398, (s32)b, 0x100);
                        if (b->unk294 == 3)
                        {
                            func_80040750(0x10);
                        }
                        break;
                    case 5:
                        b->unk256 /= 2;
                        *(VECTOR *)&b->unk1F4 = *(VECTOR *)&b->unk1E4;
                        b->unk384 = 0;
                        b->unk2B4 = 0;
                        func_8007AC6C(b, 5, 0x80, 0x2A);
                        if (b->unk394++ > 0x1E)
                        {
                            func_80066900(2);
                        }
                        break;
                    case 0x1F:
                        if ((D_800CDE80 & 0x4000) && !(D_800CDC08 & 0x4000))
                        {
                            func_80040720(6);
                        }
                        if (b->unk2A4 >> 8 >= func_8007B3E8((u8 *)b, 0x1F) + 6 && b->unk2B4 >= 0)
                        {
                            func_800406F4();
                            b->unk384 = 0;
                        }
                        snd = b->unk2A4;
                        b->unk384 = -0x12;
                        if (func_8007AB54(b, 0x1F, 0x100, 0x100) == 3)
                        {
                            func_800406F4();
                            b->unk384 = 0;
                        }
                        func_80040810();
                        if (b->unkD0 - b->unk1F8 > 0xC8)
                        {
                            func_80040720(0x15);
                            D_800CCCFC = 0x2000;
                            b->unk22C = 0;
                            b->unk224 = 0;
                            b->unk384 = 0;
                            b->unk2B4 = 0;
                        }
                        func_8004D3C4(1, snd, b->unk2A4, func_8007B3E8((u8 *)b, 0x1F) + 0xA, (s32)b, 0x100);
                        func_8004D3C4(1, snd, b->unk2A4, func_8007B3E8((u8 *)b, 0x1F) + 0xD, (s32)b, 0x200);
                        break;
                    case 6:
                        snd = b->unk2A4;
                        D_800CCCF4 = 1;
                        if (b->unk60 != 0)
                        {
                            if (func_8007AB54(b, 0x1F, 0x100, 0x100) == 3)
                            {
                                func_800406F4();
                                b->unk384 = 0;
                            }
                            else
                            {
                                b->unk384 = -0x33;
                            }
                        }
                        else if (func_8007AB54(b, 6, 0x100, 0x100) == 3 && b->unk2B4 >= 0)
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, snd, b->unk2A4, func_8007B3E8((u8 *)b, 6) + 9, (s32)b, 0x100);
                        func_80040810();
                        if (b->unkD0 - b->unk1F8 > 0xC8)
                        {
                            func_80040720(0x15);
                            D_800CCCFC = 0x2000;
                            b->unk22C = 0;
                            b->unk224 = 0;
                            b->unk384 = 0;
                            b->unk2B4 = 0;
                        }
                        break;
                    case 0x20:
                        if (func_8007AB54(b, 0x20, 0x100, 0x100) == 3)
                        {
                            if (b->unk114 & 0x400)
                            {
                                s = func_8007798C();
                                func_80078260(0, s, func_8004D378((u8 *)b) | 0x400);
                            }
                            func_800406F4();
                            if (b->unk60 != 0)
                            {
                                b->unk60 = 0;
                                b->unk2C0 = 0;
                            }
                        }
                        func_80040810();
                        if (b->unk2A4 >> 8 >= func_8007B3E8((u8 *)b, 0x20) + 0x18 && !(b->unk114 & 0x400))
                        {
                            func_80040720(0x15);
                            if (b->unk60 != 0)
                            {
                                b->unk60 = 0;
                                b->unk2C0 = 0;
                            }
                        }
                        break;
                    case 0x14:
                        if (b->unk394 >= 5)
                        {
                            p = b->unk364;
                            if (p != NULL && D_800CCD04 != 0 && b->unk60 == 0 && p->unk396 > 0)
                            {
                                PAD->unk90 = 3;
                                break;
                            }
                        }
                        else
                        {
                            b->unk228 = b->unk390;
                        }
                        D_800CCCF4 = 1;
                        b->unk394++;
                        b->unk384 = b->unk2B4 / 4;
                        if (func_8007AC6C(b, 0x14, 0x100, 0x100) == 3 || (b->unk394 >= 6 && (b->unk114 & 0x400)))
                        {
                            func_80040750(0x15);
                            b->unk394 = 0;
                        }
                        break;
                    case 0x15:
                        p = b->unk364;
                        if (p != NULL && b->unk60 == 0 && p->unk396 > 0)
                        {
                            dy = b->unk1F8 - D_800CCD00;
                            if ((PAD->unk474 != 0 ? dy > 10000000 : dy > 6000) || D_800CCD04 != 0)
                            {
                                PAD->unk90 = 3;
                                break;
                            }
                        }
                        D_800CCCF4 = 1;
                        b->unk384 = b->unk2B4 / 4;
                        snd = b->unk2A4;
                        func_8007AB54(b, 0x15, 0x100, 0x80);
                        if (++b->unk394 != 1 && (b->unk114 & 0x400))
                        {
                            if (b->unk228 > 0)
                            {
                                if (D_800CCCE4 == 0)
                                {
                                    s = func_8007798C();
                                    func_80078260(0, s, func_8004D378((u8 *)b) | 0x400);
                                    if (b->unk2B4 > 0)
                                    {
                                        func_80040720(D_800CCCDC != 0 ? 0xB : 0x10);
                                        b->unk390 = 0;
                                        b->unk394 = 0;
                                    }
                                    else
                                    {
                                        func_80040750(0x16);
                                    }
                                }
                            }
                            else
                            {
                                b->unk228 = -b->unk228;
                            }
                            if (D_800CCD08 == 0 && PAD->unk478 == 0)
                            {
                                dy = b->unk1F8 - D_800CCD00;
                                if (LANDING_HURTS(PAD->unk474 != 0 ? dy > 10000000 : dy > 6000))
                                {
                                    func_80073464(0x31306C62, 0x27, -2, -2);
                                    func_8004127C(0, 0xA);
                                }
                            }
                        }
                        if (D_800CCD08 == 0 && PAD->unk478 == 0)
                        {
                            dy = b->unk1F8 - D_800CCD00;
                            if (FALLING_KILLS(b, PAD->unk474 != 0 ? dy > 100011000 : dy > 7000))
                            {
                                func_8004127C(0, 0x19);
                            }
                        }
                        else
                        {
                            D_800CCD00 = b->unk1F8;
                        }
                        PAD->unk478 = 0;
                        func_8004D3C4(1, snd, b->unk2A4, 0x8D, (s32)b, 0x400);
                        break;
                    case 0x16:
                        b->unk384 = 0;
                        D_800CCCFC = b->unk2B4;
                        if (func_8007AC6C(b, 0x16, 0x100, 0x100) == 3 || b->unk2B4 > 0)
                        {
                            if (b->unk2B4 > 0)
                            {
                                if (D_800CCCDC != 0)
                                {
                                    func_80040720(0xB);
                                }
                                else
                                {
                                    func_80040720(0x10);
                                }
                            }
                            else
                            {
                                func_800406F4();
                            }
                            b->unk228 = 1;
                            b->unk390 = 0;
                            b->unk394 = 0;
                        }
                        if (func_8007B3E8((u8 *)b, 0x16) + 5 < b->unk2A4)
                        {
                            b->unk390 = 0;
                        }
                        break;
                    case 0x11:
                        if (b->unk394 >= 5)
                        {
                            p = b->unk364;
                            if (p != NULL && D_800CCD04 != 0 && b->unk60 == 0 && p->unk396 > 0)
                            {
                                PAD->unk90 = 3;
                                break;
                            }
                        }
                        else
                        {
                            b->unk228 = b->unk390;
                        }
                        D_800CCCF4 = 1;
                        b->unk384 = b->unk2B4 / 4;
                        b->unk394++;
                        if (func_8007AC6C(b, 0x11, 0x100, 0x80) == 3)
                        {
                            func_80040720(0x12);
                            b->unk394 = 0;
                        }
                        break;
                    case 0x12:
                        p = b->unk364;
                        if (p != NULL && b->unk60 == 0 && p->unk396 > 0)
                        {
                            dy = b->unk1F8 - D_800CCD00;
                            if ((PAD->unk474 != 0 ? dy > 10000000 : dy > 6000) || D_800CCD04 != 0)
                            {
                                PAD->unk90 = 3;
                                break;
                            }
                        }
                        D_800CCCF4 = 1;
                        b->unk384 = b->unk2B4 / 4;
                        func_8007AC6C(b, 0x12, 0x100, 0x80);
                        if (b->unk394++ >= 0 && (b->unk114 & 0x400))
                        {
                            if (b->unk228 > 0)
                            {
                                s = func_8007798C();
                                func_80078260(0, s, func_8004D378((u8 *)b) | 0x400);
                                if (b->unk2B4 > 0)
                                {
                                    func_80040750(D_800CCCDC != 0 ? 0xB : 0x10);
                                    b->unk390 = 0;
                                    b->unk394 = 0;
                                }
                                else
                                {
                                    func_80040720(0x13);
                                }
                            }
                            else
                            {
                                b->unk228 = -b->unk228;
                            }
                            if (D_800CCD08 == 0 && PAD->unk478 == 0)
                            {
                                dy = b->unk1F8 - D_800CCD00;
                                if (LANDING_HURTS(PAD->unk474 != 0 ? dy > 10000000 : dy > 6000))
                                {
                                    func_80073464(0x31306C62, 0x27, -2, -2);
                                    func_8004127C(0, 0xA);
                                }
                            }
                            else
                            {
                                D_800CCD00 = b->unk1F8;
                            }
                            PAD->unk478 = 0;
                        }
                        if (D_800CCD08 == 0 && PAD->unk478 == 0)
                        {
                            dy = b->unk1F8 - D_800CCD00;
                            if (FALLING_KILLS(b, PAD->unk474 != 0 ? dy > 100011000 : dy > 7000))
                            {
                                func_8004127C(0, 0x19);
                            }
                        }
                        else
                        {
                            D_800CCD00 = b->unk1F8;
                        }
                        PAD->unk478 = 0;
                        break;
                    case 0x13:
                        b->unk384 = 0;
                        D_800CCCFC = b->unk2B4;
                        if (func_8007AC6C(b, 0x13, 0x100, 0x80) == 3 || b->unk2B4 > 0)
                        {
                            if (b->unk2B4 > 0)
                            {
                                if (D_800CCCDC != 0)
                                {
                                    func_80040720(0xB);
                                }
                                else
                                {
                                    func_80040720(0x10);
                                }
                            }
                            else
                            {
                                func_800406F4();
                            }
                            b->unk228 = 1;
                            b->unk390 = 0;
                            b->unk394 = 0;
                        }
                        if (func_8007B3E8((u8 *)b, 0x13) + 5 < b->unk2A4)
                        {
                            b->unk390 = 0;
                        }
                        break;
                    case 0xE:
                        b->unk384 = b->unk2B4 / 10;
                        if (func_8007AC6C(b, 0xE, 0x80, 0x100) == 3)
                        {
                            func_800406F4();
                        }
                        D_800CCD44 = 0;
                        break;
                    case 0xF:
                        spd = 0x100;
                        if (b->unk60 != 0)
                        {
                            spd = 0x19;
                        }
                        b->unk384 = b->unk2B4 / 10;
                        PAD->unk328 = 1;
                        snd = b->unk2A4;
                        if (func_8007AC6C(b, 0xF, 0x80, spd) == 3)
                        {
                            if (b->unk114 & 0x400)
                            {
                                D_800CCD08 = 0;
                                func_8004127C(0, 0xA);
                            }
                            else
                            {
                                PAD->unk58->unk394 = 0xB;
                                func_80060B78(-0x96, 0, -0x5DC, 0, -0x5DC);
                            }
                        }
                        if (b->unk394++ >= 0x1E)
                        {
                            func_80066900(4);
                        }
                        func_8004D3C4(1, snd, b->unk2A4, 0x115, (s32)b, 0x100);
                        D_800CCD44 = 0;
                        break;
                    case 0xA:
                        spd = 0x100;
                        if (b->unk60 != 0)
                        {
                            spd = 0x19;
                        }
                        b->unk394++;
                        if (b->unk294 == -1)
                        {
                            s = func_8007798C();
                            func_80078260(0, s, func_8004D378((u8 *)b) | 0x500);
                        }
                        PAD->unk328 = 1;
                        b->unk2B4 = 0;
                        b->unk384 = 0;
                        b->unk228 = 0;
                        PAD->unk58->unk394 = 0xB;
                        func_80060B78(-0x96, 0, -0x5DC, 0, -0x5DC);
                        if (func_8007AC6C(b, 0xA, 0x80, spd) == 3 && b->unk394 < 0x1E)
                        {
                            func_80066900(8);
                        }
                        if (b->unk394 >= 0x1E)
                        {
                            func_80066900(4);
                        }
                        D_800CCD44 = 0;
                        break;
                    case 0x19:
                        b->unk228 = 0xC8;
                        D_800CCD14 = 1;
                        PAD->unk58->unk394 = 0xB;
                        func_80060B78(-0x96, 0, -0x5DC, 0, -0x5DC);
                        if (b->unk294 == -1)
                        {
                            func_800991F8(b);
                        }
                        if (func_8007AB54(b, 0x19, 0x100, 0x40) == 3)
                        {
                            func_80066900(8);
                        }
                        if ((b->unk114 & 0x400) && D_800CCCE4 == 0)
                        {
                            if (D_800CD150 != 0)
                            {
                                func_80097F9C();
                            }
                            func_80073464(0x31306C62, 0x27, -2, -2);
                            D_800CCD08 = 0;
                            func_8004127C(0, 0xA);
                        }
                        if (b->unk394++ >= 0x1E)
                        {
                            func_80066900(4);
                        }
                        break;
                    case 0x1E:
                        b->unk384 = b->unk2B4 / 10;
                        func_8007AB54(b, 0x1E, b->unk2B4, 0x55);
                        if (b->unk294 == 2)
                        {
                            b->unk390 = 0;
                        }
                        if (b->unk2B4 <= 0 || b->unk11C != 0)
                        {
                            func_800406F4();
                        }
                        h = b->unk206 / 3;
                        if (b->unk27C >= b->unk1F8 - h)
                        {
                            PAD->unk90 = 0;
                        }
                        break;
                    case 0x1A:
                        b->unk384 = 0;
                        if (func_8007AB54(b, 0x1A, 0x100, 0x80) == 3)
                        {
                            s = func_8007798C();
                            func_80078260(0, s, func_8004D378((u8 *)b) | 0x100);
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)b);
                        break;
                    case 0x1B:
                        b->unk384 = 0;
                        if (func_8007AB54(b, 0x1B, 0x100, 0x80) == 3)
                        {
                            s = func_8007798C();
                            func_80078260(0, s, func_8004D378((u8 *)b) | 0x200);
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)b);
                        break;
                    case 0x1C:
                        b->unk384 = 0;
                        if (func_8007AB54(b, 0x1C, 0x100, 0x80) == 3)
                        {
                            s = func_8007798C();
                            func_80078260(0, s, func_8004D378((u8 *)b) | 0x100);
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)b);
                        break;
                    case 0x1D:
                        b->unk384 = 0;
                        if (func_8007AB54(b, 0x1D, 0x100, 0x80) == 3)
                        {
                            s = func_8007798C();
                            func_80078260(0, s, func_8004D378((u8 *)b) | 0x200);
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)b);
                        break;
                    case 2:
                        b->unk384 = b->unk2B4;
                        if (func_8007AB54(b, 2, 0x100, 0x40) == 3)
                        {
                            func_800406F4();
                            D_800CDC8C = 0;
                        }
                        if (b->unk2B4 < 0 || b->unk11C != 0)
                        {
                            func_800406F4();
                        }
                        break;
                    case 0x10:
                        snd = b->unk2A4;
                        b->unk384 = b->unk2B4 / 5;
                        func_8007AB54(b, 0x10, b->unk2B4, 0x55);
                        if (b->unk294 == 2)
                        {
                            b->unk390 = 0;
                        }
                        if (b->unk60 != 0)
                        {
                            func_8004D3C4(1, snd, b->unk2A4, 0x1FB, (s32)b, 0x100);
                            func_8004D3C4(0, snd, b->unk2A4, 0x1ED, (s32)b, 0x200);
                        }
                        else
                        {
                            func_8004D3C4(1, snd, b->unk2A4, 0x12, (s32)b, 0x100);
                            func_8004D3C4(0, snd, b->unk2A4, 0x1E, (s32)b, 0x200);
                        }
                        if (b->unk2B4 <= 0 || b->unk11C != 0)
                        {
                            func_800406F4();
                        }
                        if (D_800CCCDC != 0)
                        {
                            func_80040720(0xB);
                        }
                        if (b->unk27C < b->unk1F8 - 0x10A)
                        {
                            PAD->unk90 = 2;
                            func_80040720(0x1E);
                        }
                        break;
                    case 0xB:
                        snd = b->unk2A4;
                        b->unk384 = b->unk2B4 / 10;
                        func_8007AB54(b, 0xB, b->unk2B4 / 2, 0x55);
                        if (b->unk294 == 2)
                        {
                            b->unk390 = 0;
                        }
                        if (b->unk60 != 0)
                        {
                            func_8004D3C4(0, snd, b->unk2A4, 0x1D8, (s32)b, 0x200);
                            func_8004D3C4(1, snd, b->unk2A4, 0x1DE, (s32)b, 0x100);
                        }
                        else
                        {
                            func_8004D3C4(1, snd, b->unk2A4, 1, (s32)b, 0x100);
                            func_8004D3C4(0, snd, b->unk2A4, 9, (s32)b, 0x200);
                        }
                        if (b->unk2B4 <= 0 || b->unk11C != 0)
                        {
                            func_800406F4();
                        }
                        if (D_800CCCDC == 0)
                        {
                            func_80040720(0x10);
                        }
                        break;
                    case 0x22:
                        snd = b->unk2A4;
                        b->unk228 = 0;
                        b->unk384 = 5;
                        if (func_8007AC6C(b, 0x22, 0x80, 0x55) == 3)
                        {
                            D_800CCCD0 = 0;
                            PAD->unk90 = 0;
                            func_80040750(0);
                        }
                        func_8004D3C4(0, snd, b->unk2A4, 0xEA, (s32)b, 0x100);
                        func_8004D3C4(1, snd, b->unk2A4, 0xF0, (s32)b, 0x200);
                        break;
                    case 0x21:
                        D_800CCCF4 = 1;
                        b->unk228 = 0;
                        func_8007AB54(b, 0x21, 0x80, 0x40);
                        dy = b->unk1F8 - D_800CCD00;
                        if (LANDING_HURTS(PAD->unk474 != 0 ? dy > 10000000 : dy > 6000))
                        {
                            func_8004127C(0, 0x19);
                        }
                        D_800CCD10 = 0x64;
                        D_800CCCF8 = D_800CCD34;
                        D_800CCCFC = b->unk2B4;
                        D_800CCD00 = b->unk1F8;
                        break;
                    case 0x23:
                        D_800CCCF4 = 1;
                        b->unk228 = 0;
                        if (func_8007AC6C(b, 0x23, 0x80, 0x80) == 3)
                        {
                            func_80040720(0x21);
                        }
                        break;
                    case 0x24:
                        D_800CCCF4 = 1;
                        b->unk228 = 0;
                        if (func_8007AC6C(b, 0x24, 0x80, 0x80) == 3)
                        {
                            func_80040720(0x21);
                        }
                        break;
                }
            }
            if (PAD->unk90 == 5)
            {
                func_800414A4((u8 *)b, 0, 0x19);
            }
            else
            {
                func_800414A4((u8 *)b, 0, 0xF);
            }
            break;
        case 4:
            if (b->unk298 == 0xD || b->unk298 == 0xE)
            {
                D_800CCCD4 = 0;
            }
#ifdef PLATFORM_PC
            if (PAD->unk58->unk394 == 4 || pc_mouse_on)
#else
            if (PAD->unk58->unk394 == 4)
#endif
            {
                D_800CCCD4 = 0x3D;
            }
            if ((b->unk23C >= 0x72 && b->unk23C <= 0xB8D) ||
                (b->unk298 != 9 && b->unk298 != 0 && b->unk298 != 0xD && b->unk298 != 0xE && D_800CCCD4 >= 0x3D))
            {
                func_80060B78(0x400, 0, -0xC8, 0x64, -0x5DC);
            }
            else
            {
                func_80060B78((-0x12C - b->unk23C) & 0xFFF, 0, -0x12C, 0x64, -0x7D0);
            }
            func_80060CE8(0x400, 0x400, 0x400, 0x100);
            b->unk300 = 0;
            switch (b->unk298)
            {
                case 0:
                    h = b->unk206 / 3;
                    lim = b->unk27C + h * 2;
                    memset((u8 *)&to, 0, sizeof(VECTOR));
                    to.vx = b->unk1F4;
                    to.vy = b->unk27C;
                    to.vz = b->unk1FC;
                    from = to;
                    if (D_800CCCE0 != 0 && b->unk228 < 0x4C)
                    {
                        b->unk228 = 0;
                        b->unk1F8 = lim;
                    }
                    b->unk300 = 0xF;
                    b->unk384 = b->unk2B4 / 10;
                    if (D_800CCCE0 != b->unk298)
                    {
                        func_80062D60((s32)b, D_800CCD88, D_800CCD70, 0);
                    }
                    func_8007AB54(b, 0, 0x80, 0x20);
                    if (b->unk23C >= 0x71D && b->unk23C < 0x9C7)
                    {
                        b->unk228 += 8;
                        func_80040720(2);
                    }
                    if (b->unk27C + b->unk206 < b->unk1F8)
                    {
                        func_80040720(8);
                        b->unk2B4 += 0x100;
                    }
                    if (b->unk1F8 + 0xF < lim)
                    {
                        PAD->unk90 = 0;
                    }
                    break;
                case 7:
                    b->unk384 = b->unk2B4 / 10;
                    func_8007AB54(b, 7, 0x80, 0x20);
                    if (b->unk2B4 > 0)
                    {
                        func_80040720(1);
                    }
                    if (b->unk27C >= b->unk1F8 - b->unk206 / 2)
                    {
                        b->unk2B4 = 0;
                        func_80040720(0);
                    }
                    break;
                case 0xB:
                    b->unk2B4 = 0;
                    b->unk384 = 0;
                    func_8007AB54(b, 0xB, 0x80, 0x20);
                    break;
                case 9:
                    b->unk384 = b->unk2B4 / 10;
                    func_8007AB54(b, 9, 0x80, 0x20);
                    break;
                case 1:
                    snd = b->unk2A4;
                    b->unk384 = b->unk2B4 / 10;
                    if (func_8007AB54(b, 1, 0x80, 0x2A) == 3 && D_800CCCDC != 0)
                    {
                        func_80040720(8);
                    }
                    if (b->unk2B4 <= 0)
                    {
                        func_80040720(7);
                    }
                    if (b->unk23C >= 0x31D && b->unk23C < 0xA38)
                    {
                        func_80040720(2);
                    }
                    if (b->unk27C >= b->unk1F8 - b->unk206 / 2)
                    {
                        b->unk2B4 = 0;
                        func_80040720(0);
                    }
                    func_8004D3C4(1, snd, b->unk2A4, 0x203, 0x78666D61, 0x28);
                    func_8004D3C4(1, snd, b->unk2A4, 0x1FD, 0x78666D61, 0x28);
                    func_8004D3C4(1, snd, b->unk2A4, 0x208, 0x78666D61, 0x28);
                    break;
                case 2:
                    snd = b->unk2A4;
                    b->unk384 = b->unk2B4 / 10;
                    func_8007AB54(b, 2, 0x80, 0x2A);
                    if (b->unk2B4 <= 0)
                    {
                        func_80040720(7);
                    }
                    if (b->unk23C < 0x31C || b->unk23C >= 0xA39)
                    {
                        func_80040720(1);
                    }
                    if (b->unk27C >= b->unk1F8 - b->unk206 / 2)
                    {
                        b->unk2B4 = 0;
                        func_80040720(0);
                    }
                    func_8004D3C4(1, snd, b->unk2A4, 0x1EB, 0x78666D61, 0x29);
                    break;
                case 8:
                    b->unk384 = b->unk2B4 / 10;
                    func_8007AB54(b, 8, b->unk2B4 + 0x14, 0x20);
                    if (b->unk2B4 <= 0)
                    {
                        func_80040720(7);
                    }
                    if (b->unk23C >= 0x31D && b->unk23C < 0xA38)
                    {
                        func_80040720(2);
                    }
                    else if (D_800CCCDC == 0)
                    {
                        func_80040720(1);
                    }
                    if (b->unk27C >= b->unk1F8 - b->unk206 / 2)
                    {
                        b->unk2B4 = 0;
                        func_80040720(0);
                    }
                    break;
                case 5:
                    snd = b->unk2A4;
                    D_800CCD34 = (D_800CCD34 - 0x5D) & 0xFFF;
                    b->unk384 = b->unk2B4 / 5;
                    if (func_8007AB54(b, 5, 0x80, 0x80) == 3)
                    {
                        func_80040720(7);
                    }
                    func_8004D3C4(1, snd, b->unk2A4, 0x213, 0x78666D61, 0x29);
                    break;
                case 3:
                    b->unk384 = b->unk2B4 / 10;
                    if (func_8007AC6C(b, 3, 0x80, 0x100) == 3)
                    {
                        func_80040720(7);
                    }
                    D_800CCD44 = 0;
                    break;
                case 4:
                    if (func_8007AC6C(b, 4, 0x80, 0x100) == 3)
                    {
                        func_80066900(0x10);
                    }
                    D_800CCD44 = 0;
                    break;
                case 0xA:
                    b->unk384 = 0;
                    func_8007AB54(b, 0xA, 0x80, 0x40);
                    if (b->unk2A4 == (func_8007B3E8((u8 *)b, 0xA) + 9) << 8 && D_800CCD18 != NULL)
                    {
                        func_800408F4((u8 *)b, (u8 *)func_80058A8C(D_800CCD1C, D_800CCD20, D_800CCD24, D_800CCD18));
                    }
                    if (b->unk294 == 3)
                    {
                        func_80040720(7);
                    }
                    break;
                case 0xC:
                    snd = b->unk2A4;
                    func_8007AB54(b, 0xC, 0x100, 0x40);
                    func_8004D3C4(1, snd, b->unk2A4, 0xE9, 0x78666D61, 0x35);
                    func_8004D3C4(0, snd, b->unk2A4, 0xEE, 0x78666D61, 0x35);
                    if (b->unk294 == 3)
                    {
                        if (b->unk1F8 < b->unk27C + 0x320)
                        {
                            func_80040720(0);
                        }
                        else
                        {
                            func_80040720(7);
                        }
                    }
                    break;
                case 0xD:
                    b->unk22C = 0;
                    b->unk228 = 0;
                    b->unk224 = 0;
                    b->unk384 = 0;
                    b->unk154 = 0;
                    func_8005B520(0, (b->unk23E - 0x400) & 0xFFF, b->unk240, D_800CDDDC, (s32)&b->unk224);
                    D_800CDDDC = (D_800CDDDC - 0x28) * 0xED8 / 4096 + 0x28;
                    if (func_8007AB54(b, 0xD, 0x80, 0x40) == 3 || b->unk1F8 < b->unk27C + 0x190)
                    {
                        func_80040720(0);
                    }
                    break;
                case 0xE:
                    b->unk22C = 0;
                    b->unk228 = 0;
                    b->unk224 = 0;
                    b->unk384 = 0;
                    b->unk154 = 0;
                    func_8005B520(0, (b->unk23E - 0x400) & 0xFFF, b->unk240, D_800CDDDC, (s32)&b->unk224);
                    D_800CDDDC = -0x28 - (-D_800CDDDC - 0x28) * 0xED8 / 4096;
                    if (func_8007AB54(b, 0xE, 0x80, 0x40) == 3 || b->unk1F8 < b->unk27C + 0x190)
                    {
                        func_80040720(0);
                    }
                    break;
                case 0x10:
                    b->unk22C = 0;
                    b->unk228 = 0;
                    b->unk224 = 0;
                    b->unk384 = 0;
                    b->unk154 = 0;
                    func_8005B520(0, (b->unk23E - 0x400) & 0xFFF, b->unk240, D_800CDDDC, (s32)&b->unk224);
                    D_800CDDDC = (D_800CDDDC - 0x28) * 0xED8 / 4096 + 0x28;
                    if (func_8007AB54(b, 0x10, 0x80, 0x40) == 3 || b->unk1F8 < b->unk27C + 0x190)
                    {
                        func_80040720(7);
                    }
                    break;
                case 0x11:
                    b->unk22C = 0;
                    b->unk228 = 0;
                    b->unk224 = 0;
                    b->unk384 = 0;
                    b->unk154 = 0;
                    func_8005B520(0, (b->unk23E - 0x400) & 0xFFF, b->unk240, D_800CDDDC, (s32)&b->unk224);
                    D_800CDDDC = -0x28 - (-D_800CDDDC - 0x28) * 0xED8 / 4096;
                    if (func_8007AB54(b, 0x11, 0x80, 0x40) == 3 || b->unk1F8 < b->unk27C + 0x190)
                    {
                        func_80040720(7);
                    }
                    break;
            }
#ifdef PLATFORM_PC
            if (pc_mouse_on && pc_afloat(b->unk298))
            {
                b->unk300 = 0xF; /* the gun goes on pointing there in every stroke */
            }
#endif
            func_800414A4((u8 *)b, 3, 4);
            break;
        case 3:
            if (b->unk2C4 == 1 || (u16)b->unk2C0 == 4)
            {
                func_80049EF4(b);
            }
            else if (b->unk298 == 0xF)
            {
                if (b->unk294 == -1)
                {
                    from = *(VECTOR *)&b->unk1F4;
                    b->unk484 = 1;
                    from.vy -= 0xC8;
                    func_800844E4((s16)func_80083C44(8, &from, 0xC, 0), 0x32, 0x32, 0x96);
                    from.vy -= 0xC8;
                    func_800844E4((s16)func_80083C44(8, &from, 0xC, 0), 0x96, 0x32, 0x32);
                    func_80083C44(2, &from, 0x10, 0);
                    func_80087A90(func_8008810C(0x1C, (s32 *)&from, NULL), 0x5A);
                }
                if (func_8007AC6C(b, 0xF, 0x80, 0x20) == 3)
                {
                    func_80066900(4);
                }
                D_800CCD44 = 0;
            }
            else
            {
                func_8007AB54(b, b->unk298, 0x80, 0x20);
            }
            func_800414A4((u8 *)b, 2, 0xF);
            break;
    }

    if (b->unk114 & 0x400)
    {
        D_800CCD10 = 0;
        D_800CCCF8 = D_800CCD34;
        D_800CCCFC = b->unk2B4;
        D_800CCD00 = b->unk1F8;
    }
    if (PAD->unk90 == 5)
    {
        b->unk300 = 0;
        b->unk2E8 = 0;
    }
#ifdef PLATFORM_PC
    if (PAD->unk58->unk394 == 4 || pc_mouse_on)
#else
    if (PAD->unk58->unk394 == 4)
#endif
    {
        rx = func_80041810(D_800CDD40, b->unk23C, 0x1000);
        ry = func_80041810((s16)D_800CDD42, b->unk23E, 0x1000);
        func_80040780(&rx, -0x38E, 0x38E);
        func_80040780(&ry, -0x38E, 0x38E);
#ifdef PLATFORM_PC
        if (PAD->unk58->unk394 == 4 || PAD->unk90 != 4 || b->unk298 != 0 || !(D_800CDE80 & 3))
        {
            pc_mouse_side = b->unk298; /* from one stroke to the next there is a step of 0 */
        }
        if (PAD->unk58->unk394 != 4 && PAD->unk90 == 4 && (pc_mouse_side == 0xD || pc_mouse_side == 0xE))
        {
            /* the hips roll by 31 degrees to one side in these strokes, and the torso on them */
            a = rx + 0x12C;
            ry += pc_mouse_side == 0xE ? 10 - a * 52 / 100 : a * 52 / 100 - 10;
            rx = a * 85 / 100 - 111 - 0x12C;
        }
#endif
        b->unk308 += func_80041810((rx + 0x12C) & 0xFFF, b->unk308, 0x1000) / 4;
        b->unk30A += func_80041810(-ry & 0xFFF, b->unk30A, 0x1000) / 2;
        b->unk30C += func_80041810(0, b->unk30C, 0x1000) / 4;
        b->unk2F2 += func_80041810((b->unk23E - b->unk30A - (s16)D_800CDD42) & 0xFFF, b->unk2F2, 0x1000) / 5;
    }
    else
    {
        b->unk308 += func_80041810(0, b->unk308, 0x1000) / 4;
        b->unk30A += func_80041810((b->unk23E - D_800CCD38) & 0xFFF, b->unk30A, 0x1000) / 2;
        q = func_80041810(0, b->unk30C, 0x1000);
        a = (b->unk23E - b->unk30A - D_800CCD34) & 0xFFF;
        b->unk30C += q / 4;
        b->unk2F2 += func_80041810(a, b->unk2F2, 0x1000) / 5;
    }
    b->unk308 &= 0xFFF;
    b->unk30A &= 0xFFF;
    b->unk30C &= 0xFFF;
    b->unk2F2 &= 0xFFF;
    return 0;
}
#else
INCLUDE_ASM(BLASTO_ASM "/actor", func_80046828);
#endif

/* The actor fields used by the special-state update. */
typedef struct ActState
{
    /* 0x000 */ u8 pad0[0x1E8];
    /* 0x1E8 */ s32 home;
    /* 0x1EC */ u8 pad1EC[0x1F8 - 0x1EC];
    /* 0x1F8 */ s32 spot;
    /* 0x1FC */ u8 pad1FC[0x23E - 0x1FC];
    /* 0x23E */ s16 dir;
    /* 0x240 */ u8 pad240[0x256 - 0x240];
    /* 0x256 */ s16 unk256;
    /* 0x258 */ u8 pad258[0x27C - 0x258];
    /* 0x27C */ s32 cur;
    /* 0x280 */ u8 pad280[0x292 - 0x280];
    /* 0x292 */ s16 blend;
    /* 0x294 */ s32 mode;
    /* 0x298 */ s32 anim;
    /* 0x29C */ u8 pad29C[0x2A4 - 0x29C];
    /* 0x2A4 */ s32 snd;
    /* 0x2A8 */ u8 pad2A8[0x2B4 - 0x2A8];
    /* 0x2B4 */ s32 busy;
    /* 0x2B8 */ u16 state;
    /* 0x2BA */ u8 pad2BA[0x384 - 0x2BA];
    /* 0x384 */ s16 unk384;
    /* 0x386 */ u8 pad386[0x484 - 0x386];
    /* 0x484 */ s16 unk484;
} ActState;

s32 D_800CCCD8;
s32 D_800CCD30;
s32 D_800CDA88;
extern s32 D_800CDE80;
extern s32 func_8007AC6C(ActState *a, s32 b, s32 c, s32 d);
extern s32 func_8007AB54(ActState *a, s32 b, s32 c, s32 d);
extern s32 func_8007B388(ActState *a, s32 b);
extern s32 func_8007B3B8(ActState *a, s32 b);
s32 func_8004D3C4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);

/* Per-frame update of the actor's special states (0x2B8): 11 plays the
 * state's sound set, 13 restores the actor, 4 and 10 blend animations. */
s32 func_80049EF4(ActState *a)
{
    s32 mode;
    s32 snd;
    VECTOR unused; /* allocated but never used: the original frame is 16 bytes larger */

    switch (a->state)
    {
        case 11:
            mode = a->mode;
            snd = a->snd;
            D_800CCCD8 = 1;
            func_8007AC6C(a, a->anim, 0x80, 0x40);
            if (a->busy != 0 || D_800CDE80 != 0 || a->mode == 3 || ((Obj *)D_800CDC9C->unk58)->f394 != 1 ||
                (mode == -1 && D_800CCD30 != 0) || mode == 3)
            {
                func_80040678(0);
            }
            func_800409AC((u8 *)a);
            if (D_800CCD30 == 0)
            {
                D_800CCD30 = 1;
            }
            switch (a->anim)
            {
                case 1:
                    break;
                case 2:
                    func_8004D3C4(0, snd, a->snd, 0x32A, 0x78666D61, 0xC);
                    func_8004D3C4(0, snd, a->snd, 0x32E, 0x78666D61, 0xC);
                    func_8004D3C4(0, snd, a->snd, 0x332, 0x78666D61, 0xC);
                    func_8004D3C4(0, snd, a->snd, 0x336, 0x78666D61, 0xC);
                    break;
                case 5:
                    func_8004D3C4(0, snd, a->snd, 0x32D, (s32)a, 0x100);
                    func_8004D3C4(0, snd, a->snd, 0x34F, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x352, (s32)a, 0x100);
                    break;
                case 6:
                    func_8004D3C4(0, snd, a->snd, 0x32B, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x332, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x339, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x33F, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x346, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x34D, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x353, (s32)a, 0x200);
                    break;
                case 7:
                    func_8004D3C4(0, snd, a->snd, 0x32C, (s32)a, 0x100);
                    func_8004D3C4(0, snd, a->snd, 0x332, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x338, (s32)a, 0x100);
                    func_8004D3C4(0, snd, a->snd, 0x33E, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x344, (s32)a, 0x100);
                    func_8004D3C4(0, snd, a->snd, 0x34A, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x350, (s32)a, 0x100);
                    func_8004D3C4(0, snd, a->snd, 0x352, (s32)a, 0x200);
                    break;
                case 8:
                    func_8004D3C4(0, snd, a->snd, 0x32C, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x336, (s32)a, 0x200);
                    func_8004D3C4(0, snd, a->snd, 0x33A, (s32)a, 0x200);
                    break;
            }
            break;
        case 13:
            D_800CDC9C->unk328 = 1;
            a->unk384 = 0;
            a->busy = 0;
            a->spot = a->home;
            if (a->anim != 0)
            {
                if (a->cur != a->spot)
                {
                    D_800CDA88 = a->cur;
                }
                a->cur = a->spot;
            }
            D_800CCD34 = a->dir;
            if (a->anim == 1)
            {
                func_8008A550((u8 *)a, 3);
            }
            if (func_8007AC6C(a, a->anim, 0x80, 0x40) == 3)
            {
                if (a->anim != 2)
                {
                    a->unk256 = 0;
                    a->unk484 = 1;
                }
                a->cur = D_800CDA88;
                func_80066900(4);
            }
            break;
        case 4:
        case 10:
            a->busy = 0;
            D_800CCD34 = a->dir;
            if (a->blend == 1)
            {
                func_8007AC6C(a, a->anim, func_8007B388(a, a->anim), func_8007B3B8(a, a->anim));
            }
            else
            {
                func_8007AB54(a, a->anim, func_8007B388(a, a->anim), func_8007B3B8(a, a->anim));
            }
            break;
        default:
            func_8007AC6C(a, a->anim, 0x80, 0x40);
            break;
    }
    return 1;
}

s32 D_800CDC78;
s32 D_800CDE78;

void func_8004A4A0(u8 *p)
{
    s32 saved;
    u8 *o;
    void (*f)(u8 *);
    s32 a = D_800CDC44;
    s32 b = D_800CDC40;
    s32 t;

    saved = *(s16 *)(p + 0x3E4);
    *(s32 *)(p + 0x1FC) = a;
    *(s32 *)(p + 0x1F4) = b;
    func_8005DA28(REG_ARG(p));
    if (saved != 0)
    {
        *(s16 *)(p + 0x3E4) = saved;
    }
    D_800CDC78 = 0x0FFFFFFF;
    o = (u8 *)D_800CDC9C;
    t = *(s32 *)(o + 0x60) + 0x14;
    *(s16 *)(p + 0x154) = 0;
    *(s32 *)(p + 0x110) = 1;
    *(s32 *)(p + 0x37C) |= 0x80;
    *(s32 *)(o + 0x4C8) = -1;
    *(s32 *)(o + 0x4CC) = 0x5F;
    *(s32 *)(o + 0x4D0) = 0x5DC;
    *(s32 *)(o + 0x4CC) = 0x2D;
    *(s32 *)(o + 0x4D0) = 0xED8;
    *(s32 *)(o + 0x4D4) = 0x200;
    *(s32 *)(o + 0x4D8) = 2;
    *(s32 *)(o + 0x4C8) = 0x140;
    *(s32 *)(o + 0x4CC) = 0x78;
    *(s32 *)(o + 0x4D0) = 0x1F4;
    *(s32 *)(o + 0x4D4) = 0x1F4;
    f = func_8004AB10;
    *(void **)(p + 0xA0) = f;
    D_800CDE78 = t;
    f(p);
    func_80040038(p);
    *(s32 *)(p + 0xDC) = 0;
}

s32 D_800CCD9C;
s32 D_800CCDA0;

s32 func_8004A5A0(ActEnt *a, ActEnt *b, s32 mode)
{
    s32 dmg;
    s32 canHurt;

    dmg = 0;
    if (D_800CDC9C->unk60 < D_800CCDA0)
    {
        D_800CCD9C = 0;
    }
    D_800CCDA0 = D_800CDC9C->unk60;
    canHurt = 0;
    if (D_800CDC9C->unk474 == 0 && D_800CDC9C->unk4E0 == 0 && D_800CDC9C->unk328 == 0)
    {
        canHurt = D_800CCD9C < D_800CDC9C->unk60;
    }
    switch (mode)
    {
        case 0:
            if (b->unk470 == 0)
            {
                switch (b->unk110)
                {
                    case 0x0:
                    case 0x4:
                    case 0x10:
                        break;
                    case 0x8:
                    case 0x200:
                    case 0x4000:
                        if (b->unk3E6 != 0 && a->unk110 != 4)
                        {
                            s32 t = b->unk3AC;

                            if (t == 0xB || t == 0x12 || t == 0x13)
                            {
                                if (D_800CDC9C->unk4E0 != 0)
                                {
                                    func_8006371C(b, 0x1E, (s32)a);
                                    func_80062D60((s32)a, D_800CCDA4, D_800CCD70, 0);
                                }
                                b->unk396--;
                            }
#ifdef PLATFORM_PC
                            if (*(s32 *)((u8 *)b + 0xC8) & 0x20) /* a charged shot */
                            {
                                b->unk3E6 = pc_charged_damage(b->unk3E6);
                            }
#endif
                            if (D_800CDC9C->unk4E0 == 0)
                            {
                                if (b->unk3E6 >= 2)
                                {
                                    func_8008C1D0(a, b, canHurt);
                                    dmg = b->unk3E6;
                                }
                            }
                            func_8006371C(b, 5, (s32)a);
                            b->unk384 = 0;
                            b->unk22C = 0;
                            b->unk228 = 0;
                            b->unk224 = 0;
                            a->unk114 |= 0x01000002;
                        }
                        break;
                    case 0x2:
                        if (b->unk3E6 != 0 && a->unk110 != 4)
                        {
                            a->unk114 |= 2;
                            dmg = b->unk3E6;
                        }
                        break;
                    case 0x40:
                    case 0x400:
                    case 0x800:
                        if (b->unk3E6 != 0)
                        {
                            a->unk114 |= 0x01000002;
                            dmg = b->unk3E6;
                        }
                        func_8006371C(b, 5, (s32)a);
                        break;
                    case 0x20:
                    case 0x100:
                        if (*(s16 *)((u8 *)D_800CDC9C + 0x12A) == 0)
                        {
                            func_8006371C(b, 0xA, (s32)a);
                        }
                        break;
                    case 0x80:
                        if (b->unk2C == 0 && a->unk60 == NULL && a->unk298 == 0x10 && a->unk2C0 == 0)
                        {
                            func_8009A4B0(0x44, *(s16 *)(D_800CDC9C->unk54 + 0x23E));
                            func_8007A3B4(1, 0);
                            if (func_8007A5EC((s32)a, 1, 0) == 1)
                            {
                                if (a->unk48 != NULL && b->unk3EC != 0)
                                {
                                    a->unk48->unk50[b->unk3EC] = 1;
                                }
                                a->unk206 = b->unk206 + 0x320;
                                a->unk60 = b;
                                if (*(s16 *)((u8 *)D_800CDC9C + 0x12A) == 0)
                                {
                                    func_8006371C(b, 0xA, (s32)a);
                                }
                                func_80073464(func_80077904(), 0x26, -2, -2);
                            }
                        }
                        break;
                }
                if (dmg != 0 && canHurt != 0)
                {
                    D_800CCD9C = D_800CDC9C->unk60 + 3;
                    a->unk3E4 -= dmg;
                }
            }
            return 0;
        case 1:
            switch (b->unk110)
            {
                case 0x0:
                case 0x4:
                case 0x8:
                case 0x10:
                case 0x20:
                case 0x40:
                case 0x200:
                case 0x4000:
                    return 0;
                case 0x2:
                    if (b->unk3E4 != 0 && a->unk3E6 == 0)
                    {
                        return 1;
                    }
                    return 0;
                case 0x80:
                    if (a->unk60 == b || a->unk298 == 0x25 || a->unk298 == 0x20)
                    {
                        return 0;
                    }
                    return 1;
                case 0x100:
                case 0x400:
                case 0x800:
                    return 1;
            }
            return 0;
    }
    return 0;
}

typedef struct BodyDim
{
    /* 0x00 */ s16 width;
    /* 0x02 */ s16 height;
    /* 0x04 */ s16 reach;
    /* 0x06 */ u8 pad6[0x64 - 0x6];
} BodyDim;

/* Body fields saved across the collision update. */
typedef struct BodySave
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk118;
    /* 0x08 */ s32 unk11C;
    /* 0x0C */ s32 unk120;
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ Pl *unk150;
} BodySave;

s32 D_800CCCF4;
s32 D_800CCD4C;
s32 D_800CCDAC;
s32 D_800CCDB0;
s32 D_800CCDB4;
s32 D_800CCDB8;
extern BodyDim D_800C1CE8[];
extern u8 D_801F4108[];
extern s32 D_801F410C;
extern u8 D_801F4210[];
extern u8 D_801F4868[];
extern void func_800405AC(u8 *a, Pl *b, Pl *c, u8 *d);
extern void func_800833A8(Pl *b);
extern void func_80091A7C(Pl *b);

/* Per-frame update of the player: collide the body, handle climbing walls, set the body size, then move and draw. */
void func_8004AB10(u8 *arg)
{
    Pl *b = (Pl *)arg;
    VECTOR zero = D_80034B6C; // unused, but the original copies it
    BodySave save;
    VECTOR from;
    VECTOR dir;
    VECTOR vel;
    s32 savedD8;
    Pl *a;
    Pl *c;
    s32 keep;
    s32 fell;
    s32 mode;
    s32 dy;
    s32 below;
    s32 ahead;
    s32 slip;
    s32 wall;
    s32 state;
    s32 side;
    s32 kind;
    s32 rot;
    s32 d;

    if (!(b->unk114 & 0x3000))
    {
        D_800CCDB0 = b->unk1F4;
        D_800CCDB4 = b->unk1FC;
    }
    savedD8 = b->unkD8;
    save.unk118 = b->unk118;
    save.unk11C = b->unk11C;
    save.unk120 = b->unk120;
    save.unk150 = b->unk150;
    D_800CCCE4 = 0;
    D_800CCCEC = 0;
    if ((D_800CCCF4 != 0 && b->unk60 == 0 && b->unk228 > 0 && ABS(b->unk1F8 - b->unkD0) > 0x64) ||
        (PAD->unk90 == 5 && b->unk298 != 0x22 && D_800CCD08 == 0))
    {
        if (PAD->unk90 == 5)
        {
            b->unk1F4 += b->unk224;
            b->unk1FC += b->unk22C;
            b->unk22C = 0;
            b->unk224 = 0;
            if (b->unk118 == 0 && b->unk120 != 0)
            {
                func_8005B520(0, b->unk23E, 0, 0x14, (s32)&b->unk224);
            }
        }
        if (b->unk60 == 0 && D_800CCD08 == 0 && b->unk27C > b->unk1F8)
        {
            dy = b->unk1F8 - D_800CCD00;
            if (PAD->unk474 != 0 ? dy < 0x989298 : dy < 0x1388)
            {
                if (PAD->unk90 == 5)
                {
                    b->unk168 = 0xAF;
                }
                else
                {
                    b->unk168 = 0x2AF;
                }
            }
            else
            {
                b->unk168 = 0x2A7;
            }
        }
        else
        {
            b->unk168 = 0x2A7;
        }
        func_8005B710(b, b->unk168, (s32)func_8004A5A0);
        func_800405AC(D_801F4108, b, b->unk150, func_800589CC(b, 3));
        fell = 0;
        if (D_800CCDAC >= 5 && b->unk120 == 0)
        {
            if (PAD->unk90 == 5)
            {
                PAD->unk90 = 0;
                func_80040720(0x14);
                func_8005B520(0, b->unk23E, 0, -0xC8, (s32)&b->unk224);
            }
            D_800CCDAC = 0;
        }
        else
        {
            below = b->unk11C;
            state = PAD->unk90;
            wall = 0;
            if (below != 0)
            {
                below = NULLSAFE(Tri *, func_800589CC(b, 2))->flags & 0xF;
            }
            ahead = b->unk120;
            if (ahead != 0)
            {
                ahead = NULLSAFE(Tri *, func_800589CC(b, 3))->flags & 0xF;
            }
            else
            {
                ahead = 0xA;
            }
            slip = (s32)b->unk150;
            if (slip != 0)
            {
                slip = b->unk150->unkC8 & 0x100;
            }
            memset((u8 *)&vel, 0, sizeof(VECTOR));
            vel.vx = b->unk224;
            vel.vy = 0;
            vel.vz = b->unk22C;
            dir = vel;
            from.vx = b->unk1F4;
            from.vy = b->unk1F8 - b->unk206 + 0x96;
            from.vz = b->unk1FC;
            side = 0;
            if (b->unk298 == 0x23)
            {
                side = -0x400;
            }
            if (b->unk298 == 0x24)
            {
                side = 0x400;
            }
            if (side != 0)
            {
                func_8005B520(0, (b->unk23E + side) & 0xFFF, 0, 0x78, (s32)&dir);
                wall = (s32)func_80059A3C(&from, &dir, 3, 0);
            }
            if (slip == 0 && ahead != 0xA && ahead != 7 && below != 0xA && ahead != 6 && D_801F410C > 0xBB8 &&
                wall == 0)
            {
                PAD->unk90 = 5;
                fell = 1;
                b->unk228 = 0;
                b->unk384 = 0;
                if (b->unk11C != 0)
                {
                    if (b->unk298 == 0x21)
                    {
                        if (D_800CCDB8 > 0)
                        {
                            D_800CCDB8--;
                        }
                    }
                    else
                    {
                        D_800CCDB8 = 5;
                    }
                    if (D_800CCDB8 > 0)
                    {
                        rot = 0;
                        if (b->unk150 != NULL)
                        {
                            rot = b->unk150->unk23E;
                        }
                        d = func_80042D9C((s16 *)func_800589CC(b, 2)) + 0x800;
                        D_800CCD34 =
                            (D_800CCD34 - func_80041810(D_800CCD34 & 0xFFF, (rot + d) & 0xFFF, 0x1000) * 0x5DC / 4096) &
                            0xFFF;
                    }
                }
            }
            if (state == 5 && fell == 0)
            {
                if (b->unk150 == NULL)
                {
                    b->unk1F4 = b->unk1E4;
                    b->unk1F8 = b->unk1E8;
                    b->unk1FC = b->unk1EC;
                    if (++D_800CCDAC >= 5)
                    {
                        D_800CCD4C = b->unk298;
                        func_80040720(0x21);
                    }
                    func_8009B3A0();
                }
                b->unk11C = save.unk11C;
                b->unk120 = save.unk120;
            }
            else
            {
                D_800CCDAC = 0;
            }
        }
    }
    else
    {
        if (b->unk298 == 0x22)
        {
            a = b->unk148;
            c = b->unk150;
            keep = 1;
            func_8005B710(b, 0xA5, (s32)func_8004A5A0);
            if (a != NULL && (a->unk47C != 0 || a->unk470 != 0))
            {
                keep = 0;
            }
            if (c != NULL && (c->unk47C != 0 || c->unk470 != 0))
            {
                keep = 0;
            }
            if (keep != 0)
            {
                b->unk148 = a;
                b->unk150 = c;
            }
        }
        else
        {
            func_8005B710(b, 0x2A7, (s32)func_8004A5A0);
        }
        func_800405AC(D_801F4108, b, b->unk150, func_800589CC(b, 3));
    }
    func_800405AC(D_801F4210, b, b->unk148, func_800589CC(b, 1));
    func_800405AC(D_801F4868, b, b->unk148, func_800589CC(b, 4));
    if (PAD->unk4E0 == 2 && b->unkD8 != 0 && ((kind = NULLSAFE(Tri *, func_800589CC(b, 4))->flags & 0xF) == 6 || kind == 4))
    {
        b->unkD8 = savedD8;
        b->unk1F4 = b->unk1E4;
        b->unk1FC = b->unk1EC;
    }
    if ((b->unk298 == 8 && PAD->unk90 == 0) || (b->unk298 == 0xC && PAD->unk90 == 4))
    {
        b->unk204 = D_800C1CE8[b->unk2C8].width + 0x384;
        b->unk206 = D_800C1CE8[b->unk2C8].height + 0x12C;
    }
    else
    {
        b->unk3E6 = 0;
        b->unk204 = D_800C1CE8[b->unk2C8].width;
        b->unk206 = D_800C1CE8[b->unk2C8].height;
    }
    if (PAD->unk90 == 4)
    {
        if (b->unk298 == 0 || b->unk298 == 0xD || b->unk298 == 0xE)
        {
            b->unk206 = D_800C1CE8[b->unk2C8].height - 0xC8;
            b->unk208 = 0x258;
        }
        else
        {
            b->unk208 = 0x578;
        }
    }
    else if (PAD->unk90 == 3)
    {
        b->unk208 = func_80041D04(b->unk208, D_800C1CE8[b->unk2C8].reach + 0xC8, 0x3E8);
    }
    else if (!(b->unk114 & 0x400) || D_800CCCF4 != 0 || (PAD->unk90 == 0 && b->unk298 == 0x1F) || PAD->unk90 == 5)
    {
        b->unk208 = 0x118;
    }
    else
    {
        b->unk208 = func_80041D04(b->unk208, D_800C1CE8[b->unk2C8].reach, 0x3E8);
    }
    func_80042EF0(b);
    func_80046828(b);
    if (D_800CCD0C != 0)
    {
        b->unk1F4 = b->unk1E4;
        b->unk1F8 = b->unk1E8;
        b->unk1FC = b->unk1EC;
    }
    func_80091A7C(b);
    func_800833A8(b);
}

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

s32 func_8004B634(u8 *a, u8 *b, s32 mode)
{
    s32 v;
    s32 t;

    switch (mode)
    {
        case 0:
            if (*(s16 *)(b + 0x470) != 0)
            {
                return 0;
            }
            switch (*(s32 *)(b + 0x110))
            {
                case 0x40:
                case 0x100:
                case 0x400:
                case 0x800:
                case 0x4000:
                    func_8006371C(b, 5, (u32)a);
                    if ((*(s32 *)(a + 0x114) & 0x20) && b != *(u8 **)((u8 *)D_800CDC9C + 0x54))
                    {
                        *(s16 *)(a + 0x3E4) = -100;
                        func_8006371C(a, 2, (u32)b);
                    }
                    else
                    {
                        func_8006371C(a, 5, (u32)b);
                    }
                    break;
                case 1:
                    func_8006371C(b, 5, (u32)a);
                    if (*(s16 *)(b + 0x3E6) <= 0)
                    {
                        goto hit;
                    }
                    {
                        if (func_80041810(*(s16 *)(b + 0x23E),
                                          func_80041C48(*(s32 *)(b + 0x1F4) - *(s32 *)(a + 0x1F4),
                                                        *(s32 *)(b + 0x1FC) - *(s32 *)(a + 0x1FC)),
                                          0x1000) >= 0)
                        {
                            if (func_80041810(*(s16 *)(b + 0x23E),
                                              func_80041C48(*(s32 *)(b + 0x1F4) - *(s32 *)(a + 0x1F4),
                                                            *(s32 *)(b + 0x1FC) - *(s32 *)(a + 0x1FC)),
                                              0x1000) >= 0x400)
                            {
                                return 0;
                            }
                        }
                        else if (-func_80041810(*(s16 *)(b + 0x23E),
                                                func_80041C48(*(s32 *)(b + 0x1F4) - *(s32 *)(a + 0x1F4),
                                                              *(s32 *)(b + 0x1FC) - *(s32 *)(a + 0x1FC)),
                                                0x1000) >= 0x400)
                        {
                            return 0;
                        }
                        *(s16 *)(a + 0x3E4) -= *(s16 *)(b + 0x3E6);
                        if (*(s16 *)(a + 0x3E4) > 0)
                        {
                            func_8006371C(a, 5, (u32)b);
                        }
                        else
                        {
                            func_8006371C(a, 2, (u32)b);
                        }
                        *(s16 *)(b + 0x3E6) = 0;
                    }
                    break;
                case 4:
                case 0x200:
                    if (*(s32 *)(a + 0x110) != 0x80)
                    {
                        func_8008C864(a, b);
                    }
                    if (!(*(s32 *)(a + 0xC8) & 1) || *(s16 *)(a + 0x3E4) <= 0 ||
                        !(((t = *(s32 *)(b + 0x3AC) & 0xFF) == 1 && ((*(s32 *)(b + 0x3AC) >> 8) & 0xFF) == 0) ||
                          t == 2))
                    {
                        func_8006371C(b, 5, (u32)a);
                        if (*(s32 *)(a + 0x110) != 0x80)
                        {
                            *(s16 *)(a + 0x3E4) -= *(s16 *)(b + 0x3E6);
                        }
                    }
                    if (*(s16 *)(a + 0x3E4) > 0 || *(s32 *)(a + 0x110) == 0x80)
                    {
                        func_8006371C(a, 5, (u32)b);
                    }
                    else
                    {
                        if (*(u8 **)(a + 0x48) != 0 && *(s16 *)(a + 0x3EC) != 0)
                        {
                            *(*(u8 **)(*(u8 **)(a + 0x48) + 0x50) + *(s16 *)(a + 0x3EC)) = 1;
                        }
                        func_8006371C(a, 2, (u32)b);
                    }
                    *(s16 *)(b + 0x384) = 0;
                    *(s32 *)(b + 0x22C) = 0;
                    *(s32 *)(b + 0x228) = 0;
                    *(s32 *)(b + 0x224) = 0;
                    if (b[0x3AC] == 1)
                    {
                        *(s16 *)(b + 0x396) -= 1;
                    }
                    if (*(s32 *)(a + 0x110) == 2)
                    {
                        v = *(s32 *)(b + 0x1F4) - *(s32 *)(b + 0x1E4);
                        *(s32 *)(a + 0x224) += func_80040780(&v, -50, 50);
                        v = *(s32 *)(b + 0x1FC) - *(s32 *)(b + 0x1EC);
                        *(s32 *)(a + 0x22C) += func_80040780(&v, -50, 50);
                    }
                    break;
                case 2:
hit:
                    if (*(s32 *)(a + 0x110) != 0x80)
                    {
                        func_8006371C(a, 10, (u32)b);
                    }
                    break;
                case 0x8000:
                    func_8006371C(b, 10, (u32)a);
                    return 0;
            }
            return 0;
        case 1:
            switch (*(s32 *)(b + 0x110))
            {
                case 0x100:
                case 0x800:
                case 0x400:
                    return !(*(s32 *)(a + 0x110) & 0x1004);
                case 2:
                    return !(*(s32 *)(a + 0x110) & 0x1C04);
                case 0x20:
                case 0x200:
                case 0x40:
                    return 0;
                case 0x0:
                case 0x1:
                case 0x4:
                case 0x8:
                case 0x10:
                case 0x1000:
                    break;
            }
            return 0;
    }
    return 0;
}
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
void func_8004BBC8(u8 *a, u8 *t, s32 *v, s32 *out0, s32 *out1, s32 *jitter)
{
    switch ((s32)t)
    {
        case 0:
            *out0 = csqrt(((*(s32 *)(a + 0x1F4) - v[0]) * (*(s32 *)(a + 0x1F4) - v[0]) +
                           (*(s32 *)(a + 0x1FC) - v[2]) * (*(s32 *)(a + 0x1FC) - v[2])) >>
                          12);
            *out0 = func_80041C48(*(s32 *)(a + 0x1F8) - v[1], -abs(*out0));
            *out1 = func_80041C48(*(s32 *)(a + 0x1F4) - v[0], *(s32 *)(a + 0x1FC) - v[2]);
            break;
        case 1:
            *out0 = -v[0] & 0xFFF;
            *out1 = v[1];
            break;
        default:
            *out0 = csqrt(((*(s32 *)(a + 0x1F4) - *(s32 *)(t + 0x1F4)) * (*(s32 *)(a + 0x1F4) - *(s32 *)(t + 0x1F4)) +
                           (*(s32 *)(a + 0x1FC) - *(s32 *)(t + 0x1FC)) * (*(s32 *)(a + 0x1FC) - *(s32 *)(t + 0x1FC))) >>
                          12);
            *out0 = func_80041C48(*(s32 *)(a + 0x1F8) -
                                      (*(s32 *)(t + 0x1F8) - (s16) * (u16 *)(t + 0x206) / 2 + *(s16 *)(t + 0x20E)),
                                  -abs(*out0));
            *out1 = func_80041C48(*(s32 *)(a + 0x1F4) - *(s32 *)(t + 0x1F4), *(s32 *)(a + 0x1FC) - *(s32 *)(t + 0x1FC));
            if (*(s16 *)(a + 0x3E6) != 0 && *(s16 *)((u8 *)D_800CDC9C + 0x4DE) != 0)
            {
                if ((*(s32 *)((u8 *)D_800CDC9C + 0x60) & 0x1F) == 0)
                {
                    *jitter = rand() % 1024 - 0x200;
                }
                *out1 = (*out1 + *jitter) & 0xFFF;
            }
            break;
    }
}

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

#ifdef NON_MATCHING
/* Same logic; differs in register allocation, how the body-table addresses are formed and branch
 * layout. */
typedef struct Mob
{
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ u8 pad18[0x1E - 0x18];
    /* 0x01E */ u8 unk1E;
    /* 0x01F */ u8 pad1F[0x24 - 0x1F];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ u8 pad28[0x48 - 0x28];
    /* 0x048 */ struct Mob *unk48;
    /* 0x04C */ u8 pad4C[0x50 - 0x4C];
    /* 0x050 */ struct Mob *unk50;
    /* 0x054 */ u8 pad54[0x58 - 0x54];
    /* 0x058 */ s32 unk58;
    /* 0x05C */ u8 pad5C[0x64 - 0x5C];
    /* 0x064 */ struct Mob *unk64;
    /* 0x068 */ u8 pad68[0xA0 - 0x68];
    /* 0x0A0 */ s32 unkA0;
    /* 0x0A4 */ u8 padA4[0xD0 - 0xA4];
    /* 0x0D0 */ s32 unkD0;
    /* 0x0D4 */ u8 padD4[0xD8 - 0xD4];
    /* 0x0D8 */ s32 unkD8;
    /* 0x0DC */ u8 padDC[0x100 - 0xDC];
    /* 0x100 */ VECTOR unk100;
    /* 0x110 */ u8 pad110[0x114 - 0x110];
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ s32 unk120;
    /* 0x124 */ u8 pad124[0x198 - 0x124];
    /* 0x198 */ s32 unk198;
    /* 0x19C */ u8 pad19C[0x1A8 - 0x19C];
    /* 0x1A8 */ s32 unk1A8;
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ s32 unk1B4;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ u8 pad1C4[0x1CC - 0x1C4];
    /* 0x1CC */ s32 unk1CC;
    /* 0x1D0 */ s32 unk1D0;
    /* 0x1D4 */ s32 unk1D4;
    /* 0x1D8 */ u8 pad1D8[0x1E0 - 0x1D8];
    /* 0x1E0 */ s32 unk1E0;
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ u8 pad1F0[0x1F4 - 0x1F0];
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ u8 pad200[0x20A - 0x200];
    /* 0x20A */ s16 unk20A;
    /* 0x20C */ u8 pad20C[0x20E - 0x20C];
    /* 0x20E */ s16 unk20E;
    /* 0x210 */ u8 pad210[0x224 - 0x210];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ s32 unk228;
    /* 0x22C */ u8 pad22C[0x23C - 0x22C];
    /* 0x23C */ s16 unk23C;
    /* 0x23E */ s16 unk23E;
    /* 0x240 */ s16 unk240;
    /* 0x242 */ u8 pad242[0x26C - 0x242];
    /* 0x26C */ s32 unk26C;
    /* 0x270 */ s32 unk270;
    /* 0x274 */ s32 unk274;
    /* 0x278 */ u8 pad278[0x27C - 0x278];
    /* 0x27C */ s32 unk27C;
    /* 0x280 */ u8 pad280[0x292 - 0x280];
    /* 0x292 */ s16 unk292;
    /* 0x294 */ u8 pad294[0x298 - 0x294];
    /* 0x298 */ s32 unk298;
    /* 0x29C */ u8 pad29C[0x2A4 - 0x29C];
    /* 0x2A4 */ s32 unk2A4;
    /* 0x2A8 */ u8 pad2A8[0x2C8 - 0x2A8];
    /* 0x2C8 */ s32 unk2C8;
    /* 0x2CC */ u8 pad2CC[0x2F0 - 0x2CC];
    /* 0x2F0 */ s16 unk2F0;
    /* 0x2F2 */ s16 unk2F2;
    /* 0x2F4 */ u8 pad2F4[0x2F6 - 0x2F4];
    /* 0x2F6 */ s16 unk2F6;
    /* 0x2F8 */ s16 unk2F8;
    /* 0x2FA */ s16 unk2FA;
    /* 0x2FC */ u8 pad2FC[0x308 - 0x2FC];
    /* 0x308 */ s16 unk308;
    /* 0x30A */ s16 unk30A;
    /* 0x30C */ u8 pad30C[0x378 - 0x30C];
    /* 0x378 */ s32 unk378;
    /* 0x37C */ s32 unk37C;
    /* 0x380 */ s32 unk380;
    /* 0x384 */ s16 unk384;
    /* 0x386 */ u8 pad386[0x39C - 0x386];
    /* 0x39C */ s32 unk39C;
    /* 0x3A0 */ u8 pad3A0[0x3E6 - 0x3A0];
    /* 0x3E6 */ s16 unk3E6;
    /* 0x3E8 */ u8 pad3E8[0x488 - 0x3E8];
    /* 0x488 */ s16 unk488;
} Mob;

typedef struct Body
{
    /* 0x00 */ s16 snd[8];
    /* 0x10 */ s16 width;
    /* 0x12 */ s16 height;
    /* 0x14 */ s16 reach;
    /* 0x16 */ u8 pad16[0x2A - 0x16];
    /* 0x2A */ s16 sight;
    /* 0x2C */ s16 hear;
    /* 0x2E */ s16 touch;
    /* 0x30 */ u32 nsnd;
    /* 0x34 */ s16 arc;
    /* 0x36 */ u8 pad36[0x38 - 0x36];
    /* 0x38 */ u32 sndbase;
    /* 0x3C */ u8 pad3C[0x64 - 0x3C];
} Body;

typedef struct SndRef
{
    /* 0x0 */ s16 id;
    /* 0x2 */ s16 flags;
} SndRef;

extern s16 D_800C1CD8[];
extern s32 D_800CDC88;
s32 D_800CCD14;
s32 D_800CCDBC;
s32 D_800CCDC0;
s32 D_800CCDC4;
s32 D_800CCDC8;
extern s32 func_80057D9C();
extern s32 func_8008E160(Mob *a, s32 b, s32 c, SVECTOR *pos);
extern s32 rand(void);

#define BODY(b) (&((Body *)D_800C1CD8)[(b)->unk2C8])
#define SNDREF(b, i)                                                                                                   \
    ((i) < (s32)(BODY(b)->nsnd >> 27) ? &((SndRef *)D_801F28E0)[(BODY(b)->sndbase & 0x7FF) + (i)]                      \
                                      : (SndRef *)&D_800CDC88)

void func_8004BE8C(u8 *arg)
{
    Mob *b = (Mob *)arg;
    s32 saved[4];
    s32 range;
    SVECTOR pos;
    s32 pitch;
    s32 yaw;
    s32 flags;
    s32 dist;
    s32 near;
    s32 mounted;
    s32 i;
    s32 s;
    s32 *fx;
    s32 h;
    s32 x;
    s32 r;
    s32 arc;
    s32 ang;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 hit;
    s32 blocked;
    s32 div;
    s32 d;
    s32 step;
    s32 step2;
    Mob *t;

    flags = b->unk380;
    saved[0] = b->unk114;
    saved[1] = b->unk118;
    saved[2] = b->unk11C;
    saved[3] = b->unk120;
    b->unk380 = 0;
    dist = b->unk198;
    near = func_80041AA4((s32 *)&b->unk100, &PAD->unk54->unk1F4);
    if (b->unk64 != NULL && b->unk64->unk58 != 0 && b->unk50 != NULL && b->unk50->unk1E != 0)
    {
        mounted = 1;
        range = b->unk48->unkA0 + b->unk20A + 0xB00;
    }
    else
    {
        mounted = 0;
        if (b->unk2C8 >= 0)
        {
            range = BODY(b)->sight;
        }
        else
        {
            range = 0x1B58;
        }
    }
    if (b->unk50 != NULL && func_80057D9C(b->unk50, 0x1F) != 0)
    {
        range = func_80057D9C(b->unk50, 0x1F);
    }
    func_80040780(&range, -0x7FBC, 0x7FBC);
    if (b->unk488 == 0 && b->unk24 == 0 && b->unk100.vy != 0x499602D2 && (D_800CCD14 == 0 || mounted == 0))
    {
        if (ABS(b->unk1F8 - b->unk100.vy) > 0x4000)
        {
            if (!(b->unk37C & 0x20000))
            {
                if (b->unk50 != NULL && b->unk50->unk14 == 0)
                {
                    b->unk50->unk14 = 0x7FFFFFFF;
                }
                if ((s32)b != PAD->unk58->unk2C)
                {
                    func_8003FBF8(b, 0);
                }
                func_8006371C(b, 0x1D, 1);
                return;
            }
            func_8006371C(b, 0x1D, 1);
        }
        if (range * range < dist && range * range < near)
        {
            if (!(b->unk37C & 0x20000) && (s32)b != PAD->unk58->unk2C)
            {
                func_8006371C(b, 0x1D, 0);
                func_8003FBF8(b, 0);
                return;
            }
            func_8006371C(b, 0x1D, 0);
        }
    }
    if (b->unk384 != 0)
    {
        func_8005B520(b->unk23C, b->unk23E, b->unk240, b->unk384, (s32)&b->unk224);
    }
    if (b->unk37C & 0x10000)
    {
        if (b->unk2C8 < 0)
        {
            func_8009B3A0();
        }
        else if (b->unk292 == 1)
        {
            if (b->unk298 == 0xE)
            {
                func_8007AC6C((ActState *)b, b->unk298, func_8007B388((ActState *)b, 0xE), 0x100);
            }
            else
            {
                func_8007AC6C((ActState *)b, b->unk298, func_8007B388((ActState *)b, b->unk298),
                              func_8007B3B8((ActState *)b, b->unk298));
            }
        }
        else
        {
            if (b->unk298 == 0xE)
            {
                h = func_8007B388((ActState *)b, 0xE);
                x = 0x100;
            }
            else
            {
                h = func_8007B388((ActState *)b, b->unk298);
                x = func_8007B3B8((ActState *)b, b->unk298);
            }
            func_8007AB54((ActState *)b, b->unk298, h, x);
        }
        for (i = 0; i < 8; i++)
        {
            s = BODY(b)->snd[i] << 8;
            if (s <= 0)
            {
                break;
            }
            if (b->unk2A4 == s || b->unk2A4 == s - 0x3E800)
            {
                fx = (s32 *)BODY(b) - 8;
                if (b->unk2A4 != s)
                {
                    fx += 4;
                }
                pos.vx = fx[0];
                pos.vy = fx[1];
                pos.vz = fx[2];
                func_8008E160(b, fx[3], b->unk378, &pos);
            }
        }
        for (i = 0; i < 0x20; i++)
        {
            s = SNDREF(b, i)->id << 8;
            if (s == 0)
            {
                break;
            }
            if (b->unk2A4 == s)
            {
                if (SNDREF(b, i)->flags >= 0x100)
                {
                    h = func_8007798C();
                    x = func_8004D378((u8 *)b);
                    func_80078260(b, h, SNDREF(b, i)->flags | x, x);
                }
                else
                {
                    func_80078204((Pl *)b, func_80077904(), SNDREF(b, i)->flags);
                }
            }
        }
    }
    if (b->unk37C & 1)
    {
        r = 0;
        arc = 0x400;
        if (b->unk2C8 >= 0)
        {
            r = BODY(b)->hear;
            arc = BODY(b)->arc;
            r = r * r;
        }
        ang = func_80041C48(b->unk1F4 - PAD->unk54->unk1F4, b->unk1FC - PAD->unk54->unk1FC);
        if (dist < r + b->unk270 && ABS(func_80041810(b->unk23E, ang, 0x1000)) < arc)
        {
            dx = b->unk1F4 - PAD->unk54->unk1F4;
            dz = b->unk1FC - PAD->unk54->unk1FC;
            dy = b->unk1F8 - PAD->unk54->unk1F8;
            ang = func_80041C48(dx * dx + dz * dz, dy * dy);
            if (ABS(func_80041810((b->unk23C + b->unk26C - 0x400) & 0xFFF, ang, 0x1000)) < arc ||
                ABS(func_80041810((b->unk23C + b->unk26C + 0x400) & 0xFFF, ang, 0x1000)) < arc)
            {
                func_800407BC((u8 *)b, flags, 1, 0xB);
            }
        }
        if (!(b->unk380 & 1))
        {
            func_800407BC((u8 *)b, flags, 0x100, 0x14);
        }
    }
    if (b->unk37C & 0x800002)
    {
        r = b->unk274;
        if (b->unk2C8 >= 0)
        {
            r += BODY(b)->touch * BODY(b)->touch;
        }
        if (b->unk37C & 2)
        {
            hit = func_8005EFD4((Pl *)b, PAD->unk48, 5, r * 2);
        }
        else if (b->unk37C & 0x800000)
        {
            hit = func_8005EFD4((Pl *)b, PAD->unk48, 7, r * 2);
        }
        else
        {
            hit = 0;
        }
        if (dist < r || hit != 0)
        {
            func_800407BC((u8 *)b, flags, 2, 0xC);
        }
        else
        {
            func_800407BC((u8 *)b, flags, 0x200, 0x15);
        }
    }
    if (b->unk37C & 4)
    {
        r = b->unk274;
        if (b->unk2C8 >= 0)
        {
            r += BODY(b)->touch * BODY(b)->touch;
        }
        if (dist < r)
        {
            func_800407BC((u8 *)b, flags, 4, 0xD);
        }
        else
        {
            func_800407BC((u8 *)b, flags, 0x400, 0x16);
        }
    }
    if (b->unk37C & 8)
    {
        blocked = b->unkD8;
        if (blocked != 0)
        {
            blocked = (NULLSAFE(Tri *, func_800589CC((Pl *)b, 4))->flags & 0xF) == 0xA ||
                      (NULLSAFE(Tri *, func_800589CC((Pl *)b, 4))->flags & 0xF) == 7 ||
                      NULLSAFE(Tri *, func_800589CC((Pl *)b, 4))->unk2 < 0xC4E;
        }
        if (ABS(b->unk1F8 - b->unk1E8) <= 0xC8 && blocked == 0 && (ABS(b->unk1F8 - b->unkD0) <= 0xC8 || b->unk20E != 0))
        {
            func_800407BC((u8 *)b, flags, 0x800, 0x17);
        }
        else
        {
            func_8004BB00((Actor *)b, saved);
            func_800407BC((u8 *)b, flags, 8, 0xE);
        }
    }
    if (b->unk37C & 0x80)
    {
        h = func_8006F2F4(b->unk1F4, b->unk1FC);
        if (h < 0xFFFFF)
        {
            b->unk27C = h;
        }
        if (b->unk27C >= b->unk1F8)
        {
            func_8004BB00((Actor *)b, saved);
            func_800407BC((u8 *)b, flags, 0x8000, 0x1B);
        }
        else
        {
            func_800407BC((u8 *)b, flags, 0x80, 0x12);
        }
    }
    if (b->unk37C & 0x10)
    {
        switch (b->unk1A8)
        {
            case 0:
                ang = func_80041C48(b->unk1F4 - b->unk1AC, b->unk1FC - b->unk1B4);
                break;
            case 1:
                ang = (s16)b->unk1B0;
                break;
            default:
                t = (Mob *)b->unk1A8;
                ang = func_80041C48(b->unk1F4 - t->unk1F4, b->unk1FC - t->unk1FC);
                if (PAD->unk4DE != 0 && b->unk3E6 != 0)
                {
                    if (!(PAD->unk60 & 0x1F))
                    {
                        D_800CCDBC = rand() % 1024 - 0x200;
                    }
                    ang = (ang + D_800CCDBC) & 0xFFF;
                }
                break;
        }
        div = b->unk1B8;
        if (div == 0)
        {
            div = 8;
        }
        d = func_80041810(ang, b->unk23E, 0x1000);
        step = d / div;
        if (step != 0)
        {
            b->unk23E = (b->unk23E + step) & 0xFFF;
            func_800407BC((u8 *)b, flags, 0x1000, 0x18);
        }
        else
        {
            step = d / 3;
            if (step != 0)
            {
                b->unk23E = (b->unk23E + step) & 0xFFF;
            }
            else
            {
                b->unk23E = ang;
            }
            func_800407BC((u8 *)b, flags, 0x10, 0xF);
        }
        func_8004BE14((u8 *)b);
    }
    if (b->unk37C & 0x400000)
    {
        func_8004BBC8((u8 *)b, (u8 *)b->unk1A8, &b->unk1AC, &pitch, &yaw, &D_800CCDC0);
        div = b->unk1B8;
        if (div == 0)
        {
            div = 8;
        }
        d = func_80041810((s16)yaw, b->unk23E, 0x1000);
        step = d / div;
        if (step != 0)
        {
            step2 = func_80041810(-pitch & 0xFFF, b->unk23C, 0x1000) / div;
            b->unk23E = (b->unk23E + step) & 0xFFF;
            b->unk23C = (b->unk23C + step2) & 0xFFF;
            func_800407BC((u8 *)b, flags, 0x1000, 0x18);
        }
        else
        {
            step = d / 3;
            if (step != 0)
            {
                b->unk23E = (b->unk23E + step) & 0xFFF;
            }
            else
            {
                b->unk23E = yaw & 0xFFF;
            }
            if (b->unk23C != -pitch)
            {
                d = func_80041810(-pitch & 0xFFF, b->unk23C, 0x1000);
                step = d / div;
                if (step != 0)
                {
                    b->unk23C = (b->unk23C + step) & 0xFFF;
                }
                else
                {
                    step = d / 3;
                    if (step != 0)
                    {
                        b->unk23C = (b->unk23C + step) & 0xFFF;
                    }
                    else
                    {
                        b->unk23C = -pitch & 0xFFF;
                    }
                }
            }
            func_800407BC((u8 *)b, flags, 0x10, 0xF);
        }
        func_8004BE14((u8 *)b);
    }
    if (b->unk37C & 0x20)
    {
        b->unk1F8 += b->unk2F6;
        func_8004BBC8((u8 *)b, (u8 *)b->unk1BC, &b->unk1C0, &pitch, &yaw, &D_800CCDC4);
        div = b->unk1CC;
        b->unk1F8 -= b->unk2F6;
        if (div == 0)
        {
            div = 8;
        }
        if (PAD->unk4DE != 0 && b->unk3E6 != 0)
        {
            if (!(PAD->unk60 & 0x1F))
            {
                D_800CCDC4 = rand() % 1024 - 0x200;
            }
            yaw = (yaw + D_800CCDC4) & 0xFFF;
        }
        step = func_80041810(-yaw & 0xFFF, (b->unk2F2 - b->unk23E) & 0xFFF, 0x1000) / div;
        if (step != 0)
        {
            step2 = func_80041810(-pitch & 0xFFF, (b->unk2F0 - b->unk23C) & 0xFFF, 0x1000) / div;
            b->unk2F2 = (b->unk2F2 + step) & 0xFFF;
            b->unk2F0 = (b->unk2F0 + step2) & 0xFFF;
            func_800407BC((u8 *)b, flags, 0x2000, 0x19);
        }
        else
        {
            b->unk2F2 = (b->unk23E - yaw) & 0xFFF;
            b->unk2F0 = (b->unk23C - pitch) & 0xFFF;
            func_800407BC((u8 *)b, flags, 0x20, 0x10);
        }
        func_8004BE14((u8 *)b);
    }
    if (b->unk37C & 0x40)
    {
        b->unk1F8 += b->unk2F6;
        func_8004BBC8((u8 *)b, (u8 *)b->unk1D0, &b->unk1D4, &pitch, &yaw, &D_800CCDC8);
        div = b->unk1E0;
        b->unk1F8 -= b->unk2F6;
        if (div == 0)
        {
            div = 8;
        }
        step = func_80041810(-yaw & 0xFFF, (b->unk2FA - b->unk23E) & 0xFFF, 0x1000) / div;
        if (step != 0)
        {
            step2 = func_80041810(-pitch & 0xFFF, (b->unk2F8 - b->unk23C) & 0xFFF, 0x1000) / div;
            b->unk2FA = (b->unk30A + step) & 0xFFF;
            b->unk2F8 = (b->unk308 + step2) & 0xFFF;
            func_800407BC((u8 *)b, flags, 0x4000, 0x1A);
        }
        else
        {
            b->unk2FA = (b->unk23E - yaw) & 0xFFF;
            b->unk2F8 = (b->unk23C - pitch) & 0xFFF;
            func_800407BC((u8 *)b, flags, 0x40, 0x11);
        }
        func_8004BE14((u8 *)b);
    }
    if (b->unk37C & 0x100000)
    {
        d = (b->unk1F8 - b->unk39C) * 0x9C4 / 4096;
        if (ABS(d) > 0x32)
        {
            b->unk228 -= d;
            func_80040780(&b->unk228, -0x3C, 0x3C);
        }
        else
        {
            if (d >= 0)
            {
                b->unk228--;
            }
            else
            {
                b->unk228++;
            }
            func_80040780(&b->unk228, -0xA, 0xA);
        }
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/actor", func_8004BE8C);
#endif

s32 func_8004D378(u8 *p)
{
    s32 v;

    if (*(s32 *)(p + 0xD8) != 0)
    {
        v = *(u16 *)(NULLSAFE(u8 *, func_800589CC(p, 4)) + 0xE) & 0xF;
        D_800CCDCC = v;
    }
    else
    {
        v = D_800CCDCC;
    }
    return v;
}

s32 D_800CCDD0;
s32 D_800CCDD4;

s32 func_8004D3C4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    s32 r;
    u8 *t;

    r = 0;
    if (a0 != 0 && D_800CCDD0 == a2 && D_800CCDD4 == a5)
    {
        return 0;
    }
    a3 <<= 8;
    if (a2 < a1)
    {
        a1 = 0;
    }
    if (a2 >= a3)
    {
        if (a1 < a3)
        {
            if (a5 >= 0x100)
            {
                func_80078260(0, func_8007798C(), a5 | func_8004D378((u8 *)a4));
            }
            else
            {
                func_80073464(a4, (s16)a5, -2, -2);
            }
            switch (a5)
            {
                case 0x100:
                case 0x200:
                case 0x400:
                    t = *(u8 **)((u8 *)D_800CDC9C + 0x54);
                    if (*(s32 *)(t + 0x118) != 0 && (*(u16 *)(NULLSAFE(u8 *, func_800589CC(t, 1)) + 0xE) & 0xF) == 7)
                    {
                        func_80083C44(5, *(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x1F4, 0xA, 0);
                        func_80083C44(0xA, *(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x1F4, 0xA, 0);
                    }
                    break;
            }
            r = 1;
        }
    }
    D_800CCDD0 = a2;
    D_800CCDD4 = a5;
    return r;
}

s32 func_8004D560(void)
{
    func_80066900(*(s32 *)SCRATCHPAD_ADDR(0x8));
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

s32 func_8004D5C0()
{
}

void func_8004D5C8()
{
}

void func_8004D5D0(void)
{
}

void func_8004D5D8(void)
{
}
