/*
 * levgrid.c: level loading and the level grid.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "levgrid.h"
#include <inline_c.h>

const char D_80034E14[] = "Too many object typenames and strats %d\n";
const char D_80034E40[] = "Reference to object type out of array bounds";
const char D_80034E70[] = "levgrid.c";
const char D_80034E7C[] = "LEVEL1\\BLO\\%s.BLO";
const char D_80034E90[] = "numobjfiles more than %d adding %s type %d!\n";
const char D_80034EC0[] = "InitLevel";
const char D_80034ECC[] = "LEVEL1\\PRELOAD\\%s.BOF";
const char D_80034EE4[] = "LEVEL1\\PRELOAD\\%s.BLO";
const char D_80034EFC[] = "DESRTANT";
const LinkPath D_80034F08 = {"level1\\LevelLnk\\levels.lk"};
const VECTOR D_80034F24 = {0, 0, 0, 0};

s32 D_800CCF60;

s32 D_800CDE98;

s32 D_800CDD48;

s32 D_800CDC98;

s32 D_800CDC38;

s32 D_800CCFA0;

s32 D_800CDCEC;

u8 D_800CCE90;

s32 D_800CDD88;

s32 D_800CCF0C;

char *D_800CDA98;

s32 D_800CCE8C;

s32 D_800CDD30;

s32 D_800CDE00;

s16 func_800535FC(char *name)
{
    s32 i;
    char buf[0x40];

    i = func_80053700(name);
    if (i >= 0)
    {
        D_801FC458[i].count++;
        return i;
    }
    for (i = 0; i < 0xA0; i++)
    {
        if (D_801FC458[i].count == 0)
        {
            strncpy(D_801FC458[i].name, name, 8);
            D_801FC458[i].count++;
            return i;
        }
    }
    sprintf(buf, (char *)D_80034E14, 0xA0);
    func_8009BEA4(buf);
    return -1;
}

s32 func_80053700(char *name)
{
    s32 i;

    for (i = 0; i < 0xA0; i++)
    {
        if (D_801FC458[i].count != 0 && D_801FC458[i].count < 0xFF)
        {
            if (strncmp(D_801FC458[i].name, name, 8) == 0)
            {
                return i;
            }
        }
    }
    return -1;
}

void func_800537A0(u8 id)
{
    if (id >= 0xA0)
    {
        func_8009BEA4((char *)D_80034E40);
    }
    if (D_801FC458[id].count == 0)
    {
        D_801FC458[id].name[0] = D_800CCE90;
    }
    D_801FC458[id].count--;
}

void func_8005382C(void)
{
}

void func_80053834(Handle *h, List *list)
{
    s32 *p;

    if (h != 0)
    {
        func_800537A0(h->sym);
        func_800537A0(h->sym2);
        if (h->prev != 0)
        {
            h->prev->next = h->next;
        }
        if (h->next != 0)
        {
            h->next->prev = h->prev;
        }
        if (h == list->head)
        {
            list->head = h->prev;
            if (list->head != 0)
            {
                list->head->next = 0;
            }
        }
        list->count--;
        p = h->unk10;
        h->bits[0] = 0;
        h->bits[1] = 0;
        h->bits[2] = 0;
        h->bits[3] = 0;
        h->bits[4] = 0;
        if (p != 0)
        {
            func_8009BD9C(p);
        }
        h->unk10 = 0;
        func_8009BD9C(h);
    }
}

void func_8005391C(Tree *a, Tree *b)
{
    Tree *t;

    if (a != 0)
    {
        t = a->unk50;
        if (t != 0)
        {
            t->unk18->unk50 = 0;
            if (a->unk470 == 0)
            {
                func_8003FBF8(a, 0);
            }
            func_80053834((Handle *)t, (List *)b->unk3C);
        }
    }
}

void func_8005398C(void)
{
    D_800CDC4C = -1;
    func_8005382C();
}

void func_800539B8(Actor *a)
{
    Handle *h;

    if (a != 0)
    {
        h = a->unk50;
        if (h != 0)
        {
            if (h->unk14 == 0x7FFFFFFF && strncmp(D_801FC458[h->sym].name, D_800CCE94, 4) != 0 &&
                strncmp(D_801FC458[h->sym].name, D_800CCE9C, 4) != 0)
            {
                func_80057FB4(h);
            }
            if (h->unk1E == 0)
            {
                D_800CCE8C--;
            }
            h->unk18 = 0;
            h->unk1F--;
        }
    }
}

void func_80053A90(void)
{
}

void func_80053A98(void)
{
}

void func_80053AA0(u8 *buf, LoadCmd *cmd, LoadState *st)
{
    u8 *e;
    s32 off = cmd->offset;
    LoadCmd *c;
    u8 *r;

    c = cmd;
    if (cmd->obj == NULL)
    {
        if (st->state == 0)
        {
            func_8009BD9C(buf);
            func_8003C8CC(D_800CCE08, c);
            D_800CCE0C--;
        }
        return;
    }
    e = c->obj;
    if (buf == NULL)
    {
        e[9] = 3;
        return;
    }
    r = (u8 *)func_8003DEC4(e);
    if (r != NULL)
    {
        *(s32 *)(r + 0x48) = *(s32 *)((u8 *)D_800CDC9C + 0x170);
        func_8009BD9C(buf);
        e[9] = 2;
        func_8003C8CC(D_800CCE08, cmd);
        return;
    }
    if (e[8] == 0)
    {
        func_8004DF88(buf + off, e);
    }
    else
    {
        func_80085774(buf + off, e);
    }
    e[9] = 2;
    st->state = 2;
    c->obj = NULL;
    D_800CCE0C++;
}
void func_80053BF0(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80053AA0, a, (s32)b);
}

void func_80053C3C(u8 *a, s32 *b, s32 *c)
{
    u8 *ent;
    s32 sub;
    s32 off;
    s32 *s1;
    Named *e;
    s32 *v;

    if (b == NULL)
    {
        if (c[3] == 0)
        {
            ((void (*)())func_8009BD9C)(REG_ARG(a));
            D_800CCE0C--;
        }
        return;
    }
    sub = b[1];
    off = b[5];
    s1 = (s32 *)b[0];
    if (func_8003B5DC(sub) == 0)
    {
        if (a != NULL)
        {
            func_8009BD9C(a);
        }
        return;
    }
    e = func_80054A9C((char *)&D_801FC458[*(u8 *)((u8 *)s1 + 8)]);
    if (e != NULL)
    {
        ((u8 *)e)[9] = 2;
        v = (s32 *)func_8003DEC4(&D_801FC458[*(u8 *)((u8 *)s1 + 8)]);
        if (v != NULL)
        {
            v[0x12] = D_800CDC9C->unk170;
            func_8009BD9C(a);
            func_8003C8CC(D_800CCE08, b);
            if (strncmp((char *)&D_801FC458[*(u8 *)((u8 *)s1 + 8)], D_800CCEA4, 6) != 0)
            {
                func_80053F34(s1, 1, sub);
            }
            return;
        }
    }
    if (a == NULL)
    {
        if (e != NULL)
        {
            ((u8 *)e)[9] = 3;
        }
        return;
    }
    func_80085774(a + off, &D_801FC458[*(u8 *)((u8 *)s1 + 8)]);
    if (strncmp((char *)&D_801FC458[*(u8 *)((u8 *)s1 + 8)], D_800CCEA4, 6) != 0)
    {
        func_80053F34(s1, 1, sub);
    }
    c[3] = 2;
    func_8003C8CC(D_800CCE08, b);
    c[2] = 0;
    D_800CCE0C++;
}

void func_80053E4C(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80053C3C, a, (s32)b);
}

void func_80053E98(Handle *h)
{
    s32 r;

    r = func_8007A73C(&D_801FC458[h->sym]);
    if (r >= 0)
    {
        h->unk1C = *(u16 *)&D_800C1D02[r * 0x64];
    }
    else
    {
        h->unk1C = 0x1B58;
    }
    if (func_80057D9C(h, 0x1F) != 0)
    {
        h->unk1C = func_80057D9C(h, 0x1F);
    }
}

s32 func_80053F34(h, mode, owner)
Handle *h;
s32 mode;
s32 owner;
{
    u8 *e;
    s32 *lk;

    h->unk14 = 0;
    h->unk1F++;
    if (func_8003DEC4(&D_801FC458[h->sym]) == 0)
    {
        return 0;
    }
    if (h->unk1E == 0)
    {
        func_80053E98(h);
        D_800CCE8C++;
    }
    if (strncmp(D_801FC458[h->sym2].name, D_800CCEAC, 8) != 0 && strncmp(D_801FC458[h->sym2].name, D_800CCEB4, 8) != 0)
    {
        e = func_8003F728(0, &D_801FC458[h->sym]);
        h->unk18 = (s32)e;
        ACT(0x48, s32) = owner;
        ACT(0x50, Handle *) = h;
        if (mode == 1)
        {
            func_80062D60(e, D_800CCEBC, D_800CCEC4, 0);
        }
        ACT(0x1F4, s32) = func_80057D9C(h, 0);
        ACT(0x1F8, s32) = func_80057D9C(h, 1);
        ACT(0x1FC, s32) = func_80057D9C(h, 2);
        ACT(0x100, s32) = func_80057D9C(h, 0);
        ACT(0x104, s32) = func_80057D9C(h, 1);
        ACT(0x108, s32) = func_80057D9C(h, 2);
        ACT(0x39C, s32) = func_80057D9C(h, 0x10);
        ACT(0x3A0, s32) = func_80057D9C(h, 0x11);
        ACT(0x3A4, s32) = func_80057D9C(h, 0x12);
        ACT(0x3A8, s32) = func_80057D9C(h, 0x13);
        ACT(0x3EA, s16) = func_80057D9C(h, 0x14);
        ACT(0x3EC, s16) = func_80057D9C(h, 0x15);
        ACT(0x23E, s16) = func_80057D9C(h, 3);
        ACT(0x23C, s16) = 0;
        ACT(0xA0, void *) = func_8004BE64;
        ACT(0x388, s32) = func_80057D9C(h, 4);
        ACT(0x38C, s32) = func_80057D9C(h, 5);
        ACT(0x390, s32) = func_80057D9C(h, 6);
        ACT(0xA8, s32) = func_80057D9C(h, 7);
        ACT(0xAC, s32) = func_80057D9C(h, 8);
        ACT(0xB0, s32) = func_80057D9C(h, 9);
        ACT(0xB4, s32) = func_80057D9C(h, 10);
        ACT(0x3EE, s16) = func_80057D9C(h, 11);
        ACT(0x3E8, s16) = func_80057D9C(h, 12);
        ACT(0x27C, s32) = 0xFFFFFF;
        lk = (s32 *)func_8006308C(&D_801FC458[h->sym2], D_800CCEC4);
        if (lk != 0)
        {
            if (*(s32 *)((u8 *)D_800CDC9C + 0x320) != 0)
            {
                lk = (s32 *)func_8006308C(D_800CCEC8, D_800CCEC4);
            }
            strncpy((char *)func_80062C04(e, lk[0], lk[1], 0, 0) + 0x38, (char *)(ACT(0x64, s32) + 0x1C), 8);
            return 0;
        }
        if (h->unk1E == 0)
        {
            ACT(0xA0, void *) = func_8004BE64;
            ACT(0x2B4, s32) = 0x100;
        }
        else
        {
            ACT(0xA0, s32) = 0;
            lk = (s32 *)func_8006308C(D_800CCED0, D_800CCEC4);
            if (lk != 0)
            {
                strncpy((char *)func_80062C04(e, lk[0], lk[1], 0, 0) + 0x38, (char *)(ACT(0x64, s32) + 0x1C), 8);
            }
            ACT(0x2B4, s32) = 0x100;
        }
    }
    else
    {
        h->unk18 = 0;
    }
    return 0;
}
s32 func_800542FC(s32 unused, s32 *pos)
{
    Body *pl = D_800CDC9C->unk54;
    s32 dx;
    s32 dz;
    s32 d;

    dx = pos[2] - pl->unk1F4;
    dx = abs(dx);
    dz = pos[4] - pl->unk1FC;
    dz = abs(dz);
    if (dx < 0x59D9 && dz < 0x59D9)
    {
        d = dz * dz + dx * dx;
        d >>= 24;
        if (d < 7)
        {
            return 0x1F43 - d;
        }
    }
    return 0;
}

s32 func_80054390(Handle *h, LinkLv *lv)
{
    char buf[0x80];
    Named *e;
    s32 *item;
    s32 *item2;
    s32 i;
    s32 s;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    u8 *c;
    s32 cx;
    s32 cy;
    s32 cz;
    s32 w;

    if (h == NULL)
    {
        return 0;
    }
    if (h->unk18 != 0)
    {
        return h->unk18;
    }
    e = func_80054A9C((char *)&D_801FC458[h->sym]);
    if (e == NULL)
    {
        return 0;
    }
    if (e->b9 == 3)
    {
        if (e->b8 != 1)
        {
            return 0;
        }
        for (i = 0; i < lv->src->count; i++)
        {
            if (strcmp((char *)e, lv->recs[i].name) == 0)
            {
                break;
            }
        }
        if (i >= lv->src->count)
        {
            return 0;
        }
        e->b9 = 0;
    }
    if (e->b9 == 1)
    {
        return 0;
    }
    if (e->b9 == 0)
    {
        if (D_800CCE0C != 0)
        {
            return 0;
        }
        switch (e->b8)
        {
            case 0:
                strcpy(buf, (char *)func_80052990(e, D_800CCED8));
                e->b9 = 1;
                item2 = func_8003C85C(D_800CCE08);
                item2[0] = (s32)e;
                w = func_80057D9C(h, 0x16);
                func_80052780(buf, func_80053BF0, item2, 1, D_80034E70, 0x32A, 1, 0, w);
                return 0;
            case 1:
                sprintf(buf, (char *)D_80034E7C, e);
                for (i = 0; i < lv->src->count; i++)
                {
                    if (strcmp((char *)e, lv->recs[i].name) == 0)
                    {
                        break;
                    }
                }
                if (i < lv->src->count)
                {
                    item = func_8003C85C(D_800CCE08);
                    item[0] = (s32)h;
                    item[1] = (s32)lv;
                    item[2] = func_80057D9C(h, 0);
                    item[3] = func_80057D9C(h, 1);
                    item[4] = func_80057D9C(h, 2);
                    e->b9 = 1;
                    s = lv->recs[i].unk18;
                    if (func_80057D9C(h, 0x16) != 0)
                    {
                        func_80051B88(lv->unk30, lv->recs[i].unk9C, s, func_80053E4C, 0, item, 0, 0,
                                      func_80057D9C(h, 0x16), D_80034E70, 0x346, 0, 1);
                    }
                    else
                    {
                        func_80051B88(lv->unk30, lv->recs[i].unk9C, s, func_80053E4C, 0, item, 0, 0, func_800542FC,
                                      D_80034E70, 0x34A, 0, 1);
                    }
                    return 0;
                }
                sprintf(buf, (char *)D_80034E7C, e);
                e->b9 = 1;
                item2 = func_8003C85C(D_800CCE08);
                item2[0] = (s32)e;
                w = func_80057D9C(h, 0x16);
                func_80052780(buf, func_80053BF0, item2, 1, D_80034E70, 0x35B, 1, 0, w);
                return 0;
        }
    }
    if (func_8003DEC4(&D_801FC458[h->sym]) == 0)
    {
        e->b9 = 3;
        return 0;
    }
    x = func_80057D9C(h, 0);
    y = func_80057D9C(h, 1);
    z = func_80057D9C(h, 2);
    c = *(u8 **)((u8 *)D_800CDC9C + 0x54);
    cx = *(s32 *)(c + 0x1F4);
    dx = x - cx;
    if (dx < 0)
    {
        dx = cx - x;
    }
    cy = *(s32 *)(c + 0x1F8);
    dy = y - cy;
    if (dy < 0)
    {
        dy = cy - y;
    }
    cz = *(s32 *)(c + 0x1FC);
    dz = z - cz;
    if (dz < 0)
    {
        dz = cz - z;
    }
    if (!(D_801FC458[h->sym].name[0] == 'P' && D_801FC458[h->sym].name[1] == 'U') &&
        *(s32 *)((u8 *)D_800CDC9C + 0x320) == 0)
    {
        if (dx * dx + dz * dz + dy * dy <= 999999)
        {
            return 0;
        }
    }
    func_80053F34(h, e->b8, lv);
    return 0;
}

void func_800548FC(void)
{
}

Block *func_80054904(void)
{
    Block *blk;
    s32 i;

    blk = func_8009BDC0(0x11B0, 1);
    if (D_800CDC6C == 0)
    {
        D_800CDC9C->unk1F0 = D_800CDC9C->unkB4;
        D_800CDC9C->unk1F4 = D_800CDC9C->unkB8;
        D_800CDC9C->unk1F8 = D_800CDC9C->unkBC;
        D_800CDC9C->unk1FC = D_800CDC9C->unkC0;
    }
    blk->unk0 = 0;
    blk->unk4 = 0;
    for (i = 0; i < 0x100; i++)
    {
        blk->cells[i].unk18 = 0;
        blk->cells[i].unkC = 0;
        blk->cells[i].unk10 = 0;
        blk->cells[i].unk14 = 0;
    }
    return blk;
}

void func_80054998(void)
{
}

void func_800549A0(void)
{
}

void func_800549A8(Obj *obj)
{
    if (obj->unk3C != 0)
    {
        func_8009BD9C(obj->unk3C);
    }
}

void func_800549D8(void)
{
}

void func_800549E0(void)
{
}

void func_800549E8(void)
{
}

s32 func_800549F0(void)
{
    return 2;
}

void func_800549F8(void)
{
}

void func_80054A00(void)
{
}

s32 func_80054A08(char *name)
{
    s32 i;

    for (i = 0; i < D_800CDCEC; i++)
    {
        if (strcmp(D_801F7400[i].name, name) == 0)
        {
            return D_801F7400[i].b9;
        }
    }
    return -1;
}

Named *func_80054A9C(char *name)
{
    Named *e;
    s32 i = 0;
    u8 pad[8];

    if (D_800CDCEC > 0)
    {
        e = D_801F7400;
        do
        {
            if (strcmp(e->name, name) == 0)
            {
                return e;
            }
            i++;
            e++;
        } while (i < D_800CDCEC);
    }
    return 0;
}

s32 func_80054B18(char *name)
{
    s32 i;

    for (i = 0; i < D_800CDCEC; i++)
    {
        if (strcmp(D_801F7400[i].name, name) == 0)
        {
            return D_801F7400[i].b8;
        }
    }
    return -1;
}

void func_80054BAC(u8 *name, s32 kind)
{
    s32 i;
    char buf[0x40];

    if ((u32)strlen((char *)name) < 9)
    {
        for (i = 0; i < D_800CDCEC; i++)
        {
            if (kind == D_801F7400[i].b8 && strcmp(D_801F7400[i].name, (char *)name) == 0)
            {
                return;
            }
        }
        strcpy(D_801F7400[D_800CDCEC].name, (char *)name);
        D_801F7400[D_800CDCEC].b8 = kind;
        D_801F7400[D_800CDCEC].padB = 0x80;
        if (kind == 0)
        {
            if (strncmp((char *)name, D_800CCEDC, 8) == 0)
            {
                D_801F7400[D_800CDCEC].padB = 0x87;
            }
            if (strncmp((char *)name, D_800CCEE4, 8) == 0)
            {
                D_801F7400[D_800CDCEC].padB = 0x82;
            }
            if (strncmp((char *)name, D_800CCEEC, 8) == 0)
            {
                D_801F7400[D_800CDCEC].padB = 0x82;
            }
            if (strncmp((char *)name, D_800CCEF0, 8) == 0)
            {
                D_801F7400[D_800CDCEC].padB = 0xC8;
            }
            if (strncmp((char *)name, D_800CCEF4, 8) == 0)
            {
                D_801F7400[D_800CDCEC].padB = 0x83;
            }
            if (strncmp((char *)name, D_800CCEFC, 8) == 0)
            {
                D_801F7400[D_800CDCEC].padB = 0x50;
            }
            if (strncmp((char *)name, D_800CCF04, 8) == 0)
            {
                D_801F7400[D_800CDCEC].padB = 0x46;
            }
        }
        D_800CDCEC++;
        if (D_800CDCEC >= 0x12C)
        {
            sprintf(buf, (char *)D_80034E90, 0x12C, name, kind);
            func_8009BEA4(buf);
        }
    }
}

void func_80054EB0(char *name, s32 kind)
{
    s32 i;

    for (i = 0; i < D_800CDCEC; i++)
    {
        if (kind == D_801F7400[i].b8 && strcmp(D_801F7400[i].name, name) == 0)
        {
            func_8009BC28(&D_801F7400[i], &D_801F7400[D_800CDCEC - 1], 0xC);
            D_800CDCEC--;
            return;
        }
    }
}

void func_80054F94(char *obj)
{
    s32 i;

    for (i = 0; i < D_800CDCEC; i++)
    {
        if (strcmp(D_801F7400[i].name, obj + 0x1C) == 0)
        {
            if (D_801F7400[i].b8 == 1)
            {
                D_801F7400[i].b9 = 0;
                return;
            }
        }
    }
}

void func_8005504C(char *obj)
{
    s32 i;

    for (i = 0; i < D_800CDCEC; i++)
    {
        if (strcmp(D_801F7400[i].name, obj + 0x1C) == 0)
        {
            if (D_801F7400[i].b8 == 0)
            {
                D_801F7400[i].b9 = 0;
                return;
            }
        }
    }
}

s32 func_800550F8(char *name)
{
    Tree *lv;
    s32 i;

    for (lv = (Tree *)D_800CDC6C; lv != 0; lv = lv->next)
    {
        for (i = 0; i < lv->unk20->unk34; i++)
        {
            if (strcmp((char *)(lv->unk2C + i * 0xB8 + 0x94), name) == 0)
            {
                return i + 1;
            }
        }
    }
    return 0;
}

Handle *func_800551A8(List *list, char *name)
{
    Handle *h;

    if (list->count != 0)
    {
        for (h = list->head; h != 0; h = h->prev)
        {
            if (strcmp(D_801FC458[h->sym].name, name) == 0)
            {
                return h;
            }
        }
    }
    return 0;
}

s32 func_80055234(LinkLv *a, List *b)
{
    Handle *h;
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < a->src->count; i++)
    {
        if ((u8)(a->recs[i].name[0] - 0x41) < 0x1A)
        {
            h = func_800551A8(b, a->recs[i].name);
            if (h == NULL)
            {
                h = func_8009BDC0(0x20, 1);
                h->sym = func_800535FC(a->recs[i].name);
                h->sym2 = func_800535FC(a->recs[i].name2);
                h->prev = b->head;
                n++;
                h->next = NULL;
                if (h->prev != NULL)
                {
                    h->prev->next = h;
                }
                b->count++;
                b->head = h;
            }
            else
            {
                func_800537A0(h->sym2);
                h->sym2 = func_800535FC(a->recs[i].name2);
            }
            h->unk18 = 0;
            h->unk1F = 0;
            h->unkA = 4;
            if (strncmp(D_801FC458[h->sym].name, D_800CCE94, 4) == 0 ||
                strncmp(D_801FC458[h->sym].name, D_800CCE9C, 4) == 0)
            {
                if (func_80057D9C(h, strncmp(D_801FC458[h->sym].name, D_800CCE94, 4) == 0 ? 6 : 0x10) != 0)
                {
                    h->unkA = 2;
                }
                else
                {
                    h->unkA = 4;
                }
            }
            if (a->recs[i].unkA8 >= 0x4E21)
            {
                h->unk1C = *(s32 *)((u8 *)D_800CDC9C + 0xA4) + 0x5520;
            }
            else
            {
                h->unk1C = a->unkA0 + 0x600 + a->recs[i].unkA8;
            }
            if (func_80057D9C(h, 0x1F) != 0)
            {
                h->unk1C = func_80057D9C(h, 0x1F);
            }
            func_80057E38(h, 0, a->recs[i].unk80 - a->unk68);
            func_80057E38(h, 1, a->recs[i].unk84 - a->unk6C);
            func_80057E38(h, 2, a->recs[i].unk88 - a->unk70);
            h->unk1E = 1;
            func_80057E38(h, 3, 0);
            h->unk14 = 0;
        }
    }
    return n;
}

void func_80055538(Tree *t)
{
    s32 i;
    u8 *p;

    for (i = 0; i < t->unk20->unk34; i++)
    {
        p = (u8 *)(i * 0xB8 + t->unk2C);
        if ((u32)(p[0x94] - 'A') < 26)
        {
            func_80054BAC(p + 0x94, 1);
        }
    }
}

void func_800555D0(s32 unused, Tree *t)
{
#ifdef PLATFORM_PC
    /* On the PS1 both arguments reach it still in a0 and a1. */
    func_8005757C((char *)unused, (s32 *)t);
