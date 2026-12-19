/*
 * cardai.c: memory card screens.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "cardai.h"

const u8 D_80036350[] = "MEMORY CARD";
const u8 D_8003635C[] = "Accessing";
const u8 D_80036368[] = "Memory Card Slot %d";
const u8 D_8003637C[] = "Japanese Game";
const u8 D_8003638C[] = "Unknown Game Type";
const u8 D_800363A0[] = "NO MEMORY CARD IN";
const u8 D_800363B4[] = "MEMORY CARD SLOT %d";
const u8 D_800363C8[] = "Insert a Memory Card";
const u8 D_800363E0[] = "Or Press # to Exit";
const u8 D_800363F4[] = "Memory Card is Full.";
const u8 D_8003640C[] = "Insert another memory card";
const u8 D_80036428[] = "or delete other saved games.";
const u8 D_80036448[] = "Press X For Delete Menu";
const char D_80036460[] = "need %d block to save";
const char D_80036478[] = "currently have %d blocks free";
const char D_80036498[] = "Press X to delete";
const char D_800364AC[] = "Press # to return to previous screen";
const u8 D_800364D4[] = "Delete %s+";
const u8 D_800364E0[] = "Press X to Delete";
const u8 D_800364F4[] = "Are you sure you want";
const u8 D_8003650C[] = "to delete %s+";
const u8 D_8003651C[] = "Deleting";
const u8 D_80036528[] = "Memory Card in";
const u8 D_80036538[] = "is UnFormatted";
const u8 D_80036548[] = "Press X to format";
const u8 D_8003655C[] = "Formatting";
const u8 D_80036568[] = "is formatted";
const u8 D_80036578[] = "Press X to Continue";
const u8 D_8003658C[] = "Can't Format Card";
const u8 D_800365A0[] = "Card might be bad";
const u8 D_800365B4[] = "OverWrite %s";
const u8 D_800365C4[] = "with %s+";
const u8 D_800365D0[] = "Press X to Overwrite";
const u8 D_800365E8[] = "Are you sure you";
const u8 D_800365FC[] = "want to overwrite+";
const u8 D_80036610[] = "Save Completed";
const u8 D_80036620[] = "Load Completed";
const u8 D_80036630[] = "Press X to Start";
const char D_80036644[] = "Save %s+";
const char D_80036650[] = "(ONE MEMORY CARD BLOCK REQUIRED)";
const char D_80036674[] = "Press X to Save";
const u8 D_80036684[] = "Data In %s";
const u8 D_80036690[] = "is bad.  Cannot Load";

s16 D_800CDEB4;

u8 *D_800CDCBC;

s32 D_800CDCFC;

u8 D_800CDBE8;

u8 D_800CD95C;

u8 D_800CD95D;

u8 D_800CDD08;

u8 D_800CDD10;

u8 D_800CDB90;

u8 D_800CDBB8;

s32 D_800CD924;

s16 D_800CDBAC;

s16 D_800CDBB0;

s16 D_800CDBA4;

s32 D_800CD944;

u8 D_800CDB8C;

s32 D_800CD940;

s32 D_800CD93C;

s32 D_800CD94C;

s32 D_800CD950;

void *D_800CD958;

struct SaveHeader *D_800CDB78;

struct SaveBuf *D_800CDB74;

char *D_800CD914;

char *D_800CD930;

s8 D_800CDBA8;

u8 D_800CDB70;

u8 D_800CD954;

u8 D_800CDB88;

u8 D_800CDB9C;

s8 D_800CDC20;

u8 D_800CDCB4;

u8 D_800CDB98;

u8 D_800CDB80;

u8 D_800CDB84;

s8 D_800CDB94;

s16 D_800CDBB4;

s32 D_800CDBBC;

u8 D_800CDBA0;

void *D_800CDDC8;

SaveBuf *D_800CDB6C;

u8 D_800CD977;

s16 D_800CD95E;

SlotStat *D_800CDB58;

char *D_800CD948;

u8 D_800CDB5C;

u8 D_800CDB60;

u8 D_800CDB64;

u8 D_800CDB68;

s16 func_8009DBC8(u8 a0, u8 a1, s32 a2)
{
    s16 state = 0;
    u8 mode = 0xD;
    s32 tmp[2];

    D_800CDB70 = a0;
    D_800CDBA0 = a1;
    D_800CDBBC = a2;
    D_800CD954 = D_8001002C;
    if (D_800CDC9C != NULL)
    {
        *(s16 *)(D_800CDC9C + 0x164) = 1;
    }
    DrawSync(0);
    ClearOTagR((u_long *)(D_800D4178 + (D_800CCCC4 << 13)), 0x800);
    D_800CDCC4 = D_800D4178 + (D_800CCCC4 << 13);
    D_800CDC18 = D_800CCCC4;
    D_800CDD98 = (u8 *)LOWRAM(0x80010100) + (s32)D_24700 / 2 * D_800CCCC4;
    D_800CDDC8 = func_8009BD2C(0x1E00, 0, 1);
    D_800CDBA8 = 0x14;
    func_800A1528(D_800C4CE8[0], 1, 0x1000, 1, 1, 1);
    D_800CDBA4 = func_800A15E8(D_800C4CE8[0]);
    func_8009E078(&state);
    D_800CDB88 = 1;
    D_800CDB90 = 1;
    D_800CDB94 = -1;
    D_800CDB80 = 0;
    D_800CDB84 = 0;
    D_800CDB8C = 0;
    D_800CDBB8 = 0;
    D_800CDB98 = 0xF;
    D_800CDBB4 = 0;
    D_800CDC20 = 0;
    D_800CDCB4 = 0;
    D_800CDBE8 = 0;
    while (state != 1)
    {
        D_800CDBA8--;
        func_800618E0();
        D_800C4C94[mode](D_800CD924, &mode, &state);
        func_8009DE00(&mode);
        if (state != 1)
        {
            func_800A0E5C();
        }
        func_800528C8();
    }
    DrawSync(0);
    if (D_800CDC9C != NULL)
    {
        *(s16 *)(D_800CDC9C + 0x164) = 0;
    }
    func_8009BD9C(D_800CDDC8);
    D_800CD954 = 0;
    return D_800CDBB4;
}
void func_8009DE00(s8 *a0)
{
    if (D_800CDB90 == 0)
    {
        return;
    }
    if (func_80061190(0, 0x1000) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        if (D_800CDB80 != 0)
        {
            D_800CDB80 = 0;
            D_800CDB88 = 1;
            D_800CDB98 = D_800CDB94 - 1;
        }
        else if (D_800CDB84 != 0)
        {
            D_800CDB80 = 1;
            D_800CDB84 = 0;
            D_800CDB98 = D_800CDB94 + 1;
        }
        else if (D_800CDB88 != 0)
        {
            D_800CDB84 = 1;
            D_800CDB88 = 0;
        }
    }
    else if (func_80061190(0, 0x4000) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        if (D_800CDB80 != 0)
        {
            D_800CDB80 = 0;
            D_800CDB84 = 1;
            D_800CDB98 = D_800CDB94 - 1;
        }
        else if (D_800CDB84 != 0)
        {
            D_800CDB88 = 1;
            D_800CDB84 = 0;
        }
        else if (D_800CDB88 != 0)
        {
            D_800CDB80 = 1;
            D_800CDB88 = 0;
            D_800CDB98 = D_800CDB94 + 1;
        }
    }
    else if (func_80061190(0, 0x40) != 0 && D_800CDB84 != 0)
    {
        if (D_800CDD08 != 0 || D_800CDD10 != 0)
        {
            D_8001002C ^= 1;
            func_80073464(func_8007798C(), 0, -2, -2);
        }
    }
    else if (func_80061190(0, 0x40) != 0 && D_800CDB80 != 0 && D_800CDB8C == 0)
    {
        if (D_800CDB9C == 0)
        {
            D_800CDB8C = 1;
            func_80073464(func_8007798C(), 0, -2, -2);
        }
    }
    else if (func_80061190(0, 0x40) != 0 && D_800CDB88 != 0)
    {
        *a0 = 0xD;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
    else if (func_80061190(0, 0x10) != 0 && D_800CDB8C == 0)
    {
        *a0 = 0xD;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}
void func_8009E078(void *state)
{
    POLY_F4 unused; /* leftover local that only sizes the frame */

    setPolyF4(&D_800CE5B0[0]);
    setRGB0(&D_800CE5B0[0], 0xFF, 0xFF, 0xFF);
    setSemiTrans(&D_800CE5B0[0], 1);
    D_800CE5B0[1] = D_800CE5B0[0];
    setPolyF4(&D_800CE5E0[0]);
    setRGB0(&D_800CE5E0[0], 0x80, 0x80, 0x80);
    setSemiTrans(&D_800CE5E0[0], 1);
    D_800CE5E0[1] = D_800CE5E0[0];
    setPolyF4(&D_800CE568[0]);
    setRGB0(&D_800CE568[0], 0x42, 0x42, 0x42);
    D_800CDBAC = 0x6E;
    D_800CDBB0 = 0x23;
    setXYWH(&D_800CE568[0], D_800CDBAC, D_800CDBB0, 0x124, 0xAA);
    D_800CDBAC = 0x82;
    setSemiTrans(&D_800CE568[0], 0);
    D_800CE568[1] = D_800CE568[0];
}

