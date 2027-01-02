/*
 * actordraw.c: actor and bonus drawing with the GTE.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "actordraw.h"
#include "spadstack.h"
#ifdef PLATFORM_PC
#include "psxpc.h"
#endif

static inline Hdr16 *Parent(Hdr16 *h)
{
    return h - 1;
}

s16 D_800CD542;
s16 D_800CD430;
s16 D_800CD432;
s16 D_800CD436;
s16 D_800CD51E;
s16 D_800CD51C;
s16 D_800CD51A;
s16 D_800CD434;

s32 D_800CD438;
s16 D_800CD540;
s32 D_800CD534;

void func_800942EC(s32 id, s32 a, s32 flags)
{
    s16 n;
    u8 *e;

    if ((u16)(id - 1) < 0x1F)
    {
        n = id;
        e = D_800C42AC + n * 40;
        if (n != 1)
        {
            func_80062E50(func_80062D60(D_800CDC9C->unk54, D_800CD61C, D_800CD554, 0), 1, n);
            if (-e[6] < D_800CD51E)
            {
                D_800CD51E = -e[6];
            }
            D_800CD51C = -2;
            D_800CD534 = 0;
            func_8008B460();
            D_800CD432 = id;
            D_800CD51A = flags & 1;
            if (a == 0)
            {
                D_800CD436 = e[4];
            }
            else
            {
                D_800CD436 = a;
            }
            D_800CD540 = 0x55;
        }
        if ((flags & 2) == 0)
        {
            func_80073464(func_8007798C(), *(s16 *)(e + 0x10), -1, -2);
        }
    }
}

s32 func_80094430(void)
{
    u8 *base = (u8 *)D_800CDC64;
    u8 *e = D_800C42AC + base[0x39C] * 40;
    s32 r = func_8008DED0(base + 0x1E4, base + 0x214, *(s16 *)(e + 2), (*(s32 *)(e + 0x20) & 0x20) ? 1 : 2, 1);

    *(s32 *)(base + 0x44) = r;
    script->result = r != 0;
    return 2;
}
#define FIELD(n, o, t) (*(t *)((u8 *)(n) + (o)))

s32 func_800944B8(void)
{
    s32 min = 0x27BC86AA;
    Node *n = D_800CDC9C->unk48;
    Node *best = 0;
    s32 d;
    s32 i;

    for (; n != 0; n = n->next)
    {
        for (i = 0; i < 3; i++)
        {
            if (n->unk64 != 0 && strcmp((char *)n->unk64 + 0x1C, D_800C4800[i]) == 0 && FIELD(n, 0x3AC, s32) == 0x29A)
            {
                d = func_80041B8C((u8 *)n + 0x1F4, (u8 *)D_800CDC64 + 0x1E4);
                if (d < min)
                {
                    min = d;
                    best = n;
                }
            }
        }
    }
    script->result = (s32)best;
    return 2;
}
s16 func_800945B4(u8 a)
{
    switch (a)
    {
        case 'S':
            return 1;
        case 'N':
            return 7;
        case 'X':
            return 5;
        case 'F':
            return 3;
        case 'H':
            return 4;
        case 'R':
            return 2;
        case 'C':
            return 6;
        case 'M':
            return 8;
        case 'J':
            return 0x18;
        case 'G':
            return 0x19;
        case 'V':
            return 0x13;
        case 'E':
            return 0x14;
        case 'I':
            return 0x16;
        case 'Z':
            return 0x17;
    }
    return 0x29A;
}
s32 func_8009465C(void)
{
    u8 *inner = (u8 *)D_800CDC9C->unk54;
    u8 *p = *(u8 **)(inner + 0x364);

    if (*(s16 *)((u8 *)D_800CDC9C + 0x4E0) != 0)
    {
        if (D_800CD430 != 0)
        {
            D_800CD542 = 0x1F40 - *(u16 *)(inner + 0x3E4);
        }
        else
        {
            D_800CD542 = 0x1770 - *(u16 *)(inner + 0x3E4);
        }
    }
    else
    {
        if (D_800CD430 != 0)
        {
            *(s16 *)(inner + 0x3E4) = 0x1F40;
        }
        else
        {
            *(s16 *)(inner + 0x3E4) = 0x1770;
        }
    }
    D_800CD400 = 0x46;
    if (D_800CD432 != 0)
    {
        D_800CD436 = D_800C42B0[D_800CD432 * 40];
    }
    if (p != 0)
    {
        *(s16 *)(p + 0x396) = 0xBB8;
    }
    return 2;
}

s32 func_80094714(void)
{
    s32 radius;
    s32 flag;
    s32 pos[3];
    DVECTOR sxy;
    s32 otz;
    s32 dx;
    s32 dy;
    s32 i;
    POLY_G3 *p;

    radius = ARG(0);
    flag = radius & 0x80000000;
    if (flag)
    {
        radius &= 0x7FFFFFFF;
    }
    pos[0] = ARG(1);
    pos[1] = ARG(2);
    pos[2] = ARG(3);
    PushMatrix();
    SetRotMatrix(&D_801F4788);
    otz = func_800871A8(pos, NULL, (long *)&sxy);
    if (otz != 0)
    {
        dx = (radius * rsin(0)) >> 12;
        dy = (radius * rsin(0x400)) >> 13;
        i = 0;
        for (; i < 8; i++)
        {
            p = (POLY_G3 *)D_800CDD98;
            setPolyG3((POLY_G3 *)D_800CDD98);
            p->x0 = sxy.vx;
            p->y0 = sxy.vy;
            p->x1 = sxy.vx + dx;
            p->y1 = sxy.vy + dy;
            D_800CDD98 += sizeof(POLY_G3);
            dx = (radius * rsin((i + 1) * 0x200 - 1)) >> 12;
            p->x2 = sxy.vx + dx;
            dy = (radius * rsin(((i + 3) * 0x200 - 1) & 0xFFF)) >> 13;
            p->y2 = sxy.vy + dy;
            if (flag)
            {
                setRGB0(p, 0, 0, 0xF0);
            }
            else
            {
                setRGB0(p, 0xF0, 0xAA, 0);
            }
            setRGB1(p, 0, 0, 0);
            setRGB2(p, 0, 0, 0);
            SetSemiTrans(p, 1);
#ifdef PLATFORM_PC
            psx_exact_glow(&p->x0, 3, 8, &sxy, 2);
#endif
            addPrim((u32 *)D_800CDCC4 + ((otz >> 2) & 0x7FF), p);
        }
    }
    PopMatrix();
}

s32 func_8009497C(void)
{
    SetSpadStack(SPAD_STACK_TOP);
    func_80094714();
    ResetSpadStack();
    return 2;
}
s32 func_800949C0(void)
{
    s32 mode;
    s32 sel;
    s32 snd;
    s32 flag;
    s32 r;
    s32 v;
    s32 x;
    s32 y;
    u8 *self;
    u8 *par;
    u8 *inner;
    u8 *p;

    flag = 1;
    snd = 0;
    self = (u8 *)D_800CDC64;
    script->result = 0x29A;
    mode = ARG(0);
    par = (u8 *)Parent(D_800CDC64);
    if (mode != 0)
    {
        if (mode == 4)
        {
            func_800927A0();
            return 2;
        }
        if (mode == 3)
        {
            sel = *(s16 *)(self + 0x384);
        }
        else
        {
            sel = func_800945B4(((Actor *)self)->unk54->unk1E);
            script->result = sel;
            if (mode == 1)
            {
                func_80073464(0x78666D61, 0x2F, -2, -2);
            }
            return 2;
        }
    }
    else
    {
        sel = func_800945B4(((Actor *)self)->unk54->unk1E);
    }
    switch (sel)
    {
        case 1:
            if (D_800CD434 < 2)
            {
                D_800CD434++;
                func_80062E50(func_80062D60(D_800CDC9C, D_800CD60C, D_800CD5AC, 0), 1, 1);
                D_800CD51C = -D_800C42DA;
            }
            func_800942EC(1, 0, 0);
            script->result = 0x29A;
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
            D_800CD51A = 0;
            script->result = D_800CD432 == sel ? 0x29A : sel;
            func_800942EC(sel, *(s16 *)(par + 0x398), *(s16 *)(par + 0x39A));
            break;
        case 5:
            script->result = sel;
            x = *(s16 *)(par + 0x398);
            y = *(s16 *)(par + 0x39A);
            D_800CD51A = 0;
            func_800942EC(sel, x, y);
            break;
        case 8:
            D_800CD51A = 0;
            script->result = D_800CD432 == sel ? 0x46 : sel;
            func_800942EC(sel, *(s16 *)(par + 0x398), *(s16 *)(par + 0x39A));
            break;
        case 19:
            script->result = 0x29A;
            r = func_8003ED60(par);
            if (r == 2 || (D_800100B8 & 0x80))
            {
                D_800CD430 = 1;
                if (D_800CDC9C->unk4E0 != 0)
                {
                    D_800CD542 = 0x1F40;
                }
                else
                {
                    *(s16 *)((u8 *)D_800CDC9C->unk54 + 0x3E4) = 0x1F40;
                }
            }
            else if (D_800CDC9C->unk4E0 != 0)
            {
                D_800CD542 = (r + 1) * 3000;
            }
            else
            {
                *(u16 *)((u8 *)D_800CDC9C->unk54 + 0x3E4) += (r + 1) * 3000;
                v = *(s16 *)((u8 *)D_800CDC9C->unk54 + 0x3E4);
                if (D_800CD430 != 0 ? v > 0x1F40 : v > 0x1770)
                {
                    *(s16 *)((u8 *)D_800CDC9C->unk54 + 0x3E4) = D_800CD430 != 0 ? 0x1F40 : 0x1770;
                }
            }
done19:
            D_800CD400 = 0x46;
            snd = 0x2F;
            break;
        case 20:
            func_80062D60(D_800CDC9C, D_800CD63C, D_800CD5AC, 0);
            snd = 0x2F;
            if (func_8003ED60(par) == 3)
            {
                D_800CDC9C->unk4E2 += 2;
            }
            else
            {
                D_800CDC9C->unk4E2++;
            }
            script->result = 0x29A;
            break;
        case 21:
            snd = 0x2F;
            script->result = 0x29A;
            break;
        case 24:
            snd = 0x2F;
            script->result = 0x18;
            break;
        case 25:
            p = *(u8 **)((u8 *)D_800CDC9C->unk54 + 0x364);
            if (p == 0)
            {
                goto fail;
            }
            snd = 0x2F;
            script->result = 0x19;
            *(s16 *)(p + 0x396) = 0xBB8;
            break;
        case 22:
            inner = (u8 *)D_800CDC9C->unk54;
            if (*(s16 *)(inner + 0x3E4) <= 0 || (*(s32 *)(inner + 0xC8) & 0x2000))
            {
fail:
                flag = 0;
                script->result = 0x45;
                break;
            }
            func_80062D60(inner, D_800CD644, D_800CD554, 0);
            snd = 0x2F;
            script->result = 0x29A;
            break;
        case 23:
            func_80062D60(D_800CDC9C->unk54, D_800CD64C, D_800CD554, 0);
            snd = 0x2F;
            script->result = 0x29A;
            break;
        default:
            script->result = 0x29A;
            flag = 0;
            break;
    }
    if (!(*(u16 *)(par + 0x39A) & 4))
    {
        if (flag)
        {
            func_8009927C(sel);
        }
        if (snd)
        {
            func_80073464(0x78666D61, snd, -2, -2);
        }
    }
    return 2;
}
s32 func_80094EA8(void)
{
    s32 v;
    u16 cur;
    s16 delta = D_800CD542;
    u8 *inner;
    s32 pad;

    if (D_800CD542 != 0)
    {
        D_800CD400 = 0x46;
    }
    inner = (u8 *)D_800CDC9C->unk54;
    cur = *(u16 *)(inner + 0x3E4);
    D_800CD542 = 0;
    *(u16 *)(inner + 0x3E4) = cur + delta;
    v = *(s16 *)((u8 *)D_800CDC9C->unk54 + 0x3E4);
    if (D_800CD430 != 0)
    {
        if (v < 0x1F41)
        {
            return 2;
        }
    }
    else if (v < 0x1771)
    {
        return 2;
    }
    *(s16 *)((u8 *)D_800CDC9C->unk54 + 0x3E4) = D_800CD430 != 0 ? 0x1F40 : 0x1770;
    return 2;
}

s32 func_80094F4C(void)
{
    script->result = func_8008CD6C();
    return 2;
}

#include <inline_c.h>

#define RING_G(off)  (*(s32 *)((u8 *)D_800CDC9C + (off)))
#define RING_SP(off) (*(s32 *)(SCRATCHPAD_ADDR(0) + (off)))

extern u8 *D_800CDD98;

/* Draw the pulsing energy ring: an inner fan of triangles and an outer band of quads. */
s32 func_80094F70(void)
{
    SVECTOR v[3];
    s32 sz[3];
    s32 sxyA[3];
    s32 sxyB[3];
    s32 cx;
    s32 cy;
    s32 cz;
    s32 zoff;
    s32 pulse;
    s32 tri;
    s32 spread;
    s32 radius;
    s32 i;
    s32 jitter;
    s32 flip;
    s32 r1;
    s32 g1;
    s32 b1;
    s32 r2;
    s32 g2;
    s32 b2;
    s32 col1;
    s32 col2;
    s32 h;
    s32 acc;
    s32 ang;
    s32 old;
    s32 c;
    s32 *prev;
    s32 *cur;
    POLY_G3 *g3;
    POLY_G4 *g4;

    flip = 0;
    PushMatrix();
    acc = 0;
    SetRotMatrix(&D_801F4788);
    SetTransMatrix(&D_801F4788);
    radius = RING_SP(0x08);
    spread = RING_SP(0x24);
    col2 = RING_SP(0x40);
    col1 = RING_SP(0x5C);
    cx = RING_SP(0x78) - RING_G(0x14);
    cy = RING_SP(0x94) - RING_G(0x18);
    cz = RING_SP(0xB0) - RING_G(0x1C);
    zoff = RING_SP(0xCC);
    h = RING_SP(0xE8);
    if (h < 0)
    {
        jitter = -h;
        h = 0;
    }
    else
    {
        jitter = 0;
    }
    pulse = RING_SP(0x104) * 2;
    v[0].vx = cx;
    v[0].vy = cy - h;
    v[0].vz = cz;
    v[1].vy = cy;
    v[2].vy = cy + h;
    tri = 0;
    ang = 0;
    if ((u32)col1 >= 0x100)
    {
        r1 = (u32)col1 >> 24;
        g1 = (col1 >> 16) & 0xFF;
        b1 = (col1 >> 8) & 0xFF;
    }
    else
    {
        b1 = col1;
        g1 = col1;
        r1 = col1;
    }
    if ((u32)col2 >= 0x100)
    {
        r2 = (u32)col2 >> 24;
        g2 = (col2 >> 16) & 0xFF;
        b2 = (col2 >> 8) & 0xFF;
    }
    else
    {
        b2 = col2;
        g2 = col2;
        r2 = col2;
    }
    for (i = 0; i <= 16; i++)
    {
        ang += 0x100;
        if (ang > 0x1000)
        {
            ang -= 0x1000;
        }
        v[1].vx = cx + rcos(ang) * radius / 4096;
        v[1].vz = cz + rsin(ang) * radius / 4096;
        v[2].vz = v[1].vz + (((v[1].vz - cz) * spread * 0x28) >> 12);
        v[2].vx = v[1].vx + (((v[1].vx - cx) * spread * 0x28) >> 12);
        if (jitter != 0)
        {
            v[1].vy = cy - rand() % jitter;
        }
        gte_ldv3c(v);
        gte_rtpt();
        flip = !flip;
        gte_stsxy3c(flip ? sxyA : sxyB);
        prev = flip ? sxyB : sxyA;
        cur = flip ? sxyA : sxyB;
        if (i != 0)
        {
            gte_stsz3c(sz);
            old = tri;
            acc += pulse;
            if (acc > 0x100)
            {
                acc -= 0x100;
            }
            if (acc <= 0x80)
            {
                tri = acc;
            }
            else
            {
                tri = 0x100 - acc;
            }
            if (col1 != 0 && sz[1] != 0)
            {
                g3 = (POLY_G3 *)D_800CDD98;
                setlen(g3, 6);
                ((POLY_G3 *)D_800CDD98)->code = 0x30;
                D_800CDD98 += sizeof(POLY_G3);
                *(s32 *)&g3->x0 = prev[1];
                *(s32 *)&g3->x1 = cur[1];
                *(s32 *)&g3->x2 = prev[0];
#ifdef PLATFORM_PC
                psx_exact_copy(&g3->x0, &prev[1]);
                psx_exact_copy(&g3->x1, &cur[1]);
                psx_exact_copy(&g3->x2, &prev[0]);
#endif
                if (pulse != 0)
                {
                    setRGB2(g3, 0, 0, 0);
                    c = (col1 * old * 0x28) >> 12;
                    setRGB0(g3, c, c, c);
                    c = (col1 * tri * 0x28) >> 12;
                    setRGB1(g3, c, c, c);
                }
                else if (col1 >= 0x100 && (col1 & 1))
                {
                    setRGB0(g3, 0, 0, 0);
                    setRGB1(g3, 0, 0, 0);
                    setRGB2(g3, r1, g1, b1);
                }
                else
                {
                    setRGB0(g3, r1, g1, b1);
                    setRGB1(g3, r1, g1, b1);
                    setRGB2(g3, 0, 0, 0);
                }
                SetSemiTrans(g3, 1);
                addPrim((u32 *)D_800CDCC4 + (((sz[1] >> 4) - zoff) & 0x7FF), g3);
            }
            if (col2 != 0 && sz[1] != 0)
            {
                g4 = (POLY_G4 *)D_800CDD98;
                setlen(g4, 8);
                ((POLY_G4 *)D_800CDD98)->code = 0x38;
                D_800CDD98 += sizeof(POLY_G4);
                *(s32 *)&g4->x0 = prev[1];
                *(s32 *)&g4->x1 = cur[1];
                *(s32 *)&g4->x2 = prev[2];
                *(s32 *)&g4->x3 = cur[2];
#ifdef PLATFORM_PC
                psx_exact_copy(&g4->x0, &prev[1]);
                psx_exact_copy(&g4->x1, &cur[1]);
                psx_exact_copy(&g4->x2, &prev[2]);
                psx_exact_copy(&g4->x3, &cur[2]);
#endif
                if (pulse != 0)
                {
                    c = (col2 * (0x80 - old) * 0x28) >> 12;
                    setRGB0(g4, c, c, c);
                    c = (col2 * (0x80 - tri) * 0x28) >> 12;
                    setRGB1(g4, c, c, c);
                }
                else if (col2 >= 0x100)
                {
                    setRGB0(g4, r2, g2, b2);
                    setRGB1(g4, r2, g2, b2);
                }
                else
                {
                    setRGB0(g4, r2, g2, b2);
                    setRGB1(g4, r2, g2, b2);
                }
                setRGB2(g4, 0, 0, 0);
                setRGB3(g4, 0, 0, 0);
                SetSemiTrans(g4, 1);
                addPrim((u32 *)D_800CDCC4 + (((sz[1] >> 4) - zoff) & 0x7FF), g4);
            }
        }
    }
    PopMatrix();
}

