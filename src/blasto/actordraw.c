/*
 * actordraw.c: actor and bonus drawing with the GTE.
 */

#include "include_asm.h"
#include "actordraw.h"

static inline Hdr16 *Parent(Hdr16 *h)
{
    return h - 1;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800942EC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80094430);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800944B8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800945B4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_8009465C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80094714);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_8009497C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800949C0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80094EA8);

s32 func_80094F4C(void)
{
    script->result = func_8008CD6C();
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80094F70);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800957BC);

s32 func_80095800(void)
{
    func_8008B988(D_800CDC64 - 1, ARG(0));
    return 2;
}

s32 func_80095830(void)
{
    Rect3 r;
    r.x = ARG(1);
    r.y = ARG(2);
    r.z = ARG(3);
    script->result = func_8008E160(0, ARG(0), 0, &r);
    return 2;
}

s32 func_80095888(void)
{
    func_8008BAC8(D_800CDC64 - 1, ARG(0));
    return 2;
}

s32 func_800958B8(void)
{
    s16 r;

    if (Parent(D_800CDC64) != 0)
    {
        r = func_800945B4(((Actor *)D_800CDC64)->unk54->unk1E);
        if (r >= 2 && (r < 6 || r == 7))
        {
            func_8008BAC8(Parent(D_800CDC64), r);
        }
    }
    return 2;
}

s32 func_80095930(void)
{
    Actor *a = (Actor *)D_800CDC64;
    Node *n;
    void *r = func_8003DEC4(func_80063918(&a->unk54->unk1C, 0x1F80000C));

    script->result = (s32)r;
    if ((void *)a->unk54 == r)
    {
        script->result = 0;
        return 2;
    }
    if (script->result == 0)
    {
        return 2;
    }
    n = D_800CDC9C->unk48;
    if (n != 0)
    {
        do
        {
            if (n->unk64 != (void *)script->result)
            {
                n = n->next;
            }
            else
            {
                script->result = (s32)n;
                break;
            }
        } while (n != 0);
    }
    return 2;
}

s32 func_800959F4(void)
{
    Actor *a = (Actor *)D_800CDC64;
    SVECTOR v;
    MATRIX m;
    long flag;

    PushMatrix();
    RotMatrixZYX(&a->unk22C, &m);
    m.t[2] = 0;
    m.t[1] = 0;
    m.t[0] = 0;
    SetTransMatrix(&m);
    SetRotMatrix(&m);
    v.vx = a->unk3F8;
    v.vy = a->unk3FC;
    v.vz = a->unk400;
    RotTrans(&v, &a->unk3E8, &flag);
    PopMatrix();
    return 2;
}

s32 func_80095A88(void)
{
    return 2;
}

void func_80095A90(s32 a0, SVECTOR *v, s32 a2, VECTOR *out, s32 a4)
{
    MATRIX m;
    long flag;

    PushMatrix();
    func_8004FD0C(a0, &m, a4);
    SetRotMatrix(&m);
    if (a2 == 0)
    {
        m.t[2] = 0;
        m.t[1] = 0;
        m.t[0] = 0;
    }
    SetTransMatrix(&m);
    RotTrans(v, out, &flag);
    PopMatrix();
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80095B34);

s32 func_80095C48(void)
{
    s32 r = 0;
    if (D_800CCE34 != 0 || func_80052BB8() != 0)
    {
        r = 1;
    }
    script->result = r;
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80095C94);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80095D6C);

s32 func_800961DC(void)
{
    Actor *a = (Actor *)D_800CDC64;
    s32 t = a->unk38C;
    Hdr16 *base = Parent(D_800CDC64);
    Entity *e = func_8003EDE4(a->unk450, 0x840);
    s32 v;

    if (e != 0)
    {
        v = (t * 0x4B0) >> 12;
        if (v >= 0x15)
        {
            e->unk28 = 0;
        }
        else
        {
            e->unk28 = v * 5 - 0x64;
        }
        e->unk2C = ((t * 0x168) >> 12) - 0x1E;
    }
    func_80095D6C(base, t, 1, (u8 *)base + 0x3F8);
    func_80095D6C(base, t, -1, (u8 *)base + 0x408);
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800962AC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_8009643C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_80096514);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800966DC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/actordraw", func_800969EC);
