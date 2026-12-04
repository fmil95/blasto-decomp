/*
 * texture.c: textures and VRAM.
 */

#include "frontend.h"

typedef struct Script
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ s32 result;
} Script;

register Script *script asm("s7");

typedef struct ScriptArg
{
    /* 0x00 */ s32 type;
    /* 0x04 */ void *ptr;
    /* 0x08 */ s32 value;
    /* 0x0C */ u8 unkC[0x1C - 0xC];
} ScriptArg; /* size 0x1C */

#define ARGS ((ScriptArg *)0x1F800000)

struct TexEntry;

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
void func_80054944(s32 a, s32 b);
void *func_8005EAD0(void *dst, s32 c, u32 size);
s32 func_80056170(s32 a0);
void func_800566B0(s32 a0);
s32 func_800548D4(s32 a);
void func_80054CB4(void);
void func_80054D3C(void);
void func_80055CDC();
void func_8003D13C(void);
s32 func_80056E5C(s32 a0, s32 a1);
void func_80054A88(s32 a, s32 b);
s32 func_80054564(u32 *p, u32 *out);
s32 func_80054BC8(s32 a, s32 b, s32 c, s32 d);
void func_8004A3B8(s32 a, s16 b, s16 c, s16 d, s16 e);
void func_80054B6C(s32 a);
s32 func_800553A0(s32 a, char *b);
void func_8003DC40(char *message);
s32 func_8004B1CC(s32 a, s16 b, s16 c);
void func_8004B054(s32 a, s16 b, s16 c, s16 d, s16 e);
s32 func_800567B0(s32 a);
void func_8003DB38(void *a);
s32 func_8004A540(s32 a, s16 b, s16 c);
void func_80052688(char *name, void *cb, s32 arg, s32 unused, s32 file, s32 line, s32 pad, s32 buf, s32 a8);
s32 func_800556C0(s32 a0, s32 a1, struct TexEntry *a2);
void func_8004DF4C(s32 a, s32 b, s32 c, s32 d);
void func_8004DFC0(s32 *a, s32 b, s32 c, s32 d);
void func_80055544(s16 lvl, s16 idx, u8 bits);
void func_80054654(s32 pkt, s32 a1, s32 flags);
void func_80056880(s32 a0, s32 *a1);
void func_8004B370(s32 a, s16 b);
void func_8004DDAC(s32 a, s32 b, s32 c, s32 d);

/* Data defined elsewhere. */
extern u8 D_801BB308[];
extern void *D_800836E0;
extern u8 D_8007A594[];
extern char D_800837A4[];
extern u8 D_801BB5B0[];
extern s32 D_80083BD0;
extern MATRIX D_80087EF8;
extern MATRIX D_801BC1A0;
extern u8 *D_801BB498[];
extern DR_MODE D_80084568[];
extern DR_MODE D_80084580[];

/* Small data placed by the bss blob (or another file); tentative definitions
 * keep the %gp_rel accesses here. */
s32 D_80083C60;
s32 D_80083BF8;
s32 D_80083B80;
s32 D_80083C50;

/* Small data owned by this file, in address order. */
s32 D_80083758 = 0;
char *D_8008375C = 0;
s32 D_80083760 = 0;
s32 D_80083764 = 0;
s32 D_80083768 = 0;
s32 D_8008376C = 0;
s32 D_80083770 = 0;
s32 D_80083774 = 0;
s32 D_80083778 = 0;
s32 D_8008377C = 0;
s32 D_80083780 = 0;
s32 D_80083784 = 0;
s32 D_80083788 = 0;
s32 D_8008378C = 0x240;
s32 D_80083790 = 0x100;
u16 D_80083794[4] = {0x100, 0x80, 0x40, 0x20};
s32 D_8008379C = 0;
char D_800837A0[4] = "TIM";

s32 func_80054564(u32 *p, u32 *out)
{
    u32 n;
    u32 m;

    if (*p++ != 0x10)
    {
        return -1;
    }
    if ((out[0] = *p++) & 8)
    {
        n = *p >> 2;
        out[1] = (u32)(p + 1);
        out[2] = (u32)(p + 3);
        p += n;
    }
    else
    {
        n = 0;
        out[1] = 0;
        out[2] = 0;
    }
    m = *p;
    out[3] = (u32)(p + 1);
    out[4] = (u32)(p + 3);
    return n + 2 + (m >> 2);
}

