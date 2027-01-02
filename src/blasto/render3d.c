/*
 * render3d.c: GTE-based drawing of 3D shapes.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "render3d.h"
#include "world.h"
#include <inline_c.h>
#ifdef PLATFORM_PC
#include "psxpc.h"
#endif

const S32x3 D_80034D1C = {{1, 3, 16}};

u8 *D_800CDE90;

s32 D_800CDD90;

u8 *D_800CDCE8;

extern s32 D_800CCD38;
extern s32 func_8004EEDC();

Pool *D_800CDC2C;

extern void func_8003D4CC();
extern void func_8009BD9C();

void func_8004DAAC(u8 *ents, u8 *data, s32 count, s32 b, s32 name_arg)
{
    s32 name = name_arg;
    TexEnt *e;
    u8 *pix;
    RECT rect;
    s32 cx;
    s32 i;
    s32 u;
    s32 x;
    s32 t;
    s16 w;
    s32 n;
    u8 *src;
    TexDesc *base;

    base = (TexDesc *)(data + b);
    for (i = 0; i < count; i++)
    {
        if (name != 0)
        {
            e = &D_800D11E0[(*(s16 **)((u8 *)name + 0x5C))[base[i].idx]];
        }
        else
        {
            e = &((TexEnt *)ents)[base[i].idx];
        }
        if (!(e->flags & 1))
        {
            e->flags = (e->flags & ~1) | 2;
            if (name != 0)
            {
                e->clut = func_8003DCDC();
            }
            else
            {
                e->clut = func_8003DBF8();
            }
            e->mode = base[i].mode;
            x = (s16)base[i].w;
            if (base[i].mode == 4)
            {
                x = (s16)base[i].w >> 1;
            }
            if (!func_8003D648(x, base[i].h, e))
            {
                func_8003DC64(e->clut);
                continue;
            }
            e->tpage = GetTPage(base[i].mode != 4, 1, e->x & 0x3C0, e->y & 0x300);
            e->clutid = GetClut((e->clut & 0xF00) ? ((e->clut >> 8) << 6) + 0x2C0 : 0x300, ((u8 *)e)[9]);
            cx = 0x300;
            if (e->clut & 0xF00)
            {
                cx = ((e->clut >> 8) << 6) + 0x2C0;
            }
            e->cx = cx;
            e->cy = ((u8 *)e)[9];
            t = e->x & 0x3F;
            if (base[i].mode == 4)
            {
                u = t << 2;
            }
            else
            {
                u = t << 1;
            }
            e->flags |= 1;
            e->u0 = u;
            e->v0 = ((u8 *)e)[4];
            e->count = 0;
            e->w0 = base[i].w;
            e->h0 = base[i].h;
            e->mode2 = base[i].mode;
            pix = (u8 *)(base[i].off + (s32)&base[i]);
            x = (s16)base[i].w;
            rect.w = base[i].mode == 4 ? x >> 2 : x >> 1;
            rect.h = base[i].h;
            rect.x = e->x;
            rect.y = e->y;
            LoadImage(&rect, (u_long *)pix);
            rect.x = e->cx;
            rect.y = e->cy;
            rect.w = name != 0 ? 0x40 : 0x100;
            rect.h = 1;
            n = (s16)base[i].w * base[i].h;
            src = pix + (base[i].mode == 4 ? n >> 1 : n);
            LoadImage(&rect, (u_long *)src);
        }
        e->count++;
    }
}

void func_8004DE64(Shape *n)
{
    s32 i;
    ShapeEnt *e;
    ShapeEnt *ents;

    if (n->prev != NULL)
    {
        n->prev->next = n->next;
    }
    if (n->next != NULL)
    {
        n->next->prev = n->prev;
    }
    else
    {
        D_800CCC74 = (u8 *)n->prev;
    }
    ents = n->ents;
    if (ents != NULL)
    {
        i = 0;
        while (i < n->count)
        {
            e = &ents[i];
            if (e->fC.b[3] & 1)
            {
                func_8003D4CC((e->f8.w >> 20) & 0xF, e->f4.b[2], e->f8.b[3]);
                func_8003DC64((e->f8.w >> 8) & 0xFFF);
            }
            i++;
        }
    }
    if (n->ents != NULL)
    {
        func_8009BD9C(n->ents);
    }
    func_8009BD9C(n->mem54);
    func_8003C8CC(D_800CD2E4, n);
}

s16 D_800CDDB8;

#ifdef PLATFORM_PC
/* The turkey's model on the disc has two broken frames, 85 and 86: there the four joints of its comb are thousands of
 * units away, and the comb is drawn across the whole screen. Its other frames all have them in the same place. */
static void pc_mend_turkey(u8 *model, char *name)
{
    static const u8 comb[] = {9, 10, 12, 13};
    s32 size = *(s32 *)(model + 0x10); /* of a frame */
    u8 *frames = model + *(s32 *)(model + 0x98);
    u8 *joints = model + *(s32 *)(model + 0x9C);
    s32 i;

    if (strcmp(name, "KFC") != 0 || *(s32 *)(model + 4) != 24 || *(s32 *)(model + 8) != 300 || size != 116)
    {
        return;
    }
    for (i = 0; i < 4; i++)
    {
        /* four bytes for the turn, and four for the place */
        u8 *place = frames + 84 * size + *(u16 *)(joints + comb[i] * 0x1C) + 4;

        memcpy(place + size, place, 4);
        memcpy(place + 2 * size, place, 4);
    }
}
#endif

Shape *func_8004DF88(u8 *data, char *name)
{
    char buf[0x68];
    u8 *h = data;
    Shape *n;
    u8 *p;
    u8 *q;
    s32 i;
    s32 j;
    s32 size;

    if (strcmp(D_800CCDDC, name) == 0)
    {
        return NULL;
    }
    if (*(s32 *)(h + 0xC) != 0x103)
    {
        return NULL;
    }
    if (*(s32 *)h != 0xBADCAFE)
    {
        return NULL;
    }
    n = func_8003C85C(D_800CD2E4);
    n->f48 = *(s32 *)((u8 *)D_800CDC9C + 0x170);
    size = *(s32 *)(h + 0x14) - *(s32 *)(h + 0x70);
    D_800CD8D8 = 1;
    n->mem54 = func_8009BD2C(size, 0, 1);
    D_800CD8D8 = 0;
    if (n == NULL)
    {
        func_8009BD9C(0);
        return NULL;
    }
    func_8009BC28((s32)n->mem54, (s32)h, *(s32 *)(h + 0x14) - *(s32 *)(h + 0x70));
    h = n->mem54;
#ifdef PLATFORM_PC
    pc_mend_turkey(h, name);
#endif
    n->f40 = *(s32 *)(h + 4);
    n->prev = (Shape *)D_800CCC74;
    if (D_800CCC74 != NULL)
    {
        ((Shape *)D_800CCC74)->next = n;
    }
    D_800CCC74 = (u8 *)n;
    strcpy(n->name, name);
    n->count = *(s32 *)(h + 0x68);
    if (*(s32 *)(h + 0x68) != 0)
    {
        n->ents = func_8009BDC0(*(s32 *)(h + 0x68) * 0x28, 1);
        func_8004DAAC((u8 *)n->ents, data, *(s32 *)(h + 0x68), *(s32 *)(h + 0x6C), 0);
    }
    i = 0;
    q = h;
    p = h + *(s32 *)(h + 0x90);
    do
    {
        n->f34 += ((s32 *)q)[6 + i];
        j = 0;
        while (j < ((s32 *)q)[6 + i])
        {
            j++;
            (p + D_800BFE04[i])[3] = D_800BFD24[i];
            p += D_800BFDB4[i];
        }
        i++;
    } while (i < 20);
    func_8004DA68(h, n);
    n->f4C = D_800CDDB8;
    return n;
}

