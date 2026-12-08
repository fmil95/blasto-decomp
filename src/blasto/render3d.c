/*
 * render3d.c: GTE-based drawing of 3D shapes.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "render3d.h"
#include <inline_c.h>

u8 *D_800CDE90;

s32 D_800CDD90;

u8 *D_800CDCE8;

extern s32 D_800CCD38;
extern s32 func_8004EEDC();

Pool *D_800CDC2C;

extern void func_8003D4CC();
extern void func_8009BD9C();

#ifdef NON_MATCHING
typedef struct TexEnt
{
    /* 0x00 */ u32 w : 8;
    u32 h : 8;
    u32 x : 10;
    u32 pad0 : 6;
    /* 0x04 */ u32 y : 10;
    u32 mode : 4;
    u32 pad1 : 18;
    /* 0x08 */ u32 v : 8;
    u32 clut : 12;
    u32 pad2 : 12;
    /* 0x0C */ u32 cx : 10;
    u32 cy : 10;
    u32 mode2 : 4;
    u8 flags;
    /* 0x10 */ u8 u0;
    /* 0x11 */ u8 v0;
    /* 0x12 */ u8 w0;
    /* 0x13 */ u8 h0;
    /* 0x14 */ u16 tpage;
    /* 0x16 */ u16 clutid;
    /* 0x18 */ u16 count;
    /* 0x1A */ u8 pad1A[0x28 - 0x1A];
} TexEnt;

typedef struct TexDesc
{
    /* 0x0 */ u16 w;
    /* 0x2 */ s16 h;
    /* 0x4 */ s16 mode;
    /* 0x6 */ s16 idx;
    /* 0x8 */ s32 off;
} TexDesc;

extern TexEnt D_800D11E0[];
extern s32 func_8003DCDC(void);
extern s32 func_8003DBF8(void);
extern s32 func_8003D648();

