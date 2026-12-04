/*
 * cardai.c: the memory card screens (load, save, delete, format).
 */

#include "frontend.h"
#include <ctype.h>

/* The whole original frontend keeps the running script in $s7 (see draw.c),
 * so this TU must not allocate it either. */
typedef struct Script
{
    /* 0x00 */ u8 unk0[0x40];
    /* 0x40 */ s32 result;
} Script;

register Script *script asm("s7");

u8 func_80042420(s32 port);

/* A save file: this header, then the data. */
typedef struct CardFile
{
    /* 0x00 */ u32 magic; /* 0xDEADBEEF */
    /* 0x04 */ char name[0x10];
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 checksum;
    /* 0x1C */ u8 valid;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ s16 title;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21[3];
} CardFile; /* size 0x24 */

s16 func_800422AC(u8 *data, CardFile *file);
void func_80045F54(s32 x, s32 y, const char *format, ...);
u8 func_8003F554(s8 step);

extern ArtEntry D_80079750[9];

/* Memory card slot status (libcard). */

/* The save titles found on a card. */
typedef struct CardTitle
{
    /* 0x00 */ char name[0x21];
} CardTitle;

extern CardTitle D_801BC3D8[];

/* Full-screen fade of the card screens (as in main.c). */
extern POLY_F4 D_80083F18[2];
extern POLY_F4 D_80083F60[2];
extern POLY_F4 D_80083F90[2];
extern POLY_FT4 D_80083E78[2][2]; /* the card screen background */
extern SpriteLayout D_800795FC[];
extern DR_MODE D_80083F48[2];
s16 func_80045D2C(char *text);
void func_80045BB4(s32 r, s32 g, s32 b);
void func_80042478(s32 port, u8 *state, s16 *next);
void func_8003EDD4(s16 *next);
void func_8003E514(u8 *state);
void func_8003EA54(void);
u16 func_80045CDC(u8 font);
void func_80059D54(Sprite *sprite);
s32 func_80056170(char *name);
void func_800566B0(s32 image);

/* The memory card screen states. */
extern void (*D_80079798[])(s32 port, u8 *state, s16 *next);
extern s32 D_80083BD0;
extern u8 D_8008357C;
void func_80042AF4(void);
s16 func_8003FA3C(s32 port, u8 state);

/* After the 0x200-byte icon block of the save buffer. */
typedef struct CardBlockHeader
{
    /* 0x00 */ s32 size;  /* bytes of save files */
    /* 0x04 */ s32 count; /* save files */
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 buttons[12];
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u32 magic; /* 0xBABEFACE */
} CardBlockHeader;        /* size 0x2C */

void func_80042914(CardFile *file);
void func_8003FC88(u16 *src, char *dst, u8 *header);
extern u8 D_801BED50[]; /* directory index of each save found */

/* This object's .sdata, defined at the end of the file. */
extern char *D_800834A4;
extern char D_800834A8[];
extern char *D_800834B0;
extern char D_800834B4[];
extern char D_800834BC[];
extern s32 D_800834C4;
extern char D_800834C8[];
extern char *D_800834D0;
extern char D_800834D4[];
extern char *D_800834DC;
extern char *D_800834E0;
extern char *D_800834E4;
extern char *D_800834E8;
extern char *D_800834EC;
extern char *D_800834F0;
extern u8 D_800834F4;
extern void *D_800834F8;
extern u8 D_800834FC[2];
extern s16 D_800834FE; /* selected save, -1: none */
extern char D_80083500[];
extern char D_80083508[];
extern char D_80083510[];
extern char D_80083514[];
extern u8 D_80083517;
extern u8 D_80083518;
extern u8 D_80083519;
extern char D_8008351C[];
extern char D_80083524[];
extern char D_80083528[];
extern char D_8008352C[];
extern char D_80083534[];

/* ---- small .bss (COMMON) ------------------------------------------------ */
s16 D_80083A40; /* sprites in D_80083A30 */
s8 D_80083A58;
u8 D_80083A64;
s16 D_80083A68;
s8 D_80083A6C; /* card check delay */
s16 D_80083A70;
s16 D_80083A74;
u8 D_80083A34; /* 1: saving, 0: loading */
u8 D_80083A44;
u8 D_80083A48;
u8 D_80083A4C;
u8 D_80083A50;
u8 D_80083A54;
u8 D_80083A5C;
u8 D_80083A60;
s16 D_80083A78;
void *D_80083A38;
CardFile *D_80083A3C;
u8 D_80083A7C;
u8 D_80083BA8;
void *D_80083C18;
s32 D_80083C48;
u8 D_80083C14;
u8 *D_80083C98;      /* save headers read from the card */
u8 *D_80083A2C;      /* the card's Blasto file */
Sprite **D_80083A30; /* the memory card screen sprites */
u8 D_80083C4C;
u8 D_80083C54;
s32 *D_80083CA0; /* the memory card pictures */
s16 D_80083D0C;
void *D_80083A80;
s8 D_80083BD4;
u8 *D_80083A1C; /* the card's Blasto file (load screen) */
u8 D_80083A20;
u8 D_80083A24;
u8 D_80083A28;
s8 D_80083CFC;
CardSlot *D_80083A08;
u8 D_80083A0C;
u8 D_80083A10;
u8 D_80083A14;
u8 D_80083A18;

/* .rodata defined after func_8003FC88 (whose literals come before it). */
extern const char D_80034E14[];
extern const char D_80034E28[];
extern const char D_80034E3C[];
extern const char D_80034E54[];
extern const char D_80034E68[];
extern const char D_80034E80[];
extern const char D_80034E9C[];
extern const char D_80034EBC[];
extern const char D_80034ED4[];
extern const char D_80034EEC[];
extern const char D_80034F0C[];
extern const char D_80034F20[];
extern const char D_80034F48[];
extern const char D_80034F54[];
extern const char D_80034F68[];
extern const char D_80034F80[];
extern const char D_80034F90[];
extern const char D_80034F9C[];
extern const char D_80034FB0[];
extern const char D_80034FC0[];
extern const char D_80034FD0[];
extern const char D_80034FE4[];
extern const char D_80034FF8[];
extern const char D_8003500C[];
extern const char D_8003501C[];
extern const char D_80035028[];
extern const char D_80035040[];
extern const char D_80035054[];
extern const char D_80035068[];
extern const char D_80035078[];
extern const char D_80035088[];
extern const char D_8003509C[];
extern const char D_800350AC[];
extern const char D_800350B8[];
extern const char D_800350DC[];
extern const char D_800350EC[];
extern const char D_800350F8[];

/* ---- .rodata ------------------------------------------------------------ */
const char D_80034CF0[] = "BASCUS-94412-Blasto";
const char D_80034D04[] = "M_CARD2C";
const char D_80034D10[] = "M_CARD2B";
const char D_80034D1C[] = "M_CARD2A";
const char D_80034D28[] = "M_CARD1C";
const char D_80034D34[] = "M_CARD1B";
const char D_80034D40[] = "M_SWITCH";
const char D_80034D4C[] = "M_OVERLY";
const char D_80034D58[] = "PRESS # TO CANCEL";
const char D_80034D6C[] = "PRESS # TO EXIT";
const char D_80034D7C[] = "MORE.....";
const char D_80034D88[] = "DON'T REMOVE";
const char D_80034D98[] = "MEMORY CARD";
const char D_80034DA4[] = "BFNTSMSM";
const char D_80034DB0[] = "cardai.c";
const char D_80034DBC[] = "LoadMemCardFiles";
const char D_80034DD0[] = "Accessing";
const char D_80034DDC[] = "Memory Card Slot %d";

/* The memory card screens (saving if `saving`, else loading). Returns
 * D_80083A78 (1 once a game was loaded). */