void func_8004E1AC(u8 *p, u32 flags)
{
    s32 i;
    s32 j;
    s32 mask;
    u8 *q;
    u8 *cur;

    if (p != NULL)
    {
        i = 0;
        mask = (flags & 1) << 1;
        q = p;
        p += *(s32 *)(p + 0x90);
        do
        {
            j = 0;
            while (j < ((s32 *)q)[6 + i])
            {
                j++;
                (p + D_800BFE04[i])[3] = D_800BFD24[i] | mask;
                p += D_800BFDB4[i];
            }
            i++;
        } while (i < 20);
    }
}

LitVert *func_8004E24C(u8 *a, s32 semi, s32 r, s32 g, s32 b, s32 f)
{
    S32x3 idx;
    u8 *h;
    LitVert *src;
    LitVert *dst;
    LitVert *buf;
    s32 reuse;
    s32 i;
    s32 j;
    s32 k;
    u8 code;
    u8 cr;
    u8 cg;
    u8 cb;

    idx = D_80034D1C;
    h = *(u8 **)(*(u8 **)(a + 0x64) + 0x54);
    if (h == NULL)
    {
        return NULL;
    }
    src = (LitVert *)(h + *(s32 *)(h + 0x90));
    if (*(u8 **)(a + 0xA4) != NULL)
    {
        h = *(u8 **)(*(u8 **)(a + 0xA4) + 0x54);
        src = (LitVert *)(h + *(s32 *)(*(u8 **)(*(u8 **)(a + 0x64) + 0x54) + 0x90));
    }
    reuse = 0;
    if (*(LitVert **)(a + 0x78) == NULL)
    {
        buf = func_8009BD2C((((s32 *)h)[7] + ((s32 *)h)[9] + ((s32 *)h)[22]) * sizeof(LitVert), 0, 1);
        dst = buf;
        *(LitVert **)(a + 0x78) = buf;
    }
    else
    {
        buf = *(LitVert **)(a + 0x78);
        dst = buf;
        reuse = 1;
    }
    for (i = 0; i < 3; i++)
    {
        k = idx.v[i];
        for (j = 0; j < ((s32 *)h)[6 + k]; j++)
        {
            if (!reuse)
            {
                dst->x = src->x;
                dst->y = src->y;
                dst->z = src->z;
                dst->n[0] = src->n[0];
                dst->n[1] = src->n[1];
                dst->n[2] = src->n[2];
            }
            cr = src->r + (((r - src->r) * f) >> 8);
            cg = src->g + (((g - src->g) * f) >> 8);
            cb = src->b + (((b - src->b) * f) >> 8);
            dst->r = cr;
            dst->g = cg;
            dst->b = cb;
            code = D_800BFD34[0];
            if (semi)
            {
                code |= 2;
            }
            dst->code = code;
            dst++;
            src = (LitVert *)((u8 *)src + D_800BFDB4[k]);
        }
    }
    return buf;
}

extern u_long *D_800CDCC4;
extern s32 D_800CDDA4;
s32 D_800CDEB0;
s32 D_800CDEBC;
extern MATRIX D_801F4788;

#define SHADOW_FACES ((u_long *)D_800CDDA4) /* the faces a shadow can fall on */
/* 60 FPS on PC: the matrix is on the ground already (below). */
#ifdef PLATFORM_PC
#define SHADOW_Y 0
#define SHADOW_EXACT(first, second, third, fourth)                                                                     \
    (psx_exact_copy(&quad->x0, &first), psx_exact_copy(&quad->x1, &second), psx_exact_copy(&quad->x2, &third),         \
     psx_exact_copy(&quad->x3, &fourth))
#else
#define SHADOW_Y (entity->bound_y - entity->position.vy)
#define SHADOW_EXACT(first, second, third, fourth)
#endif

#define shadow_corner(number, place, right, front)                                                                     \
    corners[number].vx = right;                                                                                        \
    corners[number].vy = SHADOW_Y;                                                                                     \
    corners[number].vz = front;                                                                                        \
    gte_ldv0(&corners[number]);                                                                                        \
    gte_rtps();                                                                                                        \
    gte_stsxy(&place)
#define shadow_quad(first, second, third, fourth, top)                                                                 \
    quad = (POLY_GT4 *)D_800CDD98;                                                                                     \
    setPolyGT4((POLY_GT4 *)D_800CDD98);                                                                                \
    D_800CDD98 += sizeof(POLY_GT4);                                                                                    \
    setRGB0(quad, 40, 40, 40);                                                                                         \
    setRGB1(quad, 40, 40, 40);                                                                                         \
    setRGB2(quad, 40, 40, 40);                                                                                         \
    setRGB3(quad, 40, 40, 40);                                                                                         \
    setUV4(quad, 0, top, 127, top, 0, top + 63, 127, top + 63);                                                        \
    WORD(quad->x0) = (first) + (copy & 1) + ((copy & 1) << 16);                                                        \
    WORD(quad->x1) = (second) + (copy & 1) + ((copy & 1) << 16);                                                       \
    WORD(quad->x2) = (third) + (copy & 1) + ((copy & 1) << 16);                                                        \
    WORD(quad->x3) = (fourth) + (copy & 1) + ((copy & 1) << 16);                                                       \
    SHADOW_EXACT(first, second, third, fourth);                                                                        \
    quad->tpage = GetTPage(2, 2, 512, 384);                                                                            \
    SetSemiTrans(quad, 1);                                                                                             \
    addPrim(&D_800CDCC4[depth], quad)

/* Draws an entity's shadow: two pictures on the floor under it, the back and the front half, that darken what is behind them.
   They come from the corner of video memory at 512, 384, which is drawn anew each frame before them: made black, then what
   shadow_list collects; after it the drawing goes back to the screen. */
