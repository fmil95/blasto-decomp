/*
 * particle.c: particle effects.
 */

#include "particle.h"
#include <rand.h>
#include <abs.h>
#include "../engine/heap.h"
#include "../engine/script.h"
#include "display.h"
#include "math.h"
#include "memset.h"
#include "pad.h"
#include "texload.h"
#include "texture.h"

#define SPRITE_IS_4BIT(s) (((s)->info & 0x3C00) == 0x1000)
#define SPRITE_W(s, x)    ((x) = (s)->w, SPRITE_IS_4BIT(s) ? (x) * 2 : (x))

#define PLAYER (D_80083C04->unk58)

/* Flags of the particle type being drawn, kept in the scratchpad. */
#define PFLAGS (*(s32 *)SCRATCHPAD_ADDR(0x0))

/* Sprite names of the particle types. */
char D_800838E8[] = "FEATHR";
char D_800838F0[] = "TINY";
char D_800838F8[] = "FISH";
char D_80083900[] = "SHEIK";
char D_80083908[] = "EYEBOSS";
char D_80083910[] = "JELLY";
char D_80083918[] = "EYEBOT";
char D_80083920[] = "ASPLAT";
char D_80083928[] = "TRWHITE";
char D_80083930[] = "SMOKE";
char D_80083938[] = "BUBBLE";

/* Bit n set: emitter n + 1 in use. */
u32 D_80083940 = 0;

/* Frees emitter `slot` (bit index) and its sprite. */
void func_8005C124(s32 slot, Emitter *e, ParticleDef *def)
{
    D_80083940 &= ~(1 << slot);
    func_800566B0(func_80056170((s32)def->sprite));
    func_8003DB38(e->particles);
}

/* Frees every emitter. */
void func_8005C17C(void)
{
    s32 i;

    for (i = 0; i < 32; i++)
    {
        if ((1 << i) & D_80083940)
        {
            func_8003DB38(D_801BB690[i].particles);
        }
    }
    D_80083940 = 0;
}

/* Moves colour component c towards 0 (d > 0) or up to 255 (d < 0) by d. */
#define FADE(c, d)                                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        s32 v = c;                                                                                                     \
        s16 r;                                                                                                         \
        if ((d) > 0)                                                                                                   \
        {                                                                                                              \
            if ((d) >= v)                                                                                              \
                r = 0;                                                                                                 \
            else                                                                                                       \
                r = v - (d);                                                                                           \
        }                                                                                                              \
        else if ((d) < v - 0xFF)                                                                                       \
            r = v;                                                                                                     \
        else                                                                                                           \
            r = v - (d);                                                                                               \
        c = r;                                                                                                         \
    } while (0)

/* Fades a particle's colour by d and copies it into its primitive. */
void func_8005C1F4(Particle *p, POLY_FT4 *prim, s32 d)
{
    FADE(p->r, d);
    FADE(p->g, d);
    FADE(p->b, d);
    prim->r0 = p->r;
    prim->g0 = p->g;
    prim->b0 = p->b;
}

/* Binds the emitter's sprite; retries for a while before giving up. */
s32 func_8005C2B4(s32 slot, Emitter *e, ParticleDef *def)
{
    TexInfo *s;
    s32 u;
    s32 w;
    s32 v;
    s32 cols;
    s32 rows;
    s32 h;
    s32 i;
    s32 c;
    Particle *p;

    s = func_80056D38((s32)def->sprite);
    if (s != NULL)
    {
        e->sprite = s;
        c = s->x & 0x3F;
        if (SPRITE_IS_4BIT(s))
        {
            u = c * 4;
        }
        else
        {
            u = c * 2;
        }
        v = s->info & 0xFF;
        e->tpage = GetTPage(!SPRITE_IS_4BIT(s), 1, s->x & 0x3C0, s->info & 0x100);
        e->clut = GetClut((s->clut.bits.id & 0xF00) ? ((s->clut.bits.id >> 8) << 6) + 0x2C0 : 0x300, ((u8 *)s)[9]);
        rows = def->frames & 0xFF;
        cols = def->frames >> 8;
        w = e->w = (cols >= 2) ? SPRITE_W(s, c) / cols : SPRITE_W(s, c);
        h = e->h = (rows >= 2) ? s->h / rows : s->h;
        p = e->particles;
        for (i = 0; i < e->count; p++, i++)
        {
            p->u = (cols >= 2) ? u + (rand() % cols) * w : u;
            p->v = (rows >= 2) ? v + (rand() % rows) * h : v;
        }
        e->retries = 0;
        e->flags &= ~0x800;
        return 1;
    }
    e->flags |= 0x800;
    if (e->retries++ >= 0x3D)
    {
        func_8005C124(slot, e, def);
    }
    return 0;
}

