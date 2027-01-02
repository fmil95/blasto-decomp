/*
 * actor.c: actor behaviour: movement, AI and script commands on the current actor.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "actor.h"
#include "world.h"
#ifdef PLATFORM_PC
#include "psxpc.h"
#include "aim.h"
/* "Remove fall damage" (no_fall_damage=1 in blasto.ini). The game also kills whoever falls
 * for long before they land: that stays where there is nothing to land on. */
#define LANDING_HURTS(far)    ((far) && !pc_no_fall_damage())
#define FALLING_KILLS(b, far) ((far) && !(pc_no_fall_damage() && pc_floor_below((b)->position.vx, (b)->position.vy, (b)->position.vz)))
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

/* "Use alternate control scheme" (alternate_controls=1): left and right move the
 * player to that side instead of turning. On foot the legs turn to where the
 * player goes and the torso stays as it is; L2 and R2 are the game's own steps to
 * the side, or without the mouse's aim what turns. In the water left and right
 * turn, and under it up and down swim forwards and backwards. */
static s32 pc_legs;     /* on foot: where the legs go, from the way the player faces */
static s32 pc_legs_now; /* and how far they are turned */
static s32 pc_swims;    /* under water: 1 forwards, -1 backwards, 0 neither */
static s32 pc_mouse_used; /* the mouse has aimed since the start: who plays without it turns and tips with the buttons */

static s32 pc_alternate(void)
{
    static s32 setting = -1;

    if (setting < 0)
    {
        setting = psx_setting("alternate_controls", 1) != 0;
    }
    return setting;
}