void func_8004E4F4(PlayerEntity *entity, MATRIX *matrix)
{
    RECT area;
    SVECTOR corners[6];
    MATRIX placed, turned;
    SVECTOR rotation, centre;
    VECTOR unused; // FAKE: unused, but the original frame has it
    /* places on the screen, x and y in one word: the entity's own and the six corners' */
    long middle, front_left, front_right, back_left, back_right, side_left, side_right;
    s32 depth, copy;
    POLY_FT4 *page;
    POLY_GT4 *quad;
    DR_AREA *clip;
    POLY_F4 *black;
#ifdef PLATFORM_PC
    s32 ofx;
    s32 ofy;
    VECTOR ground;
    long flag;
#endif

    if (GAME->menu_active != 0)
    {
        return;
    }
    SHADOW_FACES = 0;
    if (GAME->player_shadow_shown == 0)
    {
        entity->shadow_enabled = 0;
        return;
    }
    entity->shadow_enabled = 0;
    PushMatrix();
    gte_SetRotMatrix(&D_801F4788);
    gte_SetTransMatrix(&D_801F4788);
    centre.vx = entity->position.vx - GAME->view_position.vx;
    centre.vy = entity->position.vy - GAME->view_position.vy;
    centre.vz = entity->position.vz - GAME->view_position.vz;
    gte_ldv0(&centre);
    gte_rtps();
    gte_stsxy(&middle);
    D_800CDEB0 = middle & 0xFFFF;
    gte_stsz(&D_800CDEBC);
    depth = D_800CDEBC + 100 >> 3 & 2047;
    if (depth < 2)
    {
        depth = 2;
    }
    PopMatrix();
    rotation.vx = rotation.vz = 0;
    rotation.vy = GAME->view_rotation.vy;
    RotMatrixYXZ(&rotation, &turned);
    MulMatrix0(&D_801F4788, &turned, &placed);
    placed.t[0] = matrix->t[0];
    placed.t[1] = matrix->t[1];
    placed.t[2] = matrix->t[2];
    PushMatrix();
#ifdef PLATFORM_PC
    /* 60 FPS: the matrix is put on the ground, as how far below the actor
     * that is was another in the step before */
    gte_SetRotMatrix(&placed);
    gte_SetTransMatrix(&placed);
    corners[0].vx = 0;
    corners[0].vz = 0;
    corners[0].vy = entity->bound_y - entity->position.vy;
    RotTrans(&corners[0], &ground, &flag);
    placed.t[0] = ground.vx;
    placed.t[1] = ground.vy;
    placed.t[2] = ground.vz;
    psx_tween_matrix(&placed, entity, -1);
#endif
    gte_SetRotMatrix(&placed);
    gte_SetTransMatrix(&placed);
    page = (POLY_FT4 *)D_800CDD98;
    setPolyFT4((POLY_FT4 *)D_800CDD98);
    setXY4(page, -5, -5, -5, -5, -5, -5, -5, -5);
    page->tpage = getTPage(0, 1, 0, 0);
    addPrim(&D_800CDCC4[depth], page);
    D_800CDD98 += sizeof(POLY_FT4);
    shadow_corner(0, front_left, -700, 400);
    shadow_corner(1, front_right, 700, 400);
    shadow_corner(2, back_left, -700, -400);
    shadow_corner(3, back_right, 700, -400);
    shadow_corner(4, side_left, -700, 0);
    shadow_corner(5, side_right, 700, 0);
    for (copy = 0; copy < 1; copy++)
    {
        shadow_quad(side_left, side_right, back_left, back_right, 192);
        shadow_quad(front_left, front_right, side_left, side_right, 128);
    }
    clip = (DR_AREA *)D_800CDD98;
    D_800CDD98 += sizeof(DR_AREA);
    area.x = 0;
    area.y = D_800CDC18 << 8;
    area.w = 512;
    area.h = 256;
#ifdef PLATFORM_PC
    if (pc_side != 0)
    {
        pc_draw_offset(D_800CDC18, &ofx, &ofy);
        area.x = ofx - pc_side;
        area.y = ofy;
        area.w = 0x200 + pc_side * 2;
    }
#endif
    SetDrawArea(clip, &area);
    addPrim(&D_800CDCC4[depth], clip);
    clip = (DR_AREA *)D_800CDD98;
    D_800CDD98 += sizeof(DR_AREA);
    area.x = 512;
    area.y = 384;
    area.w = 128;
    area.h = 128;
    SetDrawArea(clip, &area);
    black = (POLY_F4 *)D_800CDD98;
    setPolyF4((POLY_F4 *)D_800CDD98);
    D_800CDD98 += sizeof(POLY_F4);
    setXY4(black, 512, 384 - (D_800CDC18 << 8), 641, 384 - (D_800CDC18 << 8), 512, 513 - (D_800CDC18 << 8), 641,
           513 - (D_800CDC18 << 8));
    setRGB0(black, 0, 0, 0);
    D_800CDEB0 = (middle >> 1) - 576;
    D_800CDEBC = (D_800CDEBC >> 3) - (D_800CDC18 << 8) + 448;
#ifdef PLATFORM_PC
    /* the same place in VRAM, from where the frame is drawn now */
    pc_draw_offset(D_800CDC18, &ofx, &ofy);
    black->x0 -= ofx;
    black->x1 -= ofx;
    black->x2 -= ofx;
    black->x3 -= ofx;
    D_800CDEB0 += ofx;
    ofy -= D_800CDC18 << 8;
    black->y0 -= ofy;
    black->y1 -= ofy;
    black->y2 -= ofy;
    black->y3 -= ofy;
    D_800CDEBC -= ofy;
    /* the middle of the shadow's picture is where the actor is */
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    psx_tween_matrix(matrix, entity, 0);
    corners[0].vx = 0;
    corners[0].vy = 0;
    corners[0].vz = 0;
    gte_ldv0(&corners[0]);
    gte_rtps();
    psx_exact_shadow_at(0x240 - ofx, 0x1C0 - (D_800CDC18 << 8) - ofy);
#endif
    SHADOW_FACES = &entity->shadow_list[D_800CDC18];
    *SHADOW_FACES = 0;
    addPrim(&D_800CDCC4[depth], SHADOW_FACES);
    addPrim(&D_800CDCC4[depth], black);
    addPrim(&D_800CDCC4[depth], clip);
    PopMatrix();
}

s32 func_8004EDD0(s8 *p)
{
    return (p[0] << 4) | ((p[3] & 7) << 1);
}

s32 func_8004EDEC(s8 *p)
{
    return (p[1] << 4) | (((u8)p[3] >> 2) & 0xE);
}

s32 func_8004EE08(s8 *p)
{
    return (p[2] << 4) | (((u8)p[3] >> 6) << 2);
}

s32 func_8004EE24(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0xC);
    }
    else
    {
        r = b[4] << ((b[7] & 3) + 3);
    }
    return r;
}

s32 func_8004EE60(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0xE);
    }
    else
    {
        r = b[5] << ((((u8)b[7] >> 2) & 7) + 3);
    }
    return r;
}

s32 func_8004EEA0(u8 *a, s8 *b)
{
    s32 r;

    if (a[7] & 1)
    {
        r = *(s16 *)(a + 0x10);
    }
    else
    {
        r = b[6] << (((u8)b[7] >> 5) + 3);
    }
    return r;
}

typedef struct SkNode
{
    /* 0x00 */ u16 frame;
    /* 0x02 */ u16 verts;
    /* 0x04 */ u16 child;
    /* 0x06 */ u8 end;
    /* 0x07 */ u8 flags;
    /* 0x08 */ s32 bone;
    /* 0x0C */ u8 padC[0x1C - 0xC];
} SkNode;

typedef struct SkHdr
{
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 frameSize;
    /* 0x14 */ u8 pad14[0x94 - 0x14];
    /* 0x94 */ s32 vertOfs;
    /* 0x98 */ s32 frameOfs;
} SkHdr;

typedef struct SkRes
{
    /* 0x00 */ u8 pad0[0x54];
    /* 0x54 */ u8 *data;
} SkRes;

