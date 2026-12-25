/*
 * effects.c: visual effects and particles with their script commands.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "effects.h"
#include "spadstack.h"
#include <inline_c.h>
#ifdef PLATFORM_PC
#include "psxpc.h"
#endif

#ifdef PLATFORM_PC
/* Called before its declaration below: C89 declares it implicitly as
 * returning int there, which MSVC refuses to redeclare as void. */
extern void func_8006371C(s32 a, s32 b, s32 c);
#endif

s32 D_800CD2E0;
u8 *D_800CD2FC;
s32 D_800CD300;
s32 D_800CD3DC;
s32 D_800CD3E0;
s32 D_800CD3E4;
s16 D_800CD430;
s16 D_800CD432;
s16 D_800CD434;
s16 D_800CD436;
s32 D_800CD438;
s16 D_800CD51A;
s16 D_800CD51C;
s16 D_800CD51E;
s16 D_800CD520;
s16 D_800CD522;
s16 D_800CD528;
s32 D_800CD52C;
s32 D_800CD530;
s32 D_800CD534;
s32 D_800CD538;
s32 D_800CD53C;
s16 D_800CD540;
s16 D_800CD542;
s32 D_800CD548;

s32 func_80082BCC(void)
{
    return 2;
}

void func_80082BD4(s32 *v, s32 a)
{
    VECTOR d;
    VECTOR s;
    VECTOR n;
    s32 num;
    s32 den;

    num = 0;
    den = 0;
    d.vx = v[0] - *(s32 *)(D_800CDC64 + 0x1E4);
    d.vy = v[1] - *(s32 *)(D_800CDC64 + 0x1E8);
    d.vz = v[2] - *(s32 *)(D_800CDC64 + 0x1EC);
    if ((u32)(d.vx + 0x8000) > 0x10000 || (u32)(d.vy + 0x8000) > 0x10000 || (u32)(d.vz + 0x8000) > 0x10000)
    {
        s.vx = d.vx >> 12;
        s.vy = d.vy >> 12;
        s.vz = d.vz >> 12;
        VectorNormal(&s, &n);
    }
    else
    {
        VectorNormal(&d, &n);
    }
    *(s32 *)(D_800CDC64 + 0x214) = (n.vx * a) >> 12;
    *(s32 *)(D_800CDC64 + 0x218) = (n.vy * a) >> 12;
    *(s32 *)(D_800CDC64 + 0x21C) = (n.vz * a) >> 12;
    s.vx = ABS(*(s32 *)(D_800CDC64 + 0x214));
    s.vy = ABS(*(s32 *)(D_800CDC64 + 0x218));
    s.vz = ABS(*(s32 *)(D_800CDC64 + 0x21C));
    if (s.vx >= s.vy && s.vx >= s.vz)
    {
        num = d.vx;
        den = *(s32 *)(D_800CDC64 + 0x214);
    }
    else if (s.vy >= s.vx && s.vy >= s.vz)
    {
        num = d.vy;
        den = *(s32 *)(D_800CDC64 + 0x218);
    }
    else if (s.vz >= s.vx && s.vz >= s.vy)
    {
        num = d.vz;
        den = *(s32 *)(D_800CDC64 + 0x21C);
    }
    if (den != 0)
    {
        script->result = num / den;
    }
    if (script->result < 0)
    {
        script->result = -script->result;
    }
    if (script->result == 0)
    {
        *(VECTOR *)(D_800CDC64 + 0x214) = D_8003571C;
        *(s32 *)(D_800CDC64 + 0x1E4) = v[0];
        *(s32 *)(D_800CDC64 + 0x1E8) = v[1];
        *(s32 *)(D_800CDC64 + 0x1EC) = v[2];
    }
}

s32 func_80082EC0(void)
{
    u8 *a;
    u8 *p;
    u8 *o;
    s32 v;

    v = ARG(0);
    o = D_800CDC64;
    script->result = 0;
    *(s32 *)(o + 0x21C) = 0;
    *(s32 *)(o + 0x218) = 0;
    p = *(u8 **)(o + 0x54);
    *(s32 *)(o + 0x214) = 0;
    if (p)
    {
        a = *(u8 **)(p + 0x58);
        if (a)
        {
            if (v >= a[0x92])
            {
                func_8009BEA4(D_800CD234);
            }
            else
            {
                v += a[0x91];
                func_80082BD4((s32 *)(*(u8 **)(*(u8 **)(o + 0x38) + 0x38) + (v << 4)), ARG(1));
            }
        }
    }
    return 2;
}

s32 func_80082F64(void)
{
    s32 v[3];
    u8 *o;

    script->result = 0;
    o = D_800CDC64;
    *(s32 *)(o + 0x21C) = 0;
    *(s32 *)(o + 0x218) = 0;
    *(s32 *)(o + 0x214) = 0;
    v[0] = ARG(0);
    v[1] = ARG(1);
    v[2] = ARG(2);
    func_80082BD4(v, ARG(3));
    return 2;
}

s32 func_80082FC8(void)
{
    return 2;
}

s32 func_80082FD0(void)
{
    script->result = D_800CDC6C->unk3C[ARG(0) + 0x886];
    return 2;
}

s32 func_80083000(void)
{
    D_800CDC6C->unk3C[ARG(0) + 0x886] = ARG(1);
    return 2;
}

void func_80083030(s32 a, s32 id)
{
    for (; a; a = *(s32 *)a)
    {
        if (((u8 *)a)[0x46] == id)
        {
            if (((u8 *)a)[0x47] == 1)
            {
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[0].v =
                    *(u16 *)((u8 *)a + 0x18) +
                    (rsin(((*(s16 *)((u8 *)a + 0x1C) + *(s32 *)(D_800CDC9C + 0x60)) << 7) & 0xF80) >> 5);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[2].v =
                    *(u16 *)((u8 *)a + 0x20) +
                    (rsin(((*(s16 *)((u8 *)a + 0x24) + *(s32 *)(D_800CDC9C + 0x60)) << 7) & 0xF80) >> 5);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[4].v =
                    *(u16 *)((u8 *)a + 0x28) +
                    (rsin(((*(s16 *)((u8 *)a + 0x2C) + *(s32 *)(D_800CDC9C + 0x60)) << 7) & 0xF80) >> 5);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[1].v =
                    *(u16 *)((u8 *)a + 0x1C) +
                    (rsin((((*(s16 *)((u8 *)a + 0x18) >> 1) + *(s32 *)(D_800CDC9C + 0x60)) << 6) & 0xFC0) >> 6);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[3].v =
                    *(u16 *)((u8 *)a + 0x24) +
                    (rsin((((*(s16 *)((u8 *)a + 0x18) >> 1) + *(s32 *)(D_800CDC9C + 0x60)) << 6) & 0xFC0) >> 6);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[5].v =
                    *(u16 *)((u8 *)a + 0x2C) +
                    (rsin((((*(s16 *)((u8 *)a + 0x18) >> 1) + *(s32 *)(D_800CDC9C + 0x60)) << 6) & 0xFC0) >> 6);
            }
            if (((u8 *)a)[0x47] == 3)
            {
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[0].v =
                    *(u16 *)((u8 *)a + 0x18) +
                    (rsin(((*(s16 *)((u8 *)a + 0x1C) + *(s32 *)(D_800CDC9C + 0x60)) << 7) & 0xF80) >> 5);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[2].v =
                    *(u16 *)((u8 *)a + 0x20) +
                    (rsin(((*(s16 *)((u8 *)a + 0x24) + *(s32 *)(D_800CDC9C + 0x60)) << 7) & 0xF80) >> 5);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[4].v =
                    *(u16 *)((u8 *)a + 0x28) +
                    (rsin(((*(s16 *)((u8 *)a + 0x2C) + *(s32 *)(D_800CDC9C + 0x60)) << 7) & 0xF80) >> 5);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[1].v =
                    *(u16 *)((u8 *)a + 0x1C) +
                    (rsin((((*(s16 *)((u8 *)a + 0x18) >> 1) + *(s32 *)(D_800CDC9C + 0x60)) << 6) & 0xFC0) >> 6);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[3].v =
                    *(u16 *)((u8 *)a + 0x24) +
                    (rsin((((*(s16 *)((u8 *)a + 0x18) >> 1) + *(s32 *)(D_800CDC9C + 0x60)) << 6) & 0xFC0) >> 6);
                ((SwayDst *)*(u8 **)((u8 *)a + 0x48))->s[5].v =
                    *(u16 *)((u8 *)a + 0x2C) +
                    (rsin((((*(s16 *)((u8 *)a + 0x18) >> 1) + *(s32 *)(D_800CDC9C + 0x60)) << 6) & 0xFC0) >> 6);
            }
        }
    }
}

s32 func_8008335C(void)
{
    return 2;
}

u8 *func_80083364(u8 *o)
{
    D_800CE0A8.slot.flag = 0xE;
    if (*(s32 *)(o + 0x114) & 0x400)
    {
        return func_800589CC(o, 1);
    }
    return (u8 *)&D_800CE0A8.slot;
}

void func_800833A8(u8 *o)
{
    Vec4 v;
    u8 *px;
    u8 *py;
    u8 *pz;
    u8 id;
    s32 h;

    v = D_8003572C;
    *(s16 *)(o + 0x48A) = 0;
    if (*(u16 *)(NULLSAFE(u8 *, func_80083364(o)) + 0xE) & 0x200)
    {
        id = *(func_80083364(o) + 0x16);
        px = func_8006276C(D_800CD268, D_800CCFA4, id);
        py = func_8006276C(D_800CD270, D_800CCFA4, id);
        pz = func_8006276C(D_800CD278, D_800CCFA4, id);
        if (px != 0 && py != 0 && pz != 0)
        {
            v.a = *(s32 *)(px + 0xC);
            v.b = *(s32 *)(py + 0xC);
            v.c = *(s32 *)(pz + 0xC);
            if ((*(u16 *)(NULLSAFE(u8 *, func_800589CC(o, 1)) + 0xE) & 0xF) == 0xB)
            {
                if (!(*(s32 *)(D_800CDC9C + 0x60) & 3))
                {
                    h = func_80062D60((s32)o, D_800CD280, D_800CD25C, 0);
                    func_80062E50(h, 3, v.a / 128, v.b / 128, v.c / 128);
                }
                *(s32 *)(o + 0x224) += v.a / 192;
                *(s32 *)(o + 0x228) += v.b / 192;
                *(s32 *)(o + 0x22C) += v.c / 192;
            }
            else
            {
                *(s32 *)(o + 0x224) += v.a >> 6;
                *(s32 *)(o + 0x228) += v.b >> 6;
                *(s32 *)(o + 0x22C) += v.c >> 6;
            }
        }
    }
}

s32 func_8008361C(void)
{
    s32 a = ARG(0);
    s32 d = ARG(1);
    s32 f;

    if (d < 0x41)
    {
        func_80081D58(*(s32 *)(D_800CDC64 + 0x5C), a, d, d >> 1, d >> 2);
    }
    else
    {
        f = 0x80 - d;
        func_80081D58(*(s32 *)(D_800CDC64 + 0x5C), a, f, f >> 1, f >> 2);
    }
    func_80081BF0(*(s32 *)(D_800CDC64 + 0x5C), a, D_800CD234, (*(s32 *)(D_800CDC9C + 0x60) << 9) & 0x800,
                  (*(s32 *)(D_800CDC9C + 0x60) << 8) & 0x800, 0x1000, 0x1000);
    func_80083030(*(s32 *)(D_800CDC64 + 0x5C), a);
    return 2;
}

s32 func_800836EC(void)
{
    script->result = 0x3D090;
    return 2;
}

void func_80083700(s32 a, s32 *b, s32 *c)
{
    D_800CD2E0 &= ~(1 << a);
    func_8003E638(func_8003E0F8((char *)c[6]));
    func_8009BD9C(b[5]);
}

void func_80083758(void)
{
    s32 off;
    s32 i;
    s32 one;

    i = 0;
    one = 1;
    off = 0;
    do
    {
        if ((one << i) & D_800CD2E0)
        {
            func_8009BD9C(*(s32 *)(D_801F4D9C + 0x18 + off));
        }
        i++;
        off += 0x2C;
    } while (i < 0x20);
    D_800CD2E0 = 0;
}

#define FADE(f)                                                                                                        \
    t = *(s16 *)(c + (f));                                                                                             \
    if (d > 0)                                                                                                         \
    {                                                                                                                  \
        if (d >= t)                                                                                                    \
        {                                                                                                              \
            r = 0;                                                                                                     \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            r = t - d;                                                                                                 \
        }                                                                                                              \
        *(s16 *)(c + (f)) = r;                                                                                         \
    }                                                                                                                  \
    else                                                                                                               \
    {                                                                                                                  \
        if (d < t - 0xFF)                                                                                              \
        {                                                                                                              \
            r = t;                                                                                                     \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            r = t - d;                                                                                                 \
        }                                                                                                              \
        *(s16 *)(c + (f)) = r;                                                                                         \
    }
void func_800837D0(u8 *c, u8 *out, s32 d)
{
    s32 t;
    s32 r;

    FADE(0x18);
    FADE(0x1A);
    FADE(0x1C);
    out[4] = *(s16 *)(c + 0x18);
    out[5] = *(s16 *)(c + 0x1A);
    out[6] = *(s16 *)(c + 0x1C);
}
#undef FADE

s32 func_80083890(s32 a, u8 *b, u8 *c)
{
    u8 *t;
    s32 u;
    s32 cx;
    s32 cols;
    s32 rows;
    s32 w;
    s32 v;
    s32 h;
    s32 i;
    u8 *p;
    s32 x;
    s32 y;
    s32 z;
    s32 clut;

    t = func_8003ECC0(*(char **)(c + 0x18));
    if (t != NULL)
    {
        *(u8 **)(b + 0x1C) = t;
        x = *(u16 *)(t + 2) & 0x3F;
        u = (*(s32 *)(t + 4) & 0x3C00) == 0x1000 ? x << 2 : x << 1;
        v = *(s32 *)(t + 4) & 0xFF;
        *(u16 *)(b + 0x22) =
            GetTPage((*(s32 *)(t + 4) & 0x3C00) != 0x1000, 1, *(u16 *)(t + 2) & 0x3C0, *(s32 *)(t + 4) & 0x100);
        clut = (*(u32 *)(t + 8) >> 8) & 0xFFF;
        if (clut & 0xF00)
        {
            cx = ((clut >> 8) << 6) + 0x2C0;
        }
        else
        {
            cx = 0x300;
        }
        *(u16 *)(b + 0x20) = GetClut(cx, t[9]);
        rows = *(u16 *)(c + 0x10) & 0xFF;
        cols = *(u16 *)(c + 0x10) >> 8;
        w = *(s16 *)(b + 0x24) = (cols >= 2)
                                     ? (y = t[0], ((*(s32 *)(t + 4) & 0x3C00) == 0x1000) ? (y << 1) / cols : y / cols)
                                     : (y = t[0], ((*(s32 *)(t + 4) & 0x3C00) == 0x1000) ? y << 1 : y);
        h = *(s16 *)(b + 0x26) = (rows >= 2) ? t[1] / rows : t[1];
        p = *(u8 **)(b + 0x14);
        for (i = 0; i < *(s16 *)(b + 0x1A); i++)
        {
            *(s16 *)(p + 0x14) = (cols >= 2) ? u + (rand() % cols) * w : u;
            *(s16 *)(p + 0x16) = (rows >= 2) ? v + (rand() % rows) * h : v;
            p += 0x2C;
        }
        *(s16 *)(b + 0x10) = 0;
        *(u16 *)(b + 0x18) &= ~0x800;
        return 1;
    }
    *(u16 *)(b + 0x18) |= 0x800;
    if ((*(s16 *)(b + 0x10))++ >= 0x3D)
    {
        func_80083700(a, (s32 *)b, (s32 *)c);
    }
    return 0;
}

s32 func_80083C00(s32 x, s32 y)
{
    s32 v = ((x * y * 40) >> 12) + x;
    s32 r;

    if (v >= 0)
    {
        if (v < 0x100)
        {
            r = v;
        }
        else
        {
            r = 0xFF;
        }
    }
    else
    {
        r = 0;
    }
    return r;
}