/* a scaled by (1 + b * 40 / 4096), clamped to 0..255. */
s32 func_8005C624(s32 a, s32 b)
{
    s32 v = ((a * b * 40) >> 12) + a;

    if (v >= 0)
    {
        if (v < 0x100)
        {
            a = v;
        }
        else
        {
            a = 0xFF;
        }
    }
    else
    {
        a = 0;
    }
    return a;
}

#define JITTER(n) (rand() % ((n) * 2 + 1) - (n))

/* Starts a particle effect of the given type; returns its handle or 0. */
s32 func_8005C668(s32 type, VECTOR *pos, s32 count, s32 spread)
{
    ParticleDef *def;
    Emitter *e;
    Particle *p;
    s32 i;
    s32 j;
    s32 life;
    s32 life2;
    s32 c;
    s32 r;
    s32 n;
    s32 flags;

    def = &D_8007A8D0[type];
    if (count > 32)
    {
        count = 32;
    }
    for (i = 0; i < 32; i++)
    {
        if (!((D_80083940 >> i) & 1))
        {
            e = &D_801BB690[i];
            e->type = type;
            e->pos.vx = pos->vx;
            e->pos.vy = pos->vy;
            e->pos.vz = pos->vz;
            e->unk2A = 12000;
            e->flags = 0x800;
            if (PLAYER->unk27C <= PLAYER->unk1F8)
            {
                e->flags = 0x1800;
            }
            flags = def->flags;
            if ((flags & 0x200) && PLAYER->unk27C <= PLAYER->unk1F8)
            {
                return 0;
            }
            if ((flags & 0x100) && PLAYER->unk27C > PLAYER->unk1F8)
            {
                return 0;
            }
            if (def->sprite == NULL)
            {
                return 0;
            }
            e->particles = func_8003DAC8(count * sizeof(Particle), 0, 1);
            if (e->particles == NULL)
            {
                return 0;
            }
            func_800567B0((s32)def->sprite);
            e->retries = 0;
            e->count = count;
            e->unk28 = def->unk0;
            p = e->particles;
            if (!(def->flags & 0x80))
            {
                e->flags |= 0x20;
            }
            life = 0;
            if (spread != 0)
            {
                life = (def->life * spread * 40) >> 12;
            }
            life2 = 0;
            if (spread != 0)
            {
                if (def->life2 != 0)
                {
                    life2 = (def->life2 * spread * 40) >> 12;
                }
                else
                {
                    life2 = life;
                }
            }
            for (j = 0; j < count; p++, j++)
            {
                p->unk10 = def->unk7 ? JITTER(def->unk7) : 0;
                p->unk12 = def->unk8 ? JITTER(def->unk8) : 0;
                p->unk22 = def->unk2 ? JITTER(def->unk2) : 0;
                r = 0;
                if (def->unk3 != 0)
                {
                    if (def->flags & 0x800)
                    {
                        r = -def->unk3 - rand() % ((def->unk3 >> 1) + 1);
                    }
                    else if (def->flags & 0x400)
                    {
                        r = -(rand() % def->unk3);
                    }
                    else
                    {
                        r = JITTER(def->unk3);
                    }
                }
                p->unk24 = r;
                p->size2 = p->size = def->size ? (def->size >> 1) + ((rand() % def->size) >> 1) : 0;
                p->unk2A = def->unkD ? rand() % def->unkD : 0;
                c = 0;
                if (def->colorJitter != 0)
                {
                    c = JITTER(def->colorJitter);
                }
                p->r = func_8005C624(def->r, c);
                p->g = func_8005C624(def->g, c);
                p->b = func_8005C624(def->b, c);
                r = rand();
                p->life = (life == 0) ? r % def->life + 1 : r % life + 1;
                if (def->life2 != 0)
                {
                    r = rand();
                    n = (life2 == 0) ? r % def->life2 + 1 : r % life2 + 1;
                }
                else
                {
                    n = p->life;
                }
                p->life2 = n;
                if (def->flags & 4)
                {
                    func_8005EAD0(p, 0, 8);
                    p->unk8 = rand() % 64 - 32;
                    p->unkA = 0;
                    p->unkC = rand() % 64 - 32;
                }
            }
            D_80083940 |= 1 << i;
            return (s16)(i + 1);
        }
    }
    return 0;
}