/* The other animations where the legs may be turned: setting off, and backwards. */
static s32 pc_legs_torso(s32 anim)
{
    return anim == 3 || anim == 4 || anim == 6 || anim == 31;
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

    D_801F72F0[0] = *(s32 *)((u8 *)D_800CDC9C + 0x4B4);
    D_801F8600[0] = *(s32 *)((u8 *)D_800CDC9C + 0x4B8);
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
        dx = *(s32 *)(p + 0x1F4) - D_800D4168.vx;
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
    p->update = (void (*)(struct Act *))func_80042288;
    D_800BFDA4.vz = 0;
    D_800BFDA4.vy = 0;
    D_800BFDA4.vx = 0;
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

s32 D_800CCCC8;
s32 D_800CCD80; /* the wall the camera touched in the frame before the last */
s32 D_800CCD84; /* and in the last */
extern s16 D_800CDD40;
extern s16 D_800CDD58;
s16 D_800CDA76;
extern SVECTOR D_800CCD78; /* all 0 */
extern VECTOR D_800CDFF8;
extern VECTOR D_801F20A0;
extern s32 D_801F44A0[];
extern s32 D_801F4660[];
extern s32 D_801FB4F8;
extern void func_80060E0C(void);
extern s32 func_8006F2F4(s32 x, s32 z);

#define FOLLOW_ANGLES (*(SVECTOR *)&D_800CDD40) /* the direction the camera follows in */
#define TARGET_ANGLES (*(SVECTOR *)&D_800CDD58) /* the direction the camera turns to */

/* What the camera does each frame (its think function).  Its view (VIEW_SIDE ...) says how it looks at the entity it watches.  It
   keeps at least 300 below or 1250 above the level face at surface_height.  While it stands still against the same wall it goes
   back to the last safe place.  view_position follows it, with a shake (D_800CCCC8) that halves every second frame. */
void func_80042288(PlayerEntity *camera)
{
    MATRIX turn;
    VECTOR offset = {0, 0, 0, 0};
    SVECTOR unused_place = {0, -2867200 / GAME->view_scale.vy, -100}; // FAKE: unused, but the original frame has it
    SVECTOR unused_turn = D_800CCD78;                                 // FAKE: likewise
    s32 floor, pitch, moved, rate;

    floor = func_8006F2F4(camera->position.vx, camera->position.vz);
    if (floor >= FAR_BELOW)
    {
        if (GAME->mode == MODE_SWIM)
        {
            camera->surface_height = -FAR_BELOW;
        }
        else
        {
            camera->surface_height = FAR_BELOW;
        }
    }
    else
    {
        camera->surface_height = floor;
    }
    if (camera->surface_height < camera->position.vy)
    {
        if (!(camera->contacts & SENSE_IN_WATER))
        {
            func_8006371C(camera, EVENT_IN_WATER, 0);
        }
        camera->contacts = (camera->contacts | SENSE_IN_WATER) & ~SENSE_OUT_OF_WATER;
    }
    else
    {
        if (!(camera->contacts & SENSE_OUT_OF_WATER))
        {
            func_8006371C(camera, EVENT_OUT_OF_WATER, 0);
        }
        camera->contacts = (camera->contacts | SENSE_OUT_OF_WATER) & ~SENSE_IN_WATER;
    }
    if (camera->as.camera.view != VIEW_STAYS)
    {
        if (D_800BFDA4.vx > 0)
        {
            D_800BFDA4.vx--;
        }
        else
        {
            D_800D4168.vx = camera->watched->position.vx;
            D_800D4168.vz = camera->watched->position.vz;
        }
        if (D_800BFDA4.vy > 0)
        {
            D_800BFDA4.vy--;
        }
        else
        {
            D_800D4168.vy = camera->watched->position.vy - camera->watched->height;
        }
    }
    D_801F44A0[0] = GAME->camera_speeds[2];
    D_801F44A0[1] = GAME->camera_speeds[2] / 2;
    D_801F4660[0] = GAME->camera_speeds[3];
    D_801F20A0.vx = 0;
    D_801F20A0.vy = GAME->camera_mode.height;
    D_801F20A0.vz = GAME->camera_mode.distance;
    if (camera->as.camera.view == VIEW_OTHER)
    {
        camera->watched = camera->other;
    }
    else
    {
        camera->watched = GAME->player;
    }
    switch (camera->as.camera.view)
    {
        case VIEW_SIDE:
            TARGET_ANGLES.vy = FOLLOW_ANGLES.vy = (D_800CCD34 + 1024) & 4095;
            func_80041F44((u8 *)camera);
            break;
        case VIEW_BEHIND:
#ifdef PLATFORM_PC
            if (pc_mouse_on)
            {
                /* the aiming camera (VIEW_EYES), behind the player */
                D_801F72F0[0] = GAME->camera_speeds[0];
                D_801F8600[0] = GAME->camera_speeds[1];
                FOLLOW_ANGLES.vy = TARGET_ANGLES.vy = D_800CCD34 & 4095;
                TARGET_ANGLES.vx = (FOLLOW_ANGLES.vx + 310) & 4095;
                FOLLOW_ANGLES.vz = TARGET_ANGLES.vz = 0;
                D_801F20A0.vy = -1000;
                break;
            }
#endif
            pitch = GAME->camera_mode.pitch;
            if (D_800BFDA4.vy == 0 && GAME->player->velocity.vy > 50)
            {
                GAME->camera_mode.pitch = pitch - (GAME->player->velocity.vy - 50) * 7000 / 4096;
            }
            func_80041F44((u8 *)camera);
            FOLLOW_ANGLES.vz = TARGET_ANGLES.vz = 0;
            GAME->camera_mode.pitch = pitch;
            break;
        case VIEW_LEFT:
            TARGET_ANGLES.vy = FOLLOW_ANGLES.vy = (D_800CCD34 - 341) & 4095;
            func_80041F44((u8 *)camera);
            break;
        case VIEW_AROUND:
            FOLLOW_ANGLES.vy = TARGET_ANGLES.vy = (FOLLOW_ANGLES.vy + 34) & 4095;
            func_80041F44((u8 *)camera);
            break;
        case VIEW_TURNED:
            TARGET_ANGLES.vy = FOLLOW_ANGLES.vy = (D_800CCD34 + ((s32 *)&D_801FB4F8)[1]) & 4095;
            TARGET_ANGLES.vz = FOLLOW_ANGLES.vz = ((s32 *)&D_801FB4F8)[2] & 4095;
            D_801F20A0.vz = ((s32 *)&D_801FB4F8)[3];
            FOLLOW_ANGLES.vx = ((s32 *)&D_801FB4F8)[0] & 4095;
            TARGET_ANGLES.vx = (FOLLOW_ANGLES.vx + 310) & 4095;
            break;
        case VIEW_EYES:
            if (GAME->mode != MODE_CLING && GAME->right_x == 0 && GAME->right_y == 0)
            {
                func_80096514();
            }
            FOLLOW_ANGLES.vz = TARGET_ANGLES.vz = 0;
            D_801F20A0.vy = -1000;
            break;
        case VIEW_SWIM:
#ifdef PLATFORM_PC
            if (pc_mouse_on)
            {
                /* the aiming camera (VIEW_EYES) here too */
                D_801F72F0[0] = GAME->camera_speeds[0];
                D_801F8600[0] = GAME->camera_speeds[1];
                FOLLOW_ANGLES.vy = TARGET_ANGLES.vy = D_800CCD34 & 4095;
                TARGET_ANGLES.vx = (FOLLOW_ANGLES.vx + 310) & 4095;
                FOLLOW_ANGLES.vz = TARGET_ANGLES.vz = 0;
                D_801F20A0.vy = -1000;
                break;
            }
#endif
            D_800D4168.vy = camera->watched->position.vy - (camera->watched->height >> 1);
            D_801F72F0[0] = GAME->camera_speeds[0];
            D_801F8600[0] = GAME->camera_speeds[1];
            FOLLOW_ANGLES.vx = TARGET_ANGLES.vx = (camera->watched->rotation.vx + GAME->camera_mode.pitch) & 4095;
            TARGET_ANGLES.vz = 0;
            FOLLOW_ANGLES.vy = TARGET_ANGLES.vy = D_800CCD34;
            FOLLOW_ANGLES.vz = TARGET_ANGLES.vz = camera->watched->rotation.vz;
            break;
        case VIEW_HELD:
            FOLLOW_ANGLES.vy = TARGET_ANGLES.vy = (FOLLOW_ANGLES.vy + 34) & 4095;
            camera->watched->rotation.vy = camera->as.camera.held_heading;
            camera->watched->aim_turn_y = 0;
            camera->watched->body_turn.vy = 0;
            func_80041F44((u8 *)camera);
            break;
        case VIEW_OTHER:
            if (camera->other != 0)
            {
                if (camera->other->dead != 0)
                {
                    if (camera->watched != GAME->player)
                    {
                        func_80060E0C();
                    }
                    return;
                }
                if (camera->other->as.watched.turn_part == 0)
                {
                    rate = 4096;
                }
                else
                {
                    rate = 4096 / camera->other->as.watched.turn_part;
                }
                func_80041EC0((s16 *)&GAME->view_rotation, (s16 *)&GAME->view_rotation, (s16 *)&camera->other->rotation,
                              rate);
                if (camera->other->as.watched.move_part == 0)
                {
                    rate = 4096;
                }
                else
                {
                    rate = 4096 / camera->other->as.watched.move_part;
                }
                func_80041DA0((s32 *)&GAME->view_position, (s32 *)&GAME->view_position, (s32 *)&camera->other->position,
                              rate, rate);
                camera->position.vx = camera->other->position.vx;
                camera->position.vy = camera->other->position.vy;
                camera->position.vz = camera->other->position.vz;
                D_801F20A0.vz = GAME->camera_mode.distance;
                return;
            }
            camera->watched = GAME->player;
            GAME->camera->as.camera.view = VIEW_BEHIND;
            return;
        case VIEW_HEAD:
            D_801F20A0.vy = 110;
            D_800D4168.vy -= 110;
            GAME->player->rotation.vx = 0;
            func_80041F44((u8 *)camera);
            break;
        case VIEW_STAYS_2:
        case VIEW_STAYS:
            func_80041F44((u8 *)camera);
            break;
    }
    func_80041E30((s16 *)&GAME->camera_distance, (s16 *)&GAME->camera_distance, (s32 *)&D_801F20A0, D_801F4660[0],
                  D_801F4660[0]);
    func_80041EC0((s16 *)&GAME->view_rotation, (s16 *)&GAME->view_rotation, (s16 *)&FOLLOW_ANGLES, D_801F72F0[0]);
    func_80041EC0((s16 *)&camera->rotation, (s16 *)&camera->rotation, (s16 *)&TARGET_ANGLES, D_801F8600[0]);
    RotMatrixYXZ(&camera->rotation, &turn);
    TransMatrix(&turn, &offset);
    ApplyMatrix(&turn, &GAME->camera_distance, &camera->velocity);
    camera->position.vx = D_800D4168.vx;
    camera->position.vy = D_800D4168.vy;
    camera->position.vz = D_800D4168.vz;
    func_8005B710(camera, camera->probe_mask, 0);
    if (GAME->camera_return_on != 0)
    {
        moved = 0;
        if (D_800CCD08 != 0)
        {
            D_800CCD80 = 0;
        }
        if (D_800CDFF8.vx != D_800D4168.vx || D_800CDFF8.vy != D_800D4168.vy || D_800CDFF8.vz != D_800D4168.vz ||
            D_800CDA76 != FOLLOW_ANGLES.vy)
        {
            moved = 1;
        }
        if (D_800CCD80 != 0 && D_800CCD84 == 0 && camera->wall_face == D_800CCD80 && !moved)
        {
            camera->position = camera->safe_position;
        }
        else
        {
            D_800CCD80 = D_800CCD84;
            D_800CCD84 = camera->wall_face;
        }
        D_800CDFF8 = D_800D4168;
        D_800CDA76 = FOLLOW_ANGLES.vy;
    }
    if (camera->position.vy <= camera->surface_height + 300 && camera->position.vy >= camera->surface_height - 1000)
    {
        D_801F44A0[0] = 2048;
        if (camera->position.vy > camera->surface_height)
        {
            camera->position.vy = camera->surface_height + 300;
        }
        else
        {
            camera->position.vy = camera->surface_height - 1250;
        }
    }
    func_80041DA0((s32 *)&GAME->view_position, (s32 *)&GAME->view_position, (s32 *)&camera->position, D_801F44A0[0],
                  D_801F44A0[1]);
    GAME->camera_above_water = 1;
    if (camera->position.vy > camera->surface_height)
    {
        GAME->camera_above_water = 0;
    }
    if (GAME->frames & 1)
    {
        GAME->view_position.vy += D_800CCCC8 * D_801F44A0[1] / 4096;
    }
    else
    {
        GAME->view_position.vy -= D_800CCCC8 * D_801F44A0[1] / 4096;
        D_800CCCC8 /= 2;
    }
}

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

extern u8 *D_800CCF98;
extern s32 D_800CDC08;
extern s32 D_800CDC24;
extern s32 D_800CDC28;
extern s32 D_800CDE04;
extern VECTOR D_801FC408;
extern s32 D_800CDE80;
extern s32 func_80059A3C(VECTOR *start, VECTOR *ray, s32 kind, s32 flags);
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
s32 pc_afloat(s32 anim)
{
    return anim == 0 || anim == 9 || anim == 0xD || anim == 0xE;
}

/* And those under it where the gun points where the view does. */
s32 pc_under(s32 anim)
{
    return anim == 1 || anim == 2 || anim == 7 || anim == 8 || anim == 16 || anim == 17;
}

/* The frame whose pose a shot leaves from under water, or 0 for the one shown: in a stroke the torso rocks, and this one
 * points where the view does. */
s32 pc_shot_frame(void)
{
    Pl *b = (Pl *)PAD->unk54;

    if (!pc_mouse_on || PAD->unk90 != 4 || !pc_under(b->unk298))
    {
        return 0;
    }
    return (func_8007B3E8((s32)b, 7) + 13) << 8;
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

    if (pc_mouse_deep && ((!pc_alternate() && ((HELD | D_800CDC08) & 0x5000)) || PAD->unk74 != 0))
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
    if (pc_swims != 0 && b->unk298 != 5)
    {
        to = view - 0x2CA; /* the body lies along the view: swims to where the player looks */
        func_80040780(&to, -0x78F, -0xC);
        body += func_80041D04(0, to - body, 0x400);
        b->unk23C = body & 0xFFF;
    }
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
        pc_mouse_on = pc_mouse_used = 1;
    }
    if (pc_swims != 0)
    {
        pc_mouse_on = 1; /* to where he looks, after a dive as well */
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

#ifdef PLATFORM_PC
/* Left and right for L2 and R2, and these for them if nothing else turns. */
static s32 pc_swap_sides(s32 held)
{
    if (pc_mouse_aim() && pc_mouse_used)
    {
        return (held & ~(PADLleft | PADLright)) | (held & PADLleft ? PADL2 : 0) | (held & PADLright ? PADR2 : 0);
    }
    return (held & ~(PADLleft | PADLright | PADL2 | PADR2)) | (held & PADLleft ? PADL2 : 0) |
           (held & PADLright ? PADR2 : 0) | (held & PADL2 ? PADLleft : 0) | (held & PADR2 ? PADLright : 0);
}

/* The turn of the body in which the sidesteps in the water and with the jetpack go (D_800CDDDC is positive to the left);
 * forwards or backwards as well with the alternate controls. */
static s32 pc_sidestep(void)
{
    s32 ahead = !pc_alternate() ? 0 : HELD & PADLup ? 512 : HELD & PADLdown ? -512 : 0;

    return -1024 + (D_800CDDDC > 0 ? ahead : -ahead);
}

/* Under water: up and down are forwards, which is cross, and backwards. Without the mouse they go on tipping the body, as
 * nothing else does. Cross with down still turns round. */
static s32 pc_swim_keys(s32 held, s32 last)
{
    if ((held & PADLdown) && (held & PADRdown) && !(last & PADRdown))
    {
        return held;
    }
    return (held & ~(PADLup | PADLdown)) | (held & PADLup ? PADRdown : 0);
}

/* func_80044194 with the alternate controls: it gets its own buttons for what the player means. */
static void pc_alternate_step(Pl *b)
{
    s32 held = HELD, last = D_800CDC08, given;
    s32 side;

    pc_legs = pc_swims = 0;
    if (!pc_alternate() || PAD->unk90 == 5 || PAD->unk58->unk394 == 4) /* hanging from an edge, or aiming */
    {
        func_80044194(b);
        return;
    }
    if (PAD->unk90 == 4)
    {
        if (pc_mouse_aim() && pc_mouse_used && !pc_afloat(b->unk298))
        {
            pc_swims = held & (PADLup | PADRdown) ? 1 : held & PADLdown ? -1 : 0;
            HELD = pc_swim_keys(held, last);
            D_800CDC08 = pc_swim_keys(last, last);
        }
    }
    else
    {
        HELD = pc_swap_sides(held);
        D_800CDC08 = pc_swap_sides(last);
    }
    if (PAD->unk90 <= 2 && !(pc_mouse_aim() && pc_mouse_used && (held & (PADL2 | PADR2))))
    {
        side = (HELD & PADR2 ? 1 : 0) - (HELD & PADL2 ? 1 : 0);
        HELD &= ~(PADL2 | PADR2);
        if (HELD & PADLup)
        {
            pc_legs = side * 512;
        }
        else if (HELD & PADLdown)
        {
            pc_legs = side * -512;
        }
        else if (side != 0)
        {
            pc_legs = side * 1024;
            HELD |= PADLup;
        }
    }
    given = HELD;
    func_80044194(b);
    HELD = held & ~(given & ~HELD); /* without the buttons it has used */
    D_800CDC08 = last;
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
#ifdef PLATFORM_PC
    pc_alternate_step(b);
#else
    func_80044194(b);
#endif
}

LevelNode *D_800CCD1C;
extern u8 *D_800CCF98;
extern s32 D_800CCCD8;
s32 D_800CCCDC;
extern s32 D_800CCCE4;
extern s32 D_800CCCF4;
s32 D_800CCCFC;
extern s32 D_800CCD00;
s32 D_800CCD04;
s32 D_800CCD10;
extern s32 D_800CCD14;
s32 D_800CCD18;
s32 D_800CCD20;
s32 D_800CCD24;
s32 D_800CCD38;
s32 D_800CCD44;
extern s32 D_800CCD4C;
s32 D_800CDA80;
extern s32 D_800CDC08;
extern s32 D_800CDC24;
extern s32 D_800CDC28;
extern s32 D_800CDC78;
s32 D_800CDC8C;
extern s16 D_800CDDDC;
extern s32 D_800CDE04;
extern s32 D_800CDE78;
extern s32 D_800CDE80;
extern s16 D_800CDEE8;
extern u8 D_801F4210[];
extern VECTOR D_801FC408;

#define BOTH_PADS  ((PadWord *)&D_800CDE80)[0].buttons /* the buttons held on either pad */
#define LAST_PADS  ((PadWord *)&D_800CDC08)[0].buttons /* those held in the frame before */
#define LAST_LEVEL ((LevelNode *)D_800CDE04)           /* the level the last ray hit */

#ifdef PLATFORM_PC
#define SIDESTEP_TURN pc_sidestep()
#define PC_BACKWARDS  188 /* how fast, as at the surface */
#else
#define SIDESTEP_TURN -1024
#endif

#define NO_PIT_FLOOR 0x0FFFFFFF /* D_800CDC78: the player is not in the air on the ride */

/* What the pad does to the player each frame, by the way to move (mode).  Left and right turn D_800CCD34, up and down give
   frame_step, the speed of the animation, from which func_80046828 makes the speed over the ground.  The view from the eyes
   (VIEW_EYES) takes the pad away from it.  Always gives 0. */
s32 func_80044194(PlayerEntity *entity)
{
    s32 result = 0;
    s32 turn, step;

    if (GAME->mode != MODE_RIDE && GAME->mode != MODE_SWIM)
    {
        func_8005B520(entity->rotation.vx, entity->rotation.vy, entity->rotation.vz, entity->probe_reach,
                      (s32)&entity->velocity);
    }
    if (!GAME->player_locked)
    {
        if (GAME->mode != MODE_CLING)
        {
            VECTOR start, ray = {0, 0, 0, 0};

            /* triangle: uses the face in front */
            if (GAME->mode != MODE_SWIM && !(LAST_PADS & PADRup) && BOTH_PADS & PADRup)
            {
                func_8005B520(entity->rotation.vx, D_800CCD38, entity->rotation.vz, entity->ray_radius + 30, (s32)&ray);
                start.vx = entity->position.vx;
                start.vy = entity->position.vy - 460;
                start.vz = entity->position.vz;
                D_800CCD18 = func_80059A3C(&start, &ray, RAY_WALL, 0);
                if (D_800CCD18)
                {
                    LevelFace *face =
                        (LevelFace *)func_80058A8C((s32)LAST_LEVEL, D_800CDC24, D_800CDC28, (Tri *)D_800CCD18);

                    D_800CCD1C = LAST_LEVEL;
                    D_800CCD20 = D_800CDC24;
                    D_800CCD24 = D_800CDC28;
                    if (face->ground >> 10 && (TaggedFaces *)func_80080D58(face->ground >> 10, face->tag & 0xFF, 0, 0))
                    {
                        func_80040750(7);
                    }
                }
                if (entity->companion && entity->animation != 7)
                {
                    func_8008FAAC();
                }
            }
            /* square: hits who is near */
            if ((D_800CCCD8 || GAME->mode == MODE_SWIM) && BOTH_PADS & PADRleft)
            {
                if (((GAME->mode == MODE_FOOT && entity->animation != 8) ||
                     (entity->animation == 8 && entity->animation_state == ANIMATION_ENDED)) &&
                    (PlayerEntity *)func_8005EFD4((Pl *)entity, (s32)GAME->active_entities, KIND_ENEMY, 490000))
                {
                    entity->contact_damage = 200;
                    func_80040720(8);
                    BOTH_PADS &= ~PADRleft;
                }
                if (((GAME->mode == MODE_SWIM && entity->animation != 12) ||
                     (entity->animation == 12 && entity->animation_state == ANIMATION_ENDED)) &&
                    (PlayerEntity *)func_8005EFD4((Pl *)entity, (s32)GAME->active_entities, KIND_ENEMY, 640000))
                {
                    entity->contact_damage = 200;
                    func_80040720(12);
                    BOTH_PADS &= ~PADRleft;
                }
            }
        }

        entity->gravity = 0;
        entity->root_height_fixed = 0;
        switch (GAME->mode)
        {
            case MODE_FOOT:
            case MODE_FOOT_2:
            case MODE_WADE:
                turn = 0;
                entity->damping.vx = 512;
                entity->damping.vy = 4096;
                entity->damping.vz = 512;
                if (GAME->frames > D_800CDE78 || entity->floor_face)
                {
                    D_800CDE78 = GAME->frames;
                    entity->gravity = 12;
                }
                D_800CCCDC = 0;
                if (GAME->camera->as.camera.view != VIEW_EYES)
                {
                    s32 fast, slow;

                    if (entity->companion)
                    {
                        fast = 90;
                        slow = 45;
                    }
                    else
                    {
                        fast = 70;
                        slow = 45;
                    }
#ifdef PLATFORM_PC
                    step = GAME->left_x;
                    if (step || pc_mouse_turn)
                    {
                        step = (step * 1806 >> 12) + pc_mouse_turn;
                        if (entity->probe_reach)
                        {
                            turn = -step;
                            func_80040780(&turn, -80, 80); /* no further than the keys lean */
#else
                    step = GAME->left_x;
                    if (step)
                    {
                        step = step * 1806 >> 12;
                        if (entity->probe_reach)
                        {
                            turn = -step;
#endif
                        }
                        if (entity->animation != 22)
                        {
                            D_800CCD34 = (D_800CCD34 + step) & 4095;
                        }
                        if (D_800CCCD8 && !D_800CCD44 && !entity->frame_step)
                        {
                            s32 animation = 23;

                            if (step > 0)
                            {
                                animation = 24;
                            }
                            func_80040750(animation);
                        }
                    }
                    if (BOTH_PADS & PADLleft)
                    {
                        step = entity->probe_reach ? slow / 10 : fast / 10;
                        if (LAST_PADS & PADLleft)
                        {
                            if (++entity->as.player.turn_frames > 10)
                            {
                                entity->as.player.turn_frames = 10;
                            }
                        }
                        else
                        {
                            entity->as.player.turn_frames = 1;
                        }
                        step *= entity->as.player.turn_frames;
                        if (entity->animation != 22)
                        {
                            D_800CCD34 = (D_800CCD34 - step) & 4095;
                        }
                        if (D_800CCCD8 && !D_800CCD44 && !entity->frame_step)
                        {
                            func_80040750(23);
                        }
                        if (entity->probe_reach)
                        {
                            if (D_800CCCDC)
                            {
                                turn = entity->as.player.turn_frames * 4;
                            }
                            else
                            {
                                turn = entity->as.player.turn_frames * 8;
                            }
                        }
                    }
                    else if (BOTH_PADS & PADLright)
                    {
                        step = entity->probe_reach ? slow / 10 : fast / 10;
                        if (LAST_PADS & PADLright)
                        {
                            if (++entity->as.player.turn_frames > 10)
                            {
                                entity->as.player.turn_frames = 10;
                            }
                        }
                        else
                        {
                            entity->as.player.turn_frames = 1;
                        }
                        step *= entity->as.player.turn_frames;
                        if (entity->animation != 22)
                        {
                            D_800CCD34 = (D_800CCD34 + step) & 4095;
                        }
                        if (D_800CCCD8 && !D_800CCD44 && !entity->frame_step)
                        {
                            func_80040750(24);
                        }
                        if (entity->probe_reach)
                        {
                            if (D_800CCCDC)
                            {
                                turn = -(entity->as.player.turn_frames * 4);
                            }
                            else
                            {
                                turn = -(entity->as.player.turn_frames * 8);
                            }
                        }
                    }
                    if (BOTH_PADS & PADR1)
                    {
                        D_800CCCDC = 1;
                    }
                    if (GAME->left_y > 40 && GAME->left_y < 120)
                    {
                        D_800CCCDC = 1;
                    }
                    if (!(BOTH_PADS & PADL1) && entity->contact_flags & TOUCH_GROUND && !D_800CCD08 && !D_800CCCF4)
                    {
                        if (BOTH_PADS & PADL2)
                        {
                            func_80040720(D_800CCCDC ? 26 : 28);
                        }
                        else if (BOTH_PADS & PADR2)
                        {
                            func_80040720(D_800CCCDC ? 27 : 29);
                        }
                    }
                }
                entity->rotation.vz = func_80041810(entity->rotation.vz, turn, 4096) * 2000 / 4096;
                entity->rotation.vx = 0;
                entity->middle.vy = 0;
                if (entity->as.player.jump_frames > 0)
                {
                    entity->as.player.jump_frames--;
                }
                if (entity->contact_flags & TOUCH_GROUND && MAGNITUDE((*(VECTOR *)D_801F4210).vy) > 2048 &&
                    (!entity->companion ||
                     (NULLSAFE(LevelFace *, (LevelFace *)func_800589CC(entity, TOUCHED_FLOOR))->ground & GROUND_KIND) != 4))
                {
                    entity->as.player.jump_frames = 4;
                }
                if (!(entity->contact_flags & TOUCH_GROUND))
                {
                    D_800CCD14 = 1;
                }
                else
                {
                    D_800BFDA4.vy = 0;
                }
                /* cross: jumps, higher with a running start; pressed again in the air it opens the ride */
                if (BOTH_PADS & PADRdown)
                {
                    if (entity->as.player.jump_frames > 0 && entity->as.player.jump_speed == 0)
                    {
                        if (!(LAST_PADS & PADRdown))
                        {
                            if (entity->companion)
                            {
                                if (D_800BFDA4.vy == 0 && entity->vehicle == 0)
                                {
                                    D_800BFDA4.vy = 36;
                                }
                                entity->as.player.jump_speed = -75;
                            }
                            else
                            {
                                if (D_800BFDA4.vy == 0 && entity->vehicle == 0)
                                {
                                    D_800BFDA4.vy = 25;
                                }
                                entity->as.player.jump_speed = -60;
                            }
                            entity->as.player.animation_frames = 0;
                            if (!D_800CCCF4 && entity->frame_step > 0)
                            {
                                func_80040720(17);
                            }
                            else
                            {
                                func_80040720(20);
                            }
                        }
                    }
                    else
                    {
                        if (entity->as.player.animation_frames == 3)
                        {
                            if (entity->companion)
                            {
                                entity->as.player.jump_speed -= 45;
                            }
                            else
                            {
                                entity->as.player.jump_speed -= 30;
                            }
                        }
                        if (!(LAST_PADS & PADRdown))
                        {
                            D_800CCD04 = 1;
                        }
                    }
                }
                else
                {
                    D_800CCD04 = 0;
                }
                if (GAME->camera->as.camera.view != VIEW_EYES)
                {
                    if (D_800CCCF4)
                    {
                        if (MAGNITUDE(D_800CCCFC - entity->frame_step) < 4096 || GAME->flying_allowed)
                        {
                            if (BOTH_PADS & PADLup || GAME->left_y > 40)
                            {
                                entity->frame_step += 85;
                            }
                            else if (BOTH_PADS & PADLdown || GAME->left_y < -40)
                            {
                                entity->frame_step -= 85;
                            }
                            else
                            {
                                entity->frame_step = 0;
                            }
                        }
                    }
                    else
                    {
                        if (BOTH_PADS & PADLup)
                        {
                            entity->frame_step += 85;
                        }
                        else if (BOTH_PADS & PADLdown)
                        {
                            entity->frame_step -= 85;
                        }
                        else
                        {
                            entity->frame_step = 0;
                        }
                        if (MAGNITUDE(GAME->left_y) > 40)
                        {
                            entity->frame_step = GAME->left_y * 1152000 / 524288 << D_800CCCDC;
                        }
                    }
                }
                switch (GAME->edge_stopping)
                {
                    case EDGES_NEVER_STOP:
                        D_800CDC8C = 0;
                        break;
                    case EDGES_STOP_WALKING:
                        if (entity->animation != 3)
                        {
                            D_800CDC8C = 0;
                        }
                        break;
                    case EDGES_STOP:
                        break;
                }
                if (D_800CDC8C && !D_800CCCF4 && entity->animation == 17 && !GAME->fall_forgiven &&
                    !GAME->edge_return_off)
                {
                    if (entity->frame_step > 0)
                    {
                        if (func_800409AC((u8 *)entity))
                        {
                            func_80040720(2);
                        }
                        if (entity->animation == 2 && entity->last_animation_set == 0 &&
                            entity->frame >> 8 < func_8007B40C((Pl *)entity, 2) - 5)
                        {
                            entity->frame_step = 0;
                        }
                    }
                    else
                    {
                        if (entity->frame_step == 0)
                        {
                            func_800409AC((u8 *)entity);
                        }
                        if (entity->animation == 2 && entity->last_animation_set == 0)
                        {
                            func_800406F4();
                        }
                    }
                    if (entity->floor_entity)
                    {
                        D_800CDC8C = 0;
                    }
                }
                else
                {
                    D_800CDC8C = 0;
                    if (entity->floor_face && !entity->floor_entity)
                    {
                        D_800CDC8C = 1;
                    }
                }
                if (GAME->camera->as.camera.view != VIEW_EYES && (BOTH_PADS & PADLdown || GAME->left_y < -40) &&
                    BOTH_PADS & PADRdown && !(LAST_PADS & PADRdown) && entity->animation != 32 && !D_800CCCF4)
                {
                    if (entity->companion)
                    {
                        if (func_80040678(32))
                        {
                            entity->height = 800;
                            func_8006371C(entity->companion, EVENT_TOUCHED, (s32)entity);
                            entity->companion = 0;
                        }
                    }
                    else
                    {
                        func_80040720(32);
                    }
                }
                if (entity->position.vy - entity->bound_y < -250 && !D_800CCD08 && !D_800CCCF4 &&
                    entity->animation != 32 && !D_800CCCE4 && ++D_800CCD10 > 4)
                {
                    func_80040720(21);
                    D_800CCCF4 = 1;
                    D_800CCD10 = 0;
                }
                break;

            case MODE_SWIM:
                entity->damping.vx = entity->damping.vy = entity->damping.vz = 2560;
                entity->rotation.vz = 0;
                D_800CCD00 = entity->position.vy;
                if (GAME->camera->as.camera.view != VIEW_EYES)
                {
                    if (!(LAST_PADS & PADRup) && BOTH_PADS & PADRup)
                    {
                        VECTOR start, ray = {0, 0, 0, 0};

                        if (entity->animation == 0 || entity->animation == 9)
                        {
                            func_8005B520(entity->rotation.vx, entity->rotation.vy, entity->rotation.vz,
                                          entity->ray_radius + 100, (s32)&ray);
                        }
                        else
                        {
                            func_8005B520(entity->rotation.vx + 1024, entity->rotation.vy, entity->rotation.vz,
                                          entity->ray_radius + 100, (s32)&ray);
                        }
                        start.vx = entity->position.vx;
                        start.vy = entity->position.vy;
                        start.vz = entity->position.vz;
                        D_800CCD18 = func_80059A3C(&start, &ray, RAY_WALL, 0);
                        if (D_800CCD18)
                        {
                            LevelFace *face =
                                (LevelFace *)func_80058A8C((s32)LAST_LEVEL, D_800CDC24, D_800CDC28, (Tri *)D_800CCD18);

                            D_800CCD1C = LAST_LEVEL;
                            D_800CCD20 = D_800CDC24;
                            D_800CCD24 = D_800CDC28;
                            if (face->ground >> 10 &&
                                (TaggedFaces *)func_80080D58(face->ground >> 10, face->tag & 0xFF, 0, 0))
                            {
                                func_80040750(10);
                            }
                        }
                    }
                    step = GAME->left_x / 3;
#ifdef PLATFORM_PC
                    step += pc_mouse_turn;
#endif
                    if (step)
                    {
                        D_800CCD34 = (D_800CCD34 + step) & 4095;
                    }
                    if (GAME->camera->as.camera.view != VIEW_EYES)
                    {
                        if (BOTH_PADS & PADLleft)
                        {
                            D_800CCD34 = (D_800CCD34 - 40) & 4095;
                        }
                        if (BOTH_PADS & PADLright)
                        {
                            D_800CCD34 = (D_800CCD34 + 40) & 4095;
                        }
                    }
                }
                entity->middle.vy = entity->height / 2;
                if (entity->animation == 9 || entity->animation == 0 || entity->animation == 13 ||
                    entity->animation == 14)
                {
                    func_8006371C(entity, EVENT_AT_SURFACE, 0);
                    entity->middle.vy = 0;
                    entity->gravity = 0;
                    if (GAME->camera->as.camera.view != VIEW_EYES)
                    {
                        if (BOTH_PADS & PADRup)
                        {
                            entity->animation_state = ANIMATION_RUNS;
                        }
                        if (entity->surface_height + 400 < entity->position.vy)
                        {
                            if (BOTH_PADS & PADL2)
                            {
                                if (entity->animation != 13)
                                {
                                    if (!(LAST_PADS & PADL2))
                                    {
                                        func_80078204((Pl *)entity, AMFX, 41);
                                        D_800CDDDC = 100;
                                    }
                                    else
                                    {
                                        D_800CDDDC = 40;
                                    }
                                    func_80040720(13);
                                }
                            }
                            else if (BOTH_PADS & PADR2)
                            {
                                if (entity->animation != 14)
                                {
                                    if (!(LAST_PADS & PADR2))
                                    {
                                        func_80078204((Pl *)entity, AMFX, 41);
                                        D_800CDDDC = -100;
                                    }
                                    else
                                    {
                                        D_800CDDDC = -40;
                                    }
                                    func_80040720(14);
                                }
                            }
                        }
                        if ((BOTH_PADS & (PADLup | PADRdown) && GAME->camera->as.camera.view != VIEW_EYES) ||
                            GAME->left_y > 80)
                        {
                            LevelFace *face;

                            if (entity->contact_flags & (TOUCH_WALL_LEFT | TOUCH_WALL_RIGHT | TOUCH_WALL_BEHIND) ||
                                entity->wall_face)
                            {
                                VECTOR start = {0, 0, 0, 0}, ray = {0, 400, 0, 0};

                                /* both branches are the same */
                                if (entity->animation == 0)
                                {
                                    func_8005B520(0, entity->rotation.vy, 0, entity->ray_radius + 100, (s32)&start);
                                }
                                else
                                {
                                    func_8005B520(0, entity->rotation.vy, 0, entity->ray_radius + 100, (s32)&start);
                                }
                                start.vx = entity->position.vx + start.vx;
                                start.vy = entity->surface_height - 300;
                                start.vz = entity->position.vz + start.vz;
                                face = (LevelFace *)func_80059A3C(&start, &ray, RAY_FLOOR, 0); /* still its number */
                                if (face)
                                {
                                    face = (LevelFace *)func_80058A8C((s32)LAST_LEVEL, D_800CDC24, D_800CDC28,
                                                                      (Tri *)(s32)face);
                                    if (face->normal_y < 2900)
                                    {
                                        face = 0;
                                    }
                                }
                            }
                            else
                            {
                                face = 0;
                            }
                            if (face)
                            {
                                s32 top, above;

                                entity->rotation.vx = 0;
                                top = (face->y0 + face->y1 + face->y2) / 3;
                                above = ((LevelNode *)D_800CCF98)->offset.vy - 750;
                                entity->position.vy = top - above;
                                entity->frame_step = 256;
                                entity->probe_reach = 256;
                                entity->as.player.jump_speed = 0;
                                entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                                GAME->mode = MODE_CLING;
                                func_80078204((Pl *)entity, AMFX, 40);
                                func_80099DF8();
                                return result;
                            }
                            entity->frame_step += 8;
                        }
                        else if (BOTH_PADS & PADLdown && GAME->camera->as.camera.view != VIEW_EYES)
                        {
                            entity->frame_step -= 8;
                        }
                        else
                        {
                            entity->frame_step /= 2;
                        }
                        if (GAME->left_y)
                        {
                            entity->frame_step = GAME->left_y;
                        }
                        func_80040780(&entity->frame_step, -188, 188);
                        if ((BOTH_PADS & (PADRdown | PADL2 | PADR2)) == PADRdown &&
                            (entity->animation != 0 || entity->animation_state == ANIMATION_RUNS))
                        {
                            entity->rotation.vx -= 204;
                            entity->frame_step += 128;
                        }
                        else
                        {
                            s32 pitch = entity->rotation.vx;

                            if (MAGNITUDE(pitch) > 45)
                            {
                                entity->rotation.vx = func_80041810(pitch, 0, 4096) >= 0 ? pitch - 45 : pitch + 45;
                            }
                            else
                            {
                                entity->rotation.vx = 0;
                            }
                        }
                    }
                    else
                    {
                        entity->frame_step /= 2;
                    }
                    entity->rotation.vx &= 4095;
                    func_8005B520(0, entity->rotation.vy, entity->rotation.vz, entity->probe_reach,
                                  (s32)&entity->velocity);
                }
                else
                {
                    func_8006371C(entity, EVENT_UNDER_WATER, 0);
                    if (entity->rotation.vx == 0)
                    {
                        entity->rotation.vx = 4084;
                    }
                    if (GAME->camera->as.camera.view != VIEW_EYES)
                    {
                        if (entity->surface_height + 400 < entity->position.vy)
                        {
                            if (BOTH_PADS & PADL2)
                            {
                                if (entity->animation != 16)
                                {
                                    if (!(LAST_PADS & PADL2))
                                    {
                                        func_80078204((Pl *)entity, AMFX, 41);
                                        D_800CDDDC = 110;
                                    }
                                    else
                                    {
                                        D_800CDDDC = 40;
                                    }
                                    func_80040720(16);
                                }
                            }
                            else if (BOTH_PADS & PADR2)
                            {
                                if (entity->animation != 17)
                                {
                                    if (!(LAST_PADS & PADR2))
                                    {
                                        func_80078204((Pl *)entity, AMFX, 41);
                                        D_800CDDDC = -110;
                                    }
                                    else
                                    {
                                        D_800CDDDC = -40;
                                    }
                                    func_80040720(17);
                                }
                            }
                        }
                        if (!(BOTH_PADS & PADLdown) || GAME->left_y < -40)
                        {
                            D_800CDA80 = 3;
                        }
                        else if (D_800CDA80)
                        {
                            D_800CDA80--;
                        }
                        if (((D_800CDA80 && BOTH_PADS & PADLdown) || GAME->left_y < -40) && BOTH_PADS & PADRdown &&
                            !(LAST_PADS & PADRdown) && entity->animation != 5)
                        {
                            func_80040720(5);
                        }
                        if (entity->animation != 5)
                        {
                            if (BOTH_PADS & PADLup)
                            {
                                entity->rotation.vx -= 56;
                                if (entity->rotation.vx < 2161)
                                {
                                    entity->rotation.vx = 2161;
                                }
                            }
                            else if (BOTH_PADS & PADLdown)
                            {
                                entity->rotation.vx += 34;
                                if (entity->rotation.vx > 4084)
                                {
                                    entity->rotation.vx = 4084;
                                }
                            }
                        }
#ifdef PLATFORM_PC
                        if (pc_swims < 0 && !(BOTH_PADS & PADR1))
                        {
                            entity->frame_step -= 8;
                            if (entity->frame_step < -PC_BACKWARDS)
                            {
                                entity->frame_step = -PC_BACKWARDS;
                            }
                        }
                        else
#endif
                        if (BOTH_PADS & PADRdown)
                        {
                            if (BOTH_PADS & PADR1)
                            {
                                entity->frame_step = entity->frame_step * 2025 / 4096;
                            }
                            else
                            {
                                entity->frame_step += 8;
                            }
                            D_800CCCDC = 0;
                        }
                        else
                        {
                            if (BOTH_PADS & PADR1)
                            {
                                entity->frame_step = entity->frame_step * 2025 / 4096;
                            }
                            else
                            {
                                entity->frame_step = entity->frame_step * 4050 / 4096;
                            }
                            D_800CCCDC = 1;
                            if (entity->surface_height + 800 > entity->position.vy)
                            {
                                if (entity->rotation.vx > 2730)
                                {
                                    entity->rotation.vx += 11;
                                }
                                entity->gravity = -2;
                            }
                        }
                        if (GAME->left_y > 0)
                        {
                            entity->rotation.vx -= GAME->left_y * 48 / 128;
                            if (entity->rotation.vx < 2161)
                            {
                                entity->rotation.vx = 2161;
                            }
                        }
                        else
                        {
                            entity->rotation.vx -= GAME->left_y * 48 / 128;
                            if (entity->rotation.vx > 4084)
                            {
                                entity->rotation.vx = 4084;
                            }
                        }
                    }
                    else
                    {
                        entity->frame_step /= 2;
                    }
                    entity->gravity = 0;
                    entity->rotation.vx &= 4095;
                    func_8005B520((entity->rotation.vx + 1024) & 4095, entity->rotation.vy, entity->rotation.vz,
                                  entity->probe_reach, (s32)&entity->velocity);
                }
                break;

            case MODE_CLING:
                entity->damping.vx = 512;
                entity->damping.vy = 4096;
                entity->damping.vz = 512;
                entity->rotation.vz = 0;
                entity->rotation.vx = 0;
                entity->middle.vy = 0;
                entity->root_height_fixed = 1;
                if (GAME->camera->as.camera.view != VIEW_EYES)
                {
                    if (GAME->left_y > 100 || (BOTH_PADS & (PADLup | PADLright | PADLleft)) == PADLup ||
                        (BOTH_PADS & PADRdown && !(LAST_PADS & PADRdown)))
                    {
                        func_80099DF8();
                        func_80040720(34);
                        entity->probe_reach = 0;
                        entity->frame_step = 0;
                        entity->as.player.jump_speed = 0;
                        entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                    }
                    if (entity->animation == 33 && entity->animation_state == ANIMATION_RUNS)
                    {
                        if ((GAME->left_x < 0 || BOTH_PADS & (PADLleft | PADL2)) && D_800CCD4C != 35)
                        {
                            D_800CCD4C = -1;
                            func_80040750(35);
                        }
                        if ((GAME->left_x > 0 || BOTH_PADS & (PADLright | PADR2)) && D_800CCD4C != 36)
                        {
                            D_800CCD4C = -1;
                            func_80040750(36);
                        }
                    }
                    if (GAME->left_y < -100 || (BOTH_PADS & (PADLleft | PADLdown | PADLright)) == PADLdown ||
                        (entity->bound_y - entity->position.vy < 100 && entity->animation != 34))
                    {
                        GAME->mode = MODE_FOOT;
                        entity->as.player.animation_frames = 0;
                        func_80040750(20);
                        entity->frame_step = 0;
                        entity->as.player.jump_speed = 0;
                        entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                        func_8005B520(0, entity->rotation.vy, 0, -200, (s32)&entity->velocity);
                    }
                }
                break;

            case MODE_RIDE:
            {
                s32 speed = entity->velocity.vx * entity->velocity.vx + entity->velocity.vz * entity->velocity.vz;
                s32 slowed = 0, left, right, pitch, direction;

                entity->damping.vx = entity->damping.vy = entity->damping.vz = 3800;
                if (!D_800CCD08)
                {
                    D_800CDC78 = entity->position.vy;
                }
                left = right = 0;
                step = GAME->left_x / 3;
#ifdef PLATFORM_PC
                step += pc_mouse_turn;
#endif
                if (step)
                {
                    D_800CCD34 = (D_800CCD34 + step) & 4095;
                }
                if (GAME->camera->as.camera.view != VIEW_EYES)
                {
                    if (BOTH_PADS & PADLleft)
                    {
                        D_800CCD34 = (D_800CCD34 - 40) & 4095;
                    }
                    if (BOTH_PADS & PADLright)
                    {
                        D_800CCD34 = (D_800CCD34 + 40) & 4095;
                    }
                    if (BOTH_PADS & PADLup)
                    {
                        D_801FC408.vx -= 91;
                        if (D_801FC408.vx < 432)
                        {
                            D_801FC408.vx = 432;
                        }
                        if (speed < 3600)
                        {
                            func_8005B520(0, entity->rotation.vy, 0, 8, (s32)&entity->velocity);
                        }
                        right = left = 7;
                    }
                    else if (BOTH_PADS & PADLdown)
                    {
                        D_801FC408.vx += 91;
                        if (D_801FC408.vx > 3072)
                        {
                            D_801FC408.vx = 3072;
                        }
                        if (speed < 3600)
                        {
                            func_8005B520(2048, entity->rotation.vy, 0, 8, (s32)&entity->velocity);
                        }
                        right = left = 7;
                    }
                    else if (BOTH_PADS & PADR1 || D_801FC408.vx < 1024)
                    {
                        D_801FC408.vx -= func_80041810(D_801FC408.vx, 1024, 4096) / 6;
                    }
                    else if (!(BOTH_PADS & PADRdown))
                    {
                        D_801FC408.vx -= func_80041810(D_801FC408.vx, 2048, 4096) / 8;
                    }
                    if (GAME->left_y)
                    {
                        D_801FC408.vx = (2048 - GAME->left_y * 8) & 4095;
                    }
                    if (D_800CDEE8 == 0)
                    {
                        if (BOTH_PADS & PADL2)
                        {
                            D_800CDDDC = 130;
                            D_800CDEE8 = 23;
                            slowed = 11;
                        }
                        else if (BOTH_PADS & PADR2)
                        {
                            D_800CDDDC = -130;
                            D_800CDEE8 = -23;
                            slowed = 11;
                        }
                    }
                    else
                    {
                        if (D_800CDEE8 == 1 && !(BOTH_PADS & PADL2))
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        if (D_800CDEE8 == -1 && !(BOTH_PADS & PADR2))
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        if (D_800CDEE8 < 0 && (BOTH_PADS & (PADL2 | PADR2)) == PADL2)
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        if (D_800CDEE8 > 0 && (BOTH_PADS & (PADL2 | PADR2)) == PADR2)
                        {
                            D_800CDDDC = 0;
                            D_800CDEE8 = 0;
                        }
                        slowed = 11;
                        if (D_800CDEE8 < 0)
                        {
                            entity->velocity.vx = entity->velocity.vz = 0;
                            func_8005B520(0, (entity->rotation.vy + SIDESTEP_TURN) & 4095, entity->rotation.vz, D_800CDDDC,
                                          (s32)&entity->velocity);
                            D_800CDDDC = -65 - (-D_800CDDDC - 65) * 3850 / 4096;
                            if (D_800CDEE8 < -1)
                            {
                                D_800CDEE8++;
                            }
                            left = 9;
                            right = 6;
                        }
                        else if (D_800CDEE8 > 0)
                        {
                            entity->velocity.vx = entity->velocity.vz = 0;
                            func_8005B520(0, (entity->rotation.vy + SIDESTEP_TURN) & 4095, entity->rotation.vz, D_800CDDDC,
                                          (s32)&entity->velocity);
                            D_800CDDDC = (D_800CDDDC - 65) * 3850 / 4096 + 65;
                            if (D_800CDEE8 > 1)
                            {
                                D_800CDEE8--;
                            }
                            left = 6;
                            right = 9;
                        }
                    }
                    if (BOTH_PADS & (PADL1 | PADR1))
                    {
                        entity->as.player.turn_frames--;
                        if (entity->gravity > 0)
                        {
                            entity->gravity--;
                        }
                        if (D_800CDDDC == 0 && !(BOTH_PADS & PADRdown))
                        {
                            entity->velocity.vx = entity->velocity.vz = 0;
                        }
                        if (BOTH_PADS & PADRdown && speed < 4900 && entity->velocity.vy >= -69)
                        {
                            if (left + right == 0)
                            {
                                left = right = 15;
                            }
                            if (BOTH_PADS & PADLdown)
                            {
                                func_8005B520(2048, entity->rotation.vy, entity->rotation.vz, 15,
                                              (s32)&entity->velocity);
                            }
                            else
                            {
                                func_8005B520(2048, entity->rotation.vy, entity->rotation.vz, -15,
                                              (s32)&entity->velocity);
                            }
                        }
                        else
                        {
                            entity->velocity.vy = entity->velocity.vy * 3600 / 4096;
                            if (left + right == 0)
                            {
                                left = right = 7;
                            }
                        }
                        if (BOTH_PADS & PADRdown)
                        {
                            pitch = 0;
                        }
                        else
                        {
                            pitch = (D_801FC408.vx - 1536) * 2000 / 4096 & 4095;
                        }
                    }
                    else
                    {
                        if (BOTH_PADS & PADRdown)
                        {
                            entity->gravity = 0;
                            if (D_801FC408.vx < 1024 && entity->velocity.vy > 0)
                            {
                                entity->velocity.vy /= 2;
                            }
                            if (entity->velocity.vy >= -70 && speed < 3600)
                            {
                                func_8005B520((D_801FC408.vx + 1024) & 4095, entity->rotation.vy, entity->rotation.vz,
                                              -20, (s32)&entity->velocity);
                                if (entity->velocity.vy < -70)
                                {
                                    entity->velocity.vy = -70;
                                }
                            }
                            if (left + right == 0)
                            {
                                left = right = 10;
                            }
                        }
                        else
                        {
                            entity->gravity = 11 - slowed;
                        }
                        pitch = (D_801FC408.vx - 2048) * 1000 / 4096 & 4095;
                    }
                    entity->rotation.vx =
                        (entity->rotation.vx - func_80041810(entity->rotation.vx, pitch, 4096) / 3) & 4095;
                    entity->rotation.vz = 0;
                    direction = (func_80041C48(entity->velocity.vx, entity->velocity.vz) - entity->rotation.vy) & 4095;
                    if (speed > 1600 || MAGNITUDE(entity->velocity.vy) > 30)
                    {
                        if (entity->velocity.vy * entity->velocity.vy < speed)
                        {
                            if (direction > 512 && direction < 1536)
                            {
                                func_80040720(12);
                            }
                            else if (direction > 1536 && direction < 2560)
                            {
                                if (entity->animation_state == ANIMATION_RUNS)
                                {
                                    func_80040720(5);
                                }
                            }
                            else if (direction > 2560 && direction < 3584)
                            {
                                func_80040720(11);
                            }
                            else if (entity->animation_state == ANIMATION_RUNS)
                            {
                                func_80040720(6);
                            }
                        }
                        else if (entity->velocity.vy > 0)
                        {
                            if (entity->animation_state == ANIMATION_RUNS)
                            {
                                func_80040720(4);
                            }
                            if (left + right == 0)
                            {
                                left = right = 3;
                            }
                        }
                        else if (entity->animation_state == ANIMATION_RUNS)
                        {
                            func_80040720(3);
                        }
                    }
                    else if (entity->animation_state == ANIMATION_RUNS)
                    {
                        func_80040720(0);
                    }
                    if (entity->vehicle)
                    {
                        if (left > 0)
                        {
                            entity->vehicle->as.vehicle.left_thrust =
                                func_80041D04(entity->vehicle->as.vehicle.left_thrust, left, 2000);
                        }
                        if (right > 0)
                        {
                            entity->vehicle->as.vehicle.right_thrust =
                                func_80041D04(entity->vehicle->as.vehicle.right_thrust, right, 2000);
                        }
                    }
                    if (entity->vehicle == 0 || entity->contact_flags & TOUCH_GROUND)
                    {
                        D_800CDC78 = NO_PIT_FLOOR;
                        entity->as.player.turn_frames = 0;
                        func_800406F4();
                        GAME->mode = MODE_FOOT;
                    }
                }
                else
                {
                    entity->as.player.turn_frames--;
                    if (entity->gravity > 0)
                    {
                        entity->gravity--;
                    }
                    entity->velocity.vy = entity->velocity.vy * 3600 / 4096;
                    entity->vehicle->as.vehicle.left_thrust =
                        func_80041D04(entity->vehicle->as.vehicle.left_thrust, 5, 2000);
                    entity->vehicle->as.vehicle.right_thrust =
                        func_80041D04(entity->vehicle->as.vehicle.right_thrust, 5, 2000);
                }
                break;
            }
        }
    }
    return result;
}

LevelNode *D_800CCD1C;
extern u8 *D_800CCF98;
extern s32 D_800CCCD0;
extern s32 D_800CCCD4;
extern s32 D_800CCCD8;
s32 D_800CCCDC;
extern s32 D_800CCCE0;
extern s32 D_800CCCE4;
extern s32 D_800CCCF4;
s32 D_800CCCF8;
s32 D_800CCCFC;
extern s32 D_800CCD00;
s32 D_800CCD04;
s32 D_800CCD10;
extern s32 D_800CCD14;
s32 D_800CCD18;
s32 D_800CCD20;
s32 D_800CCD24;
s32 D_800CCD28;
s32 D_800CCD2C;
extern s32 D_800CCD30;
s32 D_800CCD38;
s32 D_800CCD3C;
s32 D_800CCD40;
s32 D_800CCD44;
extern s32 D_800CCD48;
s32 D_800CCD98; /* frames the wall climbed on may be missing */
s32 D_800CDA84;
extern s32 D_800CDC08;
extern s32 D_800CDC24;
extern s32 D_800CDC28;
s32 D_800CDC8C;
extern s16 D_800CDD40;
extern s16 D_800CDDDC;
extern s32 D_800CDE04;
extern s32 D_800CDE80;
extern u8 D_801F4210[];
extern s32 func_800513F0();
extern void func_80060B78(s32 pitch, s32 heading, s32 height, s32 unused, s32 distance);
extern void func_80060CE8(s32 view, s32 rotation, s32 place, s32 look_at);
extern s32 func_80087A90(s32 index, s32 scale);

#define FOOTSTEP(kind)                                                                                                 \
    {                                                                                                                  \
        s32 bank = func_8007798C();                                                                                    \
                                                                                                                       \
        func_80078260(0, bank, func_8004D378((u8 *)entity) | (kind));                                                  \
    }

/* The player's animation each frame: where the body turns, the second animation (hit, shooting), then what the current one does:
   its speed over the ground, its sounds, and which one comes after it.  The numbers of the animations are those of the set of the
   way to move (mode).  At the end the head and body turn towards where the player looks. */
s32 func_80046828(PlayerEntity *entity)
{
    s32 last, turn;

    func_80040780(&entity->frame_step, -GAME->frame_step_limit, GAME->frame_step_limit);
#ifdef PLATFORM_PC
    if (entity->animation != 32)
    {
        pc_legs_now = func_80041810(entity->rotation.vy, D_800CCD34, 4096);
    }
#endif
    D_800CCCF4 = 0;
    switch (GAME->mode)
    {
        case MODE_SWIM:
            if (entity->extra_set_played == 1 || GAME->player_locked)
            {
                entity->aim_joint = 0;
                entity->body_joint = 0;
                D_800CCD38 = D_800CCD34;
            }
            else
            {
                if (GAME->camera->as.camera.view != VIEW_EYES)
                {
                    entity->body_joint = 0;
                    entity->aim_joint = 0;
#ifdef PLATFORM_PC
                    if (pc_mouse_on && (pc_afloat(entity->animation) || pc_under(entity->animation)))
                    {
                        entity->aim_joint = 19;
                    }
#endif
                }
                else
                {
                    entity->aim_joint = 19;
                    entity->frame_step = 0;
                    if (entity->animation_state == ANIMATION_RUNS)
                    {
                        entity->body_joint = 15;
                    }
                }
                D_800CCD40 = 0;
                D_800CCD44 = 0;
                turn = func_80041810(D_800CCD34, entity->rotation.vy, 4096);
                entity->rotation.vy = (entity->rotation.vy + turn / 3) & 4095;
            }
            turn = func_80041810(D_800CCD34, D_800CCD38, 4096);
            if (turn)
            {
                D_800CCD38 = (D_800CCD38 + turn) & 4095;
            }
            else
            {
                D_800CCD38 = D_800CCD34;
            }
            break;

        case MODE_FOOT:
        case MODE_FOOT_2:
        case MODE_WADE:
        case MODE_CLING:
            if (entity->extra_set_played == 1 || GAME->player_locked)
            {
                D_800CCD38 = D_800CCD34;
            }
            else
            {
                switch (entity->animation)
                {
                    case 23:
                    case 24:
                        entity->aim_joint = 19;
                        entity->body_joint = 15;
                        if (D_800CCD40 > 30 || MAGNITUDE(func_80041810(D_800CCD34, entity->rotation.vy, 4096)) > 341)
                        {
                            if (!D_800CCD44)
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
                    case 32:
                        D_800CCD40 = 0;
                        D_800CCD44 = 0;
#ifdef PLATFORM_PC
                        if (pc_alternate())
                        {
                            D_800CCD34 = (entity->rotation.vy - pc_legs_now) & 4095; /* turns with them */
                            break;
                        }
#endif
                        D_800CCD34 = entity->rotation.vy;
                        turn = func_80041810(D_800CCD34, entity->rotation.vy, 4096);
                        entity->rotation.vy = (entity->rotation.vy + turn / 3) & 4095;
                        break;
                    default:
                        if (GAME->camera->as.camera.view != VIEW_EYES)
                        {
                            if (entity->animation_state == ANIMATION_RUNS)
                            {
#ifdef PLATFORM_PC
                                if (entity->animation == 0 ||
                                    ((pc_mouse_on || pc_alternate()) && pc_mouse_torso(entity->animation)) ||
                                    (pc_alternate() && pc_legs_torso(entity->animation)))
#else
                                if (entity->animation == 0)
#endif
                                {
                                    entity->body_joint = 15;
                                }
                                else
                                {
                                    entity->body_joint = 0;
                                }
                            }
                            entity->aim_joint = 19;
                        }
                        else
                        {
                            entity->aim_joint = 19;
                            entity->frame_step = 0;
                            if (entity->animation_state == ANIMATION_RUNS)
                            {
                                entity->body_joint = 15;
                            }
                        }
                        /* falls through */
                    case 31:
                        D_800CCD40 = 0;
                        D_800CCD44 = 0;
                        turn = func_80041810(D_800CCD34, entity->rotation.vy, 4096);
#ifdef PLATFORM_PC
                        turn += pc_legs; /* from side to side the front way */
#endif
                        entity->rotation.vy = (entity->rotation.vy + turn / 3) & 4095;
                        break;
                }
            }
            turn = func_80041810(D_800CCD34, D_800CCD38, 4096);
            if (turn)
            {
                D_800CCD38 = (D_800CCD38 + turn) & 4095;
            }
            else
            {
                D_800CCD38 = D_800CCD34;
            }
            break;

        case MODE_RIDE:
            entity->body_joint = 15;
#ifdef PLATFORM_PC
            if (GAME->camera->as.camera.view != VIEW_EYES && !pc_mouse_on)
#else
            if (GAME->camera->as.camera.view != VIEW_EYES)
#endif
            {
                entity->body_joint = 0;
            }
            else
            {
                entity->aim_joint = 19;
            }
            D_800CCD40 = 0;
            entity->rotation.vy =
                (entity->rotation.vy + func_80041810(D_800CCD34, entity->rotation.vy, 4096) / 4) & 4095;
            turn = func_80041810(D_800CCD34, D_800CCD38, 4096);
            if (turn)
            {
                D_800CCD38 = (D_800CCD38 + turn) & 4095;
            }
            else
            {
                D_800CCD38 = D_800CCD34;
            }
            break;
    }

    /* the second animation, from split_joint on */
    if (!D_800CCCD8)
    {
        D_800CCD28 = 0;
        D_800CCD30 = 0;
    }
    switch (entity->second_animation)
    {
        case 0:
            entity->split_joint = 0;
            entity->second_frame = entity->frame;
            entity->second_next_frame = entity->next_frame;
            break;
        case 14:
            D_800CCD30 = 0;
            D_800CCD48 = 0;
            entity->split_joint = 14;
            if (func_8007AEEC(entity, 14, 256, 256) == ANIMATION_ENDED)
            {
                entity->split_joint = 0;
                func_8007AE04(entity, 0);
            }
            break;
        case 12:
            D_800CCD30 = 0;
            if (func_8007AEEC(entity, 12, 281, 256) == ANIMATION_ENDED)
            {
                entity->split_joint = 0;
                func_8007AE04(entity, 0);
            }
            break;
        case 13:
            D_800CCD30 = 0;
            if (D_800CCCD8 && !entity->companion)
            {
                entity->split_joint = 14;
            }
            else
            {
                entity->split_joint = 28;
            }
            if (func_8007AEEC(entity, 13, 281, 256) == ANIMATION_ENDED)
            {
                entity->split_joint = 0;
                func_8007AE04(entity, 0);
            }
            break;
    }
    D_800CCCD8 = 0;
    if (!D_800CCD08)
    {
        entity->scale.vy = 4096;
    }

    switch (GAME->mode)
    {
        case MODE_FOOT:
        case MODE_FOOT_2:
        case MODE_WADE:
        case MODE_CLING:
            if (entity->extra_set_played == 1 || (entity->last_animation_set & 0xFFFF) == 4)
            {
                func_80049EF4(entity);
            }
            else
            {
                switch (entity->animation)
                {
                    case 0: /* stands, or turns on the spot */
                    case 23:
                    case 24:
                        last = entity->frame;
                        entity->probe_reach = 0;
                        D_800CCCD8 = 1;
                        if (D_800CCD44)
                        {
                            s32 angle;

                            if (entity->animation == 23)
                            {
                                func_8007AB54(entity, 23, 128, 64);
                                if (entity->companion)
                                {
                                    func_8004D3C4(0, last, entity->frame, 595, entity, STEP_LEFT);
                                    func_8004D3C4(0, last, entity->frame, 599, entity, STEP_RIGHT);
                                }
                                else
                                {
                                    func_8004D3C4(0, last, entity->frame, 91, entity, STEP_RIGHT);
                                    func_8004D3C4(1, last, entity->frame, 94, entity, STEP_LEFT);
                                    func_8004D3C4(0, last, entity->frame, 98, entity, STEP_RIGHT);
                                    func_8004D3C4(1, last, entity->frame, 101, entity, STEP_LEFT);
                                }
                            }
                            if (entity->animation == 24)
                            {
                                func_8007AB54(entity, 24, 128, 64);
                                if (entity->companion)
                                {
                                    func_8004D3C4(0, last, entity->frame, 612, entity, STEP_LEFT);
                                    func_8004D3C4(0, last, entity->frame, 616, entity, STEP_RIGHT);
                                }
                                else
                                {
                                    func_8004D3C4(0, last, entity->frame, 187, entity, STEP_RIGHT);
                                    func_8004D3C4(1, last, entity->frame, 190, entity, STEP_LEFT);
                                    func_8004D3C4(0, last, entity->frame, 195, entity, STEP_RIGHT);
                                    func_8004D3C4(1, last, entity->frame, 198, entity, STEP_LEFT);
                                }
                            }
                            angle = func_80041810(D_800CCD34, entity->rotation.vy, 4096);
                            if (entity->animation_state == ANIMATION_ENDED || MAGNITUDE(angle) < 113)
                            {
                                FOOTSTEP(STEP_LEFT)
                                func_800406F4();
                                D_800CCD44 = 0;
                            }
                            if (angle < -512)
                            {
                                entity->rotation.vy = (D_800CCD34 + 512) & 4095;
                            }
                            if (angle > 512)
                            {
                                entity->rotation.vy = (D_800CCD34 - 512) & 4095;
                            }
                        }
                        else
                        {
                            func_8007AB54(entity, 0, 128, 42);
                            if (entity->animation_state == ANIMATION_ENDED && !entity->companion &&
                                GAME->camera->as.camera.view != VIEW_EYES && D_800CCD30++ > 60 &&
                                !GAME->player_locked && func_800513F0(0, 0, 0))
                            {
                                s32 loaded;

                                func_8007A3B4(11, D_800CCD2C);
                                loaded = func_8007A5EC((s32)entity, 11, D_800CCD2C);
                                if (loaded)
                                {
                                    if (loaded == 1)
                                    {
                                        func_8007A814((s32)entity, D_800CCD2C);
                                    }
                                    D_800CCD30 = 0;
                                    D_800CCD2C = rand() % 9;
                                }
                            }
                        }
                        if (entity->animation_state == ANIMATION_RUNS)
                        {
                            entity->as.player.jump_speed = 0;
                        }
                        if ((entity->contact_flags & TOUCH_WALLS) == TOUCH_WALL_AHEAD && entity->frame_step > 0 &&
                            !D_800CCCE4)
                        {
                            LevelFace *wall = NULLSAFE(LevelFace *, (LevelFace *)func_800589CC(entity, TOUCHED_WALL));

                            (LevelFace *)func_800589CC(entity, TOUCHED_FLOOR);
                            if (wall->normal_y > 2800 || (*(VECTOR *)D_801F4210).vy < 2800)
                            {
                                wall = 0;
                            }
                            if (GAME->mode == MODE_WADE)
                            {
                                VECTOR start = {0, 0, 0, 0}, ray = {0, 400, 0, 0};
                                LevelFace *face;

                                func_8005B520(entity->rotation.vx, entity->rotation.vy, entity->rotation.vz,
                                              entity->ray_radius - 120, (s32)&start);
                                start.vx = entity->position.vx + start.vx;
                                start.vy = entity->surface_height - 300;
                                start.vz = entity->position.vz + start.vz;
                                face = (LevelFace *)func_80059A3C(&start, &ray, RAY_FLOOR, 0); /* still its number */
                                if (face)
                                {
                                    face = (LevelFace *)func_80058A8C((s32)((LevelNode *)D_800CDE04), D_800CDC24,
                                                                      D_800CDC28, (Tri *)(s32)face);
                                    if (face->normal_y < 2900)
                                    {
                                        face = 0;
                                    }
                                }
                                if (face)
                                {
                                    s32 top, above;

                                    entity->rotation.vx = 0;
                                    top = (face->y0 + face->y1 + face->y2) / 3;
                                    above = ((LevelNode *)D_800CCF98)->offset.vy - 750;
                                    entity->position.vy = top - above;
                                    entity->frame_step = 256;
                                    entity->probe_reach = 256;
                                    entity->as.player.jump_speed = 0;
                                    entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                                    GAME->mode = MODE_CLING;
                                    func_80099DF8();
                                }
                                else if (wall)
                                {
                                    func_80040720(9);
                                }
                            }
                            else if (wall)
                            {
                                func_80040720(9);
                            }
                        }
                        else if (entity->frame_step > 0)
                        {
                            if (GAME->mode == MODE_WADE)
                            {
                                func_80040720(30);
                            }
                            else if (D_800CCCDC)
                            {
                                func_80040720(3);
                            }
                            else
                            {
                                func_80040720(4);
                            }
                        }
                        if (entity->frame_step < 0)
                        {
                            func_80040720(GAME->left_y < -115 ? 6 : 31);
                        }
                        break;

                    case 7: /* uses a face */
                        entity->probe_reach = 0;
                        func_8007AB54(entity, 7, 128, 64);
                        if (D_800CCD18)
                        {
                            LevelFace *face =
                                (LevelFace *)func_80058A8C((s32)D_800CCD1C, D_800CCD20, D_800CCD24, (Tri *)D_800CCD18);
                            s32 reached;

                            turn = func_80041810(D_800CCD34 & 4095, (func_80042D9C((s16 *)face) + 2048) & 4095, 4096);
                            D_800CCD34 = (D_800CCD34 - turn / 4) & 4095;
                            if (entity->companion)
                            {
                                reached = entity->animation_state == ANIMATION_ENDED;
                            }
                            else
                            {
                                reached = entity->frame == (func_8007B3E8(entity, 7) + 5) << 8;
                            }
                            if (reached)
                            {
                                (TaggedFaces *)func_800408F4((u8 *)entity, (u8 *)face);
                            }
                        }
                        if (entity->animation_state == ANIMATION_ENDED)
                        {
                            func_800406F4();
                        }
                        break;

                    case 9: /* climbs a wall */
                        last = entity->frame;
                        if (entity->animation_state == ANIMATION_NEW)
                        {
                            D_800CDA84 =
                                (func_80042D9C((s16 *)(LevelFace *)func_800589CC(entity, TOUCHED_WALL)) + 2048) & 4095;
                        }
                        if (entity->wall_face || entity->animation_state == ANIMATION_NEW)
                        {
                            D_800CCD98 = 6;
                        }
                        else
                        {
                            D_800CCD98--;
                        }
                        if (entity->wall_face)
                        {
                            entity->probe_reach = entity->frame_step / 5;
                            D_800CCD34 -= func_80041810(D_800CCD34 & 4095, D_800CDA84, 4096) / 4;
                            if (entity->animation_state == ANIMATION_ENDED)
                            {
                                (TaggedFaces *)func_800408F4((u8 *)entity,
                                                             (u8 *)(LevelFace *)func_800589CC(entity, TOUCHED_WALL));
                            }
                        }
                        else if (D_800CCD98 > 3)
                        {
                            entity->probe_reach = entity->frame_step / 5;
                        }
                        else
                        {
                            entity->probe_reach /= 2;
                        }
                        func_8007AB54(entity, 9, 128, 64);
                        if (GAME->frames & 1 && entity->wall_face && !entity->wall_entity)
                        {
                            entity->position.vx = entity->safe_position.vx;
                            entity->position.vy = entity->safe_position.vy;
                            entity->position.vz = entity->safe_position.vz;
                        }
                        if (entity->animation_state == ANIMATION_RUNS && (entity->frame_step <= 0 || D_800CCD98 == 0))
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, last, entity->frame, 383, entity, STEP_LEFT);
                        func_8004D3C4(0, last, entity->frame, 393, entity, STEP_RIGHT);
                        break;

                    case 8: /* hits */
                        last = entity->frame;
                        entity->split_joint = 0;
                        func_8007AB54(entity, 8, 256, 64);
                        func_8004D3C4(1, last, entity->frame, 215, (PlayerEntity *)AMFX, 53);
                        func_8004D3C4(0, last, entity->frame, 222, (PlayerEntity *)AMFX, 53);
                        if (entity->animation_state == ANIMATION_ENDED)
                        {
                            func_800406F4();
                        }
                        break;

                    case 3: /* starts to walk */
                        entity->probe_reach = entity->frame_step / 10;
                        last = entity->frame;
                        func_8007AB54(entity, 3, 128, 128);
                        if (entity->frame_step <= 0 || entity->wall_face)
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, last, entity->frame, 913, entity, STEP_LEFT);
                        if (entity->animation_state == ANIMATION_ENDED)
                        {
                            func_80040750(11);
                        }
                        break;

                    case 4: /* starts to run */
                        entity->probe_reach = entity->frame_step / 5;
                        last = entity->frame;
                        func_8007AB54(entity, 4, 128, 128);
                        if (entity->frame_step <= 0 || entity->wall_face)
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, last, entity->frame, 920, entity, STEP_LEFT);
                        if (entity->animation_state == ANIMATION_ENDED)
                        {
                            func_80040750(16);
                        }
                        break;

                    case 5: /* is squashed */
                        entity->scale.vy /= 2;
                        entity->position = entity->safe_position;
                        entity->probe_reach = 0;
                        entity->frame_step = 0;
                        func_8007AC6C(entity, 5, 128, 42);
                        if (entity->as.player.animation_frames++ > 30)
                        {
                            func_80066900(DEATH_SQUASHED);
                        }
                        break;

                    case 31: /* steps back */
                        if (((PadWord *)&D_800CDE80)[0].buttons & PADLdown &&
                            !(((PadWord *)&D_800CDC08)[0].buttons & PADLdown))
                        {
                            func_80040720(6);
                        }
                        if (entity->frame >> 8 >= func_8007B3E8(entity, 31) + 6 && entity->frame_step >= 0)
                        {
                            func_800406F4();
                            entity->probe_reach = 0;
                        }
                        last = entity->frame;
                        entity->probe_reach = -18;
                        if (func_8007AB54(entity, 31, 256, 256) == ANIMATION_ENDED)
                        {
                            func_800406F4();
                            entity->probe_reach = 0;
                        }
                        func_80040810();
                        if (entity->bound_y - entity->position.vy > 200)
                        {
                            func_80040720(21);
                            D_800CCCFC = 8192;
                            entity->velocity.vx = entity->velocity.vz = 0;
                            entity->probe_reach = 0;
                            entity->frame_step = 0;
                        }
                        func_8004D3C4(1, last, entity->frame, func_8007B3E8(entity, 31) + 10, entity, STEP_LEFT);
                        func_8004D3C4(1, last, entity->frame, func_8007B3E8(entity, 31) + 13, entity, STEP_RIGHT);
                        break;

                    case 6: /* jumps back */
                        last = entity->frame;
                        D_800CCCF4 = 1;
                        if (entity->companion)
                        {
                            if (func_8007AB54(entity, 31, 256, 256) == ANIMATION_ENDED)
                            {
                                func_800406F4();
                                entity->probe_reach = 0;
                            }
                            else
                            {
                                entity->probe_reach = -51;
                            }
                        }
                        else if (func_8007AB54(entity, 6, 256, 256) == ANIMATION_ENDED && entity->frame_step >= 0)
                        {
                            func_800406F4();
                        }
                        func_8004D3C4(1, last, entity->frame, func_8007B3E8(entity, 6) + 9, entity, STEP_LEFT);
                        func_80040810();
                        if (entity->bound_y - entity->position.vy > 200)
                        {
                            func_80040720(21);
                            D_800CCCFC = 8192;
                            entity->velocity.vx = entity->velocity.vz = 0;
                            entity->probe_reach = 0;
                            entity->frame_step = 0;
                        }
                        break;

                    case 32: /* gets off */
                        if (func_8007AB54(entity, 32, 256, 256) == ANIMATION_ENDED)
                        {
                            if (entity->contact_flags & TOUCH_GROUND)
                            {
                                FOOTSTEP(STEP_LANDING)
                            }
                            func_800406F4();
                            if (entity->companion)
                            {
                                entity->companion = 0;
                                entity->last_animation_set = 0;
                            }
                        }
                        func_80040810();
                        if (entity->frame >> 8 >= func_8007B3E8(entity, 32) + 24 &&
                            !(entity->contact_flags & TOUCH_GROUND))
                        {
                            func_80040720(21);
                            if (entity->companion)
                            {
                                entity->companion = 0;
                                entity->last_animation_set = 0;
                            }
                        }
                        break;

                    case 20: /* jumps */
                        if (entity->as.player.animation_frames < 5)
                        {
                            entity->velocity.vy = entity->as.player.jump_speed;
                        }
                        else if (entity->vehicle && D_800CCD04 && !entity->companion &&
                                 entity->vehicle->as.vehicle.fuel > 0)
                        {
                            GAME->mode = MODE_RIDE;
                            break;
                        }
                        entity->as.player.animation_frames++;
                        D_800CCCF4 = 1;
                        entity->probe_reach = entity->frame_step / 4;
                        if (func_8007AC6C(entity, 20, 256, 256) == ANIMATION_ENDED ||
                            (entity->as.player.animation_frames > 5 && entity->contact_flags & TOUCH_GROUND))
                        {
                            func_80040750(21);
                            entity->as.player.animation_frames = 0;
                        }
                        break;

                    case 21: /* falls */
                        if (entity->vehicle && !entity->companion && entity->vehicle->as.vehicle.fuel > 0)
                        {
                            s32 fallen = entity->position.vy - D_800CCD00;

                            if ((GAME->level_over ? fallen > 10000000 : fallen > 6000) || D_800CCD04)
                            {
                                GAME->mode = MODE_RIDE;
                                break;
                            }
                        }
                        D_800CCCF4 = 1;
                        entity->probe_reach = entity->frame_step / 4;
                        last = entity->frame;
                        func_8007AB54(entity, 21, 256, 128);
                        if (++entity->as.player.animation_frames != 1 && entity->contact_flags & TOUCH_GROUND)
                        {
                            if (entity->velocity.vy > 0)
                            {
                                if (!D_800CCCE4)
                                {
                                    FOOTSTEP(STEP_LANDING)
                                    if (entity->frame_step > 0)
                                    {
                                        func_80040720(D_800CCCDC ? 11 : 16);
                                        entity->as.player.jump_speed = 0;
                                        entity->as.player.animation_frames = 0;
                                    }
                                    else
                                    {
                                        func_80040750(22);
                                    }
                                }
                            }
                            else
                            {
                                entity->velocity.vy = -entity->velocity.vy;
                            }
                            if (!D_800CCD08 && !GAME->fall_forgiven)
                            {
                                s32 fallen = entity->position.vy - D_800CCD00;

                                if (LANDING_HURTS(GAME->level_over ? fallen > 10000000 : fallen > 6000))
                                {
                                    func_80073464(BL01, 39, -2, -2);
                                    func_8004127C(0, 10);
                                }
                            }
                        }
                        if (!D_800CCD08 && !GAME->fall_forgiven)
                        {
                            s32 fallen = entity->position.vy - D_800CCD00;

                            if (FALLING_KILLS(entity, GAME->level_over ? fallen > 100011000 : fallen > 7000))
                            {
                                func_8004127C(0, 25);
                            }
                        }
                        else
                        {
                            D_800CCD00 = entity->position.vy;
                        }
                        GAME->fall_forgiven = 0;
                        func_8004D3C4(1, last, entity->frame, 141, entity, STEP_LANDING);
                        break;

                    case 22: /* lands */
                        entity->probe_reach = 0;
                        D_800CCCFC = entity->frame_step;
                        if (func_8007AC6C(entity, 22, 256, 256) == ANIMATION_ENDED || entity->frame_step > 0)
                        {
                            if (entity->frame_step > 0)
                            {
                                if (D_800CCCDC)
                                {
                                    func_80040720(11);
                                }
                                else
                                {
                                    func_80040720(16);
                                }
                            }
                            else
                            {
                                func_800406F4();
                            }
                            entity->velocity.vy = 1;
                            entity->as.player.jump_speed = 0;
                            entity->as.player.animation_frames = 0;
                        }
                        if (entity->frame > func_8007B3E8(entity, 22) + 5)
                        {
                            entity->as.player.jump_speed = 0;
                        }
                        break;

                    case 17: /* jumps while moving */
                        if (entity->as.player.animation_frames < 5)
                        {
                            entity->velocity.vy = entity->as.player.jump_speed;
                        }
                        else if (entity->vehicle && D_800CCD04 && !entity->companion &&
                                 entity->vehicle->as.vehicle.fuel > 0)
                        {
                            GAME->mode = MODE_RIDE;
                            break;
                        }
                        D_800CCCF4 = 1;
                        entity->probe_reach = entity->frame_step / 4;
                        entity->as.player.animation_frames++;
                        if (func_8007AC6C(entity, 17, 256, 128) == ANIMATION_ENDED)
                        {
                            func_80040720(18);
                            entity->as.player.animation_frames = 0;
                        }
                        break;

                    case 18: /* falls while moving */
                        if (entity->vehicle && !entity->companion && entity->vehicle->as.vehicle.fuel > 0)
                        {
                            s32 fallen = entity->position.vy - D_800CCD00;

                            if ((GAME->level_over ? fallen > 10000000 : fallen > 6000) || D_800CCD04)
                            {
                                GAME->mode = MODE_RIDE;
                                break;
                            }
                        }
                        D_800CCCF4 = 1;
                        entity->probe_reach = entity->frame_step / 4;
                        func_8007AC6C(entity, 18, 256, 128);
                        if (entity->as.player.animation_frames++ >= 0 && entity->contact_flags & TOUCH_GROUND)
                        {
                            if (entity->velocity.vy > 0)
                            {
                                FOOTSTEP(STEP_LANDING)
                                if (entity->frame_step > 0)
                                {
                                    func_80040750(D_800CCCDC ? 11 : 16);
                                    entity->as.player.jump_speed = 0;
                                    entity->as.player.animation_frames = 0;
                                }
                                else
                                {
                                    func_80040720(19);
                                }
                            }
                            else
                            {
                                entity->velocity.vy = -entity->velocity.vy;
                            }
                            if (!D_800CCD08 && !GAME->fall_forgiven)
                            {
                                s32 fallen = entity->position.vy - D_800CCD00;

                                if (LANDING_HURTS(GAME->level_over ? fallen > 10000000 : fallen > 6000))
                                {
                                    func_80073464(BL01, 39, -2, -2);
                                    func_8004127C(0, 10);
                                }
                            }
                            else
                            {
                                D_800CCD00 = entity->position.vy;
                            }
                            GAME->fall_forgiven = 0;
                        }
                        if (!D_800CCD08 && !GAME->fall_forgiven)
                        {
                            s32 fallen = entity->position.vy - D_800CCD00;

                            if (FALLING_KILLS(entity, GAME->level_over ? fallen > 100011000 : fallen > 7000))
                            {
                                func_8004127C(0, 25);
                            }
                        }
                        else
                        {
                            D_800CCD00 = entity->position.vy;
                        }
                        GAME->fall_forgiven = 0;
                        break;

                    case 19: /* lands while moving */
                        entity->probe_reach = 0;
                        D_800CCCFC = entity->frame_step;
                        if (func_8007AC6C(entity, 19, 256, 128) == ANIMATION_ENDED || entity->frame_step > 0)
                        {
                            if (entity->frame_step > 0)
                            {
                                if (D_800CCCDC)
                                {
                                    func_80040720(11);
                                }
                                else
                                {
                                    func_80040720(16);
                                }
                            }
                            else
                            {
                                func_800406F4();
                            }
                            entity->velocity.vy = 1;
                            entity->as.player.jump_speed = 0;
                            entity->as.player.animation_frames = 0;
                        }
                        if (entity->frame > func_8007B3E8(entity, 19) + 5)
                        {
                            entity->as.player.jump_speed = 0;
                        }
                        break;

                    case 14: /* on the companion: stops at an edge */
                        entity->probe_reach = entity->frame_step / 10;
                        if (func_8007AC6C(entity, 14, 128, 256) == ANIMATION_ENDED)
                        {
                            func_800406F4();
                        }
                        D_800CCD44 = 0;
                        break;

                    case 15:
                    { /* dies */
                        s32 rate = entity->companion ? 25 : 256;

                        entity->probe_reach = entity->frame_step / 10;
                        GAME->player_locked = 1;
                        last = entity->frame;
                        if (func_8007AC6C(entity, 15, 128, rate) == ANIMATION_ENDED)
                        {
                            if (entity->contact_flags & TOUCH_GROUND)
                            {
                                D_800CCD08 = 0;
                                func_8004127C(0, 10);
                            }
                            else
                            {
                                GAME->camera->as.camera.view = VIEW_STAYS;
                                func_80060B78(-150, 0, -1500, 0, -1500);
                            }
                        }
                        if (entity->as.player.animation_frames++ >= 30)
                        {
                            func_80066900(DEATH_PLAIN);
                        }
                        func_8004D3C4(1, last, entity->frame, 277, entity, STEP_LEFT);
                        D_800CCD44 = 0;
                        break;
                    }

                    case 10:
                    { /* lies dead */
                        s32 rate = entity->companion ? 25 : 256;

                        entity->as.player.animation_frames++;
                        if (entity->animation_state == ANIMATION_NEW)
                        {
                            FOOTSTEP(STEP_FALL)
                        }
                        GAME->player_locked = 1;
                        entity->frame_step = 0;
                        entity->probe_reach = 0;
                        entity->velocity.vy = 0;
                        GAME->camera->as.camera.view = VIEW_STAYS;
                        func_80060B78(-150, 0, -1500, 0, -1500);
                        if (func_8007AC6C(entity, 10, 128, rate) == ANIMATION_ENDED &&
                            entity->as.player.animation_frames < 30)
                        {
                            func_80066900(DEATH_FALL);
                        }
                        if (entity->as.player.animation_frames >= 30)
                        {
                            func_80066900(DEATH_PLAIN);
                        }
                        D_800CCD44 = 0;
                        break;
                    }

                    case 25: /* falls to death */
                        entity->velocity.vy = 200;
                        D_800CCD14 = 1;
                        GAME->camera->as.camera.view = VIEW_STAYS;
                        func_80060B78(-150, 0, -1500, 0, -1500);
                        if (entity->animation_state == ANIMATION_NEW)
                        {
                            func_800991F8();
                        }
                        if (func_8007AB54(entity, 25, 256, 64) == ANIMATION_ENDED)
                        {
                            func_80066900(DEATH_FALL);
                        }
                        if (entity->contact_flags & TOUCH_GROUND && !D_800CCCE4)
                        {
                            if (D_800CD150)
                            {
                                func_80097F9C();
                            }
                            func_80073464(BL01, 39, -2, -2);
                            D_800CCD08 = 0;
                            func_8004127C(0, 10);
                        }
                        if (entity->as.player.animation_frames++ >= 30)
                        {
                            func_80066900(DEATH_PLAIN);
                        }
                        break;

                    case 30:
                    { /* wades */
                        s16 waist;

                        entity->probe_reach = entity->frame_step / 10;
                        func_8007AB54(entity, 30, entity->frame_step, 85);
                        if (entity->animation_state == ANIMATION_RUNS)
                        {
                            entity->as.player.jump_speed = 0;
                        }
                        if (entity->frame_step <= 0 || entity->wall_face)
                        {
                            func_800406F4();
                        }
                        waist = entity->height / 3;
                        if (entity->position.vy - waist <= entity->surface_height)
                        {
                            GAME->mode = MODE_FOOT;
                        }
                        break;
                    }

                    case 26: /* a step to the left */
                        entity->probe_reach = 0;
                        if (func_8007AB54(entity, 26, 256, 128) == ANIMATION_ENDED)
                        {
                            FOOTSTEP(STEP_LEFT)
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)entity);
                        break;

                    case 27: /* to the right */
                        entity->probe_reach = 0;
                        if (func_8007AB54(entity, 27, 256, 128) == ANIMATION_ENDED)
                        {
                            FOOTSTEP(STEP_RIGHT)
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)entity);
                        break;

                    case 28: /* faster to the left */
                        entity->probe_reach = 0;
                        if (func_8007AB54(entity, 28, 256, 128) == ANIMATION_ENDED)
                        {
                            FOOTSTEP(STEP_LEFT)
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)entity);
                        break;

                    case 29: /* and to the right */
                        entity->probe_reach = 0;
                        if (func_8007AB54(entity, 29, 256, 128) == ANIMATION_ENDED)
                        {
                            FOOTSTEP(STEP_RIGHT)
                            func_800406F4();
                        }
                        func_80040810();
                        func_800409AC((u8 *)entity);
                        break;

                    case 2: /* stops at an edge */
                        entity->probe_reach = entity->frame_step;
                        if (func_8007AB54(entity, 2, 256, 64) == ANIMATION_ENDED)
                        {
                            func_800406F4();
                            D_800CDC8C = 0;
                        }
                        if (entity->frame_step < 0 || entity->wall_face)
                        {
                            func_800406F4();
                        }
                        break;

                    case 16: /* runs */
                        entity->probe_reach = entity->frame_step / 5;
                        last = entity->frame;
                        func_8007AB54(entity, 16, entity->frame_step, 85);
                        if (entity->animation_state == ANIMATION_RUNS)
                        {
                            entity->as.player.jump_speed = 0;
                        }
                        if (entity->companion)
                        {
                            func_8004D3C4(1, last, entity->frame, 507, entity, STEP_LEFT);
                            func_8004D3C4(0, last, entity->frame, 493, entity, STEP_RIGHT);
                        }
                        else
                        {
                            func_8004D3C4(1, last, entity->frame, 18, entity, STEP_LEFT);
                            func_8004D3C4(0, last, entity->frame, 30, entity, STEP_RIGHT);
                        }
                        if (entity->frame_step <= 0 || entity->wall_face)
                        {
                            func_800406F4();
                        }
                        if (D_800CCCDC)
                        {
                            func_80040720(11);
                        }
                        if (entity->surface_height < entity->position.vy - 266)
                        {
                            GAME->mode = MODE_WADE;
                            func_80040720(30);
                        }
                        break;

                    case 11: /* walks */
                        entity->probe_reach = entity->frame_step / 10;
                        last = entity->frame;
                        func_8007AB54(entity, 11, entity->frame_step / 2, 85);
                        if (entity->animation_state == ANIMATION_RUNS)
                        {
                            entity->as.player.jump_speed = 0;
                        }
                        if (entity->companion)
                        {
                            func_8004D3C4(0, last, entity->frame, 472, entity, STEP_RIGHT);
                            func_8004D3C4(1, last, entity->frame, 478, entity, STEP_LEFT);
                        }
                        else
                        {
                            func_8004D3C4(1, last, entity->frame, 1, entity, STEP_LEFT);
                            func_8004D3C4(0, last, entity->frame, 9, entity, STEP_RIGHT);
                        }
                        if (entity->frame_step <= 0 || entity->wall_face)
                        {
                            func_800406F4();
                        }
                        if (!D_800CCCDC)
                        {
                            func_80040720(16);
                        }
                        break;

                    case 34: /* climbs up */
                        last = entity->frame;
                        entity->velocity.vy = 0;
                        entity->probe_reach = 5;
                        if (func_8007AC6C(entity, 34, 128, 85) == ANIMATION_ENDED)
                        {
                            D_800CCCD0 = MODE_FOOT;
                            GAME->mode = MODE_FOOT;
                            func_80040750(0);
                        }
                        func_8004D3C4(0, last, entity->frame, 234, entity, STEP_LEFT);
                        func_8004D3C4(1, last, entity->frame, 240, entity, STEP_RIGHT);
                        break;

                    case 33:
                    { /* hangs on an edge */
                        s32 fallen;

                        D_800CCCF4 = 1;
                        entity->velocity.vy = 0;
                        func_8007AB54(entity, 33, 128, 64);
                        fallen = entity->position.vy - D_800CCD00;
                        if (LANDING_HURTS(GAME->level_over ? fallen > 10000000 : fallen > 6000))
                        {
                            func_8004127C(0, 25);
                        }
                        D_800CCD10 = 100;
                        D_800CCCF8 = D_800CCD34;
                        D_800CCCFC = entity->frame_step;
                        D_800CCD00 = entity->position.vy;
                        break;
                    }

                    case 35: /* to the left along it */
                        D_800CCCF4 = 1;
                        entity->velocity.vy = 0;
                        if (func_8007AC6C(entity, 35, 128, 128) == ANIMATION_ENDED)
                        {
                            func_80040720(33);
                        }
                        break;

                    case 36: /* and to the right */
                        D_800CCCF4 = 1;
                        entity->velocity.vy = 0;
                        if (func_8007AC6C(entity, 36, 128, 128) == ANIMATION_ENDED)
                        {
                            func_80040720(33);
                        }
                        break;
                }
            }
            if (GAME->mode == MODE_CLING)
            {
                func_800414A4((u8 *)entity, 0, 25);
            }
            else
            {
                func_800414A4((u8 *)entity, 0, 15);
            }
            break;

        case MODE_SWIM:
            if (entity->animation == 13 || entity->animation == 14)
            {
                D_800CCCD4 = 0;
            }
#ifdef PLATFORM_PC
            if (GAME->camera->as.camera.view == VIEW_EYES || pc_mouse_on)
#else
            if (GAME->camera->as.camera.view == VIEW_EYES)
#endif
            {
                D_800CCCD4 = 61;
            }
            if ((entity->rotation.vx > 113 && entity->rotation.vx < 2958) ||
                (entity->animation != 9 && entity->animation != 0 && entity->animation != 13 &&
                 entity->animation != 14 && D_800CCCD4 > 60))
            {
                func_80060B78(1024, 0, -200, 100, -1500);
            }
            else
            {
                func_80060B78((-300 - entity->rotation.vx) & 4095, 0, -300, 100, -2000);
            }
            func_80060CE8(1024, 1024, 1024, 256);
            entity->body_joint = 0;
            switch (entity->animation)
            {
                case 0:
                { /* floats at the surface */
                    s32 level = entity->surface_height + (s16)(entity->height / 3) * 2;
                    VECTOR place = {entity->position.vx, entity->surface_height,
                                    entity->position.vz}; // FAKE: unused, but the original fills it in

                    if (D_800CCCE0 && entity->velocity.vy < 76)
                    {
                        entity->velocity.vy = 0;
                        entity->position.vy = level;
                    }
                    entity->probe_reach = entity->frame_step / 10;
                    entity->body_joint = 15;
                    if (D_800CCCE0 != entity->animation)
                    {
                        func_80062D60((s32)entity, D_800CCD88, D_800CCD70, 0);
                    }
                    func_8007AB54(entity, 0, 128, 32);
                    if (entity->rotation.vx > 1820 && entity->rotation.vx < 2503)
                    {
                        entity->velocity.vy += 8;
                        func_80040720(2);
                    }
                    if (entity->surface_height + entity->height < entity->position.vy)
                    {
                        func_80040720(8);
                        entity->frame_step += 256;
                    }
                    if (entity->position.vy + 15 < level)
                    {
                        GAME->mode = MODE_FOOT;
                    }
                    break;
                }

                case 7: /* stays where it is under water */
                    entity->probe_reach = entity->frame_step / 10;
                    func_8007AB54(entity, 7, 128, 32);
                    if (entity->frame_step > 0)
                    {
                        func_80040720(1);
                    }
                    if (entity->surface_height >= entity->position.vy - entity->height / 2)
                    {
                        entity->frame_step = 0;
                        func_80040720(0);
                    }
                    break;

                case 11:
                    entity->frame_step = 0;
                    entity->probe_reach = 0;
                    func_8007AB54(entity, 11, 128, 32);
                    break;

                case 9:
                    entity->probe_reach = entity->frame_step / 10;
                    func_8007AB54(entity, 9, 128, 32);
                    break;

                case 1: /* swims */
                    entity->probe_reach = entity->frame_step / 10;
                    last = entity->frame;
                    if (func_8007AB54(entity, 1, 128, 42) == ANIMATION_ENDED && D_800CCCDC)
                    {
                        func_80040720(8);
                    }
                    if (entity->frame_step <= 0)
                    {
                        func_80040720(7);
                    }
                    if (entity->rotation.vx > 796 && entity->rotation.vx < 2616)
                    {
                        func_80040720(2);
                    }
                    if (entity->surface_height >= entity->position.vy - entity->height / 2)
                    {
                        entity->frame_step = 0;
                        func_80040720(0);
                    }
                    func_8004D3C4(1, last, entity->frame, 515, (PlayerEntity *)AMFX, 40);
                    func_8004D3C4(1, last, entity->frame, 509, (PlayerEntity *)AMFX, 40);
                    func_8004D3C4(1, last, entity->frame, 520, (PlayerEntity *)AMFX, 40);
                    break;

                case 2: /* straight down */
                    entity->probe_reach = entity->frame_step / 10;
                    last = entity->frame;
                    func_8007AB54(entity, 2, 128, 42);
                    if (entity->frame_step <= 0)
                    {
                        func_80040720(7);
                    }
                    if (entity->rotation.vx < 796 || entity->rotation.vx > 2616)
                    {
                        func_80040720(1);
                    }
                    if (entity->surface_height >= entity->position.vy - entity->height / 2)
                    {
                        entity->frame_step = 0;
                        func_80040720(0);
                    }
                    func_8004D3C4(1, last, entity->frame, 491, (PlayerEntity *)AMFX, 41);
                    break;

                case 8: /* slowly */
                    entity->probe_reach = entity->frame_step / 10;
                    func_8007AB54(entity, 8, entity->frame_step + 20, 32);
                    if (entity->frame_step <= 0)
                    {
                        func_80040720(7);
                    }
                    if (entity->rotation.vx > 796 && entity->rotation.vx < 2616)
                    {
                        func_80040720(2);
                    }
                    else if (!D_800CCCDC)
                    {
                        func_80040720(1);
                    }
                    if (entity->surface_height >= entity->position.vy - entity->height / 2)
                    {
                        entity->frame_step = 0;
                        func_80040720(0);
                    }
                    break;

                case 5: /* turns round */
                    D_800CCD34 = (D_800CCD34 - 93) & 4095;
                    entity->probe_reach = entity->frame_step / 5;
                    last = entity->frame;
                    if (func_8007AB54(entity, 5, 128, 128) == ANIMATION_ENDED)
                    {
                        func_80040720(7);
                    }
                    func_8004D3C4(1, last, entity->frame, 531, (PlayerEntity *)AMFX, 41);
                    break;

                case 3:
                    entity->probe_reach = entity->frame_step / 10;
                    if (func_8007AC6C(entity, 3, 128, 256) == ANIMATION_ENDED)
                    {
                        func_80040720(7);
                    }
                    D_800CCD44 = 0;
                    break;

                case 4: /* dies */
                    if (func_8007AC6C(entity, 4, 128, 256) == ANIMATION_ENDED)
                    {
                        func_80066900(DEATH_IN_WATER);
                    }
                    D_800CCD44 = 0;
                    break;

                case 10: /* uses a face */
                    entity->probe_reach = 0;
                    func_8007AB54(entity, 10, 128, 64);
                    if (entity->frame == (func_8007B3E8(entity, 10) + 9) << 8 && D_800CCD18)
                    {
                        (TaggedFaces *)func_800408F4((u8 *)entity,
                                                     (u8 *)(LevelFace *)func_80058A8C((s32)D_800CCD1C, D_800CCD20,
                                                                                      D_800CCD24, (Tri *)D_800CCD18));
                    }
                    if (entity->animation_state == ANIMATION_ENDED)
                    {
                        func_80040720(7);
                    }
                    break;

                case 12: /* hits */
                    last = entity->frame;
                    func_8007AB54(entity, 12, 256, 64);
                    func_8004D3C4(1, last, entity->frame, 233, (PlayerEntity *)AMFX, 53);
                    func_8004D3C4(0, last, entity->frame, 238, (PlayerEntity *)AMFX, 53);
                    if (entity->animation_state == ANIMATION_ENDED)
                    {
                        if (entity->surface_height + 800 > entity->position.vy)
                        {
                            func_80040720(0);
                        }
                        else
                        {
                            func_80040720(7);
                        }
                    }
                    break;

                case 13: /* a stroke to the left at the surface */
                    entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                    entity->probe_reach = 0;
                    entity->gravity = 0;
                    func_8005B520(0, (entity->rotation.vy + SIDESTEP_TURN) & 4095, entity->rotation.vz, D_800CDDDC,
                                  (s32)&entity->velocity);
                    D_800CDDDC = (D_800CDDDC - 40) * 3800 / 4096 + 40;
                    if (func_8007AB54(entity, 13, 128, 64) == ANIMATION_ENDED ||
                        entity->surface_height + 400 > entity->position.vy)
                    {
                        func_80040720(0);
                    }
                    break;

                case 14: /* to the right */
                    entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                    entity->probe_reach = 0;
                    entity->gravity = 0;
                    func_8005B520(0, (entity->rotation.vy + SIDESTEP_TURN) & 4095, entity->rotation.vz, D_800CDDDC,
                                  (s32)&entity->velocity);
                    D_800CDDDC = -40 - (-D_800CDDDC - 40) * 3800 / 4096;
                    if (func_8007AB54(entity, 14, 128, 64) == ANIMATION_ENDED ||
                        entity->surface_height + 400 > entity->position.vy)
                    {
                        func_80040720(0);
                    }
                    break;

                case 16: /* the same under water: to the left */
                    entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                    entity->probe_reach = 0;
                    entity->gravity = 0;
                    func_8005B520(0, (entity->rotation.vy - 1024) & 4095, entity->rotation.vz, D_800CDDDC,
                                  (s32)&entity->velocity);
                    D_800CDDDC = (D_800CDDDC - 40) * 3800 / 4096 + 40;
                    if (func_8007AB54(entity, 16, 128, 64) == ANIMATION_ENDED ||
                        entity->surface_height + 400 > entity->position.vy)
                    {
                        func_80040720(7);
                    }
                    break;

                case 17: /* to the right */
                    entity->velocity.vx = entity->velocity.vy = entity->velocity.vz = 0;
                    entity->probe_reach = 0;
                    entity->gravity = 0;
                    func_8005B520(0, (entity->rotation.vy - 1024) & 4095, entity->rotation.vz, D_800CDDDC,
                                  (s32)&entity->velocity);
                    D_800CDDDC = -40 - (-D_800CDDDC - 40) * 3800 / 4096;
                    if (func_8007AB54(entity, 17, 128, 64) == ANIMATION_ENDED ||
                        entity->surface_height + 400 > entity->position.vy)
                    {
                        func_80040720(7);
                    }
                    break;
            }
#ifdef PLATFORM_PC
            if (pc_mouse_on && (pc_afloat(entity->animation) || pc_under(entity->animation)))
            {
                entity->body_joint = 15; /* the gun goes on pointing there in every stroke */
            }
#endif
            func_800414A4((u8 *)entity, 3, 4);
            break;

        case MODE_RIDE:
            if (entity->extra_set_played == 1 || (entity->last_animation_set & 0xFFFF) == 4)
            {
                func_80049EF4(entity);
            }
            else if (entity->animation == 15)
            {
                if (entity->animation_state == ANIMATION_NEW)
                {
                    VECTOR place = entity->position;

                    entity->hidden = 1;
                    place.vy -= 200;
                    func_800844E4((s16)func_80083C44(8, &place, 12, 0), 50, 50, 150);
                    place.vy -= 200;
                    func_800844E4((s16)func_80083C44(8, &place, 12, 0), 150, 50, 50);
                    func_80083C44(2, &place, 16, 0);
                    func_80087A90(func_8008810C(28, (s32 *)&place, 0), 90);
                }
                if (func_8007AC6C(entity, 15, 128, 32) == ANIMATION_ENDED)
                {
                    func_80066900(DEATH_PLAIN);
                }
                D_800CCD44 = 0;
            }
            else
            {
                func_8007AB54(entity, entity->animation, 128, 32);
            }
            func_800414A4((u8 *)entity, 2, 15);
            break;
    }

    if (entity->contact_flags & TOUCH_GROUND)
    {
        D_800CCD10 = 0;
        D_800CCCF8 = D_800CCD34;
        D_800CCCFC = entity->frame_step;
        D_800CCD00 = entity->position.vy;
    }
    if (GAME->mode == MODE_CLING)
    {
        entity->body_joint = 0;
        entity->aim_joint = 0;
    }
    /* from the eyes the head follows the view, otherwise the way the player aims */
