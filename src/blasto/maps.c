/*
 * maps.c: map screen.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "maps.h"
#include "world.h"

/* Sprite names (effects2.c, effects.c, actordraw.c). */
const char D_80035764[] = "BLSTPLAS";
const char D_80035770[] = "EXP_16BW";
const char D_8003577C[] = "FIREGLOW";
const char D_80035788[] = "BLSTPLAS";
const char D_80035794[] = "CHARGING";
const char D_800357A0[] = "FIREBALL";
const char D_800357AC[] = "FIREBALL";
const char D_800357B8[] = "FIREGLOW";
const char D_800357C4[] = "EXP_16BW";
/* Map files and captions. */
const char D_800357D0[] = "level1\\maps\\mapinfo";
const char D_800357E4[] = "Press X to exit the map.";
const char D_80035800[] = "level1\\maps\\MAP%d%s.TIM";
const char D_80035818[] = "level1\\maps\\NOMAP%d%s.TIM";
const char D_80035834[] = "Map Bonus";
/* Weapon names (actordraw.c). */
const char D_80035840[] = "FISSION& One Shot Mega-blast";
const char D_80035860[] = "NUKE-O-MATIK& Atomscatter 9000";
const char D_80035880[] = "CHILCO 350& Ice-Blaster";
const char D_80035898[] = "XENOMATIK& Instant alien generator";
const char D_800358BC[] = "LOKENBURN& Heatseek 360";
const char D_800358D4[] = "KRISPI 500& Flamespitter";
const char D_800358F0[] = "ATOMDICER& Rapid-fire plasmatik";
const char D_80035910[] = "%d00 tetrawatt charge-up";
const char D_8003592C[0x30] = "BLASTOMATIK& Death Merchant 220 (Deluxe)";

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

extern LevelNode *D_800CDC6C;
extern s16 D_800CD544;
extern char D_800CD614[]; /* "B" */
extern char D_800CD618[]; /* "A" */
extern u8 D_800C4CE4[];
extern s32 D_800CDF0C;
extern DISPENV D_801FB4B0[];

/* Opens the map: the picture of the level's map with the cells the player has not seen covered, the player's place and direction on
   it, and, when a script asked for it (D_800CD544), the part of the map it is about unfolds and is called a bonus. Waits until
   the player leaves it. */