void func_8009E250(s32 a0, s8 *a1, s16 *a2)
{
    if (D_800CD95C != 0)
    {
        D_800CD95C = 0;
        D_800CD95D = 1;
        *a1 = 0;
        return;
    }
    if (D_800CD95D != 0)
    {
        D_800CD95C = 1;
        D_800CD95D = 0;
        *a2 = 1;
    }
}

void func_8009E298(void)
{
}

void func_8009E2A0(s16 a0, u8 *a1, s32 a2)
{
    D_800CDEB4 = a0;
    D_800CDCBC = a1;
    D_800CDCFC = a2;
    D_800CDBE8 = 0;
}

void func_8009E2B8(s32 a0, s8 *done, s16 *state)
{
    s16 r;

    D_800CDD08 = 0;
    D_800CDD10 = 0;
    D_800CDB90 = 0;
    r = func_8009D408(0);
    if (r == 1 || r == -3)
    {
        D_800CDD08 = 1;
    }
    if (D_800CDD08 != 0)
    {
        D_800CDBB8 = 1;
        if (D_800CDD10 == 0)
        {
            D_800CD924 = 0;
        }
    }
    *done = 1;
}

void func_8009E340(s32 a0, u8 *a1, s16 *a2)
{
    s16 x;
    SlotStat *slot;

    func_800A0E5C();
    x = D_800CDBAC;
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 7, D_8003635C);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 8, D_80036368, (a0 >> 4) + 1);
    func_800A0E5C();
    func_800A0E5C();
    slot = func_8009CEAC(a0);
    D_800CDB90 = 1;
    if (slot->type == 1 || slot->type == -3)
    {
        if (slot->status == -4)
        {
            *a1 = 3;
            return;
        }
        D_800CDCB4 = func_8009E458(a0, *a1);
        if (*a2 == 9)
        {
            *a1 = 9;
            *a2 = 0;
            return;
        }
        *a1 = 3;
    }
    else
    {
        *a1 = 2;
    }
}
s16 func_8009E458(s32 port, u8 mode)
{
    CardDirEntry *e;
    u8 *dst;
    s16 n;
    u8 idx;
    s16 len;
    u8 *buf;

    idx = 0;
    e = D_801F3968;
    dst = D_801F88E8;
    n = 0;
    len = strlen(D_800CD914);
    buf = D_800CDDC8;
    if (mode != 9)
    {
        while (e->unk18 != 0xAAAAA)
        {
            if (strncmp(e->name, D_800CD914, len) == 0)
            {
                D_801FB4E0[n++] = idx;
                break;
            }
            e++;
            idx++;
        }
        if (n > 0)
        {
            func_800A0E5C();
            func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_800CD930);
            func_800A0E5C();
            func_800A0E5C();
            if (func_8009D674(e, port, buf) >= 0)
            {
                func_8009E6A4(buf + 4, dst, (u8 *)e);
            }
        }
    }
    else
    {
        while (e->unk18 != 0xAAAAA)
        {
            func_800A0E5C();
            func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_800CD930);
            func_800A0E5C();
            func_800A0E5C();
            if (func_8009D674(e, port, buf) >= 0)
            {
                func_8009E6A4(buf + 4, dst, (u8 *)e);
                buf += 0x200;
                dst += 0x21;
            }
            if (strncmp(e->name, D_800CD914, len) == 0)
            {
                D_801FB4E0[n++] = idx;
            }
            e++;
            idx++;
        }
    }
    return n;
}
void func_8009E6A4(u8 *src, u8 *dst, u8 *a2)
{
    s16 i;

    if ((func_800A2430(REG_ARG(src) REG_ARG_NEXT(dst)) & 0xFF) != 0 && dst[0] != 0xFF)
    {
        return;
    }
    if ((D_800C5251[src[0]] & 7) != 0)
    {
        i = 0;
        do
        {
            dst[i * 2] = ((u16 *)src)[i];
            dst[i * 2 + 1] = ((u16 *)src)[i] >> 8;
            i++;
        } while (i < 0x20);
        dst[i] = 0;
    }
    else
    {
        if (a2[1] == 0x49)
        {
            *(Str14 *)dst = *(Str14 *)D_8003637C;
        }
        else
        {
            *(Str18 *)dst = *(Str18 *)D_8003638C;
        }
        func_8009B3A0();
    }
}

