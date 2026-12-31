/*
 * blfemit.c: the coloured faces of the models that are cut at a height.
 */

#include "blfemit.h"

void func_8006CC10(void)
{
}

void func_8006CC18(void)
{
}

extern ClipHeights D_800CDC30;

/* Draws the faces with a colour for each corner that a model holds (`cell` stands for it: func_80085AE4), as much of
   them as lies between the two heights of D_800CDC30, both relative to the model.  A face that crosses one of them is cut:
   with one corner inside, the other two are moved along their sides to the height; with two inside, the rest is a
   quadrilateral, drawn as two triangles. */
void func_8006CC20(LevelCell *cell, s32 unused_argument)
{
    SVECTOR corners[3], turned[3]; /* of the cut face; as the view has them */
    s32 order[3];                  /* the corner that is outside, then the other two */
    POLY_G3 whole;                 /* only its colours, for both triangles */
    s32 part[3];                   /* of a side, that is cut off: 4096 is all of it */
    ColouredFace *face;
    s32 x, y, z;
    CVECTOR *whole_colours, *first_colours = 0;
    s32 distance, count;
    POLY_G3 *primitive;
    CVECTOR *colours, *colour, *other;
    s32 side, inside /* a bit for each corner */, inside_count, corner, depth;
    s32 number; /* of a corner; before the loops and behind them also what depth is for the two triangles */

    face = (ColouredFace *)(cell->data + 1);
    distance = D_800CDD8C;
    for (count = cell->faces.coloured_count; count > 0; count--, face++)
    {
        side = -1; /* 0: it crosses D_800CDC30.low, the upper end, 1: D_800CDC30.high, the lower end */
        gte_ldv3c(&face->x0);
        gte_rtpt();
        gte_stsz3c(getScratchAddr(4));
        if (CORNER_DEPTH(0) < 128)
        {
            continue;
        }
        if (face->y0 >= D_800CDC30.low && face->y1 >= D_800CDC30.low && face->y2 >= D_800CDC30.low)
        {
            if (face->y0 <= D_800CDC30.high && face->y1 <= D_800CDC30.high && face->y2 <= D_800CDC30.high)
            {
                gte_nclip();
                gte_stopz(getScratchAddr(2));
                if (TURN <= 0)
                {
                    continue;
                }
                primitive = (POLY_G3 *)D_800CDD98;
                setPolyG3((POLY_G3 *)D_800CDD98);
                D_800CDD98 += sizeof(POLY_G3);
                gte_stsxy3_g3(primitive);
                gte_avsz3();
                gte_stotz(getScratchAddr(1));
                number = 376 - (primitive->y0 + primitive->y1 + primitive->y2);
                number = SCREEN_DEPTH + (MAGNITUDE(number) >> 2);
                number += (face->farther_back & 0xF) * 32;
                AWAY = SCREEN_DEPTH * 4 - distance;
                if (AWAY < -1728)
                {
                    WORD(primitive->r0) = WORD(face->colours[0]);
                    WORD(primitive->r1) = WORD(face->colours[1]);
                    WORD(primitive->r2) = WORD(face->colours[2]);
                    addPrim(D_800CDCC4 + (number >> 1 & 2047), primitive);
                    continue;
                }
                addPrim(D_800CDCC4 + (number >> 1 & 2047), primitive);
                FADE_COLOURS(primitive, face, number);
                continue;
            }
            side = 1;
            if (face->y0 > D_800CDC30.high + 1728)
            {
                continue;
            }
            inside = 0;
            inside_count = 0;
            if (face->y0 < D_800CDC30.high)
            {
                inside = 1;
                inside_count = 1;
            }
            if (face->y1 < D_800CDC30.high)
            {
                inside += 2;
                inside_count++;
            }
            if (face->y2 < D_800CDC30.high)
            {
                inside += 4;
                inside_count++;
            }
        }
        else
        {
            side = 0;
            if (face->y0 < D_800CDC30.low - 1728)
            {
                continue;
            }
            inside = 0;
            inside_count = 0;
            if (face->y0 > D_800CDC30.low)
            {
                inside = 1;
                inside_count = 1;
            }
            if (face->y1 > D_800CDC30.low)
            {
                inside += 2;
                inside_count++;
            }
            if (face->y2 > D_800CDC30.low)
            {
                inside += 4;
                inside_count++;
            }
        }
        if (side < 0 || inside_count == 0)
        {
            continue;
        }
        corners[0] = *(SVECTOR *)&face->x0;
        corners[1] = *(SVECTOR *)&face->x1;
        corners[2] = *(SVECTOR *)&face->x2;
        if (inside_count == 1)
        {
            corner = inside >> 1;
            x = corners[corner].vx;
            y = corners[corner].vy;
            z = corners[corner].vz;
            for (number = 0; number < 3; number++)
            {
                if (number != corner)
                {
                    if (side == 1)
                    {
                        part[number] = (corners[number].vy - D_800CDC30.high << 12) / (corners[number].vy - y | 1);
                    }
                    else
                    {
                        part[number] = (D_800CDC30.low - corners[number].vy << 12) / (y - corners[number].vy | 1);
                    }
                    corners[number].vx -= (corners[number].vx - x) * part[number] / 4096;
                    corners[number].vz -= (corners[number].vz - z) * part[number] / 4096;
                    corners[number].vy = (&D_800CDC30.low)[side];
                }
            }
            gte_ldv0(&corners[0]);
            gte_rtv0tr();
            gte_stsv(&corners[0]);
            gte_ldv0(&corners[1]);
            gte_rtv0tr();
            gte_stsv(&corners[1]);
            gte_ldv0(&corners[2]);
            gte_rtv0tr();
            gte_stsv(&corners[2]);
            gte_ldv3c(corners);
            PushMatrix();
            SetRotMatrix(&D_800C14AC);
            SetTransMatrix(&D_800C14AC);
            gte_rtpt();
            gte_nclip();
            gte_stopz(getScratchAddr(2));
            if (TURN > 0)
            {
                primitive = (POLY_G3 *)D_800CDD98;
                setPolyG3((POLY_G3 *)D_800CDD98);
                D_800CDD98 += sizeof(POLY_G3);
                gte_stsxy3_g3(primitive);
                colours = (CVECTOR *)&primitive->r0;
                other = &colours[corner * 2];
                WORD(primitive->r0) = WORD(face->colours[0]);
                WORD(primitive->r1) = WORD(face->colours[1]);
                WORD(primitive->r2) = WORD(face->colours[2]);
                for (number = 0; number < 3; number++)
                {
                    if (number != corner)
                    {
                        colour = &colours[number * 2];
                        colour->r -= (colour->r - other->r) * part[number] / 4096;
                        colour->g -= (colour->g - other->g) * part[number] / 4096;
                        colour->b -= (colour->b - other->b) * part[number] / 4096;
                    }
                }
                gte_avsz3();
                gte_stotz(getScratchAddr(1));
                number = 376 - (primitive->y0 + primitive->y1 + primitive->y2);
                number = SCREEN_DEPTH + (MAGNITUDE(number) >> 2);
                number += (face->farther_back & 0xF) * 32;
                addPrim(D_800CDCC4 + (number >> 1 & 2047), primitive);
                FADE_COLOURS(primitive, face, number);
            }
            PopMatrix();
        }
        else
        {
            whole_colours = (CVECTOR *)&whole.r0;
            WORD(whole.r0) = WORD(face->colours[0]);
            WORD(whole.r1) = WORD(face->colours[1]);
            WORD(whole.r2) = WORD(face->colours[2]);
            if (!(inside & 1))
            {
                order[0] = 0;
                order[1] = 1;
                order[2] = 2;
            }
            if (!(inside & 2))
            {
                order[0] = 1;
                order[1] = 0;
                order[2] = 2;
            }
            if (!(inside & 4))
            {
                order[0] = 2;
                order[1] = 1;
                order[2] = 0;
            }
            x = corners[order[0]].vx;
            y = corners[order[0]].vy;
            z = corners[order[0]].vz;
            /* first the triangle with the cut on the side to order[1], then the one with that on the side to order[2] */
            for (number = 1; number < 3; number++)
            {
                primitive = (POLY_G3 *)D_800CDD98;
                setPolyG3((POLY_G3 *)D_800CDD98);
                D_800CDD98 += sizeof(POLY_G3);
                WORD(primitive->r0) = WORD(whole_colours[0]);
                WORD(primitive->r1) = WORD(whole_colours[2]);
                WORD(primitive->r2) = WORD(whole_colours[4]);
                colours = (CVECTOR *)&primitive->r0;
                if (number == 2)
                {
                    corners[order[1]].vx = corners[order[0]].vx;
                    corners[order[1]].vy = corners[order[0]].vy;
                    corners[order[1]].vz = corners[order[0]].vz;
                    WORD(colours[order[1] * 2]) = WORD(first_colours[order[0] * 2]);
                }
                if (side == 1)
                {
                    part[0] = (y - D_800CDC30.high << 12) / (y - corners[order[number]].vy | 1);
                }
                else
                {
                    part[0] = (D_800CDC30.low - y << 12) / (corners[order[number]].vy - y | 1);
                }
                corners[order[0]].vx = x + (corners[order[number]].vx - x) * part[0] / 4096;
                corners[order[0]].vz = z + (corners[order[number]].vz - z) * part[0] / 4096;
                corners[order[0]].vy = (&D_800CDC30.low)[side];
                gte_ldv0(&corners[0]);
                gte_rtv0tr();
                gte_stsv(&turned[0]);
                gte_ldv0(&corners[1]);
                gte_rtv0tr();
                gte_stsv(&turned[1]);
                gte_ldv0(&corners[2]);
                gte_rtv0tr();
                gte_stsv(&turned[2]);
                PushMatrix();
                SetRotMatrix(&D_800C14AC);
                SetTransMatrix(&D_800C14AC);
                gte_ldv3c(turned);
                gte_rtpt();
                colour = &colours[order[0] * 2];
                other = &colours[order[number] * 2];
                colour->r -= (colour->r - other->r) * part[0] / 4096;
                colour->g -= (colour->g - other->g) * part[0] / 4096;
                colour->b -= (colour->b - other->b) * part[0] / 4096;
                if (number == 1)
                {
                    gte_nclip();
                    gte_stopz(getScratchAddr(2));
                    if (TURN <= 0)
                    {
                        PopMatrix();
                        break;
                    }
                    first_colours = colours;
                }
                gte_stsxy3_g3(primitive);
                gte_avsz3();
                gte_stotz(getScratchAddr(1));
                depth = 376 - (primitive->y0 + primitive->y1 + primitive->y2);
                primitive->code = face->colours[0].cd;
                depth = SCREEN_DEPTH + (MAGNITUDE(depth) >> 2);
                depth += (face->farther_back & 0xF) * 32;
                addPrim(D_800CDCC4 + (depth >> 1 & 2047), primitive);
                FADE_COLOURS(primitive, face, depth);
                PopMatrix();
            }
        }
    }
}

void func_8006DE88(void)
{
}

void func_8006DE90(void)
{
}

void func_8006DE98(void)
{
}

void func_8006DEA0(void)
{
}