s32 func_800545EC(void *tim)
{
    D_80083B80 = (s32)tim;
    return 0;
}
TIM_IMAGE *func_800545F8(TIM_IMAGE *image)
{
    s32 r;

    r = func_80054564((u32 *)D_80083B80, (u32 *)image);
    if (r == -1)
    {
        return 0;
    }
    D_80083B80 = D_80083B80 + r * 4;
    return image;
}
void func_80054654(s32 pkt, s32 a1, s32 flags)
{
    u32 v;

    *(u8 *)(pkt + 3) = 2;
    v = 0xE6000000;
    if (a1 != 0)
    {
        v |= 2;
    }
    if (flags != 0)
    {
        v |= 1;
    }
    *(u32 *)(pkt + 4) = v;
    *(u32 *)(pkt + 8) = 0;
}
void func_80054680(void)
{
    func_80054654((s32)&D_80084568[D_80083BD0], 0, 1);
    func_80054654((s32)&D_80084580[D_80083BD0], 0, 0);
    addPrim(D_80083C1C + 0x7FF, &D_80084568[D_80083BD0]);
    addPrim(D_80083C1C + 1, &D_80084580[D_80083BD0]);
}

void func_80054788(s32 a0, s32 a1, s32 a2, s32 *out0, s32 *out1)
{
    s32 v;
    s32 t;

    v = ((a1 << 2) | D_8007A594[a2]) << ((3 - a0) * 2);
    t = (((v >> 6) & 3) << 7) + 0x200;
    t += ((v >> 4) & 1) << 6;
    t += ((v >> 2) & 1) << 5;
    t += (v & 1) << 4;
    *out0 = t;
    *out1 = (((v >> 8) & 1) << 8) + (((v >> 5) & 1) << 7) + (((v >> 3) & 1) << 6) + (((v >> 1) & 1) << 5);
}

s32 func_80054814(s32 elem, s32 count)
{
    s32 u0;
    s32 data;
    s32 i;

    if ((elem & 3) != 0)
    {
        func_8003D13C();
    }
    u0 = (s32)func_8003DAC8(0x10, 0, 1);
    *(u32 *)(u0 + 0) = count;
    *(u32 *)(u0 + 4) = elem;
    *(u32 *)(u0 + 0xC) = 0;
    data = (s32)func_8003DAC8(count * elem, 0, 1);
    *(u32 *)(u0 + 8) = data;
    for (i = 0; i < count; i++)
    {
        func_80054944(u0, *(u32 *)(u0 + 8) + i * elem);
    }
    return u0;
}
s32 func_800548D4(s32 mgr)
{
    s32 node;
    s32 next;
    s32 p;

    p = *(s32 *)(mgr + 0xC);
    if (p == 0)
    {
        node = (s32)func_8003DB5C(*(s32 *)(mgr + 4), 1);
        return node;
    }
    node = p;
    next = *(s32 *)node;
    *(s32 *)(mgr + 0xC) = next;
    if (next != 0)
    {
        *(s32 *)(next + 4) = 0;
    }
    func_8005EAD0((void *)node, 0, *(u32 *)(mgr + 4));
    return node;
}
void func_80054944(s32 mgr, s32 node)
{
    u32 start;
    u32 next;

    if (mgr == 0)
    {
        func_8003D13C();
    }
    start = *(u32 *)(mgr + 8);
    if ((u32)node < start)
    {
        goto fail;
    }
    if ((u32)node >= start + *(u32 *)(mgr + 4) * *(u32 *)(mgr + 0))
    {
        goto fail;
    }
    next = *(u32 *)(mgr + 0xC);
    *(u32 *)node = next;
    if (next != 0)
    {
        *(u32 *)(next + 4) = node;
    }
    *(u32 *)(node + 4) = 0;
    *(u32 *)(mgr + 0xC) = node;
    return;
fail:
    func_8003DB38((void *)node);
}
void func_800549E0(s32 mgr)
{
    s32 p;
    s32 next;
    s32 head;

    head = mgr + 0xC;
    p = *(s32 *)head;
    while (p != 0)
    {
        next = *(s32 *)p;
        if ((u32)p < *(u32 *)(mgr + 8))
        {
            goto err;
        }
        if ((u32)p > *(u32 *)(mgr + 8) + *(u32 *)(mgr + 4) * *(u32 *)(mgr + 0))
        {
            goto err;
        }
        goto next_iter;
err:
        func_8003DB38((void *)p);
next_iter:
        p = next;
    }
    *(u32 *)head = 0;
    func_8003DB38((void *)*(u32 *)(mgr + 8));
    *(u32 *)(mgr + 8) = 0;
    *(u32 *)(mgr + 0) = 0;
}
void func_80054A88(s32 a0, s32 a1)
{
    s32 s0;
    s32 v1;

    s0 = a1;
    if (a0 == 0)
    {
        return;
    }
    if (*(s32 *)a0 == 0)
    {
        return;
    }
    if (s0 == 0)
    {
        return;
    }
    v1 = *(s32 *)s0;
    if (v1 != 0)
    {
        *(s32 *)(v1 + 4) = *(s32 *)(s0 + 4);
    }
    v1 = *(s32 *)(s0 + 4);
    if (v1 != 0)
    {
        *(s32 *)v1 = *(s32 *)s0;
    }
    else
    {
        *(s32 *)a0 = *(s32 *)s0;
    }
    v1 = *(s32 *)(s0 + 8);
    if (v1 != 0)
    {
        *(s32 *)(v1 + 0xC) = *(s32 *)(s0 + 0xC);
    }
    v1 = *(s32 *)(s0 + 0xC);
    if (v1 != 0)
    {
        *(s32 *)(v1 + 8) = *(s32 *)(s0 + 8);
    }
    else
    {
        D_80083778 = *(s32 *)(s0 + 8);
    }
    func_8004B370(*(s32 *)(s0 + 0x18), *(s16 *)(s0 + 0x1C));
    func_80054944(D_8008376C, s0);
}
void func_80054B6C(s32 a0)
{
    s32 next;
    s32 cur;

    if (a0 != 0)
    {
        cur = *(s32 *)a0;
        if (cur != 0)
        {
            do
            {
                next = *(s32 *)cur;
                func_80054A88(a0, cur);
                cur = next;
            } while (cur != 0);
            *(s32 *)a0 = 0;
        }
    }
}
s32 func_80054BC8(s32 list, s32 obj, s32 b, s32 id)
{
    s32 *node;
    s32 next;
    s32 h;

    node = (s32 *)func_80056E5C(*(s32 *)list, id);
    if (node != 0)
    {
        return (s32)node;
    }
    func_8004DDAC(0xFFFF, obj, b, 0);
    h = func_8004936C(obj, (s16)b, -2, -2);
    if (h == -1)
    {
        return 0;
    }
    node = (s32 *)func_800548D4(D_8008376C);
    next = *(s32 *)list;
    node[0] = next;
    if (next != 0)
    {
        *(s32 *)(next + 4) = (s32)node;
    }
    *(s32 *)list = (s32)node;
    next = D_80083778;
    node[2] = next;
    if (next != 0)
    {
        *(s32 *)(next + 0xC) = (s32)node;
    }
    D_80083778 = (s32)node;
    node[6] = obj;
    node[7] = h;
    node[9] = -1;
    node[8] = id;
    return (s32)node;
}