/* Moves emitter `id`. */
void func_8005CE48(s32 id, VECTOR *pos)
{
    if (D_80083940 & (1 << (id - 1)))
    {
        D_801BB664[id].pos = *pos;
    }
}

void func_8005CEC4(s32 id, s32 value)
{
    if (D_80083940 & (1 << (id - 1)))
    {
        D_801BB664[id].unk28 = value;
    }
}

/* Recolours every particle of emitter `id`. */
void func_8005CF08(s32 id, s32 r, s32 g, s32 b)
{
    Emitter *e;
    ParticleDef *def;
    Particle *p;
    s32 i;
    s32 c;

    if (D_80083940 & (1 << (id - 1)))
    {
        e = &D_801BB664[id];
        def = &D_8007A8D0[e->type];
        p = e->particles;
        for (i = 0; i < e->count; p++, i++)
        {
            c = 0;
            if (def->colorJitter != 0)
            {
                c = JITTER(def->colorJitter);
            }
            p->r = func_8005C624(r, c);
            p->g = func_8005C624(g, c);
            p->b = func_8005C624(b, c);
        }
    }
}

/* Allocates and sets up the textured quad of a particle. */
POLY_FT4 *func_8005D07C(ParticleDef *t, Emitter *e, Particle *p, s32 semi)
{
    POLY_FT4 *prim;

    prim = (POLY_FT4 *)D_80083C70;
    setlen(prim, 9);
    ((POLY_FT4 *)D_80083C70)->code = 0x2C;
    D_80083C70 += sizeof(POLY_FT4);
    if ((PFLAGS & 0x20) || semi)
    {
        func_8005C1F4(p, prim, t->unk12);
    }
    else
    {
        prim->r0 = p->r;
        prim->g0 = p->g;
        prim->b0 = p->b;
    }
    if ((PFLAGS & 1) || semi)
    {
        SetSemiTrans(prim, 1);
    }
    prim->clut = e->clut;
    prim->tpage = e->tpage;
    prim->u0 = p->u;
    prim->v0 = p->v;
    func_8005B7FC(prim, e->w, e->h);
    return prim;
}

/* Updates and draws every particle emitter (rot: the camera rotation). */
#ifdef NON_MATCHING
/* About 35 of 772 instructions differ (3 short of the original): the inRange
 * reload, registers in the x/y and rotated-corner code, and the random drift
 * keeps its value in $s0 where the original uses $t0. The unused locals pad
 * the frame to the original 0xD0. */
