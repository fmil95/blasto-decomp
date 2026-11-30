/*
 * INIT2 display: double-buffered 640x240 screen and the bevelled
 * window / icon primitives used to draw the dongle checker's dialogs.
 */

#include "init2.h"

/* Data still in the asm .data/.sdata (to migrate with the rest of the object). */
extern RECT D_80069210; /* texture window set for the window background */
extern RECT D_80069218; /* texture window reset */
extern RECT D_80069220;

void func_80058E34(void)
{
    RECT rect = D_80069220;

    ResetGraph(0);
    SetDefDrawEnv(&D_80082818[0].draw, 0, 0, 640, 240);
    SetDefDispEnv(&D_80082818[0].disp, 0, 240, 640, 240);
    SetDefDrawEnv(&D_80082818[1].draw, 0, 240, 640, 240);
    SetDefDispEnv(&D_80082818[1].disp, 0, 0, 640, 240);
    D_80082818[0].disp.screen.y = 16;
    D_80082818[1].disp.screen.y = 16;
    D_80082818[0].disp.screen.x = 0;
    D_80082818[1].disp.screen.x = 0;
    D_80082818[0].disp.screen.h = 240;
    D_80082818[1].disp.screen.h = 240;
    D_80082818[0].disp.screen.w = 0;
    D_80082818[1].disp.screen.w = 0;
    D_800692C4 = &D_80082818[0];
    SetDispMask(1);
    D_80082818[0].draw.isbg = 1;
    D_80082818[1].draw.isbg = 1;
    setRGB0(&D_80082818[0].draw, 16, 16, 16);
    setRGB0(&D_80082818[1].draw, 32, 32, 32);
    D_800692D0 = GetTPage(2, 0, 640, 256);
}

void func_80058FB0(void)
{
}

void func_80058FB8(Window *w, RECT *r, s32 bevel, s32 sunken)
{
    POLY_GT4 *bg = &w->bg;
    s32 i;

    SetPolyGT4(bg);
    setXYWH(bg, r->x, r->y, r->w, r->h);
    setRGB0(bg, 0x10, 0x10, 0x10);
    setRGB1(bg, 0x90, 0x90, 0x90);
    setRGB2(bg, 0x50, 0x50, 0x50);
    setRGB3(bg, 0x10, 0x10, 0x10);
    bg->tpage = D_800692D0;
    setUVWH(bg, 0, 0, r->w, r->h);
    SetTexWindow(&w->texWindow[0], &D_80069210);
    SetTexWindow(&w->texWindow[1], &D_80069218);
    for (i = 0; i < 4; i++)
    {
        SetPolyF4(&w->edge[i]);
        SetSemiTrans(&w->edge[i], 1);
    }
    setXY4(&w->edge[0], r->x, r->y, r->x + r->w, r->y, r->x + bevel, r->y + bevel, r->x + r->w - bevel, r->y + bevel);
    setXY4(&w->edge[1], r->x + r->w, r->y, r->x + r->w, r->y + r->h, r->x + r->w - bevel, r->y + bevel,
           r->x + r->w - bevel, r->y + r->h - bevel);
    setXY4(&w->edge[2], r->x, r->y, r->x + bevel, r->y + bevel, r->x, r->y + r->h, r->x + bevel, r->y + r->h - bevel);
    setXY4(&w->edge[3], r->x, r->y + r->h, r->x + r->w, r->y + r->h, r->x + bevel, r->y + r->h - bevel,
           r->x + r->w - bevel, r->y + r->h - bevel);
    if (sunken == 0)
    {
        setRGB0(&w->edge[0], 0x40, 0x40, 0x40);
        setRGB0(&w->edge[1], 0, 0, 0);
        setRGB0(&w->edge[2], 0x40, 0x40, 0x40);
        setRGB0(&w->edge[3], 0, 0, 0);
    }
    else
    {
        setRGB0(&w->edge[0], 0, 0, 0);
        setRGB0(&w->edge[1], 0x40, 0x40, 0x40);
        setRGB0(&w->edge[2], 0, 0, 0);
        setRGB0(&w->edge[3], 0x40, 0x40, 0x40);
    }
    ClearOTag(w->ot, 8);
    AddPrim(&w->ot[0], &w->texWindow[0]);
    AddPrim(&w->ot[1], &w->bg);
    AddPrim(&w->ot[2], &w->texWindow[1]);
    for (i = 0; i < 4; i++)
    {
        AddPrim(&w->ot[3 + i], &w->edge[i]);
    }
}

