/*
 * geometry.c: vectors, angles and collision geometry.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "geometry.h"
#ifdef PLATFORM_PC
#include "aim.h"
#endif

const VECTOR D_8003504C = {0, 0, 0, 0};
const char D_8003505C[] = "ERROR : getanglexy not enough params";

s32 func_8005D930(void)
{
    u32 i = ARG(0);
    u8 *t;

    if (i < 0x200)
    {
        if (i != 0)
        {
            t = *(u8 **)(D_800CDC64 + 0x38);
            if (t != NULL)
            {
                (*(u8 **)(t + 0x50))[i] = 0;
            }
        }
    }
    else
    {
        func_8009B3A0();
    }
    return 2;
}

s32 func_8005D998(void)
{
    u32 i = ARG(0);
    u8 *t;

    if (i < 0x200)
    {
        if (i != 0)
        {
            t = *(u8 **)(D_800CDC64 + 0x50);
            if (t != NULL)
            {
                (*(u8 **)(t + 0x50))[i] = 0;
            }
        }
    }
    else
    {
        func_8009B3A0();
    }
    return 2;
}

s32 func_8005DA00(void)
{
    func_8005DA28(D_800CDC64 - 0x10);
    return 2;
}

void func_8005DA28(u8 *a)
{
    ShapeDef *s = D_800C1CE8;

    *(s16 *)(a + 0x204) = s[*(s32 *)(a + 0x2C8)].unk0;
    *(s16 *)(a + 0x206) = s[*(s32 *)(a + 0x2C8)].unk2;
    *(s16 *)(a + 0x208) = s[*(s32 *)(a + 0x2C8)].unk4;
    *(s16 *)(a + 0x20A) = ((*(s16 *)(a + 0x206) - *(s16 *)(a + 0x20E)) * 2906) / 4096;
    *(s32 *)(a + 0x158) = (&D_800C1CE8[*(s32 *)(a + 0x2C8)].pos)->x;
    *(s32 *)(a + 0x15C) = (&D_800C1CE8[*(s32 *)(a + 0x2C8)].pos)->y;
    *(s32 *)(a + 0x160) = (&D_800C1CE8[*(s32 *)(a + 0x2C8)].pos)->z;
    *(s16 *)(a + 0x154) = D_800C1CE8[*(s32 *)(a + 0x2C8)].unk21;
    *(s16 *)(a + 0x3E4) = D_800C1CE8[*(s32 *)(a + 0x2C8)].unk14;
#ifdef PLATFORM_PC
    *(s16 *)(a + 0x3E4) = pc_enemy_health(a, *(s16 *)(a + 0x3E4));
#endif
    *(s16 *)(a + 0x3E6) = D_800C1CE8[*(s32 *)(a + 0x2C8)].unk16;
}

s32 func_8005DBEC(void)
{
    s32 i = 1;

    do
    {
        ((u8 *)SCRATCH0 + i)[0xA8] = (D_800CDC64 + i)[0x98];
    } while (i++ < 16);
    return 2;
}

s32 func_8005DC28(void)
{
    func_80062834((u8 **)((u8 *)script + 0x1C), F64(0x198), 0);
    func_80062834((u8 **)((u8 *)script + 0x1C), F64(0x19C), 0);
    func_80062834((u8 **)((u8 *)script + 0x1C), F64(0x1A0), 0);
    func_80062834((u8 **)((u8 *)script + 0x1C), F64(0x1A4), 0);
    return 2;
}

s32 func_8005DCA0(void)
{
    F64(0x1A4) = func_80062904((u8 **)((u8 *)script + 0x1C));
    F64(0x1A0) = func_80062904((u8 **)((u8 *)script + 0x1C));
    F64(0x19C) = func_80062904((u8 **)((u8 *)script + 0x1C));
    F64(0x198) = func_80062904((u8 **)((u8 *)script + 0x1C));
    return 2;
}

s32 func_8005DD0C(void)
{
    u8 *p = H54;
    s32 v = SCRATCH0;

    D_800CCD34 = v;
    *(s16 *)(p + 0x23E) = v;
    return 2;
}

s32 func_8005DD34(void)
{
    *(s32 *)(D_800CDC64 + 0x1A8) = SCRATCH0;
    return 2;
}

s32 func_8005DD54(void)
{
    *(s32 *)(D_800CDC64 + 0x1BC) = SCRATCH0;
    return 2;
}

s32 func_8005DD74(void)
{
    *(s32 *)(D_800CDC64 + 0x1D0) = SCRATCH0;
    return 2;
}

#define OUT_VEC(i, val)                                                                                                \
    do                                                                                                                 \
    {                                                                                                                  \
        if (ARGS[i].type == 2)                                                                                         \
        {                                                                                                              \
            *(s16 *)ARGS[i].ptr = (val);                                                                               \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            *(s32 *)ARGS[i].ptr = (val);                                                                               \
        }                                                                                                              \
    } while (0)

s32 func_8005DD94(void)
{
    MATRIX m;
    SVECTOR in;
    VECTOR out;
    VECTOR *p = &out;
    long flag;

    func_8004FD0C(D_800CDC64 - 0x10, &m, ARG(0));
    PushMatrix();
    SetTransMatrix(&m);
    SetRotMatrix(&m);
    in.vx = ARG(1);
    in.vy = ARG(2);
    in.vz = ARG(3);
    RotTrans(&in, p, &flag);
    PopMatrix();
    OUT_VEC(1, out.vx);
    OUT_VEC(2, p->vy);
    OUT_VEC(3, p->vz);
    return 2;
}
s32 func_8005DEE0(void)
{
    s32 r = ((ScriptFlagBits *)&script->flags)->b1;

    script->result = r;
    if (r != 0)
    {
        return 2;
    }
    return 1;
}

s32 func_8005DF08(void)
{
    F64(0x198) = F9C(0x54);
    return 2;
}

s32 func_8005DF2C(void)
{
    *(s32 *)(D_800CDC64 + 0x198) = SCRATCH0;
    return 2;
}

s32 func_8005DF4C(void)
{
    F64(0x198) = 0;
    F64(0x19C) = ARG(0);
    F64(0x1A0) = ARG(1);
    F64(0x1A4) = ARG(2);
    return 2;
}

s32 func_8005DF94(void)
{
    u8 *p = D_800CDC64;
    s32 mode = D_800CDEFC;

    *(s32 *)(p + 0x198) = 1;
    if (mode == 1)
    {
        F64(0x1A0) = ARG(0);
    }
    else
    {
        F64(0x19C) = ARG(0);
        F64(0x1A0) = ARG(1);
    }
    return 2;
}

s32 func_8005DFE8(void)
{
    F64(0x198) = 0;
    F64(0x19C) = F64(0xF0);
    F64(0x1A0) = F64(0xF4);
    F64(0x1A4) = F64(0xF8);
    return 2;
}

s32 func_8005E018(void)
{
    s32 saved;

    F64(0x198) = 0;
    saved = F64(0x1A8);
    func_80055978((D_800CDC64 + SCRATCH0)[0x98], D_800CDC64 + 0x19C, F64(0x38), D_800CDC64 - 0x10);
    F64(0x1A8) = saved;
    F64(0x1A0) = (0x1400 - func_80041C48(F64(0x1E4) - F64(0x19C), F64(0x1E8) - F64(0x1A0), F64(0x1E4))) & 0xFFF;
    return 2;
}

s32 func_8005E0B0(void)
{
    *(s32 *)(D_800CDC64 + 0x2D8) = SCRATCH0;
    return 2;
}

s32 func_8005E0D0(void)
{
    *(s32 *)(D_800CDC64 + 0x2DC) = SCRATCH0;
    return 2;
}

s32 func_8005E0F0(void)
{
    *(s32 *)(D_800CDC64 + 0x2F0) = SCRATCH0;
    return 2;
}

s32 func_8005E110(void)
{
    *(s32 *)(D_800CDC64 + 0x2F4) = SCRATCH0;
    return 2;
}

s32 func_8005E130(void)
{
    F64(0x1AC) = F9C(0x54);
    return 2;
}

s32 func_8005E154(void)
{
    F64(0x1AC) = 0;
    F64(0x1B0) = ARG(0);
    F64(0x1B4) = ARG(1);
    F64(0x1B8) = ARG(2);
    return 2;
}

s32 func_8005E19C(void)
{
    F64(0x1AC) = 1;
    F64(0x1B4) = SCRATCH0;
    return 2;
}

s32 func_8005E1C4(void)
{
    F64(0x1C0) = F9C(0x54);
    return 2;
}

s32 func_8005E1E8(void)
{
    F64(0x1C0) = 0;
    F64(0x1C4) = ARG(0);
    F64(0x1C8) = ARG(1);
    F64(0x1CC) = ARG(2);
    return 2;
}

s32 func_8005E230(void)
{
    F64(0x1C0) = 1;
    F64(0x1C8) = SCRATCH0;
    return 2;
}

s32 func_8005E258(void)
{
    s32 b = ARG(1);
    s32 a = ARG(0);
    s32 q = (b - a) / ARG(2);

    if (q != 0)
    {
        script->result = a + q;
    }
    else
    {
        script->result = b;
    }
    return 2;
}

s32 func_8005E2C4(void)
{
    s32 q = func_80041810(ARG(1), ARG(0), 0x1000) * ARG(2) / 0x1000;

    if (q != 0)
    {
        script->result = (ARG(0) + q) & 0xFFF;
    }
    else
    {
        script->result = ARG(1);
    }
    return 2;
}

s32 func_8005E348(void)
{
    script->result = *(s32 *)(D_800CDC64 + 0x188);
    return 2;
}

s32 func_8005E368(void)
{
    VECTOR copy;
    VECTOR v;
    u8 *base = D_800CDC64;

    memset((u8 *)&v, 0, sizeof(v));
    v.vx = ARG(0);
    v.vy = ARG(1);
    v.vz = ARG(2);
    copy = v;
    script->result = func_80041AA4(base + 0xF0, &copy);
    return 2;
}

s32 func_8005E3F8(void)
{
    s32 buf[4];
    u8 *p = D_800CDC64;

    func_80055978((p + SCRATCH0)[0x98], buf, *(s32 *)(p + 0x38), p - 0x10);
    script->result = func_80041AA4(buf, p + 0x1E4);
    return 2;
}

s32 func_8005E454(void)
{
    VECTOR copy;
    VECTOR v;
    u8 *base = D_800CDC64;

    memset((u8 *)&v, 0, sizeof(v));
    v.vx = ARG(0);
    v.vy = ARG(1);
    v.vz = ARG(2);
    copy = v;
    script->result = func_80041AA4(&copy, base + 0x1E4);
    return 2;
}

s32 func_8005E4E4(void)
{
    script->result = func_80041AA4((void *)(SCRATCH0 + 0x1F4), D_800CDC64 + 0x1E4);
    return 2;
}

s32 func_8005E51C(void)
{
    script->result = (D_800CDC64 + (SCRATCH0 & 0xF))[0x98];
    return 2;
}

s32 func_8005E548(void)
{
    u8 v = *(u8 *)SCRATCHPAD_ADDR(0x24);

    (D_800CDC64 + (SCRATCH0 & 0xF))[0x98] = v;
    script->result = v;
    return 2;
}

s32 func_8005E578(void)
{
    if (D_800CDEFC == 1)
    {
        script->result = (D_800CDC64 + (SCRATCH0 & 0xF))[0x98];
    }
    else
    {
        script->result = ((u8 *)SCRATCH0 + (SCRATCH1 & 0xF))[0xA8];
    }
    return 2;
}

s32 func_8005E5DC(void)
{
    u8 *p;
    u8 c;
    s32 i;

    if (D_800CDEFC == 2)
    {
        i = *(s32 *)SCRATCHPAD_ADDR(0x8);
        p = D_800CDC64;
        c = *(u8 *)SCRATCHPAD_ADDR(0x24);
        p += i & 0xF;
        p[0x98] = c;
    }
    else
    {
        i = *(s32 *)SCRATCHPAD_ADDR(0x24);
        p = *(u8 **)SCRATCHPAD_ADDR(0x8);
        c = *(u8 *)SCRATCHPAD_ADDR(0x40);
        p += i & 0xF;
        p[0xA8] = c;
    }
    script->result = c;
    return 2;
}

s32 func_8005E648(void)
{
    s32 out[4];

    func_80055978((D_800CDC64 + SCRATCH0)[0x98], out, F64(0x38), D_800CDC64 - 0x10);
    script->result = out[0];
    return 2;
}

s32 func_8005E694(void)
{
    s32 out[4];

    func_80055978((D_800CDC64 + SCRATCH0)[0x98], out, F64(0x38), D_800CDC64 - 0x10);
    script->result = out[1];
    return 2;
}

s32 func_8005E6E0(void)
{
    s32 out[4];

    func_80055978((D_800CDC64 + SCRATCH0)[0x98], out, F64(0x38), D_800CDC64 - 0x10);
    script->result = out[2];
    return 2;
}

s32 func_8005E72C(void)
{
    s32 out[4];

    func_80055978((D_800CDC64 + SCRATCH0)[0x98], out, F64(0x38), D_800CDC64 - 0x10);
    script->result = out[3];
    return 2;
}

s32 func_8005E778(void)
{
    u8 *p;
    s32 x;
    s32 y;

    if (D_800CDEFC == 2)
    {
        script->result = func_80041C48(SCRATCH0, SCRATCH1);
    }
    else
    {
        p = (u8 *)SCRATCH0;
        if (p == NULL)
        {
            script->result = 0;
        }
        else
        {
            x = F64(0x1E4) - *(s32 *)(p + 0x1F4);
            y = F64(0x1EC) - *(s32 *)(p + 0x1FC);
            script->result = func_80041C48(x, y);
        }
    }
    return 2;
}

s32 func_8005E800(void)
{
    VECTOR v = D_8003504C;
    s32 yaw;

    if (D_800CDEFC != 7)
    {
        func_8009BF14(D_8003505C);
    }
    v.vx = csqrt((ARG(0) * ARG(0) + ARG(2) * ARG(2)) >> 12);
    v.vx = func_80041C48(ARG(1), v.vx);
    v.vy = func_80041C48(ARG(0), ARG(2));
    v.vz = 0;
    yaw = (v.vx + 0x800) & 0xFFF;
    v.vx = yaw;
    if (ARGS[3].type == 2)
    {
        *(s16 *)ARGS[3].ptr = yaw;
    }
    else
    {
        *(s32 *)ARGS[3].ptr = yaw;
    }
    if (ARGS[4].type == 2)
    {
        *(s16 *)ARGS[4].ptr = v.vy;
    }
    else
    {
        *(s32 *)ARGS[4].ptr = v.vy;
    }
    if (D_800CDEFC >= 6)
    {
        script->result = PITCH() >= 0 ? PITCH() : -PITCH();
        if (script->result != 0)
        {
            if (ARGS[5].type == 2)
            {
                *(s16 *)ARGS[5].ptr = func_80041810(*(s16 *)(D_800CDC64 + 0x22C), v.vx, 0x1000) / script->result;
            }
            else
            {
                *(s32 *)ARGS[5].ptr = func_80041810(*(s16 *)(D_800CDC64 + 0x22C), v.vx, 0x1000) / script->result;
            }
        }
        else
        {
            if (ARGS[5].type == 2)
            {
                *(s16 *)ARGS[5].ptr = 0;
            }
            else
            {
                *(s32 *)ARGS[5].ptr = 0;
            }
        }
    }
    return 2;
}

#undef PITCH

s32 func_8005EB84(void)
{
    s32 a = ARG(0);
    s32 b = ARG(1);

    if (ARGS[0].type == 2)
    {
        *(s16 *)ARGS[0].ptr = b;
    }
    else
    {
        *(s32 *)ARGS[0].ptr = b;
    }
    if (ARGS[1].type == 2)
    {
        *(s16 *)ARGS[1].ptr = a;
    }
    else
    {
        *(s32 *)ARGS[1].ptr = a;
    }
    script->result = a;
    return 2;
}

s32 func_8005EC08(void)
{
    u8 *p = *(u8 **)(D_800CDC9C + 0x48);
    s32 t;

    if (p != NULL)
    {
        do
        {
            t = *(s32 *)(p + 0x64);
            if (t != 0 && *(s16 *)(p + 0x470) == 0 && strncmp((char *)(t + 0x1C), STR0, SCRATCH1) == 0)
            {
                script->result = (s32)p;
                return 2;
            }
            p = *(u8 **)(p + 0x1C);
        } while (p != NULL);
    }
    script->result = 0;
    return 2;
}

s32 func_8005EC9C(void)
{
    VECTOR v;
    VECTOR pad;
    u8 *base = D_800CDC64;
    u8 *p = base - 0x10;
    s32 want = SCRATCH1;
    s32 best = -1;
    s32 d;

    script->result = SCRATCH0;
    if (script->result < 8)
    {
        func_80055978((p + script->result)[0xA8], &v, *(s32 *)(base + 0x38), p);
        if (script->result == 0)
        {
            d = 0xFFFFFFF;
        }
        else
        {
            d = func_80041B8C(&v, base + 0x1E4);
        }
        while (script->result < 8)
        {
            if ((p + script->result)[0xB0] == want)
            {
                func_80055978((p + script->result)[0xA8], &v, *(s32 *)(p + 0x48), p);
                if (best == -1)
                {
                    best = script->result;
                }
                if (func_80041B8C(&v, H54 + 0x1F4) < d)
                {
                    script->result = best;
                    return 2;
                }
            }
            script->result++;
        }
    }
    return 2;
}

s32 func_8005EDF0(void)
{
    s32 pad[4];
    s32 a = SCRATCH0;
    s32 b = SCRATCH1;
    u8 *p = D_800CDC64 - 0x10;

    for (script->result = a; script->result < 8; script->result++)
    {
        if (*(p + script->result + 0xB0) == b)
        {
            return 2;
        }
    }
    return 2;
}

void func_8005EE74(u8 *a0)
{
    VECTOR copy;
    VECTOR v;
    u8 *p;

    memset((u8 *)&v, 0, sizeof(v));
    v.vx = *(s32 *)(a0 + 0x1F4);
    v.vy = *(s32 *)(a0 + 0x1F8);
    v.vz = *(s32 *)(a0 + 0x1FC);
    copy = v;
    p = *(u8 **)(a0 + 0x24);
    while (p != NULL)
    {
        copy.vx += *(s32 *)(p + 0x1F4);
        copy.vy += *(s32 *)(p + 0x1F8);
        copy.vz += *(s32 *)(p + 0x1FC);
        p = *(u8 **)(p + 0x24);
    }
    func_80041AA4(&copy, H54 + 0x1F4);
}

void func_8005EF64(u8 *a0)
{
    func_80041B8C(a0 + 0x100, a0 + 0x1F4);
}

void func_8005EF8C(u8 *a0, s32 a1)
{
    u8 buf[16];

    func_80055978((a0 + a1)[0xA8], buf, *(s32 *)(a0 + 0x48), a0);
    func_80041B8C(buf, a0 + 0x1F4);
}

u8 *func_8005EFD4(u8 *a0, u8 *a1, s32 a2, s32 a3)
{
    u8 *p = a1;

    while (p != NULL)
    {
        if (p != a0 && *(s16 *)(p + 0x470) == 0 && (*(s32 *)(p + 0x110) & a2) &&
            func_80041AA4(p + 0x1F4, a0 + 0x1F4) < a3)
        {
            return p;
        }
        p = *(u8 **)(p + 0x1C);
    }
    return NULL;
}

s32 func_8005F074(void)
{
    u8 *base = D_800CDC64;
    u8 *self = D_800CDC64 - 0x10;
    u8 *t;
    s32 dx, dy, dz;

    script->result = 0;
    t = H54;
    dx = *(s32 *)(base + 0x1E4) - *(s32 *)(t + 0x1F4);
    if (dx < 0)
    {
        dx = *(s32 *)(t + 0x1F4) - *(s32 *)(base + 0x1E4);
    }
    if (dx >= 3000)
    {
        dy = *(s32 *)(base + 0x1E8) - *(s32 *)(t + 0x1F8);
        if (dy < 0)
        {
            dy = *(s32 *)(t + 0x1F8) - *(s32 *)(base + 0x1E8);
        }
        if (dy >= 3000)
        {
            dz = *(s32 *)(base + 0x1EC) - *(s32 *)(t + 0x1FC);
            if (dz < 0)
            {
                dz = *(s32 *)(t + 0x1FC) - *(s32 *)(base + 0x1EC);
            }
            if (dz >= 3000 && dx * dx + dy * dy + dz * dz > 0x895440)
            {
                func_8003FBF8(self, 0);
                script->result = -1;
            }
        }
    }
    return 2;
}

s32 func_8005F16C(void)
{
    s16 v = *(s16 *)(D_800CDC64 + 0x3DC);

    if (v != 0)
    {
        (*(u8 **)(*(u8 **)(D_800CDC64 + 0x38) + 0x50))[v] = 1;
    }
    func_80055CFC(D_800CDC64 - 0x10, SCRATCH0);
    return 2;
}

s32 func_8005F1D0(void)
{
    func_8003FBF8(D_800CDC64 - 0x10, 0);
    return 2;
}

s32 func_8005F1FC(void)
{
    char buf[32];
    u8 *obj = D_800CDC64 - 0x10;

    if (D_800CDEFC != 3)
    {
        strcpy(buf, STR0);
    }
    else
    {
        sprintf(buf, D_800CCFA8, STR0, ARG(2));
    }
    script->result = (s32)func_8005F288(obj, buf, STR1);
    return 2;
}

extern u8 *func_8003F728(s32 a REG_ARG_NEXT(void *name));
extern void func_8004BE64(void);

u8 *func_8005F288(u8 *a0, void *a1, void *a2)
{
    void *tbl = a2;
    u8 *r;
    u8 *name;
    u8 *o;

    o = func_8003F728(0 REG_ARG_NEXT(a1));
    *(u8 **)(o + 0x2C) = a0;
    if (a0 != 0)
    {
        *(s32 *)(o + 0x1F4) = *(s32 *)(o + 0x100) = *(s32 *)(a0 + 0x1F4);
        *(s32 *)(o + 0x1F8) = *(s32 *)(o + 0x104) = *(s32 *)(a0 + 0x1F8);
        *(s32 *)(o + 0x1FC) = *(s32 *)(o + 0x108) = *(s32 *)(a0 + 0x1FC);
        *(u16 *)(o + 0x23C) = *(u16 *)(a0 + 0x23C);
        *(u16 *)(o + 0x23E) = *(u16 *)(a0 + 0x23E);
        *(u16 *)(o + 0x240) = *(u16 *)(a0 + 0x240);
        *(s32 *)(o + 0x27C) = *(s32 *)(a0 + 0x27C);
    }
    *(s32 *)(o + 0x110) = 0;
    *(void (**)(void))(o + 0xA0) = func_8004BE64;
    r = func_80062D60(o, tbl, D_800CCFB0, 0);
    if (r != 0)
    {
        name = *(u8 **)(o + 0x64);
        if (name != 0)
        {
            name += 0x1C;
            if (name != 0)
            {
                strncpy((char *)(r + 0x38), (char *)name, 8);
            }
        }
    }
    return o;
}

s32 func_8005F388(void)
{
    func_8005B73C(D_800CDC64 - 0x10, SCRATCH0, 0);
    return 2;
}

s32 func_8005F3BC(void)
{
    func_8005B73C(D_800CDC64 - 0x10, SCRATCH0, (s32)func_8004B634);
    return 2;
}

s32 func_8005F3F4(void)
{
    func_80041CCC(D_800CDC64 - 0x10, ARG(0), ARG(1), ARG(2), ARG(3));
    return 2;
}

s32 func_8005F440(void)
{
    s32 *dst = (s32 *)ARGS[0].ptr;
    s32 *a = (s32 *)ARGS[1].ptr;
    s32 *b = (s32 *)ARGS[2].ptr;
    s32 n = ARG(3);
    s32 d = ARG(4);

    dst[0] = a[0] + (b[0] - a[0]) * n / d;
    dst[1] = a[1] + (b[1] - a[1]) * n / d;
    dst[2] = a[2] + (b[2] - a[2]) * n / d;
    return 2;
}

s32 func_8005F568(VECTOR *a0, SVECTOR *a1, SVECTOR *a2)
{
    MATRIX m;
    VECTOR v = D_8003504C;

    RotMatrixYXZ(a2, &m);
    PushMatrix();
    TransMatrix(&m, &v);
    ApplyMatrix(&m, a1, a0);
    PopMatrix();
    return 0;
}

s32 func_8005F600(void)
{
    MATRIX m;
    SVECTOR rot;
    SVECTOR in;
    VECTOR out;
    u8 *p = D_800CDC64 - 0x10;

    rot.vx = ARG(0);
    rot.vy = ARG(1);
    rot.vz = ARG(2);
    if (D_800CDEFC >= 4)
    {
        in.vx = ARG(3);
        in.vy = ARG(4);
        in.vz = ARG(5);
    }
    else
    {
        in.vx = F64(0xE0);
        in.vy = F64(0xE4);
        in.vz = F64(0xE8);
    }
    RotMatrixYXZ(&rot, &m);
    PushMatrix();
    ApplyMatrix(&m, &in, &out);
    PopMatrix();
    if (D_800CDEFC == 7)
    {
        out.vx = out.vx * ARG(6) / 4096;
        out.vy = out.vy * ARG(6) / 4096;
        out.vz = out.vz * ARG(6) / 4096;
    }
    if (D_800CDEFC >= 4)
    {
        if (ARGS[3].type == 2)
        {
            *(s16 *)ARGS[3].ptr = out.vx;
        }
        else
        {
            *(s32 *)ARGS[3].ptr = out.vx;
        }
        if (ARGS[4].type == 2)
        {
            *(s16 *)ARGS[4].ptr = out.vy;
        }
        else
        {
            *(s32 *)ARGS[4].ptr = out.vy;
        }
        if (ARGS[5].type == 2)
        {
            *(s16 *)ARGS[5].ptr = out.vz;
        }
        else
        {
            *(s32 *)ARGS[5].ptr = out.vz;
        }
    }
    else
    {
        *(s32 *)(p + 0xF0) = out.vx;
        *(s32 *)(p + 0xF4) = out.vy;
        *(s32 *)(p + 0xF8) = out.vz;
    }
    script->result = 1;
    return 2;
}

s32 func_8005F854(void)
{
    u8 *p = H54;
    s32 x = F64(0x1E4);

    script->result = func_80041C48(x - *(s32 *)(p + 0x1F4), F64(0x1EC) - *(s32 *)(p + 0x1FC), x);
    return 2;
}

s32 func_8005F8A0(void)
{
    script->result = *(s32 *)(H54 + 0x1F4);
    return 2;
}

s32 func_8005F8C8(void)
{
    script->result = *(s32 *)(H54 + 0x1F8);
    return 2;
}

s32 func_8005F8F0(void)
{
    script->result = *(s32 *)(H54 + 0x1FC);
    return 2;
}

s32 func_8005F918(void)
{
    script->result = *(s16 *)(H54 + 0x23E);
    return 2;
}

s32 func_8005F940(void)
{
    func_8004E1AC(*(s32 *)(D_800CDC64 + 0x44), SCRATCH0);
    script->result = 1;
    return 2;
}

s32 func_8005F97C(void)
{
    u8 buf[8];

    return 2;
}

s32 func_8005F990(void)
{
    s32 r = func_8007A5EC(D_800CDC64 - 0x10, SCRATCH0, SCRATCH1);

    script->result = r;
    if (r != 0)
    {
        return 2;
    }
    return 1;
}

s32 func_8005F9DC(void)
{
    u8 *o;
    s16 *p;
    s32 pos;
    s32 i;
    s16 t;

    o = D_800CDC64;
    if (*(s32 *)(o + 0x284) == 3)
    {
        if (D_800CDEFC == 2)
        {
            *(s16 *)(o + 0x374) = ARG(0);
        }
        return 2;
    }
    if (D_800CDEFC != 2)
    {
        return 1;
    }
    i = 0;
    *(s16 *)(o + 0x374) = ARG(0);
    {
        u8 *o2 = o;
        pos = *(s32 *)(o2 + 0x294) >> 8;
        p = D_800C1CD8[*(s32 *)(o2 + 0x2B8)];
loop:
        do
        {
            t = *p % 1000;
            if (t <= 0)
            {
                return 1;
            }
            if (pos >= t && pos < t + 5)
            {
                *(s16 *)(o2 + 0x374) = ARG(1);
            }
            i++;
            p++;
        } while (0);
        if (i < 8)
        {
            goto loop;
        }
    }
    return 1;
}

s32 func_8005FB08(void)
{
    if (F64(0x284) != 0)
    {
        return 2;
    }
    return 1;
}

s32 func_8005FB30(void)
{
    VECTOR copy;
    VECTOR v;
    u8 *base;
    u8 *p;
    u16 c = *(u16 *)((u8 *)script + 0x30);

    *(u16 *)((u8 *)script + 0x30) = c + 1;
    if ((s16)c >= 4)
    {
        base = D_800CDC64;
        *(u16 *)((u8 *)script + 0x30) = 0;
        memset((u8 *)&v, 0, sizeof(v));
        v.vx = *(s32 *)(base + 0x1E4);
        v.vy = *(s32 *)(base + 0x1E8);
        v.vz = *(s32 *)(base + 0x1EC);
        copy = v;
        p = *(u8 **)(base + 0x14);
        while (p != NULL)
        {
            copy.vx += *(s32 *)(p + 0x1F4);
            copy.vy += *(s32 *)(p + 0x1F8);
            copy.vz += *(s32 *)(p + 0x1FC);
            p = *(u8 **)(p + 0x24);
        }
        if (func_80041AA4(&copy, H54 + 0x1F4) >= SCRATCH0)
        {
            return 1;
        }
        return 3;
    }
    return 1;
}

s32 func_8005FC64(void)
{
    u16 v = *(u16 *)((u8 *)script + 0x30);
    u8 *base;

    *(u16 *)((u8 *)script + 0x30) = v + 1;
    if ((s16)v < 4)
    {
        return 1;
    }
    base = D_800CDC64;
    *(u16 *)((u8 *)script + 0x30) = 0;
    if (func_80041B8C(base + 0xF0, base + 0x1E4) < SCRATCH0)
    {
        return 3;
    }
    return 1;
}

s32 func_8005FCD0(void)
{
    s32 r = 0x118;
    u8 *p;
    u8 buf[16];
    u8 *self;

    if (D_800CDEFC == 3)
    {
        r = ARG(2);
    }
    p = D_800CDC64;
    self = p - 0x10;
    func_80055978((self + SCRATCH0)[0xA8], buf, *(s32 *)(p + 0x38), self);
    if (func_80041B8C(buf, p + 0x1E4) < r * r)
    {
        return 2;
    }
    return 1;
    func_80041AA4(0, 0, 0, 0, 0, 0, 0);
}

void func_8005FD60(void)
{
}

s32 func_8005FD68(void)
{
    script->result = 0x9C40;
    return 2;
}

s32 func_8005FD78(void)
{
    func_80062834((u8 **)((u8 *)script + 0x1C), F64(0x288), 0);
    return 2;
}

s32 func_8005FDA8(void)
{
    script->result = func_8007A814(D_800CDC64 - 0x10, func_80062904((u8 **)((u8 *)script + 0x1C)));
    return 2;
}

s32 func_8005FDE0(void)
{
    func_8005B520(ARG(0), (ARG(1) + *(s16 *)(D_800CDC64 + 0x22E)) & 0xFFF, 0, ARG(2), D_800CDC64 + 0x214);
    script->result = 1;
    return 2;
}

s32 func_8005FE3C(void)
{
    if (D_800CDEFC >= 2)
    {
        *(s16 *)(D_800CDC64 + 0x282) = SCRATCH1;
    }
    else
    {
        *(s16 *)(D_800CDC64 + 0x282) = 0;
    }
    script->result = func_8007A8A4(D_800CDC64 - 0x10, SCRATCH0);
    return 2;
}

s32 func_8005FEA8(void)
{
    if (D_800CDEFC >= 2)
    {
        *(s16 *)(D_800CDC64 + 0x282) = SCRATCH1;
    }
    else
    {
        *(s16 *)(D_800CDC64 + 0x282) = 0;
    }
    script->result = func_8007A98C(D_800CDC64 - 0x10, SCRATCH0);
    return 2;
}

s32 func_8005FF14(void)
{
    if (D_800CDEFC >= 2)
    {
        *(s16 *)(D_800CDC64 + 0x282) = SCRATCH1;
    }
    else
    {
        *(s16 *)(D_800CDC64 + 0x282) = 0;
    }
    script->result = func_8007A814(D_800CDC64 - 0x10, SCRATCH0);
    return 2;
}

s32 func_8005FF80(void)
{
    if (D_800CDEFC >= 2)
    {
        *(s16 *)(D_800CDC64 + 0x282) = SCRATCH1;
    }
    else
    {
        *(s16 *)(D_800CDC64 + 0x282) = 0;
    }
    script->result = func_8007A838(D_800CDC64 - 0x10, SCRATCH0);
    return 2;
}

s32 func_8005FFEC(void)
{
    s32 a = func_8007B3E8(D_800CDC64 - 0x10, ARG(0));

    script->result = func_8007B098(D_800CDC64 - 0x10, a, func_8007B40C(D_800CDC64 - 0x10, ARG(0)), ARG(1), ARG(2), 0);
    return 2;
}

s32 func_80060078(void)
{
    script->result = func_8007B098(D_800CDC64 - 0x10, ARG(0), ARG(1), ARG(2), ARG(3), 0);
    return 2;
}

s32 func_800600CC(void)
{
    s32 a = func_8007B3E8(D_800CDC64 - 0x10, ARG(0));

    script->result = func_8007B098(D_800CDC64 - 0x10, a, func_8007B40C(D_800CDC64 - 0x10, ARG(0)), ARG(1), ARG(2), 1);
    return 2;
}

s32 func_8006015C(void)
{
    script->result = func_8007B098(D_800CDC64 - 0x10, ARG(0), ARG(1), ARG(2), ARG(3), 1);
    return 2;
}

s32 func_800601B4(void)
{
    script->result = func_80041C48(SCRATCH0, SCRATCH1);
    return 2;
}

s32 func_800601E8(void)
{
    script->result = func_80041C48(F64(0x1E4) - SCRATCH0, F64(0x1EC) - SCRATCH1);
    return 2;
}

s32 func_80060230(void)
{
    VECTOR copy;
    VECTOR v;
    u8 *base = D_800CDC64;
    s32 d;

    memset((u8 *)&v, 0, sizeof(v));
    v.vx = ARG(0);
    v.vy = ARG(1);
    v.vz = ARG(2);
    copy = v;
    d = csqrt(func_80041AA4(&copy, base + 0x1E4) >> 12) / ARG(3);
    *(s32 *)(base + 0x214) += (ARG(0) - *(s32 *)(base + 0x1E4)) / d;
    *(s32 *)(base + 0x218) += (ARG(1) - *(s32 *)(base + 0x1E8)) / d;
    *(s32 *)(base + 0x21C) += (ARG(2) - *(s32 *)(base + 0x1EC)) / d;
    script->result = d;
    return 2;
}

s32 func_800603EC(void)
{
    s32 x = ARG(0);
    s32 y = ARG(1);

    script->result = csqrt((x * x + y * y) >> 12);
    return 2;
}

s32 func_8006043C(void)
{
    s32 range = ARG(2);

    script->result = ARG(1) - ARG(0);
    if (range / 2 < script->result)
    {
        script->result -= range;
    }
    if (script->result < -range / 2)
    {
        script->result += range;
    }
    return 2;
}

s32 func_800604C0(void)
{
    s32 v = F64(0x294) >> 8;
    u8 *o;

    if (v == ARG(0) || v == ARG(1))
    {
        o = func_8005F288(D_800CDC64 - 0x10, D_800CCFB4, D_800CCFBC);
        *(u8 **)(D_800CDC64 + 0x44) = o;
        *(s32 *)(o + 0x1F8) = F64(0x1E8) - 0x1C2;
        *(s32 *)(*(u8 **)(D_800CDC64 + 0x44) + 0x110) = 4;
    }
    return 2;
}

s32 func_8006054C(void)
{
    script->result = *(s32 *)(*(u8 **)(*(u8 **)(D_800CDC64 + 0x54) + 0x54) + 8) - 1;
    return 2;
}