void func_80054CB4(void)
{
    s32 t;

    t = D_80083778;
    if (t != 0)
    {
        do
        {
            *(s32 *)(t + 0x10) |= 1;
            func_8004A3B8(*(s32 *)(t + 0x18), *(s16 *)(t + 0x1C), 0, 0, 2);
            t = *(s32 *)(t + 8);
        } while (t != 0);
    }
}
s32 func_80054D1C(void)
{
    func_80054CB4();
    return 2;
}
void func_80054D3C(void)
{
    s32 *t;

    t = (s32 *)D_80083778;
    if (t != 0)
    {
        do
        {
            t[4] &= -2;
            t = (s32 *)t[2];
        } while (t != 0);
    }
}
s32 func_80054D78(void)
{
    func_80054D3C();
    return 2;
}
s32 func_80054D98(void)
{
    s32 r;

    r = func_80054BC8(D_80083BF8 + 0x450, *(s32 *)0x1F800008, *(s32 *)0x1F800024, *(s32 *)0x1F800040);
    if (r != 0)
    {
        script->result = *(s32 *)(r + 0x1C);
    }
    else
    {
        script->result = -1;
    }
    return 2;
}
s32 func_80054DF0(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x450), *(s32 *)0x1F800008);
    if (r != 0)
    {
        *(s32 *)(r + 0x20) = *(s32 *)0x1F800024;
    }
    return 2;
}
s32 func_80054E3C(void)
{
    func_80054B6C(D_80083BF8 + 0x450);
    return 2;
}
s32 func_80054E60(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x450), *(s32 *)0x1F800008);
    func_80054A88(D_80083BF8 + 0x450, r);
    return 2;
}
s32 func_80054EA0(void)
{
    s32 r;

    r = func_80054BC8(D_80083BF8 + 0x48, *(s32 *)0x1F800008, *(s32 *)0x1F800024, *(s32 *)0x1F800040);
    if (r != 0)
    {
        script->result = *(s32 *)(r + 0x1C);
    }
    else
    {
        script->result = -1;
    }
    return 2;
}
s32 func_80054EF8(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x48), *(s32 *)0x1F800008);
    func_80054A88(D_80083BF8 + 0x450, r);
    return 2;
}
s32 func_80054F38(void)
{
    s32 r = 2;

    if (D_80083BF8 - 0x10 == D_80083C04->unk54)
    {
        func_8004936C(*(s32 *)0x1F800008, *(s16 *)0x1F800024, -1, -2);
        return r;
    }
    func_8004E10C(D_80083BF8 - 0x10, *(s32 *)0x1F800008, *(s32 *)0x1F800024);
    return r;
}
s32 func_80054FA4(void)
{
    s32 r;
    s32 x;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x450), *(s32 *)0x1F800008);
    x = 0;
    if (r != 0)
    {
        x = *(s32 *)(r + 0x1C);
    }
    script->result = x;
    return 2;
}
s32 func_80054FE8(void)
{
    s32 r;
    s32 x;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x48), *(s32 *)0x1F800008);
    x = 0;
    if (r != 0)
    {
        x = *(s32 *)(r + 0x1C);
    }
    script->result = x;
    return 2;
}
s32 func_8005502C(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x450), *(s32 *)0x1F800008);
    if (r != 0)
    {
        script->result = *(s32 *)(r + 0x2C);
    }
    else
    {
        script->result = 0;
    }
    return 2;
}
s32 func_80055074(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x450), *(s32 *)0x1F800008);
    if (r != 0)
    {
        script->result = *(s32 *)(r + 0x28);
    }
    else
    {
        script->result = 0;
    }
    return 2;
}
s32 func_800550BC(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x450), *(s32 *)0x1F800008);
    if (r != 0)
    {
        *(s32 *)(r + 0x2C) = *(s32 *)0x1F800024;
    }
    return 2;
}
s32 func_80055108(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x450), *(s32 *)0x1F800008);
    if (r != 0)
    {
        *(s32 *)(r + 0x28) = *(s32 *)0x1F800024;
    }
    return 2;
}
s32 func_80055154(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x48), *(s32 *)0x1F800008);
    if (r != 0)
    {
        script->result = *(s32 *)(r + 0x2C);
    }
    else
    {
        script->result = 0;
    }
    return 2;
}
s32 func_8005519C(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x48), *(s32 *)0x1F800008);
    if (r != 0)
    {
        script->result = *(s32 *)(r + 0x28);
    }
    else
    {
        script->result = 0;
    }
    return 2;
}
s32 func_800551E4(void)
{
    s32 r;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x48), ARGS[0].value);
    if (r != 0)
    {
        *(s32 *)(r + 0x2C) = ARGS[1].value;
        func_8004B054(*(s32 *)(r + 0x18), *(s16 *)(r + 0x1C),
                      func_8004B1CC(*(s32 *)(r + 0x18), *(s16 *)(r + 0x1C), -1) + ARGS[1].value, 5, 2);
    }
    return 2;
}

