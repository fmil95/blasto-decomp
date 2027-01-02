/*
 * draw.c: sprite and primitive drawing helpers.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "draw.h"
#ifdef PLATFORM_PC
#include "psxpc.h"
#endif

s32 D_800CDD20;
s32 D_800CDED0;
s32 D_800CDCC8;
s32 D_800CDE28;
s32 D_800CCC94;
s32 D_800CCC98;
s32 D_800CCC9C;

#ifdef PLATFORM_PC
/* The loading screen's two cross a Hor+ screen in the time they take over the PS1's 512 columns, and the
 * one behind starts far enough back not to reach the other while either shows. */
#define CHASE_X(x)  (SCREEN_LEFT + (x) * (SCREEN_RIGHT - SCREEN_LEFT) / 0x200)
#define CHASE_LEFT  0
#define CHASE_RIGHT 0x200
#define CHASE_BACK  0x2FC
#else
#define CHASE_X(x)  (x)
#define CHASE_LEFT  SCREEN_LEFT
#define CHASE_RIGHT SCREEN_RIGHT
#define CHASE_BACK  0x2DA
#endif

void func_8003EE40(void)
{
    POLY_FT4 p;

    func_8007CC08();
    D_800CDD20++;
    func_80061268();
    if (++D_800CDED0 == 6)
    {
        D_800CDED0 = 0;
        ResetRCnt(RCntCNT1);
    }
    if (D_800CCC94 != 0 && D_800CCC98 != 0)
    {
        if ((D_800CDCC8 | D_800CDE28) == 0)
        {
            D_800CDCC8 = CHASE_LEFT - CHASE_BACK;
            D_800CDE28 = CHASE_LEFT - 0x50;
        }
        if (D_800CDCC8 > CHASE_RIGHT)
        {
            D_800CDCC8 = CHASE_RIGHT;
        }
        if (D_800CDE28 > CHASE_RIGHT)
        {
            D_800CDE28 = CHASE_RIGHT;
        }
        if (D_800CCC9C < 0x100)
        {
            D_800CCC9C = (D_800CCC9C + 1) & 0x3F;
        }
        SetPolyFT4(&p);
        setRGB0(&p, 0x64, 0x64, 0x64);
        p.tpage = GetTPage(1, 0, 0, 0x100);
        p.clut = GetClut(0, 0x1FF);
        setUVWH(&p, (D_800CCC9C & 0xC) << 4, ((D_800CCC9C & 0x10) << 2) + 0x80, 0x3F, 0x3F);
        setXYWH(&p, CHASE_X(D_800CDE28), 0x32, 0x5C, 0x40);
        DrawPrim(&p);
        setXYWH(&p, CHASE_X(D_800CDCC8), 0x32, 0x5C, 0x40);
        setUVWH(&p, (D_800CCC9C & 0xC) << 4, (D_800CCC9C & 0x10) << 2, 0x3F, 0x3F);
        DrawPrim(&p);
        p.tpage = GetTPage(1, 0, 0x80, 0x100);
        setXYWH(&p, 0x180, 0xC0, 0x5C, 0x20);
        setUVWH(&p, (D_800CCC9C >> 4) << 6, (D_800CCC9C & 0xE) << 4, 0x3F, 0x1F);
        DrawPrim(&p);
        D_800CDE28++;
        D_800CDCC8 += 2;
    }
    else
    {
        D_800CDE28 = 0;
        D_800CDCC8 = 0;
    }
}