#ifdef PLATFORM_PC
    if (GAME->camera->as.camera.view == VIEW_EYES || pc_mouse_on)
#else
    if (GAME->camera->as.camera.view == VIEW_EYES)
#endif
    {
        s32 pitch, heading;

        pitch = func_80041810(FOLLOW_ANGLES.vx, entity->rotation.vx, 4096);
        heading = func_80041810(FOLLOW_ANGLES.vy, entity->rotation.vy, 4096);
        func_80040780(&pitch, -910, 910);
        func_80040780(&heading, -910, 910);
#ifdef PLATFORM_PC
        if (pc_alternate() && GAME->camera->as.camera.view != VIEW_EYES && GAME->mode <= MODE_WADE)
        {
            heading = func_80041810(FOLLOW_ANGLES.vy, entity->rotation.vy, 4096); /* the legs go to the side */
        }
        if (GAME->camera->as.camera.view == VIEW_EYES || GAME->mode != MODE_SWIM || entity->animation != 0 ||
            !(BOTH_PADS & (PADL2 | PADR2)))
        {
            pc_mouse_side = entity->animation; /* from one stroke to the next there is a step of 0 */
        }
        if (GAME->camera->as.camera.view != VIEW_EYES && GAME->mode == MODE_SWIM &&
            (pc_mouse_side == 13 || pc_mouse_side == 14))
        {
            /* the hips roll by 31 degrees to one side in these strokes, and the torso on them */
            s32 tipped = pitch + 300;

            heading += pc_mouse_side == 14 ? 10 - tipped * 52 / 100 : tipped * 52 / 100 - 10;
            pitch = tipped * 85 / 100 - 111 - 300;
        }
        if (GAME->camera->as.camera.view != VIEW_EYES && GAME->mode == MODE_SWIM && pc_under(entity->animation))
        {
            /* the body lies, and the arm points ahead along it */
            pitch = func_80041810(FOLLOW_ANGLES.vx, (entity->rotation.vx + 1024) & 4095, 4096);
            heading = 0;
        }
#endif
        entity->body_turn.vx += func_80041810((pitch + 300) & 4095, entity->body_turn.vx, 4096) / 4;
        entity->body_turn.vy += func_80041810(-heading & 4095, entity->body_turn.vy, 4096) / 2;
        entity->body_turn.vz += func_80041810(0, entity->body_turn.vz, 4096) / 4;
        entity->aim_turn_y += func_80041810((entity->rotation.vy - entity->body_turn.vy - FOLLOW_ANGLES.vy) & 4095,
                                            entity->aim_turn_y, 4096) /
                              5;
    }
    else
    {
        entity->body_turn.vx += func_80041810(0, entity->body_turn.vx, 4096) / 4;
        entity->body_turn.vy +=
            func_80041810((entity->rotation.vy - D_800CCD38) & 4095, entity->body_turn.vy, 4096) / 2;
        entity->body_turn.vz += func_80041810(0, entity->body_turn.vz, 4096) / 4;
        entity->aim_turn_y +=
            func_80041810((entity->rotation.vy - entity->body_turn.vy - D_800CCD34) & 4095, entity->aim_turn_y, 4096) /
            5;
    }