void func_8009E82C(s32 a0, s8 *a1, s16 *a2)
{
    s16 x;
    s16 r;

    *a2 = 0;
    if (D_800CDBA8 < 0)
    {
        D_800CDBA8 = 0x14;
        r = func_8009D408(REG_ARG(a0));
        if (r == 1 || r == -3)
        {
            D_800CDBB8 = 1;
            *a1 = 0;
            return;
        }
        if (a0 < 0x10)
        {
            D_800CDD08 = 0;
        }
        else
        {
            D_800CDD10 = 0;
        }
    }
    x = D_800CDBAC;
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 5, D_800363A0);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 6, D_800363B4, (a0 >> 4) + 1);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 8, D_800363C8);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 9, D_800363E0);
    D_800CDB9C = 1;
    D_800CDB88 = 0;
    if (func_80061190(0, 0x10) != 0)
    {
        *a1 = 0xD;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

void func_8009E9A0(s32 a0, u8 *a1)
{
    SlotStat *slot;
    s32 i;
    s32 v;

    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    D_800CDBA8 = 0x14;
    i = a0 != 0;
    slot = &D_800CDBF0[i];
    v = slot->status;
    switch (v)
    {
        case 1:
            if (D_800CDB70 == 0)
            {
                D_800CDB98 = 0x10;
                D_800CDB80 = 1;
                D_800CDB9C = 0;
                D_800CDB84 = 0;
                D_800CDB88 = 0;
                *a1 = 0xE;
            }
            else if (D_800CDB70 == v)
            {
                *a1 = 0xF;
            }
            break;
        case -4:
            D_800CDB98 = 0xE;
            D_800CDB80 = 1;
            D_800CDB90 = 1;
            *(volatile u8 *)&D_800CDB90 = 1;
            D_800CDB9C = 0;
            D_800CDB88 = 0;
            D_800CDB84 = 0;
            *a1 = 4;
            break;
        case -3:
            *a1 = 1;
            break;
        case -2:
            *a1 = 2;
            break;
    }
}

void func_8009EAB4(s32 a0, s8 *a1)
{
    s8 r;
    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    D_800CDB90 = 0;
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 4, D_800363F4);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 5, D_8003640C);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_80036428);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_80036448);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD944);
    if (func_80061190(0, 0x40) != 0)
    {
        r = 9;
    }
    else if (func_80061190(0, 0x10) != 0)
    {
        r = 0xD;
    }
    else
    {
        return;
    }
    *a1 = r;
    func_80073464(func_8007798C(), 0, -2, -2);
}

