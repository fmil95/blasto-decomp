/*
 * effects.c: visual effects and particles with their script commands.
 */

#include "include_asm.h"
#include "effects.h"

s32 func_80081E8C(void)
{
    func_80081D58(*(s32 *)(D_800CDC64 + 0x5C), ARG(0), ARG(1), ARG(2), ARG(3));
    return 2;
}

s32 func_80081EDC(void)
{
    u8 *n;
    s32 x;
    s32 d;
    u8 col[4];

    for (n = *(u8 **)(D_800CDC64 + 0x5C); n; n = *(u8 **)n)
    {
        x = ARG(0);
        if (n[0x46] < x - 8)
        {
            continue;
        }
        if (x < n[0x46])
        {
            continue;
        }
        d = x - n[0x46];
        col[0] = ARG(1) >> d;
        col[1] = ARG(2) >> d;
        col[2] = ARG(3) >> d;
        if (n[0x47] == 1)
        {
            col[3] = (*(u8 **)(n + 0x48))[0x23];
            *(s32 *)(*(u8 **)(n + 0x48) + 0x20) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x24) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x28) = *(s32 *)col;
        }
        if (n[0x47] == 3)
        {
            col[3] = (*(u8 **)(n + 0x48))[0x23];
            *(s32 *)(*(u8 **)(n + 0x48) + 0x20) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x24) = *(s32 *)col;
            *(s32 *)(*(u8 **)(n + 0x48) + 0x28) = *(s32 *)col;
        }
    }
    return 2;
}

s32 func_8008200C(void)
{
    Rgb4 c;
    u8 *n;

    c = D_800CD238;
    script->result = 0;
    for (n = *(u8 **)(D_800CDC64 + 0x5C); n; n = *(u8 **)n)
    {
        if (n[0x46] == ARG(0))
        {
            if (n[0x47] == 1)
            {
                c = *(Rgb4 *)(*(u8 **)(n + 0x48) + 0x20);
            }
            if (n[0x47] == 3)
            {
                c = *(Rgb4 *)(*(u8 **)(n + 0x48) + 0x20);
            }
            if (n[0x47] != 0x14)
            {
                script->result = -1;
                break;
            }
        }
    }
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = c.r;
    }
    else
    {
        *(s32 *)ARGS[1].ptr = c.r;
    }
    if (ARGS[2].type == 2)
    {
        *(s16 *)ARGS[2].ptr = c.g;
    }
    else
    {
        *(s32 *)ARGS[2].ptr = c.g;
    }
    if (ARGS[3].type == 2)
    {
        *(s16 *)ARGS[3].ptr = c.b;
    }
    else
    {
        *(s32 *)ARGS[3].ptr = c.b;
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800821B0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800824A4);

s32 func_80082698(void)
{
    u8 *n;
    s32 f;

    for (n = *(u8 **)(D_800CDC64 + 0x5C); n; n = *(u8 **)n)
    {
        if (n[0x46] == ARG(0))
        {
            if (ARG(1))
            {
                f = *(u16 *)(*(u8 **)(n + 0x48) + 0xE);
                *(u16 *)(*(u8 **)(n + 0x48) + 0xE) = f & ~0x100;
            }
            else
            {
                *(u16 *)(*(u8 **)(n + 0x48) + 0xE) |= 0x100;
            }
        }
    }
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80082728);

s32 func_80082A08(void)
{
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80082A10);

s32 func_80082BCC(void)
{
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80082BD4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80082EC0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80083030);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800833A8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008361C);

s32 func_800836EC(void)
{
    script->result = 0x3D090;
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80083700);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80083758);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800837D0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80083890);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80083C44);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80084424);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800844A0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800844E4);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80084794);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80085534);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80085774);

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
                func_8009BC28(0x1F80002C, D_800CDEA4, 4);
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80085CE4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80085E34);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008649C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80086AAC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80086B9C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80086C34);

void func_80086C54(u8 *p, s32 a, s32 b)
{
    p[0x14] = p[0xC] + a - 1;
    p[0x1D] = p[0xD] + b - 1;
    p[0x15] = p[0xD];
    p[0x1C] = p[0xC];
    p[0x24] = p[0x14];
    p[0x25] = p[0x1D];
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80086C98);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80086D5C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80086E20);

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
    return RotTransPers(&p, sxy, &pz, &flag) >> 1;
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80087508);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800875E0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800876B8);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800879F0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80087B64);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80087D14);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80087E74);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008810C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800883E4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80088430);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_800884C8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80088B58);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80089ACC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008A014);

s32 func_8008A0D0(s32 a)
{
    if (a)
    {
        func_80088430();
    }
    return 1;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008A0F4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008A138);

s32 func_8008A268(void)
{
    script->result = func_8008A014((s32 *)0x1F80000C);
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008A2D0);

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
    p->x0 = 0;
    p->x1 = 0x200;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0xF0;
    p->x3 = 0x200;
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008A908);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008AEC0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B0C4);

s32 func_8008B27C(void)
{
    func_8008B0C4(ARG(0), ARG(1));
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B2AC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B324);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B4BC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B4F8);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B548);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B584);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B684);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008B7A4);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008BA34);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008BB7C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008BECC);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008C1D0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008C864);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008CDB0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008D12C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008D1FC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008D3B4);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008D53C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008DC60);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008DED0);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008E160);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8008FB78);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80090448);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80090A3C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80090C8C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80091244);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_8009191C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80091A7C);

void func_80091FF4(s32 a, s16 b)
{
    func_8008BAC8(a, b);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80092018);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/effects", func_80092290);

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