#ifdef PLATFORM_PC
    if (pc_alternate() && GAME->camera->as.camera.view != VIEW_EYES && GAME->mode <= MODE_WADE)
    {
        entity->body_turn.vy = entity->rotation.vy - D_800CCD34; /* at once, or a shot leaves to the side */
        entity->aim_turn_y = 0;
    }
#endif
    entity->body_turn.vx &= 4095;
    entity->body_turn.vy &= 4095;
    entity->body_turn.vz &= 4095;
    entity->aim_turn_y &= 4095;
    return 0;
}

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
                            b->unk3E6 = pc_flame_damage(b->unk3AC, b->unk3E6, canHurt);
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

#ifdef PLATFORM_PC
extern struct LevelFace *D_800CDD38;
extern s32 D_800CDD64;

/* Round a sharp corner of the ledge he hangs on.  The game only follows slight turns: at a sharp one the edge is gone from in
 * front of him, he is put back each step and then cannot go on that way. */
#define LEDGE_AWAY  120 /* how far he hangs from the edge */
#define LEDGE_REACH 200 /* how far in front of him it is looked for */
#define CORNER_TIME 10  /* steps it takes him */

static struct
{
    s32 left;              /* steps to go, 0: he is at no corner */
    VECTOR from, to, last; /* last: where he was put */
    s32 heading, turn;
} pc_corner;