s16 func_8003E198(u8 saving, u8 b, void *c)
{
    u8 unused[8];
    s16 next;
    u8 state;
    u8 loadedFont = 0;
    u8 resized = 0;
    u16 i;

    next = 0;
    state = 13;
    D_80083A34 = saving;
    D_80083A64 = b;
    D_80083A80 = c;
    D_800834F4 = BOOT_PARAMS->unk2C;
    if (D_80083C04 != NULL)
    {
        D_80083C04->unk164 = 1;
    }
    DrawSync(0);
    ClearOTagR(D_80087F18[D_80083744], 0x800);
    D_80083C1C = D_80087F18[D_80083744];
    D_80083BD0 = D_80083744;
    D_80083C70 = (u8 *)0x80010100 + ((s32)D_24700 / 2) * D_80083744;
    D_80083C98 = func_8003DAC8(0x1E00, 0, 1);
    D_80083A30 = func_8003DAC8(0x44, 0, 1);
    D_80083A6C = 20;
    if (D_80079A94.unk0 == 0)
    {
        if (D_8008357C)
        {
            func_80045638(200, 1);
            resized = 1;
        }
        func_800457C0(&D_80079A94, (char *)D_80034DA4, 0);
        D_80079A94.id = func_80045AE4(&D_80079A94);
        loadedFont = 1;
        func_80045C20(D_80079A94.id, 1, 0x1000, 0, 1, 1);
    }
    D_80083A68 = func_80045CDC(D_80079A94.id);
    func_8003EDD4(&next);
    D_80083A4C = 1;
    D_80083A54 = 1;
    D_80083A58 = -1;
    D_80083A5C = 15;
    D_80083A44 = 0;
    D_80083A48 = 0;
    D_80083A50 = 0;
    D_80083A7C = 0;
    D_80083A78 = 0;
    D_80083BD4 = 0;
    D_80083C14 = 0;
    D_80083BA8 = 0;
    while (next != 1)
    {
        D_80083A6C--;
        func_80053FD8();
        D_80079798[state](D_800834C4, &state, &next);
        func_8003E514(&state);
        if (next != 1)
        {
            func_80042AF4();
        }
        func_800527D0();
    }
    if (D_80083C04 != NULL)
    {
        D_80083C04->unk164 = 0;
    }
    func_8003DB38(D_80083C98);
    D_800834F4 = 0;
    for (i = 0; i < D_80083A40; i++)
    {
        func_80059D54(D_80083A30[i]);
    }
    func_8005814C();
    for (i = 0; i < 9; i++)
    {
        func_800566B0(func_80056170(D_80079750[i].name));
    }
    func_8003DB38(D_80083A30);
    if (loadedFont)
    {
        func_80045B40(D_80079A94.id);
        func_80045A94(&D_80079A94);
    }
    if (resized)
    {
        func_80045754();
    }
    return D_80083A78;
}

/* The card screen menu: move the cursor (up/down), toggle autosave, switch
 * slots, start or leave. */
void func_8003E514(u8 *state)
{
    if (D_80083A58 != D_80083A5C)
    {
        if (D_80083A58 != -1)
        {
            D_80083A30[D_80083A58]->flags |= SPRITE_HIDDEN;
        }
        D_80083A58 = D_80083A5C;
        D_80083A30[D_80083A58]->flags &= ~SPRITE_HIDDEN;
    }
    if (D_80083A44)
    {
        D_80083A30[2]->flags |= SPRITE_HIDDEN;
        D_80083A30[0]->flags |= SPRITE_HIDDEN;
    }
    else if (D_80083A48)
    {
        D_80083A30[2]->flags &= ~SPRITE_HIDDEN;
        D_80083A30[0]->flags |= SPRITE_HIDDEN;
    }
    else if (D_80083A4C)
    {
        D_80083A30[2]->flags |= SPRITE_HIDDEN;
        D_80083A30[0]->flags &= ~SPRITE_HIDDEN;
    }
    if (D_80083A54)
    {
        if (func_80053888(0, 0x1000))
        {
            func_8004936C(func_8004D894(), 0, -2, -2);
            if (D_80083A44)
            {
                D_80083A44 = 0;
                D_80083A4C = 1;
                D_80083A5C = D_80083A58 - 1;
            }
            else if (D_80083A48)
            {
                D_80083A44 = 1;
                D_80083A48 = 0;
                D_80083A5C = D_80083A58 + 1;
            }
            else if (D_80083A4C)
            {
                D_80083A48 = 1;
                D_80083A4C = 0;
            }
        }
        else if (func_80053888(0, 0x4000))
        {
            func_8004936C(func_8004D894(), 0, -2, -2);
            if (D_80083A44)
            {
                D_80083A44 = 0;
                D_80083A48 = 1;
                D_80083A5C = D_80083A58 - 1;
            }
            else if (D_80083A48)
            {
                D_80083A4C = 1;
                D_80083A48 = 0;
            }
            else if (D_80083A4C)
            {
                D_80083A44 = 1;
                D_80083A4C = 0;
                D_80083A5C = D_80083A58 + 1;
            }
        }
        else if (func_80053888(0, 0x40) && D_80083A48)
        {
            if (D_80083C4C || D_80083C54)
            {
                BOOT_PARAMS->unk2C ^= 1;
                func_8004936C(func_8004D894(), 0, -2, -2);
            }
        }
        else if (func_80053888(0, 0x40) && D_80083A44 && !D_80083A50)
        {
            if (!D_80083A60)
            {
                D_80083A50 = 1;
                func_8004936C(func_8004D894(), 0, -2, -2);
            }
        }
        else if (func_80053888(0, 0x40) && D_80083A4C)
        {
            *state = 13;
            func_8004936C(func_8004D894(), 0, -2, -2);
        }
        else if (func_80053888(0, 0x10))
        {
            if (!D_80083A50)
            {
                *state = 13;
                func_8004936C(func_8004D894(), 0, -2, -2);
            }
        }
    }
    if (D_80083A50)
    {
        D_80083A30[4]->flags &= ~SPRITE_HIDDEN;
    }
    else
    {
        D_80083A30[4]->flags |= SPRITE_HIDDEN;
    }
    if (BOOT_PARAMS->unk2C)
    {
        D_80083A30[5]->flags &= ~SPRITE_HIDDEN;
    }
    else
    {
        D_80083A30[5]->flags |= SPRITE_HIDDEN;
    }
    if (D_80083C4C || D_80083C54)
    {
        if (D_80083A7C)
        {
            func_8003EA54();
        }
    }
    else
    {
        D_80083A30[3]->flags &= ~SPRITE_HIDDEN;
        D_80083A30[6]->flags |= SPRITE_HIDDEN;
        D_80083A30[7]->flags |= SPRITE_HIDDEN;
        D_80083A30[8]->flags |= SPRITE_HIDDEN;
        D_80083A30[9]->flags |= SPRITE_HIDDEN;
        D_80083A30[10]->flags |= SPRITE_HIDDEN;
        D_80083A7C = 0;
    }
}

