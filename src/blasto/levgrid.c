/*
 * levgrid.c: level loading and the level grid.
 */

#include "include_asm.h"
#include "levgrid.h"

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_800535FC);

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
        func_8009BEA4(D_80034E40);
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80053AA0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80053BF0);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80053C3C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80053E4C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80053F34);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_800542FC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80054390);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80054BAC);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80055234);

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
    func_8005757C();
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80055698);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80055908);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80055A3C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80055BD4);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80055E20);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80056410);

void func_800566B8(Tree *t)
{
    s32 i;

    for (i = 0; i < t->unk20->unk34; i++)
    {
        func_80054EB0((char *)(t->unk2C + i * 0xB8 + 0x94), 1);
    }
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80056738);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80057530);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_8005757C);

s32 func_800576C4(void)
{
    D_800CCF60 = ARG(0);
    return 2;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_800576DC);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_800578C8);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_800579C4);

u8 *func_80057A08(u8 *p)
{
    while (func_800579C4(p) != 0)
    {
        p++;
    }
    return p;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80057A44);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80057E38);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80058024);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_800589CC);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80058A8C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80058E7C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80058EF8);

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
                r = func_80058EF8(a, t, b, i);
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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80059524);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_800595F4);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_80059A3C);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_8005A940);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_8005AD00);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_8005B63C);

void func_8005B710(s32 a, s32 b, s32 c)
{
    D_800CDE98 = a;
    D_800CDD48 = b;
    D_800CDC98 = c;
    func_8005B73C();
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_8005B73C);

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

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/levgrid", func_8005D8A4);