static void pc_ahead(VECTOR *out, const VECTOR *from, s32 heading, s32 by)
{
    VECTOR way = {0, 0, 0, 0};

    func_8005B520(0, heading & 0xFFF, 0, by, (s32)&way);
    out->vx = from->vx + way.vx;
    out->vy = from->vy;
    out->vz = from->vz + way.vz;
}

/* How far down from the height of his hands the ledge is at that place, or -1 when there is none he could hang on. */
static s32 pc_ledge_under(Pl *b, const VECTOR *at)
{
    VECTOR start = *at;
    VECTOR ray = {0, 200, 0, 0};
    Tri *face;
    s32 hit;

    start.vy -= b->unk206;
    D_800CDD38 = 0;
    hit = func_80059A3C(&start, &ray, 8, 0);
    if (hit == 0)
    {
        return -1;
    }
    face = func_80058A8C(D_800CDE04, D_800CDC24, D_800CDC28, (Tri *)hit);
    if (face->unk2 <= 3500 || (face->flags & 0xF) == 6 || (face->flags & 0xF) == 7 || (face->flags & 0xF) == 0xA)
    {
        return -1;
    }
    return ray.vy;
}

/* How far in front of him the edge is, or -1; 0 when he would be over the ledge himself. */
static s32 pc_edge_ahead(Pl *b, const VECTOR *at, s32 heading, s32 *under)
{
    VECTOR place;
    s32 by;

    for (by = 0; by <= LEDGE_REACH; by += 20)
    {
        pc_ahead(&place, at, heading, by);
        *under = pc_ledge_under(b, &place);
        if (*under >= 0)
        {
            return by;
        }
    }
    return -1;
}

