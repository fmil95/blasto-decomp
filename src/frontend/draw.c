/*
 * draw.c: sprites, ordering tables and the drawing helpers.
 */

#include "draw.h"
#include <inline_c.h>
#include <gtemac.h>
#include <rand.h>
#include "../engine/heap.h"
#include "../engine/script.h"
#include "display.h"
#include "math.h"
#include "particle.h"
#include "texload.h"
#include "text.h"
#include "texture.h"

/* Sprite names, unused by the code that survived. */
const char D_80035B24[] = "EXP_16BW";
const char D_80035B30[] = "FIREGLOW";
const char D_80035B3C[] = "BLSTPLAS";
const char D_80035B48[] = "CHARGING";
const char D_80035B54[] = "FIREBALL";

u32 D_8008388C; /* slots 1-32 in use */
u32 D_80083890; /* slots 33-62 in use */
s32 D_800837AC; /* Sprite list */
s32 D_800837B0;
s32 D_80083894;
s32 D_800838B0;
s32 D_800838B4;
s32 D_800838C0;
s32 D_800838C4;
s32 D_800838C8;
s32 D_800838CC;
s32 D_800838D4;
s32 D_800838DC;

#define ABS(x)   ((x) >= 0 ? (x) : -(x))
#define TEX_W(t) (((t)->info & 0x3C00) == 0x1000 ? (t)->w * 2 : (t)->w)

