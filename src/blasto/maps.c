/*
 * maps.c: map screen.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "maps.h"

s16 D_800CD544;

void func_80092920(s32 *obj, u8 *cam)
{
    POLY_F4 poly;
    s32 px, py;
    s32 y = 0, x = 0, done = 0;
    s32 y0, y1, x1;
    s32 x0;
    s32 *size;
    s32 idx;

    SetPolyF4(&poly);
    y1 = 3;
    y0 = 1;
    x1 = 3;
    poly.r0 = 0xFF;
    poly.g0 = 0xFF;
    poly.b0 = 0xFF;
    setSemiTrans(&poly, 1);
    do
    {
        x0 = x * 2 + 1;
        func_800927F8(&px, &py, x0, y0, obj, cam);
        if (px >= 0 && px < (size = *(s32 **)(cam + 0x20))[0] && py >= 0 && py < size[2] &&
            (idx = px + py * size[0], (*(*(u8 **)(cam + 0x54) + (idx / 8)) >> (idx & 7)) & 1))
        {
        }
        else
        {
            poly.x0 = x0;
            poly.y0 = y0;
            poly.x1 = x1;
            poly.y1 = y0;
            poly.x2 = x0;
            poly.y2 = y1;
            poly.x3 = x1;
            poly.y3 = y1;
            DrawPrim(&poly);
        }
        x++;
        x1 += 2;
        if (x == 0xC0)
        {
            y1 += 2;
            y++;
            y0 += 2;
            if (y == 0x60)
            {
                done = 1;
            }
            else
            {
                x1 = 3;
                x = 0;
            }
        }
    } while (!done);
}

void func_80092AD0(s32 a, s32 b)
{
    s32 i = a * 92;
    u8 u = *(u8 *)(D_801FB410 + i);
    u16 h = *(u16 *)(D_801FB40C + i);
    u8 w = *(u8 *)(D_801FB40E + i);

    *(u8 *)(D_801FB410 + i) = 0;
    *(u16 *)(D_801FB40C + i) = b;
    *(u8 *)(D_801FB40E + i) = 0;
#ifdef PLATFORM_PC
    if (pc_side != 0 && a == 1)
    {
        /* the map is put together where the PS1's second buffer was, which
         * Hor+ does not show; the tiles are read from there */
        DRAWENV env;

        SetDefDrawEnv(&env, 0, 0x100, 0x200, 0xF0);
        env.tpage = b;
        env.dtd = 0;
        env.isbg = 0;
        PutDrawEnv(&env);
    }
    else
#endif
    PutDrawEnv((DRAWENV *)(D_801FB3F8 + i));
    *(u8 *)(D_801FB410 + i) = u;
    *(u16 *)(D_801FB40C + i) = h;
    *(u8 *)(D_801FB40E + i) = w;
}

void func_80092B98(s32 n, s32 *obj)
{
    s32 px, py;
    s32 x, y, x0, x1, y0, y1;
    s32 *size;
    u8 *cam;
    s32 idx;
    s32 col = n - n / 3 * 3;

    x0 = col * 0x80;
    if (col == 2)
    {
        x1 = 0x180;
    }
    else
    {
        x1 = x0 + 0x80;
    }
    y0 = (n < 3) ? 0 : (n < 6) ? 0x60 : 0;
    y1 = (n < 3) ? 0x60 : 0xC0;
    for (y = y0; y < y1; y++)
    {
        for (x = x0; x < x1; x++)
        {
            func_800927F8(&px, &py, x, y, obj, *(u8 **)(D_800CDC9C + 0x488));
            if (px >= 0)
            {
                cam = *(u8 **)(D_800CDC9C + 0x488);
                size = *(s32 **)(cam + 0x20);
                if (px < size[0] && py >= 0 && py < size[2])
                {
                    idx = px + py * size[0];
                    *(u8 *)(*(u8 **)(cam + 0x54) + idx / 8) |= 1 << (idx & 7);
                }
            }
        }
    }
}

