/*
 * texture.c: VRAM allocation and named textures.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "texture.h"

NameNode *D_800CCC70;
u8 *D_800CCC74;

u32 D_800CCC88;
s32 D_800CCC8C;
extern char D_80034AEC[];

extern void func_8009BEA4(char *msg);

typedef struct TexEntry
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ u8 pad6[0x14 - 6];
} TexEntry;

Pool *D_800CDD0C;

INCLUDE_ASM(BLASTO_ASM "/texture", func_8003D648);
extern u8 D_801F47A8[];
extern u8 D_801F47A9;
extern u8 D_801F4089;
extern u8 D_801F4107;
extern u8 *D_801F43C8;
extern u8 *D_801F43CC;
extern u8 *D_801F43D0;
extern u8 *D_801F43D4;
extern void func_8003D648();

void func_8003DAE0(void)
{
    u8 *p;
    u8 *q;
    s32 i;
    u8 c;
    u8 pad[0x60];

    c = 0xF;
    D_801F43C8 = D_801F47A8;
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
    func_8009BEA4(D_80034AEC);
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
INCLUDE_ASM(BLASTO_ASM "/texture", func_8003DD68);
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

INCLUDE_ASM(BLASTO_ASM "/texture", func_8003E160);
typedef struct SndNode
{
    struct SndNode *next;
    u8 pad4[0xC];
    u32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} SndNode;

typedef struct SndOwner
{
    u8 pad0[0x24];
    struct SndOwner *parent;
    u8 pad28[0x438];
    SndNode *list;
} SndOwner;

typedef struct SndGlobal
{
    u8 pad0[0x54];
    SndOwner *cur;
} SndGlobal;

extern SndGlobal *D_800CDC9C;
extern void func_8003CA10();
extern void func_8007514C();
extern s32 func_800752C4();
extern void func_80078044();
extern void func_800780B8();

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

INCLUDE_ASM(BLASTO_ASM "/texture", func_8003E538);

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

INCLUDE_ASM(BLASTO_ASM "/texture", func_8003E838);
INCLUDE_ASM(BLASTO_ASM "/texture", func_8003EB94);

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
