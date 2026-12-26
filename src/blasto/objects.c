/*
 * objects.c: object pools, object lists and their script commands.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "objects.h"

const Tbl16 D_80034AB4 = {
    {0x00, 0x01, 0x01, 0x02, 0x01, 0x02, 0x02, 0x03, 0x01, 0x02, 0x02, 0x03, 0x02, 0x03, 0x03, 0x04}};

u32 *D_800CDA60;

Link *D_800CCC90;

Pool *D_800CCC84;

Pool *D_800CCC80;

u8 *D_800CDC64;

void func_8003B92C(void)
{
    Owner *o = D_800CDC9C;

    *(s32 *)((u8 *)o + 0x488) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x144) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x148) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x14C) = 0;
    *(s32 *)((u8 *)o->unk54 + 0x150) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x124) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x126) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x128) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x12A) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x12C) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x12E) = 0;
    *(s16 *)((u8 *)o->unk54 + 0x130) = 0;
    D_800CDE78 = 0x14;
    *(s16 *)((u8 *)o->unk54 + 0x132) = 0;
}

void func_8003B9D4(s32 force)
{
    Level *l;
    Model *m;
    Entry *e;
    Part *p;
    Piece *pc;
    HList *hl;
    HNode *node;
    HNode *old;
    HUser *u;
    HItem *it;
    Cell *c;
    u8 *cell;
    s32 used;
    s32 total;
    s32 lim;
    s32 moved;
    s32 i;
    s32 x;
    s32 z;
    s32 x0;
    s32 z0;
    s32 step;
    s32 zc;
    s32 xc;
    u8 *before;
    u8 *after;
    u8 *prev;
    s32 delta;
    void *a1;
    void *a2;
    void *a3;

    if (D_800CDC9C->frame < 20 || func_80052BB8() != 0)
    {
        return;
    }
    if (D_800CCE34 != NULL && (func_80052C6C() != 0 || D_800CCE34->busy != 0 || D_800CCE34->mode != 2))
    {
        return;
    }
    used = func_8009B56C();
    total = func_8009B540();
    lim = 250000;
    if (D_800CDC6C == NULL || (D_800CDC6C->next == NULL && D_800CDC6C->unk12C == 0))
    {
        if (D_800CDC6C != NULL)
        {
            lim = 350000;
        }
    }
    if (used > lim)
    {
        return;
    }
    if (used > 120000 && used > total - (total >> 3))
    {
        return;
    }
    if (used < 120000 && used + 0x1000 < total)
    {
        force = 1;
    }
    do
    {
        moved = 0;
        for (l = D_800CDC6C; l != NULL; l = l->next)
        {
            if (l->state == 1)
            {
                moved |= func_8009C24C(&l->h50, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h40, NULL, 0, NULL);
                moved |= func_8009C24C(&l->grid, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h44, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h54, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h4C, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h2C, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h38, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h60, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h5C, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h34, NULL, 0, NULL);
                moved |= func_8009C24C(&l->h3C, NULL, 0, NULL);
                moved |= func_8009C24C(&l->cells, NULL, 0, NULL);
            }
        }
        for (m = (Model *)D_800CCC74, i = 0; m != NULL; m = m->next, i++)
        {
            if (force != 0 || (i & 7) == (D_800CDC9C->frame & 7))
            {
                moved |= func_8009C24C(&m->h54, NULL, 0, NULL);
                prev = m->data;
                if (func_8009C24C(&m->data, NULL, 0, NULL) == 1)
                {
                    moved |= 1;
                    after = m->data;
                    m->anim = after + *(s32 *)(after + 0x70);
                    delta = after - prev;
                    for (e = D_800CDC9C->list; e != NULL; e = e->next)
                    {
                        if (e->model == m)
                        {
                            for (p = e->parts; p != NULL; p = p->next)
                            {
                                for (pc = p->pieces; pc != NULL; pc = pc->next)
                                {
                                    pc->ptr += delta;
                                }
                            }
                        }
                    }
                }
                moved |= func_8009C24C(&m->h60, NULL, 0, NULL);
            }
        }
        for (e = D_800CDC9C->list; e != NULL; e = e->next)
        {
            moved |= func_8009C24C(&e->h74, NULL, 0, NULL);
            moved |= func_8009C24C(&e->h70, NULL, 0, NULL);
            moved |= func_8009C24C(&e->h78, NULL, 0, NULL);
        }
        for (hl = D_800CCFE4, i = 0; hl != NULL; hl = hl->next, i++)
        {
            if (force != 0 || (i & 7) == (D_800CDC9C->frame & 7))
            {
                for (node = hl->first; node != NULL; node = node->next)
                {
                    if (!(node->flags & 2))
                    {
                        moved |= func_8009C24C(&node->h1C, NULL, 0, NULL);
                        moved |= func_8009C24C(&node->h20, NULL, 0, NULL);
                        old = node;
                        a1 = NULL;
                        if (node->next != NULL)
                        {
                            a1 = &node->next->pprev;
                        }
                        a2 = node->pprev;
                        if (a2 == NULL)
                        {
                            a2 = &node->list->first;
                        }
                        a3 = NULL;
                        if (node->list->last == node)
                        {
                            a3 = &node->list->last;
                        }
                        if (func_8009C24C(&node, a1, a2, a3) == 1)
                        {
                            moved |= 1;
                            for (u = D_800CCFF0; u != NULL; u = u->next)
                            {
                                if (u->node == old)
                                {
                                    u->node = node;
                                }
                            }
                            for (u = D_800CDDB0; u != NULL; u = u->next)
                            {
                                if (u->node == old)
                                {
                                    u->node = node;
                                }
                            }
                        }
                    }
                }
            }
        }
        for (l = D_800CDC6C; l != NULL; l = l->next)
        {
            step = 8;
            if (force != 0)
            {
                step = 1;
            }
            if (l->state == 1)
            {
                x0 = (D_800CDC9C->unk54->pos.vx + l->x - l->grid->x0) / l->grid->cw - 5;
                zc = (D_800CDC9C->unk54->pos.vz + l->z - l->grid->z0) / l->grid->ch;
                D_800CDF30.vx = x0;
                z0 = zc - 5;
                D_800CDF30.vz = z0;
                for (z = z0 + (D_800CDC9C->frame & (step - 1)); z < z0 + 10; z += step)
                {
                    if (z >= l->grid->h)
                    {
                        break;
                    }
                    if (z < 0)
                    {
                        continue;
                    }
                    cell = l->cells + z * l->grid->w * 4 + x0 * 4;
                    for (x = x0; x < x0 + 10; x++, cell += 4)
                    {
                        if (x >= l->grid->w)
                        {
                            break;
                        }
                        if (x >= 0 && cell[3] == 4)
                        {
                            c = func_8006CA64(x, z, l);
                            if (c != NULL && (c->x == x || c->z == z))
                            {
                                before = c->data;
                                if (func_8009C24C(c, NULL, 0, NULL) == 1)
                                {
                                    CellRef *r;

                                    moved |= 1;
                                    for (r = c->refs; r != NULL; r = r->next)
                                    {
                                        if (r->ptr != 0)
                                        {
                                            r->ptr = r->ptr + (s32)c->data - (s32)before;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (force != 0 || !(D_800CDC9C->frame & 0x3F))
        {
            for (it = D_800CCFE8; it != NULL; it = it->next)
            {
                moved |= func_8009C24C(&it, it->pprev != NULL ? it->pprev : &D_800CCFE8,
                                       it->next != NULL ? &it->next->pprev : NULL, NULL);
            }
        }
    } while (force != 0 && moved != 0 && func_8009B540() - func_8009B56C() >= 0x1000 && func_8009B56C() <= 120000);
}

s32 func_8003C388(void)
{
    func_8003C3A8(1);
    return 2;
}

void func_8003C3A8(s32 flag)
{
    u8 *n;
    u8 *next;
    u8 *e;
    u8 *r;

    for (n = D_800CCC74; n != NULL; n = next)
    {
        next = *(u8 **)(n + 0x14);
        if (*(s16 *)(n + 0x38) != 0)
        {
            continue;
        }
        if (*(s32 *)(n + 0x48) < *(s32 *)((u8 *)D_800CDC9C + 0x170) - (flag ? 0x5A : 0x1C2) ||
            (*(s32 *)(n + 0x58) != 0 && (r = func_80057800(n + 0x1C)) != NULL && *(s32 *)(r + 0x84) == 2))
        {
            e = func_80054A9C(n + 0x1C);
            if (e[0xA] == 0)
            {
                if (*(s32 *)(n + 0x54) != 0)
                {
                    func_8004DE64(n);
                    func_8005504C(n);
                    e[9] = 0;
                }
                else if (*(s32 *)(n + 0x58) != 0)
                {
                    func_80085534(n, func_80057800(n + 0x1C));
                    func_80054F94(n);
                    e[9] = 0;
                }
            }
        }
    }
}

s32 func_8003C4EC(u32 *p, ScriptHdr *out)
{
    u32 f;
    s32 n;

    if (*p++ != 0x10)
    {
        return -1;
    }
    f = *p;
    out->flags = f;
    p++;
    if (f & 8)
    {
        n = *p >> 2;
        out->a = p + 1;
        out->b = p + 3;
        p += n;
    }
    else
    {
        n = 0;
        out->a = 0;
        out->b = 0;
    }
    f = (*p >> 2) + 2;
    out->c = p + 1;
    out->d = p + 3;
    return n + f;
}

s32 func_8003C574(u32 *arg)
{
    D_800CDA60 = arg;
    return 0;
}

u32 *func_8003C580(u32 *arg)
{
    s32 r = func_8003C4EC(D_800CDA60, (ScriptHdr *)arg);

    if (r == -1)
    {
        return NULL;
    }
    D_800CDA60 += r;
    return arg;
}

void func_8003C5DC(u8 *p, s32 a, s32 b)
{
    s32 v;

    p[3] = 2;
    if (a)
    {
        v = 0xE6000002;
    }
    else
    {
        v = 0xE6000000;
    }
    if (b)
    {
        v |= 1;
    }
    *(s32 *)(p + 4) = v;
    *(s32 *)(p + 8) = 0;
}

void func_8003C608(void)
{
    u32 *a;
    u32 *b;
    u32 *ot;
    s32 i;

    func_8003C5DC(D_800CDFB8 + D_800CDC18 * 12, 0, 1);
    func_8003C5DC(D_800CDFD0 + D_800CDC18 * 12, 0, 0);
    i = D_800CDC18;
    ot = D_800CDCC4;
    a = (u32 *)(D_800CDFB8 + i * 12);
    b = (u32 *)(D_800CDFD0 + i * 12);
    a[0] = (a[0] & 0xFF000000) | (ot[0x1FFC / 4] & 0xFFFFFF);
    ot[0x1FFC / 4] = (ot[0x1FFC / 4] & 0xFF000000) | OTLINK(a);
    b[0] = (b[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
    ot[1] = (ot[1] & 0xFF000000) | OTLINK(b);
}

/* Converts a (level, column, bit) triple into the VRAM x/y of its tile. */
void func_8003C710(s32 level, s32 col, s32 bit, s32 *x, s32 *y)
{
    s32 v = ((col << 2) | D_800BFD88[bit]) << ((3 - level) * 2);
    s32 px = (((v >> 6) & 3) << 7) + 0x200;

    *x = px + (((v >> 4) & 1) << 6) + (((v >> 2) & 1) << 5) + ((v & 1) << 4);
    *y = (((v >> 8) & 1) << 8) + (((v >> 5) & 1) << 7) + (((v >> 3) & 1) << 6) + (((v >> 1) & 1) << 5);
}