typedef struct SkAct
{
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ SkRes *unk64;
    /* 0x068 */ u8 pad68[0xA4 - 0x68];
    /* 0x0A4 */ SkRes *unkA4;
    /* 0x0A8 */ u8 padA8[0x288 - 0xA8];
    /* 0x288 */ s32 unk288;
    /* 0x28C */ s32 unk28C;
    /* 0x290 */ u8 pad290[0x2A4 - 0x290];
    /* 0x2A4 */ s32 unk2A4;
    /* 0x2A8 */ s32 unk2A8;
    /* 0x2AC */ s32 unk2AC;
    /* 0x2B0 */ s32 unk2B0;
    /* 0x2B4 */ u8 pad2B4[0x2E8 - 0x2B4];
    /* 0x2E8 */ s32 unk2E8;
    /* 0x2EC */ s32 unk2EC;
    /* 0x2F0 */ s16 unk2F0;
    /* 0x2F2 */ s16 unk2F2;
    /* 0x2F4 */ s16 unk2F4;
    /* 0x2F6 */ u8 pad2F6[0x2FA - 0x2F6];
    /* 0x2FA */ s16 unk2FA;
    /* 0x2FC */ u8 pad2FC[0x300 - 0x2FC];
    /* 0x300 */ s32 unk300;
    /* 0x304 */ u8 pad304[0x308 - 0x304];
    /* 0x308 */ s16 unk308;
    /* 0x30A */ s16 unk30A;
    /* 0x30C */ s16 unk30C;
    /* 0x30E */ u8 pad30E[0x318 - 0x30E];
    /* 0x318 */ s32 unk318;
    /* 0x31C */ s32 unk31C;
    /* 0x320 */ u8 pad320[0x350 - 0x320];
    /* 0x350 */ s16 unk350;
    /* 0x352 */ s16 unk352;
    /* 0x354 */ s16 unk354;
    /* 0x356 */ u8 pad356[0x358 - 0x356];
    /* 0x358 */ s32 unk358;
    /* 0x35C */ s32 unk35C;
    /* 0x360 */ u8 *unk360;
    /* 0x364 */ u8 *unk364;
    /* 0x368 */ u8 pad368[0x476 - 0x368];
    /* 0x476 */ s16 unk476;
} SkAct;

#define SCR_ANG (*(SVECTOR *)SCRATCHPAD_ADDR(0))
#define SCR_FB  (*(s8 **)SCRATCHPAD_ADDR(0x8))
#define SCR_SXY (*(s32 **)SCRATCHPAD_ADDR(0xC))
#define SCR_DP  (*(s32 **)SCRATCHPAD_ADDR(0x10))
#define SCR_SZ  (*(s32 **)SCRATCHPAD_ADDR(0x14))
#define SCR_FOG (*(s32 *)SCRATCHPAD_ADDR(0x18))
#define SCR_FA  (*(s8 **)SCRATCHPAD_ADDR(0x1C))

#define ROTX(p)    (((p)[0] << 4) | (((p)[3] & 7) << 1))
#define ROTY(p)    (((p)[1] << 4) | ((s8)(((u8)(p)[3] >> 3) & 7) << 1))
#define ROTZ(p)    (((p)[2] << 4) | ((s8)((u8)(p)[3] >> 6) << 2))
#define LERP(a, b) ((a) + ((((b) - (a)) * D_800CDD04) >> 8))

s32 D_800CDD04;
u8 *D_800CDE8C;
u8 *D_800CDEE4;
s32 D_800CCDD8;
SVECTOR *D_800CDDC0;
extern SVECTOR D_800CCDE4;
extern s32 func_8004EDD0(s8 *p);
extern s32 func_8004EE08(s8 *p);
extern s32 func_8004EE24(u8 *a, s8 *b);
extern s32 func_8004EE60(u8 *a, s8 *b);
extern s32 func_8004EEA0(u8 *a, s8 *b);

/* Recursively pose, light and transform a skinned model's bones, or find one bone's matrix. The
 * scratchpad holds the current angles, frame pointers and output cursors. */
s32 func_8004EEDC();