void func_8004DAAC(u8 *ents, u8 *data, s32 count, s32 b, s32 name)
{
    TexEnt *e;
    u8 *pix;
    RECT rect;
    s32 cx;
    s32 i;
    s32 u;
    s32 x;
    s32 t;
    s16 w;
    s32 n;
    u8 *src;
    TexDesc *base;

    base = (TexDesc *)(data + b);
    for (i = 0; i < count; i++)
    {
        if (name != 0)
        {
            e = &D_800D11E0[(*(s16 **)((u8 *)name + 0x5C))[base[i].idx]];
        }
        else
        {
            e = &((TexEnt *)ents)[base[i].idx];
        }
        if (!(e->flags & 1))
        {
            e->flags = (e->flags & ~1) | 2;
            if (name != 0)
            {
                e->clut = func_8003DCDC();
            }
            else
            {
                e->clut = func_8003DBF8();
            }
            e->mode = base[i].mode;
            x = (s16)base[i].w;
            if (base[i].mode == 4)
            {
                x = (s16)base[i].w >> 1;
            }
            if (!func_8003D648(x, base[i].h, e))
            {
                func_8003DC64(e->clut);
                continue;
            }
            e->tpage = GetTPage(base[i].mode != 4, 1, e->x & 0x3C0, e->y & 0x300);
            e->clutid = GetClut((e->clut & 0xF00) ? ((e->clut >> 8) << 6) + 0x2C0 : 0x300, ((u8 *)e)[9]);
            cx = 0x300;
            if (e->clut & 0xF00)
            {
                cx = ((e->clut >> 8) << 6) + 0x2C0;
            }
            e->cx = cx;
            e->cy = ((u8 *)e)[9];
            t = e->x & 0x3F;
            if (base[i].mode == 4)
            {
                u = t << 2;
            }
            else
            {
                u = t << 1;
            }
            e->flags |= 1;
            e->u0 = u;
            e->v0 = ((u8 *)e)[4];
            e->count = 0;
            e->w0 = base[i].w;
            e->h0 = base[i].h;
            e->mode2 = base[i].mode;
            pix = base[i].off + (u8 *)&base[i];
            x = (s16)base[i].w;
            rect.w = base[i].mode == 4 ? x >> 2 : x >> 1;
            rect.h = base[i].h;
            rect.x = e->x;
            rect.y = e->y;
            LoadImage(&rect, (u_long *)pix);
            rect.x = e->cx;
            rect.y = e->cy;
            rect.w = name != 0 ? 0x40 : 0x100;
            rect.h = 1;
            n = (s16)base[i].w * base[i].h;
            src = pix + n;
            if (base[i].mode == 4)
            {
                src = pix + (n >> 1);
            }
            LoadImage(&rect, (u_long *)src);
        }
        e->count++;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/render3d", func_8004DAAC);
#endif

void func_8004DE64(Shape *n)
{
    s32 i;
    ShapeEnt *e;
    ShapeEnt *ents;

    if (n->prev != NULL)
    {
        n->prev->next = n->next;
    }
    if (n->next != NULL)
    {
        n->next->prev = n->prev;
    }
    else
    {
        D_800CCC74 = (u8 *)n->prev;
    }
    ents = n->ents;
    if (ents != NULL)
    {
        i = 0;
        while (i < n->count)
        {
            e = &ents[i];
            if (e->fC.b[3] & 1)
            {
                func_8003D4CC((e->f8.w >> 20) & 0xF, e->f4.b[2], e->f8.b[3]);
                func_8003DC64((e->f8.w >> 8) & 0xFFF);
            }
            i++;
        }
    }
    if (n->ents != NULL)
    {
        func_8009BD9C(n->ents);
    }
    func_8009BD9C(n->mem54);
    func_8003C8CC(D_800CD2E4, n);
}

s16 D_800CDDB8;

Shape *func_8004DF88(u8 *data, char *name)
{
    char buf[0x68];
    u8 *h = data;
    Shape *n;
    u8 *p;
    u8 *q;
    s32 i;
    s32 j;
    s32 size;

    if (strcmp(D_800CCDDC, name) == 0)
    {
        return NULL;
    }
    if (*(s32 *)(h + 0xC) != 0x103)
    {
        return NULL;
    }
    if (*(s32 *)h != 0xBADCAFE)
    {
        return NULL;
    }
    n = func_8003C85C(D_800CD2E4);
    n->f48 = *(s32 *)((u8 *)D_800CDC9C + 0x170);
    size = *(s32 *)(h + 0x14) - *(s32 *)(h + 0x70);
    D_800CD8D8 = 1;
    n->mem54 = func_8009BD2C(size, 0, 1);
    D_800CD8D8 = 0;
    if (n == NULL)
    {
        func_8009BD9C(0);
        return NULL;
    }
    func_8009BC28((s32)n->mem54, (s32)h, *(s32 *)(h + 0x14) - *(s32 *)(h + 0x70));
    h = n->mem54;
    n->f40 = *(s32 *)(h + 4);
    n->prev = (Shape *)D_800CCC74;
    if (D_800CCC74 != NULL)
    {
        ((Shape *)D_800CCC74)->next = n;
    }
    D_800CCC74 = (u8 *)n;
    strcpy(n->name, name);
    n->count = *(s32 *)(h + 0x68);
    if (*(s32 *)(h + 0x68) != 0)
    {
        n->ents = func_8009BDC0(*(s32 *)(h + 0x68) * 0x28, 1);
        func_8004DAAC((u8 *)n->ents, data, *(s32 *)(h + 0x68), *(s32 *)(h + 0x6C), 0);
    }
    i = 0;
    q = h;
    p = h + *(s32 *)(h + 0x90);
    do
    {
        n->f34 += ((s32 *)q)[6 + i];
        j = 0;
        while (j < ((s32 *)q)[6 + i])
        {
            j++;
            (p + D_800BFE04[i])[3] = D_800BFD24[i];
            p += D_800BFDB4[i];
        }
        i++;
    } while (i < 20);
    func_8004DA68(h, n);
    n->f4C = D_800CDDB8;
    return n;
}

void func_8004E1AC(u8 *p, u32 flags)
{
    s32 i;
    s32 j;
    s32 mask;
    u8 *q;
    u8 *cur;

    if (p != NULL)
    {
        i = 0;
        mask = (flags & 1) << 1;
        q = p;
        p += *(s32 *)(p + 0x90);
        do
        {
            j = 0;
            while (j < ((s32 *)q)[6 + i])
            {
                j++;
                (p + D_800BFE04[i])[3] = D_800BFD24[i] | mask;
                p += D_800BFDB4[i];
            }
            i++;
        } while (i < 20);
    }
}

LitVert *func_8004E24C(u8 *a, s32 semi, s32 r, s32 g, s32 b, s32 f)
{
    S32x3 idx;
    u8 *h;
    LitVert *src;
    LitVert *dst;
    LitVert *buf;
    s32 reuse;
    s32 i;
    s32 j;
    s32 k;
    u8 code;
    u8 cr;
    u8 cg;
    u8 cb;

    idx = D_80034D1C;
    h = *(u8 **)(*(u8 **)(a + 0x64) + 0x54);
    if (h == NULL)
    {
        return NULL;
    }
    src = (LitVert *)(h + *(s32 *)(h + 0x90));
    if (*(u8 **)(a + 0xA4) != NULL)
    {
        h = *(u8 **)(*(u8 **)(a + 0xA4) + 0x54);
        src = (LitVert *)(h + *(s32 *)(*(u8 **)(*(u8 **)(a + 0x64) + 0x54) + 0x90));
    }
    reuse = 0;
    if (*(LitVert **)(a + 0x78) == NULL)
    {
        buf = func_8009BD2C((((s32 *)h)[7] + ((s32 *)h)[9] + ((s32 *)h)[22]) * sizeof(LitVert), 0, 1);
        dst = buf;
        *(LitVert **)(a + 0x78) = buf;
    }
    else
    {
        buf = *(LitVert **)(a + 0x78);
        dst = buf;
        reuse = 1;
    }
    for (i = 0; i < 3; i++)
    {
        k = idx.v[i];
        for (j = 0; j < ((s32 *)h)[6 + k]; j++)
        {
            if (!reuse)
            {
                dst->x = src->x;
                dst->y = src->y;
                dst->z = src->z;
                dst->n[0] = src->n[0];
                dst->n[1] = src->n[1];
                dst->n[2] = src->n[2];
            }
            cr = src->r + (((r - src->r) * f) >> 8);
            cg = src->g + (((g - src->g) * f) >> 8);
            cb = src->b + (((b - src->b) * f) >> 8);
            dst->r = cr;
            dst->g = cg;
            dst->b = cb;
            code = D_800BFD34[0];
            if (semi)
            {
                code |= 2;
            }
            dst->code = code;
            dst++;
            src = (LitVert *)((u8 *)src + D_800BFDB4[k]);
        }
    }
    return buf;
}
INCLUDE_ASM(BLASTO_ASM "/render3d", func_8004E4F4);

s32 func_8004EDD0(s8 *p)
{
    return (p[0] << 4) | ((p[3] & 7) << 1);
}

s32 func_8004EDEC(s8 *p)
{
    return (p[1] << 4) | (((u8)p[3] >> 2) & 0xE);
}

s32 func_8004EE08(s8 *p)
{
    return (p[2] << 4) | (((u8)p[3] >> 6) << 2);
}

s32 func_8004EE24(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0xC);
    }
    else
    {
        r = b[4] << ((b[7] & 3) + 3);
    }
    return r;
}

