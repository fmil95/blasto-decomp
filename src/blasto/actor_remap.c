/*
 * actor_remap.c: model vertex index remapping and polygon UV setup.
 */

#include "actor.h"

u8 *D_800CDE90;

u16 D_800CDDB8;

#define REMAP_SLOT(p, off) (*(u8 *)(SCRATCHPAD_ADDR(0) + *(s16 *)((p) + (off))))
#define TEX_ENTRY(o, p)    (*(s32 *)((u8 *)(o) + 0x60) + *(s16 *)((p) + 0x2A) * 40)

void func_8004D5E0(void *a, void *b)
{
    u8 *base = a;
    Node *e = b;
    u8 *tbl;
    u16 *q;
    s32 i;
    s32 n;
    u8 buf[8];

    do
    {
        i = 0;
        tbl = D_800CDE90 + *(s32 *)(D_800CDE90 + 0x94) + e->tblOff;
        n = *(s32 *)tbl;
        tbl += 4;
        if (n > 0)
        {
            q = (u16 *)(tbl + 8);
            do
            {
                *(u8 *)(SCRATCHPAD_ADDR(0) + *q) = D_800CDDB8;
                i++;
                D_800CDDB8 = (*q = D_800CDDB8) + 1;
                q += 6;
            } while (i < n);
        }
        if (e->child != 0)
        {
            func_8004D5E0(base, base + e->child * 0x1C);
        }
    } while ((e++)->end != 0xFF);
}

void func_8004D6A4(s32 obj)
{
    u8 *e;
    s32 i;
    s32 j;

    e = D_800CDE90 + *(s32 *)(D_800CDE90 + 0x90);
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < ((s32 *)D_800CDE90)[i + 6]; j++)
        {
            switch (i)
            {
                case 0:
                case 2:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    break;
                case 1:
                    *(s16 *)(e + 0) = (REMAP_SLOT(e, 0) < 0xF0) ? REMAP_SLOT(e, 0) : 0xEF;
                    *(s16 *)(e + 2) = (REMAP_SLOT(e, 2) < 0xF0) ? REMAP_SLOT(e, 2) : 0xEF;
                    *(s16 *)(e + 4) = (REMAP_SLOT(e, 4) < 0xF0) ? REMAP_SLOT(e, 4) : 0xEF;
                    if (D_800100B8 & 0x10000)
                    {
                        e[0x23] |= 2;
                    }
                    break;
                case 3:
                    *(s16 *)(e + 0) = (REMAP_SLOT(e, 0) < 0xF0) ? REMAP_SLOT(e, 0) : 0xEF;
                    *(s16 *)(e + 2) = (REMAP_SLOT(e, 2) < 0xF0) ? REMAP_SLOT(e, 2) : 0xEF;
                    *(s16 *)(e + 4) = (REMAP_SLOT(e, 4) < 0xF0) ? REMAP_SLOT(e, 4) : 0xEF;
                    e[0x2C] = e[0x24] + *(u8 *)(TEX_ENTRY(obj, e) + 0x10);
                    e[0x2D] = e[0x25] + *(u8 *)(TEX_ENTRY(obj, e) + 0x11);
                    e[0x30] = e[0x26] + *(u8 *)(TEX_ENTRY(obj, e) + 0x10);
                    e[0x31] = e[0x27] + *(u8 *)(TEX_ENTRY(obj, e) + 0x11);
                    e[0x34] = e[0x28] + *(u8 *)(TEX_ENTRY(obj, e) + 0x10);
                    e[0x35] = e[0x29] + *(u8 *)(TEX_ENTRY(obj, e) + 0x11);
                    *(s16 *)(e + 0x32) = *(u16 *)(TEX_ENTRY(obj, e) + 0x14);
                    *(s16 *)(e + 0x2E) = *(u16 *)(TEX_ENTRY(obj, e) + 0x16);
                    if (D_800100B8 & 0x10000)
                    {
                        e[0x23] |= 2;
                    }
                    break;
                case 16:
                    *(s16 *)(e + 0) = (REMAP_SLOT(e, 0) < 0xF0) ? REMAP_SLOT(e, 0) : 0xEF;
                    *(s16 *)(e + 2) = (REMAP_SLOT(e, 2) < 0xF0) ? REMAP_SLOT(e, 2) : 0xEF;
                    *(s16 *)(e + 4) = (REMAP_SLOT(e, 4) < 0xF0) ? REMAP_SLOT(e, 4) : 0xEF;
                    e[0x23] = D_800BFD34[0];
                    if (D_800100B8 & 0x10000)
                    {
                        e[0x23] |= 2;
                    }
                    break;
            }
            e += D_800BFDB4[i];
        }
    }
}

void func_8004DA68(u8 *a, s32 b)
{
    s32 off = *(s32 *)(a + 0x9C);
    u8 *p;

    D_800CDE90 = a;
    D_800CDDB8 = 0;
    p = a + off;
    func_8004D5E0(p, p);
    func_8004D6A4(b);
}