s32 func_80055274(void)
{
    s32 r;
    s32 v;

    r = func_80056E5C(*(s32 *)(D_80083BF8 + 0x48), ARGS[0].value);
    if (r != 0)
    {
        *(s32 *)(r + 0x28) = ARGS[1].value;
        v = (s16)func_8004A540(*(s32 *)(r + 0x18), *(s16 *)(r + 0x1C), -1);
        func_8004A3B8(*(s32 *)(r + 0x18), *(s16 *)(r + 0x1C), v + ARGS[1].value * v / 100, 0, 2);
    }
    return 2;
}

void func_80055330(s32 p, s32 mgr)
{
    s32 next;

    while (p != 0)
    {
        next = *(s32 *)(p + 8);
        if (p != 0)
        {
            func_800566B0(func_80056170(p));
        }
        func_80054944(mgr, p);
        p = next;
    }
}
s32 func_800553A0(s32 a0, char *a1)
{
    s32 s0;

    if (a1 == 0)
    {
        return 0;
    }
    if (func_800567B0((s32)a1) == 0)
    {
        return 0;
    }
    s0 = func_800548D4(D_80083768);
    if (s0 == 0)
    {
        func_800566B0(func_80056170((s32)a1));
        return 0;
    }
    strncpy((char *)s0, a1, 8);
    *(u32 *)(s0 + 8) = *(u32 *)(a0 + 0x45C);
    *(u32 *)(a0 + 0x45C) = s0;
    return 1;
}
s32 func_80055438(void)
{
    script->result = func_800553A0(D_80083BF8 - 0x10, (char *)0x1F80000C);
    return 2;
}
void func_80055468(void)
{
    u8 bits[16] = {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4};
    volatile s32 delay;
    s32 i;
    s32 j;

    func_8003D13C();
    delay = 2;
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < delay; j++)
        {
        }
        func_8003D13C();
        delay *= 4;
    }
    func_8003D13C();
}

