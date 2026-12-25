/*
 * texture.c: VRAM allocation and named textures.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "texture.h"

const char D_80034AC4[] = "Out of VRAM allocating texture %d %d";
const char D_80034AEC[] = "Out of CLUT space";
const char D_80034B00[] = "Texture space unavailable for %s\n";

NameNode *D_800CCC70;
u8 *D_800CCC74;

u32 D_800CCC88;
s32 D_800CCC8C;

Pool *D_800CDD0C;

extern const char D_80034AC4[];
extern u8 D_800BFD88[];
extern void func_8003C710(s32 level, s32 col, s32 bit, s32 *x, s32 *y);

s32 func_8003D648(s32 w, s32 h, TexInfo *entry)
{
    s32 x;
    s32 y;
    s32 level;
    s32 count;
    s32 pair;
    s32 pair2;
    s32 arg;
    s32 arg2;
    s32 ow;
    s32 oh;
    s32 i;
    s32 j;
    s32 k;
    s32 bit;
    u8 b;

    level = 0;
    count = 0;
    pair = 0;
    pair2 = 0;
    arg = 0;
    arg2 = 0;
    ow = w;
    oh = h;
    if (w < 0x21)
    {
        w = 0x20;
    }
    else if (w < 0x41)
    {
        w = 0x40;
    }
    else
    {
        w = 0x80;
    }
    if (h < 0x21)
    {
        h = 0x20;
    }
    else if (h < 0x41)
    {
        h = 0x40;
    }
    else
    {
        h = 0x80;
    }
    if (w == h * 2)
    {
        pair = 3;
        pair2 = 0xC;
        arg = 1;
        arg2 = 4;
    }
    else if (w * 2 == h)
    {
        pair = 5;
        pair2 = 0xA;
        arg = 1;
        arg2 = 2;
    }
    else if (w < h)
    {
        w = h;
    }
    else
    {
        h = w;
    }
    bit = 0xF; /* all four quadrants used */
    if (w == 0x80 || h == 0x80)
    {
        level = 1;
        count = 8;
    }
    if (w == 0x40 || h == 0x40)
    {
        level = 2;
        count = 0x20;
    }
    if (w == 0x20 || h == 0x20)
    {
        level = 3;
        count = 0x80;
    }

    i = 0;
    if (count > 0)
    {
        do
        {
            b = D_801F43C8[level][i];
            if ((b & bit) == bit)
            {
                continue;
            }
            if (pair != 0)
            {
                if (!(b & pair))
                {
                    bit = pair;
                }
                else if (!(b & pair2))
                {
                    bit = pair2;
                    arg = arg2;
                }
                else
                {
                    continue;
                }
            }
            else
            {
                bit = 1;
                for (j = 0; j < 4; j++)
                {
                    if (!(b & bit))
                    {
                        break;
                    }
                    bit <<= 1;
                }
                arg = bit;
            }
            D_801F43C8[level][i] |= bit;
            func_8003C710(level, i, arg, &x, &y);
            if (entry != NULL)
            {
                entry->x = x;
                entry->y = y;
                entry->level = level;
                entry->bit = bit;
                entry->w = ow;
                entry->h = oh;
                entry->col = i;
                entry->u = (x & 0x3F) << 1;
                entry->v = y;
            }
            return 1;
        } while (++i < count);
    }

    count >>= 2;
    for (i = level - 1; i >= 0; i--, count >>= 2)
    {
        j = 0;
        if (count > 0)
        {
            do
            {
                b = D_801F43C8[i][j];
                if ((b & bit) == bit)
                {
                    continue;
                }
                bit = 1;
                for (k = 0; k < 4; k++)
                {
                    if (!(b & bit))
                    {
                        break;
                    }
                    bit <<= 1;
                }
                for (i++; i <= level; i++)
                {
                    D_801F43C8[i - 1][j] |= bit;
                    j <<= 2;
                    j |= D_800BFD88[bit];
                    bit = 1;
                    D_801F43C8[i][j] = 0;
                }
                if (pair != 0)
                {
                    bit = pair;
                }
                else
                {
                    arg = bit;
                }
                D_801F43C8[level][j] |= bit;
                func_8003C710(level, j, arg, &x, &y);
                if (entry != NULL)
                {
                    entry->x = x;
                    entry->y = y;
                    entry->w = ow;
                    entry->h = oh;
                    entry->level = level;
                    entry->col = j;
                    entry->bit = bit;
                    entry->u = (x & 0x3F) << 1;
                    entry->v = y;
                }
                return 1;
            } while (++j < count);
        }
    }
    {
        char buf[0x70];

        sprintf(buf, (char *)D_80034AC4, w, h);
        func_8009BEA4(buf);
    }
    D_800CCC8C = 1;
    return 0;
}

