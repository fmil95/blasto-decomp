/*
 * text.c: the on-screen text / font system (printf-style drawing).
 */

#include "frontend.h"

void *func_8003DAC8(u32 size, s32 b, s32 clear);
void func_8003DB38(void *ptr);
void func_80055D34(s32 id);
void func_800566B0(s32 image);
s32 func_8004BF14(s32 a, s32 b, s32 c);
void func_8004C040(s32 a);
void func_80046F40(s32 a, s32 b, s32 c);
void SsSetSerialAttr(s32 a, s32 b, s32 c);
void SsSetSerialVol(s32 a, s32 b, s32 c);
s16 SsVabTransBodyPartly(s32 a, s32 b, s16 vab);
s16 SsVabTransCompleted(s32 a);
s16 func_8004B654();
s32 func_80051304(s32 a);

extern char D_800351C4[]; /* "0123456789ABCDEF" */
extern void *D_80083AEC[2];
extern void *D_801BC390[];
extern void *D_801BBC18[];
extern u8 D_80083CBD;
extern u8 D_80083CBE;
extern Font *D_800840D8[8];

/* A VAB transfer (func_80046EB8). */
typedef struct VabWork
{
    /* 0x00 */ u8 unk0[0x8];
    /* 0x08 */ s32 vabId;
} VabWork;

/* An open sequence (func_800473F8). */
typedef struct SeqEntry
{
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s32 unkC;
} SeqEntry;

/* Small data owned by this file, in address order. */
s16 D_80083570 = 0;
s16 D_80083572 = 0;
u16 D_80083574 = 1;
s16 D_80083576 = 0;
char *D_80083578 = D_800351C4;
u8 D_8008357C = 1;
char D_80083580[4] = "TIM";
char D_80083584[4] = "%c";
s32 D_80083588 = 0;
char D_8008358C[8] = "%j%s";
s16 D_80083594 = 1;
s16 D_80083596 = 0;
Font *D_80083AE0;
s32 D_80083AE4;
s16 D_80083AF4;
s16 D_80083AF8;
s32 D_80083AFC;
s32 D_80083C9C;
u8 D_80083CBC;
s32 D_800835B0;
s32 D_800835B4;
s32 D_800835B8;
s32 D_800835BC;
void *D_800835C0;
s32 D_800835D8;
s32 D_800835E0;
s32 D_80083C84;
s32 D_80083D08;

void func_80045638(s32 a, s32 b)
{
    s16 lines = a;
    s16 i;

    if (b == 0)
    {
        lines = 500;
    }
    D_80083C9C = b;
    D_80083CBE = 0x80;
    D_80083CBD = 0x80;
    D_80083CBC = 0x80;
    for (i = 0; i < 8; i++)
    {
        D_800840D8[i] = 0;
    }
    D_80083AE0 = 0;
    D_80083570 = 0;
    D_80083AE4 = 0x1000;
    D_80083576 = 0;
    D_80083AFC = 0;
    if (D_80083C9C != 0)
    {
        for (i = 0; i < 2; i++)
        {
            D_80083AEC[i] = func_8003DAC8(lines * 0x28, 0, 1);
        }
    }
    D_80083AF4 = lines;
    D_80083AF8 = 0;
    D_8008357C = 0;
}

void func_80045754(void)
{
    s32 i;

    if (D_80083C9C != 0)
    {
        for (i = 0; i < 2; i++)
        {
            if (D_80083AEC[i] != 0)
            {
                func_8003DB38(D_80083AEC[i]);
            }
        }
    }
    D_8008357C = 1;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800457C0);

void func_80045A94(Font *font)
{
    if (font->unk0 != 0)
    {
        func_800566B0(font->unk0);
        font->unk0 = 0;
        return;
    }
    func_80055D34(font->unk5);
}

/* Registers `font` in a free font slot; returns the slot, or 0 if none is free. */
s16 func_80045AE4(Font *font)
{
    s16 i;

    for (i = 0; i < 8; i++)
    {
        if (D_800840D8[i] == 0)
        {
            D_800840D8[i] = font;
            return i;
        }
    }
    return 0;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80045B40);

void func_80045B98(void)
{
    D_80083AF8 = 0;
    D_80083576 = 1 - D_80083576;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80045BB4);