#ifdef NON_MATCHING
/* Memory card file list. Close: register allocation and scheduling of the
 * highlight-box prim block differ (the GetTPage arguments get hoisted). */
extern char D_800CD960[];
extern char D_800CD968[];
extern char D_800CD970[];
extern const char D_80036460[];
extern const char D_80036478[];
extern const char D_80036498[];
extern const char D_800364AC[];
extern s16 D_800C4CF4[];
extern DR_MODE D_800CE598[2];
void func_8009EBE4(s32 port, s8 *mode, s16 *state)
{
    u8 up;
    u8 down;
    s16 w;
    s16 i;
    s16 tw;
    s16 x;
    s16 y;
    POLY_F4 *p;
    DR_MODE *dm;

    up = 0;
    down = 0;
    if (func_800A0788(REG_ARG(port)) & 0xFF)
    {
        *mode = 2;
        D_800CD95E = -1;
        return;
    }
    if (D_800CD95E == -1)
    {
        func_8009E458(port, *mode);
        D_800CD95E = 0;
        if (port == 0)
        {
            D_800CDB5C = 0;
        }
        else
        {
            D_800CDB5C = 1;
        }
        D_800CDB58 = &D_800CDBF0[D_800CDB5C];
        D_800CDB60 = D_800CDB58->count;
        D_800CDB90 = 0;
        D_800CDB64 = 0;
        if (D_800CDB60 >= 5)
        {
            D_800CDB68 = 5;
        }
        else
        {
            D_800CDB68 = D_800CDB60;
        }
    }
    if (D_800CDB60 == 0)
    {
        *mode = 1;
        D_800CD95E = -1;
        *state = 0;
        return;
    }
    if (D_800CDB60 >= 6)
    {
        up = D_800CDB64 != 0;
        down = D_800CDB68 < D_800CDB60;
    }
    func_800A14BC(100, 200, 200);
    func_800A1864(D_800CDBAC - 64, D_800CDBB0, D_800CD960);
    w = func_800A163C(D_800CD960) + 20;
    func_800A1864(D_800CDBAC + w - 64, D_800CDBB0, D_800CD968);
    func_800A14BC(-1, -1, -1);
    for (i = D_800CDB64; i < D_800CDB68; i++)
    {
        D_800CDB5C = i - D_800CDB64;
        func_800A1864(D_800CDBAC + ((w - 20) >> 1) - 64, D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 2), D_800CD970,
                      ((u8 *)D_800CDDC8)[(i << 9) + 3]);
        if (D_800CD95E == i)
        {
            tw = func_800A163C(D_801F88E8 + i * 33);
            p = &D_800CE5B0[D_800CCCC4];
            x = D_800CDBAC + w;
            y = D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 2);
            p->x1 = x + (tw - 62);
            p->x0 = x - 66;
            p->x2 = x - 66;
            p->y0 = y - 1;
            p->y1 = y - 1;
            p->x3 = x + (tw - 62);
            p->y2 = y + (D_800C4CF4[0] + 1);
            p->y3 = y + (D_800C4CF4[0] + 1);
            addPrim((s32)D_800CDCC4 + 0x14, p);
            p = &D_800CE5E0[D_800CCCC4];
            p->x0 = x - 68;
            p->y0 = y - 2;
            p->x1 = x + (tw - 60);
            p->y1 = y - 2;
            p->x2 = x - 68;
            p->x3 = x + (tw - 60);
            p->y2 = y + (D_800C4CF4[0] + 2);
            p->y3 = y + (D_800C4CF4[0] + 2);
            addPrim((s32)D_800CDCC4 + 0x14, p);
            SetDrawMode(&D_800CE598[D_800CCCC4], 0, 0, GetTPage(2, 3, 0, 0), NULL);
            dm = &D_800CE598[D_800CCCC4];
            addPrim((s32)D_800CDCC4 + 8, dm);
        }
        func_800A1864(D_800CDBAC + w - 64, D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 2), D_800CD974, D_801F88E8 + i * 33);
    }
    func_800A14BC(200, 50, 50);
    if (down)
    {
        func_800A1864(D_800CDBAC + w - 64, D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 3), D_800CD948);
    }
    if (up)
    {
        func_800A1864(D_800CDBAC + w - 64, D_800CDBB0 + D_800CDBA4, D_800CD948);
    }
    func_800A14BC(100, 200, 200);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 5), D_80036460, 1);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 6), D_80036478, D_800CDB58->pad1);
    if (D_800CD95E >= 0)
    {
        func_800A23B0(256, D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 8), D_80036498, 0);
    }
    func_800A23B0(256, D_800CDBB0 + D_800CDBA4 * (D_800CDB5C + 9), D_800364AC, 0);
    func_800A14BC(-1, -1, -1);
    if (func_80061190(0, 0x1000) != 0)
    {
        if (D_800CD95E == D_800CDB64 && D_800CD95E != 0)
        {
            D_800CD95E--;
            D_800CDB64--;
            D_800CDB68--;
        }
        else if (--D_800CD95E < 0)
        {
            D_800CD95E = 0;
            return;
        }
    }
    else if (func_80061190(0, 0x4000) != 0)
    {
        if (D_800CD95E == D_800CDB68 - 1 && D_800CDB68 != D_800CDB60)
        {
            D_800CD95E++;
            D_800CDB68++;
            D_800CDB64++;
        }
        else if (++D_800CD95E >= D_800CDB60)
        {
            D_800CD95E = D_800CDB60 - 1;
            return;
        }
    }
    else if (func_80061190(0, 0x10) != 0)
    {
        *mode = 1;
        D_800CD95E = -1;
        *state = 0;
    }
    else if (func_80061190(0, 0x40) != 0)
    {
        D_800CDC20 = D_800CD95E;
        *mode = 8;
        *state = 9;
        D_800CD95E = -1;
    }
    else
    {
        return;
    }
    func_80073464(func_8007798C(), 0, -2, -2);
}
#else
INCLUDE_ASM(BLASTO_ASM "/cardai", func_8009EBE4);
#endif
void func_8009F3B4(s32 a0, s8 *a1, s16 *a2)
{
    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    if (*a2 == 9)
    {
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 4, D_800364D4, D_801F88E8 + D_800CDC20 * 33);
    }
    else
    {
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 4, D_800364D4, D_800CDB78->name);
    }
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_800364E0);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800CD940);
    if (func_80061190(0, 0x40) != 0)
    {
        *a1 = 0x13;
        return;
    }
    if (func_80061190(0, 0x10) != 0)
    {
        if (*a2 == 9)
        {
            *a1 = *a2;
        }
        else if (D_800CDB70 == 0)
        {
            *a1 = 0xE;
        }
        else if (D_800CDB70 == 1)
        {
            *a1 = 0xF;
        }
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

void func_8009F538(s32 a0, s8 *a1, s16 *a2)
{
    CardDirEntry *entry;

    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    if (D_800CD954 == 0)
    {
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 5, D_800364F4);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_8003650C, D_801F88E8 + D_800CDC20 * 33);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800364E0);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD944);
    }
    if (func_80061190(0, 0x40) != 0 || D_800CD954 != 0)
    {
        entry = D_801F3968 + D_800CDC20;
        func_80073464(func_8007798C(), 0, -2, -2);
        func_800A0E5C();
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_8003651C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800CD974, D_800CD94C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD974, D_800CD950);
        func_800A0E5C();
        func_800A0E5C();
        func_8009D6A0((char *)entry, a0);
        *a1 = 1;
        return;
    }
    if (func_80061190(0, 0x10) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        if (*a2 == 9)
        {
            *a1 = *a2;
        }
        else if (D_800CDB70 == 0)
        {
            *a1 = 0xE;
        }
        else if (D_800CDB70 == 1)
        {
            *a1 = 0xF;
        }
    }
}