void func_8003DAE0(void)
{
    u8 *p;
    u8 *q;
    s32 i;
    u8 c;
    u8 pad[0x60];

    c = 0xF;
    D_801F43C8[0] = D_801F47A8;
    D_801F43CC = D_801F47A8 + 2;
    D_801F43D0 = D_801F47A8 + 0xA;
    D_801F43D4 = D_801F47A8 + 0x2A;
    i = 0xA9;
    p = D_801F47A8 + 0xA9;
    do
    {
        *p = c;
        p--;
    } while (--i >= 0);
    D_801F47A8[0] = 0xC;
    D_801F47A9 = 1;
    func_8003D648(0x80, 0x80, 0);
    func_8003D648(0x80, 0x80, 0);
    func_8003D648(0x80, 0x80, 0);
    func_8003D648(0x80, 0x80, 0);
    func_8003D4CC(1, 2, 0xC);
    func_8003D4CC(1, 3, 0xC);
    i = 0x7F;
    q = &D_801F4107;
    do
    {
        *q = 0;
        q--;
    } while (--i >= 0);
    D_801F4088[0] = 1;
    D_801F4089 = 1;
}

void func_8003DBF0(void)
{
}

s32 func_8003DBF8(void)
{
    u8 one;
    u8 *p;
    s32 i;

    for (i = 0, one = 1, p = D_801F4088; i < 0x80; i++, p++)
    {
        if (*p == 0)
        {
            *p = one;
            return i & 0xFFFF;
        }
    }
    func_8009BEA4((char *)D_80034AEC);
    D_800CCC8C = 1;
    return 0x7F;
}

void func_8003DC64(u32 v)
{
    if (v & 0xFF00)
    {
        D_801F4088[v & 0xFF] &= ~(1 << ((s32)v >> 8));
    }
    else
    {
        D_801F4088[v] = 0;
    }
}

void func_8003DCBC(u32 v)
{
    func_8003DC64(v);
}

s32 func_8003DCDC(void)
{
    s32 i;
    s32 j;
    for (i = 0; i < 0x80; i++)
    {
        if (D_801F4088[i] == 1 || D_801F4088[i] == 0x1E)
        {
            continue;
        }
        for (j = 1; j < 5; j++)
        {
            if (((D_801F4088[i] >> j) & 1) == 0)
            {
                D_801F4088[i] |= 1 << j;
                return (i | (j << 8)) & 0xFFFF;
            }
        }
    }
    return 0x7F;
}
s32 func_8003DD68(u8 *p, s32 type, s32 semi)
{
    void *q;
    s32 r;

    r = 0;
    switch (type)
    {
        case 1:
            SetPolyG3((POLY_G3 *)p);
            q = p + 0x1C;
            SetPolyG3(q);
            break;
        case 0:
            SetPolyF3((POLY_F3 *)p);
            q = p + 0x14;
            SetPolyF3(q);
            break;
        case 2:
        case 16:
            SetPolyFT3((POLY_FT3 *)p);
            q = p + 0x20;
            SetPolyFT3(q);
            break;
        case 4:
            SetPolyF4((POLY_F4 *)p);
            q = p + 0x18;
            SetPolyF4(q);
            break;
        case 5:
            SetPolyG4((POLY_G4 *)p);
            q = p + 0x24;
            SetPolyG4(q);
            break;
        case 6:
            SetPolyFT4((POLY_FT4 *)p);
            q = p + 0x28;
            SetPolyFT4(q);
            break;
        case 7:
            SetPolyGT4((POLY_GT4 *)p);
            q = p + 0x34;
            SetPolyGT4(q);
            break;
        case 3:
        case 17:
            SetPolyGT3((POLY_GT3 *)p);
            q = p + 0x28;
            SetPolyGT3(q);
            break;
        default:
            goto out;
    }
    SetSemiTrans(p, semi);
    SetSemiTrans(q, semi);
    r = p[7];
out:
    return r;
}
u8 *func_8003DEC4(char *name)
{
    char buf[32];
    u8 *n = D_800CCC74;
    s32 i;

    if (name == 0)
    {
        return 0;
    }
    if (*name == 0)
    {
        return 0;
    }
    for (i = 0; i <= strlen(name); i++)
    {
        buf[i] = toupper(name[i]);
    }
    for (; n != 0; n = *(u8 **)(n + 0x14))
    {
        if (strcmp(buf, (char *)n + 0x1C) == 0)
        {
            return n;
        }
    }
    func_8009B3A0();
    return 0;
}
s32 func_8003DF9C(s32 *a, s16 *b)
{
    TexEntry *e;
    s32 i;

    for (i = 0; i < a[0x4C / 4]; i++)
    {
        e = (TexEntry *)a[0x50 / 4];
        if (b[0] == e[i].x && b[1] == e[i].y && b[2] == e[i].z)
        {
            return i;
        }
    }
    return -1;
}
s32 D_800CDD28;