/* Sets the text style; -1 leaves a parameter unchanged. */
void func_80045C20(s32 font, s16 a1, s32 a2, s16 a3, s16 a4, s32 a5)
{
    if (a1 != -1)
    {
        D_80083570 = a1;
    }
    if (a2 != -1)
    {
        D_80083AE4 = a2;
    }
    if ((s16)font != -1)
    {
        if ((u16)font >= 8)
        {
            D_80083AE0 = 0;
        }
        else
        {
            D_80083AE0 = D_800840D8[(s16)font];
        }
    }
    if (a3 != -1)
    {
        D_80083572 = a3;
    }
    if (a4 != -1)
    {
        D_80083574 = a4;
    }
    if (a5 != -1)
    {
        D_80083AFC = a5;
    }
    func_80045BB4(-1, -1, -1);
}

/* Width of character 0 of font `arg0`, scaled by the current spacing. */
s32 func_80045CDC(s32 arg0)
{
    if ((u16)arg0 >= 8)
    {
        return 0;
    }
    return D_800840D8[(s16)arg0]->unk10 * D_80083AE4 * 0x10 >> 0x10;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80045D2C);

/* Prints one character at the text cursor. */
void func_80045EFC(s32 a, s32 b, s32 c)
{
    func_80045F54(a, b, D_80083584, c & 0xFF);
}

void func_80045F28(void)
{
    func_80045F54();
}

void func_80045F48(s32 arg0)
{
    D_80083588 = arg0;
}

/* One glyph of a font image: texture offset and size. */
typedef struct GlyphInfo
{
    /* 0x00 */ u8 u;
    /* 0x01 */ u8 v;
    /* 0x02 */ u8 w;
    /* 0x03 */ u8 h;
} GlyphInfo;

/* One entry of the text draw list: a textured quad (plus an outline pass). */
typedef struct TextPrim
{
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r;
    /* 0x05 */ u8 g;
    /* 0x06 */ u8 b;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 u2;
    /* 0x1D */ u8 v2;
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
    /* 0x24 */ u8 u3;
    /* 0x25 */ u8 v3;
    /* 0x26 */ u8 unk26[2];
} TextPrim; /* size 0x28 */
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80045F54);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80046AA0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80046B20);

/* Stops sequence 0xB and resets the serial volume. */
void func_80046CC0(void)
{
    s32 seq = func_8004BF14(0xB, 0, 0x64);

    if (seq != 0)
    {
        func_8004C040(seq);
    }
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    D_80083596 = 0x7F;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80046D20);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80046E48);

s16 func_80046E8C(void)
{
    return D_80083594;
}

void func_80046E98(s32 a, s32 b)
{
    func_80046F40(a, b, 0);
}

/* Transfers a VAB body; remembers the progress in D_800835BC/D_800835C0. */
void *func_80046EB8(VabWork *vab, s32 arg1, s32 arg2)
{
    s16 r;

    r = SsVabTransBodyPartly(arg1, arg2, vab->vabId);
    if (r == -1)
    {
        D_800835BC = r;
        D_800835C0 = 0;
        return 0;
    }
    D_800835C0 = vab;
    D_800835BC = vab->vabId;
    if (r == -2)
    {
        return 0;
    }
    if (r == vab->vabId)
    {
        return vab;
    }
    return 0;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80046F40);

/* Checks the pending VAB transfer and unregisters it when done. */
s16 func_800471D8(void)
{
    s16 r = SsVabTransCompleted(0);

    if (r != 0 && D_800835BC != -1)
    {
        s32 id = D_800835BC;

        D_800835BC = -1;
        D_801BC390[id] = D_800835C0;
    }
    return r;
}

void func_80047234(s32 a, s32 b, s32 c)
{
    D_800835B0 = a;
    D_800835B4 = b;
    D_800835B8 = c;
}

/* Registers `arg0` in a free sequence slot. */
void *func_80047248(void *arg0)
{
    if (D_800835D8 != 0)
    {
        s16 slot = func_8004B654();

        if (slot != -1)
        {
            D_801BBC18[slot] = arg0;
            *(s32 *)((u8 *)arg0 + 0x84) = func_80051304((s32)((u8 *)arg0 + 4));
            return arg0;
        }
    }
    return 0;
}

void func_800472B4(s32 a, s32 b, s32 c)
{
    D_800835E0 = a;
    D_80083D08 = b;
    D_80083C84 = c;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800472C8);