s32 func_800957BC(void)
{
    SetSpadStack(SPAD_STACK_TOP);
    func_80094F70();
    ResetSpadStack();
    return 2;
}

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
    void *r = func_8003DEC4(func_80063918(&a->unk54->unk1C, SCRATCHPAD_ADDR(0xC)));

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

#define OUT_ARG(i, v)                                                                                                  \
    do                                                                                                                 \
    {                                                                                                                  \
        if (ARGS[i].type == 2)                                                                                         \
        {                                                                                                              \
            *(s16 *)ARGS[i].ptr = (v);                                                                                 \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            *(s32 *)ARGS[i].ptr = (v);                                                                                 \
        }                                                                                                              \
    } while (0)

s32 func_80095B34(void)
{
    VECTOR out;
    SVECTOR v;

    v.vx = ARG(0);
    v.vy = ARG(1);
    v.vz = ARG(2);
    func_80095A90((s32)(D_800CDC64 - 1), &v, ARG(3), &out, 0);
    OUT_ARG(0, out.vx);
    OUT_ARG(1, out.vy);
    OUT_ARG(2, out.vz);
    return 2;
}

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

void func_80095C94(u8 *a, s32 b)
{
    VECTOR out;
    SVECTOR v = D_800CD654;

    if (func_80097FE0() != 0 && D_800CD150 != 0)
    {
        func_80097F9C();
    }
    func_80073464(0x31306C62, 0x27, -2, -2);
    *(s32 *)(a + 0x31C) = b;
    *(s16 *)(a + 0x354) = 0;
    *(s16 *)(a + 0x352) = 0;
    *(s16 *)(a + 0x350) = 0;
    func_80095A90((s32)a, &v, 1, &out, b);
    func_80083C44(2, &out, 0x10, 0);
}
extern void func_8007A8A4();
extern void func_8006371C();