void func_8005D1B8(MATRIX *rot)
{
    DVECTOR sxy;
    MATRIX m;
    DVECTOR *xy;
    s32 i;
    s32 scale;
    s32 dist;
    s32 cx;
    s32 y3;
    s32 sn;
    POLY_FT4 *prim;
    long flag;
    s32 v;
    s32 c;
    s32 w;
    s32 sy;
    s32 r;
    s32 h;
    Emitter *e;
    s32 x3;
    ParticleDef *def;
    SVECTOR d;
    VECTOR unused;
    SVECTOR unused2;
    s32 a;
    s32 semi;
    s32 x1;
    s32 y0;
    s32 y;
    s32 y1;
    s32 x2;
    s32 y2;
    s32 x;
    s32 j;
    Particle *pt;
    s32 flags;
    s32 sx;
    u16 inRange;
    long p;
    s32 z;
    s32 cy;
    s32 x0;

    if (D_80083940 == 0 || D_80083C04->unk164 != 0)
    {
        return;
    }
    xy = &sxy;
    for (i = 0; i < 32; i++)
    {
        if (!((D_80083940 >> i) & 1))
        {
            continue;
        }
        e = &D_801BB690[i];
        def = &D_8007A8D0[e->type];
        if ((e->flags & 0x800) && (s16)func_8005C2B4(i, e, def) == 0)
        {
            continue;
        }
        pt = e->particles;
        e->flags = (e->flags & 4) ? (e->flags & ~4) : (e->flags | 4);
        flags = def->flags;
        e->retries++;
        PFLAGS = flags;
        semi = 0;
        dist = e->unk2A;
        if (PLAYER->unk27C <= PLAYER->unk1F8 && !(flags & 0x100))
        {
            semi = 1;
        }
        if (--e->unk28 == -1)
        {
            goto kill;
        }
        if ((flags & 0x100) && PLAYER->unk27C > PLAYER->unk1F8)
        {
            goto kill;
        }
        if ((flags & 0x200) && PLAYER->unk27C <= PLAYER->unk1F8)
        {
            goto kill;
        }
        if (e->flags & 0x1000)
        {
            if (PLAYER->unk27C > PLAYER->unk1F8)
            {
                goto kill;
            }
        }
        else if (PLAYER->unk27C <= PLAYER->unk1F8)
        {
            goto kill;
        }
        if (ABS(d.vx = e->pos.vx - D_80083C04->unk14) > dist)
        {
            goto kill;
        }
        if (ABS(d.vy = e->pos.vy - D_80083C04->unk18) > dist)
        {
            goto kill;
        }
        if (ABS(d.vz = e->pos.vz - D_80083C04->unk1C) > dist)
        {
            goto kill;
        }
        PushMatrix();
        RotTrans(&d, (VECTOR *)m.t, &flag);
        SetRotMatrix(rot);
        SetTransMatrix(&m);
        z = RotTransPers(&d, (long *)xy, &p, &flag) >> 1;
        PopMatrix();
        if (z == 0)
        {
            goto kill;
        }
        scale = 0x3C000 / z;
        if ((e->flags & 0x20) && z > 400)
        {
            e->flags &= ~0x20;
            for (j = 0; j < e->count; j++, pt++)
            {
                pt->life = ((scale * (s16)pt->life) >> 12) + 2;
                pt->life2 = ((scale * (s16)pt->life2) >> 12) + 2;
            }
            pt = e->particles;
        }
        z -= 32;
        inRange = (u32)(z - 1) < 0x7CF;
        for (j = 0; j < e->count; pt++, j++)
        {
            if (pt->unk2A != 0)
            {
                pt->unk2A--;
                continue;
            }
            if (inRange)
            {
                prim = func_8005D07C(def, e, pt, semi);
                x = ((scale * pt->unk10) >> 12) + xy->vx;
                if (x > 0)
                {
                    y = ((scale * pt->unk12) >> 12) + xy->vy;
                    if (y > 0)
                    {
                        if ((PFLAGS & 0x80) || (e->flags & 0x20))
                        {
                            w = ((scale * (s16)pt->life) >> 12) + 2;
                            h = ((scale * (s16)pt->life2) >> 12) + 2;
                        }
                        else
                        {
                            w = (s16)pt->life;
                            h = (s16)pt->life2;
                        }
                        if (PFLAGS & 4)
                        {
                            pt->unk0 += pt->unk8;
                            a = pt->unk0 & 0xFF;
                            flags = D_801BC5C8[(a + 64) & 0xFF];
                            sn = D_801BC5C8[a];
                            cy = (flags * h) >> 7;
                            sx = (sn * w) >> 7;
                            sy = (sn * h) >> 7;
                            cx = (flags * w) >> 7;
                            x0 = x + sx;
                            y0 = y - cy;
                            x1 = x + cx;
                            y1 = y + sy;
                            x2 = x - cx;
                            y2 = y - sy;
                            if (PFLAGS & 2)
                            {
                                x3 = x2;
                                y3 = y2;
                            }
                            else
                            {
                                x3 = x - sx;
                                y3 = y + cy;
                            }
                            setXY4(prim, x0, y0, x1, y1, x2, y2, x3, y3);
                        }
                        else
                        {
                            w >>= 1;
                            h >>= 1;
                            setXY4(prim, x - w, y - h, x + w, y - h, x - w, y + h, x + w, y + h);
                        }
                        addPrim(D_80083C1C + ((z >> 1) & 0x7FF), prim);
                    }
                }
            }
            if (pt->size2 != 0 && e->retries >= pt->size2)
            {
                pt->size2 = e->retries + pt->size;
                pt->unk10 = def->unk7 ? JITTER(def->unk7) : 0;
                pt->unk12 = def->unk8 ? JITTER(def->unk8) : 0;
                pt->unk22 = def->unk2 ? JITTER(def->unk2) : 0;
                r = 0;
                if (def->unk3 != 0)
                {
                    if (def->flags & 0x800)
                    {
                        r = -def->unk3 - rand() % ((def->unk3 >> 1) + 1);
                    }
                    else if (def->flags & 0x400)
                    {
                        r = -(rand() % def->unk3);
                    }
                    else
                    {
                        r = JITTER(def->unk3);
                    }
                }
                pt->unk24 = r;
                if (def->flags & 0x20)
                {
                    c = 0;
                    if (def->colorJitter != 0)
                    {
                        c = JITTER(def->colorJitter);
                    }
                    pt->r = func_8005C624(def->r, c);
                    pt->g = func_8005C624(def->g, c);
                    pt->b = func_8005C624(def->b, c);
                }
            }
            else
            {
                v = pt->unk24;
                if (ABS(v) < def->unk4)
                {
                    if (PLAYER->unk27C > PLAYER->unk1F8 || (PFLAGS & 0x100))
                    {
                        sn = v + def->unkE;
                    }
                    else
                    {
                        sn = v;
                    }
                    pt->unk24 = sn;
                }
                if (semi && !(D_80083C04->frame & 3))
                {
                    pt->unk24 >>= 1;
                    pt->unk22 >>= 1;
                }
                pt->unk12 += pt->unk24;
                if (PFLAGS & 8)
                {
                    x = pt->unk10;
                    r = rand();
                    if (r & 1)
                    {
                        y3 = x;
                    }
                    else if (r & 2)
                    {
                        y3 = x - pt->unk22;
                    }
                    else
                    {
                        y3 = x + pt->unk22;
                    }
                    pt->unk10 = y3;
                }
                else
                {
                    pt->unk10 += pt->unk22;
                }
                v = pt->unk22;
                if (v != 0 && def->unkF != 0)
                {
                    if (ABS(v) < def->unkF)
                    {
                        pt->unk22 = 0;
                    }
                    else if (def->unkF < v)
                    {
                        pt->unk22 = v - def->unkF;
                    }
                    else
                    {
                        s32 off = v + def->unkF;

                        pt->unk22 = off;
                    }
                }
            }
        }
        continue;
kill:
        func_8005C124(i, e, def);
    }
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/particle", func_8005D1B8);
#endif

/* Script commands. */
s32 func_8005DDD8(void)
{
    VECTOR v;

    v.vx = *(s32 *)SCRATCHPAD_ADDR(0x24);
    v.vy = *(s32 *)SCRATCHPAD_ADDR(0x40);
    v.vz = *(s32 *)SCRATCHPAD_ADDR(0x5C);
    script->result = (s16)func_8005C668(*(s32 *)SCRATCHPAD_ADDR(0x8), &v, *(s32 *)SCRATCHPAD_ADDR(0x78), *(s32 *)SCRATCHPAD_ADDR(0x94));
    return 2;
}

s32 func_8005DE40(void)
{
    func_8005CF08(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24), *(s32 *)SCRATCHPAD_ADDR(0x40), *(s32 *)SCRATCHPAD_ADDR(0x5C));
    return 2;
}