void func_8003F114(MATRIX *m, DObj *o)
{
    MATRIX mat1;
    MATRIX mat2;
    SVECTOR sv1;
    VECTOR scale;
    SVECTOR zero;
    VECTOR v;
    long flag;
    MATRIX *cur;
    s32 hidden;
    s32 restored;
    s32 r;
    DSub *sub;

    restored = 0;
    zero.vx = 0;
    zero.vy = 0;
    zero.vz = 0;
    while (o != NULL)
    {
        o->unk47E = 0;
        if (o->unk470 == 0)
        {
            if (o->unk460 != 0 && D_800CDC9C->unk164 == 0)
            {
                func_8003E3A8(o);
            }
            if (o->unkCC != 0)
            {
                func_8008A760(o);
            }
            if (o->unk480 != 0)
            {
                RotMatrix(&o->rot, &mat2);
            }
            else
            {
                RotMatrixYXZ(&o->rot, &mat2);
            }
            if (o->unk254 != 0x1000 || o->unk256 != 0x1000 || o->unk258 != 0x1000)
            {
                scale.vx = o->unk254;
                scale.vy = o->unk256;
                scale.vz = o->unk258;
                ScaleMatrix(&mat2, &scale);
            }
            if (o->parent != NULL)
            {
                hidden = 0;
                if (o->unk484 != 0 || o->parent->unk484 != 0 || o->parent->unk47E == 0)
                {
                    hidden = 1;
                }
            }
            else
            {
                hidden = o->unk484;
            }
            if (o->unk48 != NULL && o->unk48->unk88 == 0)
            {
                hidden = 1;
            }
            if (o->unk482 != 0)
            {
                hidden = 1;
            }
            if (o->unk482 & 1)
            {
                o->unk482 &= ~1;
            }
            if (o->parent != NULL)
            {
                sv1.vx = o->pos.vx;
                sv1.vy = o->pos.vy;
                sv1.vz = o->pos.vz;
            }
            else if (o->unk488 == 0)
            {
                sv1.vx = o->pos.vx - D_800CDC9C->camPos.vx;
                sv1.vy = o->pos.vy - D_800CDC9C->camPos.vy;
                sv1.vz = o->pos.vz - D_800CDC9C->camPos.vz;
                if (ABS(o->pos.vx - D_800CDC9C->camPos.vx) > 30000)
                {
                    hidden = 1;
                }
                if (ABS(o->pos.vy - D_800CDC9C->camPos.vy) > 30000)
                {
                    hidden = 1;
                }
                if (ABS(o->pos.vz - D_800CDC9C->camPos.vz) > 30000)
                {
                    hidden = 1;
                }
            }
            if (o->unk47A != 0)
            {
                SetRotMatrix(&o->mat);
                SetTransMatrix(&o->mat);
                restored = 1;
                cur = &mat1;
            }
            else
            {
                if (restored != 0)
                {
                    SetRotMatrix(m);
                    SetTransMatrix(m);
                    restored = 0;
                }
                cur = &o->mat;
            }
            if (o->unk488 == 0)
            {
                RotTrans(&sv1, (VECTOR *)cur->t, &flag);
            }
            PushMatrix();
            if (hidden == 0 && o->unk64 != NULL && o->unk64->unk58 == NULL)
            {
                if (o->unk488 == 0)
                {
                    func_8003E160(o, &mat2, 0);
                }
                else
                {
                    func_8003E160(o, m, 0);
                }
            }
            if (o->unk488 == 0)
            {
                MulMatrix0(o->unk47A != 0 ? &o->mat : m, &mat2, cur);
            }
            else
            {
                *cur = mat2;
                cur->t[0] = o->pos.vx;
                cur->t[1] = o->pos.vy;
                cur->t[2] = o->pos.vz;
            }
            SetRotMatrix(cur);
            SetTransMatrix(cur);
#ifdef PLATFORM_PC
            psx_tween_matrix(cur, o, 0);
            if (o->unk488 != 0)
            {
                psx_exact_scale(PSX_EXACT_WORLD | PSX_EXACT_HELD); /* and its children */
            }
#endif
            RotTrans(&zero, &v, &flag);
            r = o->unk206;
            if (r == 0)
            {
                r = 500;
            }
            sub = o->unk64;
            if (sub != NULL)
            {
                if (D_800CDC9C->unk260 == -1 || D_800CDC9C->unk2E0 != 0)
                {
                    if (sub->unk1C[0] == 0x5A)
                    {
                        r = 6500;
                    }
                    if (sub->unk58 != NULL)
                    {
                        r = o->unk20A * 2;
                    }
                    if (abs(VIEW_X(v.vx)) < v.vz + r && v.vz > -(r / 2) && v.vz < 20000 && hidden == 0 &&
                        abs(v.vy * 2) < v.vz + r)
                    {
                        o->unk47E = -1;
                        if (sub->unk58 != NULL || o->unk74 != NULL)
                        {
                            func_80085AE4(o, cur, sub);
                        }
                        else if (sub->unk54 != NULL || o->unk70 != NULL)
                        {
                            func_8004FE88(o, cur, sub);
                        }
                    }
                }
            }
            else
            {
                o->unk47E = (hidden == 0);
            }
            if (o->child != NULL)
            {
                func_8003F114(cur, o->child);
            }
#ifdef PLATFORM_PC
            if (o->unk488 != 0)
            {
                psx_exact_scale(PSX_EXACT_WORLD);
            }
#endif
            PopMatrix();
        }
        o = o->next;
    }
}

typedef struct DTree
{
    u8 unk0[0x2C];
    u8 *unk2C;
} DTree;