void func_8003E018(s16 *dst, s16 *src, s32 *acc)
{
    dst[0] = src[0];
    dst[1] = src[1];
    D_800CDD28++;
    dst[2] = src[2];
    acc[9] += abs(dst[0]);
    acc[10] += abs(dst[1]);
    acc[11] += abs(dst[2]);
}

void func_8003E09C(u8 *p)
{
    if (*(u8 **)(p + 0x28) != NULL)
    {
        func_8003E09C(*(u8 **)(p + 0x28));
    }
    if (*(u8 **)(p + 0x14) != NULL)
    {
        func_8003E09C(*(u8 **)(p + 0x14));
    }
    *(s16 *)(p + 0x470) = 1;
}

NameNode *func_8003E0F8(char *name)
{
    NameNode *n;

    for (n = D_800CCC70; n != NULL; n = n->next)
    {
        if (strncmp(n->name, name, 8) == 0)
        {
            return n;
        }
    }
    return NULL;
}

void func_8003E158(void)
{
}

void func_8003E160(u8 *a, MATRIX *m, s32 flag)
{
    MATRIX rot;
    MATRIX tr;
    VECTOR v;
    long z;

    tr = *m;
    tr.m[0][1] = m->m[1][0];
    tr.m[0][2] = m->m[2][0];
    tr.m[1][2] = m->m[2][1];
    tr.m[1][0] = m->m[0][1];
    tr.m[2][0] = m->m[0][2];
    tr.m[2][1] = m->m[1][2];
    rot = tr;
    SetRotMatrix(&rot);
    if (flag != 0)
    {
        SetRotMatrix(m);
    }
    RotTrans((SVECTOR *)((u8 *)D_800CDC9C + 0xC8), &v, &z);
    D_800D4148.m[0][0] = v.vx;
    D_800D414A = v.vy;
    D_800D414C = v.vz;
    RotTrans((SVECTOR *)((u8 *)D_800CDC9C + 0xD0), &v, &z);
    D_800D414E = v.vx;
    D_800D4150 = v.vy;
    D_800D4152 = v.vz;
    RotTrans((SVECTOR *)((u8 *)D_800CDC9C + 0xD8), &v, &z);
    D_800D4154 = v.vx;
    D_800D4156 = v.vy;
    D_800D4158 = v.vz;
    if (a != NULL)
    {
        D_800D4154 = *(u16 *)(a + 0x368);
        D_800D4156 = *(u16 *)(a + 0x36A);
        D_800D4158 = *(u16 *)(a + 0x36C);
        D_801F85DC = a[0x370];
        D_801F85E2 = a[0x371];
        D_801F85E8 = a[0x372];
    }
    SetLightMatrix(&D_800D4148);
    SetColorMatrix(&D_801F85D8);
}

extern SndGlobal *D_800CDC9C;