s32 func_80092D44(void)
{
    s32 n;
    u8 *cam;
    s32 v;

    n = SCRIPT_ARG(0);
    n &= 0xF;
    if ((u32)n < 9)
    {
        cam = *(u8 **)(D_800CDC9C + 0x488);
        if (cam != NULL)
        {
            v = *(s32 *)(cam + 0x78);
            D_800CD544 = n + 1;
            *(s16 *)(D_800CDC9C + 0x6E) = v + 1;
        }
    }
    return 2;
}

void func_80092D94(POLY_FT4 *p, s32 x, s32 y, s32 u, s32 v, s32 h)
{
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 0x80;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + h;
    p->x3 = x + 0x80;
    p->y3 = y + h;
    p->u0 = u;
    p->v0 = v;
    p->u1 = u - 0x80;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + h;
    p->u3 = u - 0x80;
    p->v3 = v + h;
}

#ifdef NON_MATCHING
/* Same logic; differs in register allocation, stack layout and the order some primitive fields are
 * initialised. */
typedef struct MapEnt
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 id;
    /* 0x08 */ s32 sx;
    /* 0x0C */ s32 ox;
    /* 0x10 */ s32 sy;
    /* 0x14 */ s32 oy;
    /* 0x18 */ s32 rot;
    /* 0x1C */ u8 pad1C[0x28 - 0x1C];
} MapEnt;

typedef struct MapCam
{
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ struct MapCam *next;
    /* 0x18 */ u8 pad18[0x68 - 0x18];
    /* 0x68 */ s32 unk68;
    /* 0x6C */ u8 pad6C[0x70 - 0x6C];
    /* 0x70 */ s32 unk70;
    /* 0x74 */ u8 pad74[0x78 - 0x74];
    /* 0x78 */ s32 key;
} MapCam;

#define MAPG(t, off) (*(t *)(D_800CDC9C + (off)))

extern DISPENV D_801FB4C4;
extern s32 D_800CDF0C;
extern MapCam *D_800CDC6C;
extern u8 D_800C4CE8;
extern char D_800357D0[];
extern char D_800357E4[];
extern char D_80035800[];
extern char D_80035818[];
extern char D_80035834[];
extern char D_800CD614[];
extern char D_800CD618[];
extern MapEnt *func_80050E50(char *name);
extern u32 func_80052C10(char *name);
extern s32 func_80050DCC(char *name, s32 dst);
extern void func_8003E838(s32 dst);
extern s32 func_80061190(s32 a, s32 b);
extern void func_80074698(s32 on);
extern void func_8009191C(void);
extern void func_800A1528(s16 a0, s16 a1, s32 a2, s16 a3, u16 a4, s32 a5);
extern void func_800A1858(s32 on);
extern void func_800A23B0(s32 x, s32 y, char *s, s32 d);