void func_80095D6C(Pushed *a, s32 force, s32 mode, s32 *dir)
{
    Pushed *e;
    s32 d;
    s32 hit;
    s32 h;
    s32 dx;
    s32 dz;
    s32 t;
    s32 lo;
    s32 v;

    d = 0x29A;
    if (a->unk39C < 0xA3)
    {
        return;
    }
    for (e = (Pushed *)D_800CDC9C->unk48; e != NULL; e = e->unk1C)
    {
        hit = 0;
        if (e->unk24 != 0 || !(e->unk110 & 0x4803) || e->unk3E4 <= 0)
        {
            continue;
        }
        h = (a->unk206 >> 2) * 3;
        if ((e->unk1F8 - a->unk1F8 >= 0 ? e->unk1F8 - a->unk1F8 : a->unk1F8 - e->unk1F8) < h)
        {
            dx = dir[0];
            dz = dir[2];
            if (abs(dx) > abs(dz))
            {
                t = a->unk1FC - e->unk1FC;
                lo = a->unk1F4;
                if (lo < dx)
                {
                    if (abs(t) < 3000)
                    {
                        v = e->unk1F4;
                        if (v < dx && lo < v)
                        {
                            d = v - lo;
                            hit = 1;
                            e->unk224 -= mode * ((((40 - ((abs(d) * 0x1040) >> 18)) * force) * 12) >> 12);
                        }
                    }
                }
                else
                {
                    if (abs(t) < 3000)
                    {
                        v = e->unk1F4;
                        if (dx < v && v < lo)
                        {
                            d = v - lo;
                            hit = 1;
                            e->unk224 += mode * ((((40 - ((abs(d) * 0x1040) >> 18)) * force) * 12) >> 12);
                        }
                    }
                }
            }
            else
            {
                t = a->unk1F4 - e->unk1F4;
                lo = a->unk1FC;
                if (lo < dz)
                {
                    if (abs(t) < 3000)
                    {
                        v = e->unk1FC;
                        if (v < dz && lo < v)
                        {
                            d = v - lo;
                            hit = 1;
                            e->unk22C -= mode * ((((40 - ((abs(d) * 0x1040) >> 18)) * force) * 12) >> 12);
                        }
                    }
                }
                else
                {
                    if (abs(t) < 3000)
                    {
                        v = e->unk1FC;
                        if (dz < v && v < lo)
                        {
                            d = v - lo;
                            hit = 1;
                            e->unk22C += mode * ((((40 - ((abs(d) * 0x1040) >> 18)) * force) * 12) >> 12);
                        }
                    }
                }
            }
        }
        if (mode == 1 && hit && abs(d) < 300)
        {
            if (e == (Pushed *)D_800CDC9C->unk54)
            {
                if (D_800CCD08 == 0 && D_800CDC9C->unk4E0 == 0)
                {
                    e->unk3E4 = 0;
                    func_8007A8A4(e, 0xF);
                    func_8004127C(0, 0xF);
                    e->unk2B4 = 0;
                    e->unk22C = 0;
                    e->unk228 = 0;
                    e->unk224 = 0;
                    e->unk384 = 0;
                    func_80095C94((u8 *)e, 0x12);
                }
            }
            else
            {
                func_8006371C(e, 5, a);
                e->unk3E4 = 0;
                func_8006371C(e, 2, a);
            }
        }
    }
}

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
    func_80095D6C((Pushed *)base, t, 1, (s32 *)((u8 *)base + 0x3F8));
    func_80095D6C((Pushed *)base, t, -1, (s32 *)((u8 *)base + 0x408));
    return 2;
}