s16 func_80083C44(s32 type, s32 *pos, s32 count, s32 scale)
{
    EmitDef *def;
    Emitter *e;
    Particle *p;
    s32 i;
    s32 n;
    s32 life;
    s32 life2;
    s32 shade;
    s32 v;
    s32 t;

    def = (EmitDef *)D_800C3C50 + type;
    if (count > 32)
    {
        count = 32;
    }
    for (i = 0; i < 32; i++)
    {
        if (!(((u32)D_800CD2E0 >> i) & 1))
        {
            e = &D_801F4DA0[i];
            e->type = type;
            e->pos[0] = pos[0];
            e->pos[1] = pos[1];
            e->pos[2] = pos[2];
            e->timer = 12000;
            e->flags = 0x800;
            if (*(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x27C) <= *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x1F8))
            {
                e->flags = 0x1800;
            }
            if ((!(def->flags & 0x200) ||
                 *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x27C) > *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x1F8)) &&
                (!(def->flags & 0x100) ||
                 *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x27C) <= *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x1F8)) &&
                def->texture != NULL)
            {
                e->parts = (Particle *)func_8009BD2C(count * sizeof(Particle), 0, 1);
                if (e->parts != NULL)
                {
                    func_8003E738((s32)def->texture);
                    e->unk10 = 0;
                    e->count = count;
                    e->kind = def->kind;
                    p = e->parts;
                    if (!(def->flags & 0x80))
                    {
                        e->flags |= 0x20;
                    }
                    life = 0;
                    if (scale != 0)
                    {
                        life = (def->life * scale * 40) >> 12;
                    }
                    life2 = 0;
                    if (scale != 0)
                    {
                        if (def->life2 != 0)
                        {
                            life2 = (def->life2 * scale * 40) >> 12;
                        }
                        else
                        {
                            life2 = life;
                        }
                    }
                    for (n = 0; n < count; p++, n++)
                    {
                        p->vx = def->spread_x != 0 ? rand() % (def->spread_x * 2 + 1) - def->spread_x : 0;
                        p->vz = def->spread_z != 0 ? rand() % (def->spread_z * 2 + 1) - def->spread_z : 0;
                        p->vy2 = def->spread_y != 0 ? rand() % (def->spread_y * 2 + 1) - def->spread_y : 0;
                        v = 0;
                        if (def->rise != 0)
                        {
                            if (def->flags & 0x800)
                            {
                                v = -def->rise - rand() % ((def->rise >> 1) + 1);
                            }
                            else if (def->flags & 0x400)
                            {
                                v = -(rand() % def->rise);
                            }
                            else
                            {
                                v = rand() % (def->rise * 2 + 1) - def->rise;
                            }
                        }
                        p->vy = v;
                        v = def->size != 0 ? (def->size >> 1) + ((rand() % def->size) >> 1) : 0;
                        p->size = v;
                        p->size2 = v;
                        if (def->spin != 0)
                        {
                            v = rand() % def->spin;
                        }
                        else
                        {
                            v = 0;
                        }
                        p->spin = v;
                        shade = 0;
                        if (def->shade != 0)
                        {
                            shade = rand() % (def->shade * 2 + 1) - def->shade;
                        }
                        p->r = func_80083C00(def->r, shade);
                        p->g = func_80083C00(def->g, shade);
                        p->b = func_80083C00(def->b, shade);
                        v = rand();
                        if (life == 0)
                        {
                            p->life = v % def->life + 1;
                        }
                        else
                        {
                            p->life = v % life + 1;
                        }
                        if (def->life2 != 0)
                        {
                            v = rand();
                            if (life2 == 0)
                            {
                                t = v % def->life2 + 1;
                            }
                            else
                            {
                                t = v % life2 + 1;
                            }
                        }
                        else
                        {
                            t = p->life;
                        }
                        p->life2 = t;
                        if (def->flags & 4)
                        {
                            func_800A67A4(p, 0, 8);
                            p->ox = rand() % 64 - 32;
                            p->oy = 0;
                            p->oz = rand() % 64 - 32;
                        }
                    }
                    D_800CD2E0 |= 1 << i;
                    return i + 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

void func_80084424(s32 a, s32 *v)
{
    s32 i = a;
    s32 m = 1 << (i - 1);

    if (D_800CD2E0 & m)
    {
        D_801F4D74[i].pos = *(Quad *)v;
    }
}

void func_800844A0(s32 a, s32 v)
{
    s32 i = a;
    s32 m = 1 << (i - 1);

    if (D_800CD2E0 & m)
    {
        *(s16 *)(D_801F4D9C + i * 0x2C) = v;
    }
}

s32 func_800844E4(s32 a, s32 x, s32 y, s32 z)
{
    FxSlot *slot;
    u8 *tab;
    u8 *p;
    s32 i;
    s32 r;
    s32 n = a;
    s32 m = 1 << (n - 1);

    if (D_800CD2E0 & m)
    {
        slot = &D_801F4D74[n];
        tab = (u8 *)D_800C3C50 + *(s16 *)((u8 *)slot + 0x12) * 0x1C;
        p = *(u8 **)((u8 *)slot + 0x14);
        for (i = 0; i < *(s16 *)((u8 *)slot + 0x1A); i++)
        {
            r = 0;
            if (tab[0xC])
            {
                r = rand() % (tab[0xC] * 2 + 1) - tab[0xC];
            }
            *(s16 *)(p + 0x18) = func_80083C00(x, r);
            *(s16 *)(p + 0x1A) = func_80083C00(y, r);
            *(s16 *)(p + 0x1C) = func_80083C00(z, r);
            p += 0x2C;
        }
    }
}

u8 *func_80084658(u8 *a, u8 *b, u8 *c, s32 d)
{
    u8 *p = D_800CDD98;

    p[3] = 9;
    D_800CDD98[7] = 0x2C;
    D_800CDD98 += 0x28;
    if ((ARGS[0].type & 0x20) || d)
    {
        func_800837D0(c, p, *(s16 *)(a + 0x12));
    }
    else
    {
        p[4] = *(u16 *)(c + 0x18);
        p[5] = *(u16 *)(c + 0x1A);
        p[6] = *(u16 *)(c + 0x1C);
    }
    if ((ARGS[0].type & 1) || d)
    {
        SetSemiTrans((POLY_FT4 *)p, 1);
    }
    *(u16 *)(p + 0xE) = *(u16 *)(b + 0x20);
    *(u16 *)(p + 0x16) = *(u16 *)(b + 0x22);
    p[0xC] = *(u16 *)(c + 0x14);
    p[0xD] = *(u16 *)(c + 0x16);
    func_80086C54(p, *(s16 *)(b + 0x24), *(s16 *)(b + 0x26));
    return p;
}

/* Updates the live particle emitters and draws their sprites. */
#ifdef NON_MATCHING
#define FX_PLAYER (*(u8 **)(D_800CDC9C + 0x58))
#define FX_WET()  (*(s32 *)(FX_PLAYER + 0x27C) > *(s32 *)(FX_PLAYER + 0x1F8))
#define FX_FLAGS  (*(s32 *)SCRATCHPAD_ADDR(0))
#define FX_ABS(x) ((x) >= 0 ? (x) : -(x))

extern s8 D_801F8AD8[];

/* Matches but for register allocation and scheduling (flag setup, rotated sprite corners). */
void func_80084794(MATRIX *rot)
{
    s16 *sxy;
    s32 i;
    SVECTOR scr;
    MATRIX m;
    SVECTOR v;
    VECTOR unused;
    s32 unused2[2];
    long flag;
    long depth;
    Emitter *e;
    EmitDef *def;
    Particle *p;
    POLY_FT4 *prim;
    s32 f;
    s32 range;
    s32 slow;
    u16 near;
    s32 z;
    s32 scale;
    s32 k;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 a;
    s32 c;
    s32 s;
    s32 ch;
    s32 sw;
    s32 sh;
    s32 cw;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 y3;
    s32 t;
    s32 d;
    s32 g;
    u32 *ot;

    if (D_800CD2E0 == 0 || *(s16 *)(D_800CDC9C + 0x164) != 0)
    {
        return;
    }
    sxy = (s16 *)&scr;
    for (i = 0; i < 32; i++)
    {
        if (!(((u32)D_800CD2E0 >> i) & 1))
        {
            continue;
        }
        e = &D_801F4DA0[i];
        def = (EmitDef *)D_800C3C50 + e->type;
        if ((e->flags & 0x800) && (s16)func_80083890(i, (u8 *)e, (u8 *)def) == 0)
        {
            continue;
        }
        p = e->parts;
        e->flags = (e->flags & 4) ? e->flags & ~4 : e->flags | 4;
        f = def->flags;
        e->unk10++;
        FX_FLAGS = f;
        slow = 0;
        range = e->timer;
        if (!FX_WET())
        {
            slow = (f & 0x100) == 0;
        }
        if (--e->kind == -1 || ((f & 0x100) && FX_WET()) || ((f & 0x200) && !FX_WET()))
        {
            goto kill;
        }
        if (e->flags & 0x1000)
        {
            if (FX_WET())
            {
                goto kill;
            }
        }
        else if (!FX_WET())
        {
            goto kill;
        }
        if (FX_ABS(v.vx = e->pos[0] - *(s32 *)(D_800CDC9C + 0x14)) > range)
        {
            goto kill;
        }
        if (FX_ABS(v.vy = e->pos[1] - *(s32 *)(D_800CDC9C + 0x18)) > range)
        {
            goto kill;
        }
        if (FX_ABS(v.vz = e->pos[2] - *(s32 *)(D_800CDC9C + 0x1C)) > range)
        {
            goto kill;
        }
        PushMatrix();
        RotTrans(&v, (VECTOR *)m.t, &flag);
        SetRotMatrix(rot);
        SetTransMatrix(&m);
#ifdef PLATFORM_PC
        psx_tween_depth(2);
#endif
        z = RotTransPers(&v, (long *)sxy, &depth, &flag) >> 1;
#ifdef PLATFORM_PC
        psx_tween_depth(1);
#endif
        PopMatrix();
        if (z == 0)
        {
            goto kill;
        }
        scale = 0x3C000 / z;
        if ((e->flags & 0x20) && z > 0x190)
        {
            e->flags &= ~0x20;
            for (k = 0; k < e->count; k++, p++)
            {
                p->life = ((scale * (s16)p->life) >> 12) + 2;
                p->life2 = ((scale * (s16)p->life2) >> 12) + 2;
            }
            p = e->parts;
        }
        z -= 0x20;
        near = (u32)(z - 1) < 0x7CF;
        for (k = 0; k < e->count; k++, p++)
        {
            if (p->spin != 0)
            {
                p->spin--;
                continue;
            }
            if (near)
            {
                prim = (POLY_FT4 *)func_80084658((u8 *)def, (u8 *)e, (u8 *)p, slow);
                x = ((scale * p->vx) >> 12) + sxy[0];
                if (x > SCREEN_LEFT)
                {
                    y = ((scale * p->vz) >> 12) + sxy[1];
                    if (y > 0)
                    {
                        if ((FX_FLAGS & 0x80) || (e->flags & 0x20))
                        {
                            w = ((scale * (s16)p->life) >> 12) + 2;
                            h = ((scale * (s16)p->life2) >> 12) + 2;
                        }
                        else
                        {
                            w = (s16)p->life;
                            h = (s16)p->life2;
                        }
                        t = FX_FLAGS;
                        if (t & 4)
                        {
                            p->angle += p->ox;
                            a = p->angle & 0xFF;
                            c = D_801F8AD8[(a + 0x40) & 0xFF];
                            s = D_801F8AD8[a];
                            ch = (c * h) >> 7;
                            sw = (s * w) >> 7;
                            sh = (s * h) >> 7;
                            cw = (c * w) >> 7;
                            x0 = x + sw;
                            y0 = y - ch;
                            x1 = x + cw;
                            y1 = y + sh;
                            x2 = x - cw;
                            y2 = y - sh;
                            if (t & 2)
                            {
                                x3 = x2;
                                y3 = y2;
                            }
                            else
                            {
                                x3 = x - sw;
                                y3 = y + ch;
                            }
                            prim->x0 = x0;
                            prim->y0 = y0;
                            prim->x1 = x1;
                            prim->y1 = y1;
                            prim->x2 = x2;
                            prim->y2 = y2;
                            prim->x3 = x3;
                            prim->y3 = y3;
                        }
                        else
                        {
                            w >>= 1;
                            h >>= 1;
                            prim->x0 = x - w;
                            prim->y0 = y - h;
                            prim->x1 = x + w;
                            prim->y1 = y - h;
                            prim->x2 = x - w;
                            prim->y2 = y + h;
                            prim->x3 = x + w;
                            prim->y3 = y + h;
                        }
#ifdef PLATFORM_PC
                        psx_tween_anchor(&prim->x0, 4, 8, sxy);
#endif
                        ot = (u32 *)(D_800CDCC4 + ((z * 2) & 0x1FFC));
                        *(u32 *)prim = (*(u32 *)prim & 0xFF000000) | (*ot & 0xFFFFFF);
                        *ot = (*ot & 0xFF000000) | OTLINK(prim);
                    }
                }
            }
            if (p->size2 != 0 && e->unk10 >= p->size2)
            {
                p->size2 = e->unk10 + p->size;
                p->vx = def->spread_x != 0 ? rand() % (def->spread_x * 2 + 1) - def->spread_x : 0;
                p->vz = def->spread_z != 0 ? rand() % (def->spread_z * 2 + 1) - def->spread_z : 0;
                p->vy2 = def->spread_y != 0 ? rand() % (def->spread_y * 2 + 1) - def->spread_y : 0;
                t = 0;
                if (def->rise != 0)
                {
                    if (def->flags & 0x800)
                    {
                        t = -def->rise - rand() % ((def->rise >> 1) + 1);
                    }
                    else if (def->flags & 0x400)
                    {
                        t = -(rand() % def->rise);
                    }
                    else
                    {
                        t = rand() % (def->rise * 2 + 1) - def->rise;
                    }
                }
                p->vy = t;
                if (def->flags & 0x20)
                {
                    t = 0;
                    if (def->shade != 0)
                    {
                        t = rand() % (def->shade * 2 + 1) - def->shade;
                    }
                    p->r = func_80083C00(def->r, t);
                    p->g = func_80083C00(def->g, t);
                    p->b = func_80083C00(def->b, t);
                }
            }
            else
            {
                a = p->vy;
                if (abs(a) < def->speed)
                {
                    if (FX_WET() || (FX_FLAGS & 0x100))
                    {
                        g = a + def->gravity;
                    }
                    else
                    {
                        g = a;
                    }
                    p->vy = g;
                }
                if (slow && !(*(s32 *)(D_800CDC9C + 0x60) & 3))
                {
                    p->vy >>= 1;
                    p->vy2 >>= 1;
                }
                p->vz += p->vy;
                if (FX_FLAGS & 8)
                {
                    t = p->vx;
                    x = rand();
                    if (x & 1)
                    {
                        d = t;
                    }
                    else if (x & 2)
                    {
                        d = t - p->vy2;
                    }
                    else
                    {
                        d = t + p->vy2;
                    }
                    p->vx = d;
                }
                else
                {
                    p->vx += p->vy2;
                }
                if (p->vy2 != 0 && def->drag != 0)
                {
                    if (abs(p->vy2) < def->drag)
                    {
                        p->vy2 = 0;
                    }
                    else if (def->drag < p->vy2)
                    {
                        p->vy2 -= def->drag;
                    }
                    else
                    {
                        p->vy2 += def->drag;
                    }
                }
            }
        }
        continue;
kill:
        func_80083700(i, (s32 *)e, (s32 *)def);
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80084794);
#endif

s32 func_800853B4(void)
{
    s32 v[3];

    v[0] = ARG(1);
    v[1] = ARG(2);
    v[2] = ARG(3);
    script->result = (s16)func_80083C44(ARG(0), v, ARG(4), ARG(5));
    return 2;
}

s32 func_8008541C(void)
{
    func_800844E4(ARG(0), ARG(1), ARG(2), ARG(3));
    return 2;
}

s32 func_8008545C(void)
{
    *(s16 *)&D_801F4D9E[ARG(0) * 44] = ARG(1);
    return 2;
}

s32 func_80085498(void)
{
    s32 v[3];

    v[0] = ARG(1);
    v[1] = ARG(2);
    v[2] = ARG(3);
    func_80084424(ARG(0), v);
    return 2;
}

s32 func_800854E4(void)
{
    func_800844A0(ARG(0), ARG(1));
    return 2;
}

s32 func_80085514(void)
{
    script->result = D_800CDE80;
    return 2;
}

void func_8008552C(void)
{
}

s32 D_800CD2E4;

typedef struct PartEnt
{
    u8 pad[6];
    s16 id;
    u8 pad2[4];
} PartEnt;

void func_80085534(u8 *o, u8 *p)
{
    u8 *e;
    PartEnt *base;
    u8 *s;
    u8 *tab;
    s32 i;
    s16 t;

    if (*(s16 *)(o + 0x38) == 0 && *(s32 *)(o + 0x58) != 0)
    {
        if (p == 0)
        {
            p = func_80057800(o + 0x1C);
        }
        if (*(u8 **)(o + 0x14) != 0)
        {
            *(s32 *)(*(u8 **)(o + 0x14) + 0x18) = *(s32 *)(o + 0x18);
        }
        if (*(u8 **)(o + 0x18) != 0)
        {
            *(s32 *)(*(u8 **)(o + 0x18) + 0x14) = *(s32 *)(o + 0x14);
        }
        else
        {
            D_800CCC74 = *(u8 **)(o + 0x14);
        }
        e = *(u8 **)(o + 0x58);
        tab = 0;
        base = (PartEnt *)(e + *(s32 *)(e + 0x78));
        if (e[0x90] == 0)
        {
            tab = *(u8 **)(o + 0x60);
        }
        if (*(s32 *)(e + 0x6C) != 0)
        {
            for (i = 0; i < *(s32 *)(e + 0x6C); i++)
            {
                if (e[0x90] == 0)
                {
                    s = tab + (base + i)->id * 0x28;
                }
                else
                {
                    s = (u8 *)D_800D11E0 + *(s16 *)(*(u8 **)(p + 0x5C) + (base + i)->id * 2) * 0x28;
                }
                t = *(u16 *)(s + 0x18) - 1;
                *(u16 *)(s + 0x18) = t;
                if (t == 0 && (s[0xF] & 1))
                {
                    func_8003D4CC((*(u32 *)(s + 8) >> 20) & 0xF, s[6], s[0xB]);
                    if (e[0x90] != 0)
                    {
                        func_8003DC64((*(u32 *)(s + 8) >> 8) & 0xFFF);
                    }
                    else
                    {
                        func_8003DCBC((*(u32 *)(s + 8) >> 8) & 0xFFF);
                    }
                    s[0xF] &= 0xFC;
                }
            }
        }
        if (*(s32 *)(o + 0x60) != 0)
        {
            func_8009BD9C(*(s32 *)(o + 0x60));
        }
        func_8009BD9C(*(s32 *)(o + 0x58));
        func_8003C8CC(D_800CD2E4, o);
    }
}
u8 *func_80085774(u8 *data, char *name)
{
    s32 *mem;
    u8 *n;
    u8 *h;
    u8 *p;
    u8 *q;
    u8 *e;
    u8 *r;
    s32 i;
    s32 j;

    n = func_8003C85C(D_800CD2E4);
    *(s32 *)(n + 0x48) = *(s32 *)(D_800CDC9C + 0x170);
    h = data;
    *(void **)(n + 0x58) = func_8009BD2C(*(s32 *)(h + 0x18) - *(s32 *)(h + 0x7C) + *(s32 *)(h + 0x6C) * 40, 0, 1);
    func_8009BC28(*(s32 *)(n + 0x58), h, *(s32 *)(h + 0x18) - *(s32 *)(h + 0x7C) + *(s32 *)(h + 0x6C) * 40);
    *(u8 **)(n + 0x14) = D_800CCC74;
    h = *(u8 **)(n + 0x58);
    if (D_800CCC74 != NULL)
    {
        *(u8 **)(D_800CCC74 + 0x18) = n;
    }
    D_800CCC74 = n;
    strcpy((char *)(n + 0x1C), name);
    *(u8 **)(n + 0x5C) = h + *(s32 *)(h + 0x70);
    *(s32 *)(n + 0x3C) = *(s32 *)(h + 0x6C);
    if (*(s32 *)(h + 0x6C) != 0)
    {
        if (h[0x90] == 0)
        {
            *(void **)(n + 0x60) = (void *)func_8009BDC0(*(s32 *)(h + 0x6C) * 40, 1);
            func_8004DAAC(*(u8 **)(n + 0x60), data, *(s32 *)(h + 0x6C), *(s32 *)(h + 0x78), 0);
        }
        else
        {
            func_8004DAAC(NULL, data, *(s32 *)(h + 0x6C), *(s32 *)(h + 0x78), (s32)func_80057800((u8 *)name));
        }
    }
    p = h + *(s32 *)(h + 0x74);
    for (i = 0; i < 20; i++)
    {
        *(s32 *)(n + 0x34) += ((s32 *)(h + 0x1C))[i];
        for (j = 0; j < ((s32 *)(h + 0x1C))[i]; j++)
        {
            q = p + D_800BFD38[i];
            q[3] = D_800BFD24[i] | ((q[3] & 0x80) ? 2 : 0);
            if (i == 3)
            {
                r = p;
                if (h[0x90] != 0)
                {
                    e = D_800D11E0 + (*(s16 **)(func_80057800((u8 *)name) + 0x5C))[*(u16 *)(p + 0x36)] * 40;
                }
                else
                {
                    e = *(u8 **)(n + 0x60) + *(u16 *)(p + 0x36) * 40;
                }
                r[0x2C] += e[0x10];
                r[0x2D] += e[0x11];
                r[0x30] += e[0x10];
                r[0x31] += e[0x11];
                r[0x34] += e[0x10];
                r[0x35] += e[0x11];
                *(u16 *)(r + 0x32) = *(u16 *)(e + 0x14);
                *(u16 *)(r + 0x2E) = *(u16 *)(e + 0x16);
            }
            func_800595F4(p, 1);
            p += D_800BFCD4[i];
        }
    }
    return n;
}

void func_80085AE4(u8 *o)
{
    struct
    {
        s32 base;
        s32 pad;
        s16 pos[3];
        s16 rot[3];
        u8 rest[0x34];
    } lc;
    u8 *a;
    u8 *old;
    s32 fx, fy, c;

    if (*(s16 *)(D_800CDC9C + 0x10E) != 0 && o != 0)
    {
        c = func_8004D5C0(0xFF, 0, 0xFF);
        a = *(u8 **)(*(u8 **)(o + 0x64) + 0x58);
        if (*(u8 **)(o + 0x74) != 0)
        {
            a = *(u8 **)(o + 0x74);
        }
        lc.pos[0] = *(s32 *)(a + 0x20);
        lc.rot[0] = 0;
        lc.pos[1] = *(s32 *)(a + 0x28);
        lc.rot[1] = 0;
        lc.pos[2] = *(s32 *)(a + 0x60);
        lc.rot[2] = 0;
        lc.base = (s32)a + *(s32 *)(a + 0x74) - 0x60;
        old = *(u8 **)(D_800CDC9C + 0x254);
        *(s32 *)(D_800CDC9C + 0x254) = 0xEE6B280;
        fx = *(s32 *)(o + 0xE8);
        D_800CDC30 = fx;
        fy = *(s32 *)(o + 0xEC);
        D_800CDC34 = fy;
        if (*(s32 *)(D_800CDC9C + 0x60) >= 0x14 && *(s32 *)(D_800CDC9C + 0x260) == -1)
        {
            if (fx != fy)
            {
                D_800CDC30 = fx - *(s32 *)(o + 0x1F8);
                D_800CDC34 = fy - *(s32 *)(o + 0x1F8);
                if (*(s32 *)(a + 0x28) != 0)
                {
                    func_8006DEA8(&lc, 0);
                }
                if (*(s32 *)(a + 0x20) != 0)
                {
                    func_8006CC20(&lc, 0);
                }
            }
            else
            {
                func_8009BC28(SCRATCHPAD_ADDR(0x2C), D_800CDEA4, 4);
                if (*(s32 *)(a + 0x20) != 0)
                {
                    func_8007DAE8(&lc, 0, 0, *(s32 *)(o + 0x284));
                }
                if (*(s32 *)(a + 0x28) != 0)
                {
                    func_8007E00C(&lc, 0, 0, *(s32 *)(o + 0x284));
                }
                if (*(s32 *)(a + 0x60) != 0)
                {
                    func_8006F2EC(&lc, 0, 0, *(s32 *)(o + 0x284));
                }
            }
        }
        *(u8 **)(D_800CDC9C + 0x254) = old;
        func_8004D5C8(c);
    }
}

s32 func_80085CE4(void)
{
    Rgb4 col;
    u8 *h;
    u8 *q;
    s32 i;
    s32 n;

    col.r = ARG(0);
    col.g = ARG(1);
    col.b = ARG(2);
    if (D_800CDC64 - 0x10 != NULL && *(u8 **)(D_800CDC64 + 0x54) != NULL)
    {
        h = *(u8 **)(D_800CDC64 + 0x64);
        if (h == NULL)
        {
            h = *(u8 **)(*(u8 **)(D_800CDC64 + 0x54) + 0x58);
            if (h == NULL)
            {
                return 2;
            }
        }
        q = h + *(s32 *)(h + 0x74);
        do
        {
            for (i = 0; i < 20; i++)
            {
                for (n = ((s32 *)(h + 0x1C))[i]; n > 0; n--)
                {
                    do
                    {
                        if (D_800CDEFC >= 4 && ARG(3) != 0)
                        {
                            q[0x23] |= 2;
                            do
                            {
                                if (ARG(3) == 2)
                                {
                                    goto next;
                                }
                            } while (0);
                        }
                    } while (0);
                    if (i == 1 || i == 3)
                    {
                        col.cd = q[0x23];
                        *(s32 *)(q + 0x28) = *(s32 *)(q + 0x24) = *(s32 *)(q + 0x20) = *(s32 *)&col;
                    }
next:
                    q += D_800BFCD4[i];
                }
            }
        } while (0);
    }
    return 2;
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation, the null test on the actor pointer, and switch
 * layout. */
extern CVECTOR D_800CD2E8;

#define SCR_MODE   (*(s32 *)SCRATCHPAD_ADDR(0x8))
#define SCR_SPD    (*(s32 *)SCRATCHPAD_ADDR(0x24))
#define SCR_FLOOR  (*(s32 *)SCRATCHPAD_ADDR(0x40))
#define SCR_FWD    (*(s32 *)SCRATCHPAD_ADDR(0x5C))
#define FX_RAND(s) ((s) = (s) + ((s) >> 3) + 6 + 0xF0F0F0F0)

s32 func_80085E34(void)
{
    u8 *o;
    u8 *hdr;
    u8 *poly;
    MATRIX rot;
    MATRIX inv;
    SVECTOR dir;
    VECTOR vel;
    s32 seed;
    s32 done;
    s32 dp;
    s32 type;
    s32 n;
    s32 r;
    SVECTOR *v0;
    SVECTOR *v1;
    SVECTOR *v2;
    CVECTOR *c0;
    CVECTOR *c1;
    CVECTOR *c2;

    seed = 0x12345678;
    done = 1;
    o = D_800CDC64 - 0x10;
    if (o == NULL || *(u8 **)(o + 0x64) == NULL)
    {
        return 2;
    }
    hdr = *(u8 **)(o + 0x74);
    if (hdr == NULL)
    {
        hdr = *(u8 **)(*(u8 **)(o + 0x64) + 0x58);
        if (hdr == NULL)
        {
            return 2;
        }
    }
    poly = hdr + *(s32 *)(hdr + 0x74);
    gte_SetFarColor(0, 0, 0);
    dp = SCR_SPD << 2;
    if (SCR_MODE == 2)
    {
        dp = SCR_SPD << 4;
    }
    if (dp < 0)
    {
        dp = 0;
    }
    if (dp > 0x1000)
    {
        dp = 0x1000;
    }
    if (SCR_MODE == 2)
    {
        PushMatrix();
        RotMatrix((SVECTOR *)(D_800CDC64 + 0x22C), &rot);
        inv.t[2] = 0;
        inv.t[1] = 0;
        inv.t[0] = 0;
        inv.m[0][0] = rot.m[0][0];
        inv.m[0][1] = rot.m[1][0];
        inv.m[0][2] = rot.m[2][0];
        inv.m[1][0] = rot.m[0][1];
        inv.m[1][1] = rot.m[1][1];
        inv.m[1][2] = rot.m[2][1];
        inv.m[2][0] = rot.m[0][2];
        inv.m[2][1] = rot.m[1][2];
        inv.m[2][2] = rot.m[2][2];
        gte_SetRotMatrix(&inv);
        gte_SetTransMatrix(&inv);
        dir.vy = 0;
        dir.vx = SCR_FLOOR;
        dir.vz = SCR_FWD;
        gte_ldv0(&dir);
        gte_rtv0tr();
        gte_stlvnl(&vel);
        PopMatrix();
    }
    for (type = 0; type < 0x14; type++)
    {
        for (n = ((s32 *)(hdr + 0x1C))[type]; n > 0; n--)
        {
            if (type == 1)
            {
                v0 = (SVECTOR *)(poly + 0x8);
                v1 = (SVECTOR *)(poly + 0x10);
                v2 = (SVECTOR *)(poly + 0x18);
                c2 = (CVECTOR *)(poly + 0x28);
                c1 = (CVECTOR *)(poly + 0x24);
                c0 = (CVECTOR *)(poly + 0x20);
                poly += 0x2C;
            }
            else if (type == 3)
            {
                v0 = (SVECTOR *)(poly + 0x8);
                v1 = (SVECTOR *)(poly + 0x10);
                v2 = (SVECTOR *)(poly + 0x18);
                c2 = (CVECTOR *)(poly + 0x28);
                c1 = (CVECTOR *)(poly + 0x24);
                c0 = (CVECTOR *)(poly + 0x20);
                poly += 0x38;
            }
            else
            {
                v2 = NULL;
                v1 = NULL;
                v0 = NULL;
                c0 = &D_800CD2E8;
                c1 = &D_800CD2E8;
                c2 = &D_800CD2E8;
            }
            switch (SCR_MODE)
            {
                case 3:
                    gte_ldrgb3(c2, c1, c0);
                    gte_lddp(dp);
                    gte_dpct();
                    gte_strgb3(c2, c1, c0);
                case 0:
                    FX_RAND(seed);
                    r = seed & 0xFF;
                    v0->vx += r - 0x80;
                    v1->vx += r - 0x80;
                    FX_RAND(seed);
                    v2->vx += r - 0x80;
                    r = seed & 0xFF;
                    v0->vy += r + (SCR_SPD - 0x80);
                    v1->vy += r + (SCR_SPD - 0x80);
                    v2->vy += r + (SCR_SPD - 0x80);
                    FX_RAND(seed);
                    r = seed & 0xFF;
                    v0->vz += r - 0x80;
                    v1->vz += r - 0x80;
                    v2->vz += r - 0x80;
                    break;
                case 1:
                    FX_RAND(seed);
                    r = seed & 0x7F;
                    v0->vy += r + SCR_SPD;
                    v1->vy += r + SCR_SPD;
                    v2->vy += r + SCR_SPD;
                    if (v0->vy > SCR_FLOOR)
                    {
                        v0->vy = SCR_FLOOR;
                    }
                    else
                    {
                        done = 0;
                    }
                    if (v1->vy > SCR_FLOOR)
                    {
                        v1->vy = SCR_FLOOR;
                    }
                    else
                    {
                        done = 0;
                    }
                    if (v2->vy > SCR_FLOOR)
                    {
                        v2->vy = SCR_FLOOR;
                    }
                    else
                    {
                        done = 0;
                    }
                    break;
                case 2:
                    gte_ldrgb3(c2, c1, c0);
                    gte_lddp(dp);
                    gte_dpct();
                    gte_strgb3(c2, c1, c0);
                    v0->vx += vel.vx;
                    v1->vx += vel.vx;
                    v2->vx += vel.vx;
                    v0->vz += vel.vz;
                    v1->vz += vel.vz;
                    FX_RAND(seed);
                    v2->vz += vel.vz;
                    r = seed & 0x3F;
                    v0->vy += r + (SCR_SPD - 0x10);
                    v1->vy += r + (SCR_SPD - 0x10);
                    v2->vy += r + (SCR_SPD - 0x10);
                    break;
            }
        }
    }
    script->result = done;
    return 2;
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80085E34);
#endif

void func_80086430(u8 *o)
{
    if (*(s32 *)(o + 0x74))
    {
        func_8009BD9C(*(s32 *)(o + 0x74));
    }
    *(s32 *)(o + 0x74) = 0;
    *(s32 *)(o + 0x284) = 0;
}

s32 func_80086474(void)
{
    func_80086430(D_800CDC64 - 0x10);
    return 2;
}

void func_8008649C(u8 *o, u8 *s, VECTOR *d)
{
    u8 *s2;
    MATRIX m;
    SVECTOR rot;
    VECTOR out;
    long flag;

    if (*(s16 *)(o + 0x486) != 0)
    {
        s = NULL;
    }
    if (s != NULL && *(u8 **)(o + 0x458) == s)
    {
        d->vx = *(s32 *)(s + 0x1F4) - *(s32 *)(o + 0x438);
        d->vy = *(s32 *)(s + 0x1F8) - *(s32 *)(o + 0x43C);
        d->vz = *(s32 *)(s + 0x1FC) - *(s32 *)(o + 0x440);
        rot.vx = *(s16 *)(s + 0x23C) - *(s16 *)(o + 0x450);
        rot.vy = *(s16 *)(s + 0x23E) - *(s16 *)(o + 0x452);
        rot.vz = *(s16 *)(s + 0x240) - *(s16 *)(o + 0x454);
        ((SVECTOR *)(o + 0x23C))->vy = (rot.vy + ((SVECTOR *)(o + 0x23C))->vy) & 0xFFF;
        if (o == *(u8 **)((u8 *)D_800CDC9C + 0x54))
        {
            D_800CCD34 = (D_800CCD34 + rot.vy) & 0xFFF;
        }
        RotMatrixYXZ(&rot, &m);
        m.t[2] = 0;
        m.t[1] = 0;
        m.t[0] = 0;
        PushMatrix();
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        RotTrans((SVECTOR *)(o + 0x448), &out, &flag);
        PopMatrix();
        d->vx += out.vx - *(s16 *)(o + 0x448);
        d->vy += out.vy - *(s16 *)(o + 0x44A);
        d->vz += out.vz - *(s16 *)(o + 0x44C);
        *(s32 *)(o + 0x1E4) += out.vx - *(s16 *)(o + 0x448);
        *(s32 *)(o + 0x1E8) += out.vy - *(s16 *)(o + 0x44A);
        *(s32 *)(o + 0x1EC) += out.vz - *(s16 *)(o + 0x44C);
    }
    *(u8 **)(o + 0x458) = s;
    s2 = s;
    if (s != NULL)
    {
        *(VECTOR *)(o + 0x438) = *(VECTOR *)(s + 0x1F4);
        *(SVECTOR *)(o + 0x450) = *(SVECTOR *)(s + 0x23C);
        *(s16 *)(o + 0x448) = *(s32 *)(o + 0x1F4) + d->vx - *(s32 *)(s + 0x1F4);
        *(s16 *)(o + 0x44A) = *(s32 *)(o + 0x1F8) + d->vy - *(s32 *)(s + 0x1F8);
        *(s16 *)(o + 0x44C) = *(s32 *)(o + 0x1FC) + d->vz - *(s32 *)(s + 0x1FC);
    }
    if (s2 != NULL && (*(s32 *)(s2 + 0xC8) & 0x40000))
    {
        d->vz = 0;
        d->vy = 0;
        d->vx = 0;
    }
}

s32 func_8008674C(void)
{
    u8 *p = D_800CDC64;

    if (p != (u8 *)0x10 && *(u8 **)(p + 0x54) && *(u8 **)(*(u8 **)(p + 0x54) + 0x58))
    {
        script->result = *(s32 *)(*(u8 **)(*(u8 **)(p + 0x54) + 0x58) + 0xB0);
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

void func_80086798(MATRIX *m, s16 *p, s16 *q, SVECTOR *v)
{
    VECTOR out;
    MATRIX tm;
    long flag;
    s32 h;

    PushMatrix();
    SetRotMatrix(m);
    tm.t[2] = 0;
    tm.t[1] = 0;
    tm.t[0] = 0;
    SetTransMatrix(&tm);
    RotTrans(v, &out, &flag);
    PopMatrix();
    h = out.vy;
    if (h <= 0)
    {
        h = -h;
    }
    *p = -(h >> 2);
    *q = ratan2(out.vx, out.vz);
}

void func_8008684C(s32 *a, s16 *out_a, s16 *out_b)
{
    s32 v[3];
    s32 h;

    func_80086F9C(a, v);
    h = v[1];
    if (h <= 0)
    {
        h = -h;
    }
    *out_a = (u32)h >> 2;
    *out_b = ratan2(v[0], v[2]);
}

void func_800868B4(MATRIX *a, s16 *b, s16 *c)
{
    Bytes8 v = D_800CD2EC;

    func_80086798(a, b, c, (SVECTOR *)&v);
}

void func_800868FC(MATRIX *a, s16 *b, s16 *c)
{
    Bytes8 v = D_800CD2F4;

    func_80086798(a, b, c, (SVECTOR *)&v);
}

s32 func_80086944(s32 x, s32 y, s32 z)
{
    SVECTOR v;
    VECTOR out;
    MATRIX m;
    long flag;
    s32 ax, az, sum, t;

    v.vx = x - *(s32 *)(D_800CDC9C + 0x14);
    v.vy = y - *(s32 *)(D_800CDC9C + 0x18);
    v.vz = z - *(s32 *)(D_800CDC9C + 0x1C);
    m.t[2] = 0;
    m.t[1] = 0;
    m.t[0] = 0;
    PushMatrix();
    SetRotMatrix(&D_801F4788);
    SetTransMatrix(&m);
    RotTrans(&v, &out, &flag);
    PopMatrix();
    ax = out.vx < 0 ? -out.vx : out.vx;
    az = out.vz < 0 ? -out.vz : out.vz;
    sum = ax + az;
    if (sum == 0)
    {
        return 0;
    }
    t = out.vx * 90 / sum;
    if (t < 0)
    {
        if (out.vz < 0)
        {
            t = 0xB4 - t;
        }
        else
        {
            t += 0x168;
        }
    }
    else if (out.vz < 0)
    {
        t = 0xB4 - t;
    }
    return t;
}

s32 func_80086A70(void)
{
    script->result = func_80086944(ARG(0), ARG(1), ARG(2));
    return 2;
}

s32 D_800CDAF0;
s32 D_800CDAF4;
s32 D_800CDAF8;

void func_80086AAC(s32 *x, s32 *z)
{
    SVECTOR v;
    MATRIX m;
    VECTOR out;
    long flag;

    if (D_800CDAF8 == *(s32 *)(D_800CDC9C + 0x60))
    {
        *x = D_800CDAF0;
    }
    else
    {
        D_800CDAF8 = *(s32 *)(D_800CDC9C + 0x60);
        PushMatrix();
        v.vz = 0;
        v.vx = 0;
        v.vy = *(u16 *)(D_800CDC9C + 0x3E);
        RotMatrix(&v, &m);
        m.t[2] = 0;
        m.t[1] = 0;
        m.t[0] = 0;
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        v.vx = 0x1000;
        v.vy = 0;
        RotTrans(&v, &out, &flag);
        PopMatrix();
        D_800CDAF0 = out.vx;
        D_800CDAF4 = out.vz;
        *x = out.vx;
    }
    *z = D_800CDAF4;
}
/* Projects three vertices; returns the nearest z, or the last z. */
static inline s32 ProjectTriZ(SVECTOR *v, s16 nearest)
{
    s32 sz[3];
    s32 z;
    s32 c;

    gte_ldv3c(v);
    gte_rtpt();
    if (nearest)
    {
        gte_stsz3c(sz);
        if (sz[0] < sz[1])
        {
            c = sz[2];
            z = sz[0];
        }
        else
        {
            c = sz[2];
            z = sz[1];
        }
        if (c < z)
        {
            z = c;
        }
        return z;
    }
    gte_stsz(sz);
    return sz[0];
}

/* Same as ProjectTriZ, with the comparisons nested. */
static inline s32 ProjectQuadZ(SVECTOR *v, s16 nearest)
{
    s32 sz[3];
    s32 z;
    s32 c;

    gte_ldv3c(v);
    gte_rtpt();
    if (nearest)
    {
        gte_stsz3c(sz);
        if (sz[0] < sz[1])
        {
            c = sz[2];
            z = sz[0];
            if (c < z)
            {
                z = c;
            }
        }
        else
        {
            c = sz[2];
            z = sz[1];
            if (c < z)
            {
                z = c;
            }
        }
        return z;
    }
    gte_stsz(sz);
    return sz[0];
}

s32 func_80086B9C(SVECTOR *v, s16 nearest)
{
    return ProjectTriZ(v, nearest);
}

void func_80086C34(SVECTOR *v)
{
    gte_ldv0(&v[3]);
    gte_rtps();
}

void func_80086C54(u8 *p, s32 a, s32 b)
{
    p[0x14] = p[0xC] + a - 1;
    p[0x1D] = p[0xD] + b - 1;
    p[0x15] = p[0xD];
    p[0x1C] = p[0xC];
    p[0x24] = p[0x14];
    p[0x25] = p[0x1D];
}

s32 func_80086C98(POLY_FT4 *p, SVECTOR *v, s16 nearest)
{
    s32 z;

    z = ProjectQuadZ(v, nearest);
    gte_stsxy3_ft4(p);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&p->x3);
    return z;
}
s32 func_80086D5C(POLY_G4 *p, SVECTOR *v, s16 nearest)
{
    s32 z;

    z = ProjectQuadZ(v, nearest);
    gte_stsxy3_g4(p);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&p->x3);
    return z;
}
s32 func_80086E20(POLY_FT3 *p, SVECTOR *v, s16 nearest)
{
    s32 z;

    z = ProjectTriZ(v, nearest);
    gte_stsxy3_ft3(p);
    return z;
}

s32 func_80086EC4(s32 *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_80086F00(s32 *v)
{
    return SquareRoot0(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

s32 func_80086F54(void)
{
    s32 v[3];

    v[0] = ARG(0);
    v[1] = ARG(1);
    v[2] = ARG(2);
    script->result = func_80086F00(v);
    return 2;
}

s32 func_80086F9C(s32 *a, s32 *b)
{
    s32 d = func_80086F00(a);
    s32 k;

    if (d == 0)
    {
        return 0;
    }
    k = 0x1000 / d;
    b[0] = a[0] * k;
    b[1] = a[1] * k;
    b[2] = a[2] * k;
    return d;
}

s32 func_80087050(s32 *a, s32 b)
{
    s32 d = func_80086F00(a);
    s32 k;

    if (d == 0)
    {
        return 0;
    }
    k = (b << 12) / d;
    a[0] *= k;
    a[1] *= k;
    a[2] *= k;
    a[0] >>= 12;
    a[1] >>= 12;
    a[2] >>= 12;
    return d;
}

void func_80087128(s32 *a, s32 *b, s32 *c)
{
    c[0] = b[0] - a[0];
    c[1] = b[1] - a[1];
    c[2] = b[2] - a[2];
}

void func_80087168(s32 *a, s32 *b, s32 *c, s32 d)
{
    func_80087128(a, b, c);
    func_80087050(c, d);
}

s32 func_800871A8(s32 *a, s16 *b, long *sxy)
{
    MATRIX m;
    SVECTOR p;
    long flag;
    long pz;
    s32 t;
    s32 u;

    SetTransMatrix(&D_801F4788);
    t = a[0];
    p.vx = (b ? t + b[0] : t) - *(s32 *)(D_800CDC9C + 0x14);
    t = a[1];
    p.vy = (b ? t + b[1] : t) - *(s32 *)(D_800CDC9C + 0x18);
    u = a[2];
    p.vz = (b ? u + b[2] : u) - *(s32 *)(D_800CDC9C + 0x1C);
    RotTrans(&p, (VECTOR *)m.t, &flag);
    SetTransMatrix(&m);
#ifdef PLATFORM_PC
    psx_tween_depth(2);
    t = RotTransPers(&p, sxy, &pz, &flag) >> 1;
    psx_tween_depth(1);
    return t;
#else
    return RotTransPers(&p, sxy, &pz, &flag) >> 1;
#endif
}

s32 func_800872C4(void)
{
    script->result = rsin(ARG(0) & 0xFFF);
    return 2;
}

s32 func_800872F0(void)
{
    script->result = rsin(ARG(0) & 0xFFF) - 0x800;
    return 2;
}

s32 func_80087320(void)
{
    u8 *o = D_800CDC64;

    *(s16 *)(o + 0x22E) = ratan2(*(s32 *)(o + 0x214), *(s32 *)(o + 0x21C));
    return 2;
}

s32 func_80087360(void)
{
    u8 *o = *(u8 **)(D_800CDC9C + 0x54);
    s32 dx = ARG(0) - *(s32 *)(o + 0x1F4);
    s32 dy = ARG(1) - *(s32 *)(o + 0x1F8);
    s32 dz = ARG(2) - *(s32 *)(o + 0x1FC);

    script->result = dx * dx + dy * dy + dz * dz;
    return 2;
}

s32 func_800873D8(void)
{
    s32 v[3];

    v[0] = ARG(0);
    v[1] = ARG(1);
    v[2] = ARG(2);
    script->result = func_80087050(v, ARG(3));
    if (ARGS[0].type == 2)
    {
        *(s16 *)ARGS[0].ptr = v[0];
    }
    else
    {
        *(s32 *)ARGS[0].ptr = v[0];
    }
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = v[1];
    }
    else
    {
        *(s32 *)ARGS[1].ptr = v[1];
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = v[2];
    }
    else
    {
        *(s32 *)ARGS[2].ptr = v[2];
    }
    return 2;
}

s32 func_800874DC(void)
{
    script->result = csqrt(ARG(0));
    return 2;
}

Entry *func_80087508(s32 a)
{
    s32 i = a & 0x3F;

    if (i == 0 || i >= 0x3F)
    {
        return 0;
    }
    if (i - 1 >= 0x20)
    {
        if ((1 << (i - 0x21)) & D_800CD3E0)
        {
            return (Entry *)(D_800D2F90 + i * 0x48);
        }
        return 0;
    }
    if ((1 << (i - 1)) & D_800CD3DC)
    {
        return (Entry *)(D_800D2F90 + i * 0x48);
    }
    return 0;
}

s32 func_80087584(s32 a, s32 b)
{
    u8 *e = (u8 *)func_80087508(a);

    if (e == 0)
    {
        return 0;
    }
    *(u32 *)(e + 0x14) = (*(u32 *)(e + 0x14) & 0xFC00FFFF) | ((b & 0x3FF) << 16);
    return 1;
}

void func_800875E0(void)
{
    s32 i = 0;
    s32 one = 1;
    s32 off = 0;

    for (; i < 0x3E; i++, off += 0x48)
    {
        if (i >= 0x20 ? ((one << (i - 0x20)) & D_800CD3E0) : ((one << i) & D_800CD3DC))
        {
            func_8003E638(func_8003E0F8(D_800C3F88[D_800D2FF4[off]].name));
        }
    }
    D_800CD3DC = 0;
    D_800CD3E0 = 0;
    func_8008A0F4();
    D_800CD300 = 0;
}

void func_800876B8(u8 *src, u8 *dst)
{
    s32 u = src[0x1D] + *(s16 *)(src + 0x18) * src[0x20];
    s32 v = src[0x1E] + *(s16 *)(src + 0x1A) * src[0x1F];
    s32 t;

    dst[0xC] = u;
    dst[0xD] = v;
    t = u + src[0x18];
    dst[0x14] = t - 1;
    dst[0x15] = v;
    dst[0x1C] = u;
    t = v + src[0x1A];
    dst[0x1D] = t - 1;
    u += src[0x18];
    dst[0x24] = u - 1;
    v += src[0x1A];
    dst[0x25] = v - 1;
}

s32 func_80087750(s16 a, s32 b, s32 c)
{
    Entry *e = func_80087508(b);

    if (e == 0)
    {
        return 0;
    }
    if (a)
    {
        e->flags |= c;
    }
    else
    {
        e->flags &= ~c;
    }
    return 1;
}

s16 func_800877C4(s16 a, s32 b)
{
    return func_80087750(a, b, 0x400);
}

s16 func_800877F0(s16 a, s32 b, s32 c)
{
    s16 r;
    r = func_80087750(a, b & 0xFF, c);
    r |= func_80087750(a, (b >> 8) & 0xFF, c);
    r |= func_80087750(a, (b >> 16) & 0xFF, c);
    r |= func_80087750(a, (u32)b >> 24, c);
    return r;
}

s16 func_80087894(s16 a, s32 b)
{
    return func_800877F0(a, b, 0x400);
}

void func_800878C0(s32 a)
{
    func_800877F0(1, a, 1);
}

void func_800878E8(s32 a)
{
    func_80087750(1, a, 1);
}

s32 func_80087910(s32 a, u32 idx, s32 x, s32 y, s32 z)
{
    if (idx < 4)
    {
        u8 *e = (u8 *)func_80087508(a);

        if (e)
        {
            u8 *g = D_800CDC9C;
            s16 *q = (s16 *)(e + 0x28 + idx * 8);

            q[0] = x - *(s32 *)(g + 0x14);
            q[1] = y - *(s32 *)(g + 0x18);
            q[2] = z - *(s32 *)(g + 0x1C);
            *(s32 *)(e + 0xC) |= 0x200;
            return 1;
        }
    }
    return 0;
}

s32 *func_800879C8(s32 a)
{
    Entry *e = func_80087508(a);

    if (e == 0)
    {
        return 0;
    }
    return (s32 *)e;
}

s32 func_800879F0(s32 a, s32 *pos)
{
    Entry *e = func_80087508(a);

    if (e == 0)
    {
        return 0;
    }
    e->pos[0] = pos[0];
    e->pos[1] = pos[1];
    e->pos[2] = pos[2];
    e->flags &= ~0x200;
    return 1;
}

s32 func_80087A58(s32 a)
{
    Entry *e = func_80087508(a);

    return e ? *(s16 *)&e->packed : 0;
}

s32 func_80087A90(s32 a, s32 b)
{
    u8 *e = (u8 *)func_80087508(a);

    if (e == 0)
    {
        return 0;
    }
    *(s16 *)(e + 0x3E) = D_800C3F7E[e[0x1C] * 20] * b;
    *(s16 *)(e + 0x46) = D_800C3F7F[e[0x1C] * 20] * b;
    *(s16 *)(e + 0x14) = b;
    return 1;
}

s32 func_80087B2C(s32 a)
{
    Entry *e = func_80087508(a);

    return e ? e->flags & 3 : 1;
}

/* Darkens s's colour (0x21..0x23) by a * b / 128 per channel into d[4..6],
 * clamped at 0. */
void func_80087B64(u8 *s, s32 a, s32 b, u8 *d)
{
    s32 r = s[0x21];
    u16 m;
    s32 dr = a * r * b;
    s32 g = s[0x22];
    s32 dg = a * g * b;
    s32 bl = s[0x23];
    s32 db = a * bl * b;
    s32 v;

    v = r - (dr >> 7);
    m = ~v >> 31;
    d[4] = v & m;
    v = g - (dg >> 7);
    m = ~v >> 31;
    d[5] = v & m;
    v = bl - (db >> 7);
    m = ~v >> 31;
    d[6] = v & m;
}
void func_80087C0C(u8 *src, u8 *dst)
{
    dst[4] = src[0x21];
    dst[5] = src[0x22];
    dst[6] = src[0x23];
}

void func_80087C30(u8 *p, s32 a, s32 b, s32 c)
{
    p[0x21] = a;
    p[0x23] = c;
    p[0x22] = b;
}

s32 func_80087C40(s32 a, s32 *b, s32 *c, s32 *d)
{
    u8 *e = (u8 *)func_80087508(a);

    if (e)
    {
        *b = e[0x21];
        *c = e[0x22];
        *d = e[0x23];
        return 1;
    }
    return 0;
}

s32 func_80087CB0(s32 a, s32 b, s32 c, s32 d)
{
    Entry *e = func_80087508(a);

    return e ? (func_80087C30((u8 *)e, b, c, d), 1) : 0;
}

void func_80087D14(s32 a)
{
    if (a >= 0x20)
    {
        D_800CD3E0 |= 1 << (a - 0x20);
    }
    else
    {
        D_800CD3DC |= 1 << a;
    }
}

s32 func_80087D58(s32 a, s16 b)
{
    Entry *e = func_80087508(a);

    if (!e)
    {
        return 0;
    }
    if (b)
    {
        e->flags |= 0x100;
    }
    else
    {
        e->flags &= ~0x100;
    }
    return 1;
}

s32 func_80087DBC(void)
{
    func_80087D58(ARG(0), (s16)ARG(1));
    return 2;
}

u8 *func_80087DEC(u8 *a, u8 *b)
{
    u8 *p = D_800CDD98;
    s32 semi;

    p[3] = 9;
    D_800CDD98[7] = 0x2C;
    *(u16 *)(p + 0x16) = *(u16 *)(a + 0x2E);
    *(u16 *)(p + 0xE) = *(u16 *)(a + 0x36);
    semi = *(s32 *)(b + 0x10) & 0x1001;
    D_800CDD98 += 0x28;
    if (semi)
    {
        SetSemiTrans(p, 1);
    }
    return p;
}

s32 func_80087E74(FxEnt *e, FxDef *def, s32 *flags)
{
    u8 *t = func_8003ECC0((char *)def->name);
    s32 u;
    s32 c;
    s32 cx;
    s32 b;
    s16 w;
    s32 cols;
    s32 rows;

    if (t)
    {
        u = *(u16 *)(t + 2) & 0x3F;
        e->u = (*(s32 *)(t + 4) & 0x3C00) == 0x1000 ? u << 2 : u << 1;
        e->v = t[4];
        e->tpage = GetTPage((*(s32 *)(t + 4) & 0x3C00) != 0x1000, (def->flags & 0x1000) ? 2 : 1,
                            *(u16 *)(t + 2) & 0x3C0, *(s32 *)(t + 4) & 0x100);
        c = (*(u32 *)(t + 8) >> 8) & 0xFFF;
        if (c & 0xF00)
        {
            cx = ((c >> 8) << 6) + 0x2C0;
        }
        else
        {
            cx = 0x300;
        }
        e->clut = GetClut(cx, t[9]);
        e->unk20 = 0;
        e->unk1F = 0;
        cols = D_800C3F7C[e->kind].w;
        rows = D_800C3F7C[e->kind].h;
        if (cols >= 2)
        {
            b = t[0];
            if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
            {
                w = (b << 1) / cols;
            }
            else
            {
                w = b / cols;
            }
        }
        else
        {
            b = t[0];
            if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
            {
                w = b << 1;
            }
            else
            {
                w = b;
            }
        }
        e->cellW = w;
        if (rows >= 2)
        {
            e->cellH = t[1] / rows;
        }
        else
        {
            e->cellH = t[1];
        }
        *flags &= ~0x800;
        e->unk10 = 0;
        return 1;
    }
    *flags |= 0x800;
    if (e->unk10++ >= 0x3D)
    {
        if (def->flags & 0x10)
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

s32 func_8008810C(s32 a, s32 *v, u8 *b)
{
    FxDef *def = &D_800C3F7C[a];
    s32 i = 0;
    s32 one = 1;
    FxEnt *e;

    for (; i < 0x3E; i++)
    {
        if (!(i >= 0x20 ? ((one << (i - 0x20)) & D_800CD3E0) : ((one << i) & D_800CD3DC)))
        {
            e = &D_800D2FD8[i];
            e->kind = a;
            e->pos[0] = v[0];
            e->pos[1] = v[1];
            e->pos[2] = v[2];
            if (def->name == 0)
            {
                break;
            }
            e->scale = one;
            e->life = 0x20;
            e->w = def->tw;
            e->h = def->th;
            e->flags = ((def->flags & 0x820) != 0) << 4;
            if (D_800C3F7C[e->kind].h * D_800C3F7C[e->kind].w < 2 && (def->flags & 0x100))
            {
                e->flags |= 0x10;
            }
            e->unk10 = 0;
            e->owner = b;
            e->gen++;
            e->gen &= 3;
            func_80087C30((u8 *)e, 0x80, 0x80, 0x80);
            func_8003E738(def->name);
            func_80087E74(e, def, &e->flags);
            func_80087D14(i);
            return (i + 1) | (e->gen << 6);
        }
    }
    return 0;
}

void func_80088318(u32 tp, s32 depth)
{
    u32 *p;

    if (tp >= 4)
    {
        tp = 0;
    }
    p = (u32 *)D_800CDD98;
    D_800CDD98 += 0xC;
    SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, tp, 0, 0), 0);
    addPrim(((depth << 1) & 0x1FFC) + (s32)D_800CDCC4, p);
}

void func_800883E4(s32 a)
{
    if (a >= 0x20)
    {
        D_800CD3E0 &= ~(1 << (a - 0x20));
    }
    else
    {
        D_800CD3DC &= ~(1 << a);
    }
}

void func_80088430(u8 *a)
{
    u8 *p;
    u8 *n;

    func_8003E638(func_8003E0F8((char *)(a + 0x24)));
    if (D_800CD2FC == a)
    {
        D_800CD2FC = *(u8 **)(a + 0x34);
        func_8009BD9C((s32)a);
        return;
    }
    for (p = D_800CD2FC; p; p = n)
    {
        n = *(u8 **)(p + 0x34);
        if (n == a)
        {
            break;
        }
    }
    if (p)
    {
        *(u8 **)(p + 0x34) = *(u8 **)(a + 0x34);
        func_8009BD9C((s32)a);
    }
}
void func_800884C8(void)
{
    MATRIX m;
    SVECTOR rot;
    SVECTOR v;
    VECTOR out;
    VECTOR scale;
    s32 flag;
    Sprite *s;
    POLY_FT4 *p;
    u8 *t;
    s32 mode;
    s32 x;
    s32 y;
    s32 c;
    s32 cx;
    s32 u;
    s32 b;
    s32 cw;
    s32 ch;
    s32 col;
    s32 row;

    for (s = (Sprite *)D_800CD2FC; s != NULL; s = s->next)
    {
        if (s->flags & 0x10)
        {
            continue;
        }
        t = func_8003ECC0(s->name);
        if (t == NULL)
        {
            continue;
        }
        p = (POLY_FT4 *)D_800CDD98;
        setlen(p, 9);
        D_800CDD98[7] = 0x2C;
        D_800CDD98 += sizeof(POLY_FT4);
        mode = 0;
        if (s->flags & 0xF)
        {
            SetSemiTrans(p, 1);
        }
        if (s->flags & 0xF)
        {
            if (!(s->flags & 2))
            {
                if (!(s->flags & 4))
                {
                    mode = 3;
                    if (s->flags & 8)
                    {
                        mode = 2;
                    }
                }
                else
                {
                    mode = 1;
                }
            }
            if (mode != 0)
            {
                func_80088318(0, s->depth & 0x7FF);
            }
        }
        p->tpage =
            GetTPage((*(s32 *)(t + 4) & 0x3C00) != 0x1000, mode, *(u16 *)(t + 2) & 0x3C0, *(s32 *)(t + 4) & 0x100);
        c = (*(u32 *)(t + 8) >> 8) & 0xFFF;
        if (c & 0xF00)
        {
            cx = ((c >> 8) << 6) + 0x2C0;
        }
        else
        {
            cx = 0x300;
        }
        p->clut = GetClut(cx, t[9]);
        u = *(u16 *)(t + 2) & 0x3F;
        p->u0 = (*(s32 *)(t + 4) & 0x3C00) == 0x1000 ? u << 2 : u << 1;
        p->v0 = t[4];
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
            x = s->x + s->cx;
            y = s->y + s->cy;
            PushMatrix();
            rot.vx = rot.vy = 0;
            rot.vz = s->angle;
            RotMatrix(&rot, &m);
            scale.vz = 0x1000;
            scale.vx = 0x1000;
            scale.vy = 0x1000;
            scale.vx = 0x2000;
            ScaleMatrixL(&m, &scale);
            m.t[0] = m.t[1] = m.t[2] = 0;
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            v.vx = -s->cx;
            v.vy = -s->cy;
            RotTrans(&v, &out, (long *)&flag);
            p->x0 = out.vx + x;
            p->y0 = out.vy + y;
            v.vx = s->w - s->cx - 1;
            v.vy = -s->cy;
            RotTrans(&v, &out, (long *)&flag);
            p->x1 = out.vx + x;
            p->y1 = out.vy + y;
            v.vx = -s->cx;
            v.vy = s->h - s->cy;
            RotTrans(&v, &out, (long *)&flag);
            p->x2 = out.vx + x;
            p->y2 = out.vy + y;
            v.vx = s->w - s->cx;
            v.vy = s->h - s->cy;
            RotTrans(&v, &out, (long *)&flag);
            p->x3 = out.vx + x;
            p->y3 = out.vy + y;
            PopMatrix();
        }
        p->r0 = s->r;
        p->g0 = s->g;
        p->b0 = s->b;
        if (s->rows * s->cols != 0)
        {
            if (s->frame >= s->rows * s->cols)
            {
                s->frame = 0;
            }
            if (s->cols >= 2)
            {
                b = t[0];
                if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
                {
                    cw = (b << 1) / s->cols;
                }
                else
                {
                    cw = b / s->cols;
                }
            }
            else
            {
                cw = t[0];
                if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
                {
                    cw <<= 1;
                }
            }
            ch = t[1];
            if (s->rows >= 2)
            {
                ch = ch / s->rows;
            }
            col = s->frame % s->cols;
            row = s->frame / s->cols;
            p->u0 += col * cw;
            p->v0 += row * ch;
            func_80086C54((u8 *)p, cw, ch);
        }
        else
        {
            cw = s->u1 - s->u0;
            ch = s->v1 - s->v0;
            if (cw == 0)
            {
                cw = t[0];
                if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
                {
                    cw <<= 1;
                }
            }
            if (ch == 0)
            {
                ch = t[1];
            }
            p->u0 += s->u0;
            p->v0 += s->v0;
            func_80086C54((u8 *)p, cw, ch);
        }
        addPrim((u32 *)D_800CDCC4 + (s->depth & 0x7FF), p);
    }
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and in branch layout of the distance/visibility tests. */
extern s8 D_801F8AD8[];
extern void func_8008AEC0(void);

#define FXDEF_S(d, i) (((s16 *)(d)->unk4)[i])
#define FXP_ABS(x)    ((x) < 0 ? -(x) : (x))

void func_80088B58(MATRIX *m)
{
    FxEnt *e;
    FxDef *def;
    s16 sxy[2];
    SVECTOR v;
    s32 dp;
    s32 flag;
    s32 flags;
    s32 dflags;
    s32 anim;
    s32 i;
    s32 z;
    s32 life;
    s32 scale;
    s32 w;
    s32 h;
    s32 fw;
    s32 fh;
    s32 a;
    s32 sn;
    s32 cs;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    POLY_FT4 *prim;
    POLY_FT3 *t;

    func_800884C8();
    func_8008AEC0();
    if (*(s16 *)(D_800CDC9C + 0x164) != 0)
    {
        return;
    }
    PushMatrix();
    for (i = 0; i < 0x3E; i++)
    {
        if (i < 0x20 ? !((1 << i) & D_800CD3DC) : !((1 << (i - 0x20)) & D_800CD3E0))
        {
            continue;
        }
        e = &D_800D2FD8[i];
        def = &D_800C3F7C[e->kind];
        flags = e->flags;
        dflags = def->flags;
        if (flags & 2)
        {
            if (def->name != 0)
            {
                func_8003E638(func_8003E0F8(def->name));
            }
            func_800883E4(i);
        }
        else if (flags & 1)
        {
            flags |= 2;
        }
        else if (!(flags & 0x400) && (!(flags & 0x800) || (s16)func_80087E74(e, def, &flags) != 0))
        {
            e->unk10++;
            prim = (POLY_FT4 *)func_80087DEC((u8 *)e, (u8 *)def);
            anim = flags & 0x2100;
            if (anim == 0 && (flags & 0x10))
            {
                func_80087B64((u8 *)e, FXDEF_S(def, 0), e->unk10, (u8 *)prim);
                if (e->unk10 >= FXDEF_S(def, 1))
                {
                    if (dflags & 0x20)
                    {
                        flags |= 8;
                    }
                    e->unk10 = 0;
                    flags &= ~0x10;
                    if ((dflags & 0x900) && (dflags & 0x10))
                    {
                        flags |= 1;
                    }
                }
            }
            else if (anim == 0 && (flags & 8))
            {
                func_80087B64((u8 *)e, FXDEF_S(def, 0), FXDEF_S(def, 1) - e->unk10, (u8 *)prim);
                if (e->unk10 >= FXDEF_S(def, 1))
                {
                    e->unk10 = 0;
                    flags = (flags | 0x10) & ~8;
                }
            }
            else
            {
                func_80087C0C((u8 *)e, (u8 *)prim);
            }
            if (e->owner == NULL && !(flags & 0x200) &&
                (FXP_ABS(e->pos[0] - *(s32 *)(D_800CDC9C + 0x14)) > 0x2EE0 ||
                 FXP_ABS(e->pos[1] - *(s32 *)(D_800CDC9C + 0x18)) > 0x2EE0 ||
                 FXP_ABS(e->pos[2] - *(s32 *)(D_800CDC9C + 0x1C)) > 0x2EE0))
            {
                if (dflags & 0x10)
                {
                    flags |= 1;
                }
            }
            else if (e->owner == NULL || *(s16 *)(e->owner + 0x47E) != 0)
            {
                if (e->owner != NULL)
                {
                    v.vx = e->pos[0];
                    v.vy = e->pos[1];
                    v.vz = e->pos[2];
                    SetRotMatrix((MATRIX *)(e->owner + 0x80));
                    SetTransMatrix((MATRIX *)(e->owner + 0x80));
                    z = RotTransPers(&v, (long *)sxy, (long *)&dp, (long *)&flag);
                }
                else if (flags & 0x200)
                {
                    SetRotMatrix(m);
                    SetTransMatrix(m);
                    z = func_80086C98(prim, (SVECTOR *)((u8 *)e + 0x28), 0) >> 2;
                }
                else
                {
                    SetRotMatrix(m);
                    z = func_800871A8((s32 *)e, 0, (long *)sxy);
                }
                fw = def->w;
                fh = def->h;
                if (fh * fw < 2)
                {
                    if ((dflags & 0x210) == 0x210 && FXDEF_S(def, 1) == 0)
                    {
                        flags |= 1;
                    }
                }
                else if (anim == 0 && (FXDEF_S(def, 2) == 0 || *(s32 *)(D_800CDC9C + 0x60) % FXDEF_S(def, 2) == 0))
                {
                    if (++e->unk20 >= fw)
                    {
                        e->unk20 = 0;
                        if (++e->unk1F >= fh)
                        {
                            if (dflags & 0x200)
                            {
                                e->unk20 = fw - 1;
                                e->unk1F = fh - 1;
                                flags |= 0x2000;
                                if (dflags & 0x100)
                                {
                                    if (!(flags & 0x10))
                                    {
                                        flags |= 0x10;
                                        e->unk10 = 0;
                                    }
                                }
                                else if (dflags & 0x10)
                                {
                                    flags |= 1;
                                    z = -1;
                                }
                            }
                            else
                            {
                                e->unk1F = 0;
                            }
                        }
                    }
                }
                func_800876B8((u8 *)e, (u8 *)prim);
                life = e->life;
                if (life < z + 0x32)
                {
                    z -= life;
                }
                else if (z > 0x32)
                {
                    z = 0x32;
                }
                if ((u32)(z - 0x33) < 0x79D)
                {
                    if (z > 0x5D0)
                    {
                        gte_SetFarColor(0, 0, 0);
                        gte_ldrgb(&prim->r0);
                        gte_lddp((z - 0x5D0) << 3);
                        gte_dpcs();
                        gte_strgb(&prim->r0);
                        if (!(flags & 0x18))
                        {
                            flags |= 0x80;
                        }
                    }
                    if (dflags & 0x1000)
                    {
                        t = (POLY_FT3 *)D_800CDD98;
                        setPolyFT3(t);
                        D_800CDD98 += sizeof(POLY_FT3);
                        t->tpage = GetTPage(0, 1, 0, 0);
                        t->x0 = -10;
                        t->y0 = -10;
                        t->x1 = -10;
                        t->y1 = -10;
                        t->x2 = -10;
                        t->y2 = -10;
                        SetSemiTrans(t, 1);
                        addPrim(((z << 1) & 0x1FFC) + (s32)D_800CDCC4, t);
                    }
                    if (flags & 0x200)
                    {
                        addPrim(((z << 1) & 0x1FFC) + (s32)D_800CDCC4, prim);
                    }
                    else if (sxy[0] < 1000 && sxy[1] < 1000)
                    {
                        scale = 0x3C000 / z;
                        w = ((scale * e->w) >> 12) + 1;
                        h = ((scale * e->h) >> 12) + 1;
                        if (dflags & 4)
                        {
                            prim->x0 = sxy[0] - w;
                            prim->x2 = sxy[0] - w;
                            prim->y0 = sxy[1];
                            prim->x1 = sxy[0] + w;
                            prim->y1 = sxy[1];
                            prim->y2 = sxy[1] + h;
                            prim->x3 = sxy[0] + w;
                            prim->y3 = sxy[1] + h;
                        }
                        else if (dflags & 2)
                        {
                            prim->y0 = sxy[1] - h;
                            prim->y1 = sxy[1] - h;
                            prim->x0 = sxy[0] - w;
                            prim->x1 = sxy[0] + w;
                            prim->x2 = sxy[0] - w;
                            prim->y2 = sxy[1];
                            prim->x3 = sxy[0] + w;
                            prim->y3 = sxy[1];
                        }
                        else if (dflags & 8)
                        {
                            prim->x0 = sxy[0] - w;
                            prim->y1 = sxy[1] - h;
                            prim->y2 = sxy[1] + h;
                            prim->y0 = sxy[1];
                            prim->x1 = sxy[0];
                            prim->x2 = sxy[0];
                            prim->x3 = sxy[0] + w;
                            prim->y3 = sxy[1];
                        }
                        else if (dflags & 0x440)
                        {
                            if ((dflags & 0x440) == 0x400)
                            {
                                a = sxy[0] >> FXDEF_S(def, 3);
                            }
                            else
                            {
                                a = e->unk12 += (u16)FXDEF_S(def, 3);
                            }
                            sn = D_801F8AD8[a & 0xFF];
                            cs = D_801F8AD8[(a + 0x40) & 0xFF];
                            x0 = (sn * w) >> 7;
                            prim->x0 = sxy[0] - x0 + 1;
                            prim->x3 = sxy[0] + x0;
                            y0 = (cs * h) >> 7;
                            y1 = (sn * h) >> 7;
                            prim->y1 = sxy[1] - y1;
                            prim->y2 = sxy[1] + y1;
                            prim->y0 = sxy[1] - y0;
                            prim->y3 = sxy[1] + y0;
                            x1 = (cs * w) >> 7;
                            prim->x1 = sxy[0] + x1;
                            prim->x2 = sxy[0] - x1 + 1;
                        }
                        else
                        {
                            prim->y0 = sxy[1] - h;
                            prim->y1 = sxy[1] - h;
                            prim->x0 = sxy[0] - w;
                            prim->x1 = sxy[0] + w;
                            prim->x2 = sxy[0] - w;
                            prim->y2 = sxy[1] + h;
                            prim->x3 = sxy[0] + w;
                            prim->y3 = sxy[1] + h;
                        }
#ifdef PLATFORM_PC
                        psx_tween_anchor(&prim->x0, 4, 8, sxy);
#endif
                        addPrim(((z << 1) & 0x1FFC) + (s32)D_800CDCC4, prim);
                    }
                }
            }
        }
        e->flags = flags;
    }
    PopMatrix();
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80088B58);
#endif

s32 func_80089640(void)
{
    script->result = (s16)func_80087CB0(ARG(0), ARG(1), ARG(2), ARG(3));
    return 2;
}

s32 func_8008968C(void)
{
    s32 v[3];

    script->result = (s16)func_80087C40(ARG(0), &v[0], &v[1], &v[2]);
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = v[0];
    }
    else
    {
        *(s32 *)ARGS[1].ptr = v[0];
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = v[1];
    }
    else
    {
        *(s32 *)ARGS[2].ptr = v[1];
    }
    if (ARGS[3].type == 2)
    {
        *(s16 *)ARGS[3].ptr = v[2];
    }
    else
    {
        *(s32 *)ARGS[3].ptr = v[2];
    }
    return 2;
}

s32 func_8008977C(void)
{
    func_800878C0(ARG(0));
    return 2;
}

s32 func_800897A4(void)
{
    func_800878E8(ARG(0));
    return 2;
}

s32 func_800897CC(void)
{
    script->result = func_800877C4(*(s16 *)&ARG(0), ARG(1));
    return 2;
}

s32 func_80089808(void)
{
    script->result = func_80087894(*(s16 *)&ARG(0), ARG(1));
    return 2;
}

s32 func_80089844(void)
{
    s32 *p = func_800879C8(ARG(0));

    script->result = (s32)p;
    if (p)
    {
        if (ARGS[1].type == 2)
        {
            *(s16 *)ARGS[1].ptr = p[0];
        }
        else
        {
            *(s32 *)ARGS[1].ptr = p[0];
        }
        if (ARGS[2].type == 2)
        {
            *(s16 *)ARGS[2].ptr = p[1];
        }
        else
        {
            *(s32 *)ARGS[2].ptr = p[1];
        }
        if (ARGS[3].type == 2)
        {
            *(s16 *)ARGS[3].ptr = p[2];
        }
        else
        {
            *(s32 *)ARGS[3].ptr = p[2];
        }
    }
    return 2;
}

s32 func_8008992C(void)
{
    s32 v[3];

    v[0] = ARG(1);
    v[1] = ARG(2);
    v[2] = ARG(3);
    script->result = (s16)func_800879F0(ARG(0), v);
    return 2;
}

s32 func_80089984(void)
{
    script->result = (s16)func_80087A90(ARG(0), ARG(1));
    return 2;
}

s32 func_800899C0(void)
{
    script->result = (s16)func_80087584(ARG(0), ARG(1));
    return 2;
}

s32 func_800899FC(void)
{
    script->result = func_80087A58(ARG(0));
    return 2;
}

s32 func_80089A28(void)
{
    script->result = (s16)func_80087B2C(ARG(0));
    return 2;
}

s32 func_80089A5C(void)
{
    s32 v[3];

    v[0] = ARG(1);
    v[1] = ARG(2);
    v[2] = ARG(3);
    script->result = func_8008810C(ARG(0), v, ARG(4) ? D_800CDC64 - 0x10 : 0);
    return 2;
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and stack slot layout. */
extern char D_800CD374[];

#define FXG(off) (*(s32 *)(D_800CDC9C + (off)))

s32 func_80089ACC(void)
{
    u8 *o = D_800CDC64 - 0x10;
    u8 *t;
    SVECTOR v[4];
    s32 sn;
    s32 cs;
    s32 acc;
    s32 fall;
    u16 tpage;
    u16 clut;
    s32 u0;
    s32 v0;
    s32 cw;
    s32 ch;
    s32 x;
    s32 z;
    s32 dx;
    s32 dz;
    s32 top;
    s32 bot;
    s32 floor;
    s32 n;
    s32 d;
    POLY_FT4 *p;

    t = func_8003ECC0(D_800CD374);
    if (t == NULL)
    {
        script->result = 0xF;
        return 2;
    }
    u0 = *(u16 *)(t + 2) & 0x3F;
    if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
    {
        u0 <<= 2;
    }
    else
    {
        u0 <<= 1;
    }
    v0 = *(s32 *)(t + 4) & 0xFF;
    tpage = GetTPage((*(s32 *)(t + 4) & 0x3C00) != 0x1000, 1, *(u16 *)(t + 2) & 0x3C0, *(s32 *)(t + 4) & 0x100);
    d = (*(u32 *)(t + 8) >> 8) & 0xFFF;
    if (d & 0xF00)
    {
        d = ((d >> 8) << 6) + 0x2C0;
    }
    else
    {
        d = 0x300;
    }
    clut = GetClut(d, t[9]);
    cw = t[0];
    if ((*(s32 *)(t + 4) & 0x3C00) != 0x1000)
    {
        cw = (u8)(cw >> 1);
    }
    ch = t[1] >> 1;
    x = *(s32 *)(o + 0x1F4) - FXG(0x14);
    z = *(s32 *)(o + 0x1FC) - FXG(0x1C);
    func_80086AAC(&sn, &cs);
    v[0].vx = x - ((sn * 0x87) >> 12);
    v[0].vz = z - ((cs * 0x87) >> 12);
    v[1].vx = x + ((sn * 0x87) >> 12);
    v[1].vz = z + ((cs * 0x87) >> 12);
    v[2].vx = x - ((sn * 0x64) >> 12);
    v[2].vz = z - ((cs * 0x64) >> 12);
    v[3].vx = x + ((sn * 0x64) >> 12);
    v[3].vz = z + ((cs * 0x64) >> 12);
    top = *(s32 *)(o + 0x3FC) - FXG(0x18) - 0x320;
    dx = (sn * 0x23) >> 12;
    dz = (cs * 0x23) >> 12;
    if (*(s32 *)SCRATCHPAD_ADDR(0x8) == 0)
    {
        n = *(s32 *)(o + 0x3A8) - *(s32 *)(o + 0x3A4);
        top -= n * 0x320;
    }
    else
    {
        n = 0;
    }
    PushMatrix();
    SetTransMatrix(&D_801F4788);
    SetRotMatrix(&D_801F4788);
    floor = *(s32 *)(o + 0x1F8) + (*(s16 *)(o + 0x206) >> 1) - FXG(0x18);
    d = top - floor;
    if (d < 0x320)
    {
        d = 0x320;
    }
    acc = 0;
    fall = 0x13880 / d;
    bot = top + 0x320;
    while (floor < bot)
    {
        p = (POLY_FT4 *)D_800CDD98;
        setPolyFT4(p);
        p->tpage = tpage;
        D_800CDD98 += sizeof(POLY_FT4);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->clut = clut;
        SetSemiTrans(p, 1);
        v[0].vy = v[1].vy = (top >= floor) ? top : floor;
        v[2].vy = v[3].vy = bot;
        bot -= 0x320;
        top -= 0x320;
        d = func_80086C98(p, v, 0) >> 2;
        if (d != 0)
        {
            v[0].vx -= dx;
            v[2].vx -= dx;
            v[1].vx += dx;
            v[0].vz -= dz;
            v[3].vx += dx;
            v[2].vz -= dz;
            v[1].vz += dz;
            v[3].vz += dz;
            p->u0 = u0 + cw * ((FXG(0x60) + n) & 1);
            p->v0 = v0 + ch * (((FXG(0x60) + n) & 3) >> 1);
            func_80086C54((u8 *)p, cw, ch);
            addPrim((((d + acc) << 1) & 0x1FFC) + (s32)D_800CDCC4, p);
            acc += fall;
        }
        n++;
    }
    PopMatrix();
    script->result = n;
    return 2;
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80089ACC);
#endif

s32 func_8008A014(s32 *name)
{
    u8 *e = func_8009BD2C(0x38, 0, 1);
    u8 *old;

    if (e == 0)
    {
        return 0;
    }
    if (strlen((char *)name) < 12)
    {
        func_800A67A4(e, 0, 0x38);
        strcpy((char *)e + 0x24, (char *)name);
        if (func_8003E738((s32)(e + 0x24)))
        {
            e[10] = 0x80;
            e[9] = 0x80;
            e[8] = 0x80;
            old = D_800CD2FC;
            D_800CD2FC = e;
            *(u8 **)(e + 0x34) = old;
            return (s32)e;
        }
    }
    func_8009BD9C((s32)e);
    return 0;
}

s32 func_8008A0D0(s32 a)
{
    if (a)
    {
        func_80088430((u8 *)a);
    }
    return 1;
}

void func_8008A0F4(void)
{
    u8 *p;

    for (p = D_800CD2FC; p; p = *(u8 **)(p + 0x34))
    {
        func_8008A0D0((s32)p);
    }
}
s32 func_8008A138(void)
{
    s32 mode = ARG(0);
    s16 *e;
    u8 *p;
    u8 *g;

    if (*(s16 *)(D_800CDC9C + 0x4E2) >= 0)
    {
        func_800A1528(D_800C4CE8, 1, 0x1000, 1, 1, 1);
        if (mode == 2)
        {
            func_800A1864(0x106, D_800CD3E4 ? 0xBD : 0xCC, D_800CD3E8, *(s16 *)(D_800CDC9C + 0x4E2));
            return 2;
        }
        if (mode != 0)
        {
            e = (s16 *)func_8008A014(D_800CD3F0);
            g = D_800CDC9C;
            e[0] = 0xE0;
            p = *(u8 **)(g + 0x54);
            D_800CD300 = (s32)e;
            D_800CD3E4 = *(s32 *)(p + 0x364);
            e[1] = D_800CD3E4 ? 0xB9 : 0xC8;
            e[2] = 0x20;
            e[3] = 0x14;
            *(s32 *)(e + 10) = 4;
        }
        else if (D_800CD300 != 0)
        {
            func_8008A0D0(D_800CD300);
            D_800CD300 = 0;
        }
    }
    return 2;
}

s32 func_8008A268(void)
{
    script->result = func_8008A014((s32 *)SCRATCHPAD_ADDR(0xC));
    return 2;
}

s32 func_8008A290(void)
{
    s32 e = func_8008A014(D_800CD3F8);

    script->result = e;
    *(s16 *)(e + 0xC) = 0x79B;
    *(s32 *)(e + 0x14) = 0x44;
    return 2;
}

/* Script command: centres a square box of side ARG(1) at (256, 120). */
s32 func_8008A2D0(void)
{
    FxBox *p = (FxBox *)ARG(0);
    s32 z = ARG(2);
    s32 size = ARG(1);
    Rgb4 col;
    s32 s = size;

    *(s32 *)&col = ARG(3);
    size >>= 1;
    p->unkE = z;
    p->x = 0x100 - size;
    p->h = s;
    p->w = s;
    p->y = 0x78 - size;
    p->unk12 = size;
    p->unk10 = size;
    p->r = col.r;
    p->g = col.g;
    p->b = col.b;
    return 2;
}

s32 func_8008A360(void)
{
    func_8008A0D0(ARG(0));
    return 2;
}

s32 func_8008A388(void)
{
    POLY_F4 *p = (POLY_F4 *)D_800CDD98;

    setlen(p, 5);
    ((POLY_F4 *)D_800CDD98)->code = 0x28;
    D_800CDD98 += sizeof(POLY_F4);
    p->r0 = ARG(0);
    p->g0 = ARG(1);
    p->b0 = ARG(2);
    if (ARG(3))
    {
        p->code |= 2;
    }
    p->y0 = 0;
    p->x0 = SCREEN_LEFT;
    p->x1 = SCREEN_RIGHT;
    p->y1 = 0;
    p->x2 = SCREEN_LEFT;
    p->y2 = 0xF0;
    p->x3 = SCREEN_RIGHT;
    p->y3 = 0xF0;
    addPrim((s32)D_800CDCC4 + 0x20, p);
    return 2;
}

void func_8008A478(u8 *o, s32 *v, s32 c)
{
    v[0] = *(s32 *)(o + 0x1F4);
    v[1] = *(s32 *)(o + 0x1F8);
    v[2] = *(s32 *)(o + 0x1FC);
    v[1] = *(s32 *)(o + 0x27C) + 0x64;
    func_800844E4((s16)func_80083C44(0x1A, v, c, 0), 0x37, 0x37, 0x37);
    v[1] -= 0x64;
    func_800844E4((s16)func_80083C44(0x1B, v, 4, 0), 0x1E, 0x1E, 0x1E);
    func_800844E4((s16)func_80083C44(0x1B, v, 4, 0), 0x19, 0x19, 0x32);
}

void func_8008A550(u8 *o, s32 type)
{
    s32 v[3];
    s32 *p;

    switch (type)
    {
        case 8:
            if ((*(s32 *)(D_800CDC9C + 0x60) & 7) == 0)
            {
                func_8008A478(o, v, 0x10);
            }
            break;
        case 2:
        case 7:
            if ((*(s32 *)(D_800CDC9C + 0x60) & 7) == 0)
            {
                v[0] = *(s32 *)(o + 0x1F4);
                v[1] = *(s32 *)(o + 0x1F8);
                v[2] = *(s32 *)(o + 0x1FC);
                v[0] += (rand() % 6 - 3) * 70;
                v[2] += (rand() % 6 - 3) * 70;
                func_80083C44(5, v, 8, 0);
                func_80083C44(10, v, 8, 0);
            }
            break;
        case 6:
            p = (s32 *)(o + 0x1F4);
            *(s32 *)(o + 0x1F8) -= 0x15E;
            func_800844E4((s16)func_80083C44(2, p, 0x40, 0), 0x96, 0, 0);
            *(s32 *)(o + 0x1F8) += 0x15E;
            func_800844E4((s16)func_80083C44(2, p, 0x40, 0), 0x96, 0, 0);
            break;
    }
}

void func_8008A760(u8 *o)
{
    s32 h = *(s32 *)(o + 0xD4);
    s32 prev = *(s32 *)(o + 0xCC);
    s32 r = h + (h >> 1);
    s32 e;

    if (prev == 0x29A)
    {
        e = func_8008810C(0x27, (s32 *)(o + 0x1F4), 0);
        *(s32 *)(o + 0xCC) = e;
        if (e == 0)
        {
            *(s32 *)(o + 0xCC) = prev;
        }
        else
        {
            func_80087CB0(e, 0x3C, 0x3C, 0x3C);
        }
    }
    else if (prev != 0)
    {
        if (*(s32 *)(o + 0xDC) != 0 && *(s16 *)(o + 0x484) == 0)
        {
            func_800877C4(0, prev);
            func_80087910(*(s32 *)(o + 0xCC), 0, (s16)(*(s32 *)(o + 0x1F4) + r), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) + r));
            func_80087910(*(s32 *)(o + 0xCC), 1, (s16)(*(s32 *)(o + 0x1F4) + r), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) - r));
            func_80087910(*(s32 *)(o + 0xCC), 2, (s16)(*(s32 *)(o + 0x1F4) - r), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) + r));
            func_80087910(*(s32 *)(o + 0xCC), 3, (s16)(*(s32 *)(o + 0x1F4) - r), *(s16 *)(o + 0xD0),
                          (s16)(*(s32 *)(o + 0x1FC) - r));
            func_80087584(*(s32 *)(o + 0xCC), r >> 3);
        }
        else
        {
            func_800877C4(1, *(s32 *)(o + 0xCC));
        }
    }
}

