/*
 * texload.c: texture loading.
 */

#include "frontend.h"

typedef struct TexInfo
{
    s32 w0;
    s32 w1;
    s32 w2;
} TexInfo;

typedef struct TexBits
{
    u32 pad0 : 16;
    u32 w : 10;
    u32 pad1 : 6;
    u32 h : 10;
    u32 pad2 : 22;
} TexBits;

/* Callees in this file and elsewhere. */
void func_8003D13C(void);
void func_8003DB38(void *a);
void func_8003DCB0(char *msg);
void func_800566B0(s32 a0);
void *func_800568B0(s32 handle);
s32 func_80056E5C(s32 a0, s32 a1);
void func_8005E8F4();

/* Data defined elsewhere. */
extern char D_80035AB8[]; /* "Texture space unavailable for %s\n" (texture.c) */
extern char D_80083C88[];

/* Small data placed by the bss blob (or another file); tentative definitions
 * keep the %gp_rel accesses here. */
s32 D_80083C58;
s32 D_80083D14;
s32 D_80083C20;
s32 D_80083CD4;
s32 D_80083758;
s32 D_80083770;
s32 D_8008377C;
s32 D_80083780;
s32 D_80083784;

void func_80056C0C(void)
{
    s32 node;
    TexInfo *tim;

    node = D_80083758;
    if (node == 0)
    {
        return;
    }
next:
    if (*(s32 *)(node + 0x28) == 2)
    {
        tim = ((TexInfo * (*)(s32)) func_800568B0)(*(s32 *)(node + 0x30) + *(s32 *)(node + 0x2C));
        if (tim == NULL)
        {
            ((TexBits *)(node + 0x1C))->h = 0;
            ((TexBits *)(node + 0x1C))->w = 0;
            sprintf(D_80083C88, D_80035AB8, node + 8);
            func_8003DCB0(D_80083C88);
        }
        else
        {
            *(TexInfo *)(node + 0x1C) = *tim;
        }
        *(s32 *)(node + 0x28) = 0;
        return;
    }
    if (*(s32 *)(node + 0x28) == 0)
    {
        if (*(s32 *)(node + 0x30) != 0)
        {
            func_8003DB38((void *)*(s32 *)(node + 0x30));
            *(s32 *)(node + 0x30) = 0;
        }
        if (*(s32 *)(node + 0x28) == 0 && *(s32 *)(node + 0x18) == 0)
        {
            func_800566B0(node);
            return;
        }
    }
    node = *(s32 *)node;
    if (node != 0)
    {
        goto next;
    }
}
char *func_80056D38(s32 a0)
{
    s32 s0;

    for (s0 = D_80083758; s0 != 0; s0 = *(s32 *)s0)
    {
        if (strncmp((char *)(s0 + 8), (char *)a0, 8) == 0)
        {
            if (*(s32 *)(s0 + 0x28) != 0)
            {
                return 0;
            }
            return (char *)(s0 + 0x1C);
        }
    }
    func_8003D13C();
    return 0;
}
s32 func_80056DB8(void)
{
    func_8003D13C();
    return 2;
}
s32 func_80056DD8(s32 a0)
{
    u8 *s;

    if (a0 == 0 || *(s32 *)(a0 + 0x64) == 0)
    {
        return 2;
    }
    s = (u8 *)(*(s32 *)(a0 + 0x64) + 0x1C);
    while (*s != 0)
    {
        if (*s >= '0' && *s <= '9')
        {
            return strtol((char *)s, 0, 0);
        }
        s++;
    }
    return 0;
}
s32 func_80056E5C(s32 a0, s32 a1)
{
    while (a0 != 0)
    {
        if (*(s32 *)(a0 + 0x20) == a1)
        {
            return a0;
        }
        a0 = *(s32 *)a0;
    }
    return 0;
}
void func_80056E8C(void)
{
    if (D_80083770 != 0)
    {
        D_80083770 = 0;
    }
}
void func_80056EA8(void)
{
}
void func_80056EB0(void)
{
}
void func_80056EB8(void)
{
    POLY_FT4 p;

    func_8005E8F4();
    D_80083C58++;
    func_80053960();
    if (++D_80083D14 == 6)
    {
        D_80083D14 = 0;
        ResetRCnt(RCntCNT1);
    }
    if (D_8008377C != 0 && D_80083780 != 0)
    {
        if ((D_80083C20 | D_80083CD4) == 0)
        {
            D_80083C20 = -0x2DA;
            D_80083CD4 = -0x50;
        }
        if (D_80083C20 > 0x200)
        {
            D_80083C20 = 0x200;
        }
        if (D_80083CD4 > 0x200)
        {
            D_80083CD4 = 0x200;
        }
        if (D_80083784 < 0x100)
        {
            D_80083784 = (D_80083784 + 1) & 0x3F;
        }
        SetPolyFT4(&p);
        setRGB0(&p, 100, 100, 100);
        p.tpage = GetTPage(1, 0, 0, 0x100);
        p.clut = GetClut(0, 0x1FF);
        setUVWH(&p, (D_80083784 & 0xC) << 4, ((D_80083784 & 0x10) << 2) - 0x80, 0x3F, 0x3F);
        setXYWH(&p, D_80083CD4, 0x32, 0x5C, 0x40);
        DrawPrim(&p);
        setXYWH(&p, D_80083C20, 0x32, 0x5C, 0x40);
        setUVWH(&p, (D_80083784 & 0xC) << 4, (D_80083784 & 0x10) << 2, 0x3F, 0x3F);
        DrawPrim(&p);
        p.tpage = GetTPage(1, 0, 0x80, 0x100);
        setXYWH(&p, 0x180, 0xC0, 0x5C, 0x20);
        setUVWH(&p, (D_80083784 >> 4) << 6, (D_80083784 & 0xE) << 4, 0x3F, 0x1F);
        DrawPrim(&p);
        D_80083CD4++;
        D_80083C20 += 2;
    }
    else
    {
        D_80083CD4 = 0;
        D_80083C20 = 0;
    }
}