/* Animate the switch to the other card slot. */
void func_8003EA54(void)
{
    u8 running = 1;
    u8 timer = 0;
    u8 frame = 0;

    if (D_800834C4 < 16)
    {
        D_80083A30[3]->flags |= SPRITE_HIDDEN;
        D_80083A30[8]->flags |= SPRITE_HIDDEN;
        D_80083A30[9]->flags |= SPRITE_HIDDEN;
        D_80083A30[10]->flags |= SPRITE_HIDDEN;
        frame = 1;
        do
        {
            if (++timer >= 6)
            {
                timer = 0;
                switch (frame)
                {
                    case 1:
                        D_80083A30[6]->flags &= ~SPRITE_HIDDEN;
                        frame++;
                        break;
                    case 2:
                        D_80083A30[6]->flags |= SPRITE_HIDDEN;
                        D_80083A30[7]->flags &= ~SPRITE_HIDDEN;
                        running = 0;
                        D_80083A7C = 0;
                        break;
                }
            }
            func_80042AF4();
            func_800527D0();
        } while (running);
    }
    else
    {
        D_80083A30[3]->flags |= SPRITE_HIDDEN;
        D_80083A30[6]->flags |= SPRITE_HIDDEN;
        D_80083A30[7]->flags |= SPRITE_HIDDEN;
        timer = 15;
        do
        {
            if (++timer >= 6)
            {
                timer = 0;
                switch (frame)
                {
                    case 0:
                        D_80083A30[8]->flags &= ~SPRITE_HIDDEN;
                        frame++;
                        break;
                    case 1:
                        D_80083A30[8]->flags |= SPRITE_HIDDEN;
                        D_80083A30[9]->flags &= ~SPRITE_HIDDEN;
                        frame++;
                        break;
                    case 2:
                        D_80083A30[9]->flags |= SPRITE_HIDDEN;
                        D_80083A30[10]->flags &= ~SPRITE_HIDDEN;
                        running = 0;
                        D_80083A7C = 0;
                        break;
                }
            }
            func_80042AF4();
            func_800527D0();
        } while (running);
    }
}

/* Look up the memory card pictures. */
void func_8003ED0C(void)
{
    u8 unused[0x68];
    u16 i;

    D_80083CA0 = func_8003DAC8(0x24, 0, 1);
    for (i = 0; i < 9; i++)
    {
        if ((D_80083CA0[i] = func_80037C14(D_80079750[i].name)) == 0)
        {
            func_8003D13C();
        }
    }
    func_80051348((char *)D_80034DB0, 1271, (char *)D_80034DBC);
}

void func_8003EDB0(void)
{
    func_8003DB38(D_80083CA0);
}

/* Set up the card screen: quads, background and sprites. */
void func_8003EDD4(s16 *next)
{
    TIM_IMAGE tim;
    POLY_FT4 *p;
    u16 clut;
    u16 i;
    u16 j;
    s16 count;
    Sprite *sprite;
    SpriteLayout *layout;

    setPolyF4(&D_80083F60[0]);
    setRGB0(&D_80083F60[0], 255, 255, 255);
    setSemiTrans(&D_80083F60[0], 1);
    D_80083F60[1] = D_80083F60[0];
    setPolyF4(&D_80083F90[0]);
    setRGB0(&D_80083F90[0], 128, 128, 128);
    setSemiTrans(&D_80083F90[0], 1);
    D_80083F90[1] = D_80083F90[0];
    setPolyF4(&D_80083F18[0]);
    setRGB0(&D_80083F18[0], 255, 255, 255);
    setXY4(&D_80083F18[0], 0, 0, 512, 0, 0, 240, 512, 240);
    setSemiTrans(&D_80083F18[0], 1);
    D_80083F18[1] = D_80083F18[0];
    D_80083A70 = 80;
    D_80083A74 = 30;
    func_800545EC(D_80083A80);
    func_800545F8(&tim);
    p = &D_80083E78[0][0];
    setPolyFT4(p);
    setRGB0(p, 128, 128, 128);
    setXY4(p, 0, 0, 255, 0, 0, 240, 255, 240);
    setUV4(p, 0, 0, 255, 0, 0, 240, 255, 240);
    p->tpage = getTPage(1, 0, tim.prect->x, tim.prect->y);
    p->clut = clut = getClut(tim.crect->x, tim.crect->y);
    p = &D_80083E78[0][1];
    setPolyFT4(p);
    setRGB0(p, 128, 128, 128);
    setXY4(p, 255, 0, 510, 0, 255, 240, 510, 240);
    setUV4(p, 0, 0, 255, 0, 0, 240, 255, 240);
    p->tpage = getTPage(1, 0, tim.prect->x + 128, tim.prect->y);
    p->clut = clut;
    D_80083E78[1][0] = D_80083E78[0][0];
    D_80083E78[1][1] = D_80083E78[0][1];
    LoadClut(tim.caddr, tim.crect->x, tim.crect->y);
    DrawSync(0);
    LoadImage(tim.prect, tim.paddr);
    DrawSync(0);
    D_80083A40 = 0;
    for (i = 0; i < 9; i++)
    {
        func_800565B0(D_80079750[i].name, D_80083CA0[i]);
        sprite = func_80059C98(D_80079750[i].name);
        count = D_80079750[i].count;
        for (j = 0; j < count; j++)
        {
            D_80083A30[D_80083A40] = sprite;
            layout = &D_800795FC[D_80083A40];
            sprite->flags = 0;
            if (D_80083A40 < 17)
            {
                sprite->flags = SPRITE_HIDDEN;
            }
            else if ((u16)(D_80083A40 - 6) < 5)
            {
                sprite->flags = SPRITE_HIDDEN;
            }
            sprite->x = layout->x;
            sprite->y = layout->y;
            sprite->w = layout->w;
            sprite->h = layout->h;
            sprite->unkC = layout->unk10;
            if (layout->animated)
            {
                sprite->flags |= 0x30;
                sprite->unk18 = layout->unk8;
                sprite->unk1A = layout->unkA;
                sprite->unk1E = -1;
                sprite->unk1C = 0;
                if (count != 1 && j + 1 < count)
                {
                    sprite = func_80059C98(D_80079750[i].name);
                }
            }
            else if (count != 1)
            {
                sprite->u0 = layout->unk8;
                sprite->v0 = layout->unkA;
                sprite->u1 = layout->unkC;
                sprite->v1 = layout->unkE;
                if (j + 1 < count)
                {
                    sprite = func_80059C98(D_80079750[i].name);
                }
            }
            D_80083A40++;
        }
    }
    D_80083A30[3]->flags &= ~SPRITE_HIDDEN;
    *next = 13;
}

void func_8003F4C4(s32 port, u8 *state, s16 *next)
{
    if (D_800834FC[0])
    {
        if (func_8003F554(-7))
        {
            D_800834FC[0] = 0;
            D_800834FC[1] = 1;
            *state = 0;
        }
    }
    else if (D_800834FC[1])
    {
        if (func_8003F554(7))
        {
            D_800834FC[0] = 1;
            D_800834FC[1] = 0;
            *next = 1;
        }
    }
}

/* Fade the card screen by `step`; returns 1 once fully black or white. */
u8 func_8003F554(s8 step)
{
    u8 done = 0;

    if (step < 0)
    {
        if (D_80083F18[0].r0 + step < 0)
        {
            setRGB0(&D_80083F18[0], 0, 0, 0);
            done = 1;
        }
        else
        {
            D_80083F18[0].r0 += step;
            D_80083F18[0].g0 += step;
            D_80083F18[0].b0 += step;
        }
    }
    else if (D_80083F18[0].r0 + step >= 256)
    {
        setRGB0(&D_80083F18[0], 0xFF, 0xFF, 0xFF);
        done = 1;
    }
    else
    {
        D_80083F18[0].r0 += step;
        D_80083F18[0].g0 += step;
        D_80083F18[0].b0 += step;
    }
    D_80083F18[1].r0 = D_80083F18[0].r0;
    D_80083F18[1].g0 = D_80083F18[0].g0;
    D_80083F18[1].b0 = D_80083F18[0].b0;
    SetDrawMode(&D_80083F48[D_80083744], 0, 0, GetTPage(2, 2, 0, 0), NULL);
    addPrim(D_80083C1C, &D_80083F18[D_80083744]);
    addPrim(D_80083C1C, &D_80083F48[D_80083744]);
    return done;
}