s16 func_8009F7A0(CardDirEntry *entry, s32 port, s16 *state)
{
    SaveBuf *buf = D_800CDB74;
    SaveHeader *hdr = D_800CDB78;
    s32 *tail = (s32 *)((u8 *)buf + 0x200);
    s32 hdrSize = hdr->unk14;
    u8 *end = (u8 *)tail + buf->unk200;
    s32 size;
    s32 result;

    if (buf->unk204 == 1 && *state == 2)
    {
        func_8009D6A0((char *)entry, port);
        func_8009BD9C(D_800CDB74);
        return 1;
    }
    if ((s32)((u8 *)hdr + hdrSize) < (s32)end)
    {
        func_8009BC28(hdr, (u8 *)D_800CDB78 + D_800CDB78->unk14, end - ((u8 *)D_800CDB78 + D_800CDB78->unk14));
    }
    tail[0] -= hdrSize;
    size = tail[0] + 0x200;
    tail[1]--;
    if (size & 0x7F)
    {
        size = ((size >> 7) + 1) << 7;
    }
    result = (s16)func_8009D914(entry, D_800CD914, D_800CDB74, size, port);
    func_8009BD9C(D_800CDB74);
    return result;
}

void func_8009F8B4(s32 a0, s8 *a1)
{
    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_80036528);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_80036368, (a0 >> 4) + 1);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_80036538);
    D_800CDB90 = 0;
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 10, D_80036548);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 11, D_800CD940);
    if (D_800CDB8C != 0 || (D_800CDBA0 != 0 && func_80061190(0, 0x40) != 0))
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        func_800A0E5C();
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_8003655C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_80036350);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD974, D_800CD94C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 10, D_800CD974, D_800CD950);
        func_800A0E5C();
        func_800A0E5C();
        if ((s16)func_8009D3C4(a0) == 1)
        {
            D_800CDB90 = 0;
            *a1 = 5;
        }
        else
        {
            D_800CDB90 = 0;
            *a1 = 6;
        }
        return;
    }
    if (func_80061190(0, 0x10) != 0)
    {
        *a1 = 0xD;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

void func_8009FB2C(s32 a0, s8 *a1)
{
    s16 x = D_800CDBAC;

    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 5, D_80036528);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 6, D_80036368, (a0 >> 4) + 1);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 7, D_80036568);
    func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 9, D_80036578);
    if (func_80061190(0, 0x40) != 0)
    {
        *a1 = 1;
        D_800CDB8C = 0;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

void func_8009FC3C(s32 a0, s8 *a1)
{
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 5, D_8003658C);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_800365A0);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800CD944);
    if (func_80061190(0, 0x10) != 0)
    {
        *a1 = 0xD;
        D_800CDB8C = 0;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

void func_8009FD00(s32 a0, s8 *a1)
{
    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    if (D_800CD954 == 0)
    {
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_800365B4, D_800CDB78->name);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_800365C4, D_800C4BA4 + D_800CDEB4 * 17);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800365D0);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 10, D_800CD944);
    }
    if (func_80061190(0, 0x40) != 0 || D_800CD954 != 0)
    {
        D_800CDB88 = 0;
        *a1 = 0xC;
        return;
    }
    if (func_80061190(0, 0x10) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        func_8009BD9C(D_800CDB74);
        *a1 = 0xD;
    }
}