/* The wall between two places at the height of his head, 0 for none. */
static s32 pc_wall_between(Pl *b, const VECTOR *from, const VECTOR *to)
{
    VECTOR start = *from;
    VECTOR ray = {to->vx - from->vx, 0, to->vz - from->vz, 0};

    start.vy += 0x96 - b->unk206;
    D_800CDD38 = 0;
    return func_80059A3C(&start, &ray, 3, 0);
}

/* Could he hang there?  Puts him at the right distance from the edge and at its height. */
static s32 pc_hangs_at(Pl *b, VECTOR *at, s32 heading, s32 side)
{
    VECTOR next;
    s32 by, under;

    by = pc_edge_ahead(b, at, heading, &under);
    if (by <= 0 || under < 40 || under > 160) /* none, or another ledge, higher or lower */
    {
        return 0;
    }
    pc_ahead(at, at, heading, by - LEDGE_AWAY);
    at->vy += under - 100;
    if (pc_edge_ahead(b, at, heading, &under) < LEDGE_AWAY - 40)
    {
        return 0;
    }
    /* and go on from there, along that edge */
    pc_ahead(&next, at, heading + side, 0x78);
    by = pc_edge_ahead(b, &next, heading, &under);
    return by >= LEDGE_AWAY - 40 && by <= LEDGE_AWAY + 60 && !pc_wall_between(b, at, &next);
}