void func_8003F744(s16 a, void *b, s32 c)
{
    D_80083D0C = a;
    D_80083C18 = b;
    D_80083C48 = c;
    D_80083BA8 = 0;
}

void func_8003F75C(s32 port, u8 *done, s16 *next)
{
    s16 status;

    D_80083C4C = 0;
    D_80083C54 = 0;
    D_80083A54 = 0;
    status = func_800435A0(0);
    if (status == 1 || status == -3)
    {
        D_80083C4C = 1;
    }
    if (D_80083C4C)
    {
        D_80083A7C = 1;
        if (!D_80083C54)
        {
            D_800834C4 = 0;
        }
    }
    *done = 1;
}

/* Read the options saved on the card (if there is a Blasto save). */
void func_8003F7E4(void)
{
    u8 done;
    s16 next;
    s32 port;
    s16 len;
    CardDirEntry *entry;
    u8 *buf;

    func_8003F75C(D_800834C4, &done, &next);
    port = D_800834C4;
    if (func_80043044(port)->unk1 == -1)
    {
        return;
    }
    len = strlen(D_800834A4);
    for (entry = D_801BACF0; entry->unk18 != 0xAAAAA; entry++)
    {
        if (strncmp(entry->name, D_800834A4, len) == 0)
        {
            break;
        }
    }
    if (entry->unk18 == 0xAAAAA)
    {
        return;
    }
    buf = func_8003DAC8(0x280, 0, 1);
    if (func_800439A4(entry, buf, 0x280, port) >= 0)
    {
        BOOT_PARAMS->unk2C = buf[0x225];
        BOOT_PARAMS->unkB4 = buf[0x226];
        BOOT_PARAMS->unkAC = buf[0x20E];
    }
    func_8003DB38(buf);
}

/* "Accessing memory card slot %d". */
void func_8003F918(s32 port_, u8 *state_, s16 *next_)
{
    s16 x;
    s32 port = port_;
    u8 *state = state_;
    s16 *next = next_;
    CardSlot *info;

    func_80042AF4();
    x = D_80083A70 - 20;
    func_80045F54(x, D_80083A74 + D_80083A68 * 7, D_80034DD0);
    func_80045F54(x, D_80083A74 + D_80083A68 * 8, D_80034DDC, (port >> 4) + 1);
    func_80042AF4();
    func_80042AF4();
    info = func_80043044(port);
    D_80083A54 = 1;
    if (info->unk0 != 1 && info->unk0 != -3)
    {
        *state = 2;
        return;
    }
    if (info->status != -4)
    {
        D_80083C14 = func_8003FA3C(port, *state);
        if (*next == 9)
        {
            *state = 9;
            *next = 0;
            return;
        }
    }
    *state = 3;
}

/* Find the Blasto saves on the card in `port` and read their titles (all of
 * them with state 9, else just the first). Returns how many were found. */
s16 func_8003FA3C(s32 port, u8 state)
{
    u8 index = 0;
    CardDirEntry *entry = D_801BACF0;
    CardTitle *title = D_801BC3D8;
    s16 count = 0;
    u8 *buf;
    s16 len;

    len = strlen(D_800834A4);
    buf = D_80083C98;
    if (state != 9)
    {
        for (; entry->unk18 != 0xAAAAA; entry++, index++)
        {
            if (strncmp(entry->name, D_800834A4, len) == 0)
            {
                D_801BED50[count++] = index;
                break;
            }
        }
        if (count > 0)
        {
            func_80042AF4();
            func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_800834D0);
            func_80042AF4();
            func_80042AF4();
            if (func_8004380C(entry, port, buf) >= 0)
            {
                func_8003FC88((u16 *)(buf + 4), title->name, (u8 *)entry);
            }
        }
    }
    else
    {
        for (; entry->unk18 != 0xAAAAA; entry++, index++)
        {
            func_80042AF4();
            func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_800834D0);
            func_80042AF4();
            func_80042AF4();
            if (func_8004380C(entry, port, buf) >= 0)
            {
                func_8003FC88((u16 *)(buf + 4), title->name, (u8 *)entry);
                buf += 0x200;
                title++;
            }
            if (strncmp(entry->name, D_800834A4, len) == 0)
            {
                D_801BED50[count++] = index;
            }
        }
    }
    return count;
}

/* Turn a save title (16-bit characters) into a C string. */
void func_8003FC88(u16 *src, char *dst, u8 *header)
{
    s16 i;

    if (func_80043D08(src, dst, header) && (u8)*dst != 0xFF)
    {
        return;
    }
    if (isalnum(*(u8 *)src))
    {
        for (i = 0; i < 32; i++)
        {
            dst[i * 2] = src[i];
            dst[i * 2 + 1] = src[i] >> 8;
        }
        dst[i] = 0;
        return;
    }
    if (header[1] == 'I')
    {
        strcpy(dst, "Japanese Game");
    }
    else
    {
        strcpy(dst, "Unknown Game Type");
    }
    func_8003D13C();
}

const char D_80034E14[] = "NO MEMORY CARD IN";
const char D_80034E28[] = "MEMORY CARD SLOT %d";
const char D_80034E3C[] = "Insert a Memory Card";
const char D_80034E54[] = "Or Press # to Exit";
const char D_80034E68[] = "Memory Card is Full.";
const char D_80034E80[] = "Insert another memory card";
const char D_80034E9C[] = "or delete other saved games.";
const char D_80034EBC[] = "Press X For Delete Menu";
const char D_80034ED4[] = "need %d block to save";
const char D_80034EEC[] = "currently have %d blocks free";
const char D_80034F0C[] = "Press X to delete";
const char D_80034F20[] = "Press # to return to previous screen";
const char D_80034F48[] = "Delete %s+";
const char D_80034F54[] = "Press X to Delete";
const char D_80034F68[] = "Are you sure you want";
const char D_80034F80[] = "to delete %s+";
const char D_80034F90[] = "Deleting";
const char D_80034F9C[] = "No Games To Load";
const char D_80034FB0[] = "Memory Card in";
const char D_80034FC0[] = "is formatted";
const char D_80034FD0[] = "Press X to Continue";
const char D_80034FE4[] = "Can't Format Card";
const char D_80034FF8[] = "Card might be bad";
const char D_8003500C[] = "OverWrite %s";
const char D_8003501C[] = "with %s+";
const char D_80035028[] = "Press X to Overwrite";
const char D_80035040[] = "Are you sure you";
const char D_80035054[] = "want to overwrite+";
const char D_80035068[] = "Save Completed";
const char D_80035078[] = "Load Completed";
const char D_80035088[] = "Press X to Start";
const char D_8003509C[] = "Press X to load";
const char D_800350AC[] = "Save %s+";
const char D_800350B8[] = "(ONE MEMORY CARD BLOCK REQUIRED)";
const char D_800350DC[] = "Press X to Save";
const char D_800350EC[] = "Data In %s";
const char D_800350F8[] = "is bad.  Cannot Load";

/* "No memory card in slot %d". */
void func_8003FE10(s32 port, u8 *state, s16 *next)
{
    s16 x;
    s16 status;

    *next = 0;
    if (D_80083A6C < 0)
    {
        D_80083A6C = 20;
        status = func_800435A0(port);
        if (status == 1 || status == -3)
        {
            D_80083A7C = 1;
            *state = 0;
            return;
        }
        if (port < 16)
        {
            D_80083C4C = 0;
        }
        else
        {
            D_80083C54 = 0;
        }
    }
    x = D_80083A70 - 20;
    func_80045F54(x, D_80083A74 + D_80083A68 * 5, D_80034E14);
    func_80045F54(x, D_80083A74 + D_80083A68 * 6, D_80034E28, (port >> 4) + 1);
    func_80045F54(x, D_80083A74 + D_80083A68 * 8, D_80034E3C);
    func_80045F54(x, D_80083A74 + D_80083A68 * 9, D_80034E54);
    D_80083A60 = 1;
}