void func_8003E3A8(SndOwner *o)
{
    SndNode *n;
    SndOwner *root;
    s16 v;
    s32 k;

    for (n = o->list; n != NULL; n = n->next)
    {
        k = n->f24;
        if (k != -1 && (n->f24 = k - 1) == 0)
        {
            func_8003CA10(&o->list, n);
        }
        else if (o != D_800CDC9C->cur)
        {
            root = o;
            if (!(n->f10 & 1))
            {
                while (root->parent != 0)
                {
                    root = root->parent;
                }
                func_80078044(root, n->f18, n->f1C, n->f28);
                if (n->f20 == 0x29A)
                {
                    func_800780B8(root, n->f18, n->f1C, n->f2C);
                }
                else if (n->f2C != 0)
                {
                    v = func_800752C4(n->f18, (s16)n->f1C, -1) + n->f2C;
                    if (v < 0)
                    {
                        v = 0;
                    }
                    if (v >= 0x80)
                    {
                        v = 0x7F;
                    }
                    func_8007514C(n->f18, (s16)n->f1C, v, 5, 2);
                }
            }
        }
    }
}

NameNode *func_8003E538(char *name, void *a)
{
    NameNode *n = func_8003C85C(D_800CDD0C);
    char buf[0x40];
    s32 *r;

    strncpy(n->name, name, 8);
    n->f18 = 1;
    n->next = D_800CCC70;
    if (D_800CCC70 != NULL)
    {
        D_800CCC70->prev = n;
    }
    D_800CCC70 = n;
    if (a != NULL)
    {
        r = func_8003E838(a);
        if (r == NULL)
        {
            ((TexW20 *)&n->f20)->x = 0;
            ((TexW1C *)&n->f1C)->y = 0;
            sprintf(buf, (char *)D_80034B00, n->name);
            func_8009BF14(buf);
        }
        else
        {
            *(Tex3 *)&n->f1C = *(Tex3 *)r;
        }
    }
    else
    {
        n->f28 = 1;
    }
    return n;
}

void func_8003E638(NameNode *n)
{
    if (n == NULL)
    {
        return;
    }
    n->f18--;
    if (n->f18 > 0)
    {
        return;
    }
    n->f18 = 0;
    if (n->f28 != 0 || n->f30 != 0)
    {
        return;
    }
    if ((n->f1C & 0x3FF0000) && (n->f20 & 0x3FF))
    {
        func_8003D4CC(((u32)n->f24 >> 20) & 0xF, ((u8 *)n)[0x22], ((u8 *)n)[0x27]);
        func_8003DCBC((u32)n->f24 >> 8 & 0xFFF);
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
        D_800CCC70 = n->next;
    }
    func_8003C8CC(D_800CDD0C, (PoolItem *)n);
}

NameNode *func_8003E738(char *name)
{
    char buf[0x68];
    NameNode *n = func_8003E0F8(name);

    if (n != NULL)
    {
        n->f18++;
    }
    else
    {
        strcpy(buf, func_80052990(name, D_800CCCB8));
        if (func_80052C10(buf) == 0)
        {
            return NULL;
        }
        n = func_8003E538(name, 0);
        func_80052780(buf, func_8003E808, n, 1, D_800CCCBC, 0x915, 1, 0, 0);
    }
    return n;
}

void func_8003E808(s32 a, s32 *p)
{
    s32 v;

    if (a != 0)
    {
        v = D_800CCE34[0x10];
        p[0xC] = a;
        p[0xA] = 2;
        p[0xB] = v;
    }
}