s32 func_8004EE60(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0xE);
    }
    else
    {
        r = b[5] << ((((u8)b[7] >> 2) & 7) + 3);
    }
    return r;
}

s32 func_8004EEA0(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0x10);
    }
    else
    {
        r = b[6] << (((u8)b[7] >> 5) + 3);
    }
    return r;
}

INCLUDE_ASM(BLASTO_ASM "/render3d", func_8004EEDC);

void func_8004FCDC(void)
{
}

void func_8004FCE4(void)
{
}

void func_8004FCEC(void)
{
}

void func_8004FCF4(void)
{
}

void func_8004FCFC(void)
{
}

void func_8004FD04(void)
{
}

s32 func_8004FD0C(u8 *o, MATRIX *mat, s32 c)
{
    u8 *x = *(u8 **)(o + 0x64);
    u8 *d = *(u8 **)(x + 0x54);
    u8 *e;
    s32 saved;
    MATRIX m;
    s32 r;

    if (x == NULL)
    {
        return 0;
    }
    e = d + *(s32 *)(d + 0x9C);
    D_800CDE90 = d;
    D_800CDD90 = 1;
    D_800CDCE8 = o;
    PushMatrix();
    if (c <= 0)
    {
        if (o == *(u8 **)(D_800CDC9C + 0x54))
        {
            saved = *(s16 *)(o + 0x23E);
            *(s16 *)(o + 0x23E) = D_800CCD38;
            RotMatrixYXZ((SVECTOR *)(o + 0x23C), mat);
            *(s16 *)(o + 0x23E) = saved;
        }
        else
        {
            RotMatrixYXZ((SVECTOR *)(o + 0x23C), mat);
        }
        mat->t[0] = *(s32 *)(o + 0x1F4);
        mat->t[1] = *(s32 *)(o + 0x1F8);
        mat->t[2] = *(s32 *)(o + 0x1FC);
        PopMatrix();
        return 1;
    }
    RotMatrixYXZ((SVECTOR *)(o + 0x23C), &m);
    m.t[0] = *(s32 *)(o + 0x1F4);
    m.t[1] = *(s32 *)(o + 0x1F8);
    m.t[2] = *(s32 *)(o + 0x1FC);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    r = func_8004EEDC(&m, e, e, o, mat, c);
    PopMatrix();
    return r;
}
INCLUDE_ASM(BLASTO_ASM "/render3d", func_8004FE88);
INCLUDE_ASM(BLASTO_ASM "/render3d", func_8005045C);
s32 func_80050AEC(void)
{
    if (*(s32 *)(D_800CDC64 + 0x64) != 0)
    {
        return 2;
    }
    func_8005045C(D_800CDC64 - 0x10, 0);
    *(s16 *)(D_800CDC64 + 0x46C) = -1;
    *(s32 *)(D_800CDC64 + 0x274) = -0x40;
    return 2;
}

s32 func_80050B44(u8 *p)
{
    return *(s32 *)(p + 0x44);
}

s32 func_80050B50(void)
{
    s32 p = (s32)func_8003C85C(D_800CDC2C);

    func_8009BC28(p, D_800CDCA0, 0x60);
    func_8009BC28(p + 0x40, D_800CDCA0 + 0x40, 0x18);
    return p;
}