#else
    func_8005757C();
#endif
    if (t == (Tree *)D_800CDC6C && D_800CDC9C->unk2E0 == 0)
    {
        if (t->unk84 != 1)
        {
            do
            {
                func_800528C8();
                func_80052A40();
                func_800516DC(0);
            } while (t->unk84 != 1);
        }
        D_800CDC9C->unk310 = 1;
    }
    func_800516DC(0);
    if (t->unk3C == -1)
    {
        t->unk3C = 0;
    }
}

Handle *func_80055698(List *list, Handle *t)
{
    Handle *h;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dz;

    x = func_80057D9C(t, 0);
    y = func_80057D9C(t, 1);
    z = func_80057D9C(t, 2);
    for (h = list->head; h != 0; h = h->prev)
    {
        if (h->unk1E != 0 && D_801FC458[h->sym].name[0] == 'B' && D_801FC458[h->sym].name[1] == 'O' &&
            D_801FC458[h->sym].name[2] == 'X')
        {
            dx = func_80057D9C(h, 0) - x >= 0 ? func_80057D9C(h, 0) - x : x - func_80057D9C(h, 0);
            func_80057D9C(h, 1);
            dz = func_80057D9C(h, 2) - z >= 0 ? func_80057D9C(h, 2) - z : z - func_80057D9C(h, 2);
            if (h->unk14 != 0x7FFFFFFF && dx < 0x32 && dz < 0x32 && y < func_80057D9C(h, 1) &&
                func_80057D9C(h, 1) < y + 0x7D0)
            {
                return h;
            }
        }
    }
    return 0;
}

void func_80055858(void)
{
}

void func_80055860(void)
{
}

s32 func_80055868(void)
{
    return 2;
}

void func_80055870(void)
{
}

void func_80055878(void)
{
}

void func_80055880(void)
{
}

s32 func_80055888(char *name)
{
    char **p;
    s32 i = 0;

    if (D_800BFB50[0] != 0)
    {
        p = D_800BFB50;
        do
        {
            if (strcmp(*p, name) == 0)
            {
                return i;
            }
            p++;
            i++;
        } while (*p != 0);
    }
    return -1;
}

/* Fatal error stop: reports levgrid.c line 0x703 and resets the level state. */
#ifdef NON_MATCHING
/* Matches but for register names ($v0/$v1, $a0/$v1). */
void func_80055908(void)
{
    *(s32 *)((u8 *)D_800CDC9C + 0x1C8) = 0;
    *(s32 *)((u8 *)D_800CDC9C + 0x84) = 1;
    func_80051440(D_80034E70, 0x703, D_80034EC0);
    *(s32 *)((u8 *)D_800CDC9C + 0x184) = *(s32 *)((u8 *)D_800CDC9C + 0x260);
    D_800CDC4C = -1;
}
#else
INCLUDE_ASM(BLASTO_ASM "/levgrid", func_80055908);
#endif

void func_80055970(void)
{
}

void func_80055978(s32 i, s32 *out, Level *lv)
{
    s32 off;

    if (lv == 0)
    {
        lv = D_800CDC6C;
    }
    off = i * 16;
    out[0] = ((Entry16 *)(lv->unk3C + off))->unkC;
    out[1] = ((Entry16 *)(lv->unk3C + off))->unk10;
    out[2] = ((Entry16 *)(lv->unk3C + off))->unk14;
    out[3] = ((Entry16 *)(lv->unk3C + off))->unk18;
}

void func_800559EC(void)
{
}

void func_800559F4(void)
{
}

void func_800559FC(void)
{
}

void func_80055A04(void)
{
}

void func_80055A0C(void)
{
}

void func_80055A14(void)
{
}

void func_80055A1C(void)
{
}

void func_80055A24(void)
{
}

void func_80055A2C(void)
{
}

void func_80055A34(void)
{
}

void func_80055A3C(s32 a, s32 mode)
{
    char buf[0x40];
    s32 i = a;
    s32 *p;
    s32 off;

    if (i < D_800CDCEC)
    {
        do
        {
            D_801F7400[i].b9 = 0;
            D_801F7400[i].bA = 0;
            if (mode == 1)
            {
                if (D_801F7400[i].b8 == 0)
                {
                    sprintf(buf, (char *)D_80034ECC, &D_801F7400[i]);
                }
                else
                {
                    sprintf(buf, (char *)D_80034EE4, &D_801F7400[i]);
                }
                func_80098AA8(buf);
                off = func_800989D0(buf) - D_800CDE50;
                p = D_800CDE40 + off / 4;
                if (p != 0)
                {
                    D_801F7400[i].bA = 1;
                    if (D_801F7400[i].b8 == 0)
                    {
                        func_8004DF88(p, &D_801F7400[i]);
                    }
                    else
                    {
                        func_80085774(p, &D_801F7400[i]);
                    }
                    D_801F7400[i].b9 = 2;
                }
            }
            i++;
        } while (i < D_800CDCEC);
    }
    func_80050D18(0, 0);
    func_80050E50(0);
}
s32 func_80055BD4(void)
{
    Handle *v;
    s32 base = (s32)D_800CDC64 - 0x10;

    if (base != 0)
    {
        v = D_800CDC64->unk40;
        if (v != 0)
        {
            s32 t = ARG(0);

            if (t < 0)
            {
                v->unk14 = 0x7FFFFFFF;
            }
            else
            {
                v->unk14 = D_800CDC9C->unk170 + t;
            }
        }
    }
    return 2;
}

void func_80055C40(void)
{
    func_80055BD4();
}

s32 func_80055C60(void)
{
    Handle *v;
    s32 base = (s32)D_800CDC64 - 0x10;

    if (base != 0)
    {
        v = D_800CDC64->unk40;
        if (v != 0)
        {
            func_80057E38(v, ARG(0) + 14, ARG(1));
        }
    }
    return 2;
}

s32 func_80055CB0(void)
{
    Handle *v;
    s32 base = (s32)D_800CDC64 - 0x10;

    if (base != 0)
    {
        v = D_800CDC64->unk40;
        if (v != 0)
        {
            script->result = func_80057D9C(v, ARG(0) + 14);
        }
    }
    return 2;
}

void func_80055CFC(Actor *a, s32 t)
{
    Handle *h = a->unk50;
    s32 v;

    if (h != 0)
    {
        if (t < 0)
        {
            v = 0x7FFFFFFF;
        }
        else
        {
            v = D_800CDC9C->unk170 + t;
        }
        h->unk14 = v;
    }
    func_8003FBF8(a, 0);
}

void func_80055D58(void)
{
}

s32 func_80055D60(char *name)
{
    u8 *p;

    if (name == 0)
    {
        D_800CCF0C = -1;
        D_800CDA98 = (char *)-1;
        return -1;
    }
    if (name == D_800CDA98)
    {
        return D_800CCF0C;
    }
    p = D_800C1CB0;
    D_800CDA98 = name;
    D_800CCF0C = 0;
    if (*p != 0)
    {
        do
        {
            if (strncmp(name, (char *)p, 8) == 0)
            {
                return D_800CCF0C;
            }
            D_800CCF0C++;
            p += 0x64;
        } while (*p != 0);
    }
    D_800CCF0C = -1;
    return -1;
}

s32 func_80055E20(List *list, s32 unused, LinkLv *lv, u8 *data, s32 full)
{
    char buf[16];
    s32 i;
    s32 count;
    s32 size;
    Handle *h;
    u8 *bits;

    count = 0;
    bits = data + 0x10;
    for (i = 0; i < 0x24; i++)
    {
        if ((i < 0x17 || i >= 0x1F) && ((bits[i >> 3] >> (i & 7)) & 1))
        {
            count++;
        }
    }
    size = count * 4 + 0x18;
    if (strcmp(D_800BFB50[lv->unk78], D_800CCF10) == 0 && strncmp((char *)data, D_800CCF18, 6) == 0)
    {
        return size;
    }
    if (data[0] < 'A' || data[0] > 'Z')
    {
        return size;
    }
    func_8009BC28(buf, data, 8);
    buf[8] = 0;
    if (func_80054B18(buf) < 0)
    {
        return size;
    }
    h = func_8009BDC0(0x20, 1);
    h->sym = func_800535FC(buf);
    func_8009BC28(buf, data + 8, 8);
    buf[8] = 0;
    h->sym2 = func_800535FC(buf);
    if (full != 0)
    {
        func_8009BC28(h->bits, data + 0x10, 5);
        h->unk10 = NULL;
        data += 0x18;
        if (count != 0)
        {
            h->unk10 = func_8009BD2C(count * 4, 0, 1);
            func_8009BC28(h->unk10, data, count * 4);
        }
    }
    if (strcmp(D_800BFB50[lv->unk78], D_80034EFC) == 0 &&
        ((func_80057D9C(h, 0) == 0xAE91 && func_80057D9C(h, 1) == -0x288 && func_80057D9C(h, 2) == 0x87B) ||
         (func_80057D9C(h, 0) == 0x9C81 && func_80057D9C(h, 1) == -0x2C2 && func_80057D9C(h, 2) == 0x1E25) ||
         (func_80057D9C(h, 0) == 0x9941 && func_80057D9C(h, 1) == -0x24F && func_80057D9C(h, 2) == 0x1CA5) ||
         (func_80057D9C(h, 0) == 0x8D5D && func_80057D9C(h, 1) == -0x2EB && func_80057D9C(h, 2) == 0x1683) ||
         (func_80057D9C(h, 0) == 0x8BC2 && func_80057D9C(h, 1) == -0x2EB && func_80057D9C(h, 2) == 0x1CE8)))
    {
        if (h->unk10 != NULL)
        {
            func_8009BD9C(h->unk10);
        }
        func_800537A0(h->sym);
        func_800537A0(h->sym2);
        func_8009BD9C(h);
        return size;
    }
    func_80057E38(h, 0, func_80057D9C(h, 0) - lv->unk68);
    func_80057E38(h, 1, func_80057D9C(h, 1) - lv->unk6C);
    func_80057E38(h, 2, func_80057D9C(h, 2) - lv->unk70);
    func_80053E98(h);
    h->unk1F = 0;
    h->unk1E = 0;
    h->unkA = 1;
    if (strncmp(D_801FC458[h->sym].name, D_800CCE94, 4) == 0 || strncmp(D_801FC458[h->sym].name, D_800CCE9C, 4) == 0)
    {
        s32 idx;
        if (strncmp(D_801FC458[h->sym].name, D_800CCE94, 4) == 0)
        {
            idx = 6;
        }
        else
        {
            idx = 0x10;
        }
        if (func_80057D9C(h, idx) != 0)
        {
            h->unkA = 2;
        }
        else
        {
            h->unkA = 4;
        }
    }
    else
    {
        if (strncmp(D_801FC458[h->sym].name, D_800CCF20, 2) == 0)
        {
            h->unkA = 3;
        }
        if (strncmp(D_801FC458[h->sym].name, D_800CCF24, 4) == 0)
        {
            h->unkA = 4;
        }
        if (strcmp(D_801FC458[h->sym].name, D_800CCEF0) == 0)
        {
            h->unkA = 4;
        }
        if (strncmp(D_801FC458[h->sym].name, D_800CCF2C, 6) == 0)
        {
            h->unkA = 4;
        }
        if (strncmp(D_801FC458[h->sym].name, D_800CCF34, 4) == 0)
        {
            h->unkA = 4;
        }
        if (strncmp(D_801FC458[h->sym].name, D_800CCF3C, 7) == 0)
        {
            h->unkA = 4;
        }
        if (strncmp(D_801FC458[h->sym2].name, D_800CCF44, 7) == 0)
        {
            h->unkA = 4;
        }
        if (strcmp(D_801FC458[h->sym].name, D_800CCF4C) == 0)
        {
            h->unkA = 4;
        }
    }
    h->unk14 = 0;
    h->unk18 = 0;
    h->prev = list->head;
    h->next = NULL;
    if (h->prev != NULL)
    {
        h->prev->next = h;
    }
    list->head = h;
    list->count++;
    return size;
}