void func_8009FE68(s32 a0, s8 *a1, s32 a2)
{
    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    if (D_800CD954 == 0)
    {
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 5, D_800365E8);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_800365FC);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800365D0);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD944);
    }
    if (func_80061190(0, 0x40) != 0 || D_800CD954 != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        func_800A0E5C();
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_800CD93C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800CD974, D_800CD94C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD974, D_800CD950);
        func_800A0E5C();
        func_800A0E5C();
        func_800A07E0(a0, a1, a2);
        func_8009BD9C(D_800CDB74);
        *a1 = 0x11;
        return;
    }
    if (func_80061190(0, 0x10) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        func_8009BD9C(D_800CDB74);
        *a1 = 0xD;
    }
}

void func_800A0080(s32 a0, s8 *a1)
{
    s16 x = D_800CDBAC;
    s32 r;

    D_800CDB90 = 0;
    if (D_800CDB70 == 1)
    {
        func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 6, D_80036610);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800CD944);
        r = func_80061190(0, 0x10);
    }
    else
    {
        func_800A1864(x, D_800CDBB0 + D_800CDBA4 * 6, D_80036620);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_80036630);
        r = func_80061190(0, 0x40);
    }
    if (r != 0)
    {
        *a1 = 0xD;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
}

void func_800A018C(void)
{
}

void func_800A0194(void)
{
}

void func_800A019C(s32 port, s8 *mode_arg)
{
    s8 *mode;
    u8 m;
    s16 st;
    s16 r;
    s32 other;
    CardDirEntry *e;
    SlotStat *slot;
    s16 i;
    SaveBuf *b;
    struct SaveHeader *h;

    m = 0x10;
    mode = mode_arg;
    if (D_800CDBA8 < 0)
    {
        D_800CDBA8 = 0x14;
        r = func_8009D408(REG_ARG(port));
        if (r < 0)
        {
            *mode = 2;
            if (D_800CD977 == 0)
            {
                func_8009BD9C(D_800CDB6C);
                D_800CD977 = 1;
            }
            D_8001002C = 0;
            return;
        }
        if (r == -3)
        {
            func_8009D500(port);
            m = 0;
        }
        other = port ^ 0x10;
        r = func_8009D484(other);
        if (r == -3)
        {
            func_8009D500(other);
            m = 0;
        }
        if (m == 0)
        {
            func_8009E2B8(port, (s8 *)&m, &st);
            D_800CDB90 = 1;
        }
    }
    e = &D_801F3968[D_801FB4E0[0]];
    i = port != 0;
    slot = &D_800CDBF0[i];
    if (D_800CDCB4 == 0)
    {
        if (slot->pad1 <= 0)
        {
            *mode = 7;
            D_800CDBE8 = 1;
            if (D_800CD977 == 0)
            {
                func_8009BD9C(D_800CDB6C);
                D_800CD977 = 1;
            }
            return;
        }
    }
    else
    {
        if (D_800CD977 != 0)
        {
            D_800CDB6C = func_8009BD2C(e->unk18, 0, 1);
            func_800A0E5C();
            func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_800CD930);
            func_800A0E5C();
            func_800A0E5C();
            if (func_8009D80C(e, D_800CDB6C, e->unk18, port) < 0)
            {
                *mode = 1;
                func_8009BD9C(D_800CDB6C);
                return;
            }
            D_800CD977 = 0;
        }
        b = D_800CDB6C;
        h = (struct SaveHeader *)((u8 *)b + 0x22C);
        if (b->unk204 > 0)
        {
            *mode = 0xB;
            D_800CDB78 = h;
            D_800CD977 = 1;
            D_800CDB74 = D_800CDB6C;
            return;
        }
    }
    if (D_800CD954 == 0)
    {
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_80036644, D_800C4BA4 + D_800CDEB4 * 17);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_80036650);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 10, D_80036674);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 11, D_800CD940);
    }
    D_800CDB90 = 0;
    if (func_80061190(0, 0x40) != 0 || D_800CD954 != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        func_800A0E5C();
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 7, D_800CD93C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_800CD974, D_800CD94C);
        func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD974, D_800CD950);
        func_800A0E5C();
        *mode = 0xA;
        if (D_800CD977 == 0)
        {
            func_8009BD9C(D_800CDB6C);
        }
        D_800CD977 = 1;
        return;
    }
    func_80061190(0, 0x80);
    if (func_80061190(0, 0x10) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        *mode = 0xD;
        if (D_800CD977 == 0)
        {
            func_8009BD9C(D_800CDB6C);
            D_800CD977 = 1;
        }
        D_800CDB90 = 1;
    }
}