/* Clears the top bit of the sequence handle (marks it stopped). */
void func_800473F8(SeqEntry *arg0)
{
    arg0->unkC &= 0x7FFFFFFF;
}

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80047410);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80047984);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80047BE4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80047CC8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80047E94);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80048864);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800488D0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800488E8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80048AE4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80048FD0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800491FC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80049268);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80049300);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004936C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800493E0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80049578);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800495DC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800497D8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800498B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80049A14);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80049DB4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004A3B8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004A434);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004A540);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004A5A0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004A710);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004AB70);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004ABEC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B054);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B0D0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B1CC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B22C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B370);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B3AC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B3DC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B408);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B4C0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B508);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B550);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B588);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B5D4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B60C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B654);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B68C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B6CC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004B7C8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004BA64);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004BAB4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004BD48);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004BDB8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004BF14);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004BFD8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004C040);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004C09C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004C184);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004C1A4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004C5A0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004C5C8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CB00);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CB70);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CB9C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CBC4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CBF8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CC7C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CDC0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004CE5C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D574);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D5C8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D5FC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D688);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D718);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D754);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D7D0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D80C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D844);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D894);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004D8E4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DC30);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DCA8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DD78);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DDAC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DE7C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DEF8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DF4C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004DFC0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004E10C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004E168);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004E388);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004E72C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004E8DC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EA98);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EB78);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EBAC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EBE4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EC24);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EC6C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004ECB0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004ECE0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004ED1C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004ED64);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004ED8C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EDB8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EDE8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EE10);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EE34);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EE60);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EEDC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004EFAC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F040);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F060);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F08C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F0C8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F110);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F154);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F178);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F19C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F1C0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F1E0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F200);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F230);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F26C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F2E8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F320);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F368);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F3B8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F3F0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F440);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F468);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F47C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F4CC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F51C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F678);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F718);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F73C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F760);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F784);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8004F7A4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050898);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800508D8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800508EC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050910);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005091C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050940);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050950);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050978);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800509D4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050A24);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050A4C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050A58);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050AB4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050C20);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050CD4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050D58);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050E10);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050EEC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050F00);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80050FEC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051038);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051070);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800511F0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051248);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051268);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800512F8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051304);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051348);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051390);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051530);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800515E4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051924);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051A90);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051D14);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80051FB4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052090);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800523A8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052428);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800524EC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800525D8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052688);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800527D0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800527D8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052888);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052898);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800528E0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052940);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052948);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052AC0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052B00);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052B18);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052B74);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052BAC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052BB4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052C24);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052C80);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052D5C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052D94);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052DC0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052E04);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052E10);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052E1C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052E28);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052EA8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052F80);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80052FB4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053190);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800531E0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005325C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800533DC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053500);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800535D0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800536A0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800536B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800536C8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800536EC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053794);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053888);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800538C8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053908);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053934);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053960);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053968);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053974);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053AD8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053B40);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053C70);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80053FD8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005447C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054484);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005448C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054494);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800544FC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054564);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800545EC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800545F8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054654);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054680);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054788);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054814);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800548D4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054944);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800549E0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054A88);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054B6C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054BC8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054CB4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054D1C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054D3C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054D78);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054D98);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054DF0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054E3C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054E60);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054EA0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054EF8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054F38);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054FA4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80054FE8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005502C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055074);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800550BC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055108);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055154);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005519C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800551E4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055274);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055330);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800553A0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055438);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055468);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055534);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005553C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055544);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800556C0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055B58);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055C68);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055C70);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055CDC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055D34);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055D54);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055DE0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80055F3C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056014);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056090);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056114);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056170);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800561D0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800561D8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056420);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800565B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800566B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800567B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056880);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800568B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056C0C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056D38);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056DB8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056DD8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056E5C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056E8C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056EA8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056EB0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80056EB8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005718C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057208);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057264);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005733C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800573D4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057448);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057474);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057518);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057544);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005756C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057594);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005764C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057674);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800576DC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057714);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800577B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800577E8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057890);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800578B4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800578C4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057934);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057998);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800579DC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057A40);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057A70);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057AF8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057D90);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80057F9C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80058068);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800580B4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005814C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800587DC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800592C4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059310);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059400);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059428);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059450);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005948C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800594C8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800595B0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059608);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059644);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059680);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800596AC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_800596E0);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059750);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059C98);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059D54);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059D78);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059DBC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059EEC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059F14);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059F54);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_80059FE4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005A00C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005A0FC);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005A1D4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005A3E4);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005A58C);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005AB44);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005AD48);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005AF00);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005AF30);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005AFA8);
INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/text", func_8005B05C);