/* Looks for the ledge round the corner; side is the way he goes, a quarter turn to the left or to the right. */
static s32 pc_find_corner(Pl *b, s32 side)
{
    VECTOR at, place;
    s32 heading = b->unk23E & 0xFFF;
    s32 way = side > 0 ? 1 : -1;
    s32 saved[4] = {D_800CDC24, D_800CDC28, D_800CDE04, D_800CDD64};
    void *level = D_800CCF98;
    s32 edge, under, turn, by, inside, found = 0;

    at.vx = b->unk1E4;
    at.vy = b->unk1E8;
    at.vz = b->unk1EC;
    D_800CDD64 = 0; /* no script is to hear of these rays */
    edge = pc_edge_ahead(b, &at, heading, &under);
    pc_ahead(&place, &at, heading + side, 240);
    inside = pc_wall_between(b, &at, &place);
    if (inside != 0)
    {
        /* as he would face that wall */
        inside = func_80042D9C((s16 *)func_80058A8C(D_800CDE04, D_800CDC24, D_800CDC28, (Tri *)inside)) + 0x800 - heading;
        inside = way * func_80041810(inside & 0xFFF, 0, 0x1000);
        edge = inside >= 0x80 && inside <= 0x680 ? edge : 0;
    }
    if (edge > 0)
    {
        for (turn = inside != 0 ? inside : 0x80; turn <= 0x680 && !found; turn += inside != 0 ? 0x1000 : 0x80)
        {
            /* round the outside of a corner, about the edge in front of him */
            for (by = 0; by <= 240 && !found && inside == 0; by += 40)
            {
                pc_ahead(&place, &at, heading, edge);
                pc_ahead(&place, &place, heading + side, by);
                pc_ahead(&place, &place, heading - way * turn, -LEDGE_AWAY);
                if (pc_hangs_at(b, &place, heading - way * turn, side) && !pc_wall_between(b, &at, &place))
                {
                    pc_corner.turn = -way * turn;
                    found = 1;
                }
            }
            /* or into the inside of one */
            for (by = 0; by <= 160 && !found && inside != 0; by += 40)
            {
                pc_ahead(&place, &at, heading + side, -by);
                if (pc_hangs_at(b, &place, heading + way * turn, side) && !pc_wall_between(b, &at, &place))
                {
                    pc_corner.turn = way * turn;
                    found = 1;
                }
            }
        }
    }
    if (found)
    {
        pc_corner.from = pc_corner.last = at;
        pc_corner.to = place;
        pc_corner.heading = heading;
        pc_corner.left = CORNER_TIME;
    }
    D_800CDC24 = saved[0];
    D_800CDC28 = saved[1];
    D_800CDE04 = saved[2];
    D_800CDD64 = saved[3];
    D_800CCF98 = level;
    return found;
}

/* One step round the corner he is at; 0 when he is at none. */
static s32 pc_round_corner(Pl *b)
{
    VECTOR pivot, place;
    s32 done, heading;

    if (pc_corner.left == 0)
    {
        return 0;
    }
    if (PAD->unk90 != 5 || D_800CCD08 != 0 || b->unk1F4 != pc_corner.last.vx || b->unk1F8 != pc_corner.last.vy ||
        b->unk1FC != pc_corner.last.vz)
    {
        pc_corner.left = 0; /* something else has moved him */
        return 0;
    }
    pc_corner.left = b->unk298 == 0x22 ? 0 : pc_corner.left - 1; /* he climbs up from the end */
    done = CORNER_TIME - pc_corner.left;
    heading = pc_corner.heading + pc_corner.turn * done / CORNER_TIME;
    /* about the edge in front of him, which goes from the one place's to the other's */
    pc_ahead(&pivot, &pc_corner.from, pc_corner.heading, LEDGE_AWAY);
    pc_ahead(&place, &pc_corner.to, pc_corner.heading + pc_corner.turn, LEDGE_AWAY);
    pivot.vx += (place.vx - pivot.vx) * done / CORNER_TIME;
    pivot.vy = pc_corner.from.vy + (pc_corner.to.vy - pc_corner.from.vy) * done / CORNER_TIME;
    pivot.vz += (place.vz - pivot.vz) * done / CORNER_TIME;
    pc_ahead(&place, &pivot, heading, -LEDGE_AWAY);
    if (pc_corner.left == 0)
    {
        place = pc_corner.to;
    }
    b->unk1E4 = b->unk1F4;
    b->unk1E8 = b->unk1F8;
    b->unk1EC = b->unk1FC;
    b->unk1F4 = place.vx;
    b->unk1F8 = place.vy;
    b->unk1FC = place.vz;
    b->unk224 = b->unk228 = b->unk22C = 0;
    pc_corner.last = place;
    D_800CCD34 = heading & 0xFFF;
    b->unk23E = D_800CCD34;
    D_800CCDAC = 0;
    D_800CCDB8 = 0;
    return 1;
}
#endif

/* Per-frame update of the player: collide the body, handle climbing walls, set the body size, then move and draw. */
void func_8004AB10(u8 *arg)
{
    Pl *b = (Pl *)arg;
    VECTOR zero = {0, 0, 0, 0}; // unused, but the original copies it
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
#ifdef PLATFORM_PC
    s32 ground;
#endif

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
#ifdef PLATFORM_PC
    ground = b->unkD0;
#endif
    D_800CCCE4 = 0;
    D_800CCCEC = 0;
#ifdef PLATFORM_PC
    if (pc_round_corner(b))
    {
    }
    else
#endif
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
#ifdef PLATFORM_PC
                    b->unkD0 = ground; /* not the ledge itself, which would make him let go */
                    if (side != 0 && pc_find_corner(b, side))
                    {
                        D_800CCDAC = 0;
                    }
                    else
#endif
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
    func_80046828((PlayerEntity *)b);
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
        func_80092290((struct PlayerEntity *)p);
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
    func_8004BE8C((struct PlayerEntity *)p);
}

extern s32 D_800CCD14;
s32 D_800CCDBC;
s32 D_800CCDC0;
s32 D_800CCDC4;
s32 D_800CCDC8;

extern EntityClass D_800C1CB0[];
extern AnimationMarker D_800CDC88;

#define class_marker(entity, i)                                                                                        \
    ((i) < D_800C1CB0[(entity)->class_index].marker_count                                                              \
         ? &((AnimationRecord *)D_801F28E0)[D_800C1CB0[(entity)->class_index].markers_start + (i)].marker              \
         : &D_800CDC88)

/* What an entity does by itself every frame (its think function until a script gives it another), as far as the bits of `behaviour`
   ask for it.  One that is too far from the player or from home goes away; then its animation with what its class's markers start,
   its senses, the ledge and the water's edge it stops at, and its turns towards its targets.  Whatever changes tells the entity's
   scripts: func_800407BC, with the contacts of the frame before. */