s32 func_800962AC(void)
{
    u32 c0 = *(u32 *)SCRATCHPAD_ADDR(0x8);
    u32 c1 = *(u32 *)SCRATCHPAD_ADDR(0x24);
    s32 dist = *(s32 *)SCRATCHPAD_ADDR(0x40);
    s32 range = *(s32 *)SCRATCHPAD_ADDR(0x5C);
    s32 ch1 = *(u8 *)SCRATCHPAD_ADDR(0x79);
    s32 ch2 = *(u8 *)SCRATCHPAD_ADDR(0x7A);
    s32 ch0 = *(u8 *)SCRATCHPAD_ADDR(0x78);
    s32 f;
    s32 r;
    s32 g;
    s32 b;
    s32 dr;
    s32 dg;
    s32 db;
    s32 base;
    s32 pad[4];

    if (range != 0)
    {
        f = (dist << 12) / range;
        r = c0 >> 24;
        dr = ((c1 >> 24) - r) * f;
        g = ((s32)c0 >> 16) & 0xFF;
        dg = ((((s32)c1 >> 16) & 0xFF) - g) * f;
        b = ((s32)c0 >> 8) & 0xFF;
        db = ((((s32)c1 >> 8) & 0xFF) - b) * f;
        base = (f * 0xF) >> 12;
        r += dr >> 12;
        g += dg >> 12;
        b += db >> 12;
        func_80087A90(ch0, base + 0x19);
        func_80087A90(ch1, base + 7);
        func_80087A90(ch2, base + 0xA);
        func_80087CB0(ch0, r, g, b);
        func_80087CB0(ch1, r >> 1, g >> 1, b >> 1);
        func_80087CB0(ch2, g, r, b);
    }
    return 2;
}