/* Check the card in `port` and pick the next state. */
void func_8003FF54(s32 port, u8 *state)
{
    s16 i;
    CardSlot *slot;

    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    D_80083A6C = 20;
    i = port != 0;
    slot = &D_80083BB0[i];
    switch (slot->status)
    {
        case 1:
            if (D_80083A34 == 0)
            {
                D_80083A5C = 16;
                D_80083A44 = 1;
                D_80083A60 = 0;
                D_80083A48 = 0;
                D_80083A4C = 0;
                *state = 14;
            }
            else if (D_80083A34 == 1)
            {
                *state = 15;
            }
            break;
        case -4:
            D_80083A60 = 1;
            D_80083A4C = 1;
            D_80083A5C = 15;
            D_80083A54 = 1;
            D_80083A44 = 0;
            D_80083A50 = 0;
            D_80083A48 = 0;
            *state = 4;
            break;
        case -3:
            *state = 1;
            break;
        case -2:
            *state = 2;
            break;
    }
}

/* "Memory card is full". */
void func_80040068(s32 port, u8 *state)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    D_80083A54 = 0;
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 4, D_80034E68);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 5, D_80034E80);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 6, D_80034E9C);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_80034EBC);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_800834E4);
    if (func_80053888(0, 0x40))
    {
        *state = 9;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
    else if (func_80053888(0, 0x10))
    {
        *state = 13;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
}

/* Memory card menu: draw the save list, move the cursor and handle the pad. */
void func_80040198(s32 port, u8 *state, s16 *next)
{
    u8 less;
    u8 more;
    s16 w;
    s16 i;

    less = 0;
    more = 0;
    if (func_80042420(port))
    {
        *state = 2;
        D_800834FE = -1;
        return;
    }
    if (D_800834FE == -1)
    {
        func_8003FA3C(port, *state);
        D_800834FE = 0;
        if (port == 0)
        {
            D_80083A0C = 0;
        }
        else
        {
            D_80083A0C = 1;
        }
        D_80083A08 = &D_80083BB0[D_80083A0C];
        D_80083A10 = D_80083A08->unk3;
        D_80083A54 = 0;
        D_80083A14 = 0;
        if (D_80083A10 >= 5)
        {
            D_80083A18 = 5;
        }
        else
        {
            D_80083A18 = D_80083A10;
        }
    }
    if (D_80083A10 == 0)
    {
        *state = 1;
        D_800834FE = -1;
        *next = 0;
        return;
    }
    if (D_80083A10 >= 6)
    {
        less = D_80083A14 != 0;
        more = D_80083A18 < D_80083A10;
    }
    func_80045BB4(100, 200, 200);
    func_80045F54(D_80083A70 - 64, D_80083A74, D_80083500);
    w = func_80045D2C(D_80083500) + 20;
    func_80045F54(D_80083A70 + w - 64, D_80083A74, D_80083508);
    func_80045BB4(-1, -1, -1);
    for (i = D_80083A14; i < D_80083A18; i++)
    {
        D_80083A0C = i - D_80083A14;
        func_80045F54(D_80083A70 + ((w - 20) >> 1) - 64, D_80083A74 + D_80083A68 * (D_80083A0C + 2), D_80083510,
                      D_80083C98[i * 0x200 + 3]);
        if (D_800834FE == i)
        {
            s16 tw = func_80045D2C(D_801BC3D8[i].name);

            setXYWH(&D_80083F60[D_80083744], D_80083A70 + w - 66, D_80083A74 + D_80083A68 * (D_80083A0C + 2) - 1,
                    tw + 4, D_80079A94.unk10 + 2);
            addPrim(D_80083C1C + 5, &D_80083F60[D_80083744]);
            setXYWH(&D_80083F90[D_80083744], D_80083A70 + w - 68, D_80083A74 + D_80083A68 * (D_80083A0C + 2) - 2,
                    tw + 8, D_80079A94.unk10 + 4);
            addPrim(D_80083C1C + 5, &D_80083F90[D_80083744]);
            SetDrawMode(&D_80083F48[D_80083744], 0, 0, GetTPage(2, 3, 0, 0), NULL);
            addPrim(D_80083C1C + 2, &D_80083F48[D_80083744]);
        }
        func_80045F54(D_80083A70 + w - 64, D_80083A74 + D_80083A68 * (D_80083A0C + 2), D_80083514, D_801BC3D8[i].name);
    }
    func_80045BB4(200, 50, 50);
    if (more)
    {
        func_80045F54(D_80083A70 + w - 64, D_80083A74 + D_80083A68 * (D_80083A0C + 3), D_800834E8);
    }
    if (less)
    {
        func_80045F54(D_80083A70 + w - 64, D_80083A74 + D_80083A68, D_800834E8);
    }
    func_80045BB4(100, 200, 200);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * (D_80083A0C + 5), D_80034ED4, 1);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * (D_80083A0C + 6), D_80034EEC, D_80083A08->unk1);
    if (D_800834FE >= 0)
    {
        func_80046AA0(256, D_80083A74 + D_80083A68 * (D_80083A0C + 8), (char *)D_80034F0C, 0);
    }
    func_80046AA0(256, D_80083A74 + D_80083A68 * (D_80083A0C + 9), (char *)D_80034F20, 0);
    func_80045BB4(-1, -1, -1);
    if (func_80053888(0, 0x1000))
    {
        if (D_800834FE == D_80083A14 && D_800834FE != 0)
        {
            D_800834FE--;
            D_80083A14--;
            D_80083A18--;
        }
        else if (--D_800834FE < 0)
        {
            D_800834FE = 0;
            return;
        }
    }
    else if (func_80053888(0, 0x4000))
    {
        if (D_800834FE == D_80083A18 - 1 && D_80083A18 != D_80083A10)
        {
            D_800834FE++;
            D_80083A18++;
            D_80083A14++;
        }
        else if (++D_800834FE >= D_80083A10)
        {
            D_800834FE = D_80083A10 - 1;
            return;
        }
    }
    else if (func_80053888(0, 0x10))
    {
        *state = 1;
        D_800834FE = -1;
        *next = 0;
    }
    else if (func_80053888(0, 0x40))
    {
        D_80083BD4 = D_800834FE;
        *state = 8;
        *next = 9;
        D_800834FE = -1;
    }
    else
    {
        return;
    }
    func_8004936C(func_8004D894(), 0, -2, -2);
}

/* "Delete %s?". */
void func_80040968(s32 port, u8 *state, s16 *next)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    if (*next == 9)
    {
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 4, D_80034F48, D_801BC3D8[D_80083BD4].name);
    }
    else
    {
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 4, D_80034F48, D_80083A3C->name);
    }
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_80034F54);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_800834E0);
    if (func_80053888(0, 0x40))
    {
        *state = 19;
        return;
    }
    if (func_80053888(0, 0x10))
    {
        if (*next == 9)
        {
            *state = *next;
        }
        else if (D_80083A34 == 0)
        {
            *state = 14;
        }
        else if (D_80083A34 == 1)
        {
            *state = 15;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
}

/* "Are you sure you want to delete %s?", then delete. */
void func_80040AEC(s32 port, u8 *state, s16 *next)
{
    CardDirEntry *entry;

    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    if (!D_800834F4)
    {
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 5, D_80034F68);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 6, D_80034F80, D_801BC3D8[D_80083BD4].name);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_80034F54);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_800834E4);
    }
    if (func_80053888(0, 0x40) || D_800834F4)
    {
        entry = &D_801BACF0[D_80083BD4];
        func_8004936C(func_8004D894(), 0, -2, -2);
        func_80042AF4();
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_80034F90);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_80083514, D_800834EC);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_80083514, D_800834F0);
        func_80042AF4();
        func_80042AF4();
        func_80043838(entry, port);
        *state = 1;
        return;
    }
    if (func_80053888(0, 0x10))
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        if (*next == 9)
        {
            *state = *next;
        }
        else if (D_80083A34 == 0)
        {
            *state = 14;
        }
        else if (D_80083A34 == 1)
        {
            *state = 15;
        }
    }
}