Pool *func_8003C79C(s32 size, s32 count)
{
    Pool *pool;
    s32 i;
    s32 off;
    u8 buf[4];

    if (size & 3)
    {
        func_8009B3A0();
    }
    pool = func_8009BD2C(0x10, 0, 1);
    pool->count = count;
    pool->size = size;
    pool->free = NULL;
    pool->mem = func_8009BD2C(count * size, 0, 1);
    i = 0;
    if (count > 0)
    {
        off = 0;
        do
        {
            func_8003C8CC(pool, (PoolItem *)(pool->mem + off));
            i++;
            off += size;
        } while (i < count);
    }
    return pool;
}

/* Takes an item from the pool's free list (cleared), or allocates one.
 * The allocating path has no return: the original relies on $v0 still
 * holding func_8009BDC0's result. */
void *func_8003C85C(Pool *pool)
{
    PoolItem *item;

    if (pool->free == NULL)
    {
        item = (PoolItem *)func_8009BDC0(pool->size, 1);
#ifdef PLATFORM_PC
        return item;
#endif
    }
    else
    {
        item = pool->free;
        if ((pool->free = item->next) != NULL)
        {
            pool->free->prev = NULL;
        }
        func_800A67A4(item, 0, pool->size);
        return item;
    }
}

void func_8003C8CC(Pool *pool, PoolItem *item)
{
    PoolItem *free;

    if (pool == NULL)
    {
        func_8009B3A0();
    }
    if ((u32)item >= (u32)pool->mem && (u32)item < (u32)pool->mem + pool->size * pool->count)
    {
        free = pool->free;
        item->next = free;
        if (free != NULL)
        {
            free->prev = item;
        }
        item->prev = NULL;
        pool->free = item;
    }
    else
    {
        func_8009BD9C(item);
    }
}