s32 func_8004EEDC(MATRIX *parent, u8 *base, SkNode *node, SkAct *a, MATRIX *out, s32 target)
{
    MATRIX m;
    MATRIX rot;
    MATRIX pad1; // unused
    SVECTOR unused;
    s32 pad2[12]; // unused
    VECTOR tmp;
    VECTOR scale;
    s32 found;
    SVECTOR *ang;
    s8 **fa;
    s8 **fb;
    MATRIX *rp;
    s32 bone;
    s32 n;
    s32 i;
    SVECTOR *v;
    SkHdr *mdl;
    SkHdr *hdr;

    unused = D_800CCDE4;
    fa = &SCR_FA;
    fb = &SCR_FB;
    rp = &rot;
    found = 0;
    while (1)
    {
        if (a->unk288 > 0 && a->unk288 - 1 < D_800CDD90)
        {
            hdr = (SkHdr *)D_800CDE90;
            D_800CDE8C = a->unk64->data + hdr->frameOfs + hdr->frameSize * (a->unk2AC >> 8);
            if (a->unk476 == 0)
            {
                D_800CDEE4 = a->unk64->data + hdr->frameOfs + hdr->frameSize * (a->unk2B0 >> 8);
            }
            else
            {
                D_800CDEE4 = D_800CDE8C;
            }
            D_800CDD04 = (u8)a->unk2AC;
        }
        else
        {
            hdr = (SkHdr *)D_800CDE90;
            D_800CDE8C = a->unk64->data + hdr->frameOfs + hdr->frameSize * (a->unk2A4 >> 8);
            if (a->unk476 == 0)
            {
                D_800CDEE4 = a->unk64->data + hdr->frameOfs + hdr->frameSize * (a->unk2A8 >> 8);
            }
            else
            {
                D_800CDEE4 = D_800CDE8C;
            }
            D_800CDD04 = (u8)a->unk2A4;
        }
        SCR_FA = (s8 *)D_800CDE8C + node->frame;
        SCR_FB = (s8 *)D_800CDEE4 + node->frame;
        if (((SkAct *)D_800CDCE8)->unk2E8 >= 0x40 || ((SkAct *)D_800CDCE8)->unk2EC >= 0x40 ||
            ((SkAct *)D_800CDCE8)->unk300 >= 0x40 || ((SkAct *)D_800CDCE8)->unk31C >= 0x40)
        {
            bone = node->bone;
        }
        else
        {
            bone = D_800CDD90 + 1;
        }
        if (bone != ((SkAct *)D_800CDCE8)->unk2E8 && bone != ((SkAct *)D_800CDCE8)->unk2EC &&
            bone != ((SkAct *)D_800CDCE8)->unk300)
        {
            SCR_ANG.vx = LERP(ROTX(SCR_FA), ROTX(SCR_FB));
            SCR_ANG.vy = LERP(-ROTY(SCR_FA), -ROTY(SCR_FB));
            SCR_ANG.vz = LERP(-ROTZ(SCR_FA), -ROTZ(SCR_FB));
        }
        else if (bone == ((SkAct *)D_800CDCE8)->unk2E8)
        {
            SCR_ANG.vx = ((SkAct *)D_800CDCE8)->unk2F0;
            SCR_ANG.vy = -((SkAct *)D_800CDCE8)->unk2F2;
            SCR_ANG.vz = -((SkAct *)D_800CDCE8)->unk2F4;
        }
        else if (bone == ((SkAct *)D_800CDCE8)->unk2EC)
        {
            SCR_ANG.vx = LERP(func_8004EDD0(*fa), func_8004EDD0(*fb));
            SCR_ANG.vy = -((SkAct *)D_800CDCE8)->unk2FA - 0x4F;
            SCR_ANG.vz = LERP(-func_8004EE08(*fa), -func_8004EE08(*fb));
        }
        else
        {
            SCR_ANG.vx = ((SkAct *)D_800CDCE8)->unk308;
            SCR_ANG.vy = -((SkAct *)D_800CDCE8)->unk30A;
            SCR_ANG.vz = -((SkAct *)D_800CDCE8)->unk30C;
        }
        if (D_800CDD90 == a->unk318 + 1)
        {
            ang = &SCR_ANG;
            ang->vy = 0;
            RotMatrixZYX(&SCR_ANG, rp);
            if (bone == a->unk31C)
            {
                scale.vx = a->unk350;
                scale.vy = a->unk352;
                scale.vz = a->unk354;
                ScaleMatrix(rp, &scale);
            }
            ang->vx = 0;
            if (a->unk28C == 0)
            {
                SCR_ANG.vy = LERP(func_8004EE60((u8 *)node, *fa), func_8004EE60((u8 *)node, SCR_FB));
            }
            else
            {
                SCR_ANG.vy = -0xDC;
            }
            SCR_ANG.vz = 0;
        }
        else
        {
            RotMatrixZYX(&SCR_ANG, rp);
            if (bone == a->unk31C)
            {
                scale.vx = a->unk350;
                scale.vy = a->unk352;
                scale.vz = a->unk354;
                ScaleMatrix(rp, &scale);
            }
            SCR_ANG.vx = LERP(func_8004EE24((u8 *)node, *fa), func_8004EE24((u8 *)node, *fb));
            SCR_ANG.vy = LERP(func_8004EE60((u8 *)node, *fa), func_8004EE60((u8 *)node, *fb));
            SCR_ANG.vz = LERP(func_8004EEA0((u8 *)node, *fa), func_8004EEA0((u8 *)node, *fb));
        }
        gte_ldv0(&SCR_ANG);
        gte_rtv0tr();
        gte_stlvnl(m.t);
        if (a->unkA4 != NULL && out == NULL)
        {
            v = (SVECTOR *)(a->unkA4->data + ((SkHdr *)a->unkA4->data)->vertOfs + node->verts);
        }
        else
        {
            v = (SVECTOR *)((u8 *)D_800CDE90 + ((SkHdr *)D_800CDE90)->vertOfs + node->verts);
        }
        PushMatrix();
        gte_SetRotMatrix(parent);
        gte_ldclmv(&rp->m[0][0]);
        gte_rtir();
        n = *(s32 *)v;
        v = (SVECTOR *)((u8 *)v + 4);
        gte_stclmv(&m.m[0][0]);
        gte_ldclmv(&rot.m[0][1]);
        gte_rtir();
        i = 0;
        gte_stclmv(&m.m[0][1]);
        gte_ldclmv(&rot.m[0][2]);
        gte_rtir();
        gte_stclmv(&m.m[0][2]);
        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&m);
        if (out == NULL)
        {
#ifdef PLATFORM_PC
            if (D_800CCDD8 == 0)
            {
                psx_tween_matrix(&m, D_800CDCE8, D_800CDD90 + 1);
            }
#endif
            if (D_800CDD90 == ((SkAct *)D_800CDCE8)->unk358 - 1)
            {
                *(MATRIX *)(((SkAct *)D_800CDCE8)->unk360 + 0x80) = m;
            }
            if (D_800CDD90 == ((SkAct *)D_800CDCE8)->unk35C - 1)
            {
                *(MATRIX *)(((SkAct *)D_800CDCE8)->unk364 + 0x80) = m;
            }
            if (D_800CCDD8 == 0)
            {
                SCR_FOG = 0;
                SCR_SXY -= 3;
                SCR_DP -= 3;
                SCR_SZ -= 3;
                for (; i < n - 2;)
                {
                    gte_ldv3(&v[0], (u8 *)v + 0xC, (u8 *)v + 0x18);
                    gte_rtpt();
                    v = (SVECTOR *)((u8 *)v + 0x24);
                    i += 3;
                    if (SCR_FOG != 0)
                    {
                        SCR_DP[2] = SCR_FOG;
                        SCR_DP[1] = SCR_FOG;
                        SCR_DP[0] = SCR_FOG;
                    }
                    SCR_DP += 3;
                    SCR_SZ += 3;
                    SCR_SXY += 3;
                    gte_stsxy3(SCR_SXY, SCR_SXY + 1, SCR_SXY + 2);
#ifndef PLATFORM_PC
                    /* Through SCR_FOG, which is 0 in this branch: the PS1
                     * stores the depth cue at address 0. PC drops it. */
                    gte_stdp(*(s32 **)SCRATCHPAD_ADDR(0x18));
#endif
                    gte_stsz3(SCR_SZ, SCR_SZ + 1, SCR_SZ + 2);
                }
                if (SCR_FOG != 0)
                {
                    SCR_DP[2] = SCR_FOG;
                    SCR_DP[1] = SCR_FOG;
                    SCR_DP[0] = SCR_FOG;
                    SCR_DP += 3;
                }
                SCR_SXY += 3;
                SCR_SZ += 3;
                SCR_SXY -= 1;
                SCR_DP -= 1;
                SCR_SZ -= 1;
                for (; i < n; i++)
                {
                    gte_ldv0(v);
                    gte_rtps();
                    SCR_SXY++;
                    SCR_DP++;
                    SCR_SZ++;
                    gte_stsxy(SCR_SXY);
                    gte_stdp(SCR_DP);
                    gte_stsz(SCR_SZ);
                    v = (SVECTOR *)((u8 *)v + 0xC);
                }
                SCR_SXY++;
                SCR_DP++;
                SCR_SZ++;
            }
            if (D_800CCDD8 != 0)
            {
                for (i = 0; i < n;)
                {
                    gte_ldv0(v);
                    gte_rtv0tr();
                    gte_stlvnl(&tmp);
                    i++;
                    D_800CDDC0->vx = tmp.vx;
                    D_800CDDC0->vy = tmp.vy;
                    D_800CDDC0->vz = tmp.vz;
                    D_800CDDC0++;
                    v = (SVECTOR *)((u8 *)v + 0xC);
                }
            }
        }
        D_800CDD90++;
        if (out != NULL)
        {
            found = D_800CDD90 == target;
            if (found != 0)
            {
                *out = m;
            }
        }
        if (found == 0 && node->child != 0 &&
            func_8004EEDC(&m, base, base + node->child * sizeof(SkNode), (u8 *)a, out, target) != 0)
        {
            found = out != NULL;
        }
        PopMatrix();
        if (found != 0 || node->end == 0xFF)
        {
            break;
        }
        node++;
    }
    return (out != NULL) ? found : (s32)node;
}

void func_8004FCDC(void *actor)
{
}

void func_8004FCE4(void *actor)
{
}

void func_8004FCEC(void)
{
}

void func_8004FCF4(void)
{
}