void func_80055534(void)
{
}
void func_8005553C(void)
{
}
void func_80055544(s16 lvl, s16 idx, u8 bits)
{
    RECT rect;
    s32 x;
    s32 y;

    D_801BB498[lvl][idx] &= ~bits;
    D_801BB498[lvl][idx] &= ~(bits << 4);
    if (*(s16 *)((u8 *)D_80083C04 + 0x132) != 0)
    {
        D_8008379C = (s32)func_8003DB5C(0x4000, 1);
        func_80054788(lvl, idx, bits, &x, &y);
        rect.w = D_80083794[lvl] >> 1;
        rect.h = D_80083794[lvl];
        rect.x = x;
        rect.y = y;
        LoadImage(&rect, (u_long *)D_8008379C);
    }
    if (D_801BB498[lvl][idx] == 0)
    {
        D_801BB498[lvl][idx] = 0xF;
        if (lvl > 0)
        {
            func_80055544(lvl - 1, idx >> 2, 1 << (idx & 3));
        }
    }
}
const char D_80035A7C[] = "Out of VRAM allocating texture %d %d";
/* VRAM texture slot (see func_800556C0 / func_800568B0). */
typedef struct TexEntry
{
    /* 0x00 */ u32 w : 8;
    /* 0x01 */ u32 h : 8;
    /* 0x02 */ u32 x : 10;
    u32 pad0 : 6;
    /* 0x04 */ u32 y : 10;
    u32 bpp : 4;
    u32 pad1 : 2;
    /* 0x06 */ u32 idx : 8;
    /* 0x07 */ u32 u : 8;
    /* 0x08 */ u32 v : 8;
    /* 0x09 */ u32 clut : 12;
    u32 level : 4;
    /* 0x0B */ u32 bits : 8;
} TexEntry;

extern TexEntry D_80084598;

/* Reserves a w x h slot in the VRAM quadtree; returns 0 when VRAM is full. */
s32 func_800556C0(s32 w, s32 h, TexEntry *entry)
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
            b = D_801BB498[level][i];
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
            D_801BB498[level][i] |= bit;
            func_80054788(level, i, arg, &x, &y);
            if (entry != NULL)
            {
                entry->x = x;
                entry->y = y;
                entry->level = level;
                entry->bits = bit;
                entry->w = ow;
                entry->h = oh;
                entry->idx = i;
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
                b = D_801BB498[i][j];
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
                    D_801BB498[i - 1][j] |= bit;
                    j <<= 2;
                    j |= D_8007A594[bit];
                    bit = 1;
                    D_801BB498[i][j] = 0;
                }
                if (pair != 0)
                {
                    bit = pair;
                }
                else
                {
                    arg = bit;
                }
                D_801BB498[level][j] |= bit;
                func_80054788(level, j, arg, &x, &y);
                if (entry != NULL)
                {
                    entry->x = x;
                    entry->y = y;
                    entry->w = ow;
                    entry->h = oh;
                    entry->level = level;
                    entry->idx = j;
                    entry->bits = bit;
                    entry->u = (x & 0x3F) << 1;
                    entry->v = y;
                }
                return 1;
            } while (++j < count);
        }
    }
    {
        char buf[0x70];

        sprintf(buf, (char *)D_80035A7C, w, h);
        func_8003DC40(buf);
    }
    D_80083774 = 1;
    return 0;
}
void func_80055B58(void)
{
    u8 pad[0x60];
    s32 i;
    s32 c;
    u8 *p;
    u8 *q;

    c = 0xF;
    p = D_801BB5B0;
    D_801BB498[1] = p + 2;
    D_801BB498[0] = p;
    D_801BB498[2] = p + 0xA;
    D_801BB498[3] = p + 0x2A;
    for (i = 0xA9; i >= 0; i--)
    {
        p[i] = c;
    }
    D_801BB5B0[0] = 0xC;
    D_801BB5B0[1] = 1;
    func_800556C0(0x80, 0x80, 0);
    func_800556C0(0x80, 0x80, 0);
    func_800556C0(0x80, 0x80, 0);
    func_800556C0(0x80, 0x80, 0);
    func_80055544(1, 2, 0xC);
    func_80055544(1, 3, 0xC);
    q = D_801BB308;
    for (i = 0x7F; i >= 0; i--)
    {
        q[i] = 0;
    }
    D_801BB308[0] = 1;
    D_801BB308[1] = 1;
}
void func_80055C68(void)
{
}
u16 func_80055C70(void)
{
    s32 i;

    for (i = 0; i < 0x80; i++)
    {
        if (D_801BB308[i] == 0)
        {
            D_801BB308[i] = 1;
            return i;
        }
    }
    func_8003DC40("Out of CLUT space");
    D_80083774 = 1;
    return 0x7F;
}
void func_80055CDC(s32 a0)
{
    if (a0 & 0xFF00)
    {
        D_801BB308[a0 & 0xFF] &= ~(1 << (a0 >> 8));
    }
    else
    {
        D_801BB308[a0] = 0;
    }
}