void func_8009643C(s32 x, s32 y, s32 w, s32 h, s32 shift)
{
    TILE *p = (TILE *)D_800CDD98;

    setlen(p, 3);
    ((TILE *)D_800CDD98)->code = 0x40;
    D_800CDD98 += sizeof(TILE);
    p->x0 = x;
    p->y0 = y;
    p->w = x + w;
    p->h = y + h;
    p->r0 = 0x32 >> shift;
    p->g0 = 0x32 >> shift;
    p->b0 = 0xA0 >> shift;
    SetSemiTrans(p, 1);
    addPrim((s32)D_800CDCC4 + 0x14, p);
}

void func_80096514(void)
{
    u8 *pl;
    s32 a;
    s32 d;
    s32 x;
    s32 y;
    s32 x1;
    s32 x2;
    s32 t;
    s32 u;
    s32 w;

    pl = *(u8 **)((u8 *)D_800CDC9C + 0x58);
    d = D_800CDD42 - D_800CCD34;
    a = *(s16 *)(pl + 0x23C);
    if (*(s32 *)(pl + 0x27C) >= *(s32 *)(pl + 0x1F8) && D_800CCD08 == 0)
    {
        if (d > 0x800)
        {
            x = 0xAB - ((d - 0x1000) >> 5);
        }
        else if (d >= -0x800)
        {
            x = 0xAB - (d >> 5);
        }
        else
        {
            x = 0xAB - ((d + 0x1000) >> 5);
        }
        if (a < 0x801)
        {
            y = 0x30 - (a >> 4);
        }
        else
        {
            y = 0x30 - ((a - 0x1000) >> 4);
        }
        x1 = x + 1;
        func_8009643C(x1, y, 0xA8, 0, 1);
        t = y + 1;
        func_8009643C(x, t, 0, 0xA, 0);
        x2 = x + 0xAA;
        func_8009643C(x2, t, 0, 0xA, 0);
        func_8009643C(x1, y + 0x50, 0xA8, 0, 1);
        u = y + 0x4F;
        func_8009643C(x, u, 0, -0xA, 0);
        func_8009643C(x2, u, 0, -0xA, 0);
        w = x + 0x55;
        func_8009643C(w, y - 1, 0, -0xA, 0);
        func_8009643C(w, y + 0x51, 0, 0xA, 0);
    }
}
s32 func_800966DC(void)
{
    char buf[0x28];
    s32 id;
    s32 t;
    s32 hidden;
    s32 k;
    u8 *c;
    u8 *o;
    u8 *a;
    s32 f;
    s32 n;
    s16 m;

    script->result = 1;
    id = ARG(0);
    t = ARG(1);
    hidden = *(s16 *)((u8 *)D_800CDC9C + 0x164) == 0;
    func_800A1528(D_800C4CE8[0], 1, 0x1400, 1, 1, 1);
    if (id == 1 && hidden)
    {
        c = &D_800C429C[D_800CD434 * 4];
        k = t < 25 ? (t << 14) >> 12 : 100;
        func_800A14BC((c[0] * k * 40) >> 12, (c[1] * k * 40) >> 12, (c[2] * k * 40) >> 12);
        sprintf(buf, D_80035910, D_800CD434 + 1);
        func_800A23B0(0x100, 0x5F, buf, 0);
    }
    else if (id == 0x29A && hidden)
    {
        k = t < 25 ? (t << 14) >> 12 : 100;
        func_800A14BC((k * 9200) >> 12, (k * 2400) >> 12, (k * 2760) >> 12);
        func_800A23B0(0x100, 0x28, D_8003592C, 0);
    }
    else
    {
        f = D_800CDC9C->frame;
        if (D_800CD438 == f)
        {
            D_800CD438 = f + 2;
        }
        else if (D_800CD438 == f + 1)
        {
            D_800CD438 = 0;
            script->result = 0;
        }
        else if (t >= 3)
        {
            D_800CD438 = f;
        }
        if (t == 0x29A)
        {
            o = func_8003F728(0, D_800C4804[id]);
            if (o != 0)
            {
                func_80062D60(o, D_800CD694, D_800CD554, 0);
                *(s16 *)(o + 0x258) = 0x400;
                *(s16 *)(o + 0x254) = 0x400;
                *(s16 *)(o + 0x394) = id;
                *(s16 *)(o + 0x256) = 0x200;
                if (!hidden)
                {
                    *(s16 *)(o + 0x484) = 1;
                }
            }
        }
        else
        {
            a = (u8 *)D_800CDC64;
            if (hidden)
            {
                *(s16 *)(a + 0x474) = 0;
                if (t < 25)
                {
                    m = t * 40;
                    *(s16 *)(a + 0x248) = m;
                    *(s16 *)(a + 0x244) = m;
                    *(s16 *)(a + 0x246) = m >> 1;
                    n = t * 5;
                }
                else
                {
                    n = 0x7D;
                }
                func_800A14BC(n, n * 2, n);
                func_800A23B0(0x100, 0x50, D_800C4820[id], 0);
            }
            else
            {
                *(s16 *)(a + 0x474) = 1;
            }
        }
    }
    return 2;
}