/* Remove the current save from the buffer and write the rest back. */
s16 func_80040D54(CardDirEntry *entry, s32 port, s16 *next)
{
    CardBlockHeader *header = (CardBlockHeader *)((u8 *)D_80083A38 + 0x200);
    CardFile *file = D_80083A3C;
    s32 end = (s32)header + header->size;
    s32 size = file->size;
    s32 total;
    s32 result;

    if (header->count == 1 && *next == 2)
    {
        func_80043838(entry, port);
        func_8003DB38(D_80083A38);
        return 1;
    }
    if ((s32)file + size < end)
    {
        func_8003D9C4(file, (u8 *)D_80083A3C + D_80083A3C->size, end - ((s32)D_80083A3C + D_80083A3C->size));
    }
    header->size -= size;
    total = header->size + 0x200;
    header->count--;
    if (total & 0x7F)
    {
        total = ((total >> 7) + 1) << 7;
    }
    result = func_80043AAC(entry, D_800834A4, D_80083A38, total, port);
    func_8003DB38(D_80083A38);
    return result;
}

void func_80040E68(s32 port, u8 *state)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, (char *)D_80034F9C);
}

/* "Memory card in slot %d is formatted". */
void func_80040EC8(s32 port, u8 *state)
{
    s16 x = D_80083A70 - 20;

    func_80045F54(x, D_80083A74 + D_80083A68 * 5, D_80034FB0);
    func_80045F54(x, D_80083A74 + D_80083A68 * 6, D_80034DDC, (port >> 4) + 1);
    func_80045F54(x, D_80083A74 + D_80083A68 * 7, D_80034FC0);
    func_80045F54(x, D_80083A74 + D_80083A68 * 9, D_80034FD0);
    if (func_80053888(0, 0x40))
    {
        *state = 1;
        D_80083A50 = 0;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
}

/* "Can't format card". */
void func_80040FE4(s32 port, u8 *state)
{
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 5, D_80034FE4);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 6, D_80034FF8);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_800834E4);
    if (func_80053888(0, 0x10))
    {
        *state = 13;
        D_80083A50 = 0;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
}

/* "Overwrite %s with %s?". */
void func_800410A8(s32 port, u8 *state)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    if (!D_800834F4)
    {
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 6, D_8003500C, D_80083A3C->name);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_8003501C, D_8007950C[D_80083D0C].name);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_80035028);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 10, D_800834E4);
    }
    if (func_80053888(0, 0x40) || D_800834F4)
    {
        D_80083A4C = 0;
        *state = 12;
        return;
    }
    if (func_80053888(0, 0x10))
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        func_8003DB38(D_80083A38);
        *state = 13;
    }
}

/* "Are you sure you want to overwrite?", then save. */
void func_80041210(s32 port, u8 *state, s16 *next)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    if (!D_800834F4)
    {
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 5, D_80035040);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 6, D_80035054);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_80035028);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_800834E4);
    }
    if (func_80053888(0, 0x40) || D_800834F4)
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        func_80042AF4();
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_800834DC);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_80083514, D_800834EC);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_80083514, D_800834F0);
        func_80042AF4();
        func_80042AF4();
        func_80042478(port, state, next);
        func_8003DB38(D_80083A38);
        *state = 17;
        return;
    }
    if (func_80053888(0, 0x10))
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        func_8003DB38(D_80083A38);
        *state = 13;
    }
}

/* "Save completed" / "Load completed". */
void func_80041428(s32 port, u8 *state)
{
    s16 x = D_80083A70;

    if (D_80083A34 == 1)
    {
        func_80045F54(x, D_80083A74 + D_80083A68 * 6, D_80035068);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_800834E4);
        if (func_80053888(0, 0x10))
        {
            *state = 13;
            func_8004936C(func_8004D894(), 0, -2, -2);
        }
    }
    else
    {
        func_80045F54(x, D_80083A74 + D_80083A68 * 6, D_80035078);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_80035088);
        if (func_80053888(0, 0x40))
        {
            *state = 13;
            func_8004936C(func_8004D894(), 0, -2, -2);
        }
    }
}

/* Confirm/delete screen of a card slot. */
void func_80041530(s32 port, u8 *state, s16 *next)
{
    char name[0x18];
    u8 done;
    s16 skip;
    CardFile *file;
    u8 locked;
    s16 status;
    CardDirEntry *entry;
    u8 count;
    u8 sel;
    u8 i;
    s32 y;
    s16 w;

    file = NULL;
    locked = 0;
    done = 16;
    if (D_80083A6C < 0)
    {
        D_80083A6C = 20;
        status = func_800435A0(port);
        if (status < 0)
        {
            *state = 2;
            if (!D_80083517)
            {
                func_8003DB38(D_80083A1C);
                D_80083517 = 1;
            }
            D_80083518 = 1;
            BOOT_PARAMS->unk2C = 0;
            return;
        }
        if (status == -3)
        {
            func_80043698(port);
            done = 0;
        }
        if (func_8004361C(port ^ 16) == -3)
        {
            func_80043698(port ^ 16);
            done = 0;
        }
        if (!done)
        {
            func_8003F75C(port, &done, &skip);
            D_80083A54 = 1;
        }
    }
    entry = &D_801BACF0[D_801BED50[0]];
    if (!D_80083C14)
    {
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_80034F9C);
        if (D_80083518)
        {
            locked = 1;
            D_80083A20 = 0;
            D_80083A60 = 1;
            D_80083A54 = 1;
            D_80083A5C = 15;
            D_80083A4C = 1;
            D_80083A48 = 0;
            D_80083A44 = 0;
            D_80083518 = 0;
            D_80083A50 = 0;
        }
    }
    else
    {
        if (D_80083517)
        {
            D_80083A1C = func_8003DAC8(entry->unk18, 0, 1);
            func_80042AF4();
            func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_800834D0);
            func_80042AF4();
            func_80042AF4();
            if (func_800439A4(entry, D_80083A1C, entry->unk18, port) < 0)
            {
                *state = 1;
                func_8003DB38(D_80083A1C);
                D_80083518 = 1;
                return;
            }
            D_80083517 = 0;
            D_80083A20 = 0;
            D_80083A24 = 0;
            count = D_80083A1C[0x20D];
            count++;
            if (count >= 10)
            {
                D_80083A28 = 10;
            }
            else
            {
                D_80083A28 = count;
            }
        }
        locked = 0;
        file = (CardFile *)(D_80083A1C + 0x22C);
        count = D_80083A1C[0x20D];
        count++;
        sel = D_80083A1C[0x20C];
        D_80083A20 = sel;
        for (i = 0; i < count; i++)
        {
            strcpy(name, D_8007950C[i].name);
            D_80083A20 = sel;
            if (i == sel)
            {
                y = D_80083A74 + 7 + D_80083A68 * 4;
                if (D_80083A50)
                {
                    if (i == (s8)sel)
                    {
                        w = func_80045D2C(name);
                        func_80045F54(D_80083A70, y, D_80083514, name);
                        setXYWH(&D_80083F60[D_80083744], D_80083A70 - 2, y - 1, w + 4, D_80079A94.unk10 + 2);
                        addPrim(D_80083C1C + 2, &D_80083F60[D_80083744]);
                        setXYWH(&D_80083F90[D_80083744], D_80083A70 - 4, y - 2, w + 8, D_80079A94.unk10 + 4);
                        addPrim(D_80083C1C + 5, &D_80083F90[D_80083744]);
                        SetDrawMode(&D_80083F48[D_80083744], 0, 0, GetTPage(2, 3, 0, 0), NULL);
                        addPrim(D_80083C1C + 2, &D_80083F48[D_80083744]);
                    }
                    else
                    {
                        func_80045F54(D_80083A70, y, D_80083514, name);
                    }
                }
                else
                {
                    func_80045C20(-1, -1, -1, 1, 0, -1);
                    func_80045F54(D_80083A70, y, D_80083514, name);
                    func_80045C20(-1, -1, -1, 0, 1, -1);
                }
            }
        }
        if (!D_80083A50)
        {
            func_80045C20(-1, -1, -1, 1, 0, -1);
        }
        func_80045C20(-1, -1, -1, 0, 1, -1);
        if (D_80083A50)
        {
            func_80045C20(-1, -1, -1, 1, 0, -1);
            func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_8003509C);
            func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_800834E0);
            func_80045C20(-1, -1, -1, 0, 1, -1);
        }
    }
    if (D_80083A50)
    {
        D_80083A54 = 0;
        if (func_80053888(0, 0x40) && !locked)
        {
            func_8004936C(func_8004D894(), 0, -2, -2);
            D_80083A3C = file;
            D_80083CFC = D_80083A20;
            *state = 18;
            D_800834F8 = NULL;
            if (!D_80083517)
            {
                D_80083517 = 1;
                D_800834F8 = D_80083A1C;
            }
            D_80083518 = 1;
            return;
        }
        if (func_80053888(0, 0x10))
        {
            func_8004936C(func_8004D894(), 0, -2, -2);
            D_80083A5C = 15;
            D_80083A50 = 0;
            D_80083A4C = 1;
            D_80083A44 = 0;
            D_80083A48 = 0;
            D_80083518 = 1;
            D_80083A54 = 1;
            func_80053FD8();
        }
    }
    else if ((func_80053888(0, 0x40) && D_80083A4C) || (func_80053888(0, 0x10) && !D_80083A50))
    {
        if (!D_80083517)
        {
            func_8003DB38(D_80083A1C);
            D_80083517 = 1;
        }
        D_80083518 = 1;
        func_8004936C(func_8004D894(), 0, -2, -2);
    }
}