void func_80055D34(s32 a0)
{
    func_80055CDC(a0);
}
s32 func_80055D54(void)
{
    s32 i;
    s32 b;
    s32 t;

    for (i = 0; i < 0x80; i++)
    {
        t = D_801BB308[i];
        if (t == 1 || t == 0x1E)
        {
            continue;
        }
        for (b = 1; b < 5; b++)
        {
            t = D_801BB308[i];
            if ((t >> b) & 1)
            {
                continue;
            }
            D_801BB308[i] |= 1 << b;
            return (i | (b << 8)) & 0xFFFF;
        }
    }
    return 0x7F;
}
s32 func_80055DE0(u8 *prim, s32 type, s32 abe)
{
    s32 r;
    u8 *prim2;

    r = 0;
    switch (type)
    {
        case 1:
            SetPolyG3((POLY_G3 *)prim);
            prim2 = prim + sizeof(POLY_G3);
            SetPolyG3((POLY_G3 *)prim2);
            break;
        case 0:
            SetPolyF3((POLY_F3 *)prim);
            prim2 = prim + sizeof(POLY_F3);
            SetPolyF3((POLY_F3 *)prim2);
            break;
        case 2:
        case 16:
            SetPolyFT3((POLY_FT3 *)prim);
            prim2 = prim + sizeof(POLY_FT3);
            SetPolyFT3((POLY_FT3 *)prim2);
            break;
        case 4:
            SetPolyF4((POLY_F4 *)prim);
            prim2 = prim + sizeof(POLY_F4);
            SetPolyF4((POLY_F4 *)prim2);
            break;
        case 5:
            SetPolyG4((POLY_G4 *)prim);
            prim2 = prim + sizeof(POLY_G4);
            SetPolyG4((POLY_G4 *)prim2);
            break;
        case 6:
            SetPolyFT4((POLY_FT4 *)prim);
            prim2 = prim + sizeof(POLY_FT4);
            SetPolyFT4((POLY_FT4 *)prim2);
            break;
        case 7:
            SetPolyGT4((POLY_GT4 *)prim);
            prim2 = prim + sizeof(POLY_GT4);
            SetPolyGT4((POLY_GT4 *)prim2);
            break;
        case 3:
        case 17:
            SetPolyGT3((POLY_GT3 *)prim);
            prim2 = prim + sizeof(POLY_GT3);
            SetPolyGT3((POLY_GT3 *)prim2);
            break;
        default:
            goto end;
    }
    SetSemiTrans(prim, abe);
    SetSemiTrans(prim2, abe);
    r = prim[7];
end:
    return r;
}
s32 func_80055F3C(char *name)
{
    char buf[0x20];
    s32 p;
    s32 i;

    p = (s32)D_8008375C;
    if (name == 0)
    {
        return 0;
    }
    if (name[0] == 0)
    {
        return 0;
    }
    for (i = 0; i <= (s32)strlen(name); i++)
    {
        buf[i] = toupper(name[i]);
    }
    for (; p != 0; p = *(s32 *)(p + 0x14))
    {
        if (strcmp(buf, (char *)(p + 0x1C)) == 0)
        {
            return p;
        }
    }
    func_8003D13C();
    return 0;
}

s32 func_80056014(s32 obj, s16 *v)
{
    s32 i;

    for (i = 0; i < *(s32 *)(obj + 0x4C); i++)
    {
        if (v[0] == *(s16 *)(*(s32 *)(obj + 0x50) + i * 0x14) &&
            v[1] == *(s16 *)(*(s32 *)(obj + 0x50) + i * 0x14 + 2) &&
            v[2] == *(s16 *)(*(s32 *)(obj + 0x50) + i * 0x14 + 4))
        {
            return i;
        }
    }
    return -1;
}