void func_8003C968(Pool *pool)
{
    PoolItem **head;
    PoolItem *item;
    PoolItem *next;

    head = &pool->free;
    item = *head;
    if (item != NULL)
    {
        do
        {
            next = item->next;
            if ((u32)item < (u32)pool->mem || (u32)pool->mem + pool->size * pool->count < (u32)item)
            {
                func_8009BD9C(item);
            }
            item = next;
        } while (item != NULL);
    }
    *head = NULL;
    func_8009BD9C(pool->mem);
    pool->mem = NULL;
    pool->count = 0;
}

void func_8003CA10(void *hp, void *np)
{
    Link **h = hp;
    Link *n = np;

    if (h != NULL && *h != NULL && n != NULL)
    {
        if (n->aNext != NULL)
        {
            n->aNext->aPrev = n->aPrev;
        }
        if (n->aPrev != NULL)
        {
            n->aPrev->aNext = n->aNext;
        }
        else
        {
            *h = n->aNext;
        }
        if (n->next != NULL)
        {
            n->next->prev = n->prev;
        }
        if (n->prev != NULL)
        {
            n->prev->next = n->next;
        }
        else
        {
            D_800CCC90 = n->next;
        }
        func_80075468(n->f18, n->f1C);
        func_8003C8CC(D_800CCC84, (PoolItem *)n);
    }
}