s32 func_8005718C(s32 a0)
{
    s32 i;
    s32 j;

    i = a0 & 0x3F;
    if (i == 0 || i >= 0x3F)
    {
        return 0;
    }
    j = i - 1;
    if (!(j >= 0x20 ? (1 << (j - 0x20)) & D_80083890 : (1 << j) & D_8008388C))
    {
        return 0;
    }
    return (s32)&D_80086D40[i];
}
s32 func_80057208(s32 a0, s32 a1)
{
    s32 s0;
    s32 p;

    s0 = a1;
    p = func_8005718C(a0);
    if (p == 0)
    {
        return 0;
    }
    *(s32 *)(p + 0x14) = (*(s32 *)(p + 0x14) & -0x3FF0001) | ((s0 & 0x3FF) << 16);
    return 1;
}
void func_80057264(void)
{
    s32 i;

    for (i = 0; i < 0x3E; i++)
    {
        if (i >= 0x20 ? (1 << (i - 0x20)) & D_80083890 : (1 << i) & D_8008388C)
        {
            func_800566B0(func_80056170(D_8007A5BC[D_80086DA4[i][0]].unk0));
        }
    }
    D_8008388C = 0;
    D_80083890 = 0;
    func_80059D78();
    D_800837B0 = 0;
}
void func_8005733C(u8 *a0, u8 *a1)
{
    s32 x;
    s32 y;

    x = *(u8 *)(a0 + 0x1D) + *(s16 *)(a0 + 0x18) * *(u8 *)(a0 + 0x20);
    y = *(u8 *)(a0 + 0x1E) + *(s16 *)(a0 + 0x1A) * *(u8 *)(a0 + 0x1F);
    a1[0xC] = x;
    a1[0xD] = y;
    a1[0x14] = x + *(s16 *)(a0 + 0x18) - 1;
    a1[0x15] = y;
    a1[0x1C] = x;
    a1[0x1D] = y + *(s16 *)(a0 + 0x1A) - 1;
    a1[0x24] = x + *(s16 *)(a0 + 0x18) - 1;
    a1[0x25] = y + *(s16 *)(a0 + 0x1A) - 1;
}
s32 func_800573D4(s16 a0, s32 a1, s32 a2)
{
    s32 p;

    p = func_8005718C(a1);
    if (p == 0)
    {
        return 0;
    }
    if (a0 != 0)
    {
        *(s32 *)(p + 0xC) |= a2;
    }
    else
    {
        *(s32 *)(p + 0xC) &= ~a2;
    }
    return 1;
}
s16 func_80057448(s16 a0, s32 a1)
{
    return func_800573D4(a0, a1, 0x400);
}
s16 func_80057474(s16 a0, s32 a1, s32 a2)
{
    s16 r;

    r = func_800573D4(a0, a1 & 0xFF, a2);
    r |= func_800573D4(a0, (a1 >> 8) & 0xFF, a2);
    r |= func_800573D4(a0, (a1 >> 16) & 0xFF, a2);
    r |= func_800573D4(a0, (u32)a1 >> 24, a2);
    return r;
}
s16 func_80057518(s16 a0, s32 a1)
{
    return func_80057474(a0, a1, 0x400);
}
void func_80057544(s32 a0)
{
    func_80057474(1, a0, 1);
}
void func_8005756C(s32 a0)
{
    func_800573D4(1, a0, 1);
}
s32 func_80057594(s32 a0, u32 a1, s32 a2, s32 a3, s32 a4)
{
    SpriteSlot *p;
    GameState *gs;
    s16 *v;

    if (a1 < 4)
    {
        p = (SpriteSlot *)func_8005718C(a0);
        if (p != 0)
        {
            gs = D_80083C04;
            v = ((s16(*)[4])p)[a1 + 5];
            v[0] = a2 - *(s32 *)((u8 *)gs + 0x14);
            v[1] = a3 - *(s32 *)((u8 *)gs + 0x18);
            v[2] = a4 - *(s32 *)((u8 *)gs + 0x1C);
            p->flags |= 0x200;
            return 1;
        }
    }
    return 0;
}
s32 func_8005764C(s32 a0)
{
    s32 p;

    p = func_8005718C(a0);
    if (p == 0)
    {
        return 0;
    }
    return p;
}
s32 func_80057674(s32 a0, s32 *a1)
{
    s32 *p;

    p = (s32 *)func_8005718C(a0);
    if (p == 0)
    {
        return 0;
    }
    p[0] = a1[0];
    p[1] = a1[1];
    p[2] = a1[2];
    p[3] &= ~0x200;
    return 1;
}
s32 func_800576DC(s32 a0)
{
    s32 v;

    v = func_8005718C(a0);
    if (v == 0)
    {
        return 0;
    }
    return *(s16 *)(v + 0x14);
}
s32 func_80057714(s32 a0, s32 a1)
{
    u8 *p;

    p = (u8 *)func_8005718C(a0);
    if (p == 0)
    {
        return 0;
    }
    *(s16 *)(p + 0x3E) = D_8007A5B2[p[0x1C]][0] * a1;
    *(s16 *)(p + 0x46) = D_8007A5B3[p[0x1C]][0] * a1;
    *(s16 *)(p + 0x14) = a1;
    return 1;
}
s32 func_800577B0(s32 a0)
{
    s32 v;

    v = func_8005718C(a0);
    if (v == 0)
    {
        return 1;
    }
    return *(s32 *)(v + 0xC) & 3;
}
/* Writes the slot colour, reduced by (amount * scale / 128) of itself, into p. */
void func_800577E8(SpriteSlot *s, s32 amount, s32 scale, POLY_FT4 *p)
{
    s32 r, g, b;
    s32 tr, tg, tb;
    s32 d;
    u8 cr, cg, cb;

    r = s->r;
    tr = (amount * r * scale) >> 7;
    g = s->g;
    tg = (amount * g * scale) >> 7;
    b = s->b;
    tb = (amount * b * scale) >> 7;
    d = r - tr;
    cr = d & (~d >> 31);
    d = g - tg;
    cg = d & (~d >> 31);
    d = b - tb;
    cb = d & (~d >> 31);
    p->r0 = cr;
    p->g0 = cg;
    p->b0 = cb;
}
void func_80057890(s32 a0, s32 a1)
{
    *(u8 *)(a1 + 4) = *(u8 *)(a0 + 0x21);
    *(u8 *)(a1 + 5) = *(u8 *)(a0 + 0x22);
    *(u8 *)(a1 + 6) = *(u8 *)(a0 + 0x23);
}
void func_800578B4(s32 a0, s32 a1, s32 a2, s32 a3)
{
    *(u8 *)(a0 + 0x21) = a1;
    *(u8 *)(a0 + 0x23) = a3;
    *(u8 *)(a0 + 0x22) = a2;
}
s32 func_800578C4(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 s0;
    s32 s1;
    s32 s2;
    s32 v;

    s0 = a1;
    s1 = a2;
    s2 = a3;
    v = func_8005718C(a0);
    if (v == 0)
    {
        return 0;
    }
    *(s32 *)s0 = *(u8 *)(v + 0x21);
    *(s32 *)s1 = *(u8 *)(v + 0x22);
    *(s32 *)s2 = *(u8 *)(v + 0x23);
    return 1;
}
s32 func_80057934(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 s0;
    s32 s1;
    s32 s2;
    s32 p;

    s0 = a1;
    s1 = a2;
    s2 = a3;
    p = func_8005718C(a0);
    if (p == 0)
    {
        return 0;
    }
    func_800578B4(p, s0, s1, s2);
    return 1;
}
void func_80057998(s32 a0)
{
    if (a0 >= 0x20)
    {
        D_80083890 |= 1 << (a0 - 0x20);
    }
    else
    {
        D_8008388C |= 1 << a0;
    }
}
s32 func_800579DC(s32 a0, s16 a1)
{
    s32 p;

    p = func_8005718C(a0);
    if (p == 0)
    {
        return 0;
    }
    if (a1 != 0)
    {
        *(s32 *)(p + 0xC) |= 0x100;
    }
    else
    {
        *(s32 *)(p + 0xC) &= ~0x100;
    }
    return 1;
}
s32 func_80057A40(void)
{
    func_800579DC(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s16 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}
s32 func_80057A70(s32 a0, s32 a1)
{
    u8 *s0;
    s32 v1;

    s0 = D_80083C70;
    *(u8 *)(s0 + 3) = 9;
    *(u8 *)(D_80083C70 + 7) = 0x2C;
    *(u16 *)(s0 + 0x16) = *(u16 *)(a0 + 0x2E);
    *(u16 *)(s0 + 0xE) = *(u16 *)(a0 + 0x36);
    v1 = *(u32 *)(a1 + 0x10) & 0x1001;
    D_80083C70 = D_80083C70 + 0x28;
    if (v1 != 0)
    {
        SetSemiTrans(s0, 1);
    }
    return (s32)s0;
}
s32 func_80057AF8(SpriteSlot *s, SlotLayout *l, s32 *flags)
{
    u8 *info;
    s32 w;
    s32 h;
    s32 x;
    u32 c;
    s16 y;

    info = (u8 *)func_80056D38(l->image);
    if (info != 0)
    {
        x = *(u16 *)(info + 2) & 0x3F;
        if ((*(s32 *)(info + 4) & 0x3C00) == 0x1000)
        {
            s->u = x << 2;
        }
        else
        {
            s->u = x << 1;
        }
        s->v = info[4];
        s->pos2[0][3] = GetTPage((*(s32 *)(info + 4) & 0x3C00) != 0x1000, (l->flags & 0x1000) ? 2 : 1,
                                 *(u16 *)(info + 2) & 0x3C0, *(s32 *)(info + 4) & 0x100);
        c = (*(u32 *)(info + 8) >> 8) & 0xFFF;
        s->pos2[1][3] = GetClut((c & 0xF00) ? ((s32)c >> 8 << 6) + 0x2C0 : 0x300, info[9]);
        s->unk20 = 0;
        s->unk1F = 0;
        w = D_8007A5B0[s->layout].w;
        h = D_8007A5B1[s->layout][0];
        if (w >= 2)
        {
            x = info[0];
            if ((*(s32 *)(info + 4) & 0x3C00) == 0x1000)
            {
                y = x * 2 / w;
            }
            else
            {
                y = x / w;
            }
        }
        else
        {
            x = info[0];
            if ((*(s32 *)(info + 4) & 0x3C00) == 0x1000)
            {
                y = x * 2;
            }
            else
            {
                y = x;
            }
        }
        s->unk18 = y;
        if (h >= 2)
        {
            s->unk1A = info[1] / h;
        }
        else
        {
            s->unk1A = info[1];
        }
        *flags &= ~0x800;
        s->unk10 = 0;
        return 1;
    }
    *flags |= 0x800;
    if (s->unk10++ >= 0x3D)
    {
        if (l->flags & 0x10)
        {
            *flags |= 1;
        }
        else
        {
            *flags |= 0x400;
        }
    }
    return 0;
}
s32 func_80057D90(s32 id, s32 *pos, s32 a2)
{
    SlotLayout *l;
    SpriteSlot *s;
    s32 i;
    u32 mask;
    u32 bit;
    s32 flags;

    l = &D_8007A5B0[id];
    for (i = 0; i < 0x3E; i++)
    {
        if (i >= 0x20)
        {
            mask = D_80083890;
            bit = 1 << (i - 0x20);
        }
        else
        {
            mask = D_8008388C;
            bit = 1 << i;
        }
        if (!(bit & mask))
        {
            s = &D_80086D88[i];
            s->layout = id;
            s->pos[0] = pos[0];
            s->pos[1] = pos[1];
            s->pos[2] = pos[2];
            if (l->image == 0)
            {
                return 0;
            }
            s->unk14 = 1;
            s->unk16 = 0x20;
            s->pos2[2][3] = l->unk2;
            s->pos2[3][3] = l->unk3;
            flags = (l->flags & 0x820) != 0;
            s->flags = flags << 4;
            if (D_8007A5B1[s->layout][0] * D_8007A5B0[s->layout].w < 2 && (l->flags & 0x100))
            {
                s->flags = (flags << 4) | 0x10;
            }
            s->unk10 = 0;
            s->unk24 = a2;
            s->gen++;
            s->gen &= 3;
            func_800578B4((s32)s, 0x80, 0x80, 0x80);
            func_800567B0(l->image);
            func_80057AF8(s, l, &s->flags);
            func_80057998(i);
            return (i + 1) | (s->gen << 6);
        }
    }
    return 0;
}
void func_80057F9C(u32 abr, s32 z)
{
    DR_MODE *p;

    if (abr >= 4)
    {
        abr = 0;
    }
    p = (DR_MODE *)D_80083C70;
    D_80083C70 += sizeof(DR_MODE);
    SetDrawMode(p, 1, 1, GetTPage(0, abr, 0, 0), NULL);
    addPrim(&D_80083C1C[(z >> 1) & 0x7FF], p);
}
void func_80058068(s32 a0)
{
    if (a0 >= 0x20)
    {
        D_80083890 &= ~(1 << (a0 - 0x20));
    }
    else
    {
        D_8008388C &= ~(1 << a0);
    }
}
void func_800580B4(Sprite *s)
{
    Sprite *p;

    func_800566B0(func_80056170((s32)s->name));
    if ((Sprite *)D_800837AC == s)
    {
        D_800837AC = (s32)s->next;
        func_8003DB38(s);
        return;
    }
    for (p = (Sprite *)D_800837AC; p != 0; p = p->next)
    {
        if (p->next == s)
        {
            break;
        }
    }
    if (p != 0)
    {
        p->next = s->next;
        func_8003DB38(s);
    }
}
void func_8005814C(void)
{
    Sprite *s;
    TexInfo *t;
    POLY_FT4 *p;
    s32 abr;
    s32 cx;
    s32 cy;
    s32 w;
    s32 h;
    s32 n;
    s32 cols;
    s32 frame;
    u32 clut;
    s32 u;
    s32 cl;
    s32 clx;
    MATRIX m;
    SVECTOR rot;
    SVECTOR v;
    VECTOR out;
    VECTOR scale;
    long flag;

    for (s = (Sprite *)D_800837AC; s != NULL; s = s->next)
    {
        if (s->flags & 0x10)
        {
            continue;
        }
        t = (TexInfo *)func_80056D38((s32)s->name);
        if (t == NULL)
        {
            continue;
        }
        p = (POLY_FT4 *)D_80083C70;
        setlen(p, 9);
        ((POLY_FT4 *)D_80083C70)->code = 0x2C;
        D_80083C70 += sizeof(POLY_FT4);
        abr = 0;
        if (s->flags & 0xF)
        {
            SetSemiTrans(p, 1);
            if (s->flags & 0xF)
            {
                if (s->flags & 2)
                {
                    abr = 0;
                }
                else if (!(s->flags & 4))
                {
                    abr = (s->flags & 8) ? 2 : 3;
                }
                else
                {
                    abr = 1;
                }
                if (abr != 0)
                {
                    func_80057F9C(0, s->unkC & 0x7FF);
                }
            }
        }
        p->tpage = GetTPage((t->info & 0x3C00) != 0x1000, abr, t->x & 0x3C0, t->info & 0x100);
        clut = t->clut.word >> 8;
        cl = clut & 0xFFF;
        if (clut & 0xF00)
        {
            clx = (cl >> 8 << 6) + 0x2C0;
        }
        else
        {
            clx = 0x300;
        }
        p->clut = GetClut(clx, ((u8 *)&t->clut.word)[1]);
        u = t->x & 0x3F;
        if ((t->info & 0x3C00) == 0x1000)
        {
            p->u0 = u << 2;
        }
        else
        {
            p->u0 = u << 1;
        }
        p->v0 = *(u8 *)&t->info;
        if (!(s->flags & 0x40))
        {
            p->x0 = s->x;
            p->y0 = p->y1 = s->y;
            p->x1 = s->x + s->w - 1;
            p->y2 = s->y + s->h - 1;
            p->x2 = s->x;
            p->x3 = p->x1;
            p->y3 = p->y2;
        }
        else
        {
            cx = s->x + s->unk10;
            cy = s->y + s->unk12;
            PushMatrix();
            rot.vx = rot.vy = 0;
            rot.vz = s->unkE;
            RotMatrix(&rot, &m);
            scale.vz = 0x1000;
            scale.vx = 0x1000;
            scale.vy = 0x1000;
            scale.vx = 0x2000;
            ScaleMatrixL(&m, &scale);
            m.t[0] = m.t[1] = m.t[2] = 0;
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            v.vx = -s->unk10;
            v.vy = -s->unk12;
            RotTrans(&v, &out, &flag);
            p->x0 = out.vx + cx;
            p->y0 = out.vy + cy;
            v.vx = s->w - s->unk10 - 1;
            v.vy = -s->unk12;
            RotTrans(&v, &out, &flag);
            p->x1 = out.vx + cx;
            p->y1 = out.vy + cy;
            v.vx = -s->unk10;
            v.vy = s->h - s->unk12;
            RotTrans(&v, &out, &flag);
            p->x2 = out.vx + cx;
            p->y2 = out.vy + cy;
            v.vx = s->w - s->unk10;
            v.vy = s->h - s->unk12;
            RotTrans(&v, &out, &flag);
            p->x3 = out.vx + cx;
            p->y3 = out.vy + cy;
            PopMatrix();
        }
        p->r0 = s->r;
        p->g0 = s->g;
        p->b0 = s->b;
        n = s->unk18 * s->unk1A;
        if (n != 0)
        {
            if (s->unk1C >= n)
            {
                s->unk1C = 0;
            }
            if (s->unk1A >= 2)
            {
                w = t->w;
                if ((t->info & 0x3C00) == 0x1000)
                {
                    w = w * 2 / s->unk1A;
                }
                else
                {
                    w = w / s->unk1A;
                }
            }
            else
            {
                w = t->w;
                if ((t->info & 0x3C00) == 0x1000)
                {
                    w *= 2;
                }
            }
            h = t->h;
            if (s->unk18 >= 2)
            {
                h /= s->unk18;
            }
            frame = s->unk1C;
            cols = s->unk1A;
            p->u0 += (frame % cols) * w;
            p->v0 += (frame / cols) * h;
            func_8005B7FC(p, w, h);
        }
        else
        {
            w = s->u1 - s->u0;
            h = s->v1 - s->v0;
            if (w == 0)
            {
                w = TEX_W(t);
            }
            if (h == 0)
            {
                h = t->h;
            }
            p->u0 += s->u0;
            p->v0 += s->v0;
            func_8005B7FC(p, w, h);
        }
        addPrim(&D_80083C1C[s->unkC & 0x7FF], p);
    }
}
void func_800587DC(MATRIX *m)
{
    SpriteSlot *s;
    SlotLayout *l;
    POLY_FT4 *p;
    POLY_FT3 *q;
    s32 i;
    s32 lflags;
    s16 anim;
    s32 z;
    s32 w;
    s32 h;
    s32 sc;
    s32 hw;
    s32 hh;
    s32 x;
    s32 y;
    s32 a;
    s32 rx;
    s16 sxy[2];
    MATRIX lm;
    SVECTOR v;
    s32 d[3];
    s32 flags;
    long dummy;
    long flag;
    s32 n2;

    func_8005814C();
    func_8005AB44();
    if (D_80083C04->unk164 != 0)
    {
        return;
    }
    PushMatrix();
    for (i = 0; i < 0x3E; i++)
    {
        if (!((i >= 0x20 && ((1 << (i - 0x20)) & D_80083890)) || (i < 0x20 && ((1 << i) & D_8008388C))))
        {
            continue;
        }
        s = &D_80086D88[i];
        l = &D_8007A5B0[s->layout];
        flags = s->flags;
        lflags = l->flags;
        if (flags & 2)
        {
            if (l->image != 0)
            {
                func_800566B0(func_80056170(l->image));
            }
            func_80058068(i);
        }
        else if (flags & 1)
        {
            flags |= 2;
        }
        else if (!(flags & 0x400))
        {
            if ((flags & 0x800) && (s16)func_80057AF8(s, &D_8007A5B0[s->layout], &flags) == 0)
            {
                goto done;
            }
            s->unk10++;
            p = (POLY_FT4 *)func_80057A70((s32)s, (s32)l);
            anim = flags & 0x2100;
            if (anim == 0 && (flags & 0x10))
            {
                func_800577E8(s, l->unk4, s->unk10, p);
                if (s->unk10 >= l->unk6)
                {
                    if (lflags & 0x20)
                    {
                        flags |= 8;
                    }
                    s->unk10 = 0;
                    flags &= ~0x10;
                    if ((lflags & 0x900) && (lflags & 0x10))
                    {
                        flags |= 1;
                    }
                }
            }
            else if (anim == 0 && (flags & 8))
            {
                func_800577E8(s, l->unk4, l->unk6 - s->unk10, p);
                if (s->unk10 >= l->unk6)
                {
                    s->unk10 = 0;
                    flags = (flags | 0x10) & ~8;
                }
            }
            else
            {
                func_80057890((s32)s, (s32)p);
            }

            if (s->unk24 == 0 && !(flags & 0x200))
            {
                if (ABS(d[0] = s->pos[0] - CAM(0)) > 12000 || ABS(d[1] = s->pos[1] - CAM(1)) > 12000 ||
                    ABS(d[2] = s->pos[2] - CAM(2)) > 12000)
                {
                    if (lflags & 0x10)
                    {
                        flags |= 1;
                    }
                    goto done;
                }
            }
            if (s->unk24 != 0 && *(s16 *)(s->unk24 + 0x47E) == 0)
            {
                goto done;
            }
            if (s->unk24 != 0)
            {
                v.vx = s->pos[0];
                v.vy = s->pos[1];
                v.vz = s->pos[2];
                SetRotMatrix((MATRIX *)(s->unk24 + 0x80));
                SetTransMatrix((MATRIX *)(s->unk24 + 0x80));
                z = RotTransPers(&v, (long *)sxy, &dummy, &flag);
            }
            else if (flags & 0x200)
            {
                SetRotMatrix(m);
                SetTransMatrix(m);
                z = func_8005B840(p, (SVECTOR *)s->pos2, 0) >> 2;
            }
            else
            {
                SetRotMatrix(m);
                z = func_8005BD50(s->pos, 0, (s32 *)sxy);
            }

            h = D_8007A5B1[s->layout][0];
            w = D_8007A5B0[s->layout].w;
            if (h * w < 2)
            {
                if ((lflags & 0x210) == 0x210 && l->unk6 == 0)
                {
                    flags |= 1;
                }
            }
            else if (anim == 0 && (l->unk8 == 0 || D_80083C04->frame % l->unk8 == 0))
            {
                if (++s->unk20 >= w)
                {
                    s->unk20 = 0;
                    if (++s->unk1F >= h)
                    {
                        if (lflags & 0x200)
                        {
                            s->unk20 = w - 1;
                            s->unk1F = h - 1;
                            flags |= 0x2000;
                            if (lflags & 0x100)
                            {
                                if (!(flags & 0x10))
                                {
                                    flags |= 0x10;
                                    s->unk10 = 0;
                                }
                            }
                            else if (lflags & 0x10)
                            {
                                flags |= 1;
                                z = -1;
                            }
                        }
                        else
                        {
                            s->unk1F = 0;
                        }
                    }
                }
            }
            func_8005733C((u8 *)s, (u8 *)p);

            if (z + 50 > s->unk16)
            {
                z -= s->unk16;
            }
            else if (z > 50)
            {
                z = 50;
            }
            if (z > 50 && z < 2000)
            {
                if (z > 0x5D0)
                {
                    gte_SetFarColor(0, 0, 0);
                    gte_DpqColor(&p->r0, (z - 0x5D0) << 3, &p->r0);
                    if (!(flags & 0x18))
                    {
                        flags |= 0x80;
                    }
                }
                if (lflags & 0x1000)
                {
                    q = (POLY_FT3 *)D_80083C70;
                    setlen(q, 7);
                    ((POLY_FT3 *)D_80083C70)->code = 0x24;
                    D_80083C70 += sizeof(POLY_FT3);
                    q->tpage = GetTPage(0, 1, 0, 0);
                    setXY3(q, -10, -10, -10, -10, -10, -10);
                    SetSemiTrans(q, 1);
                    addPrim(&D_80083C1C[(z >> 1) & 0x7FF], q);
                }
                if (flags & 0x200)
                {
                    addPrim(&D_80083C1C[(z >> 1) & 0x7FF], p);
                }
                else if ((x = sxy[0]) < 1000 && (y = sxy[1]) < 1000)
                {
                    sc = 0x3C000 / z;
                    hw = ((sc * s->pos2[2][3]) >> 12) + 1;
                    hh = ((sc * s->pos2[3][3]) >> 12) + 1;
                    if (lflags & 4)
                    {
                        setXY4(p, x - hw, y, x + hw, y, x - hw, y + hh, x + hw, y + hh);
                    }
                    else if (lflags & 2)
                    {
                        setXY4(p, x - hw, y - hh, x + hw, y - hh, x - hw, y, x + hw, y);
                    }
                    else if (lflags & 8)
                    {
                        setXY4(p, x - hw, y, x, y - hh, x, y + hh, x + hw, y);
                    }
                    else if ((dummy = lflags & 0x440) != 0)
                    {
                        if (dummy == 0x400)
                        {
                            s32 ry;

                            a = x >> l->unkA;
                            h = D_801BC5C8[a & 0xFF];
                            n2 = D_801BC5C8[(a + 0x40) & 0xFF];
                            rx = h * hw;
                            ry = (n2 * hh) >> 7;
                            p->x0 = x - (rx >> 7) + 1;
                            p->y1 = y - ((h * hh) >> 7);
                            p->y2 = y + ((h * hh) >> 7);
                            p->x3 = x + (rx >> 7);
                            p->y0 = y - ry;
                            p->x1 = x + ((n2 * hw) >> 7);
                            p->x2 = x - ((n2 * hw) >> 7) + 1;
                            p->y3 = y + ry;
                        }
                        else
                        {
                            s32 ry;

                            a = s->unk12 += l->unkA;
                            h = D_801BC5C8[a & 0xFF];
                            n2 = D_801BC5C8[(a + 0x40) & 0xFF];
                            rx = h * hw;
                            ry = (n2 * hh) >> 7;
                            p->x0 = x - (rx >> 7) + 1;
                            p->y1 = y - ((h * hh) >> 7);
                            p->y2 = y + ((h * hh) >> 7);
                            p->x3 = x + (rx >> 7);
                            p->y0 = y - ry;
                            p->x1 = x + ((n2 * hw) >> 7);
                            p->x2 = x - ((n2 * hw) >> 7) + 1;
                            p->y3 = y + ry;
                        }
                    }
                    else
                    {
                        setXY4(p, x - hw, y - hh, x + hw, y - hh, x - hw, y + hh, x + hw, y + hh);
                    }
                    addPrim(&D_80083C1C[(z >> 1) & 0x7FF], p);
                }
            }
        }
done:
        s->flags = flags;
    }
    PopMatrix();
}
s32 func_800592C4(void)
{
    script->result = (s16)func_80057934(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24), *(s32 *)SCRATCHPAD_ADDR(0x40), *(s32 *)SCRATCHPAD_ADDR(0x5C));
    return 2;
}
s32 func_80059310(void)
{
    s32 c[3];

    script->result = (s16)func_800578C4(ARGS[0].value, (s32)&c[0], (s32)&c[1], (s32)&c[2]);
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = c[0];
    }
    else
    {
        *(s32 *)ARGS[1].ptr = c[0];
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = c[1];
    }
    else
    {
        *(s32 *)ARGS[2].ptr = c[1];
    }
    if (ARGS[3].type == 2)
    {
        *(s16 *)ARGS[3].ptr = c[2];
    }
    else
    {
        *(s32 *)ARGS[3].ptr = c[2];
    }
    return 2;
}
s32 func_80059400(void)
{
    func_80057544(*(s32 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}
s32 func_80059428(void)
{
    func_8005756C(*(s32 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}
s32 func_80059450(void)
{
    script->result = (s16)func_80057448(*(s16 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}
s32 func_8005948C(void)
{
    script->result = (s16)func_80057518(*(s16 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}
s32 func_800594C8(void)
{
    s32 a0;

    a0 = func_8005764C(*(s32 *)SCRATCHPAD_ADDR(0x8));
    script->result = a0;
    if (a0 != 0)
    {
        if (*(s32 *)SCRATCHPAD_ADDR(0x1C) == 2)
        {
            *(s16 *)*(s32 *)SCRATCHPAD_ADDR(0x20) = *(s32 *)a0;
        }
        else
        {
            *(s32 *)*(s32 *)SCRATCHPAD_ADDR(0x20) = *(s32 *)a0;
        }
        if (*(s32 *)SCRATCHPAD_ADDR(0x38) == 2)
        {
            *(s16 *)*(s32 *)SCRATCHPAD_ADDR(0x3C) = *(s32 *)(a0 + 4);
        }
        else
        {
            *(s32 *)*(s32 *)SCRATCHPAD_ADDR(0x3C) = *(s32 *)(a0 + 4);
        }
        if (*(s32 *)SCRATCHPAD_ADDR(0x54) == 2)
        {
            *(s16 *)*(s32 *)SCRATCHPAD_ADDR(0x58) = *(s32 *)(a0 + 8);
        }
        else
        {
            *(s32 *)*(s32 *)SCRATCHPAD_ADDR(0x58) = *(s32 *)(a0 + 8);
        }
    }
    return 2;
}
s32 func_800595B0(void)
{
    s32 v[3];

    v[0] = *(s32 *)SCRATCHPAD_ADDR(0x24);
    v[1] = *(s32 *)SCRATCHPAD_ADDR(0x40);
    v[2] = *(s32 *)SCRATCHPAD_ADDR(0x5C);
    script->result = (s16)func_80057674(*(s32 *)SCRATCHPAD_ADDR(0x8), v);
    return 2;
}
s32 func_80059608(void)
{
    script->result = (s16)func_80057714(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}
s32 func_80059644(void)
{
    script->result = (s16)func_80057208(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}
s32 func_80059680(void)
{
    script->result = func_800576DC(*(s32 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}
s32 func_800596AC(void)
{
    script->result = (s16)func_800577B0(*(s32 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}
s32 func_800596E0(void)
{
    s32 v[3];

    v[0] = ARGS[1].value;
    v[1] = ARGS[2].value;
    v[2] = ARGS[3].value;
    script->result = func_80057D90(ARGS[0].value, v, ARGS[4].value != 0 ? D_80083BF8 - 0x10 : 0);
    return 2;
}
s32 func_80059750(void)
{
    SVECTOR v[4];
    s32 c;
    s32 sn;
    s32 acc;
    s32 step;
    u16 tpage;
    u16 clut;
    s32 u;
    s32 tv;
    u32 w;
    u32 h;
    u8 *o;
    u8 *info;
    POLY_FT4 *p;
    s32 x;
    s32 z;
    s32 t;
    s32 bottom;
    s32 top;
    s32 n;
    s32 dx;
    s32 dz;
    s32 ot;
    s32 d;
    u32 cl;
    s32 k;
    u32 bw;
    s16 f;

    o = (u8 *)D_80083BF8 - 0x10;
    info = (u8 *)func_80056D38((s32)D_80083824);
    if (info == 0)
    {
        script->result = 0xF;
        return 2;
    }
    k = *(u16 *)(info + 2) & 0x3F;
    if ((*(s32 *)(info + 4) & 0x3C00) == 0x1000)
    {
        u = k << 2;
    }
    else
    {
        u = k << 1;
    }
    tv = *(s32 *)(info + 4) & 0xFF;
    tpage =
        GetTPage((*(s32 *)(info + 4) & 0x3C00) != 0x1000, 1, *(u16 *)(info + 2) & 0x3C0, *(s32 *)(info + 4) & 0x100);
    cl = (*(u32 *)(info + 8) >> 8) & 0xFFF;
    clut = GetClut((cl & 0xF00) ? ((s32)cl >> 8 << 6) + 0x2C0 : 0x300, info[9]);
    bw = info[0];
    if ((*(s32 *)(info + 4) & 0x3C00) == 0x1000)
    {
        w = bw;
    }
    else
    {
        w = bw >> 1;
    }
    h = info[1] >> 1;
    x = *(s32 *)(o + 0x1F4) - *(s32 *)((u8 *)D_80083C04 + 0x14);
    z = *(s32 *)(o + 0x1FC) - *(s32 *)((u8 *)D_80083C04 + 0x1C);
    func_8005B654(&c, &sn);
    t = c * 0x87 >> 12;
    v[0].vx = x - t;
    v[1].vx = x + t;
    t = c * 100 >> 12;
    v[2].vx = x - t;
    v[3].vx = x + t;
    t = sn * 0x87 >> 12;
    v[0].vz = z - t;
    v[1].vz = z + t;
    t = sn * 100 >> 12;
    v[2].vz = z - t;
    v[3].vz = z + t;
    top = *(s32 *)(o + 0x3FC) - *(s32 *)((u8 *)D_80083C04 + 0x18) - 800;
    dx = c * 0x23 >> 12;
    dz = sn * 0x23 >> 12;
    if (ARGS[0].value == 0)
    {
        n = *(s32 *)(o + 0x3A8) - *(s32 *)(o + 0x3A4);
        top -= n * 800;
    }
    else
    {
        n = 0;
    }
    PushMatrix();
    SetTransMatrix(&D_801BB590);
    SetRotMatrix(&D_801BB590);
    bottom = *(s32 *)(o + 0x1F8) + (*(s16 *)(o + 0x206) >> 1) - *(s32 *)((u8 *)D_80083C04 + 0x18);
    d = top - bottom;
    if (d < 800)
    {
        d = 800;
    }
    acc = 0;
    step = 80000 / d;
    for (; bottom < top + 800; n++)
    {
        p = (POLY_FT4 *)D_80083C70;
        setlen(p, 9);
        ((POLY_FT4 *)D_80083C70)->code = 0x2C;
        p->tpage = tpage;
        D_80083C70 += sizeof(POLY_FT4);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->clut = clut;
        SetSemiTrans(p, 1);
        if (top >= bottom)
        {
            v[1].vy = top;
        }
        else
        {
            v[1].vy = bottom;
        }
        f = top + 800;
        top -= 800;
        v[3].vy = f;
        v[2].vy = f;
        v[0].vy = v[1].vy = v[1].vy;
        ot = func_8005B840(p, v, 0) >> 2;
        if (ot != 0)
        {
            v[0].vx -= dx;
            v[1].vx += dx;
            v[2].vx -= dx;
            v[3].vx += dx;
            v[0].vz -= dz;
            v[1].vz += dz;
            v[2].vz -= dz;
            v[3].vz += dz;
            p->u0 = u + w * ((D_80083C04->frame + n) & 1);
            p->v0 = tv + h * (((D_80083C04->frame + n) & 3) >> 1);
            func_8005B7FC(p, w, h);
            addPrim(&D_80083C1C[((ot + acc) >> 1) & 0x7FF], p);
            acc += step;
        }
    }
    PopMatrix();
    script->result = n;
    return 2;
}
Sprite *func_80059C98(char *name)
{
    Sprite *s1;
    s32 v1;

    s1 = (Sprite *)func_8003DAC8(0x38, 0, 1);
    if (s1 == 0)
    {
        return 0;
    }
    if ((u32)strlen(name) < 0xC)
    {
        func_8005EAD0(s1, 0, 0x38);
        strcpy(s1->name, name);
        if (func_800567B0((s32)s1->name) != 0)
        {
            s1->b = 0x80;
            s1->g = 0x80;
            s1->r = 0x80;
            v1 = D_800837AC;
            D_800837AC = (s32)s1;
            s1->next = (Sprite *)v1;
            return s1;
        }
    }
    func_8003DB38(s1);
    return 0;
}
s32 func_80059D54(s32 a0)
{
    if (a0 != 0)
    {
        func_800580B4((Sprite *)a0);
    }
    return 1;
}
void func_80059D78(void)
{
    s32 s0;

    for (s0 = D_800837AC; s0 != 0; s0 = *(s32 *)(s0 + 0x34))
    {
        func_80059D54(s0);
    }
}
s32 func_80059DBC(void)
{
    s32 mode;
    Sprite *s;

    mode = *(s32 *)SCRATCHPAD_ADDR(0x8);
    if (*(s16 *)((u8 *)D_80083C04 + 0x4E2) < 0)
    {
        return 2;
    }
    func_80045C20(D_80079A98, 1, 0x1000, 1, 1, 1);
    if (mode == 2)
    {
        func_80045F54(0x106, D_80083894 ? 0xBD : 0xCC, D_80083898, *(s16 *)((u8 *)D_80083C04 + 0x4E2));
        return 2;
    }
    if (mode != 0)
    {
        s = func_80059C98(D_800838A0);
        s->x = 0xE0;
        D_800837B0 = (s32)s;
        D_80083894 = *(s32 *)(D_80083C04->unk54 + 0x364);
        s->y = D_80083894 ? 0xB9 : 0xC8;
        s->w = 0x20;
        s->h = 0x14;
        s->flags = 4;
    }
    else if (D_800837B0 != 0)
    {
        func_80059D54(D_800837B0);
        D_800837B0 = 0;
    }
    return 2;
}
s32 func_80059EEC(void)
{
    script->result = (s32)func_80059C98((char *)SCRATCHPAD_ADDR(0xC));
    return 2;
}
s32 func_80059F14(void)
{
    s32 v1;

    v1 = (s32)func_80059C98(D_800838A8);
    script->result = v1;
    *(s16 *)(v1 + 0xC) = 0x79B;
    *(s32 *)(v1 + 0x14) = 0x44;
    return 2;
}
/* Sets up a size x size box centred on screen (256, 120) from script args. */
s32 func_80059F54(void)
{
    s32 c;
    u8 *p;
    s32 size;
    s32 z;
    s32 s;

    size = ARGS[1].value;
    p = (u8 *)ARGS[0].value;
    z = ARGS[2].value;
    c = ARGS[3].value;
    s = size;
    size >>= 1;
    *(s16 *)(p + 0xE) = z;
    *(s16 *)(p + 0) = 0x100 - size;
    *(s16 *)(p + 6) = s;
    *(s16 *)(p + 4) = s;
    *(s16 *)(p + 2) = 0x78 - size;
    *(s16 *)(p + 0x12) = size;
    *(s16 *)(p + 0x10) = size;
    p[8] = ((u8 *)&c)[0];
    p[9] = ((u8 *)&c)[1];
    p[10] = ((u8 *)&c)[2];
    return 2;
}
s32 func_80059FE4(void)
{
    func_80059D54(*(s32 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}
s32 func_8005A00C(void)
{
    POLY_F4 *p;

    p = (POLY_F4 *)D_80083C70;
    setlen(p, 5);
    ((POLY_F4 *)D_80083C70)->code = 0x28;
    D_80083C70 += sizeof(POLY_F4);
    setRGB0(p, ARGS[0].value, ARGS[1].value, ARGS[2].value);
    if (ARGS[3].value != 0)
    {
        setSemiTrans(p, 1);
    }
    p->x0 = p->y0 = 0;
    p->x1 = 0x200;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0xF0;
    p->x3 = 0x200;
    p->y3 = 0xF0;
    addPrim(&D_80083C1C[8], p);
    return 2;
}
void func_8005A0FC(s32 a0, s32 a1, s32 a2)
{
    s32 s0;

    s0 = a1;
    *(s32 *)(s0 + 0) = *(s32 *)(a0 + 0x1F4);
    *(s32 *)(s0 + 4) = *(s32 *)(a0 + 0x1F8);
    *(s32 *)(s0 + 8) = *(s32 *)(a0 + 0x1FC);
    *(s32 *)(s0 + 4) = *(s32 *)(a0 + 0x27C) + 0x64;
    func_8005CF08((s16)func_8005C668(0x1A, (VECTOR *)a1, a2, 0), 0x37, 0x37, 0x37);
    *(s32 *)(s0 + 4) -= 0x64;
    func_8005CF08((s16)func_8005C668(0x1B, (VECTOR *)s0, 4, 0), 0x1E, 0x1E, 0x1E);
    func_8005CF08((s16)func_8005C668(0x1B, (VECTOR *)s0, 4, 0), 0x19, 0x19, 0x32);
}
void func_8005A1D4(u8 *o, s32 event)
{
    s32 v[4];

    switch (event)
    {
        case 8:
            if (D_80083C04->frame & 7)
            {
                break;
            }
            func_8005A0FC((s32)o, (s32)v, 0x10);
            break;
        case 2:
        case 7:
            if (D_80083C04->frame & 7)
            {
                break;
            }
            v[0] = *(s32 *)(o + 0x1F4);
            v[1] = *(s32 *)(o + 0x1F8);
            v[2] = *(s32 *)(o + 0x1FC);
            v[0] += (rand() % 6 - 3) * 70;
            v[2] += (rand() % 6 - 3) * 70;
            func_8005C668(5, (VECTOR *)v, 8, 0);
            func_8005C668(0xA, (VECTOR *)v, 8, 0);
            break;
        case 6:
            *(s32 *)(o + 0x1F8) -= 0x15E;
            func_8005CF08((s16)func_8005C668(2, (VECTOR *)(o + 0x1F4), 0x40, 0), 0x96, 0, 0);
            *(s32 *)(o + 0x1F8) += 0x15E;
            func_8005CF08((s16)func_8005C668(2, (VECTOR *)(o + 0x1F4), 0x40, 0), 0x96, 0, 0);
            break;
    }
}
void func_8005A3E4(u8 *o)
{
    s32 h;
    s32 d;
    s32 r;
    s32 t;

    t = *(s32 *)(o + 0xD4);
    h = *(s32 *)(o + 0xCC);
    d = t + (t >> 1);
    if (h == 0x29A)
    {
        r = func_80057D90(0x27, (s32 *)(o + 0x1F4), 0);
        *(s32 *)(o + 0xCC) = r;
        if (r == 0)
        {
            *(s32 *)(o + 0xCC) = h;
        }
        else
        {
            func_80057934(r, 0x3C, 0x3C, 0x3C);
        }
    }
    else if (h != 0)
    {
        if (*(s32 *)(o + 0xDC) != 0 && *(s16 *)(o + 0x484) == 0)
        {
            func_80057448(0, h);
            func_80057594(*(s32 *)(o + 0xCC), 0, (s16)(*(s32 *)(o + 0x1F4) + d), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) + d));
            func_80057594(*(s32 *)(o + 0xCC), 1, (s16)(*(s32 *)(o + 0x1F4) + d), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) - d));
            func_80057594(*(s32 *)(o + 0xCC), 2, (s16)(*(s32 *)(o + 0x1F4) - d), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) + d));
            func_80057594(*(s32 *)(o + 0xCC), 3, (s16)(*(s32 *)(o + 0x1F4) - d), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) - d));
            func_80057208(*(s32 *)(o + 0xCC), d >> 3);
        }
        else
        {
            func_80057448(1, *(s32 *)(o + 0xCC));
        }
    }
}
/* Draws an n-segment bar (max 20) at y, with a grey drop shadow. */
s32 func_8005A58C(s32 n, s32 y, s32 shift, s32 c)
{
    u8 *col;
    TexInfo *t;
    POLY_FT4 *p;
    POLY_FT4 *q;
    POLY_FT4 *r;
    POLY_FT4 *r2;
    s32 u;
    u16 u0;
    s32 cl;
    s32 cx;
    u16 tpage;
    u16 clut;
    s32 x;
    s32 w;
    u16 v;
    s32 h;
    s32 th;
    s32 w1;
    s32 h1;
    s32 grey;

    col = (u8 *)c;
    if (*(s32 *)(D_80083C04->unk54 + 0xC8) & 0x20)
    {
        return 1;
    }
    if (*(s16 *)&D_80083C04->unk168[6] != 0)
    {
        return 1;
    }
    if (D_80083C04->unk164 != 0)
    {
        return 1;
    }
    if (n <= 0)
    {
        return 0;
    }
    if (n > 20)
    {
        n = 20;
    }
    t = (TexInfo *)func_80056D38((s32)D_800838B8);
    if (t == NULL)
    {
        return 1;
    }
    u = t->x & 0x3F;
    if ((t->info & 0x3C00) == 0x1000)
    {
        u0 = u << 2;
    }
    else
    {
        u0 = u << 1;
    }
    v = *(u8 *)&t->info;
    tpage = GetTPage((t->info & 0x3C00) != 0x1000, 1, t->x & 0x3C0, t->info & 0x100);
    cl = (t->clut.word >> 8) & 0xFFF;
    if (cl & 0xF00)
    {
        cx = (cl >> 8 << 6) + 0x2C0;
    }
    else
    {
        cx = 0x300;
    }
    clut = GetClut(cx, ((u8 *)&t->clut.word)[1]);
    th = t->h;

    p = (POLY_FT4 *)D_80083C70;
    setlen(p, 9);
    ((POLY_FT4 *)D_80083C70)->code = 0x2C;
    D_80083C70 += sizeof(POLY_FT4);
    q = (POLY_FT4 *)D_80083C70;
    setlen(q, 9);
    ((POLY_FT4 *)D_80083C70)->code = 0x2C;
    D_80083C70 += sizeof(POLY_FT4);

    w = n * 3;
    p->tpage = q->tpage = tpage;
    p->clut = q->clut = clut;
    x = (20 - n) * 3 + 0xBF;
    h = (th >> shift) - 1;
    setXY4(p, x, y, x + w, y, x, y + h, x + w, y + h);
    q->u3 = q->u1 = p->u0 = p->u2 = u0 - (w - 0x3C);
    p->u1 = p->u3 = q->u0 = q->u2 = u0 + 0x3C;
    p->v0 = p->v1 = q->v0 = q->v1 = v;
    p->v2 = p->v3 = q->v2 = q->v3 = t->h + v - 1;
    setXY4(q, x + w, y, x + w + w, y, x + w, y + h, x + w + w, y + h);
    setRGB0(p, col[0], col[1], col[2]);
    setRGB0(q, col[0], col[1], col[2]);
    SetSemiTrans(p, 1);
    SetSemiTrans(q, 1);
    addPrim(D_80083C1C, p);
    addPrim(D_80083C1C, q);

    r = (POLY_FT4 *)D_80083C70;
    setlen(r, 9);
    ((POLY_FT4 *)D_80083C70)->code = 0x2C;
    D_80083C70 += sizeof(POLY_FT4);
    r2 = (POLY_FT4 *)D_80083C70;
    setlen(r2, 9);
    ((POLY_FT4 *)D_80083C70)->code = 0x2C;
    D_80083C70 += sizeof(POLY_FT4);
    *r = *p;
    *r2 = *q;
    r2->tpage = r->tpage = GetTPage((t->info & 0x3C00) != 0x1000, 2, t->x & 0x3C0, t->info & 0x100);
    grey = (col[0] + col[1] + col[2]) / 3;
    setRGB0(r, grey, grey, grey);
    setRGB0(r2, grey, grey, grey);
    w1 = w - 1;
    h1 = h + 1;
    setXY4(r, x - 1, y + 1, x + w1, y + 1, x - 1, y + h1, x + w1, y + h1);
    setXY4(r2, x + w - 1, y + 1, x + w + w1, y + 1, x + w - 1, y + h1, x + w + w1, y + h1);
    addPrim(D_80083C1C, r);
    addPrim(D_80083C1C, r2);
    return 0;
}
void func_8005AB44(void)
{
    CVECTOR col;
    CVECTOR *c;
    s32 n;
    s32 v;
    s32 k;

    c = &col;
    if (D_800838C0 != *(s16 *)(D_80083C04->unk54 + 0x3E4))
    {
        D_800838B0 = 70;
    }
    if (*(s16 *)(D_80083C04->unk54 + 0x3E4) < 0)
    {
        *(s16 *)(D_80083C04->unk54 + 0x3E4) = 0;
    }
    if (*(s16 *)(D_80083C04->unk54 + 0x3E4) - D_800838C0 > 100)
    {
        D_800838C0 += 100;
    }
    else
    {
        D_800838C0 = *(s16 *)(D_80083C04->unk54 + 0x3E4);
    }
    if (D_80083C04->unk164 != 0)
    {
        D_800838B0 = 10;
    }
    else if (D_800838B4 != 0)
    {
        D_800838B0 = 70;
    }
    else if (D_800838B0 != 0 && D_800838C0 != 0)
    {
        D_800838B0--;
    }
    else
    {
        return;
    }
    n = (D_800838C0 * 10 >> 12) + 1;
    if (n <= 0)
    {
        return;
    }
    if (D_800838C0 > 6000)
    {
        c->g = 100;
        c->r = 0;
        c->b = 25;
    }
    else
    {
        k = 15 - n;
        if (D_800838B0 + 1 < 10)
        {
            v = (D_800838B0 * 3681 >> 12) * k;
        }
        else
        {
            v = k * 9;
        }
        c->r = v;
        if (D_800838B0 + 1 < 10)
        {
            v = (D_800838B0 * 2863 >> 12) * n;
        }
        else
        {
            v = n * 7;
        }
        c->g = v;
        c->b = v * 2;
    }
    if (n == 1)
    {
        D_800838B0 = 35;
    }
    if (func_8005A58C(n, 0xCE, 0, (s32)c))
    {
        D_800838B0 = 0;
    }
}
void func_8005AD48(s32 value, s32 max)
{
    s32 pct;
    s32 len;
    s32 fade;
    CVECTOR col;

    if (D_800838C4 != D_80083C04->frame - 1 || value != D_800838C8)
    {
        D_800838CC = 75;
    }
    D_800838C8 = value;
    D_800838C4 = D_80083C04->frame;
    if (D_800838CC == 0 || max == 0)
    {
        return;
    }
    if (D_800838B4 == 0)
    {
        D_800838CC--;
    }
    pct = value * 100 / max;
    if (pct > 100)
    {
        pct = 100;
    }
    len = pct * 800 >> 12;
    if (len == 0 && value != 0)
    {
        len = 1;
    }
    fade = D_800838CC < 10 ? D_800838CC * 10 : 100;
    col.r = (u32)(fade * ((100 - pct) * 4800 >> 12) * 5) >> 9;
    col.g = 0;
    col.b = (u32)(fade * (pct * 4800 >> 12) * 5) >> 9;
    if (func_8005A58C(len, 0x18, 1, (s32)&col))
    {
        D_800838CC = 0;
    }
}
s32 func_8005AF00(void)
{
    func_8005AD48(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}
void func_8005AF30(s32 a0)
{
    s32 a1;
    s32 a2;
    s32 t;

    if (a0 - D_800838D4 >= 0x65)
    {
        D_800838D4 = D_800838D4 + 0x64;
    }
    else
    {
        D_800838D4 = a0;
    }
    t = D_800838D4;
    a1 = (t * 5 * 8 >> 12) + 1;
    a2 = 0xCA;
    if (a1 >= 0x15)
    {
        a1 = 0x14;
    }
    func_8005A58C(a1, a2, 1, (s32)D_800838D0);
}
void func_8005AFA8(s32 a0)
{
    s32 v1 = (s32)D_80083C04;
    if (!(*(u32 *)(*(u32 *)(v1 + 0x54) + 0xC8) & 0x20) && !*(s16 *)(v1 + 0x16E))
    {
        if (a0 - D_800838DC >= 0x65)
        {
            D_800838DC += 0x64;
        }
        else
        {
            D_800838DC = a0;
        }
        a0 = (D_800838DC * 27 >> 12) + 1;
        if (a0 >= 0x15)
        {
            a0 = 0x14;
        }
        func_8005A58C(a0, 0xCA, 1, (s32)&D_800838D8);
    }
}
s32 func_8005B05C(void)
{
    func_8005AF30(*(s16 *)((s32)D_80083C04 + 0x4E4));
    return 2;
}

/* Initialised data (.data) of this file. */
/* Sprite image names, in the small data (sdata.c). */
extern u8 D_800837B4[];
extern u8 D_800837BC[];
extern u8 D_800837C4[];
extern u8 D_800837CC[];
extern u8 D_800837D4[];
extern u8 D_800837DC[];
extern u8 D_800837E4[];
extern u8 D_800837EC[];
extern u8 D_800837F4[];
extern u8 D_800837FC[];
extern u8 D_80083804[];
extern u8 D_8008380C[];
extern u8 D_80083814[];
extern u8 D_8008381C[];
extern u8 D_8008382C[];
extern u8 D_80083834[];
extern u8 D_80083838[];
extern u8 D_80083840[];
extern u8 D_80083848[];
extern u8 D_8008384C[];
extern u8 D_80083854[];
extern u8 D_8008385C[];
extern u8 D_80083864[];

extern char D_8008386C[];
extern char D_80083874[];
extern char D_8008387C[];
extern char D_80083884[];

u8 D_8007A594[28] = {0, 0, 1,    0,    2,    0, 1,    0,    3,    0, 1, 0,    2, 0,
                     1, 0, 0xFF, 0xFF, 0xFF, 0, 0x7F, 0x64, 0x64, 0, 0, 0xC0, 0, 0};
/* The layout of each sprite slot (size, animation, image name, flags). */
SlotLayout D_8007A5B0[40] = {
    {2, 2, 5, 5, 12, 0, 0, 0, (s32)D_80083884, 537},   {4, 4, 5, 5, 0, 0, 1, 0, (s32)D_8008387C, 537},
    {2, 2, 5, 5, 0, 0, 1, 4, (s32)D_80035B54, 1},      {0, 0, 5, 5, 2, 666, 0, 2, (s32)D_80083874, 1281},
    {0, 0, 5, 5, 0, 0, 0, 2, (s32)D_80083874, 1025},   {0, 0, 5, 5, 19, 6, 0, 2, (s32)D_80083874, 3089},
    {4, 2, 5, 5, 15, 5, 0, -2, (s32)D_8008386C, 97},   {0, 0, 5, 5, 7, 10, 1, 4, (s32)D_80035B48, 97},
    {4, 2, 5, 5, 8, 15, 2, -2, (s32)D_8008386C, 2129}, {0, 0, 5, 5, 8, 15, 0, 4, (s32)D_80035B48, 2129},
    {4, 2, 5, 5, 8, 15, 2, 0, (s32)D_80083864, 2073},  {2, 2, 5, 5, 6, 666, 1, 5, (s32)D_80035B3C, 3073},
    {4, 2, 5, 5, 0, 0, 2, 0, (s32)D_8008385C, 531},    {4, 2, 5, 5, 6, 20, 1, 0, (s32)D_80083854, 2073},
    {0, 0, 5, 5, 0, 0, 1, 8, (s32)D_8008384C, 65},     {1, 4, 5, 5, 0, 0, 0, 0, (s32)D_80083848, 1},
    {4, 2, 5, 5, 6, 666, 2, 0, (s32)D_80083840, 2579}, {0, 0, 5, 5, 7, 666, 0, 0, (s32)D_80083838, 2051},
    {2, 2, 5, 0xA, 0, 0, 0, 0, (s32)D_80083834, 5},    {4, 2, 5, 5, 0, 0, 0, 0, (s32)D_8008382C, 533},
    {4, 2, 5, 0x19, 0, 0, 0, 0, (s32)D_80083824, 5},   {2, 2, 5, 5, 0, 0, 0, 0, (s32)D_8008381C, 5},
    {0, 0, 5, 5, 0, 0, 1, 4, (s32)D_80035B30, 65},     {4, 2, 5, 8, 0, 0, 2, 0, (s32)D_80083814, 531},
    {4, 2, 5, 5, 0, 0, 0, 0, (s32)D_8008380C, 3},      {4, 2, 5, 5, 0, 0, 0, 0, (s32)D_80083804, 537},
    {4, 2, 5, 5, 0, 0, 2, 0, (s32)D_800837FC, 531},    {0, 0, 0xA, 5, 25, 5, 0, 2, (s32)D_80083874, 2065},
    {4, 4, 5, 5, 0, 0, 1, 0, (s32)D_80035B24, 537},    {2, 2, 5, 5, 0, 0, 1, 8, (s32)D_80035B3C, 1025},
    {0, 0, 5, 5, 1, 666, 0, -18, (s32)D_800837F4, 65}, {0, 0, 5, 5, 1, 666, 0, 14, (s32)D_800837F4, 65},
    {0, 0, 5, 5, 0, 0, 0, 0, (s32)D_800837EC, 1},      {2, 2, 5, 5, 0, 0, 0, 2, (s32)D_800837E4, 65},
    {2, 2, 5, 5, 0, 0, 0, 2, (s32)D_800837DC, 65},     {2, 2, 5, 5, 0, 0, 0, 2, (s32)D_800837D4, 65},
    {2, 2, 5, 5, 0, 0, 0, 2, (s32)D_800837CC, 65},     {2, 2, 5, 5, 0, 0, 0, 2, (s32)D_800837C4, 65},
    {2, 2, 5, 5, 0, 0, 0, 2, (s32)D_800837BC, 65},     {0, 0, 5, 5, 0, 0, 0, 0, (s32)D_800837B4, 4096},
};
