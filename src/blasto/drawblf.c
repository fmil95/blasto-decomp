/*
 * drawblf.c: BLF background drawing.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "drawblf.h"
#ifdef PLATFORM_PC
#include "psxpc.h"
#include "scenery.h"
#endif

s32 D_800CDC30;

BlfNode *D_800CDC6C;

void func_8006776C(BlfObj *obj)
{
    s32 i;

    obj->tbl = func_8009BD2C(obj->info->count * 2, 0, 1);
    for (i = 0; i < obj->info->count; i++)
    {
        obj->tbl[i] = func_800675D0(obj->items + i * 8);
    }
}

void func_80067804(BlfObj *obj)
{
    s32 i;

    for (i = 0; i < obj->info->count; i++)
    {
        func_800676A4(obj->items + i * 8);
    }
    func_8009BD9C(obj->tbl);
}

s32 func_80067880(void)
{
    return 1000000;
}

extern s32 D_800CDC40;
extern s32 D_800CDC44;
extern s32 D_800CCA98;
extern s32 D_800BFCD4[];
extern void *func_8009BDC0(s32 size, s32 n);
extern void func_800A567C(BlfObj *obj);
extern void func_800555D0(char *name, BlfObj *obj);

/* Builds a level grid object from its loaded file (buf) and frees the buffer. */
void func_8006788C(u8 *buf, s32 *req)
{
    BlfObj *obj;
    s32 base;
    BlfPoint *pt;
    BlfRec *rec;
    s32 id;
    s32 p;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 x;
    s32 z;
    s32 off;

    obj = (BlfObj *)func_8003B5A0(req[0]);
    off = req[5];
    func_8003C8CC(D_800CCE08, req);
    base = (s32)buf + off;
    func_8009BC28(obj->info, base, 0x6C);
    n = obj->info->w * obj->info->d * obj->info->h;
    obj->cells = func_8009BDC0(0xC, n);
    obj->unk24 = func_8009BDC0(4, n);
    p = base + 0x6C;
    rec = (BlfRec *)p;
    obj->bits = func_8009BDC0((obj->info->w + 7) / 8 * obj->info->h, 1);
    func_800A567C(obj);
    z = 0;
    x = 0;
    for (i = 0; i < n; i++)
    {
        obj->cells[i].id = rec[i].id;
        obj->cells[i].kind = rec[i].kind;
        obj->cells[i].weight = 0x60;
        for (j = 0; j < 20; j++)
        {
            switch (j)
            {
                case 1:
                case 3:
                case 17:
                    obj->cells[i].weight += D_800BFCD4[j] * rec[i].b[j] + ((rec[i].a[j] - rec[i].b[j]) << 5);
                    break;
            }
        }
        if (obj->cells[i].weight > 0x60)
        {
            D_800CDC40 = obj->info->x0 + x * obj->info->sx;
            D_800CDC44 = obj->info->z0 + z * obj->info->sz;
            D_800CDC9C->unkB8 = 0;
            D_800CDC9C->unkB4 = D_800CDC40;
            D_800CDC9C->unkBC = D_800CDC44;
        }
        x++;
        if (x >= obj->info->w)
        {
            z++;
            x = 0;
        }
        if (z >= obj->info->h)
        {
            z = 0;
        }
    }
    func_8009BC28(obj->cols, obj->info->colOff + base, 0x200);
    p = obj->info->itemOff + base;
    if (obj->info->count != 0)
    {
        obj->items = func_8009BD2C(obj->info->count * 8, 0, 1);
        func_8009BC28(obj->items, p, obj->info->count * 8);
    }
    func_8006776C(obj);
    p = obj->info->markOff + base;
    if (obj->info->nmarks != 0)
    {
        obj->marks = func_8009BD2C(obj->info->nmarks * 0x10, 0, 1);
        func_8009BC28(obj->marks, p, obj->info->nmarks * 0x10);
    }
    p = obj->info->ptOff + base;
    pt = obj->info->npts != 0 ? (BlfPoint *)p : NULL;
    obj->ox = 0;
    obj->oy = 0;
    obj->oz = 0;
    if (obj->info->npts != 0)
    {
        for (k = 0; k < obj->info->npts; k++)
        {
            id = pt[k].id;
            if (D_800CCA98 >= 0 && id == D_800CCA98)
            {
                obj->ox = pt[k].x - D_800CDC6C->pts[id].vx;
                obj->oy = pt[k].y - D_800CDC6C->pts[id].vy;
                obj->oz = pt[k].z - D_800CDC6C->pts[id].vz;
                break;
            }
        }
        for (k = 0; k < obj->info->npts; k++)
        {
            if (pt[k].x != 0 || pt[k].z != 0)
            {
                id = pt[k].id;
                obj->pts[id].vx = pt[k].x - obj->ox;
                obj->pts[id].vy = pt[k].y - obj->oy;
                obj->pts[id].vz = pt[k].z - obj->oz;
                obj->pts[id].pad = obj->type;
            }
        }
        D_800CCA98 = -1;
    }
    for (k = 0; k < obj->info->nmarks; k++)
    {
        if (obj->marks[k].vx != 0 || obj->marks[k].vz != 0)
        {
            obj->marks[k].vx -= obj->ox;
            obj->marks[k].vy -= obj->oy;
            obj->marks[k].vz -= obj->oz;
        }
    }
    p = obj->info->lightOff + base;
    obj->lights = NULL;
    if (obj->info->nlights != 0)
    {
        obj->lights = func_8009BD2C(obj->info->nlights * sizeof(BlfLight), 0, 1);
        func_8009BC28(obj->lights, p, obj->info->nlights * sizeof(BlfLight));
    }
    for (l = 0; l < obj->info->nlights; l++)
    {
        obj->lights[l].dist = csqrt(obj->lights[l].x * obj->lights[l].x + obj->lights[l].y * obj->lights[l].y +
                                    obj->lights[l].z * obj->lights[l].z) >>
                              6;
    }
    obj->unk3C = 0;
    func_8009BD9C(buf);
    func_800555D0(D_800BFB50[obj->type], obj);
}

void func_80067F78(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_8006788C, a, (s32)b);
}

void func_80067FC4(BlfNode *o)
{
    char buf[0x40];
    s32 *p;
    u8 *data;

    sprintf(buf, func_80052990(D_800BFB50[o->type], D_800CD07C));
    *(s32 *)((u8 *)D_800CDC9C + 0x310) = 0;
    o->unk30 = func_80050BAC(buf, 0, 0, 1);
    data = (u8 *)((s32 *)D_801F7300)[o->type] + 0x6C;
    p = func_8003C85C(D_800CCE08);
    p[0] = o->unk7C;
    func_80051B88(o->unk30, 0, (s32)data, (void (*)(s32, s32))func_80067F78, 0, (s32)p, 0, 0, (s32)func_80067880,
                  D_8003526C, 0x1F0, 0, 1);
    func_800516DC(0);
    if (strcmp(D_800BFB50[o->type], D_800CD080) == 0)
    {
        func_80076698(D_800BFB50[o->type]);
        func_80076C94(D_800BFB50[o->type]);
    }
    else if (strcmp(D_800BFB50[D_800CDC6C->type], D_80035278) == 0)
    {
        func_80076C94(D_800BFB50[o->type]);
    }
    else if (*(s32 *)((u8 *)D_800CDC9C + 0x2E0) != 0 && strcmp(D_800BFB50[o->type], D_800CD088) == 0)
    {
        func_80076698(D_80035284);
        func_80076C94(D_800BFB50[o->type]);
    }
    else if (strcmp(D_800BFB50[D_800CDC6C->type], D_80035290) == 0)
    {
        func_80076698(D_800BFB50[o->type]);
        func_80076C94(D_800BFB50[o->type]);
    }
    else if (strcmp(D_800BFB50[D_800CDC6C->type], D_8003529C) == 0 ||
             strcmp(D_800BFB50[D_800CDC6C->type], D_800352A8) == 0 ||
             strcmp(D_800BFB50[D_800CDC6C->type], D_800352B4) == 0)
    {
        func_80076698(D_800BFB50[o->type]);
        func_80076C94(D_800BFB50[o->type]);
        func_8009B3A0();
    }
    else
    {
        func_8009B3A0();
        func_80076698(D_800BFB50[o->type]);
        func_80076C68(D_800BFB50[o->type]);
    }
}

void func_8006833C(s32 a)
{
    func_8009BC28(D_801F7300, a, 0x100);
}

s32 func_80068368(void *a REG_ARG_NEXT(void *b))
{
    func_8003C8CC(D_800CCE08 REG_ARG_NEXT(b));
    if (a != 0)
    {
        func_8009BD9C(a);
    }
    return 0;
}