/* Take the loaded save file. */
void func_80041D3C(s32 port, u8 *state)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    func_8004936C(func_8004D894(), 0, -2, -2);
    if (D_80083A3C != NULL)
    {
        D_80083C48 = D_80083A3C->size - 0x24;
        D_80083C18 = func_8003DAC8(D_80083C48, 0, 1);
        func_8003D9C4(D_80083C18, D_80083A3C + 1, D_80083C48);
        BOOT_PARAMS->unkB0 = D_80083A3C->unk20;
        if (!func_800422AC(D_80083C18, D_80083A3C))
        {
            *state = 16;
            return;
        }
    }
    D_80083A50 = 0;
    *state = 17;
    D_80083A78 = 1;
    if (D_800834F8 != NULL)
    {
        func_8003DB38(D_800834F8);
        D_800834F8 = NULL;
    }
}

/* "Save %s?". */
void func_80041E34(s32 port_, u8 *state_, s16 *next)
{
    u8 done = 16;
    s32 port = port_;
    u8 *state = state_;
    s16 skip;
    s16 status;
    CardDirEntry *entry;
    CardSlot *slot;
    CardBlockHeader *header;
    CardFile *file;
    s32 i;

    if (D_80083A6C < 0)
    {
        D_80083A6C = 20;
        status = func_800435A0(port);
        if (status < 0)
        {
            *state = 2;
            if (!D_80083519)
            {
                func_8003DB38(D_80083A2C);
                D_80083519 = 1;
            }
            BOOT_PARAMS->unk2C = 0;
            return;
        }
        if (status == -3)
        {
            func_80043698(port);
            done = 0;
        }
        if (func_8004361C(port ^ 16) == -3)
        {
            func_80043698(port ^ 16);
            done = 0;
        }
        if (!done)
        {
            func_8003F75C(port, &done, &skip);
            D_80083A54 = 1;
        }
    }
    entry = &D_801BACF0[D_801BED50[0]];
    i = port != 0;
    slot = &D_80083BB0[i];
    if (!D_80083C14)
    {
        if (slot->unk1 <= 0)
        {
            *state = 7;
            D_80083BA8 = 1;
            if (!D_80083519)
            {
                func_8003DB38(D_80083A2C);
                D_80083519 = 1;
            }
            return;
        }
    }
    else
    {
        if (D_80083519)
        {
            D_80083A2C = func_8003DAC8(entry->unk18, 0, 1);
            func_80042AF4();
            func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_800834D0);
            func_80042AF4();
            func_80042AF4();
            if (func_800439A4(entry, D_80083A2C, entry->unk18, port) < 0)
            {
                *state = 1;
                func_8003DB38(D_80083A2C);
                return;
            }
            D_80083519 = 0;
        }
        header = (CardBlockHeader *)(D_80083A2C + 0x200);
        file = (CardFile *)(header + 1);
        if (header->count > 0)
        {
            *state = 11;
            D_80083A3C = file;
            D_80083519 = 1;
            D_80083A38 = D_80083A2C;
            return;
        }
    }
    if (!D_800834F4)
    {
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 6, D_800350AC, D_8007950C[D_80083D0C].name);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_800350B8);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 10, D_800350DC);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 11, D_800834E0);
    }
    D_80083A54 = 0;
    if (func_80053888(0, 0x40) || D_800834F4)
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        func_80042AF4();
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 7, D_800834DC);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_80083514, D_800834EC);
        func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_80083514, D_800834F0);
        func_80042AF4();
        *state = 10;
        if (!D_80083519)
        {
            func_8003DB38(D_80083A2C);
        }
        D_80083519 = 1;
        return;
    }
    func_80053888(0, 0x80);
    if (func_80053888(0, 0x10))
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        *state = 13;
        if (!D_80083519)
        {
            func_8003DB38(D_80083A2C);
            D_80083519 = 1;
        }
        D_80083A54 = 1;
    }
}

/* Check a save file's checksum. */
s16 func_800422AC(u8 *data, CardFile *file)
{
    s16 i;
    s32 sum = 0;
    s32 count = file->size - 0x24;

    for (i = 0; i < count; i++)
    {
        sum += data[i] + i;
    }
    if (sum == file->checksum)
    {
        file->valid = 1;
    }
    return file->valid;
}

/* "Data in %s is bad. Cannot load". */
void func_80042320(s32 port, u8 *state)
{
    if (func_80042420(port))
    {
        *state = 2;
        return;
    }
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 6, D_800350EC, D_80083A3C->name);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 8, D_800350F8);
    func_80045F54(D_80083A70, D_80083A74 + D_80083A68 * 9, D_800834E0);
    if (func_80053888(0, 0x10))
    {
        func_8004936C(func_8004D894(), 0, -2, -2);
        *state = 14;
        if (D_800834F8 != NULL)
        {
            func_8003DB38(D_800834F8);
            D_800834F8 = NULL;
        }
    }
}

u8 func_80042420(s32 port)
{
    u8 changed = 0;

    if (D_80083A6C < 0)
    {
        D_80083A6C = 20;
        if (func_800435A0(port) < 0)
        {
            changed = 1;
            BOOT_PARAMS->unk2C = 0;
        }
    }
    return changed;
}