u8 func_800A0614(u8 *buf, SaveHeader *hdr)
{
    u8 unused[8];
    s16 i = 0;
    s32 len = hdr->unk14 - 0x24;
    s32 sum = 0;

    if (len > 0)
    {
        do
        {
            sum += buf[i] + i;
            i++;
        } while (i < len);
    }
    if (sum == hdr->unk18)
    {
        hdr->unk1C = 1;
    }
    return hdr->unk1C;
}

void func_800A0688(s32 a0, s8 *a1)
{
    if (func_800A0788(REG_ARG(a0)) & 0xFF)
    {
        *a1 = 2;
        return;
    }
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 6, D_80036684, D_800CDB78->name);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 8, D_80036690);
    func_800A1864(D_800CDBAC, D_800CDBB0 + D_800CDBA4 * 9, D_800CD940);
    if (func_80061190(0, 0x10) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        *a1 = 0xE;
        if (D_800CD958 != 0)
        {
            func_8009BD9C(D_800CD958);
            D_800CD958 = 0;
        }
    }
}

#ifdef PLATFORM_PC
s32 func_800A0788(s32 port)
#else
s32 func_800A0788(void)
#endif
{
    s32 r = 0;

    if (D_800CDBA8 < 0)
    {
        D_800CDBA8 = 0x14;
        if ((s16)func_8009D408(REG_ARG(port)) < 0)
        {
            r = 1;
            D_8001002C = 0;
        }
    }
    return r;
}

/* Initialised data (.data) of this file. */
#ifdef PLATFORM_PC
/* This .data runs on from one table into the next, as the PS1 link keeps it:
 * - the level list (17-byte entries, D_800C4BA4 on) takes the id of its last
 *   level and its terminator from D_800C4C80;
 * - the text font object (X_800C4CE4, see sdata.c D_800CD988) is the last entry
 *   of D_800C4C94 running on into D_800C4CE8 and D_800C4CF4.
 * MSVC would place them apart (in reverse); grouped sections .data$fn1..6 are
 * merged in name order, so they stay one block. D_800C4BB4 and D_800C4C94, of
 * 64 bytes or more, are 8-aligned: so is their PS1 distance from here. */
#pragma data_seg(".data$fn1")
__declspec(align(8))
#endif
u8 D_800C4BA4[16] = {0x53, 0x50, 0x41, 0x43, 0x45, 0x20, 0x50, 0x4F, 0x52, 0x54, 0x20, 0x31, 0, 0, 0, 0};
#ifdef PLATFORM_PC
#pragma data_seg(".data$fn2")
#endif
u8 D_800C4BB4[204] = {
    0x00, 0x53, 0x50, 0x41, 0x43, 0x45, 0x20, 0x50, 0x4F, 0x52, 0x54, 0x20, 0x32, 0x00, 0x00, 0x00, 0x00, 0x01, 0x53,
    0x50, 0x41, 0x43, 0x45, 0x20, 0x50, 0x4F, 0x52, 0x54, 0x20, 0x33, 0x00, 0x00, 0x00, 0x00, 0x02, 0x55, 0x52, 0x41,
    0x4E, 0x49, 0x41, 0x4E, 0x20, 0x44, 0x55, 0x4E, 0x45, 0x53, 0x00, 0x00, 0x00, 0x07, 0x55, 0x52, 0x41, 0x4E, 0x49,
    0x41, 0x4E, 0x20, 0x43, 0x41, 0x56, 0x45, 0x53, 0x00, 0x00, 0x00, 0x08, 0x55, 0x52, 0x41, 0x4E, 0x49, 0x41, 0x4E,
    0x20, 0x44, 0x45, 0x50, 0x54, 0x48, 0x53, 0x00, 0x00, 0x09, 0x41, 0x4C, 0x49, 0x45, 0x4E, 0x56, 0x49, 0x4C, 0x4C,
    0x45, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x53, 0x50, 0x49, 0x52, 0x45, 0x20, 0x4D, 0x41, 0x5A, 0x45, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x42, 0x4F, 0x53, 0x43, 0x27, 0x53, 0x20, 0x46, 0x4F, 0x52, 0x54, 0x52, 0x45,
    0x53, 0x53, 0x00, 0x11, 0x41, 0x4C, 0x49, 0x45, 0x4E, 0x20, 0x52, 0x55, 0x49, 0x4E, 0x53, 0x20, 0x31, 0x00, 0x00,
    0x00, 0x17, 0x41, 0x4C, 0x49, 0x45, 0x4E, 0x20, 0x53, 0x45, 0x57, 0x45, 0x52, 0x53, 0x00, 0x00, 0x00, 0x00, 0x0E,
    0x41, 0x4C, 0x49, 0x45, 0x4E, 0x20, 0x52, 0x55, 0x49, 0x4E, 0x53, 0x20, 0x32, 0x00, 0x00, 0x00, 0x18, 0x42, 0x4F,
    0x53, 0x43, 0x27, 0x53, 0x20, 0x54, 0x48, 0x52, 0x4F, 0x4E, 0x45, 0x00, 0x00, 0x00};