s32 func_800683B0(s32 unused, s32 *args)
{
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 d;
    u8 *n;
    u8 *g;
    u8 *player;

    x = args[1];
    y = args[2];
    n = func_8003B5A0(args[3]);
    if (n != NULL)
    {
        if (*(s32 *)(n + 0x84) == 1)
        {
            g = *(u8 **)(n + 0x20);
            player = *(u8 **)((u8 *)D_800CDC9C + 0x54);
            dy = (*(s32 *)(player + 0x1FC) + *(s32 *)(n + 0x70) - *(s32 *)(g + 0x14)) / *(s32 *)(g + 0x20);
            dx = (*(s32 *)(player + 0x1F4) + *(s32 *)(n + 0x68) - *(s32 *)(g + 0xC)) / *(s32 *)(g + 0x18);
            dy = y - dy;
            dx = x - dx;
            d = dy * dy + dx * dx;
            if (d < 7)
            {
                return 0x1F36 - d;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
s32 func_800684DC(s32 unused, s32 *args)
{
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 d;
    u8 *n;
    u8 *g;
    u8 *player;

    x = args[1];
    y = args[2];
    n = func_8003B5A0(args[3]);
    if (n != NULL)
    {
        g = *(u8 **)(n + 0x20);
        player = *(u8 **)((u8 *)D_800CDC9C + 0x54);
        dy = (*(s32 *)(player + 0x1FC) + *(s32 *)(n + 0x70) - *(s32 *)(g + 0x14)) / *(s32 *)(g + 0x20);
        dx = (*(s32 *)(player + 0x1F4) + *(s32 *)(n + 0x68) - *(s32 *)(g + 0xC)) / *(s32 *)(g + 0x18);
        dy--;
        dx--;
        dy = y - dy;
        dx = x - dx;
        d = dy * dy + dx * dx;
        if (d < 7)
        {
            return 0x1F42 - d;
        }
        return 0;
    }
    return 0;
}
void func_800685F8(void *a, BlfCmd *b)
{
    u32 *dst;
    s32 x;
    s32 y;
    Grid *g;
    BlfItem *r;

    dst = b->dst;
    x = b->x;
    y = b->y;
    g = (Grid *)func_8003B5A0(b->id);
    func_8003C8CC(D_800CCE08, b);
    D_800CD048--;
    if (g == NULL)
    {
        goto fail;
    }
    g->unk104--;
    if (a == NULL)
    {
        *dst = (*dst & 0xFFFFFF) | 0x5000000;
        return;
    }
    r = (BlfItem *)func_8006CA64(x, y, (u8 *)g);
    if (r == NULL)
    {
        func_8009BF14(D_800352C0);
    }
    else if (r->x >= 0 && r->y >= 0 && (r->x != x || r->y != y))
    {
        if (func_80069F2C(r, 1, g, 1) == 0)
        {
fail:
            func_8009BD9C(a);
            return;
        }
    }
    *dst = (*dst & 0xFFFFFF) | 0x6000000;
    r->unk4 = *(s32 *)a;
    r->unk14 = *(s16 *)((u8 *)a + 0x54);
    r->unk18 = *(s32 *)((u8 *)a + 0x58);
    r->unk1C = *(s32 *)((u8 *)a + 0x5C);
    r->unk8 = *(s16 *)((u8 *)a + 0x2E);
    r->unkA = *(s16 *)((u8 *)a + 0x32);
    r->unkC = *(s16 *)((u8 *)a + 0x4E);
    r->unkE = *(s16 *)((u8 *)a + 0x06) - *(s16 *)((u8 *)a + 0x2E);
    r->unk10 = *(s16 *)((u8 *)a + 0x0A) - *(s16 *)((u8 *)a + 0x32);
    r->unk12 = *(s16 *)((u8 *)a + 0x26) - *(s16 *)((u8 *)a + 0x4E);
    r->unk20 = g->cells[x + y * g->dims[0]].unk4;
    r->buf = a;
    D_800CD078++;
    r->x = x;
    r->y = y;
    g->unk9C++;
    func_8006ADDC(g);
}

void func_8006885C(s32 a, s32 b)
{
    func_800529D8(func_800685F8, a, b);
}

/* Returns 1 if (x, y) is outside the grid or its cell is solid (0x60). */
s32 func_8006888C(Grid *g, s32 x, s32 y)
{
    Cell12 *c;

    if (x < 0 || y < 0 || x >= g->dims[0] || y >= g->dims[2] || (c = g->cells + y * g->dims[0], c + x)->unk4 == 0x60)
    {
        return 1;
    }
    return 0;
}

s32 D_800CD044;
s32 D_800CD048;
s32 D_800CD05C;
s32 D_800CD060;
s32 D_800CD064;

void func_80068910(Grid *g, s32 x, s32 y)
{
    s32 idx;
    BlfFlag *f;
    Cell12 *c;
    s32 h;
    s32 base;
    s32 *p;

    idx = y * g->dims[0];
    f = (BlfFlag *)g->flags + idx + x;
    if (f == NULL)
    {
        return;
    }
    c = g->cells + idx + x;
    if (c == NULL)
    {
        return;
    }
    if ((u32)(c->unk4 - 0x61) > 0x7A0BF)
    {
        return;
    }
    if (f->b[3] != 0)
    {
        return;
    }
    h = c->unk4 + *(u8 *)&c->unk8 * 12;
    if ((s32)func_8009B56C() < h * 2)
    {
        return;
    }
    base = c->unk0;
    f->w = (f->w & 0xFFFFFF) | 0x2000000;
    p = func_8003C85C(D_800CCE08);
    p[0] = (s32)f;
    p[1] = x;
    p[2] = y;
    p[3] = g->unk7C;
    p[4] = 0;
    func_8006CA64(x, y, (u8 *)g);
    g->unk104 += 1;
    D_800CD044++;
    D_800CD048++;
    D_800CD05C++;
    func_80051B88(g->unk30, base, h, func_8006885C, 0, (s32)p, 0, 0, (s32)func_800683B0, D_8003526C, 0x3E6, 0, 0);
}

s32 func_80068AE4(Grid *g, s32 x, s32 y)
{
    s32 k;
    s8 *f;
    s32 xx;
    s32 yy;
    Cell12 *c;

    if (*(s32 *)((u8 *)g + 0x84) != 1)
    {
        return -1;
    }
    k = 0;
    for (xx = x; xx < x + 2; xx++)
    {
        for (yy = y; yy < y + 2; yy++, k++)
        {
            s32 row = yy * g->dims[0];

            c = g->cells + row + xx;
            if (c->unk4 > 0x60 && *((f = (s8 *)g->flags + row * 4 + 2 * (2 * xx)) + 3) == 0)
            {
                return k;
            }
        }
    }
    return -1;
}
s32 func_80068BC4(Grid *g, s32 x, s32 y)
{
    s32 k;
    s8 *f;
    s32 xx;
    s32 yy;
    Cell12 *c;

    if (*(s32 *)((u8 *)g + 0x84) != 1)
    {
        return -1;
    }
    k = 3;
    for (xx = x + 1; xx >= x; xx--)
    {
        for (yy = y + 1; yy >= y; yy--, k--)
        {
            s32 row = yy * g->dims[0];

            c = g->cells + row + xx;
            if (c->unk4 > 0x60 && *((f = (s8 *)g->flags + row * 4 + 2 * (2 * xx)) + 3) == 0)
            {
                return k;
            }
        }
    }
    return -1;
}
s32 func_80068C98(Grid *g, s32 x, s32 y)
{
    Cell12 *a;
    Cell12 *b;
    s32 ka;
    s32 kb;
    s32 x0;
    s32 y0;
    s32 row;
    s32 xa;
    s32 xb;
    s32 yb;

    if (*(s32 *)((u8 *)g + 0x84) != 1)
    {
        return 0;
    }
    x0 = x & ~1;
    y0 = y & ~1;
    ka = func_80068AE4(g, x0, y0);
    kb = func_80068BC4(g, x0, y0);
    row = y0 + (ka & 1);
    xa = x0 + (ka >> 1);
    yb = y0 + (kb & 1);
    xb = x0 + (kb >> 1);
    a = (g->cells + row * g->dims[0]) + xa;
    b = (g->cells + yb * g->dims[0]) + xb;
    return b->unk0 + b->unk4 + *(u8 *)&b->unk8 * 12 - a->unk0;
}
/* Compares the two diagonal corners of the 2x2 cell block holding (x, y). */
s32 func_80068DB8(Grid *g, s32 x, s32 y)
{
    Cell12 *a;
    Cell12 *b;
    s32 x0;
    s32 y0;
    s32 x1;

    if (*(s32 *)((u8 *)g + 0x84) != 1)
    {
        return 0;
    }
    y0 = y & ~1;
    x0 = x & ~1;
    x1 = x0 + 1;
    a = (g->cells + y0 * g->dims[0]) + x0;
    y0++;
    b = (g->cells + y0 * g->dims[0]) + x1;
    return b->unk0 + b->unk4 + *(u8 *)&b->unk8 * 12 - a->unk0;
}
s32 func_80068E78(Grid *g, s32 x, s32 y)
{
    s32 n;
    s32 xx;
    s32 yy;
    BlfFlag *f;
    Cell12 *c;

    if (*(s32 *)((u8 *)g + 0x84) != 1)
    {
        return 0;
    }
    n = 0;
    yy = y;
    if (y < y + 2)
    {
        do
        {
            xx = x;
            if (x < x + 2)
            {
                do
                {
                    s32 row = yy * g->dims[0];
                    c = g->cells + row + xx;
                    if (c->unk4 > 0x60)
                    {
                        f = (BlfFlag *)g->flags + row + xx;
                        if (f->b[3] == 0)
                        {
                            n++;
                        }
                    }
                    xx++;
                } while (xx < x + 2);
            }
            yy++;
        } while (yy < y + 2);
    }
    return n;
}
void func_80068F54(void *a, BlfCmd *b)
{
    s32 x0;
    s32 y0;
    Grid *g;
    s32 count;
    s32 ka;
    s32 kb;
    s32 base;
    s32 off;
    s32 packed;
    s32 k;
    s32 x;
    s32 y;
    Cell12 *c;
    BlfFlag *f;

    count = 0;
    x0 = b->x;
    y0 = b->y;
    g = (Grid *)func_8003B5A0(b->id);
    off = b->val;
    packed = (s32)b->dst;
    func_8003C8CC(D_800CCE08, b);
    ka = packed & 3;
    kb = packed >> 4;
    if (func_8003B5DC((s32)g) == 0)
    {
        if (a != NULL)
        {
            func_8009BD9C(a);
        }
    }
    else if (a == NULL)
    {
        k = 0;
        func_8009BF14(D_800352D8);
        x = x0;
        if (x0 < x0 + 2)
        {
            do
            {
                y = y0;
                if (y0 < y0 + 2)
                {
                    do
                    {
                        if (k >= ka && k <= kb)
                        {
                            s32 row = y * g->dims[0];
                            c = g->cells + row + x;
                            if (c->unk4 > 0x60)
                            {
                                f = (BlfFlag *)g->flags + row + x;
                                if ((u8)f->b[3] == 0xC)
                                {
                                    do
                                    {
                                        (*(s32 *)((u8 *)g + 0x104))--;
                                        D_800CD048--;
                                        f->w &= 0xFFFFFF;
                                        f->w |= 0x5000000;
                                    } while (0);
                                }
                            }
                        }
                        y++;
                        k++;
                    } while (y < y0 + 2);
                }
                x++;
            } while (x < x0 + 2);
        }
    }
    else
    {
        k = 0;
        x = x0;
        c = g->cells + (y0 + (packed & 1)) * g->dims[0] + (x + (ka >> 1));
        base = c->unk0;
        if (x0 < x0 + 2)
        {
            do
            {
                y = y0;
                if (y0 < y0 + 2)
                {
                    do
                    {
                        if (k >= ka && k <= kb)
                        {
                            s32 row = y * g->dims[0];
                            c = g->cells + row + x;
                            f = (BlfFlag *)g->flags + row + x;

                            if ((u8)f->b[3] == 0xC && c->unk4 > 0x60)
                            {
                                BlfItem *r;

                                count++;
                                g->unk104--;
                                D_800CD048--;
                                r = (BlfItem *)func_8006CA64(x, y, (u8 *)g);
                                f->w = (f->w & 0xFFFFFF) | 0x6000000;
                                if (r == NULL)
                                {
                                    func_8009BF14(D_800352C0);
                                }
                                else
                                {
                                    if (r->x >= 0 && r->y >= 0 && (r->x != x || r->y != y))
                                    {
                                        if (func_80069F2C(r, 1, g, 1) == 0)
                                        {
                                            goto next;
                                        }
                                    }
                                    {
                                        u8 *src = (u8 *)a + off + c->unk0 - base;
                                        u8 *buf = func_8009BD2C(c->unk4 + *(u8 *)&c->unk8 * 12, 0, 1);

                                        D_800CD078++;
                                        func_8009BC28(buf, (s32)src, c->unk4 + *(u8 *)&c->unk8 * 12);
                                        r->unk4 = *(s32 *)buf;
                                        r->unk14 = *(s16 *)(buf + 0x54);
                                        r->unk18 = *(s32 *)(buf + 0x58);
                                        r->unk1C = *(s32 *)(buf + 0x5C);
                                        r->unk8 = *(s16 *)(buf + 0x2E);
                                        r->unkA = *(s16 *)(buf + 0x32);
                                        r->unkC = *(s16 *)(buf + 0x4E);
                                        r->unkE = *(s16 *)(buf + 0x06) - *(s16 *)(buf + 0x2E);
                                        r->unk10 = *(s16 *)(buf + 0x0A) - *(s16 *)(buf + 0x32);
                                        r->unk12 = *(s16 *)(buf + 0x26) - *(s16 *)(buf + 0x4E);
                                        r->unk20 = g->cells[x + y * g->dims[0]].unk4;
                                        r->buf = buf;
                                        r->x = x;
                                        r->y = y;
                                    }
                                }
                            }
                        }
next:
                        y++;
                        k++;
                    } while (y < y0 + 2);
                }
                x++;
            } while (x < x0 + 2);
        }
        g->unk9C += count;
        func_8009BD9C(a);
        func_8006ADDC(g);
    }
}

void func_800694E0(s32 a, s32 *b)
{
    b[4] = 0;
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80068F54, a, (s32)b);
}

s32 func_80069530(Grid *g, s32 x, s32 y)
{
    s32 x0;
    s32 y0;
    s32 n;
    s32 ka;
    s32 kb;
    s32 h;
    s32 base;
    s32 k;
    s32 *p;
    Cell12 *c;

    x0 = x & ~1;
    y0 = y & ~1;
    n = func_80068E78(g, x0, y0);
    if (n == 0)
    {
        return 0;
    }
    ka = func_80068AE4(g, x0, y0);
    kb = func_80068BC4(g, x0, y0);
    h = func_80068C98(g, x, y);
    if ((s32)func_8009B56C() < h * 3)
    {
        return 0;
    }
    c = g->cells + (y0 + (ka & 1)) * g->dims[0] + (x0 + (ka >> 1));
    base = c->unk0;
    k = 0;
    for (x = x0; x < x0 + 2; x++)
    {
        s32 ye = y0 + 2;
        for (y = y0; y < ye; y++, k++)
        {
            if (k >= ka && k <= kb)
            {
                s32 row = y * g->dims[0];

                c = g->cells + row + x;
                if (c->unk4 > 0x60)
                {
                    BlfFlag *f = (BlfFlag *)g->flags + row + x;

                    if (((s32)f->w >> 24) == 0)
                    {
                        f->w = (f->w & 0xFFFFFF) | 0xC000000;
                    }
                }
            }
        }
    }
    p = func_8003C85C(D_800CCE08);
    p[0] = ka + kb * 16;
    p[1] = x0;
    p[2] = y0;
    p[3] = g->unk7C;
    D_800CD044 += n;
    D_800CD048 += n;
    g->unk104 += n;
    D_800CD064 += n;
    func_80051B88(g->unk30, base, h, (void (*)(s32, s32))func_800694E0, 0, (s32)p, 0, 0, (s32)func_800684DC, D_8003526C,
                  0x594, 0, 1);
    return n;
}

s32 D_800CD074;
s32 D_800CD078;
s32 D_800CD090;
s32 D_800CD094;
s32 D_800CD098;

void func_80069804(s32 a, BlfCmd *b)
{
    u32 *dst;
    s32 x;
    s32 y;
    u8 *obj;
    u8 *r;
    u32 m;
    u32 w;
    s32 t;

    dst = b->dst;
    x = b->x;
    y = b->y;
    obj = func_8003B5A0(b->id);
    D_800CD090 = b->val;
    func_8003C8CC(D_800CCE08, b);
    if (obj != 0)
    {
        r = func_8006CA64(x, y, obj);
        if (*(s16 *)(r + 0x24) == x && *(s16 *)(r + 0x28) == y)
        {
            goto found;
        }
        if (a != 0)
        {
            func_8009BD9C((void *)a);
        }
    }
    D_800CD074 -= 1;
    return;
found:
    m = 0xFFFFFF;
    *(s32 *)(obj + 0x108) -= 1;
    if (*(s32 *)(obj + 0x108) < 0)
    {
        *(s32 *)(obj + 0x108) = 0;
    }
    if (a == 0)
    {
        w = *dst & m;
        t = D_800CD074;
        *dst = w | 0x5000000;
        D_800CD074 = t - 1;
    }
    else
    {
        *(s32 *)(obj + 0x9C) += 1;
        *dst = (*dst & m) | 0x7000000;
    }
}

void func_80069954(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80069804, a, (s32)b);
}

s32 func_800699A0(s32 unused, s32 *args)
{
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 d;
    u8 *n;
    u8 *g;
    u8 *player;

    x = args[1];
    y = args[2];
    n = func_8003B5A0(args[3]);
    if (n != NULL && *(s32 *)(n + 0x84) == 1)
    {
        g = *(u8 **)(n + 0x20);
        player = *(u8 **)((u8 *)D_800CDC9C + 0x54);
        dy = (*(s32 *)(player + 0x1FC) + *(s32 *)(n + 0x70) - *(s32 *)(g + 0x14)) / *(s32 *)(g + 0x20);
        dx = (*(s32 *)(player + 0x1F4) + *(s32 *)(n + 0x68) - *(s32 *)(g + 0xC)) / *(s32 *)(g + 0x18);
        dy = y - dy;
        dx = x - dx;
        d = dy * dy + dx * dx;
        d = 0x1F46 - d;
        return d;
    }
    return 0;
}

void func_80069AC4(Grid *g, BlfFile *file, BlfFlag *f, s32 x, s32 y, s32 first, s32 last)
{
    s32 *p;
    BlfImage *dir;
    BlfImage *e;
    s32 start;
    s32 size;
    s32 n;
    u8 *buf;

    D_800CD094 = first;
    D_800CD098 = last;
    if (f == NULL)
    {
        return;
    }
    if ((f->w >> 24) != 6)
    {
        return;
    }
    f->w = (f->w & 0xFFFFFF) | 0x8000000;
    p = func_8003C85C(D_800CCE08);
    p[0] = (s32)f;
    p[1] = x;
    p[2] = y;
    p[3] = g->unk7C;
    p[5] = 0;
    g->unk108++;
    D_800CD060++;
    dir = (BlfImage *)(file->base + file->dir);
    e = &dir[first];
    start = e->offset;
    e = &dir[last];
    n = e->w * e->h;
    size = e->offset;
    if (e->mode == 4)
    {
        size += n >> 1;
    }
    else
    {
        size += n;
    }
    if (e->mode == 4)
    {
        size += 0x20;
    }
    else
    {
        size += 0x80;
    }
    size -= start;
    buf = func_8009BD2C(size + 0x1000, 0, 1);
    f->w = (f->w & 0xFF000000) | PTR24(buf);
    func_80051B88(g->unk30, file->pos + start, size, (void (*)(s32, s32))func_80069954, 0, (s32)p,
                  UNPTR24(f->w), 0, (s32)func_800699A0, D_8003526C, 0x659, 0, 1);
    D_800CD074++;
}

void func_80069CD8(BlfItem *o, s32 a, Grid *g, s32 b)
{
    BlfImage *img;
    s32 i;
    u8 *e;
    u8 *n;
    u8 *next;
    u32 *f;
    u32 v;

    if (o == NULL)
    {
        return;
    }
    img = (BlfImage *)((u8 *)o->buf + o->unk20);
    for (i = 0; i < o->unk14; i++, img++)
    {
        e = D_800D11E0 + g->unk5C[img->unk6] * 40;
        if (e[0xF] & 1)
        {
            if (--*(s16 *)(e + 0x18) == 0)
            {
                func_8003D4CC((*(u32 *)(e + 8) >> 20) & 0xF, e[6], e[0xB]);
                func_8003DC64((*(u32 *)(e + 8) >> 8) & 0xFFF);
                e[0xF] &= 0xFC;
            }
        }
    }
    while (o->unk30 != NULL)
    {
        func_800816AC(o->unk30);
    }
    n = o->unk2C;
    while (n != NULL)
    {
        next = *(u8 **)(n + 0x1C);
        if (*(s32 *)(n + 0x6C) == 0)
        {
            func_800811A8(n);
        }
        else
        {
            *(s32 *)(n + 0x68) = 0;
        }
        n = next;
    }
    if (o->buf != NULL)
    {
        D_800CD078--;
        func_8009BD9C(o->buf);
        o->buf = NULL;
    }
    if (o->x != -1 || o->y != -1)
    {
        f = (u32 *)g->flags + o->y * g->dims[0] + o->x;
        *f &= 0xFFFFFF;
        v = UNPTR24(*f);
        if (v != UNPTR24(0))
        {
            func_8009BD9C((void *)v);
            *f &= 0xFF000000;
        }
    }
    func_800A67A4(o, 0, 0x34);
    o->x = -1;
    o->y = -1;
}

s32 func_80069F2C(BlfItem *o, s32 a, Grid *g, s32 unused)
{
    s32 x;
    s32 y;
    BlfFlag *f;
    s32 v;
    u8 k;
    s32 t;

    if (o == NULL)
    {
        goto bad;
    }
    x = o->x;
    y = o->y;
    if (x == -1 && y == -1)
    {
        return 2;
    }
    f = (BlfFlag *)g->flags + y * g->dims[0] + x;
    v = f->w;
    if ((v >> 24) == 0)
    {
        o->x = -1;
        o->y = -1;
        return 2;
    }
    k = v >> 24;
    if (k == 6)
    {
        f->w &= 0xFFFFFF;
        if (o->buf != NULL)
        {
            D_800CD078--;
            func_8009BD9C(o->buf);
            o->buf = NULL;
        }
        func_800A67A4(o, 0, 0x34);
        o->x = -1;
        o->y = -1;
        D_800CD044--;
        g->unk9C--;
        return 1;
    }
    if (k == 4)
    {
        if (o->x == -1 && o->y == -1)
        {
            goto found;
        }
        f = (BlfFlag *)g->flags + o->y * g->dims[0] + o->x;
        t = f->b[3];
        if ((u8)t == k)
        {
            goto found;
        }
        if (t != 0)
        {
            func_8009B3A0();
        }
    }
bad:
    func_8009B3A0();
    return 0;
found:
    func_80069CD8(o, a, g, 0);
    return 1;
}

u8 D_800CDEA4; /* background colour r */

/* Sets the background colour. */
void func_8006A0E4(BgColor c)
{
    D_800CDEA4 = c.r;
    D_800CDEA5[0] = c.g;
    D_800CDEA6[0] = c.b;
}
/* Loads the textures of the BLF file at grid cell (x, y) and hooks up its prims. */
typedef union BlfTex4
{
    u32 w;
    u8 b[4];
    struct
    {
        u32 lo : 8;
        u32 page : 2;
        u32 mode : 4;
        u32 hi : 18;
    } f;
} BlfTex4;

typedef union BlfTex8
{
    u32 w;
    u8 b[4];
    struct
    {
        u32 lo : 8;
        u32 slot : 12;
        u32 hi : 12;
    } f;
} BlfTex8;

typedef union BlfTexC
{
    u32 w;
    u8 b[4];
    struct
    {
        u32 x : 10;
        u32 y : 10;
        u32 mode : 4;
        u32 loaded : 1;
        u32 hi : 7;
    } f;
} BlfTexC;

/* A texture page slot (D_800D11E0 holds 0x28-byte entries). */
typedef struct BlfTex
{
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ BlfTex4 unk4;
    /* 0x08 */ BlfTex8 unk8;
    /* 0x0C */ BlfTexC unkC;
    /* 0x10 */ u8 u;
    /* 0x11 */ u8 v;
    /* 0x12 */ u8 w;
    /* 0x13 */ u8 h;
    /* 0x14 */ u16 tpage;
    /* 0x16 */ u16 clut;
    /* 0x18 */ u16 refs;
    /* 0x1A */ u8 unk1A[0x28 - 0x1A];
} BlfTex; /* size 0x28 */

/* A prim or marker in a BLF file; markers are 0x20 bytes, prims longer. */
typedef struct BlfPrim
{
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 z;
    /* 0x0E */ union
    {
        u16 w;
        struct
        {
            s16 lo : 10;
            s16 kind : 6;
        } f;
    } flags;
    /* 0x10 */ u8 unk10[6];
    /* 0x16 */ u8 id;
    /* 0x17 */ u8 unk17[0x23 - 0x17];
    /* 0x23 */ u8 code;
    /* 0x24 */ u8 unk24[0x2C - 0x24];
    /* 0x2C */ u8 u0;
    /* 0x2D */ u8 v0;
    /* 0x2E */ u16 clut;
    /* 0x30 */ u8 u1;
    /* 0x31 */ u8 v1;
    /* 0x32 */ u16 tpage;
    /* 0x34 */ u8 u2;
    /* 0x35 */ u8 v2;
    /* 0x36 */ u16 tex;
} BlfPrim;

typedef struct EffHead
{
    /* 0x00 */ u8 unk0[0x44];
    /* 0x44 */ s32 active;
} EffHead;

#define BLF_TEX(g, i)    (&((BlfTex *)D_800D11E0)[(g)->unk5C[i]])
#define BLF_NPRIMS(h, t) ((t) == 1 ? (h)->n1 : (t) == 3 ? (h)->n3 : (t) == 17 ? (h)->n17 : 0)
#define BLF_LT(i, h, t)  ((t) == 1 ? (i) < (h)->n1 : (t) == 3 ? (i) < (h)->n3 : (t) == 17 ? (i) < (h)->n17 : (i) < 0)
#define BLF_NMARKS(h, t) ((t) == 1 ? (h)->m1 : (t) == 3 ? (h)->m3 : (t) == 17 ? (h)->m17 : 0)

s32 D_800CD070;
extern s32 D_800100B8;
extern s32 func_8003DCDC(void);
extern s32 func_8003D648(s32 w, s32 h, BlfTex *t);
extern EffHead *func_80080D58(s32 kind, s32 id, u8 *actor, Grid *g);
extern EffHead *func_80080DD0(s32 kind, s32 id, VECTOR *v, BlfFile *file, u8 *actor, Grid *g);
extern void func_80081358(EffHead *o, s32 type, BlfPrim *p, BlfFile *file);
extern void func_80062540(EffHead *o, s32 a, s32 b, s32 c, s32 d);
extern void func_800595F4(u8 *p, s32 a);

/* Finish loading a grid cell's BLF file: set up its textures, fix up its prims, and start the effects it asks for. */
void func_8006A110(Grid *g, s32 x, s32 y)
{
    VECTOR pos;
    s32 wx;
    s32 wz;
    BlfFile *file;
    BlfFlag *f;
    u8 **src;
    s32 last;
    BlfCounts *hdr;
    BlfImage *img;
    BlfTex *t;
    BlfPrim *q;
    BlfPrim *q2;
    EffHead *o;
    u8 *base;
    u8 *p;
    s32 missing;
    s32 i;
    s32 j;
    s32 first;
    s32 loaded;
    s32 slot;
    s16 w;
    s32 ww;
    s32 k2;
    s32 v;
    u16 u;
    u16 tp;
    s32 code;
    s32 kind;
    s32 wy;

    wy = 0;
    wz = g->dims[5] + g->dims[8] * y;
    wx = g->dims[3] + g->dims[6] * x;
    f = (BlfFlag *)g->flags + y * g->dims[0] + x;
    file = (BlfFile *)func_8006CA64(x, y, (u8 *)g);
    if (file == NULL)
    {
        return;
    }
    missing = 0;
    img = (BlfImage *)(file->base + file->dir);
    for (i = 0; i < file->count; i++, img++)
    {
        t = BLF_TEX(g, img->unk6);
        if (!(t->unkC.b[3] & 1))
        {
            missing++;
        }
    }
    if (missing != 0 && D_800CD074 != 0)
    {
        return;
    }
    if (file->count >= 0x40)
    {
        f->w = (f->w & 0xFFFFFF) | 0x5000000;
        return;
    }
    for (i = 0; i < file->count; i++)
    {
    }
    last = -1;
    first = -1;
    loaded = 0;
    src = (u8 **)file;
    base = *src;
    img = (BlfImage *)(base + file->dir);
    *src = base;
    D_800CD044--;
    g->unk9C--;
    hdr = &file->hdr;
    for (i = 0; i < file->count; i++, img++)
    {
        t = BLF_TEX(g, img->unk6);
        t->refs++;
        if (!(t->unkC.b[3] & 1))
        {
            if (first == -1)
            {
                first = i;
            }
            last = i;
            slot = func_8003DCDC() & 0xFFF;
            t->unk8.f.slot = slot;
            if (slot != 0)
            {
                t->unk4.f.mode = img->mode;
                w = img->w;
                ww = w;
                if (img->mode == 4)
                {
                    ww = w >> 1;
                }
                if (func_8003D648(ww, img->h, t) != 0)
                {
                    t->tpage = GetTPage(img->mode != 4, 1, t->unk2 & 0x3C0, t->unk4.w & 0x300);
                    loaded++;
                    v = (t->unk8.w >> 8) & 0xFFF;
                    t->clut = GetClut((v & 0xF00) ? ((v >> 8) << 6) + 0x2C0 : 0x300, (u8)t->unk8.b[1]);
                    v = (t->unk8.w >> 8) & 0xFFF;
                    if (v & 0xF00)
                    {
                        ww = ((v >> 8) << 6) + 0x2C0;
                    }
                    else
                    {
                        ww = 0x300;
                    }
                    t->unkC.f.x = ww;
                    t->unkC.f.y = (u8)t->unk8.b[1];
                    k2 = t->unk2 & 0x3F;
                    if (img->mode == 4)
                    {
                        u = k2 * 4;
                    }
                    else
                    {
                        u = k2 * 2;
                    }
                    t->unkC.b[3] |= 1;
                    t->u = u;
                    t->v = t->unk4.b[0];
                    t->w = img->w;
                    t->h = img->h;
                    t->unkC.f.mode = img->mode;
                }
                else
                {
                    func_8003DC64((t->unk8.w >> 8) & 0xFFF);
                }
            }
        }
    }
    if (loaded != 0)
    {
        func_80069AC4(g, file, f, x, y, first, last);
    }
    else
    {
        f->w = 0x4000000;
    }
    p = *src + 0x60;
    for (j = 0; j < 20; j++)
    {
        D_800CD070 += D_800BFCD4[j] * BLF_NPRIMS(hdr, j);
        if ((f->w >> 24) == 5)
        {
            return;
        }
        switch (j)
        {
            case 1:
                if (BLF_NPRIMS(hdr, j) > 1000)
                {
                    f->w = (f->w & 0xFFFFFF) | 0x5000000;
                    break;
                }
                for (i = 0; BLF_LT(i, hdr, j); i++)
                {
                    q = (BlfPrim *)p;
                    code = (((BlfPrim *)p)->code >> 7) * 2;
                    ((BlfPrim *)p)->code = code | 0x30;
                    if (D_800100B8 & 0x10000)
                    {
                        ((BlfPrim *)p)->code = code | 0x32;
                    }
                    kind = ((BlfPrim *)p)->flags.f.kind;
                    if (kind != 0)
                    {
                        o = func_80080D58(kind, ((BlfPrim *)p)->id, NULL, g);
                        if (o == NULL)
                        {
                            pos.vx = ((BlfPrim *)p)->x + wx;
                            pos.vy = ((BlfPrim *)p)->y + wy;
                            pos.vz = ((BlfPrim *)p)->z + wz;
                            o = func_80080DD0(((BlfPrim *)p)->flags.f.kind, ((BlfPrim *)p)->id, &pos, file, NULL, g);
                        }
                        else if (o->active == 0)
                        {
                            func_80062540(o, 0, 2, 0, 0);
                            o->active = 1;
                        }
                        if (o != NULL)
                        {
                            func_80081358(o, j, q, file);
                        }
                    }
                    p += D_800BFCD4[j];
                }
                break;
            case 17:
                for (i = 0; BLF_LT(i, hdr, j); i++)
                {
                }
            case 3:
                if (BLF_NPRIMS(hdr, j) > 1000)
                {
                    f->w = (f->w & 0xFFFFFF) | 0x5000000;
                    break;
                }
                for (i = 0; BLF_LT(i, hdr, j); i++)
                {
                    code = (((BlfPrim *)p)->code >> 7) * 2;
                    ((BlfPrim *)p)->code = code | 0x34;
                    t = BLF_TEX(g, ((BlfPrim *)p)->tex);
                    q2 = (BlfPrim *)p;
                    if (D_800100B8 & 0x10000)
                    {
                        ((BlfPrim *)p)->code = code | 0x36;
                    }
                    ((BlfPrim *)p)->u0 += t->u;
                    ((BlfPrim *)p)->u1 += t->u;
                    ((BlfPrim *)p)->u2 += t->u;
                    ((BlfPrim *)p)->v0 += t->v;
                    ((BlfPrim *)p)->v1 += t->v;
                    ((BlfPrim *)p)->v2 += t->v;
                    do // FAKE
                    {
                        tp = t->tpage;
                    } while (0);
                    ((BlfPrim *)p)->tpage = tp;
                    ((BlfPrim *)p)->clut = t->clut;
                    kind = ((BlfPrim *)p)->flags.f.kind;
                    if (kind != 0)
                    {
                        o = func_80080D58(kind, ((BlfPrim *)p)->id, NULL, g);
                        if (o == NULL)
                        {
                            pos.vx = ((BlfPrim *)p)->x + wx;
                            pos.vy = ((BlfPrim *)p)->y + wy;
                            pos.vz = ((BlfPrim *)p)->z + wz;
                            o = func_80080DD0(((BlfPrim *)p)->flags.f.kind, ((BlfPrim *)p)->id, &pos, file, NULL, g);
                        }
                        else if (o->active == 0)
                        {
                            func_80062540(o, 0, 2, 0, 0);
                            o->active = 1;
                        }
                        if (o != NULL)
                        {
                            func_80081358(o, j, q2, file);
                        }
                    }
                    p += D_800BFCD4[j];
                }
                break;
        }
        for (i = BLF_NMARKS(hdr, j); i > 0; i--)
        {
            q = (BlfPrim *)p;
            kind = ((BlfPrim *)p)->flags.f.kind;
            if (kind != 0)
            {
                o = func_80080D58(kind, ((BlfPrim *)p)->id, NULL, g);
                if (o == NULL)
                {
                    pos.vx = ((BlfPrim *)p)->x + wx;
                    pos.vy = ((BlfPrim *)p)->y + wy;
                    pos.vz = ((BlfPrim *)p)->z + wz;
                    o = func_80080DD0(((BlfPrim *)p)->flags.f.kind, ((BlfPrim *)p)->id, &pos, file, NULL, g);
                }
                else if (o->active == 0 && (((BlfPrim *)p)->flags.w & 0x40))
                {
                    func_80062540(o, 0, 2, 0, 0);
                    o->active = 1;
                }
                if (o != NULL && (q->flags.w & 0x40))
                {
                    func_80081358(o, 20, q, file);
                }
            }
            p += 0x20;
        }
    }
    if ((u8)f->b[3] == 5)
    {
        return;
    }
    p = *src + 0x60;
    for (j = 0; j < 20; j++)
    {
        switch (j)
        {
            case 1:
            case 3:
            case 17:
                for (i = 0; BLF_LT(i, hdr, j); i++)
                {
                    func_800595F4(p, 0);
                    p += D_800BFCD4[j];
                }
        }
        for (i = BLF_NMARKS(hdr, j); i > 0; i--)
        {
            func_800595F4(p, 0);
            p += 0x20;
        }
    }
}

void func_8006ADDC(Grid *g)
{
    RECT rect;
    s32 x0;
    s32 y0;
    s32 y;
    s32 x;
    s32 py;
    s32 *dims;
    u8 *body;
    BlfItem *o;
    BlfFlag *f;
    s32 i;
    BlfImage *img;
    u8 *e;
    u8 *buf;
    s32 end;

    if (func_8003B5DC((s32)g) == 0 || *(s32 *)((u8 *)g + 0x84) != 1)
    {
        return;
    }
    dims = g->dims;
    body = D_800CDC9C->unk54;
    py = (*(s32 *)(body + 0x1FC) + g->unk70 - dims[5]) / dims[8];
    x0 = (*(s32 *)(body + 0x1F4) + g->unk68 - dims[3]) / dims[6] - 5;
    y0 = py - 5;
    for (y = y0; y < y0 + 10; y++)
    {
        if (y >= g->dims[2])
        {
            break;
        }
        if (y < 0)
        {
            continue;
        }
        x = x0;
        if (x0 < x0 + 10)
        {
            do
            {
                if (x >= g->dims[0])
                {
                    goto next_y;
                }
                if (x >= 0)
                {
                    o = (BlfItem *)func_8006CA64(x, y, (u8 *)g);
                    if (o != NULL)
                    {
                        s32 oy = o->y;

                        if (o->x != -1 && oy != -1 && (o->x != x || oy != y))
                        {
                            func_80069F2C(o, 2, g, 0);
                        }
                        if (o->x != -1 || o->y != -1)
                        {
                            f = (BlfFlag *)g->flags + o->y * g->dims[0] + o->x;
                            if (f->b[3] != 0)
                            {
                                if (func_80052BB8() == 0 && D_800CCE34 == NULL &&
                                    ((u8)f->b[3] == 2 || (u8)f->b[3] == 0xC))
                                {
                                    func_80069F2C(o, 0x11, g, 1);
                                }
                                else if (D_800CCE34 == NULL && (u8)f->b[3] == 8 && func_80052BB8() == 0)
                                {
                                    func_80069F2C(o, 0x12, g, 1);
                                }
                                else if ((u8)f->b[3] == 9)
                                {
                                    void *p;

                                    D_800CD074--;
                                    p = (void *)UNPTR24(f->w);
                                    if (p != (void *)UNPTR24(0))
                                    {
                                        func_8009BD9C(p);
                                        f->w &= 0xFF000000;
                                    }
                                    do
                                    {
                                        g->unk9C--;
                                    } while (0);
                                    f->w = (f->w & 0xFFFFFF) | 0x4000000;
                                }
                                else if ((u8)f->b[3] == 5)
                                {
                                    func_80069F2C(o, 3, g, 0);
                                }
                                else if ((u8)f->b[3] == 6)
                                {
                                    func_8006A110(g, o->x, o->y);
                                }
                                else if ((u8)f->b[3] == 7 && PS1_PTR(o))
                                {
                                    s32 base;

                                    end = D_800CD098;
                                    img = (BlfImage *)((u8 *)o->buf + o->unk20) + D_800CD094;
                                    i = D_800CD094;
                                    base = img->offset;
                                    for (; i <= end; i++, img++)
                                    {
                                        buf = (u8 *)(img->offset + (UNPTR24(f->w) - base));
                                        e = D_800D11E0 + g->unk5C[img->unk6] * 0x28;
                                        buf += D_800CD090;
                                        if ((e[0xF] & 1) && !(e[0xF] & 2))
                                        {
                                            s16 w = img->w;

                                            if (w != 0 && img->h != 0)
                                            {
                                                s32 size;

                                                rect.w = (img->mode == 4) ? (w >> 2) : (w >> 1);
                                                rect.h = img->h;
                                                rect.x = *(u16 *)(e + 2) & 0x3FF;
                                                rect.y = *(u32 *)(e + 4) & 0x3FF;
                                                LoadImage(&rect, (u_long *)buf);
                                                {
                                                    u32 cy;

                                                    rect.x = *(u32 *)(e + 0xC) & 0x3FF;
                                                    cy = *(u32 *)(e + 0xC);
                                                    rect.w = 0x40;
                                                    rect.h = 1;
                                                    rect.y = (cy >> 10) & 0x3FF;
                                                }
                                                size = img->w * img->h;
                                                LoadImage(&rect, (u_long *)(buf + (img->mode == 4 ? size >> 1 : size)));
                                            }
                                            e[0xF] |= 2;
                                        }
                                    }
                                    f->w = (f->w & 0xFFFFFF) | 0x9000000;
                                }
                            }
                        }
                    }
                }
                x++;
            } while (x < x0 + 10);
        }
next_y:;
    }
}

/* Walks the BLF cells around the player (or all of them) and loads or unloads their items by distance. */
#define BLF_ABS(x) ((x) < 0 ? -(x) : (x))

/* Runs a command on every cell of a grid (all), or on the cells around the player by distance. */
void func_8006B390(s32 all, BlfObj *o)
{
    s32 cx;
    s32 cz;
    s32 xs;
    s32 xe;
    s32 zs;
    s32 ze;
    s32 x;
    s32 z;
    s32 px;
    s32 pz;
    BlfFlag *f;
    BlfItem *r;
    u8 *player;
    BlfInfo *info;
    s32 k;
    s32 dx;
    s32 dz;
    s32 d;
    s32 tx;
    s32 tz;

    ze = (u8)all >> 8; // FAKE: always 0; a plain 0 gets propagated into zs and xs
    if (func_8003B5DC((s32)o) == 0)
    {
        return;
    }
    player = D_800CDC9C->unk54;
    info = o->info;
    cx = (*(s32 *)(player + 0x1F4) + o->ox - info->x0) / info->sx;
    cz = (*(s32 *)(player + 0x1FC) + o->oz - info->z0) / info->sz;
    tx = cx - 5;
    tz = cz - 5;
    if (all)
    {
        zs = xs = ze;
        xe = info->w;
        ze = info->h;
    }
    else
    {
        xs = tx;
        xe = cx + 5;
        zs = tz;
        ze = cz + 5;
        if (info->w < xe)
        {
            xe = info->w;
        }
        if (info->h < ze)
        {
            ze = info->h;
        }
        if (xs < 0)
        {
            xs = 0;
        }
        if (zs < 0)
        {
            zs = 0;
        }
    }
    z = zs;
    pz = o->info->z0 + o->info->sz * z;
    for (; z < ze; z++, pz += o->info->sz)
    {
        x = xs;
        f = (BlfFlag *)(o->unk24 + z * o->info->w + x);
        px = o->info->x0 + o->info->sx * x;
        for (; x < xe; x++, px += o->info->sx, f++)
        {
            r = (BlfItem *)func_8006CA64(x, z, (u8 *)o);
            if (r == NULL)
            {
                continue;
            }
            if (r->x != -1 && r->y != -1 && (r->x != x || r->y != z) && func_80069F2C(r, 0x15, (Grid *)o, 0) == 0)
            {
                continue;
            }
            k = f->b[3];
            if (k == 0)
            {
                continue;
            }
            if (((u8)k == 9 || (u8)k == 7) && all)
            {
                D_800CD074--;
            }
            if (all)
            {
                func_80069CD8(r, 0xE, (Grid *)o, 0);
                continue;
            }
            dx = px - (*(s32 *)(D_800CDC9C->unk54 + 0x1F4) + o->ox) + o->info->sx / 2;
            dx = dx >= 0 ? dx : -dx;
            dx -= o->info->sx;
            dz = pz - (*(s32 *)(D_800CDC9C->unk54 + 0x1FC) + o->oz) + o->info->sz / 2;
            dz = dz >= 0 ? dz : -dz;
            dz -= o->info->sz;
            d = D_800CDC9C->unkA8;
            if (dx >= d || dz >= d)
            {
                func_80069F2C(r, 5, (Grid *)o, 0);
            }
            else if (dx * dx + dz * dz > d * d)
            {
                func_80069F2C(r, 6, (Grid *)o, 0);
            }
        }
    }
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and in a few reordered loads and branches. */
#include <inline_c.h>
#include <libapi.h>

#define BLG(t, off)    (*(t *)((u8 *)D_800CDC9C + (off)))
#define BLP(t, off)    (*(t *)(BLG(u8 *, 0x54) + (off)))
#define GRF(g, t, off) (*(t *)((u8 *)(g) + (off)))

s32 D_800CD0A0;
s32 D_800CD09C;
s32 D_800CDECC;
extern s16 D_800CDF30;
extern s16 D_800CDF34;
s32 D_800CDE54;
s32 D_800CDD8C;
extern s32 D_800CD0B8;
extern VECTOR D_801FCA00;
extern SVECTOR D_800CD0A4;
extern s32 D_800CCD0C;
#ifndef PLATFORM_PC
extern u8 D_24700[]; /* a macro on PC (blasto.h) */
#endif
extern s32 func_8004D5C0(s32 a, s32 b, s32 c);
extern void func_8004D5C8(s32 a);
extern void func_800779DC(void);
extern void func_80042288(u8 *a);
extern void func_800528C8(void);
extern void func_80052A40(void);
extern void func_800559EC(s32 a, s32 b, s32 c);
extern void func_80051440(char *file, s32 line, s32 *a);
extern void func_8007DAE8(u8 *o, s32 a, s32 y, s32 b);
extern void func_8007E00C(u8 *o, s32 a, s32 y, s32 b);
extern void func_8007E688(u8 *o, s32 a, s32 y, s32 b);
extern void func_8007F6F4(u8 *o, s32 a, s32 y, s32 b);

#ifdef PLATFORM_PC
/*
 * Stable 3D: all of the level.
 *
 * The PS1 fades the level out at the fog's distance (0xA4) and leaves out the
 * cells 7000 further on. Here the fog is the same, and from where it is
 * complete to where the PS1 has no more cells, the level goes over into the
 * sky: as much is seen as there, but nothing is cut off or appears at once.
 * For that all that is loaded is drawn, and the rest of the level's cells are
 * from the PC's own copy (scenery.c). What the game loads, and when, stays as
 * it was: a cell's objects start with it.
 */
#define PC_FAR_MAX 44000 /* to the middle of a cell */

/* The cell's place in the view, to a fraction of a unit: rounded, there were
 * cracks between the cells of one 0x4000 square and the next. */
static void pc_place_cell(MATRIX *m, s32 x, s32 y, s32 z)
{
    VECTOR v;
    s32 i;

    v.vx = x;
    v.vy = y;
    v.vz = z;
    for (i = 0; i < 3; i++)
    {
        m->t[i] = (s32)(((long long)m->m[i][0] * x + (long long)m->m[i][1] * y + (long long)m->m[i][2] * z) >> 12);
    }
    SetTransMatrix(m);
    psx_exact_ldtr(m, &v);
}

/* How far from `at`, the middle of a cell at the camera's height, the rest of the cell can be:
 * at.vx and at.vz go as far that way as anything of it that is not all fog. The game only looks at
 * that height, and with the camera looking down leaves out cells whose floor is in full view. */
static void pc_cell_reach(const MATRIX *m, VECTOR *reach)
{
    reach->vx = BLF_ABS(m->m[0][1]) * BLG(s32, 0xA8) >> 12;
    reach->vz = BLF_ABS(m->m[2][1]) * BLG(s32, 0xA8) >> 12;
}

/* The cells the game has not loaded; m is the view's rotation, loaded. */
static void pc_draw_far(Grid *g, MATRIX *m)
{
    SVECTOR mid;
    VECTOR at;
    VECTOR reach;
    BlfFlag *fl;
    BlfItem *o;
    s32 *dims = g->dims;
    s32 camx = BLG(s32, 0x14) + g->unk68;
    s32 camy = BLG(s32, 0x18) + g->unk6C;
    s32 camz = BLG(s32, 0x1C) + g->unk70;
    s32 x, y, wx, wz, dx, dz, lim;
    long flag;

    if (BLG(s32, 0x60) < 0x14 || D_800CCD0C != 0 || GRF(g, s32, 0x88) == 0 || GRF(g, s32, 0x80) >= BLG(s32, 0x60))
    {
        return;
    }
    pc_cell_reach(m, &reach);
    for (y = 0; y < dims[2]; y++)
    {
        wz = dims[5] + dims[8] * y;
        dz = wz - camz + dims[8] / 2;
        if (BLF_ABS(dz) > PC_FAR_MAX)
        {
            continue;
        }
        for (x = 0; x < dims[0]; x++)
        {
            wx = dims[3] + dims[6] * x;
            dx = wx - camx + dims[6] / 2;
            fl = (BlfFlag *)g->flags + y * dims[0] + x;
            if (g->cells[y * dims[0] + x].unk4 <= 0x60 || BLF_ABS(dx) > PC_FAR_MAX)
            {
                continue;
            }
            o = (BlfItem *)func_8006CA64(x, y, (u8 *)g);
            if (fl->b[3] == 4 && o != NULL && o->x == x && o->y == y && x >= D_800CDF30 && x < D_800CDF30 + 10 &&
                y >= D_800CDF34 && y < D_800CDF34 + 10)
            {
                continue; /* the game's own, just drawn */
            }
            pc_place_cell(m, (((wx + 0x100000) & ~0x3FFF) - 0x100000) - camx, -camy,
                          (((wz + 0x100000) & ~0x3FFF) - 0x100000) - camz);
            mid.vx = (wx & 0x3FFF) + dims[6] / 2;
            mid.vy = camy;
            mid.vz = (wz & 0x3FFF) + dims[8] / 2;
            RotTrans(&mid, &at, &flag);
            lim = BLG(s32, 0x1E4) * (at.vz + reach.vz + dims[8]) + 0x19000 + (reach.vx << 8);
            at.vx = VIEW_X(at.vx) << 8;
            if (at.vx >= lim || -lim >= at.vx || at.vz - reach.vz - dims[8] > BLG(s32, 0xA8) || (o = pc_scenery(g, x, y)) == NULL ||
                D_800CDD98 >= PRIM_BUFFER(D_800CDC18) + PRIM_SIZE - 50000)
            {
                continue;
            }
            if (BLF_ABS(dx) > 0x1800 || BLF_ABS(dz) > 0x1800)
            {
                func_8007DAE8((u8 *)o, 0, camy, 0);
                func_8007E00C((u8 *)o, 0, camy, 0);
                func_8007E00C((u8 *)o, 1, camy, 0);
            }
            else
            {
                func_8007E688((u8 *)o, 0, camy, 0);
                func_8007F6F4((u8 *)o, 0, camy, 0);
                func_8007F6F4((u8 *)o, 1, camy, 0);
            }
        }
    }
    m->t[0] = 0;
    m->t[1] = 0;
    m->t[2] = 0;
    SetTransMatrix(m);
}
#endif

void func_8006B7A0(MATRIX *view, s32 a1, s32 a2, s32 a3)
{
    SVECTOR sv10;
    SVECTOR sv18;
    SVECTOR rot;
    VECTOR v28;
    MATRIX m48;
    MATRIX m68;
#ifdef PLATFORM_PC
    s32 far;
#endif
    s32 vis;
    s32 depth;
    s32 lim;
    s32 n;
    s32 x0;
    s32 y0;
    BlfFlag *fl;
    s32 dz;
    s32 wz;
    s32 handle;
    s32 wzr;
    s32 saveA4;
    s32 dx;
    s32 x;
    s32 y;
    s32 wx;
    s32 i;
    s32 s;
    s32 *dims;
    u8 *pl;
    Grid *g;
    BlfItem *o;

    rot = D_800CD0A4;
    D_800CD0A0 = 0;
    D_800CD09C = 0;
    for (g = (Grid *)D_800CDC6C; g != NULL; g = GRF(g, Grid *, 0x14))
    {
        if (GRF(g, s32, 0x84) != 1)
        {
            continue;
        }
        dims = g->dims;
        pl = BLG(u8 *, 0x54);
        y = (*(s32 *)(pl + 0x1FC) + g->unk70 - dims[5]) / dims[8];
        x0 = (*(s32 *)(pl + 0x1F4) + g->unk68 - dims[3]) / dims[6] - 5;
        y0 = y - 5;
        for (y = y0; y < y0 + 10 && y < g->dims[2]; y++)
        {
            if (y < 0)
            {
                continue;
            }
            for (x = x0; x < x0 + 10 && x < g->dims[0]; x++)
            {
                if (x < 0)
                {
                    continue;
                }
                o = (BlfItem *)func_8006CA64(x, y, (u8 *)g);
                if (o != NULL && (o->x != -1 || o->y != -1) && (o->x != x || o->y != y))
                {
                    func_80069F2C(o, 0x1C, g, 0);
                }
            }
        }
    }
    saveA4 = BLG(s32, 0xA4);
    if (BLG(s32, 0x258) == 0)
    {
        func_800779DC();
    }
    if (D_800CCD0C != 0 && BLG(u8 *, 0x58) != NULL)
    {
        s = BLG(s32, 0x328);
        BLG(s32, 0x328) = 0;
        *(s16 *)(BLG(u8 *, 0x58) + 0x394) = 1;
        for (i = 0; i < 10; i++)
        {
            func_80042288(BLG(u8 *, 0x58));
        }
        BLG(s32, 0x328) = s;
    }
    if (BLG(s32, 0x60) < 0x14)
    {
        BLG(s32, 0x14) = BLP(s32, 0x1F4) + GRF(D_800CDC6C, s32, 0x68);
        BLG(s32, 0x18) = BLP(s32, 0x1F8) + GRF(D_800CDC6C, s32, 0x6C) - 900;
        BLG(s32, 0x1C) = BLP(s32, 0x1FC) + GRF(D_800CDC6C, s32, 0x70) - 1500;
    }
    for (g = (Grid *)D_800CDC6C; g != NULL; g = GRF(g, Grid *, 0x14))
    {
        if (GRF(g, s32, 0x84) != 1)
        {
            continue;
        }
        sv18.vy = 0;
        sv18.vx = g->dims[6] / 2;
        sv18.vz = g->dims[8] / 2;
        dims = g->dims;
        pl = BLG(u8 *, 0x54);
        x0 = (*(s32 *)(pl + 0x1F4) + g->unk68 - dims[3]) / dims[6] - 5;
        D_800CDF30 = x0;
        y0 = (*(s32 *)(pl + 0x1FC) + g->unk70 - dims[5]) / dims[8] - 5;
        D_800CDF34 = y0;
        if (BLG(s32, 0x60) == 0x1E)
        {
            func_8006F5A8(BLG(s32, 0x234));
        }
        D_800CDE54 = 0;
        if (BLG(s32, 0x9C) == 0 || BLG(s32, 0x60) == 0)
        {
            BLG(s32, 0xA4) = saveA4;
            return;
        }
        handle = func_8004D5C0(200, 100, 100);
        PushMatrix();
        RotMatrixYXZ(&rot, &m48);
        m68 = *view;
        PopMatrix();
        SetRotMatrix(&m68);
        sv18.vy = 0;
        sv18.vx = g->dims[6] / 2;
        sv18.vz = g->dims[8] / 2;
        RotTrans(&sv18, &D_801FCA00, (long *)SCRATCHPAD_ADDR(0xC));
        D_800CDD8C = BLG(s32, 0xA4);
#ifdef PLATFORM_PC
        psx_exact_fade(BLG(s32, 0xA4) + 1024, BLG(s32, 0xA8));
#endif
        func_8009BC28((void *)SCRATCHPAD_ADDR(0x2C), (s32)&D_800CDEA4, 4);
        func_800528C8();
        do
        {
            func_800516DC(0);
            if (BLG(s32, 0x60) == 2)
            {
                func_80052A40();
            }
#ifdef PLATFORM_PC
            psx_exact_scale(PSX_EXACT_WORLD | PSX_EXACT_FADES);
#endif
            for (y = y0, wz = g->dims[5] + g->dims[8] * y; y < y0 + 10 && y < g->dims[2]; y++, wz += g->dims[8])
            {
                dz = wz - (BLG(s32, 0x1C) + g->unk70) + g->dims[8] / 2;
#ifdef PLATFORM_PC
                if (!psx_exact_enabled())
#endif
                if (BLG(s32, 0x180) == 0 && (-BLG(s32, 0xA8) >= dz || dz >= BLG(s32, 0xA8)))
                {
                    continue;
                }
                x = x0;
                fl = (BlfFlag *)g->flags + y * g->dims[0] + x;
                wzr = ((wz + 0x100000) & ~0x3FFF) - 0x100000;
                for (wx = g->dims[3] + g->dims[6] * x; x < x0 + 10 && x < g->dims[0]; x++, wx += g->dims[6], fl++)
                {
                    o = (BlfItem *)func_8006CA64(x, y, (u8 *)g);
                    if (o == NULL)
                    {
                        continue;
                    }
                    if (o->x != -1 && o->y != -1 && (o->x != x || o->y != y) && func_80069F2C(o, 0x16, g, 0) == 0)
                    {
                        continue;
                    }
                    if (g->cells[y * g->dims[0] + x].unk4 == 0x60)
                    {
                        continue;
                    }
                    s = BLG(s32, 0x14) + g->unk68;
                    dx = wx - s + g->dims[6] / 2;
#ifdef PLATFORM_PC
                    /* one the PS1 leaves out: only drawn, if it is loaded */
                    far = BLG(s32, 0x180) == 0 &&
                          (-BLG(s32, 0xA8) >= dz || dz >= BLG(s32, 0xA8) || -BLG(s32, 0xA8) >= dx ||
                           dx >= BLG(s32, 0xA8) || BLG(s32, 0xA8) * BLG(s32, 0xA8) < dx * dx + dz * dz ||
                           BLF_ABS(dx) >= saveA4 + g->dims[6] + 0x400 || BLF_ABS(dz) >= g->dims[8] + saveA4 + 0x7E8);
                    if (far && psx_exact_enabled())
                    {
                        if (fl->b[3] != 4)
                        {
                            continue;
                        }
                    }
                    else
#endif
                    if (BLG(s32, 0x180) == 0)
                    {
                        if (-BLG(s32, 0xA8) >= dx || dx >= BLG(s32, 0xA8))
                        {
                            continue;
                        }
                        if (BLG(s32, 0xA8) * BLG(s32, 0xA8) < dx * dx + dz * dz)
                        {
                            continue;
                        }
                        if ((dx < 0 ? -dx : dx) >= saveA4 + g->dims[6] + 0x400)
                        {
                            continue;
                        }
                        if ((dz < 0 ? -dz : dz) >= g->dims[8] + saveA4 + 0x7E8)
                        {
                            continue;
                        }
                    }
                    sv10.vx = (((wx + 0x100000) & ~0x3FFF) - 0x100000) - s;
                    sv10.vz = wzr - (BLG(s32, 0x1C) + g->unk70);
                    sv10.vy = -(BLG(s32, 0x18) + g->unk6C);
#ifdef PLATFORM_PC
                    if (psx_exact_enabled())
                    {
                        pc_place_cell(&m68, (((wx + 0x100000) & ~0x3FFF) - 0x100000) - s, sv10.vy,
                                      wzr - (BLG(s32, 0x1C) + g->unk70));
                    }
                    else
                    {
                        RotTrans(&sv10, (VECTOR *)m68.t, (long *)SCRATCHPAD_ADDR(0xC));
                        SetTransMatrix(&m68);
                    }
#else
                    RotTrans(&sv10, (VECTOR *)m68.t, (long *)SCRATCHPAD_ADDR(0xC));
                    SetTransMatrix(&m68);
#endif
                    sv18.vx = (wx & 0x3FFF) + g->dims[6] / 2;
                    sv18.vy = BLG(s32, 0x18) + g->unk6C;
                    sv18.vz = (wz & 0x3FFF) + g->dims[8] / 2;
                    RotTrans(&sv18, &v28, (long *)SCRATCHPAD_ADDR(0xC));
                    v28.vx = VIEW_X(v28.vx) << 8;
#ifdef PLATFORM_PC
                    if (psx_exact_enabled())
                    {
                        VECTOR reach;

                        pc_cell_reach(&m68, &reach);
                        v28.vz += reach.vz;
                        reach.vx <<= 8;
                        v28.vx = BLF_ABS(v28.vx) > reach.vx ? BLF_ABS(v28.vx) - reach.vx : 0; /* either side is alike */
                    }
#endif
                    vis = 0;
                    if (BLG(s32, 0x180) != 0 ||
                        (lim = BLG(s32, 0x1E4) * (v28.vz + g->dims[8]) + 0x19000, v28.vx < lim && -lim < v28.vx))
                    {
                        vis = 1;
                    }
                    if (vis)
                    {
                        pl = BLG(u8 *, 0x54);
                        dx = (wx - *(s32 *)(pl + 0x1F4)) + g->dims[6] / 2 - g->unk68;
                        dz = (wz - *(s32 *)(pl + 0x1FC)) + g->dims[8] / 2 - g->unk70;
                        depth = (dx * rsin(BLG(s16, 0x3E)) + dz * rcos(BLG(s16, 0x3E))) >> 12;
                        if (fl->b[3] != 4)
                        {
                            m68.t[0] = 0;
                            m68.t[1] = 0;
                            m68.t[2] = 0;
                            SetTransMatrix(&m68);
                            if (BLG(s32, 0x60) >= 2 && fl->b[3] == 0 && BLG(s32, 0x180) == 0 &&
                                func_80069530(g, x, y) == 0)
                            {
                                func_80068910(g, x, y);
                            }
                            continue;
                        }
                        if (BLG(s32, 0x60) != 2 && BLG(s32, 0x60) >= 0x14 && D_800CCD0C == 0 &&
                            GRF(g, s32, 0x88) != 0 && GRF(g, s32, 0x80) < BLG(s32, 0x60) &&
                            (BLG(s32, 0x178) != 0 ||
                             D_800CDD98 < PRIM_BUFFER(D_800CDC18) + PRIM_SIZE - 15000))
                        {
                            if (depth >= 0xD49 || BLG(s32, 0x180) != 0)
                            {
                                EnterCriticalSection();
                                func_8007DAE8((u8 *)o, 0, BLG(s32, 0x18) + g->unk6C, 0);
                                func_8007E00C((u8 *)o, 0, BLG(s32, 0x18) + g->unk6C, 0);
                                func_8007E00C((u8 *)o, 1, BLG(s32, 0x18) + g->unk6C, 0);
                            }
                            else
                            {
#ifdef PLATFORM_PC
                                if (!far)
#endif
                                if (x >= 0 && x < g->dims[0] && y >= 0 && y < g->dims[2])
                                {
                                    n = x + y * g->dims[0];
                                    GRF(g, u8 *, 0x54)[n / 8] |= 1 << (n & 7);
                                }
                                EnterCriticalSection();
                                func_8007E688((u8 *)o, 0, BLG(s32, 0x18) + g->unk6C, 0);
                                func_8007F6F4((u8 *)o, 0, BLG(s32, 0x18) + g->unk6C, 0);
                                func_8007F6F4((u8 *)o, 1, BLG(s32, 0x18) + g->unk6C, 0);
                            }
                            ExitCriticalSection();
                        }
                    }
                    m68.t[0] = 0;
                    m68.t[1] = 0;
                    m68.t[2] = 0;
                    SetTransMatrix(&m68);
                }
            }
#ifdef PLATFORM_PC
            if (psx_exact_enabled())
            {
                pc_draw_far(g, &m68);
            }
            psx_exact_scale(PSX_EXACT_WORLD);
#endif
            if (BLG(s32, 0x180) == 0 && D_800CD044 == 0 && BLG(s32, 0x60) >= 3)
            {
                for (y = y0, wz = g->dims[5] + g->dims[8] * y; y < y0 + 10 && y < g->dims[2]; y++, wz += g->dims[8])
                {
                    dz = wz - (BLP(s32, 0x1FC) + g->unk70) + g->dims[8] / 2;
                    if (-BLG(s32, 0xA8) >= dz || dz >= BLG(s32, 0xA8))
                    {
                        continue;
                    }
                    x = x0;
                    fl = (BlfFlag *)g->flags + y * g->dims[0] + x;
                    for (wx = g->dims[3] + g->dims[6] * x; x < x0 + 10 && x < g->dims[0]; x++, wx += g->dims[6], fl++)
                    {
                        o = (BlfItem *)func_8006CA64(x, y, (u8 *)g);
                        if (o == NULL || (o->x == x && o->y == y))
                        {
                            continue;
                        }
                        if (o->x != -1 && o->y != -1 && (o->x != x || o->y != y) && func_80069F2C(o, 0x17, g, 0) == 0)
                        {
                            func_8009B3A0();
                            continue;
                        }
                        if (g->cells[y * g->dims[0] + x].unk4 == 0x60 || fl->b[3] != 0)
                        {
                            continue;
                        }
                        dx = wx - (BLP(s32, 0x1F4) + g->unk68) + g->dims[6] / 2;
                        if (-BLG(s32, 0xA8) >= dx || dx >= BLG(s32, 0xA8))
                        {
                            continue;
                        }
                        if (BLG(s32, 0xA8) * BLG(s32, 0xA8) >= dx * dx + dz * dz && func_80069F2C(o, 8, g, 0) != 0 &&
                            func_80069530(g, x, y) == 0)
                        {
                            func_80068910(g, x, y);
                        }
                    }
                }
            }
            func_800559EC(0, 0, 0);
            if (BLG(s32, 0x60) < 0x14)
            {
                func_80051440(D_8003526C, 0xBF3, &D_800CD0B8);
            }
            if (BLG(s32, 0x60) >= 0x15)
            {
                func_8006B390(0, (BlfObj *)g);
            }
            if (g->unk9C != 0 || BLG(s32, 0x60) == 2)
            {
                func_8006ADDC(g);
            }
        } while (BLG(s32, 0x60) < 0x14 && D_800CCE34 != NULL);
        BLG(s32, 0xA0) = 0;
        func_8004D5C8(handle);
    }
    BLG(s32, 0xA4) = saveA4;
    BLG(s32, 0x64) += D_800CDECC;
    gte_SetFarColor(0x10, 0x10, 0x3A);
}
#else
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006B7A0);
#endif

s32 func_8006C9FC(void)
{
    func_8006F5A8(D_800CDC9C->unk234);
    return 2;
}

s32 func_8006CA28(void)
{
    D_800CDC30 = SCRIPT_ARG(0);
    D_800CDC34 = SCRIPT_ARG(1);
    return 2;
}

s32 func_8006CA4C(void)
{
    D_800CDC30 = D_800CDC34;
    return 2;
}

u8 *func_8006CA64(s32 x, s32 y, u8 *obj)
{
    Grid *g = (Grid *)obj;
    BlfNode *n;
    s32 found = 0;

    for (n = D_800CDC6C; n != 0; n = n->next)
    {
        if (n == (BlfNode *)g)
        {
            found = 1;
            break;
        }
    }
    if (!found)
    {
        return 0;
    }
    if (x < 0 || y < 0 || x >= g->dims[0] || y >= g->dims[2])
    {
        return 0;
    }
    x += 1000;
    y += 1000;
    x %= 10;
    y %= 10;
    return *(u8 **)g->unk28 + (x + y * 10) * 52;
}

s32 func_8006CB70(void)
{
    BlfNode *n;

    n = D_800CDC6C;
    script->result = -1;
    for (; n != NULL; n = n->next)
    {
        if (strcmp((char *)SCRATCHPAD_ADDR(0xC), D_800BFB50[n->type]) == 0)
        {
            script->result = n->val;
            if (D_800CDEFC >= 2)
            {
                n->val = *(s32 *)SCRATCHPAD_ADDR(0x24);
            }
        }
    }
    return 2;
}

void func_8006CC10(void)
{
}

void func_8006CC18(void)
{
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and scheduling around the inline GTE sequences. */
#include <inline_c.h>

/* A gouraud triangle of a shadow/reflection mesh. */
typedef struct ShTri
{
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ SVECTOR v[3];
    /* 0x20 */ CVECTOR c[3];
} ShTri; /* size 0x2C */

extern s32 D_800CDD8C;
extern MATRIX D_800C14AC;
extern u8 *D_800CDCC4;

#define SPAD(t, off) (*(t *)(SCRATCHPAD_ADDR(0) + (off)))

/* Depth-cue factor for a vertex depth. */
#define SH_DP(d, z)                                                                                                    \
    d = ((z) - fogz) * 4;                                                                                              \
    if (d >= 0x1000)                                                                                                   \
    {                                                                                                                  \
        d = 0xFFF;                                                                                                     \
    }                                                                                                                  \
    if (d < 0)                                                                                                         \
    {                                                                                                                  \
        d = 0;                                                                                                         \
    }

/* Fog the three vertex colours of a triangle into the primitive. */
#define SH_FOG(p, e, d)                                                                                                \
    gte_ldrgb(&(e)->c[0]);                                                                                             \
    SH_DP(d, SPAD(s32, 0x10));                                                                                         \
    if (!((e)->c[0].cd & 2))                                                                                           \
    {                                                                                                                  \
        gte_SetFarColor(SPAD(s32, 0x2C) & 0xFF, (SPAD(s32, 0x2C) >> 8) & 0xFF, (SPAD(s32, 0x2C) >> 16) & 0xFF);        \
    }                                                                                                                  \
    else                                                                                                               \
    {                                                                                                                  \
        gte_SetFarColor(0, 0, 0);                                                                                      \
    }                                                                                                                  \
    gte_lddp(d);                                                                                                       \
    gte_dpcs();                                                                                                        \
    SH_DP(d, SPAD(s32, 0x14));                                                                                         \
    gte_strgb(&(p)->r0);                                                                                               \
    gte_ldrgb(&(e)->c[1]);                                                                                             \
    gte_lddp(d);                                                                                                       \
    gte_dpcs();                                                                                                        \
    SH_DP(d, SPAD(s32, 0x18));                                                                                         \
    gte_strgb(&(p)->r1);                                                                                               \
    gte_ldrgb(&(e)->c[2]);                                                                                             \
    gte_lddp(d);                                                                                                       \
    gte_dpcs();                                                                                                        \
    gte_strgb(&(p)->r2);

/* OT slot of a triangle from its average depth, screen height and layer. */
#define SH_OTZ(p, e, z)                                                                                                \
    z = 0x178 - ((p)->y0 + (p)->y1 + (p)->y2);                                                                         \
    z = SPAD(s32, 0x04) + ((z < 0 ? -z : z) >> 2) + (((e)->v[2].pad & 0xF) << 5);

void func_8006CC20(void *arg, s32 unused)
{
    SVECTOR tri[3];
    SVECTOR out[3];
    s32 idx[3];
    POLY_G3 loc;
    s32 t[3];
    ShTri *e;
    u8 *pc;
    u8 *pv;
    s32 n;
    s32 fogz;
    s32 mask;
    s32 cnt;
    s32 side;
    s32 px;
    s32 py;
    s32 pz;
    s32 i;
    s32 k;
    s32 z;
    s32 d;
    u8 *prev;
    POLY_G3 *p;
    SVECTOR *v;

    prev = NULL;
    e = (ShTri *)(*(u8 **)arg + 0x60);
    n = *(s16 *)((u8 *)arg + 8);
    fogz = D_800CDD8C;
    for (; n > 0; n--, e++)
    {
        gte_ldv3c(e->v);
        gte_rtpt();
        gte_stsz3c((s32 *)SCRATCHPAD_ADDR(0x10));
        if (SPAD(s32, 0x10) < 0x80)
        {
            continue;
        }
        if (e->v[0].vy >= D_800CDC30 && e->v[1].vy >= D_800CDC30 && e->v[2].vy >= D_800CDC30)
        {
            if (D_800CDC34 >= e->v[0].vy && D_800CDC34 >= e->v[1].vy && D_800CDC34 >= e->v[2].vy)
            {
                gte_nclip();
                gte_stopz((s32 *)SCRATCHPAD_ADDR(0x8));
                if (SPAD(s32, 0x08) <= 0)
                {
                    continue;
                }
                p = (POLY_G3 *)D_800CDD98;
                setPolyG3(p);
                D_800CDD98 += sizeof(POLY_G3);
                gte_stsxy3_g3(p);
                gte_avsz3();
                gte_stotz((s32 *)SCRATCHPAD_ADDR(0x4));
                SH_OTZ(p, e, z);
                SPAD(s32, 0x1C) = SPAD(s32, 0x04) * 4 - fogz;
                if (SPAD(s32, 0x1C) < -0x6C0)
                {
                    *(u32 *)&p->r0 = *(u32 *)&e->c[0];
                    *(u32 *)&p->r1 = *(u32 *)&e->c[1];
                    *(u32 *)&p->r2 = *(u32 *)&e->c[2];
                    addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
                    continue;
                }
                addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
                SH_FOG(p, e, d);
                continue;
            }
            if (e->v[0].vy > D_800CDC34 + 0x6C0)
            {
                continue;
            }
            side = 1;
            mask = 0;
            cnt = 0;
            if (e->v[0].vy < D_800CDC34)
            {
                mask = 1;
                cnt = 1;
            }
            if (e->v[1].vy < D_800CDC34)
            {
                mask += 2;
                cnt++;
            }
            if (e->v[2].vy < D_800CDC34)
            {
                mask += 4;
                cnt++;
            }
        }
        else
        {
            if (e->v[0].vy < D_800CDC30 - 0x6C0)
            {
                continue;
            }
            side = 0;
            mask = 0;
            cnt = 0;
            if (D_800CDC30 < e->v[0].vy)
            {
                mask = 1;
                cnt = 1;
            }
            if (D_800CDC30 < e->v[1].vy)
            {
                mask += 2;
                cnt++;
            }
            if (D_800CDC30 < e->v[2].vy)
            {
                mask += 4;
                cnt++;
            }
        }
        if (side < 0 || cnt == 0)
        {
            continue;
        }
        tri[0] = e->v[0];
        tri[1] = e->v[1];
        tri[2] = e->v[2];
        if (cnt == 1)
        {
            k = mask >> 1;
            px = tri[k].vx;
            py = tri[k].vy;
            pz = tri[k].vz;
            for (i = 0; i < 3; i++)
            {
                if (i == k)
                {
                    continue;
                }
                v = &tri[i];
                if (side == 1)
                {
                    t[i] = ((v->vy - D_800CDC34) << 12) / ((v->vy - py) | 1);
                }
                else
                {
                    t[i] = ((D_800CDC30 - v->vy) << 12) / ((py - v->vy) | 1);
                }
                v->vx -= (v->vx - px) * t[i] / 4096;
                v->vz -= (v->vz - pz) * t[i] / 4096;
                v->vy = (&D_800CDC30)[side];
            }
            gte_ldv0(&tri[0]);
            gte_rtv0tr();
            gte_stsv(&tri[0]);
            gte_ldv0(&tri[1]);
            gte_rtv0tr();
            gte_stsv(&tri[1]);
            gte_ldv0(&tri[2]);
            gte_rtv0tr();
            gte_stsv(&tri[2]);
            gte_ldv3c(tri);
            PushMatrix();
            SetRotMatrix(&D_800C14AC);
            SetTransMatrix(&D_800C14AC);
            gte_rtpt();
            gte_nclip();
            gte_stopz((s32 *)SCRATCHPAD_ADDR(0x8));
            if (SPAD(s32, 0x08) > 0)
            {
                p = (POLY_G3 *)D_800CDD98;
                setPolyG3(p);
                D_800CDD98 += sizeof(POLY_G3);
                gte_stsxy3_g3(p);
                pc = &p->r0;
                *(u32 *)&p->r0 = *(u32 *)&e->c[0];
                *(u32 *)&p->r1 = *(u32 *)&e->c[1];
                *(u32 *)&p->r2 = *(u32 *)&e->c[2];
                for (i = 0; i < 3; i++)
                {
                    if (i == k)
                    {
                        continue;
                    }
                    pv = pc + i * 8;
                    pv[0] -= (pv[0] - pc[k * 8 + 0]) * t[i] / 4096;
                    pv[1] -= (pv[1] - pc[k * 8 + 1]) * t[i] / 4096;
                    pv[2] -= (pv[2] - pc[k * 8 + 2]) * t[i] / 4096;
                }
                gte_avsz3();
                gte_stotz((s32 *)SCRATCHPAD_ADDR(0x4));
                SH_OTZ(p, e, z);
                addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
                SH_FOG(p, e, d);
            }
            PopMatrix();
            continue;
        }
        *(u32 *)&loc.r0 = *(u32 *)&e->c[0];
        *(u32 *)&loc.r1 = *(u32 *)&e->c[1];
        *(u32 *)&loc.r2 = *(u32 *)&e->c[2];
        if (!(mask & 1))
        {
            idx[0] = 0;
            idx[1] = 1;
            idx[2] = 2;
        }
        if (!(mask & 2))
        {
            idx[0] = 1;
            idx[1] = 0;
            idx[2] = 2;
        }
        if (!(mask & 4))
        {
            idx[0] = 2;
            idx[1] = 1;
            idx[2] = 0;
        }
        px = tri[idx[0]].vx;
        py = tri[idx[0]].vy;
        pz = tri[idx[0]].vz;
        for (i = 1; i < 3; i++)
        {
            p = (POLY_G3 *)D_800CDD98;
            setPolyG3(p);
            D_800CDD98 += sizeof(POLY_G3);
            *(u32 *)&p->r0 = *(u32 *)&loc.r0;
            *(u32 *)&p->r1 = *(u32 *)&loc.r1;
            *(u32 *)&p->r2 = *(u32 *)&loc.r2;
            pc = &p->r0;
            if (i == 2)
            {
                tri[idx[1]].vx = tri[idx[0]].vx;
                tri[idx[1]].vy = tri[idx[0]].vy;
                tri[idx[1]].vz = tri[idx[0]].vz;
                *(u32 *)(pc + idx[1] * 8) = *(u32 *)(prev + idx[0] * 8);
            }
            if (side == 1)
            {
                t[0] = ((py - D_800CDC34) << 12) / ((py - tri[idx[i]].vy) | 1);
            }
            else
            {
                t[0] = ((D_800CDC30 - py) << 12) / ((tri[idx[i]].vy - py) | 1);
            }
            tri[idx[0]].vx = px + (tri[idx[i]].vx - px) * t[0] / 4096;
            tri[idx[0]].vz = pz + (tri[idx[i]].vz - pz) * t[0] / 4096;
            tri[idx[0]].vy = (&D_800CDC30)[side];
            gte_ldv0(&tri[0]);
            gte_rtv0tr();
            gte_stsv(&out[0]);
            gte_ldv0(&tri[1]);
            gte_rtv0tr();
            gte_stsv(&out[1]);
            gte_ldv0(&tri[2]);
            gte_rtv0tr();
            gte_stsv(&out[2]);
            PushMatrix();
            SetRotMatrix(&D_800C14AC);
            SetTransMatrix(&D_800C14AC);
            gte_ldv3c(out);
            gte_rtpt();
            pv = pc + idx[0] * 8;
            pv[0] -= (pv[0] - pc[idx[i] * 8 + 0]) * t[0] / 4096;
            pv[1] -= (pv[1] - pc[idx[i] * 8 + 1]) * t[0] / 4096;
            pv[2] -= (pv[2] - pc[idx[i] * 8 + 2]) * t[0] / 4096;
            if (i == 1)
            {
                gte_nclip();
                gte_stopz((s32 *)SCRATCHPAD_ADDR(0x8));
                if (SPAD(s32, 0x08) <= 0)
                {
                    PopMatrix();
                    break;
                }
                prev = pc;
            }
            gte_stsxy3_g3(p);
            gte_avsz3();
            gte_stotz((s32 *)SCRATCHPAD_ADDR(0x4));
            SH_OTZ(p, e, z);
            p->code = e->c[0].cd;
            addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
            SH_FOG(p, e, d);
            PopMatrix();
        }
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006CC20);
#endif

void func_8006DE88(void)
{
}

void func_8006DE90(void)
{
}

void func_8006DE98(void)
{
}

void func_8006DEA0(void)
{
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and scheduling around the inline GTE sequences. */
#include <inline_c.h>

extern s32 D_800CDD8C;
extern MATRIX D_800C14AC;
extern u8 *D_800CDCC4;

#define SPAD(t, off) (*(t *)(SCRATCHPAD_ADDR(0) + (off)))

/* Depth-cue factor for a vertex depth. */
#define SH_DP(d, z)                                                                                                    \
    d = ((z) - fogz) * 4;                                                                                              \
    if (d >= 0x1000)                                                                                                   \
    {                                                                                                                  \
        d = 0xFFF;                                                                                                     \
    }                                                                                                                  \
    if (d < 0)                                                                                                         \
    {                                                                                                                  \
        d = 0;                                                                                                         \
    }

/* OT slot of a triangle from its average depth, screen height and layer. */
#define SH_OTZ(p, e, z)                                                                                                \
    z = 0x178 - ((p)->y0 + (p)->y1 + (p)->y2);                                                                         \
    z = SPAD(s32, 0x04) + ((z < 0 ? -z : z) >> 2) + (((e)->v[2].pad & 0xF) << 5);

/* A gouraud textured triangle of a shadow/reflection mesh. */
typedef struct ShTex
{
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ SVECTOR v[3];
    /* 0x20 */ CVECTOR c[3];
    /* 0x2C */ u32 uv[3];
} ShTex; /* size 0x38 */

/* Fog three colours (c0..c2) into the primitive; cd selects the far colour. */
#define SHT_FOG(p, c0, c1, c2, cd, d)                                                                                  \
    gte_ldrgb(c0);                                                                                                     \
    SH_DP(d, SPAD(s32, 0x10));                                                                                         \
    if (!((cd) & 2))                                                                                                   \
    {                                                                                                                  \
        gte_SetFarColor(SPAD(s32, 0x2C) & 0xFF, (SPAD(s32, 0x2C) >> 8) & 0xFF, (SPAD(s32, 0x2C) >> 16) & 0xFF);        \
    }                                                                                                                  \
    else                                                                                                               \
    {                                                                                                                  \
        gte_SetFarColor(0, 0, 0);                                                                                      \
    }                                                                                                                  \
    gte_lddp(d);                                                                                                       \
    gte_dpcs();                                                                                                        \
    SH_DP(d, SPAD(s32, 0x14));                                                                                         \
    gte_strgb(&(p)->r0);                                                                                               \
    gte_ldrgb(c1);                                                                                                     \
    gte_lddp(d);                                                                                                       \
    gte_dpcs();                                                                                                        \
    SH_DP(d, SPAD(s32, 0x18));                                                                                         \
    gte_strgb(&(p)->r1);                                                                                               \
    gte_ldrgb(c2);                                                                                                     \
    gte_lddp(d);                                                                                                       \
    gte_dpcs();                                                                                                        \
    gte_strgb(&(p)->r2);

/* Move colour and texture coordinate of vertex a toward vertex b by f/4096. */
#define SHT_LERP(pc, a, b, f)                                                                                          \
    (pc)[(a) * 12 + 0] -= ((pc)[(a) * 12 + 0] - (pc)[(b) * 12 + 0]) * (f) / 4096;                                      \
    (pc)[(a) * 12 + 1] -= ((pc)[(a) * 12 + 1] - (pc)[(b) * 12 + 1]) * (f) / 4096;                                      \
    (pc)[(a) * 12 + 2] -= ((pc)[(a) * 12 + 2] - (pc)[(b) * 12 + 2]) * (f) / 4096;                                      \
    (pc)[(a) * 12 + 8] -= ((pc)[(a) * 12 + 8] - (pc)[(b) * 12 + 8]) * (f) / 4096;                                      \
    (pc)[(a) * 12 + 9] -= ((pc)[(a) * 12 + 9] - (pc)[(b) * 12 + 9]) * (f) / 4096;

void func_8006DEA8(void *arg, s32 unused)
{
    SVECTOR tri[3];
    SVECTOR out[3];
    s32 idx[3];
    POLY_GT3 loc;
    s32 t[3];
    ShTex *e;
    u8 *pc;
    s32 n;
    s32 fogz;
    s32 mask;
    s32 cnt;
    s32 side;
    s32 px;
    s32 py;
    s32 pz;
    s32 i;
    s32 k;
    s32 z;
    s32 d;
    u8 *prev;
    POLY_GT3 *p;
    SVECTOR *v;

    prev = NULL;
    n = *(s16 *)((u8 *)arg + 0xA);
    fogz = D_800CDD8C;
    e = (ShTex *)(*(u8 **)arg + *(s16 *)((u8 *)arg + 8) * 0x2C + 0x60 + *(s16 *)((u8 *)arg + 0xE) * 0x20);
    for (; n > 0; n--, e++)
    {
        gte_ldv3c(e->v);
        gte_rtpt();
        gte_stsz3c((s32 *)SCRATCHPAD_ADDR(0x10));
        if (SPAD(s32, 0x10) < 0x80)
        {
            continue;
        }
        if (e->v[0].vy >= D_800CDC30 && e->v[1].vy >= D_800CDC30 && e->v[2].vy >= D_800CDC30)
        {
            if (D_800CDC34 >= e->v[0].vy && D_800CDC34 >= e->v[1].vy && D_800CDC34 >= e->v[2].vy)
            {
                gte_nclip();
                gte_stopz((s32 *)SCRATCHPAD_ADDR(0x8));
                if (SPAD(s32, 0x08) <= 0)
                {
                    continue;
                }
                p = (POLY_GT3 *)D_800CDD98;
                setPolyGT3(p);
                D_800CDD98 += sizeof(POLY_GT3);
                gte_stsxy3_gt3(p);
                *(u32 *)&p->u0 = e->uv[0];
                *(u32 *)&p->u1 = e->uv[1];
                *(u32 *)&p->u2 = e->uv[2];
                gte_avsz3();
                gte_stotz((s32 *)SCRATCHPAD_ADDR(0x4));
                SH_OTZ(p, e, z);
                SPAD(s32, 0x1C) = SPAD(s32, 0x04) * 4 - fogz;
                if (SPAD(s32, 0x1C) < -0x6C0)
                {
                    *(u32 *)&p->r0 = *(u32 *)&e->c[0];
                    *(u32 *)&p->r1 = *(u32 *)&e->c[1];
                    *(u32 *)&p->r2 = *(u32 *)&e->c[2];
                    addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
                    continue;
                }
                addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
                SHT_FOG(p, &e->c[0], &e->c[1], &e->c[2], e->c[0].cd, d);
                continue;
            }
            if (e->v[0].vy > D_800CDC34 + 0x6C0)
            {
                continue;
            }
            side = 1;
            mask = 0;
            cnt = 0;
            if (e->v[0].vy < D_800CDC34)
            {
                mask = 1;
                cnt = 1;
            }
            if (e->v[1].vy < D_800CDC34)
            {
                mask += 2;
                cnt++;
            }
            if (e->v[2].vy < D_800CDC34)
            {
                mask += 4;
                cnt++;
            }
        }
        else
        {
            if (e->v[0].vy < D_800CDC30 - 0x6C0)
            {
                continue;
            }
            side = 0;
            mask = 0;
            cnt = 0;
            if (D_800CDC30 < e->v[0].vy)
            {
                mask = 1;
                cnt = 1;
            }
            if (D_800CDC30 < e->v[1].vy)
            {
                mask += 2;
                cnt++;
            }
            if (D_800CDC30 < e->v[2].vy)
            {
                mask += 4;
                cnt++;
            }
        }
        if (side < 0 || cnt == 0)
        {
            continue;
        }
        tri[0] = e->v[0];
        tri[1] = e->v[1];
        tri[2] = e->v[2];
        if (cnt == 1)
        {
            k = mask >> 1;
            px = tri[k].vx;
            py = tri[k].vy;
            pz = tri[k].vz;
            for (i = 0; i < 3; i++)
            {
                if (i == k)
                {
                    continue;
                }
                v = &tri[i];
                if (side == 1)
                {
                    t[i] = ((v->vy - D_800CDC34) << 12) / ((v->vy - py) | 1);
                }
                else
                {
                    t[i] = ((D_800CDC30 - v->vy) << 12) / ((py - v->vy) | 1);
                }
                v->vx -= (v->vx - px) * t[i] / 4096;
                v->vz -= (v->vz - pz) * t[i] / 4096;
                v->vy = (&D_800CDC30)[side];
            }
            gte_ldv0(&tri[0]);
            gte_rtv0tr();
            gte_stsv(&tri[0]);
            gte_ldv0(&tri[1]);
            gte_rtv0tr();
            gte_stsv(&tri[1]);
            gte_ldv0(&tri[2]);
            gte_rtv0tr();
            gte_stsv(&tri[2]);
            gte_ldv3c(tri);
            PushMatrix();
            SetRotMatrix(&D_800C14AC);
            SetTransMatrix(&D_800C14AC);
            gte_rtpt();
            gte_nclip();
            gte_stopz((s32 *)SCRATCHPAD_ADDR(0x8));
            if (SPAD(s32, 0x08) > 0)
            {
                p = (POLY_GT3 *)D_800CDD98;
                setPolyGT3(p);
                D_800CDD98 += sizeof(POLY_GT3);
                gte_stsxy3_gt3(p);
                pc = &p->r0;
                *(u32 *)&p->r0 = *(u32 *)&e->c[0];
                *(u32 *)&p->r1 = *(u32 *)&e->c[1];
                *(u32 *)&p->r2 = *(u32 *)&e->c[2];
                *(u32 *)&p->u0 = e->uv[0];
                *(u32 *)&p->u1 = e->uv[1];
                *(u32 *)&p->u2 = e->uv[2];
                for (i = 0; i < 3; i++)
                {
                    if (i == k)
                    {
                        continue;
                    }
                    SHT_LERP(pc, i, k, t[i]);
                }
                gte_avsz3();
                gte_stotz((s32 *)SCRATCHPAD_ADDR(0x4));
                SH_OTZ(p, e, z);
                addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
                SHT_FOG(p, &p->r0, &p->r1, &p->r2, e->c[0].cd, d);
            }
            PopMatrix();
            continue;
        }
        *(u32 *)&loc.r0 = *(u32 *)&e->c[0];
        *(u32 *)&loc.r1 = *(u32 *)&e->c[1];
        *(u32 *)&loc.r2 = *(u32 *)&e->c[2];
        *(u32 *)&loc.u0 = e->uv[0];
        *(u32 *)&loc.u1 = e->uv[1];
        *(u32 *)&loc.u2 = e->uv[2];
        if (!(mask & 1))
        {
            idx[0] = 0;
            idx[1] = 1;
            idx[2] = 2;
        }
        if (!(mask & 2))
        {
            idx[0] = 1;
            idx[1] = 0;
            idx[2] = 2;
        }
        if (!(mask & 4))
        {
            idx[0] = 2;
            idx[1] = 1;
            idx[2] = 0;
        }
        px = tri[idx[0]].vx;
        py = tri[idx[0]].vy;
        pz = tri[idx[0]].vz;
        for (i = 1; i < 3; i++)
        {
            p = (POLY_GT3 *)D_800CDD98;
            setPolyGT3(p);
            D_800CDD98 += sizeof(POLY_GT3);
            *(u32 *)&p->r0 = *(u32 *)&loc.r0;
            *(u32 *)&p->r1 = *(u32 *)&loc.r1;
            *(u32 *)&p->r2 = *(u32 *)&loc.r2;
            *(u32 *)&p->u0 = *(u32 *)&loc.u0;
            *(u32 *)&p->u1 = *(u32 *)&loc.u1;
            *(u32 *)&p->u2 = *(u32 *)&loc.u2;
            pc = &p->r0;
            if (i == 2)
            {
                tri[idx[1]].vx = tri[idx[0]].vx;
                tri[idx[1]].vy = tri[idx[0]].vy;
                tri[idx[1]].vz = tri[idx[0]].vz;
                *(u32 *)(pc + idx[1] * 12) = *(u32 *)(prev + idx[0] * 12);
                *(u16 *)(pc + idx[1] * 12 + 8) = *(u16 *)(prev + idx[0] * 12 + 8);
            }
            if (side == 1)
            {
                t[0] = ((py - D_800CDC34) << 12) / ((py - tri[idx[i]].vy) | 1);
            }
            else
            {
                t[0] = ((D_800CDC30 - py) << 12) / ((tri[idx[i]].vy - py) | 1);
            }
            tri[idx[0]].vx = px + (tri[idx[i]].vx - px) * t[0] / 4096;
            tri[idx[0]].vz = pz + (tri[idx[i]].vz - pz) * t[0] / 4096;
            tri[idx[0]].vy = (&D_800CDC30)[side];
            gte_ldv0(&tri[0]);
            gte_rtv0tr();
            gte_stsv(&out[0]);
            gte_ldv0(&tri[1]);
            gte_rtv0tr();
            gte_stsv(&out[1]);
            gte_ldv0(&tri[2]);
            gte_rtv0tr();
            gte_stsv(&out[2]);
            PushMatrix();
            SetRotMatrix(&D_800C14AC);
            SetTransMatrix(&D_800C14AC);
            gte_ldv3c(out);
            gte_rtpt();
            SHT_LERP(pc, idx[0], idx[i], t[0]);
            if (i == 1)
            {
                gte_nclip();
                gte_stopz((s32 *)SCRATCHPAD_ADDR(0x8));
                if (SPAD(s32, 0x08) <= 0)
                {
                    PopMatrix();
                    break;
                }
                prev = pc;
            }
            gte_stsxy3_gt3(p);
            gte_avsz3();
            gte_stotz((s32 *)SCRATCHPAD_ADDR(0x4));
            SH_OTZ(p, e, z);
            p->code = e->c[0].cd;
            addPrim(OT_SLOT(z << 1) + (s32)D_800CDCC4, p);
            SHT_FOG(p, &p->r0, &p->r1, &p->r2, e->c[0].cd, d);
            PopMatrix();
        }
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/drawblf", func_8006DEA8);
#endif

/* Initialised data (.data) of this file. */
MATRIX D_800C14AC = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
s32 D_800C14CC[18] = {20, 28, 32, 40, 24, 36, 40, 52, 32, 40, 40, 52, 32, 40, 40, 52, 40, 40};