/* Draws an n-segment meter bar (two mirrored halves plus a darker shadow) at screen row y. */
#ifdef NON_MATCHING
extern char D_800CD408[];

/* Matches but for instruction scheduling of the prim setup and register allocation. */
s32 func_8008A908(s32 n, s32 y, s32 shift, u8 *col)
{
    u8 *t;
    s32 u;
    s32 u2;
    s16 v;
    s16 tpage;
    s16 clut;
    s32 c;
    s32 cx;
    POLY_FT4 *p;
    POLY_FT4 *q;
    POLY_FT4 *r;
    POLY_FT4 *s;
    s32 w;
    s16 x;
    s16 xb;
    s16 ua;
    s16 ub;
    s32 h;
    s16 yb;
    u8 avg;

    if (*(s32 *)(*(u8 **)(D_800CDC9C + 0x54) + 0xC8) & 0x20)
    {
        return 1;
    }
    if (*(s16 *)(D_800CDC9C + 0x16E) != 0)
    {
        return 1;
    }
    if (*(s16 *)(D_800CDC9C + 0x164) != 0)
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
    t = func_8003ECC0(D_800CD408);
    if (t == NULL)
    {
        return 1;
    }
    u = *(u16 *)(t + 2) & 0x3F;
    u2 = u << 1;
    if ((*(s32 *)(t + 4) & 0x3C00) == 0x1000)
    {
        u2 = u << 2;
    }
    v = t[4];
    tpage = GetTPage((*(s32 *)(t + 4) & 0x3C00) != 0x1000, 1, *(u16 *)(t + 2) & 0x3C0, *(s32 *)(t + 4) & 0x100);
    c = (*(u32 *)(t + 8) >> 8) & 0xFFF;
    if (c & 0xF00)
    {
        cx = ((c >> 8) << 6) + 0x2C0;
    }
    else
    {
        cx = 0x300;
    }
    clut = GetClut(cx, t[9]);
    h = (t[1] >> shift) - 1;
    p = (POLY_FT4 *)D_800CDD98;
    ((u8 *)p)[3] = 9;
    D_800CDD98[7] = 0x2C;
    D_800CDD98 += 0x28;
    w = n * 3;
    ua = u2 - (w - 0x3C);
    ub = u2 + 0x3C;
    q = (POLY_FT4 *)D_800CDD98;
    ((u8 *)q)[3] = 9;
    D_800CDD98[7] = 0x2C;
    D_800CDD98 += 0x28;
    p->tpage = q->tpage = tpage;
    p->clut = q->clut = clut;
    x = (20 - n) * 3 + 0xBF;
    p->x0 = x;
    xb = x + w;
    p->x1 = xb;
    p->y0 = y;
    p->x2 = x;
    p->y1 = y;
    yb = y + h;
    p->y2 = yb;
    p->x3 = xb;
    p->y3 = yb;
    q->u3 = q->u1 = p->u0 = p->u2 = ua;
    p->u1 = p->u3 = q->u0 = q->u2 = ub;
    p->v0 = p->v1 = q->v0 = q->v1 = v;
    p->v2 = p->v3 = q->v2 = q->v3 = t[1] + v - 1;
    q->x0 = xb;
    q->x1 = xb + w;
    q->x2 = xb;
    q->y2 = yb;
    q->x3 = xb + w;
    q->y3 = yb;
    q->y0 = y;
    q->y1 = y;
    p->r0 = col[0];
    p->g0 = col[1];
    p->b0 = col[2];
    q->r0 = col[0];
    q->g0 = col[1];
    q->b0 = col[2];
    SetSemiTrans(p, 1);
    SetSemiTrans(q, 1);
    p->tag = (p->tag & 0xFF000000) | (*(u32 *)D_800CDCC4 & 0xFFFFFF);
    *(u32 *)D_800CDCC4 = (*(u32 *)D_800CDCC4 & 0xFF000000) | OTLINK(p);
    q->tag = (q->tag & 0xFF000000) | (*(u32 *)D_800CDCC4 & 0xFFFFFF);
    *(u32 *)D_800CDCC4 = (*(u32 *)D_800CDCC4 & 0xFF000000) | OTLINK(q);

    r = (POLY_FT4 *)D_800CDD98;
    ((u8 *)r)[3] = 9;
    D_800CDD98[7] = 0x2C;
    D_800CDD98 += 0x28;
    s = (POLY_FT4 *)D_800CDD98;
    ((u8 *)s)[3] = 9;
    D_800CDD98[7] = 0x2C;
    D_800CDD98 += 0x28;
    *r = *p;
    *s = *q;
    s->tpage = r->tpage =
        GetTPage((*(s32 *)(t + 4) & 0x3C00) != 0x1000, 2, *(u16 *)(t + 2) & 0x3C0, *(s32 *)(t + 4) & 0x100);
    avg = (col[0] + col[1] + col[2]) / 3;
    r->r0 = avg;
    r->g0 = avg;
    r->b0 = avg;
    s->r0 = avg;
    s->g0 = avg;
    s->b0 = avg;
    r->x0 = x - 1;
    r->x1 = x + (w - 1);
    r->x2 = x - 1;
    r->y0 = y + 1;
    r->y1 = y + 1;
    r->x3 = x + (w - 1);
    r->y2 = y + (h + 1);
    r->y3 = y + (h + 1);
    s->x0 = x + w - 1;
    s->x2 = x + w - 1;
    s->y0 = y + 1;
    s->y1 = y + 1;
    s->x1 = x + w + (w - 1);
    s->x3 = x + w + (w - 1);
    s->y2 = y + (h + 1);
    s->y3 = y + (h + 1);
    r->tag = (r->tag & 0xFF000000) | (*(u32 *)D_800CDCC4 & 0xFFFFFF);
    *(u32 *)D_800CDCC4 = (*(u32 *)D_800CDCC4 & 0xFF000000) | OTLINK(r);
    s->tag = (s->tag & 0xFF000000) | (*(u32 *)D_800CDCC4 & 0xFFFFFF);
    *(u32 *)D_800CDCC4 = (*(u32 *)D_800CDCC4 & 0xFF000000) | OTLINK(s);
    return 0;
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_8008A908);
#endif
s32 D_800CD400;
s32 D_800CD404;
s32 D_800CD410;