void func_80092DF0(void)
{
    POLY_F4 bg;
    POLY_FT4 tiles[6];
    LINE_F3 arrow;
    LINE_F3 shadow;
    LINE_F2 cross[2];
    char name[0x68];
    LINE_F2 grid;
    POLY_F4 box;
    POLY_FT4 *cur1;
    POLY_FT4 *cur2;
    s16 cx;
    s16 cy;
    s32 hasPlayer;
    MapEnt *table;
    s32 redraw;
    s32 idx;
    s32 frame;
    s32 found;
    s32 i;
    s32 n;
    s32 px;
    s32 pz;
    s32 mx;
    s32 my;
    s32 s;
    s32 a;
    s32 c;
    s32 u;
    s32 v;
    s32 h;
    s32 anim;
    MapCam *cam;
    MapEnt *e;
    POLY_FT4 *cur;

    idx = -1;
    frame = 0;
    found = 1;
    hasPlayer = 0;
    redraw = 1;
    if (D_800CDC18 == 1)
    {
        return;
    }
    DrawSync(0);
    VSync(0);
    PutDispEnv(&D_801FB4C4);
    D_800CDF0C = 0;
    SetPolyFT4(&tiles[0]);
    tiles[0].x0 = -10;
    tiles[0].y0 = -10;
    tiles[0].x1 = -10;
    tiles[0].y1 = -10;
    tiles[0].x2 = -10;
    tiles[0].y2 = -10;
    tiles[0].x3 = -10;
    tiles[0].y3 = -10;
    tiles[0].tpage = GetTPage(0, 2, 0, 0);
    DrawPrim(&tiles[0]);
    SetPolyF4(&bg);
    setRGB0(&bg, 0, 0, 0);
    bg.x0 = SCREEN_LEFT;
    bg.y0 = 0;
    bg.x1 = SCREEN_RIGHT;
    bg.y1 = 0;
    bg.x2 = SCREEN_LEFT;
    bg.y2 = 0xF0;
    bg.x3 = SCREEN_RIGHT;
    bg.y3 = 0xF0;
    table = func_80050E50(D_800357D0);
    if (table != NULL)
    {
        n = func_80052C10(D_800357D0) / sizeof(MapEnt);
        for (i = 0; i < n; i++)
        {
            if (table[i].id == MAPG(s16, 0x6E) - 1)
            {
                idx = i;
            }
        }
    }
    if (idx != -1)
    {
        hasPlayer = 1;
    }
    if (hasPlayer)
    {
        setLineF3(&arrow);
        setLineF3(&shadow);
        setLineF2(&cross[0]);
        setLineF2(&cross[1]);
        setRGB0(&shadow, 0, 0, 0);
        px = *(s32 *)(MAPG(u8 *, 0x54) + 0x1F4);
        pz = *(s32 *)(MAPG(u8 *, 0x54) + 0x1FC);
        e = &table[idx];
        for (cam = D_800CDC6C; cam != NULL; cam = cam->next)
        {
            if (cam->key == *(s32 *)(MAPG(u8 *, 0x488) + 0x78))
            {
                px += cam->unk68;
                pz += cam->unk70;
                break;
            }
        }
        s = e->sx >> 12;
        if (s != 0)
        {
            mx = ((e->rot & 1) ? pz - e->ox : px - e->ox) / s + 0x40;
        }
        else
        {
            mx = 0x40;
        }
        s = e->sy >> 12;
        my = 0x18;
        if (s != 0)
        {
            my = (!(e->rot & 1) ? pz - e->oy : px - e->oy) / s + 0x18;
        }
        a = MAPG(s16, 0x3E) + (e->rot << 10);
        cy = my - (rcos(a) >> 9);
        arrow.x0 = -1;
        arrow.y0 = -1;
        arrow.x1 = -1;
        arrow.y1 = -1;
        arrow.x2 = -1;
        arrow.y2 = -1;
        shadow.x0 = -1;
        shadow.y0 = -1;
        shadow.x1 = -1;
        shadow.y1 = -1;
        shadow.x2 = -1;
        shadow.y2 = -1;
        cross[0].x0 = mx - 4;
        cross[0].x1 = mx + 4;
        cross[1].y0 = my - 2;
        cross[0].y0 = my;
        cross[0].y1 = my;
        cross[1].x0 = mx;
        cross[1].x1 = mx;
        cross[1].y1 = my + 2;
        cx = mx + (rsin(a) >> 8);
    }
    cur2 = NULL;
    cur1 = NULL;
    if (D_800CD544 != 0)
    {
        if ((u16)(D_800CD544 - 1) < 6)
        {
            cur1 = &tiles[D_800CD544 - 1];
        }
        else if ((u16)(D_800CD544 - 7) < 3)
        {
            cur1 = &tiles[D_800CD544 - 7];
            cur2 = &tiles[D_800CD544 - 4];
        }
        func_80092B98(D_800CD544 - 1, (s32 *)&table[idx]);
        D_800CD544 = 0;
    }
    DrawPrim(&bg);
    func_800A1858(1);
    func_800A1528(D_800C4CE8, 1, 0x1000, 1, 1, 1);
    func_800A23B0(0x100, 0xD7, D_800357E4, 0);
    func_800A1858(0);
    SetSemiTrans(&bg, 0);
    for (i = 0; i < 2; i++)
    {
        sprintf(name, D_80035800, MAPG(s16, 0x6E), i ? D_800CD614 : D_800CD618);
        if (func_80050DCC(name, LOWRAM(0x80010100)) == 0)
        {
            rand();
            sprintf(name, D_80035818, 0, i ? D_800CD614 : D_800CD618);
            found = 0;
            if (func_80050DCC(name, LOWRAM(0x80010100)) == 0)
            {
                MAPG(s16, 0x6E) = 0;
                func_80050E50(NULL);
                return;
            }
        }
        func_8003E838(LOWRAM(0x80010100));
        DrawSync(0);
    }
    func_80092AD0(1, GetTPage(0, 2, 0, 0));
    if (idx != -1 && found)
    {
        func_80092920((s32 *)&table[idx], (u8 *)D_800CDC6C);
    }
    func_80092AD0(0, GetTPage(0, 1, 0, 0));
    DrawSync(0);
    for (i = 0; i < 6; i++)
    {
        SetPolyFT4(&tiles[i]);
        u = (i % 3) << 7;
        v = (i / 3) * 0x60;
        setRGB0(&tiles[i], 0x80, 0x80, 0x80);
        func_80092D94(&tiles[i], u | 0x40, v | 0x18, 0, v, 0x60);
        tiles[i].tpage = GetTPage(2, 1, u, 0x100);
    }
    setPolyF4(&box);
    box.x0 = -1;
    box.y0 = -1;
    box.x1 = -1;
    box.y1 = -1;
    box.x2 = -1;
    box.y2 = -1;
    box.x3 = -1;
    box.y3 = -1;
    setRGB0(&box, 0, 0, 0);
    MAPG(s16, 0x164) = 1;
    func_800618E0();
    func_80074698(1);
    while (func_80061190(0, 0x140) == 0)
    {
        DrawSync(0);
        VSync(0);
        frame++;
        func_800618E0();
        if (redraw)
        {
            setLineF2(&grid);
            redraw = 0;
            setRGB0(&grid, 0, 0x14, 0);
            for (i = 0, s = 0x4C; i < 16; i++, s += 0x18)
            {
                grid.x0 = s;
                grid.y0 = 0x18;
                grid.x1 = s;
                grid.y1 = 0xD8;
                DrawPrim(&grid);
            }
            setRGB0(&grid, 0, 0xD, 0);
            for (i = 0, s = 0x20; i < 12; i++, s += 0x10)
            {
                grid.x0 = 0x40;
                grid.y0 = s;
                grid.x1 = 0x1C0;
                grid.y1 = s;
                DrawPrim(&grid);
            }
        }
        if (hasPlayer)
        {
            setRGB0(&arrow, 0, 0, 0);
            DrawPrim(&arrow);
            DrawPrim(&shadow);
        }
        anim = 0;
        DrawPrim(&box);
        box.x0 = -1;
        box.y0 = -1;
        box.x1 = -1;
        box.y1 = -1;
        box.x2 = -1;
        box.y2 = -1;
        box.x3 = -1;
        box.y3 = -1;
        if ((cur = cur1) != NULL && (h = frame * 2) <= 0x60 || (cur = cur2) != NULL && (h = frame * 2 - 0x60) <= 0x60)
        {
            anim = 1;
            func_80092D94(cur, cur->x0, cur->y0, cur->u0, cur->v0, h);
        }
        else if (cur1 != NULL || cur2 != NULL)
        {
            cur = NULL;
            redraw = 1;
            cur2 = NULL;
            cur1 = NULL;
        }
        for (i = 0; i < 6; i++)
        {
            DrawPrim(&tiles[i]);
        }
        if (cur != NULL && ((frame >> 2) & 1))
        {
            func_800A1858(1);
            func_800A23B0((cur->x0 + cur->x1) >> 1, cur->y0 + 0x2A, D_80035834, 0);
            func_800A1858(0);
            box.x0 = cur->x0;
            box.y0 = cur->y0 + 0x2A;
            box.x1 = cur->x0 + 0x80;
            box.y1 = cur->y0 + 0x2A;
            box.x2 = cur->x0;
            box.y2 = cur->y0 + 0x36;
            box.x3 = cur->x0 + 0x80;
            box.y3 = cur->y0 + 0x36;
        }
        if (anim == 0 && hasPlayer)
        {
            e = &table[idx];
            a = MAPG(s16, 0x3E) + (e->rot << 10);
            arrow.x1 = cx + (rsin(a) >> 8);
            arrow.y1 = cy - (rcos(a) >> 9);
            arrow.x2 = cx + (rsin(a + 0x600) >> 9);
            arrow.y2 = cy - (rcos(a + 0x600) >> 10);
            arrow.x0 = cx + (rsin(a - 0x600) >> 9);
            arrow.y0 = cy - (rcos(a - 0x600) >> 10);
            shadow.y0 = arrow.y0 + 1;
            shadow.x0 = arrow.x0 - 1;
            shadow.x1 = arrow.x1 - 1;
            shadow.x2 = arrow.x2 - 1;
            shadow.y1 = arrow.y1 + 1;
            shadow.y2 = arrow.y2 + 1;
            if ((frame >> 3) & 1)
            {
                setRGB0(&arrow, 0xFF, 0xFF, 0xFF);
                DrawPrim(&shadow);
                DrawPrim(&arrow);
            }
            c = -((frame >> 2) & 1) & 0xFF;
            for (i = 0; i < 2; i++)
            {
                setRGB0(&cross[i], c, c, c);
                DrawPrim(&cross[i]);
            }
        }
        for (i = 0; i < 2; i++)
        {
            DrawSync(0);
            VSync(0);
        }
    }
    func_80050E50(NULL);
    MAPG(s16, 0x6E) = 0;
    func_80074698(0);
    func_800618E0();
    func_8009191C();
    MAPG(s16, 0x164) = 0;
}
#else
INCLUDE_ASM(BLASTO_ASM "/maps", func_80092DF0);
#endif