s32 func_800969EC(void)
{
    Node *n = D_800CDC9C->unk48;
    Node *r = 0;
    Hdr16 *want = D_800CDC64 - 1;

    for (; n != 0; n = n->next)
    {
        if (n->unk64 != 0 && strcmp((char *)n->unk64 + 0x1C, D_800CD4B8) == 0 &&
            (FIELD(n, 0x3AC, u8) == 4 || FIELD(n, 0x3AC, u8) == 0x1D) && FIELD(n, 0x58, s32) == 0 &&
            FIELD(n, 0x5C, s32) == 0 && (FIELD(n, 0xC8, s32) & 0x20) == 0)
        {
            r = n;
            if (FIELD(n, 0x54, Hdr16 *) == want)
            {
                break;
            }
        }
    }
    script->result = (s32)r;
    return 2;
}

/* Initialised data (.data) of this file. */
extern const char D_800357AC[];
extern const char D_800357B8[];
extern const char D_800357C4[];
extern char X_800CD4D0[];
extern char X_800CD4D8[];
extern char X_800CD4E0[];
extern char X_800CD4E8[];
extern char X_800CD4EC[];
extern char X_800CD4F4[];
extern char X_800CD4FC[];
extern char X_800CD504[];
extern char X_800CD50C[];
extern char X_800CD514[];
extern char X_800CD634[];
extern const char D_80035840[];
extern const char D_80035860[];
extern const char D_80035880[];
extern const char D_80035898[];
extern const char D_800358BC[];
extern const char D_800358D4[];
extern const char D_800358F0[];
extern char X_800CD624[];
extern char X_800CD62C[];
extern char X_800CD65C[];
extern char X_800CD664[];
extern char X_800CD66C[];
extern char X_800CD674[];
extern char X_800CD67C[];
extern char X_800CD684[];
extern char X_800CD68C[];