#ifdef PLATFORM_PC
#pragma data_seg(".data$fn3")
#endif
u16 D_800C4C80[10] = {0x0015, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
void func_8009EBE4();

#ifdef PLATFORM_PC
#pragma data_seg(".data$fn4")
#endif
void (*D_800C4C94[21])() = {
    func_8009E2B8, func_8009E340, func_8009E82C, func_8009E9A0, func_8009F8B4, func_8009FB2C, func_8009FC3C,
    func_8009EAB4, func_8009F3B4, func_8009EBE4, func_800A07E0, func_8009FD00, func_8009FE68, func_8009E250,
    func_800A018C, func_800A019C, func_800A0688, func_800A0080, func_800A0194, func_8009F538, 0};
#ifdef PLATFORM_PC
#pragma data_seg(".data$fn5")
#endif
u8 D_800C4CE8[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xC, 0};
#ifdef PLATFORM_PC
#pragma data_seg(".data$fn6")
#endif
u16 D_800C4CF4[206] = {
    0x000C, 0x0006, 0x0001, 0x0021, 0x005F, 0x00FF, 0x00A0, 0x0040, 0x0006, 0x0C06, 0x000B, 0x0809, 0x0013, 0x0B0C,
    0x001E, 0x0B0B, 0x235A, 0x0B07, 0x0034, 0x0C09, 0x003C, 0x0806, 0x0041, 0x0C06, 0x0046, 0x0C06, 0x004B, 0x0907,
    0x0051, 0x0C09, 0x0059, 0x0C05, 0x005D, 0x0708, 0x0064, 0x0C04, 0x0067, 0x0B0A, 0x0070, 0x0C0B, 0x0C00, 0x0D06,
    0x0C05, 0x0D0B, 0x0C0F, 0x0D0A, 0x0C18, 0x0D09, 0x0C20, 0x0D09, 0x0C28, 0x0D09, 0x0C30, 0x0D09, 0x0C38, 0x0D0B,
    0x0C42, 0x0D0A, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0C4B, 0x0D0A, 0x0C54, 0x0D0B, 0x0C5E, 0x0D0B, 0x0C68, 0x0D0B, 0x1800, 0x0D08, 0x1807, 0x0D09,
    0x1810, 0x0D0B, 0x181A, 0x0D0A, 0x1824, 0x0D06, 0x1829, 0x0D08, 0x1830, 0x0D0B, 0x183A, 0x0D08, 0x1841, 0x0D0A,
    0x184A, 0x0D0A, 0x1853, 0x0D0B, 0x185D, 0x0D0B, 0x1867, 0x0D0C, 0x1872, 0x0D0B, 0x2300, 0x0D0C, 0x230B, 0x0D0B,
    0x2315, 0x0D0A, 0x231E, 0x0D0B, 0x2328, 0x0D0D, 0x2334, 0x0D0B, 0x233E, 0x0D0C, 0x2349, 0x0D0C, 0x2355, 0x0B04,
    0x0028, 0x0C0D, 0x2362, 0x0B04, 0x2367, 0x0B05, 0x236D, 0x0B06, 0x2F00, 0x0806, 0x0C4B, 0x0D0A, 0x0C54, 0x0D0B,
    0x0C5E, 0x0D0B, 0x0C68, 0x0D0B, 0x1800, 0x0D08, 0x1807, 0x0D09, 0x1810, 0x0D0B, 0x181A, 0x0D0A, 0x1824, 0x0D06,
    0x1829, 0x0D08, 0x1830, 0x0D0B, 0x183A, 0x0D08, 0x1841, 0x0D0A, 0x184A, 0x0D0A, 0x1853, 0x0D0B, 0x185D, 0x0D0B,
    0x1867, 0x0D0C, 0x1872, 0x0D0B, 0x2300, 0x0D0C, 0x230B, 0x0D0B, 0x2315, 0x0D0A, 0x231E, 0x0D0B, 0x2328, 0x0D0D,
    0x2334, 0x0D0B, 0x233E, 0x0D0C, 0x2349, 0x0D0C, 0x2F05, 0x0B05, 0x2F09, 0x0C05, 0x2F0D, 0x0B05, 0x2F11, 0x0808,
    0x0000, 0x0000, 0x0000, 0x0000, 0x824F, 0x0030, 0x8260, 0x0041, 0x8281, 0x0061};
#ifdef PLATFORM_PC
#pragma data_seg()
#endif