extern s32 D_800CDE4C;
extern void *func_8003C85C();
extern DSub *func_8003DEC4();
extern s32 func_8007A73C();
extern DTree *func_80057800();
extern s32 func_80080D58();
extern s32 func_80080DD0();
extern void func_80081358();
extern s32 D_800BFCD4[];

DObj *func_8003F728(DObj *parent, char *name)
{
    DObj *o;
    DSub *sub;
    DModel *m;
    DTree *t;
    DEnt *e;
    s32 idx;
    s32 k;
    s32 j;
    s32 r;

    o = func_8003C85C(D_800CDE4C);
    sub = func_8003DEC4(name);
    if (name == NULL || name[0] == 0)
    {
        o->unk2C8 = -1;
    }
    else
    {
        o->unk2C8 = func_8007A73C(name);
    }
    o->unk50 = NULL;
    o->unk64 = sub;
    if (D_800CDC9C->unk54 != NULL && parent == NULL)
    {
        o->unk284 = 0x118;
    }
    if (o->unk64 != NULL && o->unk64->unk58 != NULL)
    {
        o->unk284 = 0;
    }
    o->unk68 = D_800CDC9C;
    o->unk482 = 3;
    o->unk104 = 1234567890;
    o->unk254 = 0x1000;
    o->unk256 = 0x1000;
    o->unk258 = 0x1000;
    o->unk370 = 0x80;
    o->unk371 = 0x80;
    o->unk372 = 0x80;
    o->unk36C = 0x7D00;
    o->unkC8 = 0;
    o->unkE8 = 0;
    o->unkEC = 0;
    o->unk368 = 0;
    o->unk36A = 0;
    o->unk460 = 0;
    o->unk48C = -1;
    if (sub != NULL)
    {
        if (sub->unk58 != NULL)
        {
            m = sub->unk58;
            o->unk204 = m->unk0;
            o->unk206 = m->unk4;
            o->unk208 = m->unk8;
            idx = func_800550F8(m->name);
            if (idx != 0 && (t = func_80057800(m->name)) != NULL)
            {
                o->unk20A = *(s32 *)(t->unk2C + idx * 0xB8 - 0x10);
            }
            if (o->unk20A == 0)
            {
                o->unkC8 = 2;
                if ((m->unk0 >= m->unk4 && m->unk0 >= m->unk8))
                {
                    o->unk20A = m->unk0;
                }
                else if (m->unk4 >= m->unk0 && m->unk4 >= m->unk8)
                {
                    o->unk20A = m->unk4;
                }
                else if (m->unk8 >= m->unk4 && m->unk8 >= m->unk0)
                {
                    o->unk20A = m->unk8;
                }
            }
            o->unk20E = m->unk4 / 2;
            o->unk64->unk38++;
            o->unk6C = (u8 *)sub->unk58 + sub->unk58->unk74;
            e = o->unk6C;
            for (k = 0; k < 20; k++)
            {
                for (j = 0; j < m->count[k]; j++)
                {
                    if (e->unkE >> 10)
                    {
                        r = func_80080D58((s16)e->unkE >> 10, e->unk16, o, func_80057800(name));
                        if (r == 0)
                        {
                            r = func_80080DD0((s16)e->unkE >> 10, e->unk16, 0, 0, o, func_80057800(name));
                            if (r == 0)
                            {
                                goto next;
                            }
                        }
                        func_80081358(r, k, e, 0);
                    }
next:
                    e = (DEnt *)((u8 *)e + D_800BFCD4[k]);
                }
            }
        }
        if (sub->unk54 != NULL)
        {
            o->unk64->unk38++;
            o->unk6C = (u8 *)sub->unk54 + sub->unk54->unk90;
        }
    }
    if (parent != NULL)
    {
        o->next = parent->child;
        if (parent->child != NULL)
        {
            parent->child->prev = o;
        }
        parent->child = o;
        o->parent = parent;
    }
    else
    {
        o->next = D_800CDC9C->unk44;
        if (D_800CDC9C->unk44 != NULL)
        {
            D_800CDC9C->unk44->prev = o;
        }
        D_800CDC9C->unk44 = o;
    }
    if ((o->unk1C = D_800CDC9C->unk48) != NULL)
    {
        D_800CDC9C->unk48->unk20 = o;
    }
    D_800CDC9C->unk48 = o;
    o->unk6C = NULL;
    return o;
}
extern s32 D_800CDE4C;
extern s32 D_800CCC80;
extern void func_8006371C();
extern void func_80063878();
extern void func_800667A0();
extern void func_800539B8();
extern u8 *func_80054A9C();
extern void func_8005504C();
extern s32 func_800550F8();
extern void func_80054F94();
extern void func_80085534();
extern void func_800811A8();
extern void func_800878C0();
extern void func_800878E8();
extern void func_8003D2B8();
extern void func_8003CAF4();
extern void func_8003C8CC();
extern void func_8009BD9C();