void func_8003CAF4(s32 **a)
{
    s32 *n;
    s32 *next;

    if (a != NULL && (n = *a) != NULL)
    {
        do
        {
            next = (s32 *)*n;
            func_8003CA10(a, n);
            n = next;
        } while (n != NULL);
        *a = NULL;
    }
}

Link *func_8003CB50(Link **head, s32 a, s32 b, s32 id)
{
    Link *n;
    Link *old;
    s32 r;

    n = (Link *)func_8003EDE4((s32 *)*head, id);
    if (n != NULL)
    {
        return n;
    }
    func_80077EA4(0xFFFF, a, b, 0);
    r = (s16)func_80073464(a, (s16)b, -2, -2);
    if (r == -1)
    {
        return NULL;
    }
    n = func_8003C85C(D_800CCC84);
    old = *head;
    n->aNext = old;
    if (old != NULL)
    {
        old->aPrev = n;
    }
    *head = n;
    n->next = D_800CCC90;
    if (D_800CCC90 != NULL)
    {
        D_800CCC90->prev = n;
    }
    D_800CCC90 = n;
    n->f18 = a;
    *(s32 *)&n->f1C = r;
    n->f24 = -1;
    n->f20 = id;
    return n;
}

void func_8003CC3C(void)
{
    Link *l;

    for (l = D_800CCC90; l != NULL; l = l->next)
    {
        l->flags |= 1;
        func_800744B0(l->f18, l->f1C, 0, 0, 2);
    }
}