s32 func_8005DE80(void)
{
    D_801BB664[*(s32 *)SCRATCHPAD_ADDR(0x8)].unk2A = *(s32 *)SCRATCHPAD_ADDR(0x24);
    return 2;
}

s32 func_8005DEBC(void)
{
    VECTOR v;

    v.vx = *(s32 *)SCRATCHPAD_ADDR(0x24);
    v.vy = *(s32 *)SCRATCHPAD_ADDR(0x40);
    v.vz = *(s32 *)SCRATCHPAD_ADDR(0x5C);
    func_8005CE48(*(s32 *)SCRATCHPAD_ADDR(0x8), &v);
    return 2;
}

s32 func_8005DF08(void)
{
    func_8005CEC4(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}

s32 func_8005DF38(void)
{
    script->result = D_80083D00;
    return 2;
}

/* Initialised data (.data) of this file. */
extern const char D_80035B6C[];

/*
 * The particle effects (D_8007A8D0), then the pad button bit of each button slot
 * (D_8007ABFC, read by buttons.c): on their own those 8 bytes would go to .sdata.
 */
struct
{
    ParticleDef effects[29];
    u8 buttonBits[8];
} particleData = {
    {
        {0x78, 0, 0xA, 3, 0xA, 0x32, 0, 1, 0, 0x80, 0x80, 0x80, 0x32, 3, -10, 0, 0, 2, 425, D_80083938},
        {0xA,  0xF,  0x14, 0x14, 0x1E, 0x1E, 0,     0,  0,   0x96,
         0x96, 0x96, 0x50, 3,    1,    0,    0x202, 25, 513, (char *)D_80035B6C},
        {0x14, 0, 0x3C, 0x46, 0x96, 0x1E, 0, 2, 2, 0x96, 0x1E, 0x32, 0x32, 4, 10, 0, 0x202, 10, 1, D_80083930},
        {0x14, 0, 0x50, 0x50, 0x96, 0x1E, 0, 0xA, 0xA, 0x28, 0x96, 0x5A, 0x32, 4, 10, 0, 0x202, 10, 1, D_80083930},
        {0x28, 0, 0x32, 0x96, 0xC8, 0x1E, 0, 0x64, 0x64, 0x28, 0x96, 0x5A, 0x32, 4, 10, 0, 0x202, 13, 33, D_80083930},
        {0x14, 0xC, 0xA, 0x14, 0x1E, 0x50, 0, 0, 0, 0x80, 0x80, 0x80, 0x50, 0, -6, 0, 0x202, 9, 97, (char *)D_80035B6C},
        {0x23, 0, 0x3C, 0x78, 0x96, 0xC8, 0xC8, 0xF, 0xF, 0x64, 0x64, 0x64, 0x32, 0, 10, 0, 0, 10, 7, D_80083928},
        {0x23, 0, 0x3C, 0x78, 0x96, 0x64, 0x64, 0xA, 0xA, 0x64, 0x64, 0x64, 0x32, 0, 10, 0, 0, 10, 7, D_80083928},
        {0x23, 0, 0x3C, 0x78, 0x96, 0x32, 0x32, 5, 5, 0x1E, 0x14, 0xA, 0x4B, 0, 10, 0, 0, 10, 6, D_80083928},
        {0x1E, 0, 6, 0, 0x19, 0x5A, 0, 0, 0xA, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, 0x202, 5, 681, D_80083930},
        {0xA, 0, 6, 0, 0xA, 0x41, 0, 0, 2, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, 0x202, 20, 41, D_80083930},
        {0x14, 0, 1, 1, 4, 0x37, 0, 0x32, 0x1E, 0x82, 0x69, 0x45, 0x19, 4, -1, 0, 0x202, 10, 169, D_80083930},
        {0x23, 0, 0x3C, 0x8C, 0x96, 0x50, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, 0x202, 10, 5, D_80083920},
        {0x23, 0, 0x3C, 0x8C, 0x96, 0x50, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, 0x202, 10, 5, D_80083918},
        {0x14, 0, 5, 5, 0x96, 0x3C, 0, 0x32, 0x32, 0xC8, 0xC8, 0xC8, 0x1E, 0, 10, 0, 0x202, 25, 33, (char *)D_80035B6C},
        {0x14, 0, 0xA, 0x32, 0x46, 0xF, 0, 2, 2, 0x14, 0x78, 0x14, 0x32, 4, 5, 0, 0x202, 10, 1025, D_80083930},
        {0xD,  0,    0x19, 0x2D, 0x32, 0x78, 0,     0x32, 0x32, 0,
         0x3C, 0xB4, 0x1E, 0,    8,    0,    0x202, 10,   33,   (char *)D_80035B6C},
        {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, 0x202, 10, 5, D_80083910},
        {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, 0x202, 10, 5, D_80083908},
        {0x23, 0, 0x3C, 0x8C, 0x96, 0x6E, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, 0x202, 10, 5, D_80083900},
        {0xA, 0, 0x14, 0x14, 0x96, 0x28, 0, 0xA, 0xA, 0x14, 0x64, 0x50, 0x32, 0, 10, 0, 0x202, 10, 33, D_80083930},
        {0x23, 0, 0x3C, 0x8C, 0x96, 0x5A, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, 0x202, 10, 5, D_800838F8},
        {0x23, 0, 0x3C, 0x8C, 0x96, 0x6E, 0, 0, 0, 0x78, 0x78, 0x78, 0x32, 0, 10, 0, 0x202, 10, 5, D_800838F0},
        {0x14, 0,    0x19, 0x3C, 0x96, 0x3C, 0,     0x32, 0,    0x20,
         0x40, 0x58, 0xF,  4,    10,   0,    0x202, 3,    2593, (char *)D_80035B6C},
        {0x14, 0, 0xA, 0x1E, 0x96, 0x1E, 0, 8, 8, 0x20, 0x40, 0x58, 0xF, 4, 5, 0, 0x202, 5, 1569, (char *)D_80035B6C},
        {0xE, 0, 3, 0xF, 0x82, 0x3C, 0, 0x3C, 0, 0x20, 0x40, 0x58, 0xF, 4, 3, 0, 0x202, 6, 2593, (char *)D_80035B6C},
        {0x28, 0, 0x14, 0, 4, 0x32, 0, 0x8C, 0xA, 0x14, 0x80, 0x4E, 0x32, 3, -2, 0, 0, 4, 169, D_80083938},
        {0x1E, 0, 6, 0, 0x19, 0x5A, 0, 0x8C, 0xA, 0x78, 0x78, 0x78, 0x19, 4, -2, 0, 0x202, 5, 681, D_80083930},
        {0x78, 0,    0x50, 0x13, 0x14, 0x64, 0x32,  0x14, 0x14, 0x80,
         0x80, 0x80, 0x19, 5,    2,    3,    0x202, 2,    1153, D_800838E8},
    },
    {0x08, 0x02, 0x04, 0x01, 0x10, 0x20, 0x40, 0x80},
};