/* Write the save: add it to the card's Blasto file (or make a new one). */
void func_80042478(s32 port, u8 *state, s16 *next)
{
    char name[0x20];
    char title[0x68];
    u8 *data;
    u8 isNew;
    CardDirEntry *entry;
    u8 *old;
    u8 *save;
    CardBlockHeader *header;
    CardFile *file;
    u8 *buf;
    s32 total;
    u8 blocks;
    s16 status;

    D_80083C48 += 4 - (D_80083C48 & 3);
    isNew = 0;
    strcpy(name, D_800834A4);
    for (entry = D_801BACF0; entry->unk18 != 0xAAAAA; entry++)
    {
        if (strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    if (entry->unk18 == 0xAAAAA)
    {
        entry = NULL;
        isNew = 1;
        if (D_80083BB0[port != 0].unk1 <= 0)
        {
            *state = 7;
            return;
        }
    }
    if (entry != NULL)
    {
        old = func_8003DAC8(entry->unk18, 0, 1);
        save = func_8003DAC8(D_80083C48 + 0x24 + entry->unk18, 0, 1);
        if (func_800439A4(entry, old, entry->unk18, port) < 0)
        {
            *state = 1;
            return;
        }
        header = (CardBlockHeader *)(old + 0x200);
        func_8003D9C4(save, old, 0x200);
        func_8003D9C4(save + 0x200, header, 0x2C);
        header = (CardBlockHeader *)(save + 0x200);
        func_80042914((CardFile *)(save + 0x22C));
        buf = save;
        data = save;
        header->count = 1;
        header->unkC = ((CardFile *)(save + 0x22C))->title;
        header->unkD = ((CardFile *)(save + 0x22C))->title;
        header->size = ((CardFile *)(save + 0x22C))->size + 0x2C;
    }
    else
    {
        old = func_8003DAC8(D_80083C48 + 0x250, 0, 1);
        save = NULL;
        header = (CardBlockHeader *)(old + 0x200);
        header->size = 0x2C;
        header->count = 0;
        header->magic = 0xBABEFACE;
        buf = old;
        data = old;
        header->unkC = D_80083D0C;
        file = (CardFile *)((u8 *)header + header->size);
        header->unkD = D_80083D0C;
        header->unk26 = 0;
        header->unk27 = 1;
        header->unkE = 0;
        func_80042914(file);
        header->size += file->size;
        header->count++;
    }
    header->unk8 = 9;
    header->unk1C = BOOT_PARAMS->unk18;
    header->unk1E = BOOT_PARAMS->unk1C;
    header->unk20 = BOOT_PARAMS->unk20;
    header->unk22 = BOOT_PARAMS->unk24;
    header->unk24 = BOOT_PARAMS->unkB2;
    header->unk25 = BOOT_PARAMS->unk2C;
    header->unk27 = BOOT_PARAMS->unk28;
    if (header->unk26 == 0)
    {
        header->unk26 = BOOT_PARAMS->unkB4;
    }
    if (header->unkE == 0)
    {
        header->unkE = BOOT_PARAMS->unkAC;
    }
    func_8003D9C4(header->buttons, BOOT_PARAMS->unk30, 12);
    total = header->size + 0x200;
    if (total & 0x7F)
    {
        total = ((total >> 7) + 1) << 7;
    }
    blocks = total / 0x2000 + ((total & 0x1FFF) ? 1 : 0);
    if (blocks < 2)
    {
        blocks = 1;
    }
    if (isNew)
    {
        bzero(buf, 0x200);
        buf[0] = 'S';
        buf[1] = 'C';
        buf[2] = 0x11;
        buf[3] = blocks;
        strcpy(title, (char *)func_80052898(D_8008351C, D_80083524));
        func_80043CA4(buf, title);
    }
    strcpy(title, D_800834B0);
    strcat(title, D_80083528);
    strcat(title, D_8007950C[D_80083D0C].name);
    func_80043EB0(title, buf + 4);
    status = func_80043AAC(entry, name, data, total, port);
    if (status >= 0)
    {
        *state = 17;
        D_80083A78 = 1;
    }
    else if (status == -12)
    {
        *state = 7;
        D_80083BA8 = 1;
    }
    else
    {
        *state = 1;
    }
    if (save != NULL)
    {
        func_8003DB38(save);
    }
    func_8003DB38(old);
}

extern u16 D_800100B0[];

/* Fill in the save file header and copy the data after it. */
void func_80042914(CardFile *file)
{
    s32 sum, i;

    sum = i = 0;
    strcpy(file->name, D_8007950C[D_80083D0C].name);
    file->size = D_80083C48 + 0x24;
    for (i = 0; i < D_80083C48; i++)
    {
        sum += ((u8 *)D_80083C18)[i] + i;
    }
    file->valid = 0;
    file->checksum = sum;
    file->magic = 0xDEADBEEF;
    file->title = D_80083D0C;
    file->unk20 = D_800100B0[0];
    func_8003D9C4(file + 1, D_80083C18, D_80083C48);
}

/* Switch between the two card slots with the pad. */
u8 func_800429E8(void)
{
    if (D_80083A50)
    {
        return 0;
    }
    if (!D_80083C4C)
    {
        return 0;
    }
    if (!D_80083C54)
    {
        return 0;
    }
    if (func_80053888(0, 4) || func_80053888(0, 1))
    {
        if (D_800834C4 == 0)
        {
            return 0;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
        D_800834C4 = 0;
        D_80083A7C = 1;
        return 1;
    }
    if (func_80053888(0, 8) || func_80053888(0, 2))
    {
        if (D_800834C4 == 16)
        {
            return 0;
        }
        func_8004936C(func_8004D894(), 0, -2, -2);
        D_800834C4 = 16;
        D_80083A7C = 1;
        return 1;
    }
    return 0;
}

/* End of a card screen frame: draw the background and flip. */
void func_80042AF4(void)
{
    addPrim(&D_80083C1C[6], &D_80083E78[D_80083744][1]);
    addPrim(&D_80083C1C[6], &D_80083E78[D_80083744][0]);
    func_8005814C();
    func_800535D0(D_80087F18[D_80083744] + 0x800 - 1);
    ClearOTagR(D_80087F18[D_80083744], 0x800);
    D_80083C1C = D_80087F18[D_80083744];
    D_80083BD0 = D_80083744;
    func_80045B98();
    D_80083C70 = (u8 *)0x80010100 + ((s32)D_24700 / 2) * D_80083744;
}

/* ---- .sdata (in address order) ------------------------------------------ */
char *D_800834A4 = (char *)D_80034CF0; /* "BASCUS-94412-Blasto" */
char D_800834A8[] = "Blasto";
char *D_800834B0 = D_800834A8;
char D_800834B4[] = "M_MESS2";
char D_800834BC[] = "M_MESS1";
s32 D_800834C4 = 0;
char D_800834C8[] = "Reading";
char *D_800834D0 = D_800834C8;
char D_800834D4[] = "Saving";
char *D_800834DC = D_800834D4;
char *D_800834E0 = (char *)D_80034D58;
char *D_800834E4 = (char *)D_80034D6C;
char *D_800834E8 = (char *)D_80034D7C;
char *D_800834EC = (char *)D_80034D88;
char *D_800834F0 = (char *)D_80034D98;
u8 D_800834F4 = 0;
void *D_800834F8 = NULL;
u8 D_800834FC[2] = {1, 0};
s16 D_800834FE = -1;
char D_80083500[] = "BLOCKS";
char D_80083508[] = "TITLE";
char D_80083510[] = "%d";
char D_80083514[] = "%s";
u8 D_80083517 = 1;
u8 D_80083518 = 1;
u8 D_80083519 = 1;
char D_8008351C[] = "BLOGO";
char D_80083524[] = "TIM";
char D_80083528[] = " - ";
char D_8008352C[] = "bu10:";
char D_80083534[] = "bu00:";