void func_8003FBF8(DObj *o, s32 mode)
{
    u8 *r;
    u8 *q;

    if (mode == 0 || mode == 2)
    {
        o->unk470 = 1;
        if (o->unk50 == NULL || o->unk50->unk14 == 0x7FFFFFFF)
        {
            func_8006371C(o, 0x2B, 0);
            if (o->unk3EC != 0)
            {
                o->unk48->unk50[o->unk3EC] = 1;
            }
        }
        if (o->unk460 != 0)
        {
            func_8003CAF4(&o->unk460);
        }
        if (mode == 2 && o->next != NULL)
        {
            func_8003FBF8(o->next, 2);
        }
        if (o->child != NULL)
        {
            func_8003FBF8(o->child, 2);
        }
        return;
    }
    if (o->unk374++ < 2)
    {
        return;
    }
    if (o->unk3EC != 0 && o->unk48 != NULL && o->unk50 != NULL && D_800CDC9C->unk170 < o->unk50->unk14)
    {
        o->unk48->unk50[o->unk3EC] = 1;
    }
    func_80063878(o);
    func_800667A0(o);
    if (o->unk64 != NULL)
    {
        func_800539B8(o);
        o->unk64->unk48 = D_800CDC9C->unk170;
        o->unk64->unk38--;
        if (o->unk64->unk54 != 0)
        {
            if (o->unk64->unk38 == 0 && (q = func_80054A9C(o->unk64->unk1C)) != NULL && q[0xA] == 0)
            {
                func_8005504C(o->unk64);
            }
        }
        else if (o->unk64->unk58 != 0 && o->unk64->unk38 == 0)
        {
            r = func_80054A9C(o->unk64->unk1C);
            if (r != NULL && r[0xA] == 0 && func_800550F8(o->unk64->unk1C) != 0)
            {
                func_80054F94(o->unk64);
                func_80085534(o->unk64, o->unk48);
                r[9] = 0;
            }
        }
    }
    if (o->unk7C != NULL)
    {
        func_8009BD9C(*o->unk7C);
    }
    if (o->unk78 != NULL)
    {
        func_8009BD9C(o->unk78);
    }
    if (o->next != NULL)
    {
        o->next->prev = o->prev;
    }
    if (o->prev != NULL)
    {
        o->prev->next = o->next;
    }
    else if (o->parent != NULL)
    {
        o->parent->child = o->next;
    }
    else
    {
        D_800CDC9C->unk44 = o->next;
    }
    while (o->unk38 != NULL)
    {
        func_800811A8(o->unk38);
    }
    func_800878C0(o->unk3F0);
    if (o->unkCC != 0x29A)
    {
        func_800878E8(o->unkCC);
    }
    if (o->unk45C != 0)
    {
        func_8003D2B8(o->unk45C, D_800CCC80);
    }
    if (o->unk460 != 0)
    {
        func_8003CAF4(&o->unk460);
    }
    if (o->unk1C != NULL)
    {
        o->unk1C->unk20 = o->unk20;
    }
    if (o->unk20 != NULL)
    {
        o->unk20->unk1C = o->unk1C;
    }
    else
    {
        D_800CDC9C->unk48 = o->unk1C;
    }
    if (o->unk70 != NULL)
    {
        func_8009BD9C(o->unk70);
    }
    if (o->unk74 != NULL)
    {
        func_8009BD9C(o->unk74);
    }
    func_8003C8CC(D_800CDE4C, o);
}

s32 func_80040038(u8 *o)
{
    s32 v = *(s32 *)(o + 0xCC);
    s32 h;

    if (v == 0 || v == 0x29A)
    {
        h = func_8008810C(0x27, (s32 *)(o + 0x1F4), 0);
        *(s32 *)(o + 0xCC) = h;
        if (h == 0)
        {
            *(s32 *)(o + 0xCC) = 0x29A;
        }
        else
        {
            func_80087CB0(h, 0x3C, 0x3C, 0x3C);
        }
        *(s32 *)(o + 0xDC) = 1;
        *(s32 *)(o + 0xD0) = *(s32 *)(o + 0x1F8);
        return *(s32 *)(o + 0xCC);
    }
    return 0;
}

s32 func_800400C0(void)
{
    script->result = func_80040038(D_800CDC64 - 0x10);
    return 2;
}