void func_8004FCFC(void)
{
}

void func_8004FD04(void)
{
}

s32 func_8004FD0C(u8 *o, MATRIX *mat, s32 c)
{
    u8 *x = *(u8 **)(o + 0x64);
    u8 *d = *(u8 **)(x + 0x54);
    u8 *e;
    s32 saved;
    MATRIX m;
    s32 r;

    if (x == NULL)
    {
        return 0;
    }
    d = NULLSAFE(u8 *, d);
    e = d + *(s32 *)(d + 0x9C);
    D_800CDE90 = d;
    D_800CDD90 = 1;
    D_800CDCE8 = o;
    PushMatrix();
    if (c <= 0)
    {
        if (o == *(u8 **)(D_800CDC9C + 0x54))
        {
            saved = *(s16 *)(o + 0x23E);
            *(s16 *)(o + 0x23E) = D_800CCD38;
            RotMatrixYXZ((SVECTOR *)(o + 0x23C), mat);
            *(s16 *)(o + 0x23E) = saved;
        }
        else
        {
            RotMatrixYXZ((SVECTOR *)(o + 0x23C), mat);
        }
        mat->t[0] = *(s32 *)(o + 0x1F4);
        mat->t[1] = *(s32 *)(o + 0x1F8);
        mat->t[2] = *(s32 *)(o + 0x1FC);
        PopMatrix();
        return 1;
    }
    RotMatrixYXZ((SVECTOR *)(o + 0x23C), &m);
    m.t[0] = *(s32 *)(o + 0x1F4);
    m.t[1] = *(s32 *)(o + 0x1F8);
    m.t[2] = *(s32 *)(o + 0x1FC);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    r = func_8004EEDC(&m, e, e, o, mat, c);
    PopMatrix();
    return r;
}

typedef struct R3Model
{
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 pad20[0x24 - 0x20];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 pad28[0x58 - 0x28];
    /* 0x58 */ s32 unk58;
    /* 0x5C */ u8 pad5C[0x90 - 0x5C];
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 pad94[0x9C - 0x94];
    /* 0x9C */ s32 unk9C;
} R3Model;

typedef struct R3Res
{
    /* 0x00 */ u8 pad0[0x54];
    /* 0x54 */ R3Model *unk54;
} R3Res;

typedef struct R3Obj
{
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ struct R3Obj *unk60;
    /* 0x064 */ R3Res *unk64;
    /* 0x068 */ u8 pad68[0x70 - 0x68];
    /* 0x070 */ u8 *unk70;
    /* 0x074 */ u8 pad74[0x78 - 0x74];
    /* 0x078 */ u8 *unk78;
    /* 0x07C */ u8 pad7C[0xA4 - 0x7C];
    /* 0x0A4 */ R3Res *unkA4;
    /* 0x0A8 */ u8 padA8[0xD0 - 0xA8];
    /* 0x0D0 */ s32 unkD0;
    /* 0x0D4 */ u8 padD4[0x1F4 - 0xD4];
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ u8 pad200[0x23C - 0x200];
    /* 0x23C */ SVECTOR unk23C;
    /* 0x244 */ u8 pad244[0x27C - 0x244];
    /* 0x27C */ s32 unk27C;
    /* 0x280 */ u8 pad280[0x37C - 0x280];
    /* 0x37C */ s32 unk37C;
    /* 0x380 */ u8 pad380[0x464 - 0x380];
    /* 0x464 */ s32 unk464;
    /* 0x468 */ u8 unk468;
    /* 0x469 */ u8 pad469;
    /* 0x46A */ u8 unk46A;
    /* 0x46B */ u8 pad46B;
    /* 0x46C */ u8 unk46C;
    /* 0x46D */ u8 pad46D;
    /* 0x46E */ u8 unk46E;
    /* 0x46F */ u8 pad46F[0x478 - 0x46F];
    /* 0x478 */ s16 unk478;
    /* 0x47A */ u8 pad47A[0x48A - 0x47A];
    /* 0x48A */ s16 unk48A;
} R3Obj;

typedef struct R3Game
{
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ u8 pad20[0x54 - 0x20];
    /* 0x054 */ R3Obj *unk54;
    /* 0x058 */ u8 pad58[0x98 - 0x58];
    /* 0x098 */ s32 unk98;
    /* 0x09C */ u8 pad9C[0x10C - 0x9C];
    /* 0x10C */ s16 unk10C;
    /* 0x10E */ u8 pad10E[0x484 - 0x10E];
    /* 0x484 */ s32 unk484;
} R3Game;

#define R3G ((R3Game *)D_800CDC9C)

s32 D_800CDC10;
u8 *D_800CDC80;
s32 D_800CDC84;
s32 D_800CDDA4;
s32 D_800CDE60;
extern s32 D_800CDCCC;
extern s32 D_800CDCF0;
extern u8 D_80034080[];
extern u8 D_80034440[];
extern MATRIX D_801F4788;
extern s32 func_8004D5C0(s32 a, s32 b, s32 c);
extern void func_8004D5C8(s32 a);
extern void func_8004E4F4();
extern void func_8007CC2C(R3Obj *o, s32 b);
extern void func_8007D0EC(R3Obj *o, s32 b);
#ifdef PLATFORM_PC
extern void func_8007D608(R3Obj *o, s32 n);
#else
extern void func_8007D608();
#endif