s32 *func_8003E838(void *data)
{
    TIM_IMAGE tim;
    RECT rect;
    s32 mode;
    s32 clut;
    s32 cx;

    func_8003C574(data);
    func_8003C580((u32 *)&tim);
    rect = *tim.prect;
    tim.prect = &rect;
    mode = 4;
    if ((tim.mode & 7) == 1)
    {
        mode = 8;
    }
    D_800CDFE8.mode = mode;
    if (rect.x == 0 && rect.y == 0)
    {
        if (mode == 4)
        {
            clut = (u16)func_8003DCDC();
        }
        else
        {
            clut = (u16)func_8003DBF8();
        }
        D_800CDFE8.clut = clut;
        if (!func_8003D648(tim.prect->w * 2, tim.prect->h, &D_800CDFE8))
        {
            func_8003DCBC(clut);
            return NULL;
        }
        tim.prect->x = D_800CDFE8.x;
        tim.prect->y = D_800CDFE8.y;
        tim.crect->x = (clut & 0xF00) ? ((clut >> 8) << 6) + 0x2C0 : 0x300;
        tim.crect->y = clut & 0xFF;
        LoadImage(tim.prect, tim.paddr);
        if (mode != 4)
        {
            LoadClut(tim.caddr, (D_800CDFE8.clut & 0xF00) ? ((D_800CDFE8.clut >> 8) << 6) + 0x2C0 : 0x300,
                     ((u8 *)&D_800CDFE8)[9]);
        }
        else
        {
            LoadClut2(tim.caddr, (D_800CDFE8.clut & 0xF00) ? ((D_800CDFE8.clut >> 8) << 6) + 0x2C0 : 0x300,
                      ((u8 *)&D_800CDFE8)[9]);
        }
    }
    else
    {
        D_800CDFE8.x = tim.prect->x;
        D_800CDFE8.y = tim.prect->y;
        D_800CDFE8.u = (tim.prect->x & 0x3F) << 1;
        D_800CDFE8.v = tim.prect->y;
        cx = tim.prect->w * 2;
        D_800CDFE8.w = (mode == 4) ? cx >> 1 : cx;
        D_800CDFE8.h = tim.prect->h;
        /* a 15-bit TIM (the map screen's) has no CLUT: crect is NULL */
        D_800CDFE8.clut = NULLSAFE(RECT *, tim.crect)->y;
        LoadImage(tim.prect, tim.paddr);
        if (!(tim.mode & 2))
        {
            LoadClut(tim.caddr, tim.crect->x, tim.crect->y);
        }
    }
    return (s32 *)&D_800CDFE8;
}

void func_8003EB94(void)
{
    NameNode *n;
    s32 *r;

    for (n = D_800CCC70; n != NULL; n = n->next)
    {
        if (n->f28 == 2)
        {
            r = func_8003E838((void *)(n->f30 + n->f2C));
            if (r == NULL)
            {
                ((TexW20 *)&n->f20)->x = 0;
                ((TexW1C *)&n->f1C)->y = 0;
                sprintf((char *)&D_800CDDC4, (char *)D_80034B00, n->name);
                func_8009BF14((char *)&D_800CDDC4);
            }
            else
            {
                *(Tex3 *)&n->f1C = *(Tex3 *)r;
            }
            n->f28 = 0;
            return;
        }
        if (n->f28 == 0)
        {
            if (n->f30 != 0)
            {
                func_8009BD9C((void *)n->f30);
                n->f30 = 0;
            }
            if (n->f28 == 0 && n->f18 == 0)
            {
                func_8003E638(n);
                return;
            }
        }
    }
}

u8 *func_8003ECC0(char *name)
{
    NameNode *n;

    for (n = D_800CCC70; n != NULL; n = n->next)
    {
        if (strncmp(n->name, name, 8) == 0)
        {
            if (n->f28 == 0)
            {
                return (u8 *)n + 0x1C;
            }
            return NULL;
        }
    }
    func_8009B3A0();
    return NULL;
}

s32 func_8003ED40(void)
{
    func_8009B3A0();
    return 2;
}

s32 func_8003ED60(u8 *a)
{
    char *s;

    if (a == 0 || *(u8 **)(a + 0x64) == 0)
    {
        return 2;
    }
    s = (char *)*(u8 **)(a + 0x64) + 0x1C;
    while (*s != 0)
    {
        if ((u8)(*s - '0') < 10)
        {
            return strtol(s, 0, 0);
        }
        s++;
    }
    return 0;
}

s32 *func_8003EDE4(s32 *n, s32 id)
{
    for (; n != NULL; n = (s32 *)n[0])
    {
        if (n[8] == id)
        {
            return n;
        }
    }
    return NULL;
}

void func_8003EE14(void)
{
    if (D_800CCC88)
    {
        D_800CCC88 = 0;
    }
}

void func_8003EE30(void)
{
}

void func_8003EE38(void)
{
}