void func_80056410(void)
{
    u8 *o;
    Handle *h;
    s32 n;

    CTX_U16(0x15C) = 0;
    CTX_U16(0x15E) = 0;
    CTX_U16(0x162) = 0;
    CTX_U16(0x160) = 0;
    if (*(s32 *)((u8 *)D_800CDC9C + 0x320) != 0)
    {
        func_8009B3A0();
    }
    for (o = (u8 *)D_800CDC6C; o != NULL; o = *(u8 **)(o + 0x14))
    {
        if (*(s32 *)(o + 0x84) != 1 || *(s32 *)(o + 0x88) != 1 || *(s32 *)(o + 0x78) == 0x30)
        {
            continue;
        }
        for (h = *(Handle **)(*(u8 **)(o + 0x3C) + 4); h != NULL; h = h->prev)
        {
            if (h->unkA == 2)
            {
                n = strncmp(D_801FC458[h->sym].name, D_800CCE94, 4) == 0 ? 6 : 0x10;
                if (func_80057D9C(h, n) != 0)
                {
                    if (*((u8 *)D_800CDC9C + func_80057D9C(h, n) + 0x430) == 0)
                    {
                        CTX_U16(0x15E)++;
                    }
                    if (*((u8 *)D_800CDC9C + func_80057D9C(h, n) + 0x430) == 1)
                    {
                        CTX_U16(0x15C)++;
                    }
                }
            }
            else if (h->unk1E == 0 && h->unkA == 1)
            {
                if (h->unk14 == 0x7FFFFFFF)
                {
                    CTX_U16(0x160)++;
                }
                else if (func_80054B18((char *)&D_801FC458[h->sym]) >= 0)
                {
                    if (*(s32 *)((u8 *)D_800CDC9C + 0x320) != 0)
                    {
                        func_8009B3A0();
                    }
                    CTX_U16(0x162)++;
                }
            }
        }
    }
    if (strcmp(D_800BFB50[*(s32 *)((u8 *)D_800CDC6C + 0x78)], D_800CCF54) == 0)
    {
        CTX_U16(0x162) = 1;
        CTX_U16(0x160) = 0;
    }
}

void func_800566B8(Tree *t)
{
    s32 i;

    for (i = 0; i < t->unk20->unk34; i++)
    {
        func_80054EB0((char *)(t->unk2C + i * 0xB8 + 0x94), 1);
    }
}

/* Parses a level chunk's tagged sections into the level and the game context. */
#ifdef NON_MATCHING
#define CTX_POS(c)  (*(VECTOR *)&(c)->unk1F0)
#define BODY_POS(b) (*(VECTOR *)&(b)->unk1F4)

extern s32 D_800CDD74;
extern s32 D_800CCE88;
extern s16 D_800CDC72;
extern s32 D_800CDEC8;
extern VECTOR D_801F9B08;
extern s32 D_800CDC40;
extern s32 D_800CDC44;
typedef struct SaveSlot
{
    u16 unk0;
    u16 unk2;
    u16 unk4;
} SaveSlot;

extern SaveSlot D_801F4230[];
extern s32 D_800CDC14;
extern s32 D_801F4A80[];
extern s32 func_80067388(char *a);
extern void func_80055A3C(s32 a, s32 mode);
extern s32 func_80055234(LinkLv *a, List *b);

/* Matches but for the s3/s4/s5 allocation of lv, n and buf. */
void func_80056738(s32 unused, s32 *args)
{
    char name[0x50];
    LinkLv *lv;
    s32 *p;
    Block *buf;
    s32 tag;
    s32 i;
    s32 j;
    s32 v;
    s32 *bits;
    s32 m;
    s32 n;
    s32 off;
    u8 *base;
    Handle *h;
    Handle *e;
    s32 saved;

    lv = (LinkLv *)args[0];
    i = args[5];
    func_8003C8CC(D_800CCE08 REG_ARG_NEXT(args));
    buf = func_8009BDC0(0x11B0, 1);
    lv->list = (List *)buf;
    D_800CDC9C->unk2E0 = 0;
    D_800CDC9C->unk310 = 1;
    lv->unk12C = 1;
    lv->unkA0 = 0xDAC;
    saved = D_800CDCEC;
    p = lv->unk64 + i / 4;
    for (;;)
    {
        tag = p[0];
        p += 2;
        switch (tag)
        {
            case 1:
                D_800CDD74 = *p++;
                continue;
            case 12:
                D_800CDC9C->unk134 = *p++;
                continue;
            case 13:
                D_800CDC9C->unk136 = ((u8 *)p)[0];
                D_800CDC9C->unk138 = ((u8 *)p)[1];
                D_800CDC9C->unk13A = ((u8 *)p)[2];
                p++;
                continue;
            case 14:
                D_800CDC9C->unk13C = *p++;
                continue;
            case 15:
                D_800CDC9C->unk13E = *p++;
                continue;
            case 16:
                D_800CDC9C->unk140 = *p++;
                continue;
            case 17:
                D_800CDC9C->unk142 = *p++;
                continue;
            case 18:
                D_800CDC9C->unk144 = ((u8 *)p)[0];
                D_800CDC9C->unk146 = ((u8 *)p)[1];
                D_800CDC9C->unk148 = ((u8 *)p)[2];
                p++;
                continue;
            case 19:
                D_800CDC9C->unk14A = *p++;
                continue;
            case 20:
                D_800CDC9C->unk154 = *p++;
                continue;
            case 21:
                D_800CDC9C->unk156 = *p++;
                continue;
            case 22:
                v = *p++;
                lv->unkA0 = v;
                if (v == 0)
                {
                    lv->unkA0 = 0xDAC;
                }
                if (lv == (LinkLv *)D_800CDC6C && lv->unk14 == 0)
                {
                    D_800CDC9C->unk2F8 = lv->unkA0;
                    D_800CDC9C->unkA4 = D_800CDC9C->unk2F8;
                    D_800CDC9C->unkA8 = D_800CDC9C->unkA4 + 0x1B58;
                }
                continue;
            case 10:
                func_8009BC28(lv->unk4C, p, 0x80);
                p += 0x20;
                for (j = 0; j < 0x40; j++)
                {
                    if (lv->unk4C[j] != 0)
                    {
                        lv->seen[lv->unk4C[j]] = 1;
                    }
                }
                continue;
            case 2:
                strncpy(name, (char *)p, 8);
                p += 2;
                name[8] = 0;
                lv->unk118 = func_80067388(name);
                continue;
            case 9:
                lv->unk10C = p[0];
                lv->unk110 = p[1];
                lv->unk114 = p[2];
                p += 3;
                continue;
            case 4:
                p += 0xB;
                D_800CDC9C->unkA0 = 1;
                continue;
            case 7:
                if (D_800CCE88 != 0)
                {
                    D_800CCE88 = 0;
                }
                if (lv == (LinkLv *)D_800CDC6C || D_800CDC6C == NULL)
                {
                    func_8009BC28(&D_800CDC9C->unk1F0, p, 0x10);
                    BODY_POS(D_800CDC9C->unk54) = CTX_POS(D_800CDC9C);
                    func_80040CE8();
                }
                func_8009BC28(buf->unk1174, p, 0x30);
                p += 0xC;
                if (lv == (LinkLv *)D_800CDC6C || D_800CDC6C == NULL)
                {
                    D_800CDC40 = D_800CDC9C->unk54->unk1F4;
                    D_800CDC44 = D_800CDC9C->unk54->unk1FC;
                }
                if (lv == (LinkLv *)D_800CDC6C || D_800CDC6C == NULL)
                {
                    D_800CCD34 = D_800CDC9C->unk220[0] = *p;
                    buf->unk11A4[0] = *p;
                }
                p++;
                if ((D_800CDEC8 & 2) && D_800CDD74 < 0x12)
                {
                    D_800CCD34 = D_800CDC9C->unk220[0] = D_800CDC72;
                    BODY_POS(D_800CDC9C->unk54) = CTX_POS(D_800CDC9C) = D_801F9B08;
                    D_800CDC40 = D_800CDC9C->unk54->unk1F4;
                    D_800CDC44 = D_800CDC9C->unk54->unk1FC;
                    D_800CDEC8 &= ~2;
                }
                D_800CCE88 = 0;
                lv->unk11C = CTX_POS(D_800CDC9C);
                if (lv == (LinkLv *)D_800CDC6C || D_800CDC6C == NULL)
                {
                    func_80040CE8();
                }
                continue;
            case 3:
                continue;
            case 8:
                p += 4;
                continue;
            case 5:
                buf->unk4 = 0;
                buf->unk0 = 0;
                if (D_800CDD74 < 0xB)
                {
                    func_8009BC28(buf, p, 0x100C);
                    p += 0x100C / 4;
                }
                if (D_800CDD74 == 0xB)
                {
                    func_8009BC28(buf, p, 0x114C);
                    p += 0x114C / 4;
                }
                if (D_800CDD74 == 0xC)
                {
                    func_8009BC28(buf, p, 4);
                    p += 2;
                    func_8009BC28(&buf->unk8, p, 4);
                    p += 1;
                    func_8009BC28(buf->cells, p, 0x1000);
                    p += 0x1500 / 4;
                    func_8009BC28(buf->unk100C, p, 0x100);
                    p += 0x100 / 4;
                }
                if (D_800CDD74 == 0xD)
                {
                    func_8009BC28(buf, p, 4);
                    p += 2;
                    func_8009BC28(&buf->unk8, p, 4);
                    p += 1;
                    func_8009BC28(buf->cells, p, 0x1000);
                    p += 0x1500 / 4;
                    func_8009BC28(buf->unk100C, p, 0x100);
                    p += 0x100 / 4;
                }
                if (D_800CDD74 == 0xE || D_800CDD74 == 0xF || D_800CDD74 == 0x10)
                {
                    func_8009BC28(buf, p, 0x100C);
                    p += 0x150C / 4;
                    func_8009BC28(buf->unk100C, p, 0x168);
                    p += 0x168 / 4;
                }
                if (D_800CDD74 == 0x11)
                {
                    func_8009BC28(buf, p, 0x1174);
                    p += 0x1174 / 4;
                }
                if (D_800CDD74 >= 0x12)
                {
                    func_8009BC28(buf, p, 0x11B0);
                    buf->unk1174[0].vx -= lv->unk68;
                    buf->unk1174[0].vy -= lv->unk6C;
                    buf->unk1174[0].vz -= lv->unk70;
                    buf->unk1174[1].vx -= lv->unk68;
                    buf->unk1174[1].vy -= lv->unk6C;
                    buf->unk1174[1].vz -= lv->unk70;
                    buf->unk1174[2].vx -= lv->unk68;
                    buf->unk1174[2].vy -= lv->unk6C;
                    buf->unk1174[2].vz -= lv->unk70;
                    func_8009BC28(&D_800CDC9C->unk1F0, buf->unk1174, 0x30);
                    func_8009BC28(D_800CDC9C->unk220, buf->unk11A4, 0xC);
                    p += 0x11B0 / 4;
                    if (lv == (LinkLv *)D_800CDC6C || D_800CDC6C == NULL || D_800CDC6C->unk84 == 2)
                    {
                        BODY_POS(D_800CDC9C->unk54) = CTX_POS(D_800CDC9C) = buf->unk1174[D_800CCE88];
                        D_800CCD34 = D_800CDC9C->unk220[0] = buf->unk11A4[D_800CCE88];
                    }
                    if (D_800CDEC8 & 2)
                    {
                        D_800CCD34 = D_800CDC9C->unk220[0] = D_800CDC72;
                        BODY_POS(D_800CDC9C->unk54) = CTX_POS(D_800CDC9C) = D_801F9B08;
                        D_800CDEC8 &= ~2;
                    }
                    if (lv == (LinkLv *)D_800CDC6C || D_800CDC6C == NULL)
                    {
                        D_800CDC40 = D_800CDC9C->unk54->unk1F4;
                        D_800CDC44 = D_800CDC9C->unk54->unk1FC;
                    }
                    lv->unk11C = CTX_POS(D_800CDC9C);
                    if (D_800CDEC8 & 2)
                    {
                        D_800CCD34 = D_800CDC72;
                        BODY_POS(D_800CDC9C->unk54) = D_801F9B08;
                        D_800CDC40 = D_800CDC9C->unk54->unk1F4;
                        D_800CDC44 = D_800CDC9C->unk54->unk1FC;
                        D_800CDEC8 &= ~2;
                    }
                    if (lv == (LinkLv *)D_800CDC6C || D_800CDC6C == NULL)
                    {
                        func_80040CE8();
                    }
                }
                D_800CCE88 = 0;
                for (j = 0; j < 0x100; j++)
                {
                    if (buf->cells[j].unkC != 0 || buf->cells[j].unk14 != 0)
                    {
                        buf->cells[j].unkC -= lv->unk68;
                        buf->cells[j].unk10 -= lv->unk6C;
                        buf->cells[j].unk14 -= lv->unk70;
                    }
                }
                n = buf->unk0;
                buf->unk4 = 0;
                buf->unk0 = 0;
                func_80055538((Tree *)lv);
                if (n != 0)
                {
                    off = 0;
                    func_8009B3A0();
                    func_80055D60(NULL);
                    base = (u8 *)p;
                    for (i = 0; i < n; i++)
                    {
                        off += func_80055E20((List *)buf, D_800CDD74, lv, base + off, 1);
                    }
                    func_8009B3A0();
                    n = buf->unk0;
                }
                n += func_80055234(lv, (List *)buf);
                lv->unk98 = 0;
                for (h = lv->list->head; h != NULL; h = h->prev)
                {
                    if (h->unkA == 1)
                    {
                        lv->unk98++;
                    }
                }
                buf->unk0 = n;
                if (D_801F4230[lv->unk78].unk2 == 0)
                {
                    continue;
                }
                D_800CDEC8 &= ~1;
                if (n == D_801F4230[lv->unk78].unk2)
                {
                    e = (Handle *)buf->unk4;
                    for (i = 0; i < n; i++, e = e->prev)
                    {
                        bits = &D_801F4A80[D_801F4230[lv->unk78].unk0 + i / 32];
                        m = 1 << (i & 0x1F);
                        if (*bits & m)
                        {
                            e->unk14 = 0x7FFFFFFF;
                        }
                    }
                }
                break;
            case 0x100:
            default:
                func_80055538((Tree *)lv);
                func_80055234(lv, (List *)buf);
                break;
        }
        func_80055A3C(saved, 0);
        func_800512E8(&D_800CDC14);
        lv->unk84 = 1;
        if (lv->unk64 != NULL)
        {
            func_8009BD9C(lv->unk64);
        }
        lv->unk64 = NULL;
        return;
    }
}
#else
INCLUDE_ASM(BLASTO_ASM "/levgrid", func_80056738);
#endif
void func_80057530(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != 0)
    {
        b[5] = *(s32 *)(D_800CCE34 + 0x40);
    }
    func_800529D8(func_80056738, a, (s32)b);
}
s32 D_800CDC14;

void func_8005757C(char *a, s32 *b)
{
    s32 size;
    s32 *item;

    D_800CDC14 = func_80050BAC(func_80052990(a, D_800CCF5C), 0, 0, 1);
    if (D_800CDC14 == 0)
    {
        func_8009B3A0();
        b[0x84 / 4] = 1;
        D_800CDC9C->unk2E0 = 0;
        b[0x3C / 4] = (s32)func_80054904();
        func_80055538((Tree *)b);
        *(s32 *)b[0x3C / 4] = func_80055234((LinkLv *)b, (List *)b[0x3C / 4]);
    }
    else
    {
        size = func_80052C10(func_80052990(a, D_800CCF5C));
        b[0x64 / 4] = (s32)func_8009BD2C(size + 0x1000, 1, 1);
        item = func_8003C85C(D_800CCE08);
        item[0] = (s32)b;
        b[0x3C / 4] = 0;
        func_80051B88(D_800CDC14, 0, size, func_80057530, 0, item, b[0x64 / 4], 0, 0, D_80034E70, 0xCCF, 0, 1);
        func_8009B3A0();
        func_800516DC(0);
    }
}