void func_80056090(s16 *dst, s16 *src, s32 obj)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    D_80083C60++;
    *(s32 *)(obj + 0x24) += abs(dst[0]);
    *(s32 *)(obj + 0x28) += abs(dst[1]);
    *(s32 *)(obj + 0x2C) += abs(dst[2]);
}
void func_80056114(s32 a0)
{
    s32 t;

    t = *(s32 *)(a0 + 0x28);
    if (t != 0)
    {
        func_80056114(t);
    }
    t = *(s32 *)(a0 + 0x14);
    if (t != 0)
    {
        func_80056114(t);
    }
    *(s16 *)(a0 + 0x470) = 1;
}
s32 func_80056170(s32 a0)
{
    s32 s0;

    s0 = D_80083758;
    while (s0 != 0)
    {
        if (strncmp((char *)(s0 + 8), (char *)a0, 8) == 0)
        {
            return s0;
        }
        s0 = *(s32 *)s0;
    }
    return 0;
}
void func_800561D0(void)
{
}
void func_800561D8(u8 *obj, MATRIX *m, s32 flag)
{
    MATRIX rot;
    MATRIX t;
    VECTOR v;
    long f;

    t = *m;
    t.m[0][1] = m->m[1][0];
    t.m[0][2] = m->m[2][0];
    t.m[1][2] = m->m[2][1];
    t.m[1][0] = m->m[0][1];
    t.m[2][0] = m->m[0][2];
    t.m[2][1] = m->m[1][2];
    rot = t;
    SetRotMatrix(&rot);
    if (flag != 0)
    {
        SetRotMatrix(m);
    }
    RotTrans((SVECTOR *)((u8 *)D_80083C04 + 0xC8), &v, &f);
    D_80087EF8.m[0][0] = v.vx;
    D_80087EF8.m[0][1] = v.vy;
    D_80087EF8.m[0][2] = v.vz;
    RotTrans((SVECTOR *)((u8 *)D_80083C04 + 0xD0), &v, &f);
    D_80087EF8.m[1][0] = v.vx;
    D_80087EF8.m[1][1] = v.vy;
    D_80087EF8.m[1][2] = v.vz;
    RotTrans((SVECTOR *)((u8 *)D_80083C04 + 0xD8), &v, &f);
    D_80087EF8.m[2][0] = v.vx;
    D_80087EF8.m[2][1] = v.vy;
    D_80087EF8.m[2][2] = v.vz;
    if (obj != 0)
    {
        D_80087EF8.m[2][0] = *(s16 *)(obj + 0x368);
        D_80087EF8.m[2][1] = *(s16 *)(obj + 0x36A);
        D_80087EF8.m[2][2] = *(s16 *)(obj + 0x36C);
        D_801BC1A0.m[0][2] = obj[0x370];
        D_801BC1A0.m[1][2] = obj[0x371];
        D_801BC1A0.m[2][2] = obj[0x372];
    }
    SetLightMatrix(&D_80087EF8);
    SetColorMatrix(&D_801BC1A0);
}
void func_80056420(s32 obj)
{
    s32 n;
    s32 o;
    s16 v;

    for (n = *(s32 *)(obj + 0x460); n != 0; n = *(s32 *)n)
    {
        if (*(s32 *)(n + 0x24) != -1 && --*(s32 *)(n + 0x24) == 0)
        {
            func_80054A88(obj + 0x460, n);
            continue;
        }
        if (obj == D_80083C04->unk54)
        {
            continue;
        }
        if (*(s32 *)(n + 0x10) & 1)
        {
            continue;
        }
        for (o = obj; *(s32 *)(o + 0x24) != 0; o = *(s32 *)(o + 0x24))
        {
        }
        func_8004DF4C(o, *(s32 *)(n + 0x18), *(s32 *)(n + 0x1C), *(s32 *)(n + 0x28));
        if (*(s32 *)(n + 0x20) == 0x29A)
        {
            func_8004DFC0((s32 *)o, *(s32 *)(n + 0x18), *(s32 *)(n + 0x1C), *(s32 *)(n + 0x2C));
            continue;
        }
        if (*(s32 *)(n + 0x2C) != 0)
        {
            v = func_8004B1CC(*(s32 *)(n + 0x18), *(s16 *)(n + 0x1C), -1) + *(s32 *)(n + 0x2C);
            if (v < 0)
            {
                v = 0;
            }
            if (v >= 0x80)
            {
                v = 0x7F;
            }
            func_8004B054(*(s32 *)(n + 0x18), *(s16 *)(n + 0x1C), v, 5, 2);
        }
    }
}
void *func_800565B0(char *name, s32 image)
{
    char buf[0x40];
    s32 node;
    s32 head;
    TexInfo *tim;

    node = func_800548D4(D_80083C50);
    strncpy((char *)(node + 8), name, 8);
    head = D_80083758;
    *(s32 *)(node + 0x18) = 1;
    *(s32 *)node = head;
    if (head != 0)
    {
        *(s32 *)(head + 4) = node;
    }
    D_80083758 = node;
    if (image != 0)
    {
        tim = ((TexInfo * (*)(s32)) func_800568B0)(image);
        if (tim == 0)
        {
            ((TexBits *)(node + 0x1C))->h = 0;
            ((TexBits *)(node + 0x1C))->w = 0;
            sprintf(buf, "Texture space unavailable for %s\n", (char *)(node + 8));
            func_8003DCB0(buf);
        }
        else
        {
            *(TexInfo *)(node + 0x1C) = *tim;
        }
    }
    else
    {
        *(s32 *)(node + 0x28) = 1;
    }
    return (void *)node;
}
void func_800566B0(s32 a0)
{
    s32 v1;
    s32 v0;

    if (a0 == 0)
    {
        return;
    }
    *(s32 *)(a0 + 0x18) -= 1;
    if (*(s32 *)(a0 + 0x18) > 0)
    {
        return;
    }
    *(s32 *)(a0 + 0x18) = 0;
    if (*(s32 *)(a0 + 0x28) != 0)
    {
        return;
    }
    if (*(s32 *)(a0 + 0x30) != 0)
    {
        return;
    }
    if ((*(s32 *)(a0 + 0x1C) & 0x3FF0000) != 0)
    {
        if ((*(s32 *)(a0 + 0x20) & 0x3FF) != 0)
        {
            func_80055544((*(u32 *)(a0 + 0x24) >> 20) & 0xF, *(u_char *)(a0 + 0x22), *(u_char *)(a0 + 0x27));
            func_80055D34((*(u32 *)(a0 + 0x24) >> 8) & 0xFFF);
        }
    }
    v1 = *(s32 *)a0;
    if (v1 != 0)
    {
        *(s32 *)(v1 + 4) = *(s32 *)(a0 + 4);
    }
    v0 = *(s32 *)(a0 + 4);
    if (v0 != 0)
    {
        *(s32 *)v0 = *(s32 *)a0;
    }
    else
    {
        D_80083758 = *(s32 *)a0;
    }
    func_80054944(D_80083C50, a0);
}
s32 func_800567B0(s32 name)
{
    char path[0x68];
    s32 r;

    r = func_80056170(name);
    if (r != 0)
    {
        *(s32 *)(r + 0x18) += 1;
    }
    else
    {
        strcpy(path, (char *)func_80052898((char *)name, D_800837A0));
        if (func_80052B18((s32)path) == 0)
        {
            return 0;
        }
        r = (s32)func_800565B0((char *)name, 0);
        func_80052688(path, func_80056880, r, 1, (s32)D_800837A4, 0x915, 1, 0, 0);
    }
    return r;
}