void func_8008AEC0(void)
{
    u8 c[3];
    u8 *p = c;
    s32 h;
    s32 a;
    s32 t;

    if (D_800CD410 != *(s16 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x3E4))
    {
        D_800CD400 = 0x46;
    }
    if (*(s16 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x3E4) < 0)
    {
        *(s16 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x3E4) = 0;
    }
    if (*(s16 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x3E4) - D_800CD410 >= 0x65)
    {
        D_800CD410 += 0x64;
    }
    else
    {
        D_800CD410 = *(s16 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x3E4);
    }
    if (*(s16 *)(D_800CDC9C + 0x164) != 0)
    {
        D_800CD400 = 10;
    }
    else if (D_800CD404 != 0)
    {
        D_800CD400 = 0x46;
    }
    else if (D_800CD400 != 0 && D_800CD410 != 0)
    {
        D_800CD400 = D_800CD400 - 1;
    }
    else
    {
        return;
    }
    a = ((D_800CD410 * 10) >> 12) + 1;
    if (a <= 0)
    {
        return;
    }
    if (D_800CD410 >= 0x1771)
    {
        p[1] = 100;
        p[0] = 0;
        p[2] = 0x19;
    }
    else
    {
        t = 0xF - a;
        if (D_800CD400 + 1 < 10)
        {
            h = ((D_800CD400 * 3681) >> 12) * t;
        }
        else
        {
            h = t * 9;
        }
        p[0] = h;
        if (D_800CD400 + 1 < 10)
        {
            h = ((D_800CD400 * 2863) >> 12) * a;
        }
        else
        {
            h = a * 7;
        }
        p[1] = h;
        p[2] = h << 1;
    }
    if (a == 1)
    {
        D_800CD400 = 0x23;
    }
    if (func_8008A908(a, 0xCE, 0, p) != 0)
    {
        D_800CD400 = 0;
    }
}
s32 D_800CD414;
s32 D_800CD418;
s32 D_800CD41C;

void func_8008B0C4(s32 a, s32 b)
{
    u8 col[3];
    s32 p;
    s32 q;
    s32 r;
    s32 t;
    s32 u;

    if (D_800CD414 != *(s32 *)(D_800CDC9C + 0x60) - 1 || a != D_800CD418)
    {
        D_800CD41C = 0x4B;
    }
    D_800CD414 = *(s32 *)(D_800CDC9C + 0x60);
    D_800CD418 = a;
    if (D_800CD41C != 0 && b != 0)
    {
        if (D_800CD404 == 0)
        {
            D_800CD41C--;
        }
        p = a * 100 / b;
        if (p > 100)
        {
            p = 100;
        }
        q = p * 800 >> 12;
        if (q == 0 && a != 0)
        {
            q = 1;
        }
        if (D_800CD41C < 10)
        {
            r = D_800CD41C * 10;
        }
        else
        {
            r = 100;
        }
        t = (100 - p) * 4800 >> 12;
        u = p * 4800 >> 12;
        col[1] = 0;
        col[0] = (u32)(r * t * 5) >> 9;
        col[2] = (u32)(r * u * 5) >> 9;
        if (func_8008A908(q, 0x18, 1, col) != 0)
        {
            D_800CD41C = 0;
        }
    }
}

s32 func_8008B27C(void)
{
    func_8008B0C4(ARG(0), ARG(1));
    return 2;
}

s32 D_800CD424;

void func_8008B2AC(s32 a)
{
    s32 n;

    if (a - D_800CD424 >= 0x65)
    {
        D_800CD424 += 0x64;
    }
    else
    {
        D_800CD424 = a;
    }
    n = ((D_800CD424 * 0x28) >> 12) + 1;
    if (n >= 0x15)
    {
        n = 0x14;
    }
    func_8008A908(n, 0xCA, 1, D_800CD420);
}

s32 D_800CD42C;

void func_8008B324(s32 a)
{
    s32 n;

    if (!(*(u32 *)(*(u8 **)(D_800CDC9C + 0x54) + 0xC8) & 0x20) && *(s16 *)(D_800CDC9C + 0x16E) == 0)
    {
        if (a - D_800CD42C >= 0x65)
        {
            D_800CD42C += 0x64;
        }
        else
        {
            D_800CD42C = a;
        }
        n = ((D_800CD42C * 0x1B) >> 12) + 1;
        if (n >= 0x15)
        {
            n = 0x14;
        }
        func_8008A908(n, 0xCA, 1, D_800CD428);
    }
}

s32 func_8008B3D8(void)
{
    func_8008B2AC(*(s16 *)(D_800CDC9C + 0x4E4));
    return 2;
}

s32 func_8008B404(void)
{
    *(s16 *)(D_800CDC9C + 0x120) = ARG(0);
    return 2;
}