void func_8004FE88(R3Obj *o, MATRIX *m, void *sub)
{
    R3Model *model;
    u8 *data;
    MATRIX rot;
    MATRIX tmp;
    MATRIX tmp2;
    SVECTOR v;
    DVECTOR sxy;
    s32 n;

    model = o->unk64->unk54;
    D_800CDCCC = func_8004D5C0(0xC8, 0, 0);
    D_800CDC84 = o->unk468 | (o->unk46A << 8) | (o->unk46C << 16) | (o->unk46E << 24);
    if (o->unk48A != 0)
    {
        D_800CDE60 = o->unk464;
    }
    if (o->unk48A == 0 && (R3G->unk484 == 0 || !(o->unk37C & 0x80) || (D_800CDE60 = o->unk27C) > 100000))
    {
        D_800CDE60 = 100000;
        D_800CDC10 = 0;
    }
    else
    {
        PushMatrix();
        gte_SetRotMatrix(&D_801F4788);
        gte_SetTransMatrix(&D_801F4788);
        v.vx = o->unk1F4 - R3G->unk14;
        v.vy = D_800CDE60 - R3G->unk18;
        v.vz = o->unk1FC - R3G->unk1C;
        if (v.vy < 0)
        {
            D_800CDC10 = -1;
        }
        else
        {
            D_800CDC10 = 0;
        }
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&sxy);
        D_800CDE60 = sxy.vy;
        PopMatrix();
    }
    if (R3G->unk98 == 0)
    {
        func_8004D5C8(D_800CDCCC);
        return;
    }
    D_800CDD90 = 1;
    *(u8 **)SCRATCHPAD_ADDR(0x10) = D_80034440;
    D_800CDCE8 = (u8 *)o;
    *(s32 *)SCRATCHPAD_ADDR(0xC) = SCRATCHPAD_ADDR(0x40);
    *(u8 **)SCRATCHPAD_ADDR(0x14) = D_80034080;
    D_800CDE90 = (u8 *)o->unk64->unk54;
    data = (u8 *)model + ((R3Model *)D_800CDE90)->unk9C;
    PushMatrix();
    func_8004EEDC(m, data, data, (u8 *)o, 0, 0);
    PopMatrix();
    func_8004D5C8(D_800CDCCC);
    D_800CDDA4 = 0;
    if ((o == R3G->unk54 && o->unk60 == NULL) || o == R3G->unk54->unk60)
    {
        if (R3G->unk54->unk60 != NULL)
        {
            R3G->unk54->unk60->unkD0 = R3G->unk54->unkD0;
        }
        func_8004E4F4((PlayerEntity *)(u8 *)o, m);
    }
    D_800CDCF0 = func_8004D5C0(0x64, 0x64, 0);
    if (o->unkA4 != NULL)
    {
        D_800CDC80 = (u8 *)o->unkA4->unk54 + o->unk64->unk54->unk90;
        D_800CDE90 = (u8 *)o->unkA4->unk54;
    }
    else
    {
        D_800CDC80 = (u8 *)o->unk64->unk54 + o->unk64->unk54->unk90;
    }
    if (o->unk70 != NULL)
    {
        D_800CDC80 = o->unk70;
    }
    if (o->unk478 == 0)
    {
        if (R3G->unk10C != 0)
        {
            if (((R3Model *)D_800CDE90)->unk1C != 0)
            {
                func_8007CC2C(o, -1);
            }
            if (((R3Model *)D_800CDE90)->unk24 != 0)
            {
                func_8007D0EC(o, -1);
            }
        }
        else
        {
            if (((R3Model *)D_800CDE90)->unk1C != 0)
            {
                func_8004FCDC(o);
            }
            if (((R3Model *)D_800CDE90)->unk24 != 0)
            {
                func_8004FCE4(o);
            }
        }
        if (((R3Model *)D_800CDE90)->unk58 != 0)
        {
            PushMatrix();
            rot.t[2] = 0;
            rot.t[1] = 0;
            rot.t[0] = 0;
            RotMatrixYXZ(&o->unk23C, &rot);
            MulMatrix0(&rot, &D_801F4788, &tmp);
            MulMatrix0(&tmp, &D_801F4788, &rot);
            gte_SetRotMatrix(&rot);
            gte_SetTransMatrix(&rot);
            /* a1 is still &D_801F4788 from MulMatrix0: negative as a count,
             * so the routine takes the model's own. */
            func_8007D608(o REG_ARG_NEXT(-1));
            PopMatrix();
        }
    }
    else
    {
        PushMatrix();
        rot.t[2] = 0;
        rot.t[1] = 0;
        rot.t[0] = 0;
        RotMatrixYXZ(&o->unk23C, &rot);
        MulMatrix0(&rot, &D_801F4788, &tmp);
        MulMatrix0(&tmp, &D_801F4788, &rot);
        gte_SetRotMatrix(&rot);
        gte_SetTransMatrix(&rot);
        D_800CDC80 = o->unk78;
        n = ((R3Model *)D_800CDE90)->unk24 + ((R3Model *)D_800CDE90)->unk1C + ((R3Model *)D_800CDE90)->unk58;
        if (n != 0)
        {
            func_8007D608(o, n);
        }
        PopMatrix();
    }
    func_8004D5C8(D_800CDCF0);
}

typedef struct MdlHdr
{
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 counts[0x14];
    /* 0x68 */ u8 pad68[0x90 - 0x68];
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 pad94[0x9C - 0x94];
    /* 0x9C */ s32 unk9C;
} MdlHdr;

typedef struct MdlObj
{
    /* 0x00 */ u8 pad0[0x54];
    /* 0x54 */ MdlHdr *unk54;
} MdlObj;

typedef struct MdlActor
{
    /* 0x00 */ u8 pad0[0x64];
    /* 0x64 */ MdlObj *unk64;
    /* 0x68 */ u8 pad68[0x70 - 0x68];
    /* 0x70 */ u8 *unk70;
    /* 0x74 */ u8 *unk74;
    /* 0x78 */ u8 pad78[0xA4 - 0x78];
    /* 0xA4 */ MdlObj *unkA4;
} MdlActor;

typedef struct SrcPoly
{
    /* 0x00 */ s16 idx[3];
    /* 0x06 */ u8 pad6[0x20 - 0x6];
    /* 0x20 */ CVECTOR col;
    /* 0x24 */ u8 pad24[0x2C - 0x24];
    /* 0x2C */ s32 uv[3];
} SrcPoly;

typedef struct DstPoly
{
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ SVECTOR v[3];
    /* 0x20 */ CVECTOR col[3];
    /* 0x2C */ s32 uv[3];
} DstPoly;

typedef struct ShadowHdr
{
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 pad24[0x28 - 0x24];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 pad2C[0x74 - 0x2C];
    /* 0x74 */ s32 unk74;
} ShadowHdr;

typedef struct PolyTypes
{
    s32 t[4];
} PolyTypes;

s32 D_800CCDD8;
SVECTOR *D_800CDF00;
SVECTOR *D_800CDDC0;
extern SVECTOR D_800CCDE4;
const PolyTypes D_80034D28 = {{1, 16, 3, 0}};
#ifdef PLATFORM_PC
/* See the definition at the end of the file. */
extern s32 D_800BFCD4[];
#define D_800BFCD8 (D_800BFCD4 + 1)
#else
extern s32 D_800BFCD8[];
#endif
extern s32 D_800BFDB4[];
extern u8 D_800BFD25;
extern u8 D_80034080[];
extern u8 D_80034440[];
extern void func_800A67A4(void *p, s32 c, s32 n);