void func_80092DF0(void)
{
    POLY_F4 cover; /* the whole screen */
    POLY_FT4 tiles[6];
    LINE_F3 arrow[2]; /* where the player looks, and its shadow */
    LINE_F2 cross[2]; /* where the player is */
    char name[104];
    LINE_F2 line;
    POLY_FT4 *unfolding[2]; /* one after the other */
    POLY_F4 text_background;
    DVECTOR place, step;
    s32 index = -1, frames = 0, seen = 1, known = 0; /* seen: the level has a picture; known: its scale as well */
    MapPicture *file, *pictures;
    s32 grid = 1; /* the lines over the picture are to be drawn */
    POLY_FT4 *tile;
    s32 number, count, x, z, map_x, map_y, busy, column, y, colour;

    if (D_800CDC18 == 1)
    {
        return;
    }
    DrawSync(0);
    VSync(0);
    PutDispEnv(&D_801FB4B0[1]);
    D_800CDF0C = 0;
    SetPolyFT4(&tiles[0]);
    setXY4(&tiles[0], -10, -10, -10, -10, -10, -10, -10, -10);
    tiles[0].tpage = GetTPage(0, 2, 0, 0);
    DrawPrim(&tiles[0]);
    SetPolyF4(&cover);
    setRGB0(&cover, 0, 0, 0);
    setXY4(&cover, SCREEN_LEFT, 0, SCREEN_RIGHT, 0, SCREEN_LEFT, 240, SCREEN_RIGHT, 240);
    file = (void *)func_80050E50((char *)D_800357D0);
    if (file != 0)
    {
        count = func_80052C10((char *)D_800357D0) / sizeof(MapPicture);
        for (number = 0, pictures = file; number < count; number++, pictures++)
        {
            if (pictures->level == GAME->map_shown - 1)
            {
                index = number;
            }
        }
    }
    if (index != -1)
    {
        known = 1;
    }
    pictures = file;
    if (known)
    {
        LevelNode *level;
        MapPicture *picture;

        setLineF3(&arrow[0]);
        setLineF3(&arrow[1]);
        setLineF2(&cross[0]);
        setLineF2(&cross[1]);
        setRGB0(&arrow[1], 0, 0, 0);
        x = GAME->player->position.vx;
        z = GAME->player->position.vz;
        picture = &pictures[index];
        for (level = D_800CDC6C; level != 0; level = level->next)
        {
            if (level->number == GAME->level->number)
            {
                x += level->offset.vx;
                z += level->offset.vz;
                break;
            }
        }
        if (picture->scale_x >> 12 != 0)
        {
            map_x = ((picture->flags & 1 ? z : x) - picture->offset_x) / (picture->scale_x >> 12) + 64;
        }
        else
        {
            map_x = 64;
        }
        if (picture->scale_z >> 12 != 0)
        {
            map_y = ((picture->flags & 1 ? x : z) - picture->offset_z) / (picture->scale_z >> 12) + 24;
        }
        else
        {
            map_y = 24;
        }
        step.vx = -(rsin(GAME->view_rotation.vy + picture->flags * 1024) >> 8);
        step.vy = rcos(GAME->view_rotation.vy + picture->flags * 1024) >> 9;
        place.vx = map_x - step.vx;
        place.vy = map_y - step.vy;
        setXY3(&arrow[0], -1, -1, -1, -1, -1, -1);
        setXY3(&arrow[1], -1, -1, -1, -1, -1, -1);
        setXY2(&cross[0], map_x - 4, map_y, map_x + 4, map_y);
        setXY2(&cross[1], map_x, map_y - 2, map_x, map_y + 2);
    }
    unfolding[0] = unfolding[1] = 0;
    if (D_800CD544 != 0)
    {
        if (D_800CD544 >= 1 && D_800CD544 <= 6)
        {
            unfolding[0] = &tiles[D_800CD544 - 1];
        }
        else if (D_800CD544 >= 7 && D_800CD544 <= 9)
        {
            unfolding[0] = &tiles[D_800CD544 - 7];
            unfolding[1] = &tiles[D_800CD544 - 4];
        }
        func_80092B98(D_800CD544 - 1, (s32 *)&pictures[index]);
        D_800CD544 = 0;
    }
    DrawPrim(&cover);
    func_800A1858(1);
    func_800A1528(D_800C4CE4[4], 1, 4096, 1, 1, 1);
    func_800A23B0(256, 215, (char *)D_800357E4, 0);
    func_800A1858(0);
    SetSemiTrans(&cover, 0);
    for (number = 0; number < 2; number++)
    {
        sprintf(name, (char *)D_80035800, GAME->map_shown, number ? D_800CD614 : D_800CD618);
        if (func_80050DCC(name, (void *)PRIMITIVE_AREA) == 0)
        {
            sprintf(name, (char *)D_80035818, rand() % 1, number ? D_800CD614 : D_800CD618);
            seen = 0;
            if (func_80050DCC(name, (void *)PRIMITIVE_AREA) == 0)
            {
                GAME->map_shown = 0;
                func_80050E50(0);
                return;
            }
        }
        (TextureImage *)func_8003E838((u_long *)PRIMITIVE_AREA);
        DrawSync(0);
    }
    func_80092AD0(1, GetTPage(0, 2, 0, 0));
    if (index != -1 && seen)
    {
        func_80092920((s32 *)&pictures[index], (u8 *)D_800CDC6C);
    }
    func_80092AD0(0, GetTPage(0, 1, 0, 0));
    DrawSync(0);
    for (number = 0; number < 6; number++)
    {
        column = number % 3;
        y = number / 3;
        SetPolyFT4(&tiles[number]);
        setRGB0(&tiles[number], 128, 128, 128);
        func_80092D94(&tiles[number], column * 128 + 64, y * 96 + 24, 0, y * 96, 96);
        tiles[number].tpage = GetTPage(2, 1, column * 128, 256);
    }
    setPolyF4(&text_background);
    setRGB0(&text_background, 0, 0, 0);
    setXY4(&text_background, -1, -1, -1, -1, -1, -1, -1, -1);
    GAME->menu_active = 1;
    func_800618E0();
    func_80074698(1);
    while (func_80061190(0, PADRdown | PADselect) == 0)
    {
        DrawSync(0);
        VSync(0);
        func_800618E0();
        frames++;
        if (grid)
        {
            grid = 0;
            setLineF2(&line);
            setRGB0(&line, 0, 20, 0);
            for (number = 0; number < 16; number++)
            {
                setXY2(&line, number * 24 + 76, 24, number * 24 + 76, 216);
                DrawPrim(&line);
            }
            setRGB0(&line, 0, 13, 0);
            for (number = 0; number < 12; number++)
            {
                setXY2(&line, 64, number * 16 + 32, 448, number * 16 + 32);
                DrawPrim(&line);
            }
        }
        if (known)
        {
            setRGB0(&arrow[0], 0, 0, 0);
            DrawPrim(&arrow[0]);
            DrawPrim(&arrow[1]);
        }
        busy = 0;
        DrawPrim(&text_background);
        setXY4(&text_background, -1, -1, -1, -1, -1, -1, -1, -1);
        if (((tile = unfolding[0]) != 0 && (y = frames * 2) <= 96) ||
            ((tile = unfolding[1]) != 0 && (y = frames * 2 - 96) <= 96))
        {
            busy = 1;
            func_80092D94(tile, tile->x0, tile->y0, tile->u0, tile->v0, y);
        }
        else if (unfolding[0] != 0 || unfolding[1] != 0)
        {
            grid = 1;
            tile = 0;
            unfolding[0] = unfolding[1] = 0;
        }
        for (number = 0; number < 6; number++)
        {
            DrawPrim(&tiles[number]);
        }
        if (tile != 0 && frames >> 2 & 1)
        {
            func_800A1858(1);
            func_800A23B0((tile->x0 + tile->x1) >> 1, tile->y0 + 42, (char *)D_80035834, 0);
            func_800A1858(0);
            setXY4(&text_background, tile->x0, tile->y0 + 42, tile->x0 + 128, tile->y0 + 42, tile->x0, tile->y0 + 54,
                   tile->x0 + 128, tile->y0 + 54);
        }
        if (!busy && known)
        {
            MapPicture *picture;
            map_x = place.vx;
            map_y = place.vy;
            picture = &pictures[index];
            arrow[0].x1 = map_x + (rsin(GAME->view_rotation.vy + picture->flags * 1024) >> 8);
            arrow[0].y1 = map_y - (rcos(GAME->view_rotation.vy + picture->flags * 1024) >> 9);
            arrow[0].x2 = map_x + (rsin(GAME->view_rotation.vy + picture->flags * 1024 + 1536) >> 9);
            arrow[0].y2 = map_y - (rcos(GAME->view_rotation.vy + picture->flags * 1024 + 1536) >> 10);
            arrow[0].x0 = map_x + (rsin(GAME->view_rotation.vy + picture->flags * 1024 - 1536) >> 9);
            arrow[0].y0 = map_y - (rcos(GAME->view_rotation.vy + picture->flags * 1024 - 1536) >> 10);
            setXY3(&arrow[1], arrow[0].x0 - 1, arrow[0].y0 + 1, arrow[0].x1 - 1, arrow[0].y1 + 1, arrow[0].x2 - 1,
                   arrow[0].y2 + 1);
            if (frames >> 3 & 1)
            {
                setRGB0(&arrow[0], 255, 255, 255);
                DrawPrim(&arrow[1]);
                DrawPrim(&arrow[0]);
            }
            for (number = 0; number < 2; number++)
            {
                colour = frames >> 2 & 1 ? 255 : 0;
                setRGB0(&cross[number], colour, colour, colour);
                DrawPrim(&cross[number]);
            }
        }
        for (number = 0; number < 2; number++)
        {
            DrawSync(0);
            VSync(0);
        }
    }
    func_80050E50(0);
    GAME->map_shown = 0;
    func_80074698(0);
    func_800618E0();
    func_8009191C();
    GAME->menu_active = 0;
}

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
    script->result = (s32)func_8008E160((struct PlayerEntity *)(D_800CDC64 - 0x10), ARG(1), ARG(0), 0);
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
    script->result = (s32)func_8008E160((struct PlayerEntity *)(D_800CDC64 - 0x10), ARG(1), ARG(0), (SVECTOR *)v);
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
    script->result = (s32)func_8008E160((struct PlayerEntity *)(o - 0x10), ARG(0), ARG(4), (SVECTOR *)v);
    return 2;
}

s32 func_80093C10(void)
{
    func_80092290((struct PlayerEntity *)(D_800CDC64 - 0x10));
    return 2;
}

s32 func_80093C38(void)
{
    func_80091244(D_800CDC64 - 0x10);
    return 2;
}