s32 func_8008B424(void)
{
    s32 n = 0;
    s32 i;

    for (i = 0; i < 3; i++)
    {
        if (D_801F4858[i] != 0)
        {
            n++;
        }
    }
    return n;
}

void func_8008B460(void)
{
    s32 *p;
    s32 i;

    for (i = 2, p = &D_801F4860; i >= 0; i--, p--)
    {
        *p = 0;
    }
}

s32 func_8008B484(s32 v)
{
    s32 *p;
    s32 i;

    for (i = 0, p = D_801F4858; i < 3; i++, p++)
    {
        if (*p == v)
        {
            return 0;
        }
    }
    return 1;
}

u16 D_800CD526;

void func_8008B4BC(void)
{
    s16 hi = D_800CD526 >> 8;
    s16 lo;

    if (hi != 0)
    {
        hi--;
    }
    lo = D_800CD526 & 0xFF;
    if (lo != 0)
    {
        lo--;
    }
    D_800CD526 = lo | (hi << 8);
}
void func_8008B4F8(void)
{
    D_800CD438 = 0;
    D_800CD53C = 0;
    D_800CD538 = 0;
    D_800CD522 = 0;
    D_800CD520 = 0;
    func_800A67A4(D_800D0D70, 0, 0x10);
    D_800CD530 = 0;
    D_800CD534 = 0;
    func_8008B460();
}

s32 func_8008B548(s32 a)
{
    u32 v = D_800CD526;

    if (!(v & 0xFF))
    {
        D_800CD526 = v | a;
        return 1;
    }
    if (!(v >> 8))
    {
        D_800CD526 = v | (a << 8);
        return 1;
    }
    return 0;
}

void func_8008B584(void)
{
    s32 a0;

    func_8008B4F8();
    a0 = *(s32 *)(D_800CDC9C + 0x54);
    D_800CD51A = 0;
    func_80062D60(a0, D_800CD54C, D_800CD554, 0);
    func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD558, D_800CD554, 0);
    if (*(s16 *)(D_800CDC9C + 0x4E0) != 0)
    {
        D_800CD542 = D_800CD430 != 0 ? 0x1F40 : 0x1770;
    }
    else
    {
        *(s16 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x3E4) = D_800CD430 != 0 ? 0x1F40 : 0x1770;
    }
    if (D_800100B8 & 0x2000)
    {
        func_800927A0();
    }
    D_800CD432 = 0;
    D_800CD434 = 0;
    D_800CD430 = 0;
    D_800CD51C = -D_800C42DA;
}

s32 func_8008B684(void)
{
    s32 v = *(s32 *)SCRATCHPAD_ADDR(0x8);

    if (v == 0 || v == D_800CD432)
    {
        func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD558, D_800CD554, 0);
        D_800CD432 = 0;
        D_800CD436 = 0;
    }
    return 2;
}

void func_8008B6E4(s32 a, s32 b, s32 c)
{
    u8 *o = func_8003F728(0, 0);

    if (o)
    {
        func_80062D60((s32)o, D_800CD560, D_800CD554, 0);
        *(s16 *)(o + 0x394) = a;
        *(s16 *)(o + 0x396) = 3;
        *(s16 *)(o + 0x398) = b;
        *(s16 *)(o + 0x39A) = c;
    }
}

void func_8008B76C(void)
{
    if (*(s16 *)(D_800CDC9C + 0x164) == 0)
    {
        func_8008B4BC();
    }
}

void func_8008B7A4(void)
{
    s32 a0;

    func_8008B4F8();
    func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD558, D_800CD554, 0);
    func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD54C, D_800CD554, 0);
    if (D_800100B8 & 0x2000)
    {
        func_800927A0();
    }
    else if (D_800CD432 != 0)
    {
        func_8008B6E4(D_800CD432, D_800CD436, D_800CD51A != 0 ? 7 : 6);
    }
    D_800CD432 = 0;
    D_800CD51A = 0;
    func_8008B460();
    *(s32 *)(*(u8 **)(D_800CDC9C + 0x54) + 0xCC) = 0;
    a0 = *(s32 *)(D_800CDC9C + 0x54);
    D_800CD436 = 0;
    D_800CD438 = 0;
    func_80040038(a0);
    *(s32 *)(*(u8 **)(D_800CDC9C + 0x54) + 0xDC) = 0;
}

s32 func_8008B8B8(u32 i)
{
    return i < 0x20 ? D_800C42C0[i].unk0 : 0;
}

s32 func_8008B8EC(s32 a, s32 *b, s32 c, s32 d, s32 e, s32 f)
{
    u8 *p = &D_800C429C[(e + f) * 4];
    s32 r = func_8008810C(a, b, 0);

    if (r)
    {
        func_80087CB0(r, p[0] >> c, p[1] >> c, p[2] >> c);
        func_80087A90(r, d);
    }
    return r;
}

void func_8008B988(s32 a, s32 b)
{
    s32 *p;
    s32 i;
    s16 idx = b;

    if (idx != -1 && (u16)b < 7)
    {
        p = D_800C47AC + idx * 3;
        for (i = 0; i < 3; i++, p++)
        {
            if (*p)
            {
                if (a == 0)
                {
                    func_8003E738(*p);
                }
                else
                {
                    func_8003D328(a, *p);
                }
            }
        }
    }
}

extern char D_800357AC[];
extern char D_800357B8[];
extern char D_800357C4[];

s32 func_8008BA34(void)
{
    s32 o;

    o = (s32)(D_800CDC64 - 0x10);
    switch (*(s32 *)SCRATCHPAD_ADDR(0x8))
    {
        case 13:
        case 14:
        case 17:
            func_8003D328(o, (s32)D_800357AC);
            func_8003D328(o, (s32)D_800357B8);
            break;
        case 15:
        case 19:
            func_8003D328(o, (s32)D_800357C4);
            func_8003D328(o, (s32)D_800357B8);
            break;
    }
    return 2;
}

void func_8008BAC8(s32 a, s16 b)
{
    if ((u16)b < 0x20)
    {
        func_8008B988(a, D_800C42C0[b].unk10);
    }
}

void func_8008BB14(void)
{
    u8 *o = *(u8 **)(D_800CDC9C + 0x54);
    u8 *q;

    if (o)
    {
        q = *(u8 **)(o + 0x360);
        if (q)
        {
            func_800878C0(*(s32 *)(q + 0x3F0));
            *(s32 *)(q + 0x3F0) = 0;
        }
        func_80075468(0x31306C62, 1);
    }
}

s32 func_8008BB7C(s32 id)
{
    s16 other = id != 1;
    s32 n;
    u8 *t;
    s32 idx;
    s32 next;
    s32 inRange;
    s32 *p;
    s32 now;
    s32 flags;
    s32 k;
    s32 h;
    s32 *base;
    u8 *g;
    s32 lo;

    if (other)
    {
        n = D_800CD51E;
    }
    else
    {
        n = D_800CD51C;
    }
    t = &D_800C42AC[id * 0x28];
    func_8008BB14();
    if (!other)
    {
        if (D_800CD51C < 0)
        {
            return 0;
        }
        base = (s32 *)D_800D0D70;
        idx = D_800CD548;
        g = D_800CDC9C;
        next = idx + 1;
        inRange = next < 4;
        p = base;
        if (inRange)
        {
            p = &base[next];
        }
        now = *(s32 *)(g + 0x60);
        if (now - *p < 0xF)
        {
            return 0;
        }
        if (D_800100B8 & 0x40)
        {
            n = 0xF;
        }
        base[idx] = now;
        D_800CD548 = next;
        if (!inRange)
        {
            D_800CD548 = 0;
        }
        D_800CD51C = -t[6];
    }
    else
    {
        D_800CD51E = -t[6];
    }
    flags = (D_800CD528 << 24) | ((D_800100B8 & 4) ? 0x20000 : (u8)D_800CD434 << 16);
    lo = id & 0xFF;
    if (t[5] != 0)
    {
        n = flags | (((n / t[5]) & 0xFF) << 8) | lo;
    }
    else
    {
        n = flags | lo;
    }
    if (other)
    {
        if (id == 0x1E)
        {
            D_800CD436 -= 0x14;
        }
        else if (id == 0x1F)
        {
            D_800CD436 -= 0xA;
        }
        else
        {
            D_800CD436--;
        }
        if (D_800CD432 == 4)
        {
            k = func_8008B424() - 1;
            if (k > 0)
            {
                D_800CD436 -= k;
            }
        }
        D_800CD540 = 0x55;
        if (D_800CD436 <= 0)
        {
            if ((D_800100B8 & 0x2000) || (D_800CD51A != 0 && D_800CD432 != 7))
            {
                if (D_800CD432 < 7)
                {
                    D_800CD432++;
                }
                else
                {
                    D_800CD432 = 2;
                }
                if (D_800CD432 == 5)
                {
                    D_800CD432++;
                }
                func_8008B6E4(D_800CD432, 0, 1);
                h = *(s32 *)(D_800CDC9C + 0x54);
                D_800CD51A = 0;
                D_800CD432 = 0;
                func_80062D60(h, D_800CD558, D_800CD554, 0);
            }
            else
            {
                D_800CD51A = 0;
                if (D_800CD432 != 0)
                {
                    func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD558, D_800CD554, 0);
                }
                D_800CD432 = 0;
                D_800CD51C = -2;
            }
        }
    }
    return n;
}
void func_8008BECC(void)
{
    char buf[24];
    s32 n;

    if (D_800CD432 == 0 || D_800CD436 <= 0)
    {
        D_800CD540 = 0;
    }
    if (D_800CD540 != 0)
    {
        D_800CD540 = D_800CD540 - 1;
        if (D_800CD540 < 0x19)
        {
            n = D_800CD540 * 5;
        }
        else
        {
            n = 0x7F;
        }
        func_800A1528(D_800C4CE8, 1, 0x1400, 1, 1, 1);
        func_800A14BC(n * 2, n, n);
        sprintf(buf, D_800CD568, D_800CD436);
        func_800A23B0(0x100, 0xF, buf, 0);
        func_800A14BC(0x80, 0x80, 0x80);
    }
}

void func_8008BFAC(u8 *o, s32 a, s32 c)
{
    Quad q = *(Quad *)(o + 0x1F4);

    q.v[1] -= c;
    *(s32 *)(o + 0x31C) = a;
    *(s16 *)(o + 0x350) = 0;
    *(s16 *)(o + 0x352) = 0;
    *(s16 *)(o + 0x354) = 0;
    func_80083C44(2, q.v, 0x10, 0);
    func_800844E4((s16)func_80083C44(0xF, q.v, 0x10, 0), 0x96, 0, 0);
}

void func_8008C050(s32 a)
{
    u8 *o = *(u8 **)(D_800CDC9C + 0x54);
    s32 w0 = *(s32 *)(o + 0x2A4);
    s32 w1 = *(s32 *)(o + 0x2A8);
    s32 w2 = *(s32 *)(o + 0x2AC);
    s32 w3 = *(s32 *)(o + 0x2B0);

    if (*(s32 *)(o + 0x60) == 0 && *(s32 *)(D_800CDC9C + 0x90) != 4)
    {
        *(s32 *)(o + 0x2A8) = 0x4800;
        *(s32 *)(o + 0x2A4) = 0x4800;
    }
    *(s32 *)(o + 0x2B0) = 0x4800;
    *(s32 *)(o + 0x2AC) = 0x4800;
    func_8008E160(o, a, 0, 0);
    *(s32 *)(o + 0x2A4) = w0;
    *(s32 *)(o + 0x2A8) = w1;
    *(s32 *)(o + 0x2AC) = w2;
    *(s32 *)(o + 0x2B0) = w3;
}

void func_8008C100(s32 mod, s16 id)
{
    s32 v;

    if (D_800CCD08 == 0)
    {
        v = func_800752C4(0x31306C62, id, -1);
        func_8007514C(0x31306C62, id, (s16)(v + rand() % mod), 0, 2);
        func_80073464(0x31306C62, id, -1, -2);
    }
}

