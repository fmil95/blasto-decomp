/*
 * math.c: vector, matrix and trigonometry helpers built on libgte.
 */

#include "math.h"
#include <inline_c.h>
#include "../engine/script.h"
#include "texture.h"

#define ABS(x) ((x) >= 0 ? (x) : -(x))

/* Camera direction, cached per frame by func_8005B654. */
s32 D_80083B90;
s32 D_80083B94;
s32 D_80083B98;

/* Angle (in degrees, 0..359) of a world position around the camera. */
s32 func_8005B4EC(s32 x, s32 y, s32 z)
{
    SVECTOR v;
    VECTOR out;
    MATRIX m;
    long flag;
    s32 ax;
    s32 d;
    s32 a;

    v.vx = x - CAM(0);
    v.vy = y - CAM(1);
    v.vz = z - CAM(2);
    m.t[0] = m.t[1] = m.t[2] = 0;
    PushMatrix();
    SetRotMatrix(&D_801BB590);
    SetTransMatrix(&m);
    RotTrans(&v, &out, &flag);
    PopMatrix();
    d = ABS(out.vx) + ABS(out.vz);
    if (d == 0)
    {
        return 0;
    }
    a = out.vx * 90 / d;
    if (a < 0)
    {
        if (out.vz < 0)
        {
            a = 180 - a;
        }
        else
        {
            a += 360;
        }
    }
    else if (out.vz < 0)
    {
        a = 180 - a;
    }
    return a;
}

s32 func_8005B618(void)
{
    script->result = func_8005B4EC(ARG(0), ARG(1), ARG(2));
    return 2;
}

/* The camera's forward direction on the xz plane (cached per frame). */
void func_8005B654(s32 *x, s32 *z)
{
    SVECTOR v;
    MATRIX m;
    VECTOR out;
    long flag;

    if (D_80083B98 == D_80083C04->frame)
    {
        *x = D_80083B90;
    }
    else
    {
        D_80083B98 = D_80083C04->frame;
        PushMatrix();
        v.vx = v.vz = 0;
        v.vy = CAM_YAW;
        RotMatrix(&v, &m);
        m.t[0] = m.t[1] = m.t[2] = 0;
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        v.vx = 0x1000;
        v.vy = 0;
        RotTrans(&v, &out, &flag);
        PopMatrix();
        D_80083B90 = out.vx;
        D_80083B94 = out.vz;
        *x = out.vx;
    }
    *z = D_80083B94;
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

s32 func_8005B744(SVECTOR *v, s16 nearest)
{
    return ProjectTriZ(v, nearest);
}

/* Projects the fourth vertex of a quad. */
void func_8005B7DC(SVECTOR *v)
{
    gte_ldv0(&v[3]);
    gte_rtps();
}

/* Sets the texture coordinates of a quad to a w x h rectangle at (u0, v0). */
void func_8005B7FC(POLY_FT4 *p, s32 w, s32 h)
{
    p->u1 = p->u0 + w - 1;
    p->v2 = p->v0 + h - 1;
    p->v1 = p->v0;
    p->u2 = p->u0;
    p->u3 = p->u1;
    p->v3 = p->v2;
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

/* Projects a textured quad; returns its nearest z, or its third z. */
s32 func_8005B840(POLY_FT4 *p, SVECTOR *v, s16 nearest)
{
    s32 z;

    z = ProjectQuadZ(v, nearest);
    gte_stsxy3_ft4(p);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&p->x3);
    return z;
}

/* Projects a gouraud quad; returns its nearest z, or its third z. */
s32 func_8005B904(POLY_G4 *p, SVECTOR *v, s16 nearest)
{
    s32 z;

    z = ProjectQuadZ(v, nearest);
    gte_stsxy3_g4(p);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&p->x3);
    return z;
}

/* Projects a triangle; returns its nearest z, or its third z. */
s32 func_8005B9C8(POLY_FT3 *p, SVECTOR *v, s16 nearest)
{
    s32 z;

    z = ProjectTriZ(v, nearest);
    gte_stsxy3_ft3(p);
    return z;
}

/* Squared length of a vector. */
s32 func_8005BA6C(VECTOR *v)
{
    return v->vx * v->vx + v->vy * v->vy + v->vz * v->vz;
}