void func_8004BE8C(PlayerEntity *entity)
{
    s32 before[4];
    s32 range;
    s32 old_contacts, player_distance, home_distance, stays, index;
    s32 value; /* a marker's frame, a pitch, a heading, a turn */
    s32 turn, difference, speed, angle, pull, old_frame;
    ClassSocket *socket;

    old_contacts = entity->contacts;
    before[TOUCHED_FLAGS] = entity->contact_flags;
    before[TOUCHED_FLOOR] = entity->floor_face;
    before[TOUCHED_WALL] = entity->wall_face;
    before[TOUCHED_RIDDEN] = entity->ridden_face;
    entity->contacts = 0;
    player_distance = entity->player_distance_squared;
    home_distance = func_80041AA4((s32 *)&entity->home_position, (s32 *)&GAME->player->position);
    /* how far the player may be: a piece of the scenery (`stays`) as far as its level is drawn, others what their class says */
    if (entity->model && entity->model->solid && entity->spawn_entry && entity->spawn_entry->unlimited)
    {
        stays = 1;
        range = entity->level->draw_distance + 2816 + entity->radius;
    }
    else
    {
        stays = 0;
        if (entity->class_index >= 0)
        {
            range = D_800C1CB0[entity->class_index].active_range;
        }
        else
        {
            range = 7000;
        }
    }
    if (entity->spawn_entry && func_80057D9C(entity->spawn_entry, AT_DISTANCE))
    {
        range = func_80057D9C(entity->spawn_entry, AT_DISTANCE);
    }
    func_80040780(&range, -32700, 32700);
    if (!entity->in_view_space && !entity->parent && entity->home_position.vy != NO_HOME_YET && (!D_800CCD14 || !stays))
    {
        /* it fell or rose too far: it does not come back */
        if (MAGNITUDE(entity->position.vy - entity->home_position.vy) > 16384)
        {
            if (!(entity->behaviour & ACT_STAY))
            {
                if (entity->spawn_entry && entity->spawn_entry->spawn_time == 0)
                {
                    entity->spawn_entry->spawn_time = NEVER_AGAIN;
                }
                if (entity != GAME->camera->watched)
                {
                    func_8003FBF8(entity, 0);
                }
                func_8006371C(entity, EVENT_TOO_FAR, 1);
                return;
            }
            func_8006371C(entity, EVENT_TOO_FAR, 1);
        }
        /* the player and its home are both too far */
        if (range * range < player_distance && range * range < home_distance)
        {
            if (!(entity->behaviour & ACT_STAY) && entity != GAME->camera->watched)
            {
                func_8006371C(entity, EVENT_TOO_FAR, 0);
                func_8003FBF8(entity, 0);
                return;
            }
            func_8006371C(entity, EVENT_TOO_FAR, 0);
        }
    }
    if (entity->probe_reach)
    {
        func_8005B520(entity->rotation.vx, entity->rotation.vy, entity->rotation.vz, entity->probe_reach,
                      (s32)&entity->velocity);
    }

    /* the animation */
    if (entity->behaviour & ACT_ANIMATE)
    {
        old_frame = entity->frame;
        if (entity->class_index < 0)
        {
            func_8009B3A0();
        }
        else if (entity->animation_rate == 1)
        {
            if (entity->animation == 14)
            {
                func_8007AC6C((ActState *)entity, entity->animation, func_8007B388((ActState *)entity, 14), 256);
            }
            else
            {
                func_8007AC6C((ActState *)entity, entity->animation,
                              func_8007B388((ActState *)entity, entity->animation),
                              func_8007B3B8((ActState *)entity, entity->animation));
            }
        }
        else
        {
            if (entity->animation == 14)
            {
                func_8007AB54((ActState *)entity, entity->animation, func_8007B388((ActState *)entity, 14), 256);
            }
            else
            {
                func_8007AB54((ActState *)entity, entity->animation,
                              func_8007B388((ActState *)entity, entity->animation),
                              func_8007B3B8((ActState *)entity, entity->animation));
            }
        }
        /* begun again, as in func_8004D3C4; the markers below ask only for the frame it is at */
        if (entity->frame < old_frame)
        {
            old_frame = 0;
        }
        for (index = 0; index < 8; index++)
        {
            s32 second_socket = -1000 * 256; /* a frame over 1000 is the second socket's */

            value = D_800C1CB0[entity->class_index].markers[index] * 256;
            if (value <= 0)
            {
                break;
            }
            if (entity->frame == value || entity->frame == value + second_socket)
            {
                SVECTOR offset;

                socket = &D_800C1CB0[entity->class_index].sockets[entity->frame == value ? 0 : 1];
                offset.vx = socket->x;
                offset.vy = socket->y;
                offset.vz = socket->z;
                (PlayerEntity *)func_8008E160(entity, socket->weapon, entity->shot_joint, &offset);
            }
        }
        for (index = 0; index < 32; index++)
        {
            value = class_marker(entity, index)->frame * 256;
            if (value == 0)
            {
                break;
            }
            if (entity->frame == value)
            {
                if (class_marker(entity, index)->parameter > 255)
                {
                    func_80078260(entity, func_8007798C(),
                                  class_marker(entity, index)->parameter | func_8004D378((u8 *)entity));
                }
                else
                {
                    func_80078204((Pl *)entity, func_80077904(), class_marker(entity, index)->parameter);
                }
            }
        }
    }

    /* does it see the player? near enough, and within the angle to both sides, up and down */
    if (entity->behaviour & ACT_SEE)
    {
        s32 sight = 0;

        angle = 1024;
        if (entity->class_index >= 0)
        {
            sight = D_800C1CB0[entity->class_index].sight_range;
            angle = D_800C1CB0[entity->class_index].sight_angle;
            sight *= sight;
        }
        turn = func_80041C48(entity->position.vx - GAME->player->position.vx,
                             entity->position.vz - GAME->player->position.vz);
        if (player_distance < sight + entity->sight_extra &&
            MAGNITUDE(func_80041810(entity->rotation.vy, turn, 4096)) < angle)
        {
            value = func_80041C48(
                (entity->position.vx - GAME->player->position.vx) * (entity->position.vx - GAME->player->position.vx) +
                    (entity->position.vz - GAME->player->position.vz) *
                        (entity->position.vz - GAME->player->position.vz),
                (entity->position.vy - GAME->player->position.vy) * (entity->position.vy - GAME->player->position.vy));
            if (MAGNITUDE(func_80041810((entity->rotation.vx + entity->sight_pitch - 1024) & 4095, value, 4096)) <
                    angle ||
                MAGNITUDE(func_80041810((entity->rotation.vx + entity->sight_pitch + 1024) & 4095, value, 4096)) <
                    angle)
            {
                func_800407BC((u8 *)entity, old_contacts, SENSE_SEES, EVENT_SEES);
            }
        }
        if (!(entity->contacts & SENSE_SEES))
        {
            func_800407BC((u8 *)entity, old_contacts, SENSE_SEES_NOT, EVENT_SEES_NOT);
        }
    }
    /* is the player or another entity near? */
    if (entity->behaviour & (ACT_ANYBODY_NEAR | ACT_NEAR))
    {
        s32 near_distance = entity->near_extra;
        PlayerEntity *near_one;

        if (entity->class_index >= 0)
        {
            near_distance += D_800C1CB0[entity->class_index].near_range * D_800C1CB0[entity->class_index].near_range;
        }
        if (entity->behaviour & ACT_NEAR)
        {
            near_one = (PlayerEntity *)func_8005EFD4((Pl *)entity, (s32)GAME->active_entities, KIND_PLAYER | KIND_SHOT,
                                                     near_distance * 2);
        }
        else if (entity->behaviour & ACT_ANYBODY_NEAR)
        {
            near_one = (PlayerEntity *)func_8005EFD4((Pl *)entity, (s32)GAME->active_entities,
                                                     KIND_PLAYER | KIND_ENEMY | KIND_SHOT, near_distance * 2);
        }
        else
        {
            near_one = 0;
        }
        if (player_distance < near_distance || near_one)
        {
            func_800407BC((u8 *)entity, old_contacts, SENSE_NEAR, EVENT_NEAR);
        }
        else
        {
            func_800407BC((u8 *)entity, old_contacts, SENSE_NOT_NEAR, EVENT_NOT_NEAR);
        }
    }
    /* is the player near? */
    if (entity->behaviour & ACT_PLAYER_NEAR)
    {
        s32 near_distance = entity->near_extra;

        if (entity->class_index >= 0)
        {
            near_distance += D_800C1CB0[entity->class_index].near_range * D_800C1CB0[entity->class_index].near_range;
        }
        if (player_distance < near_distance)
        {
            func_800407BC((u8 *)entity, old_contacts, SENSE_PLAYER_NEAR, EVENT_PLAYER_NEAR);
        }
        else
        {
            func_800407BC((u8 *)entity, old_contacts, SENSE_PLAYER_NOT_NEAR, EVENT_PLAYER_NOT_NEAR);
        }
    }
    /* back from ledges, slopes and the kinds of ground it must not enter */
    if (entity->behaviour & ACT_LEDGES)
    {
        s32 bad = entity->other_floor_face;

        if (bad)
        {
            bad = (NULLSAFE(LevelFace *, (LevelFace *)func_800589CC(entity, TOUCHED_OTHER_FLOOR))->ground & GROUND_KIND) == GROUND_EDGE;
            if (!bad)
            {
                bad =
                    (NULLSAFE(LevelFace *, (LevelFace *)func_800589CC(entity, TOUCHED_OTHER_FLOOR))->ground & GROUND_KIND) == GROUND_DEADLY;
            }
            if (!bad)
            {
                bad = NULLSAFE(LevelFace *, (LevelFace *)func_800589CC(entity, TOUCHED_OTHER_FLOOR))->normal_y < 3150;
            }
        }

        if (MAGNITUDE(entity->position.vy - entity->safe_position.vy) > 200 || bad ||
            (MAGNITUDE(entity->position.vy - entity->bound_y) > 200 && entity->middle.vy == 0))
        {
            func_8004BB00((Actor *)entity, before);
            func_800407BC((u8 *)entity, old_contacts, SENSE_LEDGE, EVENT_LEDGE);
        }
        else
        {
            func_800407BC((u8 *)entity, old_contacts, SENSE_NO_LEDGE, EVENT_NO_LEDGE);
        }
    }
    /* a swimmer: back when it left the water */
    if (entity->behaviour & ACT_SWIM)
    {
        s32 height = func_8006F2F4(entity->position.vx, entity->position.vz);

        if (height < 1048575)
        {
            entity->surface_height = height;
        }
        if (entity->position.vy <= entity->surface_height)
        {
            func_8004BB00((Actor *)entity, before);
            func_800407BC((u8 *)entity, old_contacts, SENSE_OUT_OF_WATER, EVENT_OUT_OF_WATER);
        }
        else
        {
            func_800407BC((u8 *)entity, old_contacts, SENSE_IN_WATER, EVENT_IN_WATER);
        }
    }

    /* the body turns to its target: by a part of the way each frame, then by a third of the rest */
    if (entity->behaviour & ACT_TURN)
    {
        switch ((s32)entity->track.entity)
        {
            case 0:
                value = func_80041C48(entity->position.vx - entity->track.x, entity->position.vz - entity->track.z);
                break;
            case 1:
                value = entity->track.y;
                break;
            default:
                value = func_80041C48(entity->position.vx - entity->track.entity->position.vx,
                                      entity->position.vz - entity->track.entity->position.vz);
                if (GAME->contact_damage_on != 0 && entity->contact_damage != 0)
                {
                    if ((GAME->frames & 31) == 0)
                    {
                        D_800CCDBC = rand() % 1024 - 512;
                    }
                    value = (value + D_800CCDBC) & 4095;
                }
                break;
        }
        speed = entity->track.speed;
        if (speed == 0)
        {
            speed = 8;
        }
        difference = func_80041810(value, entity->rotation.vy, 4096);
        turn = difference / speed;
        if (turn != 0)
        {
            entity->rotation.vy = (entity->rotation.vy + turn) & 4095;
            func_800407BC((u8 *)entity, old_contacts, SENSE_TURNS, EVENT_TURNS);
        }
        else
        {
            turn = difference / 3;
            if (turn != 0)
            {
                entity->rotation.vy = (entity->rotation.vy + turn) & 4095;
            }
            else
            {
                entity->rotation.vy = value;
            }
            func_800407BC((u8 *)entity, old_contacts, SENSE_TURNED, EVENT_TURNED);
        }
        func_8004BE14((u8 *)entity);
    }
    /* the same, up and down as well */
    if (entity->behaviour & ACT_TURN_ALL)
    {
        s32 pitch, heading;

        func_8004BBC8((u8 *)entity, (u8 *)entity->track.entity, (s32 *)(VECTOR *)&entity->track.x, &pitch, &heading,
                      &D_800CCDC0);
        speed = entity->track.speed;
        if (speed == 0)
        {
            speed = 8;
        }
        difference = func_80041810(heading, entity->rotation.vy, 4096);
        turn = difference / speed;
        if (turn != 0)
        {
            value = func_80041810(-pitch & 4095, entity->rotation.vx, 4096) / speed;
            entity->rotation.vy = (entity->rotation.vy + turn) & 4095;
            entity->rotation.vx = (entity->rotation.vx + value) & 4095;
            func_800407BC((u8 *)entity, old_contacts, SENSE_TURNS, EVENT_TURNS);
        }
        else
        {
            turn = difference / 3;
            if (turn != 0)
            {
                entity->rotation.vy = (entity->rotation.vy + turn) & 4095;
            }
            else
            {
                entity->rotation.vy = heading & 4095;
            }
            if (entity->rotation.vx != -pitch)
            {
                difference = func_80041810(-pitch & 4095, entity->rotation.vx, 4096);
                value = difference / speed;
                if (value != 0)
                {
                    entity->rotation.vx = (entity->rotation.vx + value) & 4095;
                }
                else
                {
                    value = difference / 3;
                    if (value != 0)
                    {
                        entity->rotation.vx = (entity->rotation.vx + value) & 4095;
                    }
                    else
                    {
                        entity->rotation.vx = -pitch & 4095;
                    }
                }
            }
            func_800407BC((u8 *)entity, old_contacts, SENSE_TURNED, EVENT_TURNED);
        }
        func_8004BE14((u8 *)entity);
    }
    /* the joint it aims with */
    if (entity->behaviour & ACT_AIM)
    {
        s32 pitch, heading;

        entity->position.vy += entity->eye_height;
        func_8004BBC8((u8 *)entity, (u8 *)entity->aim.entity, (s32 *)(VECTOR *)&entity->aim.x, &pitch, &heading,
                      &D_800CCDC4);
        entity->position.vy -= entity->eye_height;
        speed = entity->aim.speed;
        if (speed == 0)
        {
            speed = 8;
        }
        if (GAME->contact_damage_on != 0 && entity->contact_damage != 0)
        {
            if ((GAME->frames & 31) == 0)
            {
                D_800CCDC4 = rand() % 1024 - 512;
            }
            heading = (heading + D_800CCDC4) & 4095;
        }
        turn = func_80041810(-heading & 4095, (entity->aim_turn_y - entity->rotation.vy) & 4095, 4096) / speed;
        if (turn != 0)
        {
            value = func_80041810(-pitch & 4095, (entity->aim_turn_x - entity->rotation.vx) & 4095, 4096) / speed;
            entity->aim_turn_y = (entity->aim_turn_y + turn) & 4095;
            entity->aim_turn_x = (entity->aim_turn_x + value) & 4095;
            func_800407BC((u8 *)entity, old_contacts, SENSE_AIMS, EVENT_AIMS);
        }
        else
        {
            entity->aim_turn_y = (entity->rotation.vy - heading) & 4095;
            entity->aim_turn_x = (entity->rotation.vx - pitch) & 4095;
            func_800407BC((u8 *)entity, old_contacts, SENSE_AIMED, EVENT_AIMED);
        }
        func_8004BE14((u8 *)entity);
    }
    /* the head; it starts from the body's turn, not from its own */
    if (entity->behaviour & ACT_LOOK)
    {
        s32 pitch, heading;

        entity->position.vy += entity->eye_height;
        func_8004BBC8((u8 *)entity, (u8 *)entity->look.entity, (s32 *)(VECTOR *)&entity->look.x, &pitch, &heading,
                      &D_800CCDC8);
        entity->position.vy -= entity->eye_height;
        speed = entity->look.speed;
        if (speed == 0)
        {
            speed = 8;
        }
        turn = func_80041810(-heading & 4095, (entity->look_turn.vy - entity->rotation.vy) & 4095, 4096) / speed;
        if (turn != 0)
        {
            value = func_80041810(-pitch & 4095, (entity->look_turn.vx - entity->rotation.vx) & 4095, 4096) / speed;
            entity->look_turn.vy = (entity->body_turn.vy + turn) & 4095;
            entity->look_turn.vx = (entity->body_turn.vx + value) & 4095;
            func_800407BC((u8 *)entity, old_contacts, SENSE_LOOKS, EVENT_LOOKS);
        }
        else
        {
            entity->look_turn.vy = (entity->rotation.vy - heading) & 4095;
            entity->look_turn.vx = (entity->rotation.vx - pitch) & 4095;
            func_800407BC((u8 *)entity, old_contacts, SENSE_LOOKED, EVENT_LOOKED);
        }
        func_8004BE14((u8 *)entity);
    }
    /* it hovers at a height */
    if (entity->behaviour & ACT_HOVER)
    {
        pull = (entity->position.vy - entity->as.hovering.height) * 2500 / 4096;
        if (MAGNITUDE(pull) > 50)
        {
            entity->velocity.vy -= pull;
            func_80040780((s32 *)&entity->velocity.vy, -60, 60);
        }
        else
        {
            entity->velocity.vy -= pull >= 0 ? 1 : -1;
            func_80040780((s32 *)&entity->velocity.vy, -10, 10);
        }
    }
}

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