void func_8008C1D0(u8 *a, u8 *b, s32 c)
{
    u32 w;
    s32 type;
    s32 report;
    s32 d;
    s32 e;
    s32 *v;
    s32 *u;
    s32 t;

    type = *(u32 *)(b + 0x3AC) & 0xFF;
    if (*(s16 *)(a + 0x3E4) <= 0)
    {
        return;
    }
    w = *(u32 *)(b + 0x3AC);
    report = c;
    switch (type)
    {
        case 12:
        case 13:
        case 14:
        case 16:
        case 17:
            func_80083C44(1, (s32 *)(b + 0x1F4), 0x20, 0);
            func_80083C44(9, (s32 *)(b + 0x1F4), 0x10, 0);
        case 25:
            if (c == 0)
            {
                break;
            }
            if (D_800C42C0[type].unk0 < *(s16 *)(a + 0x3E4))
            {
                break;
            }
            D_800CCCEC = 4;
            func_8004127C(0, 0xF);
            func_80062D60((s32)a, D_800CD56C, D_800CD554, 0);
            report = 0;
            if (func_80097FE0() != 0 && D_800CD150 != 0)
            {
                func_80097F9C();
            }
            break;
        case 9:
            if (*(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x27C) > *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x1F8))
            {
                func_80083C44(2, (s32 *)(b + 0x1F4), 0x20, 0);
            }
            else
            {
                func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD574, D_800CD554, 0);
                func_80083C44(0, (s32 *)(b + 0x1F4), 0x10, 0);
            }
            func_8008C100(4, 0x22);
            break;
        case 27:
            func_80083C44(9, (s32 *)(b + 0x1F4), 0x10, 0);
            break;
        case 26:
        case 28:
            if (c != 0 && *(s16 *)(a + 0x3E4) <= *(s16 *)(b + 0x3E6))
            {
                report = 0;
                if (func_80097FE0() != 0 && D_800CD150 != 0)
                {
                    func_80097F9C();
                }
                func_80062D60((s32)a, D_800CD57C, D_800CD554, 0);
                *(s16 *)(a + 0x3E4) = 0x1A0A;
                *(s32 *)(a + 0xC8) |= 0x20;
                func_8004127C(0, -0x5A);
            }
            func_8008C100(3, 0x23);
            func_80083C44(0x10, (s32 *)(b + 0x1F4), 8, 0);
            break;
        case 10:
        case 15:
        case 18:
        case 19:
            if (c != 0 && (*(s32 *)(b + 0xC8) & 0x20))
            {
                report = 0;
                if (func_80097FE0() != 0 && D_800CD150 != 0)
                {
                    func_80097F9C();
                }
                d = *(s16 *)(a + 0x3E4) - *(s16 *)(b + 0x3E6);
                if (d < -2000)
                {
                    func_8008BFAC(a, 0xF, 0x15E);
                    *(s16 *)(*(u8 **)(a + 0x360) + 0x484) = 1;
                }
                else if (d <= 0)
                {
                    func_8008BFAC(a, 0x12, 0x258);
                }
            }
            v = (s32 *)(b + 0x1F4);
            t = func_80083C44(1, v, 8, 0);
            func_800844E4((s16)t, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
            e = func_8008810C(0xA, v, 0);
            if (e != 0)
            {
                func_80087CB0(e, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
                func_80087A90(e, 0x50);
            }
            func_8008C100(2, 0x23);
            break;
        case 20:
        case 21:
            func_80083C44(0xB, (s32 *)(b + 0x1F4), 8, 0);
        case 11:
            if (type == 11 && *(s16 *)(b + 0x3E6) == 0x2A0)
            {
                func_8006371C(*(u8 **)(D_800CDC9C + 0x54), 0x24, 0);
            }
            u = (s32 *)(b + 0x1F4);
            t = func_80083C44(1, u, 4, 0);
            func_800844E4((s16)t, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
            e = func_8008810C(5, u, 0);
            if (e != 0)
            {
                func_80087CB0(e, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
                func_80087A90(e, 0x64);
            }
            e = func_8008810C(0xA, u, 0);
            if (e != 0)
            {
                func_80087CB0(e, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
                func_80087A90(e, 0x1E);
            }
            func_8008C100(4, 0x22);
            break;
        case 22:
        case 23:
        case 24:
            break;
    }
    if (report != 0)
    {
        func_80098ED4(type, *(s16 *)(a + 0x3E4) - *(s16 *)(b + 0x3E6));
    }
}

void func_8008C6C4(u8 *o, u8 *target, s32 i)
{
    s32 v;
    s32 t;

    if (*(s32 *)(o + 0xC8) & 0x400)
    {
        t = *(s16 *)(D_800C42BA + i * 40);
        if (t != 0x100)
        {
            func_80078204(target, func_8007798C(), t);
        }
    }
    else
    {
        v = func_800752C4(0x31306C62, 0x22, -1);
        func_8007514C(0x31306C62, 0x22, (s16)(v + rand() % 7), 0, 2);
        func_80078044((s32)o, 0x31306C62, 0x22, -0x1E);
        func_80073464(0x31306C62, 0x22, -2, -2);
    }
}

void func_8008C7F0(s32 a, s32 b)
{
    s32 o = func_80062D60(a, D_800CD584, D_800CD554, 0);

    if (func_8008B548(0x7D))
    {
        func_80062E50(o, 1, b);
    }
    else
    {
        func_80062E50(o, 1, 2);
    }
}

void func_8008C864(u8 *a, u8 *b)
{
    s32 w;
    s32 type;
    s32 sub;
    s32 r;
    s32 lo;
    s32 hi;
    s32 n;
    u32 col;
    s32 h;
    s32 *v;
    s32 d;
    s32 e;
    s32 x;
    s32 m;
    s32 *q;

    if (*(s16 *)(a + 0x3E4) <= 0)
    {
        return;
    }
    w = *(s32 *)(b + 0x3AC);
    type = w & 0xFF;
    sub = (w >> 8) & 0xFF;
    if (!(*(s32 *)(a + 0xC8) & 0x80) && type == 1 && sub != 0 && (r = func_8008DBC8(a, w, *(s16 *)(b + 0x3E6))) != 0)
    {
        lo = r & 0xFF;
        *(s32 *)(a + 0x31C) = lo;
        *(s16 *)(a + 0x354) = 0;
        *(s16 *)(a + 0x352) = 0;
        *(s16 *)(a + 0x350) = 0;
        n = *(u8 *)(b + 0x3AE);
        hi = (r >> 8) & 0xFF;
        col = func_8007C478(a, n);
        v = (s32 *)(b + 0x1F4);
        h = (s16)func_80083C44(col & 0xFF, v, 0x10, 0x32);
        if (col & ~0xFF)
        {
            func_800844E4(h, col >> 24, ((s32)col >> 16) & 0xFF, ((s32)col >> 8) & 0xFF);
        }
        func_80083C44(9, v, 0x10, 0);
        func_80062E50(func_80062D60((s32)a, D_800CD594, D_800CD554, 0), 4, func_8007C2F8(a, n), hi, lo, col);
        *(s16 *)(a + 0x3E4) += *(s16 *)(b + 0x3E6);
        func_80099670(-2, a);
    }
    else if (!(type == 12 && (*(s32 *)(a + 0xC8) & 0x800)) &&
             !((*(s32 *)(a + 0xC8) & 1) && (sub == 0 || type == 1) && type == 2))
    {
        if (*(s16 *)(b + 0x3E6) >= *(s16 *)(a + 0x3E4))
        {
            x = type;
        }
        else
        {
            x = type == 3 ? -4 : -3;
        }
        func_80099670(x, a);
    }
    switch (type)
    {
        case 1:
            if ((*(s32 *)(a + 0xC8) & 1) && sub == 0)
            {
                break;
            }
            q = (s32 *)(b + 0x1F4);
            m = *(u8 *)(b + 0x3AE);
            func_8008B8EC(5, q, 1, 0x64, sub, m);
            func_8008B8EC(8, q, 0, 0x1E, sub, m);
            func_8008C6C4(a, b, type);
            break;
        case 12:
            if (*(s32 *)(a + 0xC8) & 0x800)
            {
                *(s16 *)(a + 0x3E4) += *(s16 *)(b + 0x3E6);
                break;
            }
        case 3:
        case 30:
            if (!(*(s32 *)(D_800CDC9C + 0x60) & 3) && *(s32 *)(a + 0xCC) != 0)
            {
                if ((*(s32 *)(a + 0xD0) - *(s32 *)(a + 0x1F8) < 0 ? *(s32 *)(a + 0x1F8) - *(s32 *)(a + 0xD0)
                                                                  : *(s32 *)(a + 0xD0) - *(s32 *)(a + 0x1F8)) < 30)
                {
                    func_80083C44(5, (s32 *)(a + 0x1F4), 0x10, 0);
                }
            }
            if (*(s16 *)(a + 0x3E4) > 0 && *(s16 *)(a + 0x3E4) <= *(s16 *)(b + 0x3E6) && !(*(s32 *)(a + 0xC8) & 0x82))
            {
                e = func_80062D60((s32)a, D_800CD59C, D_800CD554, 0);
                if (func_8008B548(0x50))
                {
                    func_80062E50(e, 1, 0);
                }
                else
                {
                    func_80062E50(e, 1, 1);
                }
            }
            break;
        case 31:
            if (*(s16 *)(a + 0x3E4) > 0 && *(s16 *)(a + 0x3E4) <= *(s16 *)(b + 0x3E6) && !(*(s32 *)(a + 0xC8) & 0x82))
            {
                *(s16 *)(a + 0x3E4) += *(s16 *)(b + 0x3E6);
                func_8008C7F0((s32)a, 1);
            }
            break;
        case 6:
            if (*(s16 *)(a + 0x3E4) > 0 && *(s16 *)(a + 0x3E4) <= *(s16 *)(b + 0x3E6) && !(*(s32 *)(a + 0xC8) & 0x82))
            {
                func_8008C7F0((s32)a, 0);
            }
            func_80083C44(0x10, (s32 *)(b + 0x1F4), 8, 0);
            break;
        case 8:
            e = func_80062D60((s32)D_800CDC9C, D_800CD5A4, D_800CD5AC, 0);
            func_80062E50(e, 3, *(s32 *)(b + 0x1F4), *(s32 *)(b + 0x1F8), *(s32 *)(b + 0x1FC));
            break;
        case 4:
        case 29:
            func_80083C44(9, (s32 *)(b + 0x1F4), 0x10, 0);
            break;
        case 2:
            func_80083C44(9, (s32 *)(b + 0x1F4), 8, 0);
            func_8008C6C4(a, b, type);
            break;
    }
}

s32 func_8008CD6C(void)
{
    s32 i;

    for (i = 0; i < 0x20; i++)
    {
        if (D_800D2F98[i] == 0)
        {
            D_800D2F98[i] = 3;
            return i;
        }
    }
    return 0;
}

void func_8008CDB0(u8 *o)
{
    SVECTOR sv;
    s32 depth;
    s32 z;
    s32 t;
    s32 v;
    s32 i;
    s32 r;
    s32 odd;
    s32 x;
    s32 y;
    u8 *g;
    u8 *f;

    sv.vz = 0;
    sv.vx = 0;
    if (*(s16 *)(o + 0x20E) == 0)
    {
        v = -((*(s16 *)(o + 0x206) >> 1) + (*(s16 *)(o + 0x206) >> 2));
    }
    else
    {
        v = 0;
    }
    sv.vy = v;
    depth = func_800910FC((s32)o, (s16 *)&sv, (long *)&sv);
    if (depth == 0)
    {
        return;
    }
    z = depth >> 2;
    for (i = 0; i < 4; i++)
    {
        g = D_800CDD98;
        g[3] = 6;
        D_800CDD98[7] = 0x30;
        *(s16 *)(g + 8) = sv.vx;
        D_800CDD98 += 0x1C;
        r = 3 - i;
        *(s16 *)(g + 0xA) = sv.vy;
        x = sv.vx;
        if (!(i & 1))
        {
            x += (i - 1) * 22;
        }
        *(s16 *)(g + 0x10) = x;
        y = sv.vy;
        if (!(r & 1))
        {
            y += (r - 1) * 11;
        }
        *(s16 *)(g + 0x12) = y;
        t = sv.vx;
        if (!(r & 1))
        {
            *(s16 *)(g + 0x18) = t + (r - 1) * 22;
        }
        else
        {
            *(s16 *)(g + 0x18) = t;
        }
        t = sv.vy;
        if (!(i & 1))
        {
            *(s16 *)(g + 0x1A) = t + (r - 2) * 11;
        }
        else
        {
            *(s16 *)(g + 0x1A) = t;
        }
        g[4] = 0;
        g[5] = 0;
        g[6] = 0;
        g[0xC] = 0x50;
        g[0xD] = 0x50;
        g[0xE] = 0x50;
        g[0x14] = 0x50;
        g[0x15] = 0x50;
        g[0x16] = 0x50;
        g[7] |= 2;
#ifdef PLATFORM_PC
        psx_tween_anchor(g + 8, 3, 8, &sv);
#endif
        addPrim((s32)D_800CDCC4 + ((z + 1) & 0x7FF) * 4, g);
        f = D_800CDD98;
        f[3] = 4;
        D_800CDD98[7] = 0x20;
        D_800CDD98 += 0x14;
        if (!(i & 1))
        {
            x -= (i - 1) * 4;
        }
        if (i & 1)
        {
            y += ((i - 2) * 4) >> 1;
        }
        if (!(i & 1))
        {
            *(s16 *)(f + 8) = x + (i - 1) * 8;
        }
        else
        {
            *(s16 *)(f + 8) = x - 6;
        }
        *(s16 *)(f + 0xA) = (i & 1) ? y + (i - 2) * -4 : y + 3;
        *(s16 *)(f + 0xC) = (i & 1) ? x + 6 : x + (i - 1) * 8;
        *(s16 *)(f + 0xE) = (i & 1) ? y + (i - 2) * -4 : y - 3;
        odd = i & 1;
        *(s16 *)(f + 0x10) = x;
        if (!odd)
        {
            *(s16 *)(f + 0x10) = x + (i - 1) * -6;
        }
        *(s16 *)(f + 0x12) = y;
        if (odd)
        {
            *(s16 *)(f + 0x12) = y + (((i - 2) * 8) >> 1);
        }
        f[4] = 0x32;
        f[5] = 0x32;
        f[6] = 0xC8;
        f[7] |= 2;
#ifdef PLATFORM_PC
        psx_tween_anchor(f + 8, 3, 4, &sv);
#endif
        addPrim((s32)D_800CDCC4 + (z & 0x7FF) * 4, f);
    }
}
u8 *D_800CDB00;
u8 *D_800CDB00;
void func_8008D12C(void)
{
    s32 i;
    u8 **p;
    MATRIX m;

    if (func_8008B424() == 0)
    {
        return;
    }
    PushMatrix();
    SetRotMatrix(&D_801F4788);
    for (i = 0, p = (u8 **)D_801F4858; i < 3; i++, p++)
    {
        D_800CDB00 = *p;
        if (D_800CDB00 != 0)
        {
            if (*(s16 *)(D_800CDB00 + 0x470) != 0)
            {
                *p = 0;
            }
            else if (*(s16 *)(D_800CDB00 + 0x47E) != 0)
            {
                SetSpadStack(SPAD_STACK_TOP);
                func_8008CDB0(D_800CDB00);
                ResetSpadStack();
            }
        }
    }
    PopMatrix();
}
s32 D_800CD5B4;
s32 D_800CD5B8;

void func_8008D1FC(void)
{
    s32 st;
    u8 *e;
    s32 n;
    s32 i;
    s32 x;
    SVECTOR v;
    u8 buf[0x30];

    if (D_800CD5B4 != *(s32 *)(D_800CDC9C + 0x60) - 1)
    {
        D_800CD5B8 = 5;
    }
    D_800CD5B4 = *(s32 *)(D_800CDC9C + 0x60);
    if (D_800CD5B8++ < 5)
    {
        return;
    }
    e = *(u8 **)(D_800CDC9C + 0x54);
    if (*(s32 *)(D_800CDC9C + 0x90) == 4 && ((st = *(s32 *)(e + 0x298)) != 9 && st != 0 && (u32)(st - 0xD) >= 2))
    {
        v.vx = 0;
        v.vz = 0;
        v.vy = -0x1F4;
    }
    else
    {
        v.vy = 0;
        v.vx = 0;
        v.vz = 0x1F4;
    }
    PushMatrix();
    func_80095A90(*(s32 *)(D_800CDC9C + 0x54), &v, 0, buf, 0);
    e = func_8008DED0((s32 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x1F4), (s32 *)buf, 0x1F4, 0x4802, 2);
    if (e != 0 && func_8008B484((s32)e) != 0)
    {
        func_80073464(0x78666D61, 2, func_80074638(0x78666D61, 0, -1), -2);
        x = D_800CD436;
        if (x >= 3)
        {
            n = 2;
        }
        else
        {
            n = x - 1;
        }
        for (i = n; i > 0; i--)
        {
            D_801F4858[i] = D_801F4858[i - 1];
        }
        D_801F4858[0] = (s32)e;
    }
    PopMatrix();
    D_800CD5B8 = 0;
}

s32 D_800CD5BC;

s32 func_8008D3B4(void)
{
    s32 v;
    s32 a;
    s32 r;
    s32 b;

    if (D_800CD432 != 0 && (D_800CD5BC & 3) == 0)
    {
        a = D_800CDE80 & 0x20;
        if (a != 0 || (D_800CDC08 & 0x20) == 0)
        {
            v = a != 0 ? 0x20 : 8;
        }
        else
        {
            v = 0x40;
        }
        if (v != 8)
        {
            if (v == 0x20 && (D_800CD5BC & 0x30) == 0)
            {
                v = 0x10;
            }
            D_800CD5BC = v;
            return v;
        }
    }
    else if ((D_800CDC08 & 0x20) == 0 && (D_800CDE80 & 0x20) != 0)
    {
        func_80073464(0x78666D61, 0, (func_80074638(0x78666D61, 0, -1) * 41600) >> 16, -2);
    }
    b = D_800CDC08 & 0x80;
    if (b != 0 || (D_800CDE80 & 0x80) == 0)
    {
        if ((D_800CDE80 & 0x80) != 0 || b == 0)
        {
            r = ((D_800CDE80 & 0x80) != 0) << 1;
        }
        else
        {
            r = 4;
        }
    }
    else
    {
        r = 1;
    }
    D_800CD5BC = r;
    return r;
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and branch layout. */
extern u8 D_800C42AC[];
extern void func_800744B0(s32 a, s32 b, s32 c, s32 d, s32 e);

/* Entry i of the 0x28-byte stage table: duration at 0, flags at 0x20. */
#define STG_LEN(e)   (*(s16 *)(e))
#define STG_FLAGS(e) (*(s32 *)((e) + 0x20))

/* Fade the stage music out over the stage's duration. */
#define STG_FADE(e)                                                                                                    \
    {                                                                                                                  \
        v = func_80074638(0x31306C62, 1, -1);                                                                          \
        t = (v * 0x4B) >> 8;                                                                                           \
        func_8007514C(0x31306C62, 1, 0x2D, 0, 2);                                                                      \
        func_80073464(0x31306C62, 1, t, -2);                                                                           \
        func_8007514C(0x31306C62, 1, 0x3C, STG_LEN(e), 2);                                                             \
        func_800744B0(0x31306C62, 1, v, STG_LEN(e), 2);                                                                \
    }

/* Advance the level stage state machine from the current event. */
s32 func_8008D53C(void)
{
    s32 ev;
    s32 now;
    s32 v;
    s32 t;
    u8 *e;

    ev = (s16)func_8008D3B4();
    D_800CD52C = *(s32 *)(D_800CDC9C + 0x60);
    switch (ev)
    {
        case 0x10:
            if ((D_800CD432 == 3 && D_800CD436 >= 0x14) || (D_800CD432 == 6 && D_800CD436 >= 0xA))
            {
                now = *(s32 *)(D_800CDC9C + 0x60);
                if (now - D_800CD53C >= 0x1F && now - D_800CD538 < 7)
                {
                    D_800CD538 = 0;
                    D_800CD534 = 1;
                    D_800CD51E = 0;
                    D_800CD53C = now;
                }
                else
                {
                    D_800CD538 = *(s32 *)(D_800CDC9C + 0x60);
                    if (D_800CD432 == 3)
                    {
                        D_800CD528 = func_8008CD6C();
                    }
                }
            }
        case 0x20:
            D_800CD522 = 0;
            e = D_800C42AC + D_800CD432 * 0x28;
            switch (D_800CD432)
            {
                case 4:
                    if (D_800CD51E >= 0)
                    {
                        SetSpadStack(SPAD_STACK_TOP);
                        func_8008D1FC();
                        ResetSpadStack();
                    }
                    break;
                case 3:
                    if (D_800CD534 == 1)
                    {
                        e = D_800C42AC + 0x4B0;
                    }
                    break;
                case 6:
                    if (D_800CD534 == 1)
                    {
                        e = D_800C42AC + 0x4D8;
                    }
                    break;
            }
            if ((STG_FLAGS(e) & 0x10) && D_800CD51E == 1)
            {
                STG_FADE(e);
            }
            if (D_800CD51E >= STG_LEN(e))
            {
                if (STG_FLAGS(e) & 4)
                {
                    return func_8008BB7C(D_800CD432);
                }
                return 0;
            }
            D_800CD51E++;
            return 0;
        case 0x40:
            func_8008BB14();
            switch (D_800CD432)
            {
                case 3:
                    if (D_800CD534 == 1)
                    {
                        D_800CD534 = 0;
                        return func_8008BB7C(0x1E);
                    }
                    break;
                case 6:
                    if (D_800CD534 == 1)
                    {
                        D_800CD534 = 0;
                        return func_8008BB7C(0x1F);
                    }
                    break;
            }
            if (D_800CD51E < 0)
            {
                if (STG_FLAGS(D_800C42AC + D_800CD432 * 0x28) & 2)
                {
                    D_800CD522 = 1;
                }
                func_8008B460();
                return 0;
            }
            return func_8008BB7C(D_800CD432);
        case 0x0:
            if (D_800CD432 != 0 && D_800CD51E < 0)
            {
                if (++D_800CD51E == 0 && D_800CD522 != 0)
                {
                    D_800CD522 = 0;
                    return func_8008BB7C(D_800CD432);
                }
            }
            if (D_800CD51C != 0)
            {
                if (D_800CD51C >= 0)
                {
                    return 0;
                }
                if (++D_800CD51C != 0)
                {
                    return 0;
                }
            }
            if (D_800CD520 != 0)
            {
                D_800CD520 = 0;
                return func_8008BB7C(1);
            }
            return 0;
        case 0x1:
            if (D_800CD51C < 0)
            {
                D_800CD51C++;
                if (STG_FLAGS(D_800C42AC + 0x28) & 2)
                {
                    D_800CD520 = 1;
                }
                return 0;
            }
            return func_8008BB7C(1);
        case 0x2:
            if (D_800CD520 != 0 && D_800CD51C >= 0)
            {
                D_800CD520 = 0;
                return func_8008BB7C(1);
            }
            e = D_800C42AC + 0x28;
            if ((STG_FLAGS(e) & 0x10) && D_800CD51C == 1)
            {
                STG_FADE(e);
            }
            if (D_800CD51C >= STG_LEN(e))
            {
                if (STG_FLAGS(e) & 4)
                {
                    return func_8008BB7C(1);
                }
                return 0;
            }
            D_800CD51C++;
            return 0;
        case 0x4:
            if (D_800CD51C >= 0xF)
            {
                return func_8008BB7C(1);
            }
            if (D_800CD51C > 0)
            {
                D_800CD51C = -D_800C42AC[0x28 + 6];
                func_8008BB14();
            }
            return 0;
    }
    return 0;
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_8008D53C);
#endif

s32 func_8008DB64(u8 *o, s32 p, s32 n)
{
    if ((p & 0xFF) == 1)
    {
        s32 v = (p >> 16) & 0xFF;

        if (((p >> 8) & 0xFF) && n >= *(s16 *)(o + 0x3E4))
        {
            return func_8007C2F8(o, v);
        }
    }
    return 0;
}

s32 func_8008DBC8(u8 *o, s32 p, s32 n)
{
    if ((p & 0xFF) == 1)
    {
        s32 v = (p >> 16) & 0xFF;

        if (func_8007C2F8(o, v) && n >= *(s16 *)(o + 0x3E4))
        {
            s32 r = func_8007C378(o, v);

            return (r << 8) | func_8007C3F8(o, v);
        }
    }
    return 0;
}

u8 *func_8008DC60(s32 *a, VECTOR *out, s32 id, s32 off)
{
    u8 *best = 0;
    s32 bestDist = 0x27BC86AA;
    u8 *t = &D_800C42AC[(id & 0xFF) * 0x28];
    s32 ang = *(s16 *)(t + 2);
    s32 mask;
    u8 *e;
    s32 dist;
    s32 r;
    s32 y;
    VECTOR v;
    VECTOR w;

    mask = (*(s32 *)(t + 0x20) & 0x20) != 0 ? 1 : 0x4802;
    for (e = *(u8 **)(D_800CDC9C + 0x44); e != 0; e = *(u8 **)(e + 0x14))
    {
        if ((*(s32 *)(e + 0x110) & mask) == 0 || *(s16 *)(e + 0x3E4) <= 0 || *(s16 *)(e + 0x470) != 0)
        {
            continue;
        }
        func_80087128(a, (s32 *)(e + 0x1F4), (s32 *)&v);
        dist = func_80086EC4((s32 *)&v);
        if (dist >= bestDist)
        {
            continue;
        }
        if (mask != 1 && (r = func_8008DB64(e, id, *(s16 *)(t + 0x14))) != 0)
        {
            v.vy -= r;
        }
        else
        {
            y = v.vy;
            if (*(s16 *)(e + 0x20E) == 0)
            {
                y -= ((s16) * (u16 *)(e + 0x206) >> 1) + ((s16) * (u16 *)(e + 0x206) >> 2);
            }
            v.vy = y;
        }
        w = v;
        w.vy = 0;
        if (!(v.vy < func_80087050((s32 *)&w, ang)))
        {
            continue;
        }
        if (!(func_80041B8C(&w, out) - off < ((w.vx * w.vx + w.vz * w.vz) * 81 >> 12)))
        {
            continue;
        }
        func_80087050((s32 *)&v, ang);
        bestDist = dist;
        *out = v;
        best = e;
    }
    return best;
}
u8 *func_8008DED0(s32 *a, s32 *b, s16 c, s16 mask, s32 mode)
{
    u8 *best = 0;
    s32 bestDist;
    u8 *e;
    s32 dist;
    VECTOR v;

    func_80087050(b, c);
    bestDist = 0x27BC86AA;
    for (e = *(u8 **)(D_800CDC9C + 0x44); e != 0; e = *(u8 **)(e + 0x14))
    {
        if ((*(s32 *)(e + 0x110) & mask) != 0 && *(s16 *)(e + 0x3E4) > 0 && *(s16 *)(e + 0x470) == 0)
        {
            if (mode != 2 || func_8008B484((s32)e) != 0)
            {
                func_80087128(a, (s32 *)(e + 0x1F4), (s32 *)&v);
                dist = func_80086EC4((s32 *)&v);
                if (dist < bestDist)
                {
                    v.vy = 0;
                    if (func_80087050((s32 *)&v, c) != 0)
                    {
                        if (mode == 1)
                        {
                            bestDist = dist;
                            best = e;
                        }
                        else if (func_80041B8C(&v, b) < ((v.vx * v.vx + v.vz * v.vz) >> 1))
                        {
                            bestDist = dist;
                            best = e;
                        }
                    }
                }
            }
        }
    }
    return best;
}

void func_8008E060(u8 *o, s32 k, s32 a, s32 b)
{
    if (a)
    {
        *(s32 *)(o + 0x3F0) = func_8008810C(a, (s32 *)(o + 0x1F4), 0);
        if (b)
        {
            func_80087A90(*(s32 *)(o + 0x3F0), b);
        }
    }
    *(s32 *)(o + 0x224) += (*(s32 *)(o + 0x224) * k) >> 12;
    *(s32 *)(o + 0x228) += (*(s32 *)(o + 0x228) * k) >> 12;
    *(s32 *)(o + 0x22C) += (*(s32 *)(o + 0x22C) * k) >> 12;
}

void func_8008E118(u8 *o)
{
    if (*(s32 *)(*(u8 **)(D_800CDC9C + 0x54) + 0x27C) < *(s32 *)(o + 0x1F8))
    {
        func_80078204(o, 0x31306C62, 0x38);
    }
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation, stack layout and branch layout (shared case tails are
 * not merged). */
/* Effect definition table entry (0x28 bytes), indexed by effect type. */
typedef struct FxType
{
    s16 unk0;
    s16 len;
    u8 pad4[2];
    u8 snd2;
    u8 up;
    s32 bank;
    u16 sflags;
    u8 padE[6];
    s16 life;
    u8 pad16[2];
    s32 kind;
    void *script;
    s32 flags;
    u8 pad24[4];
} FxType;

/* Per-model body record (0x64 bytes) with its sound reference range. */
typedef struct FxBody
{
    u8 pad0[0x30];
    u32 nsnd;
    u8 pad34[4];
    u32 sndbase;
    u8 pad3C[0x64 - 0x3C];
} FxBody;

typedef struct FxSnd
{
    s16 id;
    s16 flags;
} FxSnd;

extern u8 D_800C42AC[];
extern u8 D_800C1CD8[];
extern s32 D_800CDC88;
extern s32 D_800CD5C0;
extern s32 D_800CD5C4;
extern s32 D_800CD5C8[];
extern s16 D_800CD524;
extern void func_8004FD0C(u8 *o, MATRIX *m, s32 a);
extern s32 func_8007BE5C(u8 *o);
extern s32 func_8007C678(u8 *o);
extern s32 func_80059A3C(s32 *a, s32 *b, s32 c, s32 d);
extern s32 func_8005B46C(s32 *a, s32 *b, s32 c, s32 d);
extern void func_80059824(u8 *o, s32 a);
extern void func_8006371C(s32 a, s32 b, s32 c);
extern s32 func_80077904(void);
extern void func_8009A178(void);
extern u8 *func_8003EDE4(s32 a, s32 b);
extern u8 *func_8003CB50(u8 *a, s32 b, s32 c, s32 d);
extern u8 *func_8008DC60(s32 *a, VECTOR *out, s32 id, s32 off);

#define FX(i)     (&((FxType *)D_800C42AC)[i])
#define FXBODY(o) (&((FxBody *)D_800C1CD8)[*(s32 *)((o) + 0x2C8)])
#define FXSND(o)                                                                                                       \
    ((s32)(FXBODY(o)->nsnd >> 27) > 0 ? &((FxSnd *)D_801F28E0)[FXBODY(o)->sndbase & 0x7FF] : (FxSnd *)&D_800CDC88)
#define PLAYER                   (*(u8 **)(D_800CDC9C + 0x54))
#define FRAME                    (*(s32 *)(D_800CDC9C + 0x60))
#define OS16(o, x)               (*(s16 *)((o) + (x)))
#define OS32(o, x)               (*(s32 *)((o) + (x)))
#define LIGHT(who, tbl, r, g, b) func_80062E50(func_80062D60((s32)(who), tbl, D_800CD554, 0), 3, r, g, b)

/* Spawn an effect object of the type in the low byte of w, attached to src or at pos. */
s32 func_8008E160(u8 *src, s32 w, s32 c, void *pos)
{
    SVECTOR off;
    SVECTOR rot;
    MATRIX m;
    long flag;
    s16 ang[2];
    s32 from[3];
    s32 dir[3];
    s32 col[3];
    s32 type;
    s32 lo;
    s32 hi;
    s32 shift;
    s32 under;
    s32 range;
    s32 snd;
    s32 bank;
    s32 e;
    s32 add;
    u8 *who;
    u8 *o;
    u8 *t;
    FxType *d;

    add = 0;
    type = w & 0xFF;
    lo = (w >> 8) & 0xFF;
    hi = (w >> 16) & 0xFF;
    shift = 0;
    if ((u32)(type - 1) >= 31)
    {
        return 0;
    }
    d = FX(type);
    o = func_8003F728(0, (void *)d->kind);
    if (o == NULL)
    {
        return 0;
    }
    OS32(o, 0xC8) |= 0x1000;
    if (src == NULL)
    {
        OS32(o, 0x224) = ((s16 *)pos)[0];
        OS32(o, 0x228) = ((s16 *)pos)[1];
        OS32(o, 0x22C) = ((s16 *)pos)[2];
    }
    else
    {
        func_8004FD0C(src, &m, (d->flags & 0x20) ? c : OS32(src, 0x358));
        PushMatrix();
        SetTransMatrix(&m);
        SetRotMatrix(&m);
        if (pos != NULL)
        {
            RotTrans((SVECTOR *)pos, (VECTOR *)(o + 0x1F4), &flag);
        }
        else
        {
            off.vz = 0;
            off.vx = 0;
            off.vy = d->up;
            RotTrans(&off, (VECTOR *)(o + 0x1F4), &flag);
        }
        if (d->flags & 0x80)
        {
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = d->len;
        }
        else
        {
            rot.vx = 0;
            rot.vz = 0;
            rot.vy = d->len;
        }
        RotTrans(&rot, (VECTOR *)(o + 0x224), &flag);
        OS32(o, 0x224) -= m.t[0];
        OS32(o, 0x228) -= m.t[1];
        OS32(o, 0x22C) -= m.t[2];
        if ((d->flags & 1) && (src != PLAYER || !(D_800CDE80 & 4)))
        {
            if (lo != 0 && type == 1)
            {
                add = 15000;
            }
            *(u8 **)(o + 0x54) = func_8008DC60((s32 *)(o + 0x1F4), (VECTOR *)(o + 0x224), w, add);
        }
        else if (d->flags & 0x40)
        {
            *(u8 **)(o + 0x54) =
                func_8008DED0((s32 *)(o + 0x1F4), (s32 *)(o + 0x224), d->len, (d->flags & 0x20) ? 1 : 0x4802, 0);
        }
        if (d->flags & 0x20)
        {
            if ((src != NULL && (OS32(src, 0xC8) & 0x40)) || (OS32(PLAYER, 0xC8) & 0x8000))
            {
                func_80062E50(func_80062D60((s32)o, D_800CD5C8, D_800CD554, 0), 1, 0);
                PopMatrix();
                return (s32)o;
            }
            range = func_8007BE5C(src);
            if (range == 0)
            {
                range = 100;
            }
            if (src != NULL)
            {
                if (OS16(src, 0x47E) == 0)
                {
                    e = (OS32(src, 0xC8) & 0xC) / 4;
                    if (e < 3)
                    {
                        OS32(src, 0xC8) = (OS32(src, 0xC8) & ~0xC) | ((e + 1) * 4);
                        rot.vx = rand() % ((range * 0x1180) >> 12) - ((range * 0x1180) >> 13);
                        rot.vy = rand() % ((range * 0x5DC0) >> 12) - ((range * 0x5DC0) >> 13);
                    }
                    else
                    {
                        rot.vx = rand() % ((range * 0x1180) >> 12) - ((range * 0x1180) >> 13);
                        rot.vy = rand() % ((range * 0x3480) >> 12) - ((range * 0x3480) >> 13);
                    }
                    rot.vz = 0;
                }
                else
                {
                    OS32(src, 0xC8) &= ~0xC;
                    rot.vx = rand() % ((range * 0x1180) >> 12) - ((range * 0x1180) >> 13);
                    rot.vy = rand() % ((range * 0x1180) >> 12) - ((range * 0x1180) >> 13);
                    rot.vz = 0;
                }
            }
            RotMatrix(&rot, &m);
            rot.vx = OS32(o, 0x224);
            rot.vy = OS32(o, 0x228);
            m.t[2] = 0;
            m.t[1] = 0;
            m.t[0] = 0;
            rot.vz = OS32(o, 0x22C);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            RotTrans(&rot, (VECTOR *)(o + 0x224), &flag);
        }
        PopMatrix();
        if (d->kind != 0 || (d->flags & 0x100))
        {
            func_8008684C((s32 *)(o + 0x224), &ang[0], &ang[1]);
            OS16(o, 0x23C) = ang[0];
            if (OS32(o, 0x228) > 0)
            {
                OS16(o, 0x23C) = -ang[0];
            }
            OS16(o, 0x240) = 0;
            OS16(o, 0x23E) = ang[1];
        }
    }
    OS16(o, 0x208) = 0x50;
    OS16(o, 0x204) = 0x50;
    OS16(o, 0x206) = 0x50;
    OS32(o, 0x110) = (d->flags & 0x20) ? 8 : 4;
    OS16(o, 0x3E4) = 0;
    if (!(d->flags & 0x20) || src == NULL || (e = func_8007C678(src)) == 0)
    {
        e = d->life;
    }
    OS16(o, 0x3E6) = e;
    if (src != NULL)
    {
        if (src == PLAYER)
        {
            from[0] = OS32(src, 0x1F4);
            from[1] = OS32(o, 0x1F8);
            from[2] = OS32(src, 0x1FC);
            dir[0] = OS32(o, 0x1F4) - from[0];
            dir[1] = OS32(o, 0x1F8) - from[1];
            dir[2] = OS32(o, 0x1FC) - from[2];
        }
        else
        {
            from[0] = OS32(o, 0x1F4) - (OS32(o, 0x224) >> 3);
            from[1] = OS32(o, 0x1F8) - (OS32(o, 0x228) >> 3);
            from[2] = OS32(o, 0x1FC) - (OS32(o, 0x22C) >> 3);
            dir[0] = OS32(PLAYER, 0x1F4) - OS32(o, 0x1F4);
            if (OS16(PLAYER, 0x20E) == 0)
            {
                dir[1] =
                    OS32(PLAYER, 0x1F8) - ((OS16(PLAYER, 0x206) >> 1) + (OS16(PLAYER, 0x206) >> 2)) - OS32(o, 0x1F8);
            }
            else
            {
                dir[1] = OS32(PLAYER, 0x1F8) - OS32(o, 0x1F8);
            }
            dir[2] = OS32(PLAYER, 0x1FC) - OS32(o, 0x1FC);
        }
        if (func_80059A3C(from, dir, 1, 1) != 0)
        {
            OS32(o, 0x39C) = 1;
        }
        else
        {
            func_80059824(o, *(s32 *)(D_800CDC9C + 0x48));
            if (func_8005B46C(from, dir, 1, 1) != 0)
            {
                OS32(o, 0x39C) = 1;
            }
        }
    }
    under = 0;
    if (d->flags & 0x400)
    {
        under = OS32(PLAYER, 0x27C) < OS32(o, 0x1F8);
    }
    if (under)
    {
        D_800CD51C = -3;
        D_800CD51E = -3;
    }
    switch (type)
    {
        case 2:
            if ((D_800CD5C4++ & 7) == 0)
            {
                func_80083C44(1, (s32 *)(o + 0x1F4), 0x10, 0);
                func_80083C44(9, (s32 *)(o + 0x1F4), 8, 0);
            }
            t = D_800C429C + (lo + hi) * 4;
            LIGHT(PLAYER, D_800CD5D0, t[0], t[1], t[2]);
        case 1:
            if (type == 1)
            {
                func_80087C40(func_8008B8EC(5, (s32 *)(o + 0x1F4), 0, 0x1E, lo, hi), &col[0], &col[1], &col[2]);
                LIGHT(PLAYER, D_800CD5D0, col[0], col[1], col[2]);
            }
            if ((lo != 0 || hi != 0) && type == 1)
            {
                OS16(o, 0x39A) = 1;
            }
            OS32(o, 0x3A0) = (type == 2) ? 15 : 20;
            OS16(o, 0x3E6) += d->life * (lo + hi);
            func_8007514C(0x31306C62, hi + 0x1C, (s16)(func_800752C4(0x31306C62, hi + 0x1C, -1) - lo * 3), 0, 2);
            func_80073464(0x31306C62, hi + 0x1C,
                          ((s16)func_80074638(0x31306C62, hi + 0x1C, -1) * (lo * 10 + 0x5A) * 0x280) >> 16, -2);
            func_8008E118(o);
            func_8009A178();
            break;
        case 7:
            if (under)
            {
                OS16(o, 0x484) = 1;
                func_800844E4(func_80083C44(8, (s32 *)(o + 0x1F4), 0xC, 0), 0xAA, 0xAA, 0xAA);
            }
            else
            {
                func_8008E060(o, lo * 0x62, 4, 0xF);
                func_80087CB0(OS32(o, 0x3F0), 0x8C, 0x64, 0);
                OS32(o, 0x228) -= 0xC8;
                LIGHT(PLAYER, D_800CD5D0, 0x8C, 0x64, 0);
            }
            break;
        case 5:
            if (!under)
            {
                func_8008E060(o, lo * 0x222, 0, 0);
            }
            break;
        case 30:
            if (!under)
            {
                func_8008E060(o, lo * 0x52, 2, 0x12);
                OS32(o, 0x228) -= 0xFA;
                LIGHT(PLAYER, D_800CD5D0, 0xB4, 0xB4, 0);
            }
            break;
        case 31:
            if (!under)
            {
                func_8008E060(o, lo * 0x52, 7, 0x12);
                func_80087CB0(OS32(o, 0x3F0), 0x96, 0x96, 0xFA);
                OS32(o, 0x228) -= 0xFA;
                LIGHT(PLAYER, D_800CD5D0, 0, 0, 0xB4);
            }
            break;
        case 22:
            OS32(o, 0x3A4) = 1;
            break;
        case 25:
            func_8008E060(o, (rand() & 3) | 0x148, 2, 0x12);
            OS32(o, 0x228) = OS32(o, 0x228) - 0x46 - (rand() & 0x7F);
            break;
        case 26:
            func_8008E060(o, (rand() & 3) | 0x148, 7, 0x12);
            func_80087CB0(OS32(o, 0x3F0), 0x64, 0x64, 0xFF);
            OS32(o, 0x228) = OS32(o, 0x228) - 0x46 - (rand() & 0x7F);
            break;
        case 24:
            OS32(o, 0x228) -= 0xFA;
            break;
        case 3:
            if (!under)
            {
                e = func_8008810C(0xB, (s32 *)(o + 0x1F4), 0);
                OS32(o, 0x3F0) = e;
                func_80087A90(e, 0x14);
                if (D_800CD5C0 >= FRAME - 4 && ++D_800CD5C4 < 6)
                {
                    OS16(o, 0x398) = 1;
                }
                else
                {
                    func_80083C44(0xE, (s32 *)(o + 0x1F4), 2, 0);
                    D_800CD5C4 = 0;
                }
                LIGHT(PLAYER, D_800CD5D8, 0x96, 0x64, 0);
            }
            D_800CD5C0 = FRAME;
            break;
        case 6:
        case 28:
            func_80083C44(0x10, (s32 *)(o + 0x1F4), 4, 0);
            LIGHT(src, D_800CD5D8, 0x32, 0x32, 0xE6);
            break;
        case 8:
            e = func_8008810C(4, (s32 *)(o + 0x1F4), 0);
            OS32(o, 0x3F0) = e;
            func_80087A90(e, 0x1E);
            break;
        case 4:
            LIGHT(PLAYER, D_800CD5D0, 0x96, 0x50, 0);
            *(s32 *)(o + 0x54) = D_801F4858[0];
            *(s32 *)(o + 0x58) = D_801F4858[1];
            if (D_801F4858[1] == 0 || (*(s32 *)(o + 0x5C) = D_801F4858[2]) == 0)
            {
                OS32(PLAYER, 0xC8) |= 0x200;
            }
            func_8008B460();
            break;
        case 29:
            OS32(PLAYER, 0xC8) |= 0x200;
            break;
        case 27:
            if (OS16(src, 0x3E6) == 0x2A0)
            {
                func_8006371C((s32)PLAYER, 0x24, 0);
            }
            *(u8 **)(o + 0x54) = PLAYER;
            LIGHT(src, D_800CD5D0, 0x96, 0x50, 0);
            break;
        case 14:
            shift = 1;
        case 13:
        case 16:
        case 17:
            e = func_8008810C(2, (s32 *)(o + 0x1F4), 0) << 8;
            e |= func_8008810C(0x16, (s32 *)(o + 0x1F4), 0);
            OS32(o, 0x3F0) = e;
            func_80087A90((u32)(e << 16) >> 24, 10 >> shift);
            func_80087A90(o[0x3F0], 20 >> shift);
            func_80087584(o[0x3F0], 0);
            if (!(w & ~0xFF))
            {
                w |= 0x965A0000;
            }
            break;
        case 9:
            OS16(o, 0x258) = 0x2000;
            OS16(o, 0x256) = 0x2000;
            OS16(o, 0x254) = 0x2000;
            t = *(u8 **)(D_800CDC9C + 0x58);
            if (OS32(t, 0x1F8) >= OS32(t, 0x27C))
            {
                func_80062D60((s32)PLAYER, D_800CD574, D_800CD554, 0);
                func_80083C44(0, (s32 *)(o + 0x1F4), 8, 0);
            }
            OS32(o, 0x3A0) = 0x3C;
            break;
        case 10:
            if (!(w & ~0xFF))
            {
                w |= 0x829600;
            }
            e = func_8008810C(7, (s32 *)(o + 0x1F4), 0);
            OS32(o, 0x3F0) = e;
            if (e != 0)
            {
                func_80087A90(e, 0x23);
                func_80087CB0(OS32(o, 0x3F0), 0, 0, (w >> 8) & 0xFF);
            }
            OS32(o, 0x3F0) |= func_8008810C(6, (s32 *)(o + 0x1F4), 0) << 8;
            if ((OS32(o, 0x3F0) >> 8) & 0xFF)
            {
                func_80087A90((OS32(o, 0x3F0) >> 8) & 0xFF, 0x1E);
                func_80087CB0(o[0x3F1], 0x64, (w >> 16) & 0xFF, 0);
            }
            break;
        case 15:
            if (OS32(o, 0x39C) == 0)
            {
                OS32(o, 0x3A0) = 0x23;
                OS32(o, 0x3A4) = func_80083C44(1, (s32 *)(o + 0x1F4), 0x1E, 0);
                e = func_8008810C(0xB, (s32 *)(o + 0x1F4), 0) << 8;
                e |= func_8008810C(0x16, (s32 *)(o + 0x1F4), 0);
                OS32(o, 0x3F0) = e;
                func_80087A90((u32)(e << 16) >> 24, 10);
                func_80087A90(o[0x3F0], 20);
                col[0] = (u32)w >> 24;
                col[1] = (w >> 16) & 0xFF;
                col[2] = (w >> 8) & 0xFF;
                func_80087CB0(o[0x3F0], col[0], col[1], col[2]);
                func_80087CB0(o[0x3F1], col[0] >> 1, col[1] >> 1, col[2] >> 1);
                func_800844E4((s16)OS32(o, 0x3A4), col[2] + (col[2] >> 1), col[1] + (col[1] >> 1),
                              col[0] + (col[0] >> 1));
                func_80087584(o[0x3F0], 0);
            }
            break;
        case 20:
            if (OS32(o, 0x39C) == 0)
            {
                OS32(o, 0x3A0) = 0x32;
                func_80083C44(0xB, (s32 *)(o + 0x1F4), 0x10, 0);
                col[0] = (u32)w >> 24;
                col[1] = (w >> 16) & 0xFF;
                col[2] = (w >> 8) & 0xFF;
                e = func_8008810C(7, (s32 *)(o + 0x1F4), 0);
                OS32(o, 0x3F0) = e;
                if (e != 0)
                {
                    func_80087A90(e, 0x12);
                    func_80087CB0(OS32(o, 0x3F0), col[0], col[1], col[2]);
                }
                OS32(o, 0x3F0) |= func_8008810C(6, (s32 *)(o + 0x1F4), 0) << 8;
                if ((OS32(o, 0x3F0) >> 8) & 0xFF)
                {
                    func_80087A90((OS32(o, 0x3F0) >> 8) & 0xFF, 0xF);
                    func_80087CB0(o[0x3F1], col[2], col[1], col[0]);
                }
                if (src != NULL)
                {
                    LIGHT(src, D_800CD5D0, col[0], col[1], col[2]);
                }
            }
            break;
        case 21:
            func_80083C44(0xB, (s32 *)(o + 0x1F4), 0x10, 0);
        case 11:
            if (OS32(o, 0x39C) == 0)
            {
                OS32(o, 0x3A0) = 0x14;
                OS16(o, 0x39A) = 1;
                e = func_8008810C(5, (s32 *)(o + 0x1F4), 0);
                func_80087A90(e, 0xF);
                if (!(w & ~0xFF))
                {
                    w |= 0xC86400;
                }
                col[0] = (u32)w >> 24;
                col[1] = (w >> 16) & 0xFF;
                col[2] = (w >> 8) & 0xFF;
                func_80087CB0(e & 0xFF, col[0], col[1], col[2]);
                if (src != NULL)
                {
                    LIGHT(src, D_800CD5D0, col[0], col[1], col[2]);
                }
            }
            break;
        case 18:
            if (OS32(o, 0x39C) == 0)
            {
                e = func_8008810C(0x1E, (s32 *)(o + 0x1F4), 0) << 8;
                e |= func_8008810C(0x1F, (s32 *)(o + 0x1F4), 0);
                OS32(o, 0x3F0) = e;
                func_80087A90((u32)(e << 16) >> 24, 0x23);
                func_80087A90(o[0x3F0], 0x28);
                func_80087CB0(o[0x3F1], 0x64, 0x96, 0x96);
                func_80087CB0(o[0x3F0], 0x96, 0x64, 0x96);
                func_80087584(o[0x3F0], 0);
            }
            else
            {
                break;
            }
        case 19:
            OS32(o, 0x3A0) = (type == 18) ? 0x28 : 0x14;
            if (OS32(o, 0x39C) == 0)
            {
                OS16(o, 0x39A) = 1;
                e = func_8008810C(5, (s32 *)(o + 0x1F4), 0);
                func_80087A90(e, 0xF);
                if (!(w & ~0xFF))
                {
                    w |= 0x965A0000;
                }
                col[0] = (u32)w >> 24;
                col[1] = (w >> 16) & 0xFF;
                col[2] = (w >> 8) & 0xFF;
                func_80087CB0(e, col[0], col[1], col[2]);
                if (src != NULL)
                {
                    LIGHT(src, D_800CD5D0, col[0], col[1], col[2]);
                }
                if (OS32(o, 0x3F0) == 0)
                {
                    e = func_8008810C(0xB, (s32 *)(o + 0x1F4), 0) << 8;
                    e |= func_8008810C(0x16, (s32 *)(o + 0x1F4), 0);
                    OS32(o, 0x3F0) = e;
                    func_80087A90((u32)(e << 16) >> 24, 10);
                    func_80087A90(o[0x3F0], 20);
                    func_80087CB0(o[0x3F1], col[0] >> 1, col[1] >> 1, col[2] >> 1);
                    func_80087CB0(o[0x3F0], col[0], col[1], col[2]);
                    func_80087584(o[0x3F0], 0);
                }
            }
            break;
        case 12:
            e = func_8008810C(0xB, (s32 *)(o + 0x1F4), 0);
            OS32(o, 0x3F0) = e;
            func_80087A90(e, 0x14);
            if (FRAME & 3)
            {
                OS16(o, 0x398) = 1;
            }
            break;
    }
    OS32(o, 0x3AC) = w;
    OS32(o, 0x3A8) = d->len;
    func_8008BAC8((s32)o, type);
    if (under)
    {
        func_80062E50(func_80062D60((s32)o, D_800CD5C8, D_800CD554, 0), 1, 1);
    }
    else
    {
        func_80062D60((s32)o, d->script, D_800CD554, 0);
    }
    if (!under && D_800CD524 == 0 && D_800CCD08 == 0 && src != NULL && (!(d->flags & 0x20) || OS32(o, 0x39C) == 0))
    {
        who = (src != PLAYER) ? src : NULL;
        bank = 0;
        if (d->sflags & 0x200)
        {
            if (OS32(src, 0x2C8) >= 0)
            {
                snd = FXSND(src)->flags;
                if (FXSND(src)->id != -1)
                {
                    snd = -1;
                }
            }
            else
            {
                snd = -1;
            }
            if ((s16)snd != -1 || (d->sflags & 0x100))
            {
                bank = func_80077904();
            }
            else
            {
                snd = d->sflags & 0xFF;
                bank = d->bank;
            }
        }
        else
        {
            snd = -1;
            if (!(d->sflags & 0x100))
            {
                snd = d->sflags & 0xFF;
                bank = d->bank;
            }
        }
        if ((s16)snd != -1)
        {
            func_8008E118(o);
            if (d->flags & 0x200)
            {
                t = func_8003EDE4(OS32(src, 0x460), 0x29A);
                if (t != NULL || (t = func_8003CB50(src + 0x460, bank, (s16)snd, 0x29A)) != NULL)
                {
                    OS32(t, 0x24) = d->snd2 + 5;
                }
            }
            else
            {
                func_80078204(who, bank, (s16)snd);
            }
        }
    }
    OS16(o, 0x482) = 0;
    return (s32)o;
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_8008E160);
#endif

void func_8008FAAC(void)
{
    SVECTOR v[3];
    SVECTOR *pv = &v[2];
    u8 *o;
    u8 *g;

    if (*(s16 *)(D_800CDC9C + 0x6C) <= 0)
    {
        o = func_8003F728(0, D_800CD468);
        if (o != 0 && func_8003DEC4(D_800CD5E0) != 0)
        {
            func_80062D60((s32)o, D_800CD464, D_800CD554, 0);
            g = D_800CDC9C;
            *(s32 *)(o + 0x3A4) = 0;
            *(u16 *)(g + 0x6C) += 1;
            pv->vx = 0;
            pv->vy = -0x12C;
            pv->vz = -0x12C;
            func_80095A90(*(s32 *)(g + 0x54), pv, 1, o + 0x1F4, 0);
        }
    }
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and spills. */
void func_8008FB78(u8 *o)
{
    SVECTOR v[5];
    s32 sz[3];
    s16 wideZ;
    s32 r;
    s32 g;
    s32 b;
    s32 len;
    s32 w;
    s32 z;
    s32 i;
    s32 k;
    s32 cr;
    s32 cg;
    s32 cb;
    s32 ir;
    s32 ig;
    s32 ib;
    s32 c;
    s32 e;
    s32 f;
    u8 *pal;
    s32 dx;
    s32 dz;
    POLY_G3 *g3;
    POLY_F3 *f3;
    POLY_G4 *g4;

    c = *(s32 *)(o + 0x3AC);
    f = o[0x3AE];
    e = o[0x3AD];
    len = *(s16 *)(o + 0x396);
    if ((u32)((c & 0xFF) - 1) < 2)
    {
        pal = &D_800C429C[(e + f) * 4];
        r = pal[0];
        g = pal[1];
        b = pal[2];
    }
    else
    {
        r = (u32)c >> 24;
        g = f;
        b = e;
    }
    PushMatrix();
    v[0].vx = *(s32 *)(o + 0x1F4) - *(s32 *)(D_800CDC9C + 0x14);
    v[0].vy = *(s32 *)(o + 0x1F8) - *(s32 *)(D_800CDC9C + 0x18);
    v[0].vz = *(s32 *)(o + 0x1FC) - *(s32 *)(D_800CDC9C + 0x1C);
    v[1] = v[0];
    v[1].vx -= len * *(s32 *)(o + 0x25C);
    v[1].vy -= len * *(s32 *)(o + 0x260);
    v[1].vz -= len * *(s32 *)(o + 0x264);
    v[2] = v[1];
    dx = *(s32 *)(o + 0x25C);
    dz = *(s32 *)(o + 0x264);
    if (dx < 0)
    {
        dx = -dx;
    }
    if (dz < 0)
    {
        dz = -dz;
    }
    wideZ = dz < dx;
    if (wideZ)
    {
        w = len * 13;
        v[1].vz += w;
        v[2].vz -= w;
    }
    else
    {
        w = len * 13;
        v[1].vx += w;
        v[2].vx -= w;
    }
    gte_ldv3(&v[0], &v[1], &v[2]);
    gte_rtpt();
    gte_stsz3(&sz[0], &sz[1], &sz[2]);
    z = sz[0];
    if (sz[1] < z)
    {
        z = sz[1];
    }
    if (z >= 0xB)
    {
        g3 = (POLY_G3 *)D_800CDD98;
        setPolyG3(g3);
        D_800CDD98 += sizeof(POLY_G3);
        gte_stsxy3_g3(g3);
        setRGB1(g3, 0, 0, 0);
        setRGB2(g3, 0, 0, 0);
        g3->r0 = r >> 1;
        g3->g0 = g >> 1;
        g3->b0 = b >> 1;
        SetSemiTrans(g3, 1);
        addPrim(((z >> 1) & 0x1FFC) + (s32)D_800CDCC4, g3);
        if (wideZ)
        {
            v[1].vz = v[1].vz + 0xF - w;
            v[2].vz = v[2].vz - 0xF + w;
        }
        else
        {
            v[1].vx = v[1].vx + 0xF - w;
            v[2].vx = v[2].vx - 0xF + w;
        }
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        f3 = (POLY_F3 *)D_800CDD98;
        setPolyF3(f3);
        D_800CDD98 += sizeof(POLY_F3);
        gte_stsxy3_f3(f3);
        f3->r0 = r;
        f3->g0 = g;
        f3->b0 = b;
        SetSemiTrans(f3, 1);
        addPrim(((z >> 1) & 0x1FFC) + (s32)D_800CDCC4, f3);
    }
    if (*(u16 *)(o + 0x39A) & 1)
    {
        v[0].vx -= len * *(s32 *)(o + 0x25C);
        v[0].vy -= len * *(s32 *)(o + 0x260);
        v[0].vz -= len * *(s32 *)(o + 0x264);
        if (*(s16 *)(o + 0x398) > 10)
        {
            *(s16 *)(o + 0x398) = 10;
        }
        k = *(s16 *)(o + 0x398);
        cr = (r * k * 0x199) >> 12;
        cg = (g * k * 0x199) >> 12;
        cb = (b * k * 0x199) >> 12;
        ir = (k - 1) * r;
        ig = (k - 1) * g;
        ib = (k - 1) * b;
        for (i = k - 1; i >= 0; i--)
        {
            g4 = (POLY_G4 *)D_800CDD98;
            setPolyG4(g4);
            v[1] = v[2] = v[0];
            D_800CDD98 += sizeof(POLY_G4);
            if (wideZ)
            {
                v[1].vz += 0x1E;
                v[2].vz -= 0x1E;
            }
            else
            {
                v[1].vx += 0x1E;
                v[2].vx -= 0x1E;
            }
            v[3] = v[0];
            v[3].vx -= *(s32 *)(o + 0x25C);
            v[3].vy -= *(s32 *)(o + 0x260);
            v[3].vz -= *(s32 *)(o + 0x264);
            v[4] = v[3];
            if (wideZ)
            {
                v[3].vz += 0x1E;
                v[4].vz -= 0x1E;
            }
            else
            {
                v[3].vx += 0x1E;
                v[4].vx -= 0x1E;
            }
            z = func_80086D5C(g4, &v[1], 1) - 0x78;
            if (z >= 0xB)
            {
                SetSemiTrans(g4, 1);
                g4->g0 = cg;
                g4->g1 = cg;
                g4->b0 = cb;
                g4->b1 = cb;
                g4->r0 = cr;
                g4->r1 = cr;
                cr = (ir * 0x199) >> 12;
                cg = (ig * 0x199) >> 12;
                cb = (ib * 0x199) >> 12;
                setRGB2(g4, cr, cg, cb);
                setRGB3(g4, cr, cg, cb);
                addPrim(((z >> 1) & 0x1FFC) + (s32)D_800CDCC4, g4);
            }
            ib -= b;
            v[0].vx -= *(s32 *)(o + 0x25C);
            ig -= g;
            v[0].vy -= *(s32 *)(o + 0x260);
            ir -= r;
            v[0].vz -= *(s32 *)(o + 0x264);
        }
    }
    PopMatrix();
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_8008FB78);
#endif

void func_80090448(s32 arg)
{
    s16 s;
    s16 x;
    s32 y;
    s32 v[3];

    x = *(u16 *)&D_800CD51C;
    s = x > 0 ? x : 1;
    func_80087A90(arg & 0xFF, x + 8);
    func_80087A90((arg >> 8) & 0xFF, D_800CD51C + 0xA);
    y = D_800CD51C;
    func_80087A90((arg >> 16) & 0xFF, y > 0 ? y * 2 + 0x22 : 0x14);

    func_80087CB0(arg & 0xFF,
                  D_800CD434 == 2   ? s * 40950 >> 12
                  : D_800CD434 != 0 ? (0xF - s) * 27300 >> 12
                                    : 150 - (s * 13650 >> 12),
                  D_800CD434 == 2   ? (s * 13650 >> 12) + 100
                  : D_800CD434 != 0 ? 150 - (s * 13650 >> 12)
                                    : s * 40950 >> 12,
                  D_800CD434 == 2   ? (s * 13650 >> 12) + 100
                  : D_800CD434 != 0 ? s * 27300 >> 12
                                    : 0);
    func_80087CB0((arg >> 8) & 0xFF,
                  D_800CD434 == 2   ? (s * 13650 >> 12) + 0x32
                  : D_800CD434 == 0 ? 250 - (s * 54600 >> 12)
                                    : 0x32,
                  D_800CD434 == 2   ? (s * 13650 >> 12) + 0x32
                  : D_800CD434 != 0 ? 250 - (s * 54600 >> 12)
                                    : (s * 54600 >> 12) + 0x32,
                  D_800CD434 == 2   ? 250 - (s * 40950 >> 12)
                  : D_800CD434 != 0 ? (s * 27300 >> 12) + 0x96
                                    : (s * 27300 >> 12) + 0x32);
    func_80087CB0((arg >> 16) & 0xFF,
                  D_800CD434 == 2   ? s * 27300 >> 12
                  : D_800CD434 != 0 ? (0xF - s) * 21840 >> 12
                                    : 0x50,
                  D_800CD434 == 2   ? s * 27300 >> 12
                  : D_800CD434 != 0 ? (0xF - s) * 21840 >> 12
                                    : s * 21840 >> 12,
                  D_800CD434 == 2   ? (s * 1365 >> 10) + 0x50
                  : D_800CD434 != 0 ? s * 21840 >> 12
                                    : 0);

    if (D_800CD51C == 1 || (D_800CD51C > 0 && (*(s32 *)(D_800CDC9C + 0x60) & 3) == 0))
    {
        if ((s16)func_80087C40((arg >> 16) & 0xFF, &v[0], &v[1], &v[2]) != 0)
        {
            func_80062E50(func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD5D0, D_800CD554, 0), 3, v[0], v[1], v[2]);
        }
    }
}
s32 D_800CD5E8;

s32 func_80090A3C(u8 *o)
{
    Quad *q;
    u8 *p;
    s32 i;
    s32 id;
    s32 t;
    s32 c[8];
    s32 d[3];

    id = *(u32 *)(o + 0x3AC) >> 24;
    if (D_800CD5E8 != *(s32 *)(D_800CDC9C + 0x60))
    {
        p = D_800D2F98;
        do
        {
            if (*p != 0)
            {
                *p = (*p & 0x7F) - 1;
            }
            p++;
        } while ((s32)p < (s32)(D_800D2F98 + 0x20));
        D_801F4878[id] = *(Quad *)(o + 0x1F4);
        D_800CD5E8 = *(s32 *)(D_800CDC9C + 0x60);
        D_800D2F98[id] = 0x82;
        return 0;
    }
    q = &D_801F4878[id];
    if (!(D_800D2F98[id] & 0x80))
    {
        *q = *(Quad *)(o + 0x1F4);
        D_800D2F98[id] = 0x82;
        return 0;
    }
    t = *(u32 *)(o + 0x3AC) & 0xFF;
    if (t == 3 || t == 0xC)
    {
        if (o[0x3F1] == 0)
        {
#ifdef PLATFORM_PC
            /* The PS1 passed no position (it read address 0, harmlessly);
             * func_800879F0 below sets the real one. */
            static s32 zero[3];
            *(s32 *)(o + 0x3F0) |= func_8008810C(0xB, zero, 0) << 8;
#else
            *(s32 *)(o + 0x3F0) |= ((s32(*)(s32, s32, s32, s32))func_8008810C)(0xB, 0, 0, id) << 8;
#endif
        }
        func_80087A90(o[0x3F1], func_80087A58(o[0x3F0]) + 2);
        c[0] = (*(s32 *)(o + 0x1F4) + q->v[0]) >> 1;
        c[1] = (*(s32 *)(o + 0x1F8) + q->v[1]) >> 1;
        c[2] = (*(s32 *)(o + 0x1FC) + q->v[2]) >> 1;
        func_800879F0(o[0x3F1], c);
        func_80087C40(o[0x3F0], &d[0], &d[1], &d[2]);
        func_80087CB0(o[0x3F1], d[0], d[1], d[2]);
    }
    *q = *(Quad *)(o + 0x1F4);
    return 1;
}
#ifdef NON_MATCHING
s32 D_800CD5EC;
s32 D_800CD5F0;

void func_80090C8C(SVECTOR *a, s32 b, SVECTOR *c, s32 d)
{
    s32 n;
    s32 i;
    s32 s;
    s32 base0;
    s32 base1;
    s32 dx0;
    s32 dy0;
    s32 dx1;
    s32 dy1;
    s32 w;
    s32 x;
    s32 y;
    s32 col;
    u8 *p;
    u32 *ot;

    if (D_800CD5EC != *(s32 *)(D_800CDC9C + 0x60) - 1)
    {
        D_800CD5F0 = 0;
    }
    if (D_800CD5F0 < 25)
    {
        D_800CD5F0++;
    }
    D_800CD5EC = *(s32 *)(D_800CDC9C + 0x60);
    base1 = 0x13FF;
    base0 = 0xFFF;
    for (n = 5; n > 0; n--)
    {
        for (i = 0; i < D_800CD5F0; i++)
        {
            p = D_800CDD98;
            p[3] = 6;
            D_800CDD98[7] = 0x30;
            D_800CDD98 += 0x1C;
            s = i + 3;
            dx0 = ((rsin(((((i - *(s32 *)(D_800CDC9C + 0x60) - 1) & 7) << 9) + base0) & 0xFFF) >> 7) * s * 163) >> 12;
            dy0 = ((rsin(((((i - *(s32 *)(D_800CDC9C + 0x60) - 1) & 7) << 9) + base1) & 0xFFF) >> 8) * s * 163) >> 12;
            dx1 = ((rsin(((((i - *(s32 *)(D_800CDC9C + 0x60) + 1) & 7) << 9) + base0) & 0xFFF) >> 7) * s * 163) >> 12;
            w = rsin(((((i - *(s32 *)(D_800CDC9C + 0x60) + 1) & 7) << 9) + base1) & 0xFFF) >> 8;
            x = a->vx + (((c->vx - a->vx) * i * 163) >> 12);
            *(s16 *)(p + 8) = *(s16 *)(p + 0x10) = *(s16 *)(p + 0x18) = x;
            y = a->vy + (((c->vy - a->vy) * i * 163) >> 12);
            *(s16 *)(p + 8) += dx0;
            *(s16 *)(p + 0x10) += dx1;
            *(s16 *)(p + 0x12) = *(s16 *)(p + 0x1A) = *(s16 *)(p + 0xA) = y;
            *(s16 *)(p + 0x18) -= dx0 + dx1;
            *(s16 *)(p + 0xA) += dy0;
            dy1 = (w * s * 163) >> 12;
            *(s16 *)(p + 0x12) += dy1;
            *(s16 *)(p + 0x1A) -= dy0 + dy1;
            col = (((i - *(s32 *)(D_800CDC9C + 0x60)) & 0xF) + 2) * 12;
            p[4] = col;
            p[6] = col >> 1;
            p[5] = col >> 2;
            p[0xC] = p[4];
            p[0xD] = p[5];
            p[0xE] = p[6];
            p[0x14] = p[4] >> 1;
            p[0x15] = p[5] >> 1;
            p[0x16] = p[6] >> 1;
            SetSemiTrans(p, 1);
#ifdef PLATFORM_PC
            psx_tween_anchor(p + 8, 3, 8, i < 12 ? a : c);
#endif
            addPrim((s32)D_800CDCC4 + (((((d - b) * (i + 4) * 163) >> 12) + b) << 1 & 0x1FFC), p);
        }
        base1 -= 0x333;
        base0 -= 0x333;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80090C8C);
#endif

s32 func_800910FC(s32 a, s16 *b, long *c)
{
    return func_800871A8((s32 *)(a + 0x1F4), b, c);
}

void func_8009111C(SVECTOR *v, long *sxy)
{
    long p;
    long flag;

    SetRotMatrix((MATRIX *)(*(u8 **)(*(u8 **)(D_800CDC9C + 0x54) + 0x360) + 0x80));
    SetTransMatrix((MATRIX *)(*(u8 **)(*(u8 **)(D_800CDC9C + 0x54) + 0x360) + 0x80));
    RotTransPers(v, sxy, &p, &flag);
}

void func_80091198(s32 a, s32 b)
{
    SVECTOR v;
    SVECTOR p0;
    SVECTOR p1;
    s32 r0;
    s32 r1;

    if (b == 3)
    {
        PushMatrix();
        v.vz = 0;
        v.vx = 0;
        v.vy = 0x190;
        r0 = func_800910FC(a, (s16 *)&v, (long *)&p0);
        v.vy = -0x258;
        r1 = func_800910FC(*(s32 *)(D_800CDC9C + 0x54), (s16 *)&v, (long *)&p1);
        func_80090C8C(&p0, r0, &p1, r1);
    }
    PopMatrix();
}

#ifdef NON_MATCHING
/* Same logic (including the original's left shift in the type 3/12 loop, which always yields 0);
 * differs in register allocation and branch layout. */
u8 *D_800CDB04;

/* Per-frame effect update for an object, by its effect type. */
void func_80091244(u8 *o)
{
    s32 type;
    s32 shift;
    s32 i;
    s32 e;
    s32 *pos;
    u8 *c;

    type = o[0x3AC];
    shift = 0;
    pos = (s32 *)(o + 0x1F4);
    switch (type)
    {
        case 0x01:
        case 0x02:
        case 0x0B:
        case 0x15:
            D_800CDB04 = o;
            SetSpadStack(SPAD_STACK_TOP);
            func_8008FB78(D_800CDB04);
            ResetSpadStack();
            break;
        case 0x64:
            D_800CDB04 = o;
            SetSpadStack(SPAD_STACK_TOP);
            func_80091198((s32)D_800CDB04, 3);
            ResetSpadStack();
            break;
        case 0x06:
        case 0x1C:
            e = func_8008810C(5, pos, 0);
            func_80087A90(e, 0x1E);
            func_80087CB0(e, 0x1E, 0x14, 0x78);
            func_80083C44(0xA, pos, 1, 0);
            break;
        case 0x03:
        case 0x0C:
            func_800879F0(o[0x3F0], pos);
            if ((s16)func_80090A3C(o) == 0)
            {
                for (i = 1; i < 4; i++)
                {
                    func_800877C4(1, (*(s32 *)(o + 0x3F0) << (i * 8)) & 0xFF);
                }
            }
            *(s16 *)(o + 0x39A) += (type == 0xC) ? 2 : 4;
            func_80087A90(o[0x3F0], *(s16 *)(o + 0x39A));
            func_80087CB0(o[0x3F0], 0x96, *(s16 *)(o + 0x394) * 5, *(s16 *)(o + 0x394) * 5);
            break;
        case 0x1F:
            func_800879F0(o[0x3F0], pos);
            e = func_8008810C(5, pos, 0);
            func_80087A90(e, 0x1E);
            func_80087CB0(e, 0, 0, 0x78);
            func_80083C44(0xA, pos, 2, 0);
            break;
        case 0x1E:
            func_800879F0(o[0x3F0], pos);
            e = func_8008810C(5, pos, 0);
            func_80087A90(e, 0x1E);
            func_80087CB0(e, 0x82, 0x78, 0);
            func_80083C44(0xA, pos, 2, 0);
            break;
        case 0x19:
        case 0x1A:
            func_800879F0(o[0x3F0], pos);
            if (!(*(s32 *)(D_800CDC9C + 0x60) & 1))
            {
                e = func_8008810C(5, pos, 0);
                func_80087A90(e, 0x1E);
                if (type == 0x1A)
                {
                    func_80087CB0(e, 0x32, 0x32, 0xC8);
                }
                else
                {
                    func_80087CB0(e, 0x82, 0x78, 0);
                }
            }
            else
            {
                func_80083C44(0xA, pos, 2, 0);
            }
            break;
        case 0x05:
            e = func_8008810C(0xD, pos, 0);
            func_80087A90(e, 0x14);
            i = *(s32 *)(D_800CDC9C + 0x60) * 0x31;
            func_80087CB0(e, i & 0xFF, (i + 0x50) & 0xFF, (i + 0xA0) & 0xFF);
            break;
        case 0x12:
        case 0x13:
            D_800CDB04 = o;
            SetSpadStack(SPAD_STACK_TOP);
            func_8008FB78(D_800CDB04);
            ResetSpadStack();
            if (*(u16 *)(o + 0x39A) & 2)
            {
                func_800878C0(*(s32 *)(o + 0x3F0));
                *(s32 *)(o + 0x3F0) = 0;
                *(s16 *)(o + 0x39A) = (*(u16 *)(o + 0x39A) & ~2) | 4;
            }
        case 0x0D:
        case 0x0E:
        case 0x0F:
        case 0x10:
        case 0x11:
            func_800879F0(o[0x3F1], pos);
            func_800879F0(o[0x3F0], pos);
            if (!(*(u16 *)(o + 0x39A) & 4))
            {
                if (type == 0xE)
                {
                    shift = 1;
                }
                e = func_8008810C(5, pos, 0);
                func_80087A90(e, 0x1E >> shift);
                func_80087CB0(e, o[0x3AF], o[0x3AE], o[0x3AD]);
            }
            break;
        case 0x1D:
            if (!(*(s32 *)(o + 0xC8) & 0x20))
            {
                D_800CDB04 = *(u8 **)(o + 0x54);
                if (D_800CDB04 != NULL && *(s16 *)(D_800CDB04 + 0x47E) != 0)
                {
                    PushMatrix();
                    SetSpadStack(SPAD_STACK_TOP);
                    func_8008CDB0(D_800CDB04);
                    ResetSpadStack();
                    PopMatrix();
                }
            }
            break;
        case 0x04:
        case 0x1B:
            if (!(*(s32 *)(o + 0xC8) & 0x20) &&
                (*(u8 **)(o + 0x54) != NULL || *(u8 **)(o + 0x58) != NULL || *(u8 **)(o + 0x5C) != NULL))
            {
                D_800CDB04 = o;
                PushMatrix();
                SetSpadStack(SPAD_STACK_TOP);
                c = *(u8 **)(D_800CDB04 + 0x54);
                if (c != NULL && *(s16 *)(c + 0x47E) != 0)
                {
                    func_8008CDB0(c);
                }
                c = *(u8 **)(D_800CDB04 + 0x58);
                if (c != NULL && *(s16 *)(c + 0x47E) != 0)
                {
                    func_8008CDB0(c);
                }
                c = *(u8 **)(D_800CDB04 + 0x5C);
                if (c != NULL && *(s16 *)(c + 0x47E) != 0)
                {
                    func_8008CDB0(c);
                }
                ResetSpadStack();
                PopMatrix();
            }
            func_80083C44(0xA, pos, 2, 0);
            break;
        case 0x07:
            if (!(*(s32 *)(D_800CDC9C + 0x60) & 3))
            {
                func_80083C44(9, pos, 2, 0);
            }
        case 0x08:
            func_800879F0(o[0x3F0], pos);
            break;
        case 0x17:
            func_80083C44(0xA, pos, 2, 0);
            break;
        case 0x0A:
            e = func_8008810C(5, pos, 0);
            func_80087A90(e, 0x1C);
            func_80087CB0(e, 0, 0x78, 0x78);
            func_800879F0(o[0x3F0], pos);
            func_800879F0(o[0x3F1], pos);
            break;
        case 0x14:
            func_800879F0(o[0x3F0], pos);
            func_800879F0(o[0x3F1], pos);
            if (!(*(s32 *)(D_800CDC9C + 0x60) & 3))
            {
                e = func_8008810C(8, pos, 0);
                func_80087A90(e, 0x10);
                func_80087CB0(e, 0, 0, 0x96);
            }
            break;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80091244);
#endif

void func_8009191C(void)
{
    D_800CD51C = -3;
    if (D_800CD51E >= -2)
    {
        D_800CD51E = -3;
    }
    D_800CD520 = 0;
    D_800CD522 = 0;
    D_800CD52C = 0;
    D_800CD530 = 0;
    D_800CD534 = 0;
    D_800CD538 = 0;
    D_800CD53C = 0;
    func_8008BB14();
    func_8008B460();
}

void func_8009197C(s32 a, u8 *o, s32 c, u8 *vec, s32 *e, s32 f)
{
    if (o)
    {
        if (*(s32 *)(o + 0x3F0) == 0)
        {
            *(s32 *)(o + 0x3F0) = func_8008810C(c, e, o);
            func_80087A90(*(s32 *)(o + 0x3F0), 3);
            func_80087CB0(*(s32 *)(o + 0x3F0), vec[0], vec[1], vec[2]);
            func_80087584(*(s32 *)(o + 0x3F0), 0);
        }
        else
        {
            if ((*(s32 *)(D_800CDC9C + 0x60) & 7) == 0)
            {
                func_80062E50(func_80062D60(a, D_800CD5D8, D_800CD554, 0), 3, vec[0], vec[1], vec[2]);
            }
            func_80087A90(*(s32 *)(o + 0x3F0), f + 3);
        }
    }
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and scheduling. */
extern u8 D_800C4303;
extern u8 D_800C43CA;
extern u8 D_800C43CB;

/* Per-frame update of the status display effects for a player. */
void func_80091A7C(u8 *p)
{
    s32 e[3];
    u8 col[4];
    s32 pos[3];
    VECTOR at;
    VECTOR v;
    s32 drawn;
    s32 bits;
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 x;
    u32 w;
    u8 *o;
    u8 *t;

    o = *(u8 **)(p + 0x360);
    drawn = 0;
    if (o == NULL)
    {
        return;
    }
    if (D_800CD52C != *(s32 *)(D_800CDC9C + 0x60))
    {
        if (D_800CD52C == *(s32 *)(D_800CDC9C + 0x60) - 1)
        {
            D_800CD51C = -2;
            if (D_800CD51E >= 0)
            {
                D_800CD51E = -1;
            }
            func_8008BB14();
            func_8008B460();
        }
        else
        {
            if (D_800CD51C < 0)
            {
                D_800CD51C++;
            }
            if (D_800CD51E < 0)
            {
                D_800CD51E++;
            }
        }
    }
    if (D_800CD432 == 4)
    {
        func_8008D12C();
    }
    if (D_800CD432 == 0 || D_800CD51C > 0)
    {
        if (o[0x3F3] != 0)
        {
            func_8008BB14();
        }
        if (o[0x3F0] == 0)
        {
            pos[0] = -10;
            pos[1] = 0xAA;
            pos[2] = 0x19;
            bits = 0;
            if (o[0x3F2] == 0)
            {
                bits = (func_8008810C(4, pos, o) & 0xFF) << 16;
            }
            if (o[0x3F1] == 0)
            {
                bits |= (func_8008810C(6, pos, o) & 0xFF) << 8;
            }
            w = *(u32 *)(o + 0x3F0);
            if (!(w & 0xFF))
            {
                bits |= func_8008810C(7, pos, o) & 0xFF;
            }
            *(u32 *)(o + 0x3F0) = w | bits;
            func_80087A90(o[0x3F0], 8);
            func_80087A90(o[0x3F1], 10);
            func_80087584(o[0x3F0], 0);
            func_80087584(o[0x3F1], 0);
            func_80087584(o[0x3F2], 0);
            drawn = 1;
            if (o[0x3F0] == 0)
            {
                return;
            }
        }
        if (D_800CD51C != 0 || drawn != 0)
        {
            func_80090448(*(s32 *)(o + 0x3F0));
        }
        return;
    }
    switch (D_800CD432)
    {
        case 3:
        case 6:
            if (D_800CD534 != 0 && D_800CD51E > 0)
            {
                e[0] = -20;
                e[1] = 0xFA;
                e[2] = 0;
                if (D_800CD432 == 6)
                {
                    col[0] = 0;
                    col[1] = 0;
                    col[2] = 0x96;
                }
                else
                {
                    col[0] = 0x64;
                    col[1] = 0x64;
                    col[2] = 0x64;
                }
                func_8009197C((s32)p, o, 6, col, e, D_800CD51E >> 2);
            }
            break;
        case 5:
            if (D_800CD51E > 0)
            {
                e[0] = -20;
                e[1] = 0x96;
                col[0] = 0x91;
                col[2] = 0x64;
                e[2] = 0;
                col[1] = 0;
                func_8009197C((s32)p, o, 4, col, e, D_800CD51E);
            }
            break;
        case 7:
            e[0] = -20;
            e[2] = 0;
            e[1] = 0x96;
            if (D_800CD51E < 0)
            {
                t = *(u8 **)(o + 0x28);
                if (t != NULL)
                {
                    x = ((s16)(D_800C43CA + D_800CD51E) << 12) / 30;
                    *(s16 *)(t + 0x258) = x;
                    *(s16 *)(t + 0x256) = x;
                    *(s16 *)(t + 0x254) = x;
                    *(s32 *)(t + 0x1FC) = D_800C43CB + D_800CD51E * 3;
                }
            }
            else if (D_800CD51E != 0)
            {
                e[1] = 0x96;
                col[0] = 0x91;
                col[1] = 0x78;
                e[0] = -20;
                e[2] = 0;
                col[2] = 0;
                func_8009197C((s32)p, o, 4, col, e, D_800CD51E);
            }
            break;
        case 2:
            if (o[0x3F3] == 0)
            {
                v.vx = 0;
                v.vz = 0;
                v.pad = 0;
                v.vy = D_800C4303;
                at = v;
                id = func_8008810C(0xE, (s32 *)&at, o);
                *(u32 *)(o + 0x3F0) |= id << 24;
                func_80087584(id, 0);
                func_80087A90(id, 0x32);
                if (!(D_800CDE80 & 0x20))
                {
                    func_800877C4(1, id);
                }
            }
            if (D_800CD51E == -2)
            {
                if (D_800CDE80 & 0x20)
                {
                    func_800877C4(0, o[0x3F3]);
                }
                if (D_800CD434 != 2)
                {
                    a = D_800CD434 != 0 ? 0x9D : 0xB7;
                }
                else
                {
                    a = 0x6C;
                }
                if (D_800CD434 != 2)
                {
                    b = D_800CD434 != 0 ? 0xB7 : 0x6C;
                }
                else
                {
                    b = 0x9E;
                }
                c = 0x6C;
                if (D_800CD434 == 2)
                {
                    c = 0x9E;
                }
                func_80087CB0(o[0x3F3], a, b, c);
                return;
            }
            func_800877C4(1, o[0x3F3]);
            break;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80091A7C);
#endif

void func_80091FF4(s32 a, s16 b)
{
    func_8008BAC8(a, b);
}

void func_80092018(s32 arg)
{
    u8 *e;
    u8 *best = 0;
    u8 *second = 0;
    s32 r;
    s32 k;
    s32 c;
    s32 f;

    for (e = *(u8 **)(D_800CDC9C + 0x48); e != 0; e = *(u8 **)(e + 0x1C))
    {
        if (*(s16 *)(e + 0x3E4) <= 0 || *(s16 *)(e + 0x47E) == 0 || *(s32 *)(e + 0x24) != 0 ||
            (*(s32 *)(e + 0x110) & 0x4802) == 0 || (*(s32 *)(e + 0xC8) & 0x20082) != 0)
        {
            continue;
        }
        if (best == 0 || *(s32 *)(e + 0x198) < *(s32 *)(best + 0x198))
        {
            second = best;
            best = e;
        }
        else if (second == 0 || *(s32 *)(e + 0x198) < *(s32 *)(second + 0x198))
        {
            second = e;
        }
    }
    for (e = *(u8 **)(D_800CDC9C + 0x48); e != 0; e = *(u8 **)(e + 0x1C))
    {
        f = *(s32 *)(e + 0x110);
        if (f == 0x80)
        {
            continue;
        }
        c = *(s32 *)(e + 0xC8);
        k = c & 0x4000;
        if (k == 0)
        {
            if (*(s16 *)(e + 0x3E4) <= 0 || *(s32 *)(e + 0x24) != 0 || (f & 0x4802) == 0 || (c & 0x20080) != 0)
            {
                continue;
            }
        }
        if ((c & 0x4002) != 0 || *(s32 *)(e + 0x64) == 0)
        {
            if (k != 0 || (*(s16 *)(e + 0x3E4) -= 0x5DC) <= 0)
            {
                func_8006371C(e, 2, arg);
            }
            else
            {
                func_8006371C(e, 5, arg);
            }
        }
        else
        {
            r = func_80062D60((s32)e, D_800CD5F4, D_800CD554, 0);
            if (r != 0)
            {
                if (e == best || (e == second && func_8008B548(0x1E) != 0))
                {
                    func_80062E50(r, 4, arg, 1, 1, *(s16 *)(e + 0x47E));
                }
                else
                {
                    func_80062E50(r, 4, arg, 1, 0, *(s16 *)(e + 0x47E));
                }
            }
        }
    }
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and branch layout (the switch is a jump table in
 * both). */
extern s32 D_800CD5FC[];
extern s32 D_800CD604[];
extern s32 func_80080D58(s32 kind, s32 id, u8 *who, s32 d);
extern void func_80062540(s32 a, s32 b, s32 c, s32 *d, s32 e);

/* Explosion and impact effects when an object is destroyed. */
void func_80092290(u8 *o)
{
    s32 rep[5];
    u32 w;
    s32 type;
    s32 snd;
    s32 shift;
    s32 kind;
    s32 r;
    s32 e;
    s32 a;
    s32 b;
    u8 *f;
    s32 *pos;

    w = *(u32 *)(o + 0x3AC);
    type = w & 0xFF;
    snd = *(s16 *)(D_800C42BA + type * 40);
    shift = 0;
    if (snd != 0x100 && D_800CCD08 == 0)
    {
        func_80078204(o, func_8007798C(), snd);
    }
    if (*(s32 *)(o + 0x11C) != 0)
    {
        f = func_800589CC(o, 2);
        kind = *(s16 *)(f + 0xE) >> 10;
        if (kind != 0 && !(*(u16 *)(f + 0xE) & 0x100))
        {
            r = func_80080D58(kind, *(u8 *)(f + 0x16), *(u8 **)(o + 0x14C), 0);
            if (r != 0)
            {
                rep[0] = *(u16 *)(f + 0x16) >> 8;
                rep[1] = *(s32 *)(o + 0x1F4);
                rep[2] = *(s32 *)(o + 0x1F8);
                rep[4] = (s32)o;
                rep[3] = *(s32 *)(o + 0x1FC);
                func_80062540(r, (s32)o, 1, rep, 5);
            }
        }
    }
    pos = (s32 *)(o + 0x1F4);
    switch (type)
    {
        case 9:
            if (*(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x1F8) < *(s32 *)(*(u8 **)(D_800CDC9C + 0x58) + 0x27C))
            {
                func_80083C44(1, pos, 0x10, 0);
            }
            else
            {
                func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD574, D_800CD554, 0);
                func_80083C44(0, pos, 0x10, 0);
            }
            break;
        case 10:
        case 15:
        case 18:
        case 19:
            e = func_8008810C(0xA, pos, 0);
            if (e != 0)
            {
                func_80087CB0(e, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
                func_80087A90(e, 0x50);
            }
        case 11:
        case 20:
        case 21:
            func_80083C44((rand() & 1) ? 0xB : 1, pos, 0x10, 0);
            e = func_8008810C(5, pos, 0);
            if (e != 0)
            {
                func_80087A90(e, 0x5A);
                func_80087CB0(e, w >> 25, (w >> 17) & 0x7F, (w >> 9) & 0x7F);
            }
            break;
        case 1:
            a = ((s32)w >> 16) & 0xFF;
            b = ((s32)w >> 8) & 0xFF;
            func_80083C44((rand() & 1) ? 0xB : 1, pos, (a + b + 1) * 8, 0);
            e = func_8008810C(5, pos, 0);
            func_80087CB0(e, w >> 24, a, b);
            func_80087A90(e, 0x11);
            func_8008B8EC(5, pos, 1, 0x5A, b, a);
            break;
        case 14:
            shift = 1;
        case 4:
        case 13:
        case 27:
            func_80087A90(func_8008810C(1, pos, 0), 0x50 >> shift);
            break;
        case 7:
            func_80092018((s32)o);
            e = func_8008810C(0x11, pos, 0);
            func_80087A90(e, 0x64);
            func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD5FC, D_800CD5AC, 0), 1, 0x1E);
            if (e != 0)
            {
                func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD604, D_800CD5AC, 0), 1, e);
            }
            func_80062E50(func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD5D0, D_800CD554, 0), 3, 0xC8, 0xC8, 0xC8);
            break;
        case 3:
            func_80083C44(5, pos, 8, 0);
            break;
        case 6:
        case 28:
            func_80083C44(0x10, pos, 8, 0);
            break;
        case 8:
            func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD5A4, D_800CD5AC, 0), 3, (s16) * (s32 *)(o + 0x1F4),
                          *(s32 *)(o + 0x1F8), *(s32 *)(o + 0x1FC));
            break;
        case 16:
        case 17:
            func_80083C44(5, pos, 0x10, 0);
            func_80083C44(9, pos, 8, 0);
            break;
        case 2:
            func_8008B8EC(5, pos, 1, 0x5A, ((s32)w >> 8) & 0xFF, ((s32)w >> 16) & 0xFF);
            func_80083C44((rand() & 1) ? 0xB : 1, pos, 4, 0);
            break;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/effects", func_80092290);
#endif

void func_800927A0(void)
{
    func_8008B6E4(2, 0, 1);
    func_80062E50(func_80062D60((s32)D_800CDC9C, D_800CD60C, D_800CD5AC, 0), 1, 0x29A);
}

void func_800927F8(s32 *px, s32 *py, s32 sx, s32 sy, s32 *obj, u8 *cam)
{
    s32 t;

    *px = ((obj[2] * sx) >> 12) + obj[3];
    *py = ((obj[4] * sy) >> 12) + obj[5];
    if (obj[6] & 1)
    {
        t = *px;
        *px = *py;
        *py = t;
    }
    *px -= (*(s32 **)(cam + 0x20))[3];
    *px /= (*(s32 **)(cam + 0x20))[6];
    *py -= (*(s32 **)(cam + 0x20))[5];
    *py /= (*(s32 **)(cam + 0x20))[8];
}

/* Initialised data (.data) of this file. */
extern char X_80035764[];
extern char X_80035770[];
extern char X_8003577C[];
extern char X_80035788[];
extern char X_80035794[];
extern char X_800357A0[];
extern char X_800CD288[];
extern char X_800CD290[];
extern char X_800CD298[];
extern char X_800CD2A0[];
extern char X_800CD2A8[];
extern char X_800CD2B0[];
extern char X_800CD2B8[];
extern char X_800CD2C0[];
extern char X_800CD2C8[];
extern char X_800CD2D0[];
extern char X_800CD2D8[];
extern char X_800CD304[];
extern char X_800CD30C[];
extern char X_800CD314[];
extern char X_800CD31C[];
extern char X_800CD324[];
extern char X_800CD32C[];
extern char X_800CD334[];
extern char X_800CD33C[];
extern char X_800CD344[];
extern char X_800CD34C[];
extern char X_800CD354[];
extern char X_800CD35C[];
extern char X_800CD364[];
extern char X_800CD36C[];
extern char X_800CD374[];
extern char X_800CD37C[];
extern char X_800CD384[];
extern char X_800CD388[];
extern char X_800CD390[];
extern char X_800CD398[];
extern char X_800CD39C[];
extern char X_800CD3A4[];
extern char X_800CD3AC[];
extern char X_800CD3B4[];
extern char X_800CD3BC[];
extern char X_800CD3C4[];
extern char X_800CD3CC[];
extern char X_800CD3D4[];

typedef struct
{
    u8 m0[10];
    u16 m1[1];
    u8 m2[4];
} T_D_800C42B0;

EmitDef D_800C3C50[29] = {
    {0x78, 0, 0xA, 3, 0xA, 0x32, 0, 1, 0, 0x80, 0x80, 0x80, 0x32, 3, -10, 0, {0, 0, 2, 0}, 425, X_800CD2D8},
    {0xA, 0xF, 0x14, 0x14, 0x1E, 0x1E, 0, 0, 0, 0x96, 0x96, 0x96, 0x50, 3, 1, 0, {2, 2, 0x19, 0}, 513, X_80035764},
    {0x14, 0, 0x3C, 0x46, 0x96, 0x1E, 0, 2, 2, 0x96, 0x1E, 0x32, 0x32, 4, 10, 0, {2, 2, 0xA, 0}, 1, X_800CD2D0},
    {0x14, 0, 0x50, 0x50, 0x96, 0x1E, 0, 0xA, 0xA, 0x28, 0x96, 0x5A, 0x32, 4, 10, 0, {2, 2, 0xA, 0}, 1, X_800CD2D0},
    {0x28, 0, 0x32, 0x96, 0xC8, 0x1E, 0, 0x64, 0x64, 0x28, 0x96, 0x5A, 0x32, 4, 10, 0, {2, 2, 0xD, 0}, 33, X_800CD2D0},
    {0x14, 0xC, 0xA, 0x14, 0x1E, 0x50, 0, 0, 0, 0x80, 0x80, 0x80, 0x50, 0, -6, 0, {2, 2, 9, 0}, 97, X_80035764},
    {0x23, 0, 0x3C, 0x78, 0x96, 0xC8, 0xC8, 0xF, 0xF, 0x64, 0x64, 0x64, 0x32, 0, 10, 0, {0, 0, 0xA, 0}, 7, X_800CD2C8},
    {0x23, 0, 0x3C, 0x78, 0x96, 0x64, 0x64, 0xA, 0xA, 0x64, 0x64, 0x64, 0x32, 0, 10, 0, {0, 0, 0xA, 0}, 7, X_800CD2C8},
    {0x23, 0, 0x3C, 0x78, 0x96, 0x32, 0x32, 5, 5, 0x1E, 0x14, 0xA, 0x4B, 0, 10, 0, {0, 0, 0xA, 0}, 6, X_800CD2C8},
    {0x1E, 0, 6, 0, 0x19, 0x5A, 0, 0, 0xA, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, {2, 2, 5, 0}, 681, X_800CD2D0},
    {0xA, 0, 6, 0, 0xA, 0x41, 0, 0, 2, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, {2, 2, 0x14, 0}, 41, X_800CD2D0},
    {0x14, 0, 1, 1, 4, 0x37, 0, 0x32, 0x1E, 0x82, 0x69, 0x45, 0x19, 4, -1, 0, {2, 2, 0xA, 0}, 169, X_800CD2D0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x50, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2C0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x50, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2B8},
    {0x14, 0, 5, 5, 0x96, 0x3C, 0, 0x32, 0x32, 0xC8, 0xC8, 0xC8, 0x1E, 0, 10, 0, {2, 2, 0x19, 0}, 33, X_80035764},
    {0x14, 0, 0xA, 0x32, 0x46, 0xF, 0, 2, 2, 0x14, 0x78, 0x14, 0x32, 4, 5, 0, {2, 2, 0xA, 0}, 1025, X_800CD2D0},
    {0xD, 0, 0x19, 0x2D, 0x32, 0x78, 0, 0x32, 0x32, 0, 0x3C, 0xB4, 0x1E, 0, 8, 0, {2, 2, 0xA, 0}, 33, X_80035764},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2B0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2A8},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x6E, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD2A0},
    {0xA, 0, 0x14, 0x14, 0x96, 0x28, 0, 0xA, 0xA, 0x14, 0x64, 0x50, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 33, X_800CD2D0},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD298},
    {0x23, 0, 0x3C, 0x8C, 0x96, 0x6E, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, {2, 2, 0xA, 0}, 5, X_800CD290},
    {0x14, 0, 0x19, 0x3C, 0x96, 0x3C, 0, 0x32, 0, 0x20, 0x40, 0x58, 0xF, 4, 10, 0, {2, 2, 3, 0}, 2593, X_80035764},
    {0x14, 0, 0xA, 0x1E, 0x96, 0x1E, 0, 8, 8, 0x20, 0x40, 0x58, 0xF, 4, 5, 0, {2, 2, 5, 0}, 1569, X_80035764},
    {0xE, 0, 3, 0xF, 0x82, 0x3C, 0, 0x3C, 0, 0x20, 0x40, 0x58, 0xF, 4, 3, 0, {2, 2, 6, 0}, 2593, X_80035764},
    {0x28, 0, 0x14, 0, 4, 0x32, 0, 0x8C, 0xA, 0x14, 0x80, 0x4E, 0x32, 3, -2, 0, {0, 0, 4, 0}, 169, X_800CD2D8},
    {0x1E, 0, 6, 0, 0x19, 0x5A, 0, 0x8C, 0xA, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, {2, 2, 5, 0}, 681, X_800CD2D0},
    {0x78,
     0,
     0x50,
     0x13,
     0x14,
     0x64,
     0x32,
     0x14,
     0x14,
     0x80,
     0x80,
     0x80,
     0x19,
     5,
     2,
     3,
     {2, 2, 2, 0},
     1153,
     X_800CD288},
};

FxDef D_800C3F7C[40] = {
    {2, 2, 5, 5, {12, 0}, (s32)X_800CD3D4, 537},
    {4, 4, 5, 5, {0, 1}, (s32)X_800CD3CC, 537},
    {2, 2, 5, 5, {0, 262145}, (s32)X_800357A0, 1},
    {0, 0, 5, 5, {43646978, 131072}, (s32)X_800CD3C4, 1281},
    {0, 0, 5, 5, {0, 131072}, (s32)X_800CD3C4, 1025},
    {0, 0, 5, 5, {393235, 131072}, (s32)X_800CD3C4, 3089},
    {4, 2, 5, 5, {327695, -131072}, (s32)X_800CD3BC, 97},
    {0, 0, 5, 5, {655367, 262145}, (s32)X_80035794, 97},
    {4, 2, 5, 5, {983048, -131070}, (s32)X_800CD3BC, 2129},
    {0, 0, 5, 5, {983048, 262144}, (s32)X_80035794, 2129},
    {4, 2, 5, 5, {983048, 2}, (s32)X_800CD3B4, 2073},
    {2, 2, 5, 5, {43646982, 327681}, (s32)X_80035788, 3073},
    {4, 2, 5, 5, {0, 2}, (s32)X_800CD3AC, 531},
    {4, 2, 5, 5, {1310726, 1}, (s32)X_800CD3A4, 2073},
    {0, 0, 5, 5, {0, 524289}, (s32)X_800CD39C, 65},
    {1, 4, 5, 5, {0, 0}, (s32)X_800CD398, 1},
    {4, 2, 5, 5, {43646982, 2}, (s32)X_800CD390, 2579},
    {0, 0, 5, 5, {43646983, 0}, (s32)X_800CD388, 2051},
    {2, 2, 5, 0xA, {0, 0}, (s32)X_800CD384, 5},
    {4, 2, 5, 5, {0, 0}, (s32)X_800CD37C, 533},
    {4, 2, 5, 0x19, {0, 0}, (s32)X_800CD374, 5},
    {2, 2, 5, 5, {0, 0}, (s32)X_800CD36C, 5},
    {0, 0, 5, 5, {0, 262145}, (s32)X_8003577C, 65},
    {4, 2, 5, 8, {0, 2}, (s32)X_800CD364, 531},
    {4, 2, 5, 5, {0, 0}, (s32)X_800CD35C, 3},
    {4, 2, 5, 5, {0, 0}, (s32)X_800CD354, 537},
    {4, 2, 5, 5, {0, 2}, (s32)X_800CD34C, 531},
    {0, 0, 0xA, 5, {327705, 131072}, (s32)X_800CD3C4, 2065},
    {4, 4, 5, 5, {0, 1}, (s32)X_80035770, 537},
    {2, 2, 5, 5, {0, 524289}, (s32)X_80035788, 1025},
    {0, 0, 5, 5, {43646977, -1179648}, (s32)X_800CD344, 65},
    {0, 0, 5, 5, {43646977, 917504}, (s32)X_800CD344, 65},
    {0, 0, 5, 5, {0, 0}, (s32)X_800CD33C, 1},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD334, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD32C, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD324, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD31C, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD314, 65},
    {2, 2, 5, 5, {0, 131072}, (s32)X_800CD30C, 65},
    {0, 0, 5, 5, {0, 0}, (s32)X_800CD304, 4096},
};

#ifdef PLATFORM_PC
/* The effect type records (D_800C42AC on, 0x28 bytes each) run on from these
 * two tables into effects_data.c's D_800C42C0, as the PS1 .data does. MSVC
 * would order (and place) the three apart; grouped sections .data$fx1..3 are
 * merged in name order, so they stay one block. */
#pragma data_seg(".data$fx1")
__declspec(align(8)) /* D_800C42F4, an object of 64 bytes or more, is 8-aligned 0x58 on */
#endif
u8 D_800C429C[20] = {0xFF, 0, 0, 0, 0xE6, 0xE6, 0, 0, 0x64, 0x64, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 0};
#ifdef PLATFORM_PC
#pragma data_seg(".data$fx2")
#endif
T_D_800C42B0 D_800C42B0 = {
    {0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01}, {0x0100}, {0x00, 0x01, 0x00, 0x01}};
#ifdef PLATFORM_PC
#pragma data_seg()
#endif