s32 func_8003CCA4(void)
{
    func_8003CC3C();
    return 2;
}

void func_8003CCC4(void)
{
    Link *l;

    for (l = D_800CCC90; l != NULL; l = l->next)
    {
        l->flags &= ~1;
    }
}

s32 func_8003CD00(void)
{
    func_8003CCC4();
    return 2;
}

s32 func_8003CD20(void)
{
    s32 *n =
        (s32 *)func_8003CB50((Link **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24), *(s32 *)SCRATCHPAD_ADDR(0x40));

    if (n != NULL)
    {
        script->result = n[7];
    }
    else
    {
        script->result = -1;
    }
    return 2;
}

s32 func_8003CD78(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8));

    if (n != NULL)
    {
        n[8] = *(s32 *)SCRATCHPAD_ADDR(0x24);
    }
    return 2;
}

s32 func_8003CDC4(void)
{
    func_8003CAF4((s32 **)(D_800CDC64 + 0x450));
    return 2;
}

s32 func_8003CDE8(void)
{
    func_8003CA10(D_800CDC64 + 0x450, func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8)));
    return 2;
}

s32 func_8003CE28(void)
{
    s32 *n =
        (s32 *)func_8003CB50((Link **)(D_800CDC64 + 0x48), *(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24), *(s32 *)SCRATCHPAD_ADDR(0x40));

    if (n != NULL)
    {
        script->result = n[7];
    }
    else
    {
        script->result = -1;
    }
    return 2;
}

s32 func_8003CE80(void)
{
    func_8003CA10(D_800CDC64 + 0x450, func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)SCRATCHPAD_ADDR(0x8)));
    return 2;
}

s32 func_8003CEC0(void)
{
    u8 *a = D_800CDC64 - 0x10;

    if (a != (u8 *)D_800CDC9C->unk54)
    {
        func_80078204(a, *(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    }
    else
    {
        func_80073464(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s16 *)SCRATCHPAD_ADDR(0x24), -1, -2);
    }
    return 2;
}

s32 func_8003CF2C(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8));
    s32 r = 0;

    if (n != NULL)
    {
        r = n[7];
    }
    script->result = r;
    return 2;
}

s32 func_8003CF70(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)SCRATCHPAD_ADDR(0x8));
    s32 r = 0;

    if (n != NULL)
    {
        r = n[7];
    }
    script->result = r;
    return 2;
}

s32 func_8003CFB4(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8));

    if (n != NULL)
    {
        script->result = n[11];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

s32 func_8003CFFC(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8));

    if (n != NULL)
    {
        script->result = n[10];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

s32 func_8003D044(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8));

    if (n != NULL)
    {
        n[11] = *(s32 *)SCRATCHPAD_ADDR(0x24);
    }
    return 2;
}

s32 func_8003D090(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x450), *(s32 *)SCRATCHPAD_ADDR(0x8));

    if (n != NULL)
    {
        n[10] = *(s32 *)SCRATCHPAD_ADDR(0x24);
    }
    return 2;
}