s32 func_800576C4(void)
{
    D_800CCF60 = ARG(0);
    return 2;
}

s32 func_800576DC(void)
{
    char name[0x20];
    char buf[0x20];
    s32 v;
    s32 r;

    if (D_800CDEFC != 3)
    {
        strcpy(name, (char *)SCRATCHPAD_ADDR(0xC));
    }
    else
    {
        sprintf(name, D_800CCF64, (char *)SCRATCHPAD_ADDR(0xC), ARG(2));
    }
    v = func_8003DEC4(name);
    if (v != 0)
    {
        u8 *self = (u8 *)D_800CDC64 - 0x10;

        *(s32 *)(v + 0x48) = D_800CDC9C->unk170;
        func_80063528(self, 1, 0);
    }
    else
    {
        if (ARG(1) == 0)
        {
            r = func_80052990(name, D_800CCED8);
            func_80052FC8(r, (u8 *)D_800CDC64 - 0x10, name, func_8004DF88, D_800CCF60);
        }
        else
        {
            sprintf(buf, (char *)D_80034E7C, name);
            func_80052FC8(buf, (u8 *)D_800CDC64 - 0x10, name, func_80085774, D_800CCF60);
        }
    }
    D_800CCF60 = 0;
    return 2;
}

Tree *func_80057800(char *name)
{
    Tree *lv;
    s32 i;

    for (lv = (Tree *)D_800CDC6C; lv != 0; lv = lv->next)
    {
        if (lv->unk84 != 0)
        {
            for (i = 0; i < lv->unk20->unk34; i++)
            {
                if (strcmp((char *)(lv->unk2C + i * 0xB8 + 0x94), name) == 0)
                {
                    return lv;
                }
            }
        }
    }
    return 0;
}

void func_800578C8(Tree *t)
{
    List *l;
    Handle *h;

    l = (List *)t->unk3C;
    if (l != 0)
    {
        func_800A5778(REG_ARG(t));
        while ((h = l->head) != 0)
        {
            if (h->unk18 != 0)
            {
                if (h->unk18 == D_800CDC9C->unk54->unk60)
                {
                    D_800CDC9C->unk54->unk60 = 0;
                    D_800CDC9C->unk90 = 0;
                }
                if (h->unk18 == D_800CDC9C->unk54->unk364)
                {
                    D_800CDC9C->unk54->unk35C = 0;
                    D_800CDC9C->unk90 = 0;
                }
                func_8005391C((Tree *)h->unk18, t);
            }
            else
            {
                func_80053834(h, l);
            }
        }
        l->head = 0;
    }
}

void func_800579AC(void)
{
}

void func_800579B4(void)
{
}

s32 func_800579BC(void)
{
    return 2;
}

#ifdef NON_MATCHING
/* Whether *p ends a name: anything but a letter, a digit or '_'. The original
 * computes the result straight into $v0. */