/* Length of a vector. */
s32 func_8005BAA8(VECTOR *v)
{
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s32 func_8005BAFC(void)
{
    VECTOR v;

    v.vx = ARG(0);
    v.vy = ARG(1);
    v.vz = ARG(2);
    script->result = func_8005BAA8(&v);
    return 2;
}

/* Normalises a vector to length 0x1000 into out; returns its length. */
s32 func_8005BB44(VECTOR *v, VECTOR *out)
{
    s32 len;
    s32 s;

    len = func_8005BAA8(v);
    if (len == 0)
    {
        return 0;
    }
    s = 0x1000 / len;
    out->vx = v->vx * s;
    out->vy = v->vy * s;
    out->vz = v->vz * s;
    return len;
}

/* Scales a vector to the given length; returns its old length. */
s32 func_8005BBF8(VECTOR *v, s32 len)
{
    s32 l;
    s32 s;

    l = func_8005BAA8(v);
    if (l == 0)
    {
        return 0;
    }
    s = (len << 12) / l;
    v->vx = v->vx * s;
    v->vy = v->vy * s;
    v->vz = v->vz * s;
    v->vx >>= 12;
    v->vy >>= 12;
    v->vz >>= 12;
    return l;
}

/* out = b - a */
void func_8005BCD0(VECTOR *a, VECTOR *b, VECTOR *out)
{
    out->vx = b->vx - a->vx;
    out->vy = b->vy - a->vy;
    out->vz = b->vz - a->vz;
}

/* Vector from a to b, scaled to the given length. */
s32 func_8005BD10(VECTOR *a, VECTOR *b, VECTOR *out, s32 len)
{
    func_8005BCD0(a, b, out);
    return func_8005BBF8(out, len);
}

/* Projects a world position (plus an optional offset) to the screen; returns z / 2. */
s32 func_8005BD50(s32 *pos, SVECTOR *ofs, s32 *sxy)
{
    MATRIX m;
    SVECTOR v;
    long flag;
    long p;

    SetTransMatrix(&D_801BB590);
    v.vx = pos[0] + (ofs ? ofs->vx : 0) - CAM(0);
    v.vy = pos[1] + (ofs ? ofs->vy : 0) - CAM(1);
    v.vz = pos[2] + (ofs ? ofs->vz : 0) - CAM(2);
    RotTrans(&v, (VECTOR *)m.t, &flag);
    SetTransMatrix(&m);
    return RotTransPers(&v, (long *)sxy, &p, &flag) >> 1;
}

s32 func_8005BE6C(void)
{
    script->result = rsin(ARG(0) & 0xFFF);
    return 2;
}

s32 func_8005BE98(void)
{
    script->result = rsin(ARG(0) & 0xFFF) - 0x800;
    return 2;
}

s32 func_8005BEC8(void)
{
    u8 *o = (u8 *)D_80083BF8;

    *(s16 *)(o + 0x22E) = ratan2(*(s32 *)(o + 0x214), *(s32 *)(o + 0x21C));
    return 2;
}

/* Squared distance between the argument position and the current object. */
s32 func_8005BF08(void)
{
    u8 *o = (u8 *)D_80083C04->unk54;
    s32 dx = ARG(0) - *(s32 *)(o + 0x1F4);
    s32 dy = ARG(1) - *(s32 *)(o + 0x1F8);
    s32 dz = ARG(2) - *(s32 *)(o + 0x1FC);

    script->result = dx * dx + dy * dy + dz * dz;
    return 2;
}

/* Scales the vector in the first three arguments to the length in the fourth. */
s32 func_8005BF80(void)
{
    VECTOR v;

    v.vx = ARG(0);
    v.vy = ARG(1);
    v.vz = ARG(2);
    script->result = func_8005BBF8(&v, ARG(3));
    if (ARGS[0].type == 2)
    {
        *(s16 *)ARGS[0].ptr = v.vx;
    }
    else
    {
        *(s32 *)ARGS[0].ptr = v.vx;
    }
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = v.vy;
    }
    else
    {
        *(s32 *)ARGS[1].ptr = v.vy;
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = v.vz;
    }
    else
    {
        *(s32 *)ARGS[2].ptr = v.vz;
    }
    return 2;
}

s32 func_8005C084(void)
{
    script->result = csqrt(ARG(0));
    return 2;
}

/* Builds the cosine table. */
void func_8005C0B0(void)
{
    s32 i;

    for (i = 0; i < 0x100; i++)
    {
        D_801BC5C8[i] = rcos(i * 16 & 0xFF0) >> 5;
    }
}

u8 func_8005C100(s16 a)
{
    if (a <= 0)
    {
        return -a >> 2;
    }
    return a >> 2;
}