void func_8005946C(Icon *icon, RECT *r, s32 bevel, s32 sunken, RECT *tex)
{
    POLY_FT4 *image = &icon->image;
    s32 i;

    SetPolyFT4(image);
    setXYWH(image, r->x, r->y, r->w, r->h);
    setRGB0(image, 0x80, 0x80, 0x80);
    setUVWH(image, tex->x, tex->y, tex->w, tex->h);
    image->tpage = GetTPage(2, 0, 640, 256);
    for (i = 0; i < 4; i++)
    {
        SetPolyF4(&icon->edge[i]);
        SetSemiTrans(&icon->edge[i], 1);
    }
    setXY4(&icon->edge[0], r->x, r->y, r->x + r->w, r->y, r->x + bevel, r->y + bevel, r->x + r->w - bevel,
           r->y + bevel);
    setXY4(&icon->edge[1], r->x + r->w, r->y, r->x + r->w, r->y + r->h, r->x + r->w - bevel, r->y + bevel,
           r->x + r->w - bevel, r->y + r->h - bevel);
    setXY4(&icon->edge[2], r->x, r->y, r->x + bevel, r->y + bevel, r->x, r->y + r->h, r->x + bevel,
           r->y + r->h - bevel);
    setXY4(&icon->edge[3], r->x, r->y + r->h, r->x + r->w, r->y + r->h, r->x + bevel, r->y + r->h - bevel,
           r->x + r->w - bevel, r->y + r->h - bevel);
    if (sunken == 0)
    {
        setRGB0(&icon->edge[0], 0x80, 0x80, 0x80);
        setRGB0(&icon->edge[1], 0, 0, 0);
        setRGB0(&icon->edge[2], 0x80, 0x80, 0x80);
        setRGB0(&icon->edge[3], 0, 0, 0);
    }
    else
    {
        setRGB0(&icon->edge[0], 0, 0, 0);
        setRGB0(&icon->edge[1], 0x80, 0x80, 0x80);
        setRGB0(&icon->edge[2], 0, 0, 0);
        setRGB0(&icon->edge[3], 0x80, 0x80, 0x80);
    }
    ClearOTag(icon->ot, 6);
    AddPrim(&icon->ot[0], &icon->image);
    for (i = 0; i < 4; i++)
    {
        AddPrim(&icon->ot[1 + i], &icon->edge[i]);
    }
}

/* Dialog with the icon in the top right corner. */
void func_80059908(Dialog *d, RECT *r, s32 bevel, s32 sunken, RECT *tex)
{
    RECT rect;

    func_80058FB8(&d->window, r, bevel, sunken);
    rect.x = r->x + r->w - bevel - 32;
    rect.y = r->y + bevel;
    rect.w = 32;
    rect.h = 16;
    func_8005946C(&d->icon, &rect, bevel, sunken, tex);
    ClearOTag(d->ot, 3);
    AddPrims(&d->ot[0], &d->window.ot[0], &d->window.ot[7]);
    AddPrims(&d->ot[1], &d->icon.ot[0], &d->icon.ot[5]);
}

/* Dialog with the icon centred horizontally, two thirds of the way down. */
void func_800599DC(Dialog *d, RECT *r, s32 bevel, s32 sunken, RECT *tex)
{
    RECT rect;

    rect.w = tex->w;
    rect.h = tex->h;
    rect.x = r->x + (r->w - rect.w) / 2;
    rect.y = r->y + ((r->h - rect.h) / 3) * 2;
    func_80058FB8(&d->window, r, bevel, sunken);
    func_8005946C(&d->icon, &rect, 3, 0, tex);
    ClearOTag(d->ot, 3);
    AddPrims(&d->ot[0], &d->window.ot[0], &d->window.ot[7]);
    AddPrims(&d->ot[1], &d->icon.ot[0], &d->icon.ot[5]);
}

void func_80059ACC(Window *w, s32 depth)
{
    AddPrims(D_800692C4->ot + depth + 1, &w->ot[0], &w->ot[7]);
}

void func_80059B04(Dialog *d, s32 depth)
{
    AddPrims(&D_800692C4->ot[depth], &d->ot[0], &d->ot[2]);
}

void func_80059B3C(Dialog *d, s32 depth)
{
    AddPrims(&D_800692C4->ot[depth], &d->ot[0], &d->ot[2]);
}

/* Wait for the frame, flip buffers and show the new one. */
void func_80059B74(void)
{
    DrawSync(0);
    VSync(0);
    D_800692C4 = (D_800692C4 == &D_80082818[0]) ? &D_80082818[1] : &D_80082818[0];
    PutDispEnv(&D_800692C4->disp);
    PutDrawEnv(&D_800692C4->draw);
}

void func_80059BCC(void)
{
    ClearOTagR(D_800692C4->ot, 0x400);
}

void func_80059BF4(void)
{
    DrawOTag(&D_800692C4->ot[0x3FF]);
}