s32 func_8003D0DC(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)SCRATCHPAD_ADDR(0x8));

    if (n != NULL)
    {
        script->result = n[11];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

s32 func_8003D124(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), *(s32 *)SCRATCHPAD_ADDR(0x8));

    if (n != NULL)
    {
        script->result = n[10];
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

extern s16 func_800752C4();

s32 func_8003D16C(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), SCRIPT_ARG(0));

    if (n != NULL)
    {
        n[11] = SCRIPT_ARG(1);
        func_8007514C(n[6], *(s16 *)&n[7], (s16)(func_800752C4(n[6], *(s16 *)&n[7], -1) + SCRIPT_ARG(1)), 5, 2);
    }
    return 2;
}

extern void func_800744B0();

s32 func_8003D1FC(void)
{
    s32 *n = func_8003EDE4(*(s32 **)(D_800CDC64 + 0x48), SCRIPT_ARG(0));
    s32 r;

    if (n != NULL)
    {
        n[10] = SCRIPT_ARG(1);
        r = func_80074638(n[6], *(s16 *)&n[7], -1);
        func_800744B0(n[6], *(s16 *)&n[7], (s16)(r + SCRIPT_ARG(1) * r / 100), 0, 2);
    }
    return 2;
}

void func_8003D2B8(PoolItem *n, Pool *pool)
{
    PoolItem *next;

    if (n != NULL)
    {
        do
        {
            next = *(PoolItem **)((u8 *)n + 8);
            if (n != NULL)
            {
                func_8003E638(func_8003E0F8((char *)n));
            }
            func_8003C8CC(pool, n);
            n = next;
        } while (n != NULL);
    }
}

s32 func_8003D328(u8 *a, char *name)
{
    s32 *item;

    if (name != NULL)
    {
        if (func_8003E738(name) == NULL)
        {
            return 0;
        }
        item = func_8003C85C(D_800CCC80);
        if (item != NULL)
        {
            strncpy((char *)item, name, 8);
            item[2] = *(s32 *)(a + 0x45C);
            *(s32 **)(a + 0x45C) = item;
            return 1;
        }
        func_8003E638(func_8003E0F8(name));
    }
    return 0;
}

s32 func_8003D3C0(void)
{
    script->result = func_8003D328(D_800CDC64 - 0x10, (char *)SCRATCHPAD_ADDR(0xC));
    return 2;
}

void func_8003D3F0(void)
{
    Tbl16 tbl = D_80034AB4;
    volatile s32 n;
    s32 i;
    s32 j;

    func_8009B3A0();
    i = 0;
    n = 2;
    do
    {
        for (j = 0; j < n; j++)
        {
        }
        func_8009B3A0();
        n = n * 4;
        i++;
    } while (i < 4);
    func_8009B3A0();
}

void func_8003D4BC(void)
{
}

void func_8003D4C4(void)
{
}

extern u8 *D_801F43C8[];
void *D_800CCCB4;

void func_8003D4CC(xa, ya, mask) s32 xa;
s32 ya;
u8 mask;
{
    s16 x = xa;
    s16 y = ya;
    s32 a;
    s32 b;
    RECT rect;

    D_801F43C8[x][y] = D_801F43C8[x][y] & ~mask;
    D_801F43C8[x][y] = D_801F43C8[x][y] & ~(mask << 4);
    if (*(s16 *)((u8 *)D_800CDC9C + 0x132) != 0)
    {
        D_800CCCB4 = (void *)func_8009BDC0(0x4000, 1);
        func_8003C710(x, y, mask & 0xFF, &a, &b);
        rect.w = D_800CCCAC[x] >> 1;
        rect.h = D_800CCCAC[x];
        rect.x = a;
        rect.y = b;
        LoadImage(&rect, D_800CCCB4);
    }
    if (D_801F43C8[x][y] == 0)
    {
        D_801F43C8[x][y] = 0xF;
        if (x > 0)
        {
            func_8003D4CC((s16)(xa - 1), y >> 2, (1 << (ya & 3)) & 0xFF);
        }
    }
}