void func_80056880(s32 a0, s32 *a1)
{
    s32 v;
    s32 x;

    if (a0 != 0)
    {
        v = *(s32 *)((s32)D_800836E0 + 0x40);
        x = 2;
        a1[0xC] = a0;
        a1[0xA] = x;
        a1[0xB] = v;
    }
}
#define CLUT_X(id) (((id) & 0xF00) ? (((s32)(id) >> 8) << 6) + 0x2C0 : 0x300)
#define CLUT_Y(id) ((id) & 0xFF)

void *func_800568B0(s32 handle)
{
    TIM_IMAGE image;
    RECT rect;
    s32 bpp;
    u32 clut;
    s32 w;

    func_800545EC((void *)handle);
    func_800545F8(&image);
    rect = *image.prect;
    image.prect = &rect;
    bpp = 4;
    if ((image.mode & 7) == 1)
    {
        bpp = 8;
    }
    D_80084598.bpp = bpp;
    if (rect.x == 0 && rect.y == 0)
    {
        if (bpp == 4)
        {
            clut = (u16)func_80055D54();
        }
        else
        {
            clut = func_80055C70();
        }
        D_80084598.clut = clut;
        if (func_800556C0(image.prect->w * 2, image.prect->h, &D_80084598) == 0)
        {
            func_80055D34(clut);
            return NULL;
        }
        image.prect->x = D_80084598.x;
        image.prect->y = D_80084598.y;
        image.crect->x = CLUT_X(clut);
        image.crect->y = CLUT_Y(clut);
        LoadImage(image.prect, image.paddr);
        if (bpp != 4)
        {
            LoadClut(image.caddr, CLUT_X(D_80084598.clut), CLUT_Y(D_80084598.clut));
        }
        else
        {
            LoadClut2(image.caddr, CLUT_X(D_80084598.clut), CLUT_Y(D_80084598.clut));
        }
    }
    else
    {
        D_80084598.x = image.prect->x;
        D_80084598.y = image.prect->y;
        D_80084598.u = (image.prect->x & 0x3F) << 1;
        D_80084598.v = image.prect->y;
        w = image.prect->w * 2;
        if (bpp == 4)
        {
            D_80084598.w = w >> 1;
        }
        else
        {
            D_80084598.w = w;
        }
        D_80084598.h = image.prect->h;
        D_80084598.clut = image.crect->y;
        LoadImage(image.prect, image.paddr);
        if (!(image.mode & 2))
        {
            LoadClut(image.caddr, image.crect->x, image.crect->y);
        }
    }
    return &D_80084598;
}