s32 func_800579C4(u8 *p)
{
    return !((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '_');
}
#else
INCLUDE_ASM(BLASTO_ASM "/levgrid", func_800579C4);
#endif

u8 *func_80057A08(u8 *p)
{
    while (func_800579C4(p) != 0)
    {
        p++;
    }
    return p;
}

void func_80057A44(void)
{
    LinkPath path = D_80034F08;
    s32 h;
    s32 size;
    u8 *data;
    u8 *p;
    s32 idx;
    s32 n;
    s32 v;
    char *dst;

    h = func_80050BAC(&path, 0, 0, 1);
    if (h == 0)
    {
        return;
    }
    size = func_80052C10(&path);
    data = (u8 *)func_8009BDC0(size, 1);
    p = data;
    func_80051168(h, data, size);
    while (strncmp(D_800CCF6C, (char *)p, 3) != 0)
    {
        idx = atoi(p);
        p++;
        if (idx >= 0)
        {
            p++;
        }
        if (idx >= 10)
        {
            p++;
        }
        p = func_80057A08(p);
        n = 0;
        dst = D_801FBE88[idx].name;
        while (func_800579C4(p) == 0)
        {
            *dst++ = *p++;
            n++;
        }
        D_801FBE88[idx].name[n] = 0;
        p = func_80057A08(p);
        n = 0;
        dst = D_801FBE88[idx].sub;
        while (func_800579C4(p) == 0)
        {
            *dst++ = *p++;
            n++;
        }
        D_801FBE88[idx].sub[n] = 0;
        p = func_80057A08(p);
        D_801FBE88[idx].a = atoi(p);
        p = func_80057A08(p + 1);
        v = atoi(p);
        if (v >= 0)
        {
            p++;
        }
        if (v >= 10)
        {
            p++;
        }
        if (v >= 100)
        {
            p++;
        }
        if (v >= 1000)
        {
            p++;
        }
        if (v >= 10000)
        {
            p++;
        }
        if (v >= 0x7D00)
        {
            v = 0x7D00;
        }
        D_801FBE88[idx].b = v;
        p = func_80057A08(p);
    }
    func_8009BD9C(data);
    func_800512E8(&h);
}

void func_80057D08(Actor *a, s32 x, s32 y, s32 z)
{
    if (a != 0 && a->unk50 != 0)
    {
        func_8009B3A0();
        func_80057E38(a->unk50, 0, x);
        func_80057E38(a->unk50, 1, y);
        func_80057E38(a->unk50, 2, z);
    }
}

s32 func_80057D9C(Handle *s, u32 n)
{
    s32 i;
    s32 count;
    u8 pad[8];

    if (s == 0 || s->unk10 == 0 || n >= 0x24)
    {
        return 0;
    }
    i = 0;
    if (((s->bits[(s32)n >> 3] >> (n & 7)) & 1) == 0)
    {
        return 0;
    }
    count = 0;
    if ((s32)n > 0)
    {
        do
        {
            if ((s->bits[i >> 3] >> (i & 7)) & 1)
            {
                count++;
            }
            i++;
        } while (i < (s32)n);
    }
    return s->unk10[count];
}

void func_80057E38(Handle *h, u32 idx, s32 val)
{
    s32 vals[0x24];
    s32 count;
    s32 i;
    s32 j;
    s32 v;

    if (h == 0 || idx >= 0x24)
    {
        return;
    }
    if (h->unk10 != 0 && (((u32 *)h->unk10)[-1] & 0xFF000000) != 0xAA000000)
    {
        return;
    }
    count = 0;
    vals[idx] = val;
    for (i = 0; i < 0x24; i++)
    {
        if (i != idx)
        {
            vals[i] = func_80057D9C(h, i);
        }
        if (vals[i] != 0)
        {
            count++;
        }
    }
    h->bits[0] = 0;
    h->bits[1] = 0;
    h->bits[2] = 0;
    h->bits[3] = 0;
    h->bits[4] = 0;
    if (h->unk10 != 0)
    {
        func_8009BD9C(h->unk10);
    }
    h->unk10 = 0;
    if (count != 0)
    {
        h->unk10 = func_8009BD2C(count * 4, 0, 1);
        j = 0;
        for (i = 0; i < 0x24; i++)
        {
            v = vals[i];
            if (v != 0)
            {
                h->unk10[j] = v;
                h->bits[i / 8] |= 1 << (i & 7);
                j++;
            }
        }
    }
}

void func_80057FB4(Handle *slot)
{
    s32 *p;

    if (slot != 0)
    {
        p = slot->unk10;
        slot->bits[0] = 0;
        slot->bits[1] = 0;
        slot->bits[2] = 0;
        slot->bits[3] = 0;
        slot->bits[4] = 0;
        if (p != 0)
        {
            func_8009BD9C(p);
        }
        slot->unk10 = 0;
    }
}

void func_80058004(void)
{
}

void func_8005800C(void)
{
}

void func_80058014(void)
{
}

void func_8005801C(void)
{
}

extern char D_800CCF70[];
extern char D_800CCF78[];
extern char D_800CCF80[];
extern char D_800CCF88[];
extern s32 func_8009B540();
extern s32 func_8009B56C();
extern s32 func_8009C24C(void *h, void *prev, void *next, void *c);
extern s32 func_80052C6C();
extern s32 func_80052BB8();
extern void func_80062E50(s32 a, s32 b, s32 c);
extern s32 func_8006888C(LinkLv *lv, s32 x, s32 z);

/* Streams in a slice of the level's items around the camera each frame. */
#ifdef NON_MATCHING
/* Matches but for the operand order of one add in the grid cell address. */
void func_80058024(LinkLv *lv)
{
    Handle *h;
    s32 limit;
    s32 low;
    s32 busy;
    List *list;
    s32 heavy;
    s32 n;
    u8 *name;
    s32 mem;
    s32 thr;
    s32 total;
    s32 e;
    s32 k;
    s32 r;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    Body *b;
    s32 near;
    s32 gx;
    s32 gz;
    Handle *t;

    heavy = 0;
    if (lv == NULL || D_800CDC6C == NULL)
    {
        return;
    }
    if (lv != (LinkLv *)D_800CDC6C && lv != (LinkLv *)D_800CDC6C->unk14)
    {
        return;
    }
    if (lv->unk84 != 1 || D_800CDC9C->unk260 != -1)
    {
        return;
    }
    if (lv->list == NULL || D_800CDC9C->unk60 - lv->unk80 < 2)
    {
        return;
    }
    list = lv->list;
    if (lv->cur == NULL && lv->unk78 < 25)
    {
        if (lv->unk12C != 0 && lv->unk98 > 0 && lv->unk94 == 0)
        {
            e = func_80062D60(D_800CDC9C, D_800CCF70, D_800CCF78, 0);
            if (e != 0)
            {
                func_80062E50(e, 1, lv->unk78);
            }
            lv->unk94 = -1;
        }
        else if (lv->unk94 != -1)
        {
            lv->unk94 = 0;
        }
    }
    if (D_800CDC9C->unk60 - lv->unk80 < 20)
    {
        limit = 2000;
        lv->cur = list->head;
        lv->unk94 = 0;
    }
    else
    {
        limit = list->count / 15 + 1;
    }
    if (list == NULL || list->head == NULL)
    {
        return;
    }
    if (lv->cur == NULL)
    {
        lv->cur = list->head;
    }
    mem = func_8009B56C();
    low = mem < 0x1D4C0;
    thr = 0x3D090;
    if (D_800CDC6C != NULL && D_800CDC6C->unk14 == NULL && D_800CDC6C->unk12C == 0)
    {
        thr = 0x55730;
    }
    total = func_8009B540();
    if (thr < mem || (mem > 0x1D4C0 && total - (total >> 3) < mem))
    {
        heavy = 1;
    }
    if (thr < mem || func_8009B540() < mem + 0x1000)
    {
        heavy = 1;
    }
    func_80052A40();
    busy = 0;
    if (func_80052C6C() != 0 ||
        (D_800CCE34 != NULL && (*(s32 *)(D_800CCE34 + 0x28) != 0 || *(s32 *)(D_800CCE34 + 4) != 2)) ||
        func_80052BB8() != 0 || D_800CDC9C->unk60 < 20)
    {
        busy = 1;
    }
    for (n = 0; lv->cur != NULL && n < limit; n++)
    {
        h = lv->cur;
        name = (u8 *)D_801FC458[h->sym].name;
        if (lv->unk94 >= 0 && h->unk14 != 0x7FFFFFFF && h->unkA == 1)
        {
            lv->unk94++;
        }
        if (strncmp((char *)name, D_800CCF80, 5) != 0 && strncmp((char *)name, D_800CCF88, 4) != 0)
        {
            if (!busy && (((n & 7) == (D_800CDC9C->unk60 & 7) && heavy != 1) || low))
            {
                heavy = func_8009C24C(&h, h->prev != NULL ? &h->prev->next : NULL,
                                      h->next != NULL ? (void *)h->next : (void *)&list->head,
                                      h->unk18 != 0 ? (void *)(h->unk18 + 0x50) : NULL);
                lv->cur = h;
                if (h->unk10 != NULL)
                {
                    func_8009C24C(&h->unk10, NULL, NULL, NULL);
                }
            }
            if ((u8)(name[0] - 'A') < 26 && h->unk1F == 0 &&
                ((k = func_80057D9C(h, 0xB)) == 0 || lv->seen[k] != 0 || D_800CDC9C->unk470 != 0) &&
                h->unk14 <= D_800CDC9C->unk170)
            {
                r = h->unk1C;
                x = func_80057D9C(h, 0);
                y = func_80057D9C(h, 1);
                z = func_80057D9C(h, 2);
                b = D_800CDC9C->unk54;
                dx = x - b->unk1F4;
                if (dx < 0)
                {
                    dx = b->unk1F4 - x;
                }
                dy = y - b->unk1F8;
                if (dy < 0)
                {
                    dy = b->unk1F8 - y;
                }
                dz = z - b->unk1FC;
                if (dz < 0)
                {
                    dz = b->unk1FC - z;
                }
                if (D_800CDC9C->unk320 != 0 || dx * dx + dz * dz > 999999 || b->unk1F8 - 2500 >= y ||
                    y + 500 >= b->unk1F8)
                {
                    if (r >= dx && r >= dy && r >= dz)
                    {
                        if (h->unk1E != 0)
                        {
                            near = 1;
                            r -= 400;
                        }
                        else
                        {
                            near = 0;
                            r -= 1000;
                        }
                        if (dx * dx + dy * dy + dz * dz < r * r)
                        {
                            gx = (func_80057D9C(h, 0) + lv->unk68 - lv->src->x0) / lv->src->sx;
                            gz = (func_80057D9C(h, 2) + lv->unk70 - lv->src->z0) / lv->src->sz;
                            if (gz >= 0 && gx >= 0 && gx <= lv->src->w && gz <= lv->src->d &&
                                ((lv->cells + gx * 4 + gz * lv->src->w * 4)[3] == 4 || func_8006888C(lv, gx, gz) != 0 ||
                                 near))
                            {
                                if (!near || name[0] != 'B' || name[1] != 'O' || name[2] != 'X' ||
                                    (t = func_80055698(list, h)) == NULL || t->unk18 != 0)
                                {
                                    if (name[0] != 'K' || name[1] != 'F' || name[2] != 'C' || func_8009B56C() > 0x23667)
                                    {
                                        func_80054390(h, lv);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        lv->cur = h->prev;
    }
    func_800516DC(0);
}
#else
INCLUDE_ASM(BLASTO_ASM "/levgrid", func_80058024);
#endif

s32 func_800588EC(void)
{
    Actor *lv = (Actor *)ARG(0);

    script->result = 0;
    if (lv != 0 && lv != (Actor *)-1)
    {
        if (lv->unk50 != 0)
        {
            script->result = func_80057D9C(lv->unk50, ARG(1));
        }
    }
    return 2;
}

s32 func_80058944(void)
{
    Actor *lv = (Actor *)ARG(0);

    if (lv != 0 && lv != (Actor *)-1)
    {
        if (lv->unk50 != 0)
        {
            func_80057E38(lv->unk50, ARG(1), ARG(2));
        }
    }
    return 2;
}

void func_8005899C(void)
{
}

void func_800589A4(void)
{
}

void func_800589AC(void)
{
}

void func_800589B4(void)
{
}

void func_800589BC(void)
{
}

void func_800589C4(void)
{
}

Handle *func_800589CC(void *a, s32 b)
{
    u8 *o;
    s32 n;
    Tree *t;
    s32 x;
    s32 y;

    o = a;
    n = 0;
    t = NULL;
    x = 0;
    y = 0;
    switch (b)
    {
        case 0:
            return *(Handle **)(o + 0x114);
        case 1:
            n = *(s32 *)(o + 0x118);
            x = *(s16 *)(o + 0x126);
            y = *(s16 *)(o + 0x12E);
            t = *(Tree **)(o + 0x138);
            break;
        case 2:
            n = *(s32 *)(o + 0x11C);
            x = *(s16 *)(o + 0x128);
            y = *(s16 *)(o + 0x130);
            t = *(Tree **)(o + 0x13C);
            break;
        case 3:
            n = *(s32 *)(o + 0x120);
            x = *(s16 *)(o + 0x12A);
            y = *(s16 *)(o + 0x132);
            t = *(Tree **)(o + 0x140);
            break;
        case 4:
            n = *(s32 *)(o + 0xD8);
            x = *(s16 *)(o + 0x126);
            y = *(s16 *)(o + 0x12E);
            t = *(Tree **)(o + 0x138);
            break;
    }
#ifdef PLATFORM_PC
    /* A body keeps the triangle under it either as a level-grid key (cell
     * and offset, a positive number) or, for a moving object's triangle,
     * as a pointer, negative on the PS1 (0x80xxxxxx). PC pointers are
     * positive, so a pad's triangle was looked up as a key and gave some
     * other triangle, often a hurting one. On PC func_80059A3C sets the
     * top bit of its keys instead; pointers stay below 2 GB. */
    if (n < 0)
#else
    if (n > 0)
#endif
    {
        n = func_80058A8C(t, x, y, n);
    }
    return (Handle *)n;
}
s32 func_80058A8C(Tree *t, s32 x, s32 y, s32 off)
{
    s32 r = 0;
    u8 *e;

    if (t == 0)
    {
        if (*(u32 *)((u8 *)D_800CDC9C + 0x48C) & 8)
        {
            func_8009B3A0();
        }
        return 0;
    }
    if (x < 0 || y < 0)
    {
        return 0;
    }
    if (x >= *(s32 *)t->unk20)
    {
        return 0;
    }
    e = func_8006CA64(x, y, t);
    if (e != 0 && *(s16 *)(e + 0x24) == x && *(s16 *)(e + 0x28) == y && *(s16 *)(e + 0x24) >= 0 &&
        *(s16 *)(e + 0x28) >= 0)
    {
        r = *(s32 *)e + (off & 0xFFFF);
    }
    return r;
}

s32 func_80058B94(void)
{
    return 1;
}

void func_80058B9C(Body *b, s32 *lo, s32 *hi)
{
    lo[0] = b->unk1F4 - ((s16)b->unk204 >> 1);
    hi[0] = b->unk1F4 + ((s16)b->unk204 >> 1);
    lo[1] = b->unk1F8 - b->unk206 + b->unk20E;
    hi[1] = b->unk1F8 + b->unk20E;
    lo[2] = b->unk1FC - ((s16)b->unk204 >> 1);
    hi[2] = b->unk1FC + ((s16)b->unk204 >> 1);
}

void func_80058C2C(Body *b, s32 *lo, s32 *hi)
{
    s32 d;
    s32 e;
    s32 f;

    lo[0] = b->unk1F4 - ((s16)b->unk204 >> 1);
    hi[0] = b->unk1F4 + ((s16)b->unk204 >> 1);
    d = b->unk224;
    if (d > 0)
    {
        hi[0] += d;
    }
    else
    {
        lo[0] += d;
    }
    lo[1] = b->unk1F8 - b->unk206 + b->unk20E;
    hi[1] = b->unk1F8 + b->unk20E;
    e = b->unk228;
    if (e > 0)
    {
        hi[1] += e;
    }
    else
    {
        lo[1] += e;
    }
    lo[2] = b->unk1FC - ((s16)b->unk204 >> 1);
    hi[2] = b->unk1FC + ((s16)b->unk204 >> 1);
    f = b->unk22C;
    if (f > 0)
    {
        hi[2] += f;
    }
    else
    {
        lo[2] += f;
    }
}

Body *func_80058D3C(void)
{
    Body *b;

    b = D_800CDC9C->unk48;
    D_800CDD30 = 0;
    D_800CDE00 = 0;
    for (; b != 0; b = b->next)
    {
        if (b->unk470 != 0)
        {
            b->unk114 = 0;
        }
        else
        {
            if (b->unk114 & 0x01000000)
            {
                b->unk114 = (b->unk114 & 0xFE000000) | 2;
            }
            else
            {
                b->unk114 &= 0x7800;
            }
            if (b->unk482 == 0 || (b->unk110 & 0x120C))
            {
                if (b->unk110 & 0xFFFF6FEA)
                {
                    D_801F4688[D_800CDE00++] = b;
                }
                if (b->unk110 & ~0x38)
                {
                    D_801F3BE8[D_800CDD30++] = b;
                }
                if (D_800CDE00 >= 0x40)
                {
                    D_800CDE00 = 0x3F;
                }
                if (D_800CDD30 >= 0x40)
                {
                    D_800CDD30 = 0x3F;
                }
            }
        }
    }
    return b;
}

Body *func_80058E7C(void)
{
    Body *b;

    for (b = D_800CDC9C->unk48; b != 0; b = b->next)
    {
        b->unk214 = b->unk1F4 - b->unk1E4;
        b->unk218 = b->unk1F8 - b->unk1E8;
        b->unk21C = b->unk1FC - b->unk1EC;
        b->unk1E4 = b->unk1F4;
        b->unk1E8 = b->unk1F8;
        b->unk1EC = b->unk1FC;
    }
    return b;
}

Body *func_80058EF8(Body *a, Body *b, ColCB cb, s32 idx)
{
    u8 pad[0x20];
    VECTOR lo;
    VECTOR hi;
    s32 pos[3];
    s32 push;
    Body *ret;
    s32 hits;
    s32 axis;
    s32 best;
    s32 d0;
    s32 d1;
    s32 canPush;
    s32 abest;

    push = 1;
    ret = NULL;
    if (idx >= 0)
    {
        s32 *p;
        s32 *q;

        if (((s32(*)(s32, s32 *, s32 *))func_80058B94)(idx, (s32 *)&lo, (s32 *)&hi) == 0)
        {
            return NULL;
        }
        q = D_801F44B0[0].pos;
        p = (s32 *)((u8 *)q + idx * 0x2C);
        pos[0] = p[0];
        pos[1] = p[1];
        pos[2] = p[2];
    }
    else
    {
        func_80058B9C(b, (s32 *)&lo, (s32 *)&hi);
        if (cb != NULL)
        {
            push = cb(a, b, 1);
        }
        else
        {
            push = 0;
        }
        pos[0] = a->unk1F4;
        pos[1] = a->unk1F8;
        pos[2] = a->unk1FC;
    }

    hits = 0;
    axis = 0;
    best = 0x3FFFFFFF;

    d0 = hi.vy - D_801F86B0.vy;
    if (d0 > 0)
    {
        d1 = lo.vy - D_801F86C0.vy;
        if (d1 < 0)
        {
            if (b->unk110 & 0xC00)
            {
                if (abs(best) > d0)
                {
                    best = d0;
                    axis = 2;
                }
                if (abs(best) > -d1)
                {
                    best = d1;
                    axis = 2;
                }
            }
            hits++;
        }
    }

    d0 = hi.vx - D_801F86B0.vx;
    if (d0 > 0)
    {
        d1 = lo.vx - D_801F86C0.vx;
        if (d1 < 0)
        {
            if (abs(best) > d0)
            {
                best = d0;
                axis = 1;
            }
            if (abs(best) > -d1)
            {
                best = d1;
                axis = 1;
            }
            hits++;
        }
    }

    d0 = hi.vz - D_801F86B0.vz;
    if (d0 > 0)
    {
        d1 = lo.vz - D_801F86C0.vz;
        if (d1 < 0)
        {
            if (abs(best) > d0)
            {
                best = d0;
                axis = 3;
            }
            if (abs(best) > -d1)
            {
                best = d1;
                axis = 3;
            }
            hits++;
        }
    }

    if (hits == 3)
    {
        canPush = 1;
        abest = abs(best);
        best /= 2;
        if (a == (Body *)D_800CDC9C->unk54)
        {
            canPush = *(s16 *)((u8 *)D_800CDC9C + 0x4E0) != 2;
        }
        if (*(s32 *)((u8 *)a + 0x11C) != 0 || (*(s32 *)((u8 *)a + 0x114) & 0x7000))
        {
            canPush = 0;
        }
        switch (axis)
        {
            case 1:
                if (push != 0 && abs(D_801F4390.vx) < abest && canPush != 0)
                {
                    D_801F4390.vx = best < 0 ? best - 1 : best + 1;
                    *(s32 *)((u8 *)a + 0x114) |= 8;
                }
                if (best > 0)
                {
                    *(s32 *)((u8 *)a + 0x114) |= 0x40;
                }
                break;
            case 2:
                if (*(s32 *)((u8 *)a + 0x118) == 0 && push != 0 && abs(D_801F4390.vy) < abest)
                {
                    D_801F4390.vy = best;
                }
                if (best > 0)
                {
                    *(s32 *)((u8 *)a + 0x114) |= 0x80;
                }
                if ((b->unk110 & 0xC00) && b->unk218 >= 0x3D && b->unk1E8 < a->unk1F8 &&
                    (*(s32 *)((u8 *)a + 0x114) & 0x80) && *(void **)((u8 *)b + 0x64) != NULL &&
                    *(s32 *)(*(u8 **)((u8 *)b + 0x64) + 0x58) != 0)
                {
                    *(s32 *)((u8 *)a + 0x114) |= 0x01000020;
                }
                break;
            case 3:
                if (push != 0 && abs(D_801F4390.vz) < abest && canPush != 0)
                {
                    D_801F4390.vz = best < 0 ? best - 1 : best + 1;
                    *(s32 *)((u8 *)a + 0x114) |= 8;
                }
                if (best > 0)
                {
                    *(s32 *)((u8 *)a + 0x114) |= 0x100;
                }
                break;
        }
        if (D_801F4390.vy < 0)
        {
            *(s32 *)((u8 *)a + 0x114) |= 0x400;
        }
        if (cb != NULL)
        {
            cb(a, b, 0);
        }
        ret = b;
    }
    return ret;
}

s32 func_80059444(s32 a, s32 b)
{
    s32 i;
    s32 r;
    s32 ret = 0;
    Tree *t;
    u8 pad[0x20];

    for (i = 0; i < 16; i++)
    {
        t = D_801F44B0[i].obj;
        if (t != 0)
        {
            if (!(D_801F44B0[i].flags & 2))
            {
                r = (s32)func_80058EF8((Body *)a, (Body *)t, (ColCB)b, i);
                if (r != 0)
                {
                    ret = r;
                }
            }
            if (t->unk470 != 0)
            {
                D_801F44B0[i].obj = 0;
            }
        }
    }
    return ret;
}

s32 func_80059524(Body *self, s32 unused, s32 b)
{
    s32 r = 0;
    s32 n;
    s32 i;
    Body **arr;
    Body *cur;
    u8 pad[0x50];
    s32 bb = b;

    if (self->unk110 & 1)
    {
        arr = D_801F4688;
        n = D_800CDE00;
    }
    else
    {
        arr = D_801F3BE8;
        n = D_800CDD30;
    }
    for (i = 0, cur = arr[0]; i < n; i++, cur = arr[i])
    {
        if (cur != self && self->unk470 == 0)
        {
            r = (s32)func_80058EF8(self, cur, (ColCB)bb, -1);
        }
    }
    return r;
}

void func_800595F4(Face *f)
{
    s32 n = 0;
    s32 b;

    f->x >>= 3;
    f->y >>= 3;
    f->z >>= 3;
    b = (abs(f->y) < 2) ^ 1;
    f->bits &= 0xFFFC;
    if (abs(f->x) >= 2 || abs(f->z) >= 2)
    {
        b |= 2;
    }
    f->bits |= b;
    if ((f->flags & 0x100) && (f->flags >> 10) == 0)
    {
        f->bits &= 0xFFFC;
    }
    if (f->ax == f->bx && f->ax == f->cx)
    {
        n++;
    }
    if (f->ay == f->by && f->ay == f->cy)
    {
        n++;
    }
    if (f->az == f->bz && f->az == f->cz)
    {
        n++;
    }
    if (n >= 2)
    {
        f->flags |= 0x100;
    }
    n = 0;
    if (f->ax == f->bx && f->ay == f->by)
    {
        n = f->az == f->bz;
    }
    if (f->bx == f->cx && f->by == f->cy && f->bz == f->cz)
    {
        n = 1;
    }
    if (f->ax == f->cx && f->ay == f->cy && f->az == f->cz)
    {
        n = 1;
    }
    if (n != 0)
    {
        f->flags |= 0x100;
    }
}

void func_80059824(Body *a, Body *b)
{
    s32 n;

    D_800CDD88 = 0;
    if (a->unk24 == 0 && b != 0)
    {
        do
        {
            if (b != a && b->unk47C == 0)
            {
                if (b->unk64 != 0 && b->unk64->unk58 != 0 && b->unk24 == 0 && b->unk470 == 0)
                {
                    if (func_80041AA4(&b->unk1F4, &a->unk1F4) < (b->unk20A + a->unk20A) * (b->unk20A + a->unk20A) +
                                                                    a->unk214 * a->unk214 + a->unk218 * a->unk218 +
                                                                    a->unk21C * a->unk21C + b->unk214 * b->unk214 +
                                                                    a->unk218 * a->unk218 + b->unk21C * b->unk21C)
                    {
                        n = D_800CDD88;
                        if (n < 0x20)
                        {
                            D_800CDD88 = n + 1;
                            D_801F4310[n] = (s32)b;
                        }
                        else
                        {
                            func_8009B3A0();
                        }
                    }
                }
            }
            b = b->next;
        } while (b != 0);
    }
}

s32 func_8005999C(s32 *a, s32 *b, s16 *m, s16 *out)
{
    out[0] = (a[0] * m[0] + a[1] * m[1] + a[2] * m[2]) >> 12;
    out[1] = (b[0] * m[0] + b[1] * m[1] + b[2] * m[2]) >> 12;
    return 1;
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation, stack layout and branch layout of the cell checks. */
#include <inline_c.h>

extern s32 D_800CDEF4;
extern s32 D_800CDEF8;
s32 func_8005A940(s32 *dir, s32 *out, s16 *p, s16 *tri);
extern s32 D_800CDD38;
extern s16 D_800BFE54[];
extern s32 D_801F43A0[];
extern s32 D_801F43A4;
extern s32 D_801F43A8;
extern s32 D_801F43AC;
extern s32 D_801F43B0;
extern s32 D_801F43B4;
extern s32 D_801F43B8;
extern s32 D_801F43BC;
extern u8 *D_800CCF98;
extern s32 D_800CDC24;
extern s32 D_800CDC28;
extern s32 D_800CDD64;
extern s32 D_800CDD7C;
extern s32 D_800CDD84;
extern s32 D_800CDE04;
extern s32 func_80080D58(s32 kind, s32 id, u8 *who, s32 d);
extern void func_80062540(s32 a, s32 b, s32 c, s32 *d, s32 e);

#define RCS(t, off)    (*(t *)(SCRATCHPAD_ADDR(0) + (off)))
#define RCG(g, t, off) (*(t *)((u8 *)(g) + (off)))
#define RCDIM(g, i)    (RCG(g, s32 *, 0x20)[i])

Face *func_80059A3C(VECTOR *pos, VECTOR *dir, s32 kind, s32 check)
{
    VECTOR base;
    u8 *bestTri;
    u8 *bestGrid;
    u8 *bestCell;
    s32 key;
    u8 *mesh;
    u8 *tri;
    u8 *cell;
    u8 *g;
    s32 cx;
    s32 cz;
    s32 cx2;
    s32 cz2;
    s32 grids;
    s32 outside;
    s32 cells;
    s32 k;
    s32 mask;
    s32 pass;
    s32 n;
    s32 i;
    s32 stride;
    s32 lo;
    s32 hi;
    s32 fl;
    s32 skip;
    s32 r;
    s32 dist;

    bestCell = NULL;
    bestGrid = NULL;
    key = 0;
    bestTri = NULL;
    outside = 0;
    D_801F43B8 = check;
    D_801F43BC = 0x3FFFFFFF;
    if (D_800CDD38 != 0 && func_8006CA64(D_800CDC24, D_800CDC28, (Tree *)D_800CDE04) == NULL)
    {
        D_800CDD38 = 0;
    }
    grids = 0;
    D_800CDD84 = 0x40;
    for (g = (u8 *)D_800CDC6C; g != NULL; g = RCG(g, u8 *, 0x14))
    {
        pos->vx += RCG(g, s32, 0x68);
        pos->vy += RCG(g, s32, 0x6C);
        pos->vz += RCG(g, s32, 0x70);
        if (RCG(g, s32, 0x84) != 1 || RCG(g, s32, 0x88) == 0)
        {
            goto next;
        }
        cx = (pos->vx - RCDIM(g, 3)) / RCDIM(g, 6);
        cz = (pos->vz - RCDIM(g, 5)) / RCDIM(g, 8);
        cx2 = (pos->vx + dir->vx - RCDIM(g, 3)) / RCDIM(g, 6);
        cz2 = (pos->vz + dir->vz - RCDIM(g, 5)) / RCDIM(g, 8);
        grids++;
        if (RCDIM(g, 3) >= pos->vx || pos->vx >= RCDIM(g, 3) + RCDIM(g, 0) * RCDIM(g, 6) || RCDIM(g, 5) >= pos->vz ||
            pos->vz >= RCDIM(g, 5) + RCDIM(g, 2) * RCDIM(g, 8))
        {
            outside++;
            goto next;
        }
        cells = 1;
        if (func_8006CA64(cx, cz, (Tree *)g) != func_8006CA64(cx2, cz2, (Tree *)g))
        {
            cells = 2;
        }
        for (k = 0; k < cells; k++)
        {
            if (k == 0)
            {
                RCS(s32, 0x10) = (pos->vx - RCDIM(g, 3)) % RCDIM(g, 6);
                RCS(s32, 0x14) = pos->vy;
                RCS(s32, 0x18) = (pos->vz - RCDIM(g, 5)) % RCDIM(g, 8);
                cell = func_8006CA64(cx, cz, (Tree *)g);
            }
            else
            {
                RCS(s32, 0x10) = (pos->vx - RCDIM(g, 3)) % RCDIM(g, 6) + (cx - cx2) * RCDIM(g, 6);
                RCS(s32, 0x14) = pos->vy;
                RCS(s32, 0x18) = (pos->vz - RCDIM(g, 5)) % RCDIM(g, 8) + (cz - cz2) * RCDIM(g, 8);
                cx = cx2;
                cz = cz2;
                cell = func_8006CA64(cx, cz, (Tree *)g);
            }
            if (*(s32 *)(RCG(g, u8 *, 0x34) + (cz * RCDIM(g, 0) + cx) * 12 + 4) < 0x61)
            {
                D_800CDD84 = 0;
                continue;
            }
            if (cell == NULL || *(s16 *)(cell + 0x24) != cx || *(s16 *)(cell + 0x28) != cz ||
                RCG(g, u8 *, 0x24)[(cz * RCDIM(g, 0) + cx) * 4 + 3] != 4 || *(u8 **)cell == NULL)
            {
                continue;
            }
            D_800CDD84 = 0;
            mesh = *(u8 **)cell + 0x60;
            switch (kind)
            {
                case 1:
                case 32:
                default:
                    mask = 3;
                    break;
                case 4:
                case 8:
                    mask = 1;
                    break;
                case 3:
                case 16:
                    mask = 2;
                    break;
            }
            RCS(s16, 0x30) = RCS(s32, 0x10);
            RCS(s16, 0x32) = RCS(s32, 0x14);
            RCS(s16, 0x34) = RCS(s32, 0x18);
            RCS(s16, 0x36) = RCS(s32, 0x10) + dir->vx;
            RCS(s16, 0x38) = RCS(s32, 0x14) + dir->vy;
            RCS(s16, 0x3A) = RCS(s32, 0x18) + dir->vz;
            gte_SetLightMatrix((MATRIX *)SCRATCHPAD_ADDR(0x30));
            if (D_800CDD38 == 0)
            {
                tri = mesh;
                D_800CDEF4 = (RCDIM(g, 3) + cx * RCDIM(g, 6) + 0x100000) & 0x3FFF;
                D_800CDEF8 = (RCDIM(g, 5) + cz * RCDIM(g, 8) + 0x100000) & 0x3FFF;
                pass = 0;
            }
            else
            {
                tri = (u8 *)D_800CDD38;
                pass = -1;
                D_800CDEF4 = (RCDIM(g, 3) + D_800CDC24 * RCDIM(D_800CDE04, 6) + 0x100000) & 0x3FFF;
                D_800CDEF8 = (RCDIM(g, 5) + D_800CDC28 * RCDIM(D_800CDE04, 8) + 0x100000) & 0x3FFF;
            }
            D_800CDD38 = 0;
            if (dir->vy < 0)
            {
                lo = RCS(s32, 0x14) + dir->vy - 0xA8C;
                hi = RCS(s32, 0x14) + 0xA8C;
            }
            else
            {
                lo = RCS(s32, 0x14) - 0xA8C;
                hi = RCS(s32, 0x14) + dir->vy + 0xA8C;
            }
            for (; pass < 8; pass++)
            {
                if (pass >= 0)
                {
                    stride = D_800BFE54[pass];
                    if (pass & 1)
                    {
                        if ((pass >> 1) == 1)
                        {
                            n = *(s16 *)(cell + 0xE);
                        }
                        else if ((pass >> 1) == 3)
                        {
                            n = *(s16 *)(cell + 0x10);
                        }
                        else if ((pass >> 1) == 17)
                        {
                            n = *(s16 *)(cell + 0x12);
                        }
                        else
                        {
                            n = 0;
                        }
                    }
                    else
                    {
                        if ((pass >> 1) == 1)
                        {
                            n = *(s16 *)(cell + 0x8);
                        }
                        else if ((pass >> 1) == 3)
                        {
                            n = *(s16 *)(cell + 0xA);
                        }
                        else if ((pass >> 1) == 17)
                        {
                            n = *(s16 *)(cell + 0xC);
                        }
                        else
                        {
                            n = 0;
                        }
                    }
                }
                else
                {
                    n = 1;
                    stride = 0;
                }
                for (i = 0; i < n - 8; i += 8)
                {
                    if (*(s16 *)(tri + stride * 8 + 0xA) >= lo)
                    {
                        break;
                    }
                    tri += stride * 8;
                }
                for (; i < n; i++, tri += stride)
                {
                    if (hi < *(s16 *)(tri + 0xA))
                    {
                        tri += (n - i) * stride;
                        break;
                    }
                    gte_ldv0(tri);
                    gte_llv0();
                    if (!(*(s16 *)(tri + 6) & mask))
                    {
                        continue;
                    }
                    gte_stsv((SVECTOR *)SCRATCHPAD_ADDR(0));
                    if ((s16)(RCS(s16, 0x02) -= *(u16 *)(tri + 6)) < 0 ||
                        (s16)(RCS(s16, 0x00) -= *(u16 *)(tri + 6)) > 0)
                    {
                        skip = (*(u16 *)(tri + 0x1E) & 0xF0) >> 4;
                        i += skip;
                        tri += skip * stride * 0x2C;
                        continue;
                    }
                    if (func_8005A940((s32 *)dir, (s32 *)SCRATCHPAD_ADDR(0x20), (s16 *)SCRATCHPAD_ADDR(0), (s16 *)tri) == 0)
                    {
                        continue;
                    }
                    fl = *(u16 *)(tri + 0xE);
                    if (!(fl & 0x100) && (fl & 0xF) != 0xE && !(kind == 1 && (fl & 0x10)))
                    {
                        if ((fl & 0xF) == 5)
                        {
                            RCS(s16, 0x38) = RCS(s32, 0x24);
                            D_800CDD7C = (s16)RCS(s32, 0x24) - RCS(s32, 0x14);
                        }
                        else
                        {
                            RCS(s16, 0x36) = RCS(s32, 0x20);
                            dir->vx = (s16)RCS(s32, 0x20) - RCS(s32, 0x10);
                            RCS(s16, 0x38) = RCS(s32, 0x24);
                            dir->vy = (s16)RCS(s32, 0x24) - RCS(s32, 0x14);
                            RCS(s16, 0x3A) = RCS(s32, 0x28);
                            dir->vz = (s16)RCS(s32, 0x28) - RCS(s32, 0x18);
                            gte_SetLightMatrix((MATRIX *)SCRATCHPAD_ADDR(0x30));
                            D_800CDC24 = cx;
                            D_800CDC28 = cz;
                            D_800CDE04 = (s32)g;
                            D_800CCF98 = g;
                            key = (cx << 16) + (cz << 24) + (s32)tri - *(s32 *)cell;
#ifdef PLATFORM_PC
                            /* see func_800589CC */
                            key |= (s32)0x80000000;
#endif
                        }
                    }
                    if (D_800CDD64 == 0)
                    {
                        continue;
                    }
                    fl = *(u16 *)(tri + 0xE);
                    if ((fl & 0x100) && kind == 1)
                    {
                        continue;
                    }
                    if (((s16)fl >> 10) == 0)
                    {
                        continue;
                    }
                    r = func_80080D58((s16)fl >> 10, *(u8 *)(tri + 0x16), NULL, 0);
                    if (r == 0)
                    {
                        continue;
                    }
                    dist = RCS(s16, 0x00);
                    if (dist < 0)
                    {
                        dist = -dist;
                    }
                    if (dist < D_801F43BC)
                    {
                        bestTri = tri;
                        bestCell = cell;
                        bestGrid = g;
                        D_801F43B4 = r;
                        D_801F43BC = dist;
                        D_801F43A0[0] = *(u16 *)(tri + 0x16) >> 8;
                    }
                }
                if (pass == -1)
                {
                    if (key != 0)
                    {
                        k = cells;
                        pass = 40;
                    }
                    else
                    {
                        tri = mesh;
                        D_800CDEF4 = (RCDIM(g, 3) + cx * RCDIM(g, 6) + 0x100000) & 0x3FFF;
                        D_800CDEF8 = (RCDIM(g, 5) + cz * RCDIM(g, 8) + 0x100000) & 0x3FFF;
                    }
                }
            }
        }
next:
        pos->vx -= RCG(g, s32, 0x68);
        pos->vy -= RCG(g, s32, 0x6C);
        pos->vz -= RCG(g, s32, 0x70);
    }
    if (grids == outside)
    {
        D_800CDD84 = 0;
    }
    if (D_801F43BC < 0x3FFFFFFF)
    {
        if (key != 0)
        {
            D_801F43A4 = pos->vx + dir->vx;
            D_801F43A8 = pos->vy + dir->vy;
            D_801F43AC = pos->vz + dir->vz;
        }
        else
        {
            base.vx =
                ((RCDIM(bestGrid, 3) + *(s16 *)(bestCell + 0x24) * RCDIM(bestGrid, 6) + 0x100000) & ~0x3FFF) - 0x100000;
            base.vy = RCG(bestGrid, s32, 0x6C);
            base.vz =
                ((RCDIM(bestGrid, 5) + *(s16 *)(bestCell + 0x28) * RCDIM(bestGrid, 8) + 0x100000) & ~0x3FFF) - 0x100000;
            D_801F43A4 = base.vx + (*(s16 *)(bestTri + 0x8) + *(s16 *)(bestTri + 0x10) + *(s16 *)(bestTri + 0x18)) / 3;
            D_801F43A8 = base.vy + (*(s16 *)(bestTri + 0xA) + *(s16 *)(bestTri + 0x12) + *(s16 *)(bestTri + 0x1A)) / 3;
            D_801F43AC = base.vz + (*(s16 *)(bestTri + 0xC) + *(s16 *)(bestTri + 0x14) + *(s16 *)(bestTri + 0x1C)) / 3;
        }
        D_801F43B0 = D_800CCFA0;
        if (check != 0)
        {
            func_80062540(D_801F43B4, D_800CCFA0, kind, D_801F43A0, 5);
        }
    }
    return (Face *)key;
}
#else
INCLUDE_ASM(BLASTO_ASM "/levgrid", func_80059A3C);
#endif

s32 D_800CDEF4;
s32 D_800CDEF8;

s32 func_8005A940(s32 *dir, s32 *out, s16 *p, s16 *tri)
{
    s32 t;
    s32 n;
    s32 u;
    s32 v;
    s32 ou;
    s32 ov;
    s32 au;
    s32 bu;
    s32 cu;
    s32 av;
    s32 bv;
    s32 cv;
    s32 pu;
    s32 pv;
    s32 lim;
    s32 nx;
    s32 nz;

    t = abs(p[1]) + abs(p[0]);
    n = 0;
    if (t != 0)
    {
        t = (-p[0] << 12) / t;
    }
    out[0] = *(s32 *)SCRATCHPAD_ADDR(0x10) + ((dir[0] * t) >> 12);
    out[1] = *(s32 *)SCRATCHPAD_ADDR(0x14) + ((dir[1] * t) >> 12);
    out[2] = *(s32 *)SCRATCHPAD_ADDR(0x18) + ((dir[2] * t) >> 12);
    nx = tri[0];
    ou = tri[1];
    t = abs(nx);
    if (t > abs(ou))
    {
        nz = tri[2];
        if (abs(nz) < t)
        {
            u = 1;
            v = 2;
            ou = 0;
            ov = D_800CDEF8;
            t = nx;
        }
        else
        {
            u = 0;
            v = 1;
            ou = D_800CDEF4;
            ov = 0;
            t = nz;
        }
    }
    else
    {
        t = tri[2];
        if (abs(t) < abs(ou))
        {
            u = 2;
            t = ou;
            ou = D_800CDEF8;
            ov = D_800CDEF4;
            v = 0;
        }
        else
        {
            u = 0;
            v = 1;
            ou = D_800CDEF4;
            ov = 0;
        }
    }
    if (t > 0)
    {
        t = u;
        u = v;
        v = t;
        t = ou;
        ou = ov;
        ov = t;
    }
    lim = 0x1000;
    bu = tri[8 + u] - ou;
    au = tri[4 + u] - ou;
    t = bu - au;
    pv = out[v];
    av = tri[4 + v] - ov;
    bv = tri[8 + v] - ov;
    pu = out[u];
    if (t * (pv - av) + (av - bv) * (pu - au) <= lim)
    {
        n++;
    }
    cu = tri[12 + u] - ou;
    cv = tri[12 + v] - ov;
    if ((cu - bu) * (pv - bv) + (bv - cv) * (pu - bu) <= lim)
    {
        n++;
    }
    if ((au - cu) * (pv - cv) + (cv - av) * (pu - cu) <= lim)
    {
        n++;
    }
    if (n == 3)
    {
        t = abs(p[1]) + abs(p[0]);
        if (t != 0)
        {
            t = (-p[0] * 3950) / t;
        }
        out[0] = *(s32 *)SCRATCHPAD_ADDR(0x10) + ((dir[0] * t) >> 12);
        out[1] = *(s32 *)SCRATCHPAD_ADDR(0x14) + ((dir[1] * t) >> 12);
        out[2] = *(s32 *)SCRATCHPAD_ADDR(0x18) + ((dir[2] * t) >> 12);
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and branch layout (the switch is compiled as a jump
 * table in both). */
#include <inline_c.h>

extern s32 D_800CDEF4;
extern s32 D_800CDD38;
extern MATRIX D_800D2FB8;
extern MATRIX D_801F42F0;
extern s16 D_800BFE54[];
extern s32 D_801F43A0[];
extern s32 D_801F43A4;
extern s32 D_801F43A8;
extern s32 D_801F43AC;
extern s32 D_801F43B0;
extern s32 D_801F43B4;
extern s32 D_801F43BC;
extern s32 func_80080D58(s32 kind, s32 id, u8 *who, s32 d);
extern void func_80062540(s32 a, s32 b, s32 c, s32 *d, s32 e);

#define LGS(t, off) (*(t *)(SCRATCHPAD_ADDR(0) + (off)))

s32 func_8005AD00(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    VECTOR dir;
    SVECTOR v;
    u8 *hit;
    u8 *base;
    u8 *model;
    s32 mask;
    u8 *who;
    s32 *from;
    VECTOR *out;
    s32 pass;
    s32 n;
    s32 i;
    s32 stride;
    s32 r;
    s32 dist;
    u8 *tri;

    who = (u8 *)a;
    from = (s32 *)b;
    out = (VECTOR *)c;
    dir = *out;
    model = *(u8 **)(*(u8 **)(who + 0x64) + 0x58);
    hit = NULL;
    base = model + *(s32 *)(model + 0x74);
    if (base == NULL || *(s32 *)(model + 0x74) == 0)
    {
        return 0;
    }
    LGS(s32, 0x10) = from[0] - *(s32 *)(who + 0x1F4);
    LGS(s32, 0x14) = from[1] - *(s32 *)(who + 0x1F8);
    LGS(s32, 0x18) = from[2] - *(s32 *)(who + 0x1FC);
    PushMatrix();
    v.vx = *(s16 *)(who + 0x23C);
    v.vy = *(s16 *)(who + 0x23E);
    v.vz = *(s16 *)(who + 0x240);
    RotMatrixYXZ(&v, &D_800D2FB8);
    D_801F42F0.m[0][0] = D_800D2FB8.m[0][0];
    D_801F42F0.m[0][1] = D_800D2FB8.m[1][0];
    D_801F42F0.m[0][2] = D_800D2FB8.m[2][0];
    D_801F42F0.m[1][0] = D_800D2FB8.m[0][1];
    D_801F42F0.m[1][1] = D_800D2FB8.m[1][1];
    D_801F42F0.m[1][2] = D_800D2FB8.m[2][1];
    D_801F42F0.m[2][0] = D_800D2FB8.m[0][2];
    D_801F42F0.m[2][1] = D_800D2FB8.m[1][2];
    D_801F42F0.m[2][2] = D_800D2FB8.m[2][2];
    v.vx = LGS(s32, 0x10);
    v.vy = LGS(s32, 0x14);
    v.vz = LGS(s32, 0x18);
    ApplyMatrix(&D_801F42F0, &v, (VECTOR *)SCRATCHPAD_ADDR(0x10));
    v.vx = dir.vx;
    v.vy = dir.vy;
    v.vz = dir.vz;
    ApplyMatrix(&D_801F42F0, &v, &dir);
    LGS(s16, 0x30) = LGS(s32, 0x10);
    LGS(s16, 0x36) = LGS(s32, 0x10) + dir.vx;
    LGS(s16, 0x32) = LGS(s32, 0x14);
    LGS(s16, 0x34) = LGS(s32, 0x18);
    LGS(s16, 0x38) = LGS(s32, 0x14) + dir.vy;
    LGS(s16, 0x3A) = LGS(s32, 0x18) + dir.vz;
    gte_SetLightMatrix((MATRIX *)SCRATCHPAD_ADDR(0x30));
    mask = 3;
    D_800CDEF8 = 0;
    D_800CDEF4 = 0;
    if ((*(u16 *)(who + 0x240) | *(u16 *)(who + 0x23C) | *(u16 *)(who + 0x23E)) == 0)
    {
        switch (d)
        {
            case 1:
            case 32:
                mask = 3;
                break;
            case 4:
            case 8:
                if (*(s16 *)(who + 0x23C) == 0 && *(s16 *)(who + 0x240) == 0)
                {
                    mask = 1;
                }
                break;
            case 3:
            case 16:
                if (*(s16 *)(who + 0x23E) == 0)
                {
                    mask = 2;
                }
                break;
        }
    }
    tri = (u8 *)D_800CDD38;
    if (tri == NULL)
    {
        tri = base;
        pass = 0;
    }
    else
    {
        pass = -2;
    }
    for (; pass < 8; pass += 2)
    {
        if (pass >= 0)
        {
            n = ((s32 *)(model + 0x1C))[pass >> 1];
            stride = D_800BFE54[pass];
        }
        else
        {
            n = 1;
            stride = 0;
        }
        for (i = 0; i < n; i++, tri += stride)
        {
            if (!(*(s16 *)(tri + 6) & mask))
            {
                continue;
            }
            gte_ldv0(tri);
            gte_llv0();
            gte_stsv((SVECTOR *)SCRATCHPAD_ADDR(0));
            if ((s16)(LGS(s16, 0x02) -= *(u16 *)(tri + 6)) > 0 && (s16)(LGS(s16, 0x00) -= *(u16 *)(tri + 6)) < 0 &&
                func_8005A940((s32 *)&dir, (s32 *)SCRATCHPAD_ADDR(0x20), (s16 *)SCRATCHPAD_ADDR(0), (s16 *)tri) != 0)
            {
                if (!(*(u16 *)(tri + 0xE) & 0x100))
                {
                    LGS(s16, 0x36) = LGS(s32, 0x20);
                    dir.vx = (s16)LGS(s32, 0x20) - LGS(s32, 0x10);
                    LGS(s16, 0x38) = LGS(s32, 0x24);
                    dir.vy = (s16)LGS(s32, 0x24) - LGS(s32, 0x14);
                    LGS(s16, 0x3A) = LGS(s32, 0x28);
                    dir.vz = (s16)LGS(s32, 0x28) - LGS(s32, 0x18);
                    gte_SetLightMatrix((MATRIX *)SCRATCHPAD_ADDR(0x30));
                    hit = tri;
                    D_800CDC38 = (s32)who;
                }
                if ((*(s16 *)(tri + 0xE) >> 10) != 0 && D_800CCFA0 != *(s32 *)((u8 *)D_800CDC9C + 0x58))
                {
                    r = func_80080D58(*(s16 *)(tri + 0xE) >> 10, *(u8 *)(tri + 0x16), who, 0);
                    if (r != 0 && (!(*(u16 *)(tri + 0xE) & 0x100) || d != 1))
                    {
                        dist = LGS(s16, 0x00);
                        if (dist < 0)
                        {
                            dist = -dist;
                        }
                        if (dist < D_801F43BC)
                        {
                            D_801F43B4 = r;
                            D_801F43BC = dist;
                            D_801F43A0[0] = *(u16 *)(tri + 0x16) >> 8;
                        }
                    }
                }
            }
            if (pass == -2)
            {
                if (hit != NULL)
                {
                    i = n;
                    pass = 40;
                }
                else
                {
                    tri = base;
                }
            }
        }
    }
    if (D_801F43BC < 0x3FFFFFFF && e != 0)
    {
        D_801F43A4 = from[0] + dir.vx;
        D_801F43A8 = from[1] + dir.vy;
        D_801F43B0 = D_800CCFA0;
        D_801F43AC = from[2] + dir.vz;
        func_80062540(D_801F43B4, D_800CCFA0, d, D_801F43A0, 5);
    }
    if (hit != NULL)
    {
        v.vx = dir.vx;
        v.vy = dir.vy;
        v.vz = dir.vz;
        ApplyMatrix(&D_800D2FB8, &v, &dir);
        *out = dir;
    }
    PopMatrix();
    return (s32)hit;
}
#else
INCLUDE_ASM(BLASTO_ASM "/levgrid", func_8005AD00);
#endif

s32 func_8005B46C(s32 a, s32 b, s32 c, s32 d)
{
    s32 i;
    s32 ret = 0;
    s32 r;

    for (i = 0; i < D_800CDD88; i++)
    {
        r = func_8005AD00(D_801F4310[i], a, b, c, d);
        if (r != 0)
        {
            ret = r;
        }
    }
    return ret;
}

void func_8005B520(s16 x, s16 y, s16 z, s16 w, VECTOR *pos)
{
    MATRIX mat;
    SVECTOR rot;
    SVECTOR in;
    VECTOR out;

    rot.vx = x;
    rot.vy = y;
    in.vy = 0;
    in.vx = 0;
    in.vz = w;
    rot.vz = z;
    RotMatrixYXZ(&rot, &mat);
    PushMatrix();
    ApplyMatrix(&mat, &in, &out);
    PopMatrix();
    pos->vx += out.vx;
    pos->vy += out.vy;
    pos->vz += out.vz;
}

void func_8005B5C4(s32 a, s32 b)
{
    if (D_800CDC38 != 0)
    {
        if (a != 0)
        {
            func_8006371C(D_800CDC38, a, D_800CCFA0);
        }
        func_8006371C(D_800CDC38, b, D_800CCFA0);
        func_8006371C(D_800CCFA0, b, D_800CDC38);
    }
    else
    {
        func_8006371C(D_800CCFA0, b, -1);
    }
}

void func_8005B63C(VECTOR *pos, SVECTOR *v, SVECTOR *rot)
{
    VECTOR out;
    MATRIX m;

    PushMatrix();
    RotMatrixYXZ(rot, &m);
    m.t[2] = 0;
    m.t[1] = 0;
    m.t[0] = 0;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    gte_ldv0(v);
    gte_rtv0tr();
    gte_stlvnl(&out);
    PopMatrix();
    pos->vx += out.vx;
    pos->vy += out.vy;
    pos->vz += out.vz;
}

void func_8005B710(s32 a, s32 b, s32 c)
{
    D_800CDE98 = a;
    D_800CDD48 = b;
    D_800CDC98 = c;
    func_8005B73C((Body *)a, b, c);
}

/* Moves a body by its velocity and resolves wall, floor and ceiling collisions against the level. */
#ifdef NON_MATCHING
/* One step of a body's movement history (player only). */
typedef struct BodyHist
{
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
    /* 0x0C */ s32 rot;
} BodyHist;

extern const VECTOR D_80034F24;
extern VECTOR D_800CE048;
extern VECTOR D_801F4210;
extern BodyHist D_801F7260[];
extern s32 D_800CCD50;
extern s32 D_800CCD54;
extern s32 D_800CCCE4;
extern s32 D_800CCCEC;
extern s32 D_801F43A0[];
extern void func_8008649C(Body *b, Body *s, VECTOR *d);
extern s32 func_80041C48(s32 a, s32 b);
extern s32 func_80041D04(s32 a, s32 b, s32 t);
extern s32 func_80041D28(s32 a, s32 b REG_ARG_NEXT(s32 t));
extern void func_80062540(s32 a, s32 b, s32 c, s32 *d, s32 e);
extern Face *func_80059A3C(VECTOR *pos, VECTOR *dir, s32 kind, s32 check);

u8 *D_800CCF98;
s32 D_800CCFA4;
s32 D_800CDC24;
s32 D_800CDC28;
s32 D_800CDD38;
s32 D_800CDD64;
s32 D_800CDD7C;
s32 D_800CDD84;
s32 D_800CDE04;
s32 D_800CDF2C;

/* Matches but for register allocation (the original spills floor) and constant reassociation in the wall probes. */
s32 func_8005B73C(Body *b, s32 flags, s32 cb)
{
    VECTOR pos;
    VECTOR dir;
    VECTOR old;
    VECTOR off;
    VECTOR vel;
    VECTOR push;
    VECTOR unused; /* allocated but never used: the original frame is 16 bytes larger */
    VECTOR side;
    s32 ret;
    Face *floor;
    s32 wait;
    Face *wall;
    s32 bits;
    Body *touch;
    s32 check;
    s32 mask;
    s32 dy;
    s32 grav;
    Body *src;
    Body *on;
    Face *f;
    s32 wob;
    s32 r;
    s32 ang;
    s16 head;
    s32 d;
    s32 n;
    s32 last;
    s32 bit;
    s32 kind;
    s32 top;
    s32 t;
    s32 px;
    s32 pz;

    off = D_80034F24;
    ret = 0;
    floor = NULL;
    wait = b->unk16C;
    wall = b->unk11C;
    bits = b->unk114;
    mask = 0;
    touch = b->unk14C;
    check = 1;
    D_800CCFA0 = (s32)b;
    old.vx = b->unk1F4;
    old.vy = b->unk1F8;
    D_800CDD64 = b == D_800CDC9C->unk54;
    old.vz = b->unk1FC;
    if (D_800CDD64)
    {
        D_800CE048.vx = D_800CE048.vx * 3950 / 4096;
        D_800CE048.vy = 0;
        D_800CE048.vz = D_800CE048.vz * 3950 / 4096;
        src = b->unk150;
        if (src == NULL)
        {
            src = b->unk148;
        }
        func_8008649C(b, src, &D_800CE048);
        if (src == NULL && (b->unk118 != NULL || b->unk120 != NULL))
        {
            D_800CE048.vz = 0;
            D_800CE048.vx = 0;
        }
        b->unk1F4 += D_800CE048.vx;
        b->unk1F8 += D_800CE048.vy;
        b->unk1FC += D_800CE048.vz;
    }
    else
    {
        push = D_80034F24;
        on = b->unk150;
        if (on == NULL)
        {
            on = b->unk148;
        }
        func_8008649C(b, on, &push);
        b->unk1F4 += push.vx;
        b->unk1FC += push.vz;
    }
    vel.vx = b->unk224;
    vel.vy = b->unk228;
    vel.vz = b->unk22C;
    if (b->unk234.vx | b->unk234.vy | b->unk234.vz)
    {
        func_8005B63C(&vel, &b->unk234, &b->unk23C);
    }
    if (b == (Body *)D_800CDC9C->unk58 || (D_800CDD64 && D_800CCD08))
    {
        check = 0;
    }
    D_800CDD88 = 0;
    D_801F4390.vx = D_801F4390.vy = D_801F4390.vz = 0;
    if (flags & 4)
    {
        func_80058C2C(b, (s32 *)&D_801F86B0, (s32 *)&D_801F86C0);
        if (func_80059524(b, (s32)D_800CDC9C->unk48, cb) != 0)
        {
            vel.vx = b->unk224;
            vel.vy = b->unk228;
            vel.vz = b->unk22C;
            ret |= 4;
            b->unk114 |= 1;
        }
    }
    grav = 1;
    if (D_800CDC9C->unk90 == 5)
    {
        grav = 0;
        if (D_800CDD64 != 0)
        {
            goto nograv;
        }
        grav = 1;
    }
    vel.vx += D_801F4390.vx;
    vel.vy += D_801F4390.vy;
    vel.vz += D_801F4390.vz;
nograv:
    if (flags & 0x80)
    {
        if (!(flags & 4))
        {
            func_80058C2C(b, (s32 *)&D_801F86B0, (s32 *)&D_801F86C0);
        }
        func_80059824(b, D_800CDC9C->unk48);
    }

    if (b->unk16C <= 0)
    {
        b->unk184 = b->unk174;
        b->unk188 = b->unk178;
        b->unk18C = b->unk17C;
        b->unk16C = b->unk170;
        dir.vx = vel.vx;
        dir.vy = vel.vy;
        dir.vz = vel.vz;
        t = 0;
        if (b->unk14C == NULL)
        {
            t = (s32)func_800589CC(b, 2);
        }
        b->unk194 = 50000000;
        D_800CDD38 = t;
        D_800CDC38 = 0;
        D_800CDD84 = 0;
        b->unk11C = NULL;
        b->unk14C = NULL;
        D_800CDC24 = b->unk128;
        D_800CDC28 = b->unk130;
        D_800CDE04 = b->unk13C;

        /* Walls. */
        if (flags & 1)
        {
            if (grav)
            {
                dy = -b->unk206 >> 1;
            }
            else
            {
                dy = -b->unk206 + 150;
            }
            if (flags & 0x200)
            {
                D_800CDD38 = 0;
                wob = ((D_800CDC9C->unk60 / 6) & 1) * 22 - 11;
                if (D_800CDD64)
                {
                    r = 0x118;
                }
                else
                {
                    r = b->unk208 >> 1;
                }
                switch (D_800CDC9C->unk60 % 6)
                {
                    case 1:
                        ang = (wob + 0x400 + b->unk23C.vy) & 0xFFF;
                        func_8005B520(0, ang, 0, r, &off);
                        mask = 0x2000;
                        dy = -b->unk206 >> 1;
                        break;
                    case 3:
                        ang = (wob - 0x400 + b->unk23C.vy) & 0xFFF;
                        func_8005B520(0, ang, 0, r, &off);
                        mask = 0x1000;
                        dy = -b->unk206 >> 1;
                        break;
                    case 5:
                        ang = (wob + 0x800 + b->unk23C.vy) & 0xFFF;
                        func_8005B520(0, ang, 0, r, &off);
                        mask = 0x4000;
                        dy = -b->unk206 >> 1;
                        break;
                    default:
                        if (!(D_800CDC9C->unk60 & 0xF))
                        {
                            ang = (b->unk23C.vy + 0x800) & 0xFFF;
                            vel.vx /= 2;
                            vel.vz /= 2;
                        }
                        else if (vel.vx | vel.vz)
                        {
                            ang = func_80041C48(vel.vx, vel.vz) & 0xFFF;
                        }
                        else
                        {
                            ang = (b->unk23C.vy + 0x800) & 0xFFF;
                        }
                        d = (ang - b->unk23C.vy - 0x200) & 0xFFF;
                        mask = 0x1000;
                        if (d >= 0x400)
                        {
                            if (d < 0x800)
                            {
                                mask = 0x800;
                                r = b->unk208 >> 1;
                            }
                            else
                            {
                                mask = 0x4000;
                                if (d < 0xC00)
                                {
                                    mask = 0x2000;
                                }
                            }
                        }
                        func_8005B520(0, (wob + 0x800 + ang) & 0xFFF, 0, r, &off);
                        break;
                }
            }
            else
            {
                if (b->unk224 | b->unk22C)
                {
                    head = func_80041C48(b->unk224, b->unk22C) & 0xFFF;
                }
                else
                {
                    head = b->unk23C.vy & 0xFFF;
                }
                func_8005B520(0, head, 0, b->unk208 >> 1, &off);
                b->unk114 &= ~0x7800;
                if (vel.vx > 0)
                {
                    off.vx = abs(off.vx);
                }
                else if (vel.vx < 0)
                {
                    off.vx = -abs(off.vx);
                }
                if (vel.vz > 0)
                {
                    off.vz = abs(off.vz);
                }
                else if (vel.vz < 0)
                {
                    off.vz = -abs(off.vz);
                }
            }
            dir.vx = vel.vx + off.vx;
            px = b->unk1F4 - 10;
            if (dir.vx < 0)
            {
                px = b->unk1F4 + 10;
            }
            pos.vx = px;
            dir.vy = 0;
            dir.vz = vel.vz + off.vz;
            pos.vy = b->unk1F8 + dy;
            pz = b->unk1FC;
            if (dir.vz >= 0)
            {
                pz -= 10;
            }
            else
            {
                pz += 10;
            }
            pos.vz = pz;
            b->unk11C = func_80059A3C(&pos, &dir, 3, check);
            if (flags & 0x80)
            {
                f = (Face *)func_8005B46C((s32)&pos, (s32)&dir, 3, check);
                if (f != NULL)
                {
                    b->unk11C = f;
                }
            }
            b->unk114 &= ~mask;
            if (b->unk11C != NULL)
            {
                b->unk114 |= mask;
            }
            dir.vx -= off.vx;
            dir.vy = 0;
            dir.vz -= off.vz;
            if (D_800CDD64)
            {
                n = 0;
                t = b->unk114;
                last = 0;
                bit = t & 0x2000;
                if (bit)
                {
                    n = 1;
                    last = bit;
                }
                bit = t & 0x1000;
                if (bit)
                {
                    n++;
                    last = bit;
                }
                bit = t & 0x4000;
                if (bit)
                {
                    n++;
                    last = bit;
                }
                bit = t & 0x800;
                if (bit)
                {
                    n++;
                    last = bit;
                }
                if (n == 1 && mask != last && (b->unk384 <= 0 || bit))
                {
                    dir.vx = dir.vz = 0;
                }
                if (n < 2)
                {
                    D_801F7260[D_800CCD50].x = b->unk1F4;
                    D_801F7260[D_800CCD50].y = b->unk1F8;
                    D_801F7260[D_800CCD50].z = b->unk1FC;
                    D_800CCD54 = 0;
                    D_801F7260[D_800CCD50].rot = b->unk23C.vy;
                    D_800CCD50 = (D_800CCD50 + 1) % 7;
                }
                else
                {
                    b->unk1F4 = func_80041D04(b->unk1F4, D_801F7260[D_800CCD50].x, 2000);
                    b->unk1FC = func_80041D04(b->unk1FC, D_801F7260[D_800CCD50].z, 2000);
                    if (D_800CDC9C->unk90 != 0)
                    {
                        b->unk1F8 = func_80041D04(b->unk1F8, D_801F7260[D_800CCD50].y, 2000);
                    }
                    D_800CCD34 = b->unk23C.vy = func_80041D28(b->unk23C.vy, D_801F7260[D_800CCD50].rot REG_ARG_NEXT(2000));
                    if (mask != 0x800)
                    {
                        dir.vx = dir.vz = 0;
                    }
                    if (D_800CCD54++ >= 11 && (mask & 0x7000))
                    {
                        f = b->unk11C;
                        if (f != NULL)
                        {
                            if (D_800CDC38 == 0)
                            {
                                f = (Face *)func_80058A8C((Tree *)D_800CDE04, D_800CDC24, D_800CDC28, (s32)f);
                            }
                            b->unk1F4 -= (s16)(f->x / 30);
                            b->unk114 &= ~mask;
                            b->unk1FC -= (s16)(f->z / 30);
                        }
                    }
                    b->unk2B4 = 0;
                    b->unk384 = 0;
                }
            }
            if (b->unk11C != NULL && D_800CDD64)
            {
                f = b->unk11C;
                if (D_800CDC38 == 0)
                {
                    f = (Face *)func_80058A8C((Tree *)D_800CDE04, D_800CDC24, D_800CDC28, (s32)f);
                }
                switch (f->flags & 0xF)
                {
                    case 7:
                        D_800CCCEC = 2;
                        break;
                    case 0xF:
                        D_800CCCEC = 3;
                        break;
                }
            }
            if (mask & 0x7000)
            {
                if (b->unk11C != NULL && b != (Body *)D_800CDC9C->unk58)
                {
                    func_8005B5C4(5, 7);
                }
                b->unk11C = wall;
                b->unk14C = touch;
                b->unk114 = (b->unk114 & ~0x800) | (bits & 0x800);
            }
        }
        if (flags & 0x1000)
        {
            if (vel.vx | vel.vz)
            {
                head = func_80041C48(vel.vx, vel.vz) & 0xFFF;
            }
            else
            {
                head = b->unk23C.vy & 0xFFF;
            }
            func_8005B520(b->unk23C.vx, head, 0, b->unk208 >> 1, &off);
            b->unk114 &= ~0x7800;
            if (vel.vx > 0)
            {
                off.vx = abs(off.vx);
            }
            else if (vel.vx < 0)
            {
                off.vx = -abs(off.vx);
            }
            if (vel.vy > 0)
            {
                off.vy = abs(off.vy);
            }
            else if (vel.vy < 0)
            {
                off.vy = -abs(off.vy);
            }
            if (vel.vz > 0)
            {
                off.vz = abs(off.vz);
            }
            else if (vel.vz < 0)
            {
                off.vz = -abs(off.vz);
            }
            dir.vx = vel.vx + off.vx;
            pos.vx = b->unk1F4;
            dir.vy = vel.vy + off.vy;
            pos.vy = b->unk1F8;
            dir.vz = vel.vz + off.vz;
            pos.vz = b->unk1FC;
            kind = 0x20;
            if (b->unk110 & 0x120C)
            {
                kind = 1;
            }
            b->unk11C = func_80059A3C(&pos, &dir, kind, check);
            if (flags & 0x80)
            {
                f = (Face *)func_8005B46C((s32)&pos, (s32)&dir, kind, check);
                if (f != NULL)
                {
                    b->unk11C = f;
                }
            }
            dir.vy = 0;
            dir.vx -= off.vx;
            dir.vz -= off.vz;
        }
        if (!(flags & 0x1011))
        {
            b->unk13C = 0;
            b->unk130 = 0;
            b->unk128 = 0;
            b->unk14C = NULL;
            b->unk11C = NULL;
        }
        if (b->unk11C != NULL)
        {
            if (b != (Body *)D_800CDC9C->unk58)
            {
                func_8005B5C4(5, 7);
            }
            ret |= 1;
            b->unk14C = (Body *)D_800CDC38;
            b->unk128 = D_800CDC24;
            b->unk130 = D_800CDC28;
            b->unk13C = D_800CDE04;
        }
        if (vel.vx == dir.vx && vel.vz == dir.vz)
        {
            b->unk1F4 += dir.vx;
            t = dir.vz;
        }
        else
        {
            b->unk1F4 += dir.vx * 2500 / 4096;
            t = dir.vz * 2500 / 4096;
        }
        b->unk1FC += t;

        /* Floor. */
        if (vel.vy > 0 && b->unk218 < 0)
        {
            D_800CDD38 = 0;
        }
        else
        {
            t = 0;
            if (b->unk148 == NULL)
            {
                if (b->unkCC != 0)
                {
                    t = (s32)func_800589CC(b, 4);
                }
                else
                {
                    t = (s32)func_800589CC(b, 1);
                }
            }
            D_800CDD38 = t;
        }
        D_800CDD7C = 0xFFFFFF;
        D_800CDC38 = 0;
        b->unk118 = NULL;
        b->unk148 = NULL;
        D_800CDC24 = b->unk126;
        D_800CDC28 = b->unk12E;
        D_800CDE04 = b->unk138;
        if (flags & 2)
        {
            if (vel.vy >= 0)
            {
                pos.vy = b->unk1F8 - b->unk206 + b->unk20E;
                dir.vy = b->unk206 + 0x800;
                dir.vx = 0;
                pos.vx = b->unk1F4;
                dir.vz = 0;
                pos.vz = b->unk1FC;
                floor = func_80059A3C(&pos, &dir, 4, 0);
                if (flags & 0x80)
                {
                    f = (Face *)func_8005B46C((s32)&pos, (s32)&dir, 4, 0);
                    if (f != NULL)
                    {
                        floor = f;
                    }
                }
                if (D_800CDD64 && floor != NULL && D_800CCF98 != NULL)
                {
                    t = D_800CDC9C->unk60;
                    if (t - *(s32 *)(D_800CCF98 + 0x80) >= 3 && t >= 21)
                    {
                        if (D_800CCFA4 != *(s32 *)(D_800CCF98 + 0x78))
                        {
                            if (D_800CDC9C->unk488 != 0)
                            {
                                func_8006371C(D_800CDC9C->unk488, 3, 0);
                            }
                            if (D_800CCF98 != NULL)
                            {
                                func_8006371C((s32)D_800CCF98, 2, 0);
                            }
                        }
                        D_800CDC9C->unk488 = (s32)D_800CCF98;
                        D_800CCFA4 = *(s32 *)(D_800CCF98 + 0x78);
                    }
                }
                b->unk126 = D_800CDC24;
                b->unk12E = D_800CDC28;
                b->unk138 = D_800CDE04;
                top = pos.vy + dir.vy;
                if (b->unk206 < dir.vy - 1)
                {
                    if ((b != D_800CDC9C->unk54 || !D_800CCD08) && D_801F43A0[7] < 0x3FFFFFFF)
                    {
                        if (D_801F43A0[7] < b->unk206)
                        {
                            func_80062540(D_801F43A0[5], 0, 4, D_801F43A0, 5);
                        }
                        if (D_800CDD64)
                        {
                            func_80062540(D_801F43A0[5], 0, 0x40, D_801F43A0, 5);
                        }
                    }
                    dir.vy = vel.vy;
                    b->unk148 = NULL;
                }
                else
                {
                    if (b != D_800CDC9C->unk54 || !D_800CCD08)
                    {
                        if (D_801F43A0[7] < 0x3FFFFFFF)
                        {
                            func_80062540(D_801F43A0[5], 0, 4, D_801F43A0, 5);
                            if (D_800CDD64)
                            {
                                func_80062540(D_801F43A0[5], 0, 0x40, D_801F43A0, 5);
                            }
                        }
                        func_8005B5C4(5, 6);
                    }
                    ret |= 2;
                    dir.vy -= b->unk206;
                    b->unk118 = floor;
                    b->unk148 = (Body *)D_800CDC38;
                }
            }
            else
            {
                if (b->unkCC != 0)
                {
                    pos.vy = b->unk1F8 - b->unk206 + b->unk20E;
                    dir.vy = b->unk206 + 0x800;
                    dir.vx = 0;
                    pos.vx = b->unk1F4;
                    dir.vz = 0;
                    pos.vz = b->unk1FC;
                    floor = func_80059A3C(&pos, &dir, 4, 0);
                    if (flags & 0x80)
                    {
                        f = (Face *)func_8005B46C((s32)&pos, (s32)&dir, 4, 0);
                        if (f != NULL)
                        {
                            floor = f;
                        }
                    }
                    if (D_800CDD64 && floor != NULL)
                    {
                        D_800CDC9C->unk488 = (s32)D_800CCF98;
                        if (D_801F43A0[7] < 0x3FFFFFFF)
                        {
                            func_80062540(D_801F43A0[5], 0, 0x40, D_801F43A0, 5);
                        }
                    }
                    top = pos.vy + dir.vy;
                }
                else
                {
                    top = b->unkD0;
                }
                pos.vy = b->unk1F8 + (b->unk20E - 25);
                dir.vy = vel.vy - b->unk206;
                dir.vx = 0;
                pos.vx = b->unk1F4;
                D_800CDC38 = 0;
                dir.vz = 0;
                pos.vz = b->unk1FC;
                b->unk118 = func_80059A3C(&pos, &dir, 4, check);
                if (flags & 0x80)
                {
                    f = (Face *)func_8005B46C((s32)&pos, (s32)&dir, 4, check);
                    if (f != NULL)
                    {
                        b->unk118 = f;
                    }
                }
                f = b->unk118;
                b->unk148 = (Body *)D_800CDC38;
                b->unk126 = D_800CDC24;
                b->unk12E = D_800CDC28;
                b->unk138 = D_800CDE04;
                if (f != NULL)
                {
                    func_8005B5C4(5, 6);
                    ret |= 2;
                }
                dir.vy += b->unk206;
                if (top < b->unk1F8 + dir.vy)
                {
                    dir.vy = top - b->unk1F8;
                }
            }
            if (D_800CDD64 && D_800CDD7C < b->unk206)
            {
                D_800CCCE4 = D_800CDD7C;
            }
        }
        else
        {
            dir.vy = vel.vy;
            top = b->unkD0;
        }
        if (b->unk118 != NULL)
        {
            if (D_800CDD64)
            {
                t = D_801F4210.vy;
            }
            else
            {
                t = ((Face *)func_800589CC(b, 1))->y;
            }
            if (abs(t) < 0xB54)
            {
                t = D_801F4210.vx >> 3;
                b->unk1F4 -= (t < 0 ? -(t * t) : t * t) / 3000;
                t = D_801F4210.vz >> 3;
                b->unk1FC -= (t < 0 ? -(t * t) : t * t) / 3000;
            }
        }
        b->unkD0 = top;
        b->unkD8 = floor;
        if (b->unkD0 < b->unk1F8 - (b->unk206 >> 1) ||
            (b->unkD4 = ((0x800 - (b->unkD0 - b->unk1F8)) * (s16)b->unk204) >> 13) < 0)
        {
            b->unkD4 = 0;
        }
        t = dir.vy;
        if (t < vel.vy)
        {
            if (D_800CDD64)
            {
                t = t * 1500 / 4096;
            }
            b->unk1F8 += t;
            b->unk114 |= 0x400;
        }
        else
        {
            b->unk1F8 += t;
        }

        /* Ledge in front. */
        D_800CDD38 = (s32)func_800589CC(b, 3);
        D_800CDC38 = 0;
        b->unk120 = NULL;
        b->unk150 = NULL;
        D_800CDC24 = b->unk12A;
        D_800CDC28 = b->unk132;
        D_800CDE04 = b->unk140;
        if (flags & 8)
        {
            side = D_80034F24;
            func_8005B520(b->unk23C.vx, b->unk23C.vy, b->unk23C.vz, b->unk208 - 0x50, &side);
            side.vy = 200;
            dir.vx = 0;
            pos.vx = b->unk1F4 + side.vx;
            dir.vy = 200;
            pos.vy = b->unk1F8 - b->unk206;
            dir.vz = 0;
            pos.vz = b->unk1FC + side.vz;
            b->unk120 = func_80059A3C(&pos, &dir, 8, 0);
            if (b->unk120 == NULL && (flags & 0x80))
            {
                b->unk120 = (Face *)func_8005B46C((s32)&pos, (s32)&dir, 8, 0);
            }
            b->unk12A = D_800CDC24;
            b->unk132 = D_800CDC28;
            b->unk140 = D_800CDE04;
            if (D_800CDC38 != 0 || (b->unk120 != NULL && ((Face *)func_800589CC(b, 3))->y >= 0xDAD))
            {
                b->unk150 = (Body *)D_800CDC38;
                func_8005B5C4(5, 6);
                b->unk1F8 += dir.vy - 100;
            }
            else
            {
                b->unk120 = NULL;
            }
        }
        b->unk174 = b->unk1F4;
        b->unk178 = b->unk1F8;
        b->unk17C = b->unk1FC;
        b->unkC8 = (b->unkC8 & ~0x40) | D_800CDD84;
    }
    else
    {
        b->unk16C--;
        if (b->unk118 == NULL)
        {
            b->unk1F8 += vel.vy;
        }
        if (b->unk11C == NULL)
        {
            b->unk1F4 += vel.vx;
            b->unk1FC += vel.vz;
        }
    }

    if (b->unk158 != 0 || b->unk160 != 0)
    {
        b->unk224 = b->unk224 * b->unk158 / 4096;
        b->unk228 = (b->unk228 - b->unk324) * b->unk15C / 4096;
        b->unk22C = b->unk22C * b->unk160 / 4096;
        if (b->unk114 & 0x400)
        {
            b->unk228 = (b->unk228 - b->unk324) * b->unk156 / 4096;
        }
        if (b->unk228 < 200)
        {
            b->unk228 += b->unk154;
        }
        if (b->unk228 > 200)
        {
            b->unk228 = 200;
        }
    }
    if (b->unk148 != NULL || b->unk14C != NULL)
    {
        src = b->unk14C;
        if (src != NULL)
        {
            if (src->unk1E4 < b->unk1E4)
            {
                b->unk114 |= 0x40;
            }
            else
            {
                src->unk114 |= 0x40;
            }
            if (src->unk1EC < b->unk1EC)
            {
                b->unk114 |= 0x100;
            }
            else
            {
                src->unk114 |= 0x100;
            }
        }
        src = b->unk148;
        if (src != NULL)
        {
            if (src->unk1E8 < b->unk1E8)
            {
                t = b->unk114;
                b->unk114 = t | 0x80;
                if (src->unk3E6 != 0 && (src->unk110 & 0xC00))
                {
                    b->unk114 = t | 0x10000A0;
                }
            }
            else
            {
                t = src->unk114;
                src->unk114 = t | 0x80;
                if (b->unk3E6 != 0 && (b->unk110 & 0xC00))
                {
                    src->unk114 = t | 0x10000A0;
                }
            }
        }
    }
    t = b->unkC8;
    if (!(t & 0x1000) && b != (Body *)D_800CDC9C->unk58 && D_800CDC9C->unk31C == 0 && (t & 0x40) &&
        D_800CDC9C->unk60 >= 21)
    {
        b->unk1F4 = b->unk1E4;
        b->unk1F8 = b->unk1E8;
        b->unk1FC = b->unk1EC;
    }
    if (wait <= 0)
    {
        D_800CDF2C += 0x101;
    }
    else
    {
        D_800CDF2C += 1;
    }
    return ret;
}
#else
INCLUDE_ASM(BLASTO_ASM "/levgrid", func_8005B73C);
#endif

s32 func_8005D530(void)
{
    script->result = func_8004127C(ARG(0), ARG(1));
    return 2;
}

s32 func_8005D564(void)
{
    D_800100AC = 1;
    return 2;
}

s32 func_8005D578(void)
{
    func_80040CE8();
    return 2;
}

s32 func_8005D598(void)
{
    if (script->owner != 0)
    {
        script->owner->flags |= 2;
    }
    return 2;
}

s32 func_8005D5C8(void)
{
    Handle *slot = func_800589CC((u8 *)D_800CDC64 - 0x10, ARG(0));

    if (slot != 0)
    {
        script->result = *(u16 *)&slot->bits[3] & 0xF;
    }
    else
    {
        script->result = -1;
    }
    return 2;
}

void func_8005D614(void)
{
}

void func_8005D61C(void)
{
}

void func_8005D624(void)
{
}

void func_8005D62C(void)
{
}

s32 func_8005D634(void)
{
    u32 id = ARG(0);
    Flags *f;

    if (id < 0x200)
    {
        f = D_800CDC64->unk38;
        if (f != 0 && id != 0)
        {
            f->flags[id] = 1;
        }
    }
    else
    {
        func_8009B3A0();
    }
    return 2;
}

s32 func_8005D6A0(void)
{
    D_800CDC64->unk22C = D_800CDC9C->unk3C;
    D_800CDC64->unk22E = D_800CDC9C->unk3E;
    D_800CDC64->unk230 = D_800CDC9C->unk40;
    D_800CDC64->unk1E4 = D_800CDC9C->unk14;
    D_800CDC64->unk1E8 = D_800CDC9C->unk18;
    D_800CDC64->unk1EC = D_800CDC9C->unk1C;
    script->result = D_800CDC9C->unk58->unk394;
    return 2;
}

s32 func_8005D714(void)
{
    u32 id = ARG(0);
    Flags *f;

    if (id < 0x200)
    {
        f = (Flags *)D_800CDC64->entries;
        if (f != 0 && id != 0)
        {
            f->flags[id] = 1;
        }
    }
    else
    {
        func_8009B3A0();
    }
    return 2;
}

s32 func_8005D780(void)
{
    Body *b;
    Flags *f;

    if (D_800CDC6C != 0)
    {
        for (b = D_800CDC9C->unk48; b != 0; b = b->next)
        {
            f = b->unk48;
            if (f == 0)
            {
                f = (Flags *)D_800CDC6C;
            }
            if (b->unk3EE != 0 && f->flags[b->unk3EE] == 0)
            {
                func_8003FBF8(b, 0);
            }
        }
    }
    return 2;
}

void func_8005D828(Tree *t, s32 id)
{
    if (t != 0)
    {
        do
        {
            if (t->unk3EE == id)
            {
                func_8003FBF8(t, 0);
            }
            else if (t->child != 0)
            {
                func_8005D828(t->child, id);
            }
            t = t->next;
        } while (t != 0);
    }
}

/* Script command: kills every actor tagged with ARG(0) and clears that
 * tag's level flag. */
s32 func_8005D8A4(void)
{
    Flags *f;

    func_8005D828(D_800CDC9C->unk44, ARG(0));
    if ((u32)ARG(0) < 0x200)
    {
        if (ARG(0) != 0 && (f = D_800CDC64->unk38) != 0)
        {
            f->flags[ARG(0)] = 0;
        }
    }
    else
    {
        func_8009B3A0();
    }
    return 2;
}

/* Initialised data (.data) of this file. */
s16 D_800BFE54[40] = {36, 32, 44, 32, 48, 32, 56, 32, 44, 32, 56, 32, 64, 32, 56, 32, 0, 0, 0, 0,
                      0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  56, 32, 0, 0, 0, 0};