#ifdef PLATFORM_PC
/* D_800C4800 (the last entry of D_800C47AC) is read as a list of three names
 * (func_800944B8), running on into D_800C4804, as the PS1 .data
 * does. MSVC would place these apart; grouped sections .data$ad1..3 are merged
 * in name order, so they stay one block. */
#pragma data_seg(".data$ad1")
#endif
s32 D_800C47AC[22] = {(s32)X_800CD514,
                      (s32)X_800CD50C,
                      (s32)X_800CD504,
                      0,
                      (s32)X_800CD4FC,
                      (s32)D_800357C4,
                      0,
                      (s32)D_800357B8,
                      (s32)D_800357AC,
                      0,
                      0,
                      (s32)X_800CD4F4,
                      0,
                      0,
                      (s32)X_800CD4EC,
                      0,
                      (s32)X_800CD4E8,
                      (s32)X_800CD4E0,
                      0,
                      (s32)X_800CD4D8,
                      (s32)X_800CD4D0,
                      (s32)X_800CD634};
#ifdef PLATFORM_PC
#pragma data_seg(".data$ad2")
#endif
s32 D_800C4804[7] = {(s32)X_800CD62C, (s32)X_800CD624, (s32)X_800CD68C, (s32)X_800CD684,
                     (s32)X_800CD67C, (s32)X_800CD674, (s32)X_800CD66C};
#ifdef PLATFORM_PC
#pragma data_seg(".data$ad3")
#endif
char *D_800C4820[9] = {X_800CD664, X_800CD65C, D_800358F0, D_800358D4, D_800358BC,
                       D_80035898, D_80035880, D_80035860, D_80035840};
#ifdef PLATFORM_PC
#pragma data_seg()
#endif