s16 D_800CD432;
s16 D_800CD434;
s16 D_800CD436;
s16 D_800CD51A;
s16 D_800CD51C;
s16 D_800CD51E;
s16 D_800CD520;
s16 D_800CD522;

void func_80093A8C(void)
{
    func_8008B4F8();
    D_800CD432 = 0;
    D_800CD434 = 0;
    D_800CD51A = 0;
    D_800CD51C = -8;
    D_800CD51E = -8;
    D_800CD520 = 0;
    D_800CD522 = 0;
    D_800CD436 = 0;
}

s32 func_80093AD0(void)
{
    script->result = func_8008E160(D_800CDC64 - 0x10, ARG(1), ARG(0), 0);
    return 2;
}

s16 D_800CD524;

s32 func_80093B10(void)
{
    D_800CD524 = *(s32 *)SCRATCHPAD_ADDR(0x8);
    return 2;
}

s32 func_80093B28(void)
{
    s16 v[3];

    if (D_800CDEFC >= 3)
    {
        v[0] = ARG(2);
        v[1] = ARG(3);
        v[2] = ARG(4);
    }
    else
    {
        v[2] = 0;
        v[1] = 0;
        v[0] = 0;
    }
    script->result = func_8008E160(D_800CDC64 - 0x10, ARG(1), ARG(0), v);
    return 2;
}

s32 func_80093BAC(void)
{
    s16 v[3];
    u8 *o;

    v[0] = ARG(1);
    o = D_800CDC64;
    v[1] = ARG(2);
    v[2] = ARG(3);
    script->result = func_8008E160(o - 0x10, ARG(0), ARG(4), v);
    return 2;
}

s32 func_80093C10(void)
{
    func_80092290(D_800CDC64 - 0x10);
    return 2;
}

s32 func_80093C38(void)
{
    func_80091244(D_800CDC64 - 0x10);
    return 2;
}