/* Build a flat shadow copy of an actor's model: transform its vertices, then unpack each polygon. */
void func_8005045C(u8 *arg, s32 unused)
{
    MdlActor *o = (MdlActor *)arg;
    MdlHdr *model = o->unk64->unk54;
    MATRIX m;
    SVECTOR rot = D_800CCDE4;
    PolyTypes types = D_80034D28;
    u8 *src;
    u8 *q;
    u8 *dst;
    ShadowHdr *out;
    s32 size;
    s32 i;
    s32 k;
    s32 n;
    u8 *base;

    if (o == NULL || o->unk64 == NULL || o->unk64->unk54 == NULL)
    {
        return;
    }
    dst = (u8 *)o->unk64->unk54->unk9C;
    q = (u8 *)model + (s32)dst;
    dst = q;
    D_800CDE90 = (u8 *)o->unk64->unk54;
    RotMatrix(&rot, &m);
    m.t[2] = 0;
    m.t[1] = 0;
    m.t[0] = 0;
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    D_800CCDD8 = 1;
    D_800CDDC0 = D_800CDF00 = func_8009BD2C(0x800, 0, 1);
    D_800CDD90 = 1;
    *(u8 **)SCRATCHPAD_ADDR(0x10) = D_80034440;
    D_800CDCE8 = (u8 *)o;
    *(s32 *)SCRATCHPAD_ADDR(0xC) = SCRATCHPAD_ADDR(0x40);
    *(u8 **)SCRATCHPAD_ADDR(0x14) = D_80034080;
    PushMatrix();
    func_8004EEDC(&m, dst, dst, (u8 *)o, 0, 0);
    PopMatrix();
    D_800CCDD8 = 0;
    if (o->unkA4 != NULL)
    {
        src = (u8 *)o->unkA4->unk54 + o->unk64->unk54->unk90;
        D_800CDE90 = (u8 *)o->unkA4->unk54;
    }
    else
    {
        src = (u8 *)o->unk64->unk54 + o->unk64->unk54->unk90;
    }
    if (o->unk70 != NULL)
    {
        src = o->unk70;
    }
    size = 0;
    for (i = 0; i < 0x14; i++)
    {
        if (i == 0x10)
        {
            size += ((MdlHdr *)D_800CDE90)->counts[0x10] * D_800BFCD8[0];
        }
        else
        {
            size += ((MdlHdr *)D_800CDE90)->counts[i] * D_800BFCD8[i - 1];
        }
    }
    out = func_8009BDC0(size + 0xB8, 1);
    o->unk74 = (u8 *)out;
    func_800A67A4((u8 *)out + 0x1C, 0, 0x50);
    dst = (u8 *)out + 0xB8;
    out->unk20 = ((MdlHdr *)D_800CDE90)->counts[1] + ((MdlHdr *)D_800CDE90)->counts[0x10];
    out->unk28 = ((MdlHdr *)D_800CDE90)->counts[3];
    out->unk74 = 0xB8;
    base = src;
    for (k = 0; (i = types.t[k]) != 0; k++)
    {
        src = base;
        for (i = 0; i < types.t[k]; i++)
        {
            src += ((MdlHdr *)D_800CDE90)->counts[i] * D_800BFDB4[i];
        }
        for (n = ((MdlHdr *)D_800CDE90)->counts[i]; n > 0; n--)
        {
            switch (i)
            {
                case 0x10:
                    ((DstPoly *)dst)->v[0] = D_800CDF00[((SrcPoly *)src)->idx[0]];
                    ((DstPoly *)dst)->v[1] = D_800CDF00[((SrcPoly *)src)->idx[1]];
                    ((DstPoly *)dst)->v[2] = D_800CDF00[((SrcPoly *)src)->idx[2]];
                    ((DstPoly *)dst)->v[0].pad = 0;
                    ((DstPoly *)dst)->v[1].pad = 0;
                    ((DstPoly *)dst)->v[2].pad = 0;
                    ((DstPoly *)dst)->col[0] = ((SrcPoly *)src)->col;
                    ((DstPoly *)dst)->col[0].cd = D_800BFD25;
                    ((DstPoly *)dst)->col[2] = ((DstPoly *)dst)->col[0];
                    ((DstPoly *)dst)->col[1] = ((DstPoly *)dst)->col[2];
                    dst += 0x2C;
                    src += 0x24;
                    break;
                case 1:
                    ((DstPoly *)dst)->v[0] = D_800CDF00[((SrcPoly *)src)->idx[0]];
                    ((DstPoly *)dst)->v[1] = D_800CDF00[((SrcPoly *)src)->idx[1]];
                    ((DstPoly *)dst)->v[2] = D_800CDF00[((SrcPoly *)src)->idx[2]];
                    ((DstPoly *)dst)->v[0].pad = 0;
                    ((DstPoly *)dst)->v[1].pad = 0;
                    ((DstPoly *)dst)->v[2].pad = 0;
                    ((DstPoly *)dst)->col[2] = ((SrcPoly *)src)->col;
                    ((DstPoly *)dst)->col[1] = ((DstPoly *)dst)->col[2];
                    ((DstPoly *)dst)->col[0] = ((DstPoly *)dst)->col[1];
                    dst += 0x2C;
                    src += 0x24;
                    break;
                case 3:
                    ((DstPoly *)dst)->v[0] = D_800CDF00[((SrcPoly *)src)->idx[0]];
                    ((DstPoly *)dst)->v[1] = D_800CDF00[((SrcPoly *)src)->idx[1]];
                    ((DstPoly *)dst)->v[2] = D_800CDF00[((SrcPoly *)src)->idx[2]];
                    ((DstPoly *)dst)->v[0].pad = 0;
                    ((DstPoly *)dst)->v[1].pad = 0;
                    ((DstPoly *)dst)->v[2].pad = 0;
                    ((DstPoly *)dst)->col[2] = ((SrcPoly *)src)->col;
                    ((DstPoly *)dst)->col[1] = ((DstPoly *)dst)->col[2];
                    ((DstPoly *)dst)->col[0] = ((DstPoly *)dst)->col[1];
                    ((DstPoly *)dst)->uv[0] = ((SrcPoly *)src)->uv[0];
                    ((DstPoly *)dst)->uv[1] = ((SrcPoly *)src)->uv[1];
                    ((DstPoly *)dst)->uv[2] = ((SrcPoly *)src)->uv[2];
                    dst += sizeof(DstPoly);
                    src += 0x38;
                    break;
                default:
                    goto done;
            }
        }
    }
done:
    func_8009BD9C(D_800CDF00);
}

s32 func_80050AEC(void)
{
    if (*(s32 *)(D_800CDC64 + 0x64) != 0)
    {
        return 2;
    }
    func_8005045C(D_800CDC64 - 0x10, 0);
    *(s16 *)(D_800CDC64 + 0x46C) = -1;
    *(s32 *)(D_800CDC64 + 0x274) = -0x40;
    return 2;
}

s32 func_80050B44(u8 *p)
{
    return *(s32 *)(p + 0x44);
}

s32 func_80050B50(void)
{
    s32 p = (s32)func_8003C85C(D_800CDC2C);

    func_8009BC28(p, D_800CDCA0, 0x60);
    func_8009BC28(p + 0x40, D_800CDCA0 + 0x40, 0x18);
    return p;
}

/* Initialised data (.data) of this file. */
#ifdef PLATFORM_PC
/* The primitive sizes by type, D_800BFCD4, are main.c's last word of
 * D_800BFCC0 followed by D_800BFCD8: on PC one array holds both. */
s32 D_800BFCD4[20] = {36, 44, 48, 56, 44, 56, 64, 56, 0, 0, 0, 0, 0, 0, 0, 0, 0, 56, 0, 0};
#else
s32 D_800BFCD8[19] = {44, 48, 56, 44, 56, 64, 56, 0, 0, 0, 0, 0, 0, 0, 0, 0, 56, 0, 0};
#endif
u8 D_800BFD24[20] = {0x20, 0x30, 0x24, 0x34, 0x28, 0x38, 0x2C, 0x3C, 0, 0, 0, 0, 0, 0, 0, 0, 0x34, 0x34, 0, 0};
s32 D_800BFD38[20] = {32, 32, 32, 32, 40, 40, 48, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0};
u8 D_800BFD88[28] = {0, 0, 1,    0,    2,    0, 1,    0,    3,    0, 1, 0,    2, 0,
                     1, 0, 0xFF, 0xFF, 0xFF, 0, 0x7F, 0x64, 0x64, 0, 0, 0xC0, 0, 0};
s32 D_800BFDA4[4] = {0, 0, 0, 0};
s32 D_800BFDB4[20] = {20, 36, 40, 56, 20, 44, 48, 72, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0};
s32 D_800BFE04[20] = {16, 32, 16, 32, 16, 40, 16, 40, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 0};
