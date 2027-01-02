/*
 * menu.c: options, calibration and status screens.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "menu.h"

/* Level names and loading screen captions (text.c's table). */
const char D_800368FC[0x48] = "Bosc's throne room\0(Where little tyrants wear huge robotic bodies!)";
const char D_80036944[] = "ALIEN RUINS\0The sacred pond of Nnnnggumfigumph\0(pretty spooky too, don't you think+)";
const char D_8003699C[0x38] = "ALIEN RUINS\0(AN OLD FRIEND GUARDS THE FINAL SWITCH)";
const char D_800369D4[] = "ALIEN RUINS\0The lost temple of Nnnumgumffigumff\0(find the sewers!)";
const char D_80036A18[] = "BOSC'S FORTRESS\0The dark citadel of despair\0(home to the one true ruler of the universe!)";
const char D_80036A74[] = "THE SPIRE MAZE\0The final climb to Bosc's fortress!";
const char D_80036AA8[] = "THE SEWERS\0Unlock the secret passage to Oruanga Oruangai!";
const char D_80036AE4[] = "ALIENVILLE!\0How do I get past the snarf+";
const char D_80036B10[] = "DEPTHS OF URANUS\0Throw the switch for the final step!";
const char D_80036B48[] = "URANIAN CAVES\0The evil necromancer ant BOB";
const char D_80036B74[] = "URANIAN DUNES\0Duel with Sheik Raghhkk de Cassbah!";
const char D_80036BA8[] = "URANIAN SPACEPORT\0In search of the Escape Pod!";
const char D_80036BD8[] = "URANIAN SPACEPORT\0Where do I find a teleporter off this rock+";
const char D_80036C18[] = "URANIAN SPACEPORT\0Toast Aliens and Rescue Babes!";
const char D_80036C4C[] = "REST BOTH STICKS in CENTER";
const char D_80036C68[] = "MOVE BOTH STICKS TO MAXIMUM UP";
const char D_80036C88[] = "MOVE BOTH STICKS TO MAXIMUM DOWN";
const char D_80036CAC[] = "MOVE BOTH STICKS TO MAXIMUM RIGHT";
const char D_80036CD0[] = "MOVE BOTH STICKS TO MAXIMUM LEFT";
const char D_80036CF4[] = "CALIBRATE CONTROLLER";

const char D_80036D0C[] = "THEN RELEASE CONTROLS AND PRESS X";
const char D_80036D30[] = "# TO GO BACK";
const char D_80036D40[] = "QUIT GAME";
const char D_80036D4C[] = "RESUME GAME";
const char D_80036D58[] = "GAME OPTIONS";
const char D_80036D68[] = "SOUND OPTIONS";
const char D_80036D78[] = "RETURN TO HUB";
const char D_80036D88[] = "MAIN MENU";
const char D_80036D94[] = "ANALOG CONTROLLER";
const char D_80036DA8[] = "AUTOSAVE";
const char D_80036DB4[] = "HEALTH DISPLAY";
const char D_80036DC4[] = "VERBOSITY";
const char D_80036DD0[] = "DIALOG VOLUME";
const char D_80036DE0[] = "SOUND VOLUME";
const char D_80036DF0[] = "MUSIC VOLUME";

void func_800A27C4(s32 h)
{
    POLY_FT3 *ft;
    POLY_G4 *g;
    s32 i;
    s32 y0;
    s32 y1;
    s32 x;
    s32 c;

    ft = (POLY_FT3 *)D_800CDD98;
    setPolyFT3((POLY_FT3 *)D_800CDD98);
    D_800CDD98 += sizeof(POLY_FT3);
    SetSemiTrans(ft, 1);
    setXY3(ft, -10, -10, -10, -10, -10, -10);
    ft->tpage = GetTPage(0, 1, 0, 0);
    AddPrim(D_800CDCC4 + 0xC, ft);
    i = 0;
    x = 0xC;
    c = 0x5A;
    y0 = (0xF0 - h) / 2;
    y1 = y0 + h;
loop:
    do
    {
        g = (POLY_G4 *)D_800CDD98;
        setPolyG4((POLY_G4 *)D_800CDD98);
        D_800CDD98 += sizeof(POLY_G4);
        SetSemiTrans(g, 1);
        setRGB0(g, c, 0x1E, c);
        setRGB1(g, 0x1E, c, c);
        setRGB2(g, c, c, 0x1E);
        setRGB3(g, c, 0x1E, c);
        setXY4(g, x, y0, 0x1F4, y0, x, y1, 0x1F4, y1);
        AddPrim(D_800CDCC4 + 0xC, g);
        i++;
    } while (0);
    if (i < 1)
    {
        goto loop;
    }
    ft = (POLY_FT3 *)D_800CDD98;
    setPolyFT3((POLY_FT3 *)D_800CDD98);
    D_800CDD98 += sizeof(POLY_FT3);
    SetSemiTrans(ft, 1);
    setXY3(ft, -10, -10, -10, -10, -10, -10);
    ft->tpage = GetTPage(0, 0, 0, 0);
    AddPrim(D_800CDCC4 + 0xC, ft);
    i = 0;
    x = 0xC;
    c = 0x5A;
}
s32 D_800CDBD8;

void func_800A2A04(void)
{
    char buf[0x50];
    Outer *p;
    u16 f;
    s32 n;
    char *s;
    s32 y;

    p = D_800CDC9C;
    f = p->unk16E;
    n = (f & 0x3F) - 1;
    if (!(f & 0x680))
    {
        D_800CDBD8 = 0;
        func_80062D60(p, (p->unk16E & 0x40) ? D_800CD9B4 : D_800CD9BC, D_800CD9C4, 0);
        D_800CDC9C->unk164 = 0;
        D_800CDC9C->unk16E |= 0x200;
        return;
    }
    if (f & 0x200)
    {
        p->unk164 = 0;
        return;
    }
    s = func_800A2760(n);
    if (!(D_800CDC9C->unk16E & 0x40))
    {
        func_800A1528(D_800C4CE8[0], 1, 0x1400, 1, 1, 1);
        func_800A14BC(0xFF, 0xA0, 0x40);
        func_800A23B0(0x100, 0x84, (s32)s, 0);
        s += strlen(s) + 1;
        func_800A1528(D_800C4CE8[0], 1, 0x1000, 1, 1, 1);
        for (y = 0x9C; *s != 0; y += 0x10)
        {
            func_800A14BC(0xC8, 0xA0, 0x64);
            func_800A23B0(0x100, y, (s32)s, 0);
            s += strlen(s) + 1;
            func_800A1528(D_800C4CE8[0], 1, 0xE00, 1, 1, 1);
        }
        if (D_800CDBD8++ >= 0x97)
        {
            D_800CDC9C->unk16E = 0;
            D_800CDC9C->unk164 = 0;
            D_800CDC08[0] = D_800CDE80[0];
            return;
        }
    }
    else
    {
        D_800CDC9C->unk260 = -2;
    }
    D_800CDC9C->unk16E |= 0x80;
}
void func_800A2C3C(void)
{
    RECT r;
    s32 t;
    u8 *p;
    u8 *tex;
    s32 clut;
    s32 tpage;
    u8 c;
    POLY_GT3 *g;

    if (D_800CDC9C->unk142 == 0)
    {
        return;
    }
    t = func_8004D5C0(0x1E, 0xBE, 0xBE);
    SetRotMatrix((MATRIX *)D_801F4788);
    SetTransMatrix((MATRIX *)D_801F4788);
    g = (POLY_GT3 *)D_800CDD98;
    setPolyGT3((POLY_GT3 *)D_800CDD98);
    g->x0 = 0x200;
    g->y0 = 0x100;
    g->x1 = 0x200;
    g->y1 = 0x100;
    g->x2 = 0x200;
    g->y2 = 0x100;
    D_800CDD98 += sizeof(POLY_GT3);
    g->tpage = GetTPage(0, 1, 0, 0);
    addPrim(D_800CDCC4 + 0x1EF8, g);
    tex = func_8003ECC0(D_800CD9CC);
    p = D_800CDD98;
    r.x = 0;
    r.y = 0;
    r.w = 0xFF;
    r.h = 0xFF;
    D_800CDD98 += 0xC;
    SetTexWindow((DR_TWIN *)p, &r);
    addPrim(D_800CDCC4 + 0x1EF8, p);
    clut = GetClut(0x300, (*(u32 *)(tex + 8) >> 8) & 0xFFF);
    tpage = GetTPage(1, D_800CDC9C->unk13E, *(u16 *)(tex + 2) & 0x3C0, *(s32 *)(tex + 4) & 0x300);
    c = D_800BFD2B;
    func_80080924(clut, tpage, ((D_800CDC9C->unk170 << 4) >> D_800CDC9C->unk140) & 0x1F,
                  D_800CDC9C->unk136 | (D_800CDC9C->unk138 << 8) | (D_800CDC9C->unk13A << 16) |
                      ((D_800CDC9C->unk13C != 0 ? c | 2 : c) << 24));
    p = D_800CDD98;
    D_800CDD98 += 0xC;
    r.x = tex[7];
    r.y = tex[8];
    r.w = 0x20;
    r.h = 0x20;
    SetTexWindow((DR_TWIN *)p, &r);
    addPrim(D_800CDCC4 + 0x1EF8, p);
    func_8004D5C8(t);
}

void func_800A2F0C(void)
{
}

void func_800A2F14(void)
{
    POLY_FT3 *f;
    POLY_F4 *g;
    s32 k;

    SetPriority(&D_800CE610[D_800CDC18], 0, 1);
    SetPriority(&D_800CE628[D_800CDC18], 0, 0);
    addPrim(D_800CDCC4 + 0x1FFC, &D_800CE610[D_800CDC18]);
    addPrim(D_800CDCC4 + 4, &D_800CE628[D_800CDC18]);
    if (D_800CDC9C->unk174 != 0)
    {
        k = D_800CDC9C->unk174 * 4;
        if (k >= 0x100)
        {
            k = 0xFF;
        }
        f = (POLY_FT3 *)D_800CDD98;
        setPolyFT3((POLY_FT3 *)D_800CDD98);
        f->x0 = -5;
        f->y0 = -5;
        f->x1 = -5;
        f->y1 = -5;
        f->x2 = -5;
        f->y2 = -5;
        D_800CDD98 += sizeof(POLY_FT3);
        f->tpage = GetTPage(0, 1, 0, 0);
        addPrim(D_800CDCC4 + 4, f);
        g = (POLY_F4 *)D_800CDD98;
        setPolyF4((POLY_F4 *)D_800CDD98);
        g->x0 = SCREEN_LEFT;
        g->y0 = 0;
        g->x1 = SCREEN_RIGHT;
        g->y1 = 0;
        g->x2 = SCREEN_LEFT;
        g->y2 = 0xF0;
        g->x3 = SCREEN_RIGHT;
        g->y3 = 0xF0;
        D_800CDD98 += sizeof(POLY_F4);
        g->r0 = k;
        g->g0 = k;
        g->b0 = k;
        SetSemiTrans(g, 1);
        AddPrim(D_800CDCC4 + 4, g);
        f = (POLY_FT3 *)D_800CDD98;
        setPolyFT3((POLY_FT3 *)D_800CDD98);
        f->x0 = -5;
        f->y0 = -5;
        f->x1 = -5;
        f->y1 = -5;
        f->x2 = -5;
        f->y2 = -5;
        D_800CDD98 += sizeof(POLY_FT3);
        f->tpage = GetTPage(0, 2, 0, 0);
        addPrim(D_800CDCC4 + 4, f);
    }
    if (D_800CDC9C->unk14C != 0 && D_800CDC9C->unk15A == 0)
    {
        f = (POLY_FT3 *)D_800CDD98;
        setPolyFT3((POLY_FT3 *)D_800CDD98);
        f->x0 = -5;
        f->y0 = -5;
        f->x1 = -5;
        f->y1 = -5;
        f->x2 = -5;
        f->y2 = -5;
        D_800CDD98 += sizeof(POLY_FT3);
        f->tpage = GetTPage(0, 1, 0, 0);
        addPrim(D_800CDCC4 + 4, f);
        g = (POLY_F4 *)D_800CDD98;
        setPolyF4((POLY_F4 *)D_800CDD98);
        D_800CDD98 += sizeof(POLY_F4);
        g->r0 = D_800CDC9C->unk144;
        g->g0 = D_800CDC9C->unk146;
        g->b0 = D_800CDC9C->unk148;
        g->x0 = SCREEN_LEFT;
        g->y0 = 0;
        g->x1 = SCREEN_RIGHT;
        g->y1 = 0;
        g->x2 = SCREEN_LEFT;
        g->y2 = 0xF0;
        g->x3 = SCREEN_RIGHT;
        g->y3 = 0xF0;
        SetSemiTrans(g, 1);
        AddPrim(D_800CDCC4 + 4, g);
        f = (POLY_FT3 *)D_800CDD98;
        setPolyFT3((POLY_FT3 *)D_800CDD98);
        f->x0 = -5;
        f->y0 = -5;
        f->x1 = -5;
        f->y1 = -5;
        f->x2 = -5;
        f->y2 = -5;
        D_800CDD98 += sizeof(POLY_FT3);
        f->tpage = GetTPage(0, D_800CDC9C->unk14A, 0, 0);
        addPrim(D_800CDCC4 + 4, f);
    }
}
void func_800A3440(s32 r, s32 g, s32 b, u16 *c, s16 *d)
{
    POLY_G3 *p;
    s32 i;

    for (i = 0; i < 4; i++)
    {
        p = (POLY_G3 *)D_800CDD98;
        setPolyG3((POLY_G3 *)D_800CDD98);
        D_800CDD98 += sizeof(POLY_G3);
        setRGB0(p, r, g, b);
        setRGB1(p, r >> 2, g >> 2, b >> 2);
        setRGB2(p, r >> 2, g >> 2, b >> 2);
        if (!(i & 1))
        {
            p->x0 = c[0];
            p->y0 = c[1];
            p->x1 = c[0];
            p->y1 = c[1] + d[i];
            p->x2 = c[0] + d[(i + 1) % 4];
            p->y2 = c[1];
        }
        else
        {
            p->x0 = c[0];
            p->y0 = c[1];
            p->x1 = c[0] + d[i];
            p->y1 = c[1];
            p->x2 = c[0];
            p->y2 = c[1] + d[(i + 1) % 4];
        }
        addPrim(D_800CDCC4 + 4, p);
    }
}

s32 D_800CDDB4;

void func_800A3618(void)
{
    u16 pt[2];
    CalBox b1 = D_800CD9D4;
    CalBox b2;
    CalBox b3 = D_800CD9DC;
    s32 i;

    func_800A1528(D_800C4CE8[0], 1, 0x1400, 1, 1, 1);
    func_800A23B0(0x100, 0x40, (s32)D_80036CF4, 0);
    func_800A23B0(0x100, 0xA8, (s32)D_800C4F6C[D_800CDDB4 & 0xFF], 0);
    func_800A23B0(0x100, 0xB8, (s32)D_80036D0C, 0);
    func_800A1528(D_800C4CE8[0], 1, 0x1000, 1, 1, 1);
    func_800A23B0(0x100, 0xD0, (s32)D_80036D30, 0);
    if (D_801F4060[0][0] == D_801F4060[0][1] || !(D_800CDDB4 & 0x100))
    {
        D_801F4060[0][0] = -0x28;
        D_801F4060[0][2] = -0x28;
        D_801F4060[1][0] = -0x28;
        D_801F4060[1][2] = -0x28;
        D_801F4060[0][1] = 0x28;
        D_801F4060[0][3] = 0x28;
        D_801F4060[1][1] = 0x28;
        D_801F4060[1][3] = 0x28;
        D_800CDDB4 |= 0x100;
    }
    pt[0] = (D_800CDDF0 >> 1) + 0xA0;
    pt[1] = (-D_800CDDF8 >> 2) + 0x80;
    func_800A3440(0xC8, 0xC8, 0xC8, pt, b3.d);
    pt[0] = (D_800CDDF4 >> 1) + 0x160;
    pt[1] = (-D_800CDDFC >> 2) + 0x80;
    func_800A3440(0xC8, 0xC8, 0xC8, pt, b3.d);
    pt[1] = 0x80;
    for (i = 0; i < 2; i++)
    {
        b2.d[0] = -D_801F4060[i][2] >> 2;
        b2.d[1] = D_801F4060[i][1] >> 1;
        b2.d[2] = -D_801F4060[i][3] >> 2;
        b2.d[3] = D_801F4060[i][0] >> 1;
        pt[0] = 0xA0 + i * 0xC0;
        func_800A3440(0, 0xC8, 0, pt, b2.d);
        func_800A3440(0xC8, 0, 0, pt, b1.d);
    }
    switch ((D_800CDDB4 & 0xFF) - 1)
    {
        case 2:
            if (D_800CDDF8 < D_801F4060[0][2])
            {
                D_801F4060[0][2] = D_800CDDF8;
            }
            if (D_800CDDFC < D_801F4060[1][2])
            {
                D_801F4060[1][2] = D_800CDDFC;
            }
            break;
        case 1:
            if (D_800CDDF0 > D_801F4060[0][1])
            {
                D_801F4060[0][1] = D_800CDDF0;
            }
            if (D_800CDDF4 > D_801F4060[1][1])
            {
                D_801F4060[1][1] = D_800CDDF4;
            }
            break;
        case 3:
            if (D_800CDDF8 > D_801F4060[0][3])
            {
                D_801F4060[0][3] = D_800CDDF8;
            }
            if (D_800CDDFC > D_801F4060[1][3])
            {
                D_801F4060[1][3] = D_800CDDFC;
            }
            break;
        case 0:
            if (D_800CDDF0 < D_801F4060[0][0])
            {
                D_801F4060[0][0] = D_800CDDF0;
            }
            if (D_800CDDF4 < D_801F4060[1][0])
            {
                D_801F4060[1][0] = D_800CDDF4;
            }
            break;
    }
    if (func_80061190(0, 0x40) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        D_800CDDB4++;
        if (D_800C4F6C[D_800CDDB4 & 0xFF] == NULL)
        {
            D_800CDDB4 = 0;
            D_801F3948[0] = D_800CDDF0;
            D_801F3948[1] = D_800CDDF8;
            D_801F3948[2] = D_800CDDF4;
            D_801F3948[3] = D_800CDDFC;
            func_8009BC28((void *)LOWRAM(0x80010068), D_801F4060[0], 0x10);
            func_8009BC28((void *)LOWRAM(0x80010078), D_801F4060[1], 0x10);
            func_8009BC28((void *)LOWRAM(0x80010088), D_801F3948, 0x10);
            D_80010098 = D_800CDDF0;
            D_8001009C = D_800CDDF8;
            D_800100A0 = D_800CDDF4;
            D_800100A4 = D_800CDDFC;
        }
    }
    else if (func_80061190(0, 0x10) != 0)
    {
        func_80073464(func_8007798C(), 0, -2, -2);
        if ((D_800CDDB4 & 0xFF) < 5)
        {
            D_801F4060[0][(D_800CDDB4 & 0xFF) - 1] = D_801F4060[1][(D_800CDDB4 & 0xFF) - 1] =
                (D_800CDDB4 & 1) ? -0x28 : 0x28;
        }
        D_800CDDB4--;
        if ((D_800CDDB4 & 0xFF) > 0)
        {
            D_801F4060[0][(D_800CDDB4 & 0xFF) - 1] = D_801F4060[1][(D_800CDDB4 & 0xFF) - 1] =
                (D_800CDDB4 & 1) ? -0x28 : 0x28;
        }
        else
        {
            D_800CDDB4 = 0;
        }
    }
}

/* One line of a pause-menu page (0x1C bytes); a NULL name ends the page. */
typedef struct MenuItem
{
    char *name;
    s32 action;
    s32 type;
    s32 *value;
    s32 min;
    s32 max;
    char **names;
} MenuItem;

typedef struct
{
    MenuItem m0[1];
    u8 m1[8];
} T_D_800C51FC;

typedef struct MenuPage
{
    MenuItem *items;
    char *title;
} MenuPage;

typedef struct MenuNode
{
    u8 unk0[0x14];
    struct MenuNode *next;
    u8 unk18[0x78 - 0x18];
    s32 kind;
    u8 unk7C[0x80 - 0x7C];
    s32 time;
    u8 unk84[0x88 - 0x84];
    s32 done;
} MenuNode;

extern s32 func_80061190(s32 pad, s32 mask);
extern s32 func_800613E0(s32 pad);
extern void func_800736D4(s32 a);
extern void func_80074698(s32 a);
extern void func_800729E0(s32 i, s16 v);
extern void func_80079574(void);
extern void func_8009B2A8(void);
extern void func_80070F40(s32 a);
extern s32 func_8007798C();
extern s16 func_800729C8(s32 i);
extern s32 func_80070F84(void);
extern s16 D_800100AE;
extern s16 D_800100B6;
extern s16 D_80010018;
extern s16 D_8001001C;
extern s16 D_80010020;
extern s32 D_80010024;
extern s32 D_80010028[];
extern s32 D_800CD148;
extern s32 D_800CCFC8;
extern s32 D_800CDC4C;
extern MenuNode *D_800CDC6C;
extern s32 D_800CDF1C;
s32 D_800CD9E8;
s32 D_800CDA0C;
s32 D_800CDBDC;
s32 D_800CDD00;
s32 D_800CDD4C;
s32 D_800CDD50;
s32 D_800CDD54;
extern MenuItem D_800C5004[];
extern MenuItem D_800C503C[];
extern MenuItem D_800C4F94[];
extern MenuItem D_800C50E4[];
extern MenuItem D_800C51A8[];
extern T_D_800C51FC D_800C51FC;
extern MenuItem D_800C5058[];
extern char D_800CDA10[];
extern char D_800CDA18[];
extern char D_800CDA1C[];
extern char D_800CDA24[];
extern char D_800CDA28[];
extern char D_800CDA30[];
extern char D_800CDA34[];
extern char D_800CDA38[];

#define OW(T, off) (*(T *)((u8 *)D_800CDC9C + (off)))

/* Pause menu: open/close handling, navigation, option editing and drawing. */
void func_800A3CA8(void)
{
    char line[0x100];
    char val[0x40];
    MenuItem lives[3] = {
        {"CONTINUE", 6, 2, &OW(s32, 0x168), OW(s32, 0x168), OW(s32, 0x168)},
        {(char *)D_80036D40, 4, 0, NULL, 0, 0, NULL},
        {NULL, 0, 0, NULL, 0, 0, NULL},
    };
    MenuPage pages[6] = {
        {D_800C4F94, D_800CDA10}, {D_800C50E4, (char *)D_80036D68}, {lives, D_800CDA18},
        {D_800C51A8, D_800CDA1C}, {D_800C51FC.m0, "MEMORY CARD"},   {D_800C5058, (char *)D_80036D58},
    };
    MenuNode *n;
    MenuNode *m;
    MenuItem *items;
    char *s;
    s32 i;
    s32 wob;
    s32 old0;
    s32 old1;
    s32 old2;
    s32 oldD;

    n = NULL;
    if (D_800CDC9C->unk164 != 0 && (OW(s16, 0x16E) == 0 || (OW(s16, 0x16E) & 0x40)) && D_800CDF1C != 1)
    {
        func_800736D4(D_800CDC9C->unk164);
        func_80074698(D_800CDC9C->unk164);
    }
    else
    {
        func_800736D4(0);
        func_80074698(0);
    }
    if (D_800CDC4C >= 0 || D_800CCFC8 != 0 || D_800CCFCC != 0)
    {
        return;
    }
    if (OW(s16, 0x16E) != 0)
    {
        for (n = D_800CDC6C; n != NULL && n->kind != (OW(s16, 0x16E) & 0x3F) - 1; n = n->next)
        {
        }
    }
    if (D_800CDC9C->unk4E2 < 0)
    {
        if (OW(s32, 0x168) > 0)
        {
            if (D_800CDC9C->unk164 == 0)
            {
                D_800CDC9C->unk164 = 1;
                D_800CDF1C = 2;
                D_800CDBDC = 2;
                func_80056410();
                D_800CDA0C = 0;
            }
            goto show;
        }
        if (OW(s32, 0x168) == 0 && !(OW(s16, 0x16E) & 0x40))
        {
            OW(s16, 0x16E) = 0x40;
            OW(s32, 0x328) = 1;
            OW(s32, 0x474) = 1;
        }
    }
    if (OW(s16, 0x16E) != 0 &&
        ((OW(s16, 0x16E) & 0x40) || n == NULL || (n->done != 0 && D_800CDC9C->frame - n->time >= 2)))
    {
        D_800CDC9C->unk164 = 1;
    }
    else if (OW(s32, 0x328) == 0 && D_800CDDB4 == 0)
    {
        if (func_80061190(0, 0x800) != 0 || (func_800613E0(0) == 0 && D_800CDC9C->unk164 == 0))
        {
            D_800CDC9C->unk164 = D_800CDC9C->unk164 == 0;
            func_80056410();
            D_800CDF1C = 0;
            D_800CDBDC = 0;
        }
    }
show:
    if (D_800CDC9C->unk164 == 0)
    {
        return;
    }
    if ((OW(s16, 0x16E) != 0 && n != NULL && n->done != 0) || (OW(s16, 0x16E) != 0 && n == NULL) ||
        (OW(s16, 0x16E) & 0x40))
    {
        func_800A2A04();
        return;
    }
    if (D_800100AE == 0)
    {
        for (m = D_800CDC6C; m != NULL; m = m->next)
        {
            if (m->kind == 0x11 || m->kind == 0x15)
            {
                break;
            }
        }
        if (D_800100B6 != 0 && m == NULL && !(*(s32 *)((u8 *)D_800CDC9C->unk54 + 0xC8) & 0x2000))
        {
            func_8009BC28(D_800C5004, D_800C503C, 0x1C);
        }
        else
        {
            D_800C5004[0].name = NULL;
        }
    }
    items = pages[D_800CDF1C].items;
    old0 = D_800CDD4C = func_800729C8(0);
    old1 = D_800CDD50 = func_800729C8(1);
    old2 = D_800CDD54 = func_800729C8(2);
    oldD = D_800CDD00 = func_80070F84();
    func_800A27C4(0xD0);
    if (D_800CDDB4 != 0)
    {
        func_800A3618();
        return;
    }
    i = 0;
    while (items[i].name != NULL)
    {
        i++;
    }
    if (func_80061190(0, 0x10) != 0 && D_800CDF1C != D_800CDBDC)
    {
        D_800CDF1C = D_800CDBDC;
        func_80073464(func_8007798C(), 0, -2, -2);
    }
    if (func_80061190(0, 0x1000) != 0)
    {
        D_800CDA0C--;
        func_80073464(func_8007798C(), 1, -2, -2);
    }
    if (func_80061190(0, 0x4000) != 0)
    {
        D_800CDA0C++;
        func_80073464(func_8007798C(), 1, -2, -2);
    }
    if (items[D_800CDA0C].value != NULL)
    {
        if (D_800CD9E8 > 0)
        {
            D_800CD9E8--;
        }
        switch (items[D_800CDA0C].type)
        {
            case 1:
                if (func_80061190(0, 0x8000) != 0)
                {
                    *items[D_800CDA0C].value = 0;
                    func_80073464(func_8007798C(), 2, -2, -2);
                }
                if (func_80061190(0, 0x2000) != 0)
                {
                    *items[D_800CDA0C].value = 1;
                    func_80073464(func_8007798C(), 2, -2, -2);
                }
                break;
            case 2:
                if (D_800CDE80[0] & 0x8000)
                {
                    if (func_80061190(0, 0x8000) != 0)
                    {
                        D_800CD9E8 = 10;
                    }
                    if (D_800CD9E8 == 0 || D_800CD9E8 == 10)
                    {
                        (*items[D_800CDA0C].value)--;
                        if (*items[D_800CDA0C].value < items[D_800CDA0C].min)
                        {
                            *items[D_800CDA0C].value = items[D_800CDA0C].min;
                        }
                        else
                        {
                            func_80073464(func_8007798C(), 2, -2, -2);
                        }
                    }
                }
                if (D_800CDE80[0] & 0x2000)
                {
                    if (func_80061190(0, 0x2000) != 0)
                    {
                        D_800CD9E8 = 10;
                    }
                    if (D_800CD9E8 == 0 || D_800CD9E8 == 10)
                    {
                        (*items[D_800CDA0C].value)++;
                        if (*items[D_800CDA0C].value > items[D_800CDA0C].max)
                        {
                            *items[D_800CDA0C].value = items[D_800CDA0C].max;
                        }
                        else
                        {
                            func_80073464(func_8007798C(), 2, -2, -2);
                        }
                    }
                }
                break;
            case 3:
                if (D_800CDE80[0] & 0x8000)
                {
                    if (func_80061190(0, 0x8000) != 0)
                    {
                        D_800CD9E8 = 10;
                    }
                    if (D_800CD9E8 == 0 || D_800CD9E8 == 10)
                    {
                        (*items[D_800CDA0C].value)--;
                        if (*items[D_800CDA0C].value < 0)
                        {
                            *items[D_800CDA0C].value = 0;
                        }
                        else
                        {
                            func_80073464(func_8007798C(), 2, -2, -2);
                        }
                    }
                }
                if (D_800CDE80[0] & 0x2000)
                {
                    if (func_80061190(0, 0x2000) != 0)
                    {
                        D_800CD9E8 = 10;
                    }
                    if (D_800CD9E8 == 0 || D_800CD9E8 == 10)
                    {
                        (*items[D_800CDA0C].value)++;
                        if (items[D_800CDA0C].names[*items[D_800CDA0C].value] == NULL)
                        {
                            (*items[D_800CDA0C].value)--;
                        }
                        else
                        {
                            func_80073464(func_8007798C(), 2, -2, -2);
                        }
                    }
                }
                break;
        }
    }
    if (D_800CDA0C >= i)
    {
        D_800CDA0C -= i;
    }
    if (D_800CDA0C < 0)
    {
        D_800CDA0C += i;
    }
    if (func_80061190(0, 0x40) != 0)
    {
        switch (items[D_800CDA0C].action)
        {
            case 1:
                D_800CDC9C->unk164 = 0;
                break;
            case 2:
                D_800CDF1C = 1;
                D_800CDA0C = 0;
                func_80073464(func_8007798C(), 0, -2, -2);
                break;
            case 3:
                D_800CDC9C->unk260 = 0x91;
                func_80073464(func_8007798C(), 0, -2, -2);
                func_800736D4(0);
                func_80074698(0);
                break;
            case 4:
                D_800CDF1C = 3;
                D_800CDA0C = 0;
                func_80073464(func_8007798C(), 0, -2, -2);
                break;
            case 5:
                D_800CDF1C = 0;
                D_800CDA0C = 0;
                func_80073464(func_8007798C(), 0, -2, -2);
                *(s32 *)&D_80010018 = D_800CDD50;
                *(s32 *)&D_8001001C = D_800CDD4C;
                *(s32 *)&D_80010020 = D_800CDD54;
                D_80010024 = D_800CD148;
                D_80010028[0] = D_800CDD00;
                break;
            case 6:
                D_800CDC9C->unk4E2 = 5;
                D_800CDC9C->unk164 = 0;
                OW(s32, 0x168)--;
                func_80073464(func_8007798C(), 0, -2, -2);
                break;
            case 7:
                D_800CDC9C->unk260 = *items[D_800CDA0C].value;
                D_800CDC9C->unk164 = 0;
                func_80073464(func_8007798C(), 0, -2, -2);
                func_800736D4(0);
                func_80074698(0);
                break;
            case 8:
                D_800CDC9C->unk4E2 = -1;
                OW(s32, 0x168) = 0;
                OW(s32, 0x328) = 1;
                OW(s32, 0x474) = 1;
                func_80073464(func_8007798C(), 0, -2, -2);
                break;
            case 9:
            case 12:
                D_800CDA0C = 0;
                D_800CDF1C = D_800CDBDC;
                func_80073464(func_8007798C(), 0, -2, -2);
                break;
            case 11:
                D_800CDDB4 = 1;
                D_801F4060[0][0] = D_801F4060[0][1];
                break;
            case 14:
                D_800CDF1C = 5;
                D_800CDA0C = 0;
                func_80073464(func_8007798C(), 0, -2, -2);
                break;
        }
    }
    items = pages[D_800CDF1C].items;
    func_800A1528(D_800C4CE8[0], 1, 0x1400, 1, 1, 1);
    func_800A14BC(0xFF, 0x32, 0x32);
    func_800A23B0(0x100, 0x20, (s32)pages[D_800CDF1C].title, 0);
    for (i = 0; items[i].name != NULL; i++)
    {
        s = D_800CDA18;
        if (items[i].value != NULL)
        {
            switch (items[i].type)
            {
                case 1:
                    s = *items[i].value != 0 ? D_800CDA24 : D_800CDA28;
                    break;
                case 2:
                    sprintf(val, D_800CDA30, *items[i].value);
                    s = val;
                    break;
                case 3:
                    sprintf(val, D_800CDA34, items[i].names[*items[i].value]);
                    s = val;
                    break;
            }
        }
        sprintf(line, D_800CDA38, items[i].name, s);
        if (D_800CDA0C != i)
        {
            func_800A1528(D_800C4CE8[0], 1, 0x1000, 1, 1, 1);
            func_800A23B0(0x100, i * 0x10 + 0x48, (s32)line, 0);
        }
        else
        {
            func_800A1528(D_800C4CE8[0], 1, 0x1400, 1, 1, 1);
            wob = D_800CDC9C->frame & 7;
            func_800A23B0(0x100, i * 0x10 + 0x46, (s32)line, wob < 4 ? wob - 2 : 6 - wob);
        }
    }
    func_800A1528(D_800C4CE8[0], 1, 0x1000, 1, 1, 1);
    func_800A14BC(0x50, 0xFF, 0xFF);
    sprintf(line, "BABES SAVED x %d", OW(s16, 0x15C));
    func_800A23B0(0x80, 0xAA, (s32)line, 0);
    sprintf(line, "BABES REMAINING x %d", OW(s16, 0x15E));
    func_800A23B0(0x80, 0xBA, (s32)line, 0);
    sprintf(line, "ENEMIES KILLED x %d", OW(s16, 0x160));
    func_800A23B0(0x180, 0xAA, (s32)line, 0);
    sprintf(line, "ENEMIES REMAINING x %d", OW(s16, 0x162));
    func_800A23B0(0x180, 0xBA, (s32)line, 0);
    if (D_800CDC9C->unk4E2 >= 0)
    {
        sprintf(line, "LIVES REMAINING x %d", D_800CDC9C->unk4E2);
        func_800A23B0(0x100, 0xCA, (s32)line, 0);
    }
    if (old0 != D_800CDD4C)
    {
        *(s32 *)&D_8001001C = D_800CDD4C;
        func_800729E0(0, D_800CDD4C);
        func_80079574();
    }
    if (old1 != D_800CDD50)
    {
        *(s32 *)&D_80010018 = D_800CDD50;
        func_800729E0(1, D_800CDD50);
    }
    if (old2 != D_800CDD54)
    {
        *(s32 *)&D_80010020 = D_800CDD54;
        func_800729E0(2, D_800CDD54);
        func_8009B2A8();
    }
    if (oldD != D_800CDD00)
    {
        D_80010028[0] = D_800CDD00;
        func_80070F40(D_800CDD00);
        if (oldD != D_800CDD00)
        {
            D_800CDD00 = oldD;
        }
    }
    D_80010024 = D_800CD148;
    if (OW(s16, 0x164) == 0)
    {
        D_800CDE80[0] = 0;
    }
}

#define W(T, off) (*(T *)((u8 *)D_800CDC9C + (off)))

void func_800A4F2C(void)
{
    if ((D_800100B8 & 0x8000) || D_800CCFC4 != 0)
    {
        W(s16, 0x14E) = W(s16, 0x14E) == 0;
    }
    if (W(s16, 0x15A) != 0)
    {
        W(s16, 0x14C) = 1;
    }
    else if (*(s32 *)(W(u8 *, 0x54) + 0x27C) < *(s32 *)(W(u8 *, 0x58) + 0x1F8))
    {
        if (W(s16, 0x14E) == 0 && D_800CCFC4 == 0)
        {
            func_80073464(0x78666D61, 0x24, -2, -2);
            func_80073464(0x78666D61, 0x2A, 0x32, -2);
        }
        W(s16, 0x14E) = 1;
        W(s16, 0x14C) = 1;
    }
    else
    {
        if (W(s16, 0x14E) != 0 && D_800CCFC4 == 0)
        {
            func_80075468(0x78666D61, 0x24);
            func_80073464(0x78666D61, 0x2A, 0x32, -2);
        }
        W(s16, 0x14E) = 0;
        W(s16, 0x14C) = 0;
    }
    if ((D_800100B8 & 0x8000) || D_800CCFC4 != 0)
    {
        W(s16, 0x14E) = W(s16, 0x14E) == 0;
    }
    func_800A2C3C();
    func_800A2F14();
    func_800A2F0C();
    if (D_800CDDEC != 1)
    {
        func_800A3CA8();
    }
    if (W(s32, 0x60) >= 0x15 && W(s16, 0x164) == 0 && D_800CCFCC == 0)
    {
        W(s32, 0x170) = W(s32, 0x170) + 1;
    }
}

#undef W

s32 func_800A515C(void)
{
    char buf[0x100];
    char *src;
    char *dst;
    s32 i;
    s32 t;

    func_800A1528(D_800C4CE8[0], 1, 0x1000, 1, 1, 1);
    t = ARG(2) / 32;
    func_800A14BC(t, t, t);
    dst = buf;
    i = 3;
    if (i < D_800CDEFC)
    {
        src = (char *)SCRATCHPAD_ADDR(0x60);
        do
        {
            strcpy(dst, src);
            dst += strlen(src);
            src += 0x1C;
            i++;
        } while (i < D_800CDEFC);
    }
    func_800A23B0(ARG(0), ARG(1), (s32)buf, 0);
    func_800A14BC(0x80, 0x80, 0x80);
    return 2;
}

void func_800A5258(void)
{
    s32 a;
    s32 b;
    s32 c;
    s32 n;
    u8 *p;
    s32 t;

    func_80052A40();
    func_8003EB94();
    func_80071F8C();
    func_8003AC8C(*(void **)((u8 *)D_800CDC9C + 0x54), 0, D_801F4788);
    if (*(s32 *)((u8 *)D_800CDC9C + 0x60) >= 0x14 && *(s32 *)((u8 *)D_800CDC9C + 0x260) == -1)
    {
        func_800A4F2C();
    }
    func_8003F114(D_801F4788, *(s32 *)((u8 *)D_800CDC9C + 0x44));
    func_80084794(D_801F4788);
    func_8008552C();
    func_80088B58(D_801F4788);
    a = (*(s16 *)((u8 *)D_800CDC9C + 0x3C) << 20) >> 20;
    func_80066E14(D_800D4178 + (D_800CDC18 << 13), D_800CDC18, (*(u16 *)((u8 *)D_800CDC9C + 0x3E) << 16) >> 18,
                  0x48 - a / 4);
    n = D_800CDC18;
    p = D_800D4178 + (n << 13);
    b = (*(s16 *)((u8 *)D_800CDC9C + 0x3C) << 20) >> 20;
    c = *(s32 *)((u8 *)D_800CDC9C + 0x18) >> 7;
    if (b < 0)
    {
        b += 3;
    }
    t = (b >> 2) - 0x40;
    func_8006B7A0(D_801F4788, p, n, c - t);
    func_8003C608();
}

void func_800A53C0(void)
{
}

void func_800A53C8(void)
{
}

s32 func_800A53D0(void)
{
    char buf[256];
    s32 v;

    func_800A1528(D_800C4CE8[0], 1, 0x1000, 1, 1, 1);
    v = *(s32 *)SCRATCHPAD_ADDR(0x40);
    func_800A14BC(v * 255 / 100, v * 160 / 100, v * 64 / 100);
    sprintf(buf, "BABES SAVED x %d", *(s32 *)SCRATCHPAD_ADDR(0x8));
    func_800A23B0(0x100, 0x50, (s32)buf, 0);
    sprintf(buf, "BABES REMAINING x %d", *(s32 *)SCRATCHPAD_ADDR(0x24));
    func_800A23B0(0x100, 0x60, (s32)buf, 0);
    return 2;
}

s32 func_800A54D0(void)
{
    func_80056410();
    if (ARGS[0].type == 2)
    {
        *(u16 *)ARGS[0].ptr = D_800CDC9C->unk15C;
    }
    else
    {
        *(s32 *)ARGS[0].ptr = D_800CDC9C->unk15C;
    }
    if (ARGS[1].type == 2)
    {
        *(u16 *)ARGS[1].ptr = D_800CDC9C->unk15E;
    }
    else
    {
        *(s32 *)ARGS[1].ptr = D_800CDC9C->unk15E;
    }
    return 2;
}

void func_800A5588(Flags *f)
{
    s32 i;
    s32 idx;
    s32 bit;

    if (f != 0 && f->unk50 != 0)
    {
        if (f->unk78 < 0x20 && D_801F4230[f->unk78].unk2 != 0)
        {
            for (i = 0; i < 0x10; i++)
            {
                for (bit = 0, idx = i << 5; bit < 0x20; bit++)
                {
                    if (D_801F5D88[D_801F4230[f->unk78].unk4 + i] & (1 << bit))
                    {
                        f->unk50[idx] = 1;
                    }
                    else
                    {
                        f->unk50[idx] = 0;
                    }
                    idx++;
                }
            }
        }
    }
}

void func_800A567C(Image *img)
{
    s32 i;
    u16 size;

    if (img != 0 && img->unk54 != 0)
    {
        if (img->unk78 < 0x20)
        {
            size = D_801F8630[img->unk78].unk2;
            if (size != 0)
            {
                if ((img->unk20->unk0 * img->unk20->unk8 + 7) / 8 == size)
                {
                    for (i = 0; i < (img->unk20->unk0 * img->unk20->unk8 + 7) / 8; i++)
                    {
                        img->unk54[i] = D_801F8210[D_801F8630[img->unk78].unk0 + i];
                    }
                }
            }
        }
    }
}

s32 D_800CDA40;
s32 D_800CDA44;
s32 D_800CDA48;
extern s32 D_801F4A80[];

void func_800A5778(SaveSrc *o)
{
    s32 i;
    s32 bit;
    SaveNode *n;
    s32 m;
    s32 v;
    s32 *p;

    if (o == 0 || o->unk3C == 0 || o->unk3C->count == 0 || o->unk78 >= 0x20)
    {
        return;
    }
    if (D_801F4230[o->unk78].unk2 == 0)
    {
        D_801F4230[o->unk78].unk0 = D_800CDA40;
        D_801F4230[o->unk78].unk2 = o->unk3C->count;
        D_801F4230[o->unk78].unk4 = D_800CDA44;
        for (i = 0; i < (o->unk3C->count + 31) / 32; i++)
        {
            D_801F4A80[D_800CDA40 + i] = 0;
        }
        D_800CDA40 += (o->unk3C->count + 31) / 32;
        D_800CDA44 += 0x10;
    }
    for (i = 0; i < 0x10; i++)
    {
        D_801F5D88[D_801F4230[o->unk78].unk4 + i] = 0;
        for (bit = 0; bit < 0x20; bit++)
        {
            if (o->unk50[(i << 5) + bit])
            {
                D_801F5D88[D_801F4230[o->unk78].unk4 + i] |= 1 << bit;
            }
        }
    }
    if (D_801F8630[o->unk78].unk2 == 0)
    {
        D_801F8630[o->unk78].unk0 = D_800CDA48;
        D_801F8630[o->unk78].unk2 = (o->unk20->unk0 * o->unk20->unk8 + 7) / 8;
        func_8009B3A0();
        D_800CDA48 += D_801F8630[o->unk78].unk2;
    }
    if ((o->unk20->unk0 * o->unk20->unk8 + 7) / 8 == D_801F8630[o->unk78].unk2)
    {
        for (i = 0; i < (o->unk20->unk0 * o->unk20->unk8 + 7) / 8; i++)
        {
            D_801F8210[D_801F8630[o->unk78].unk0 + i] = o->unk54[i];
        }
    }
    func_80056410();
    n = o->unk3C->head;
    for (i = 0; i < o->unk3C->count; i++)
    {
        p = &D_801F4A80[D_801F4230[o->unk78].unk0 + i / 32];
        m = 1 << (i & 0x1F);
        v = *p & ~m;
        if (n->unk14 == 0x7FFFFFFF)
        {
            v |= m;
        }
        *p = v;
        n = n->next;
    }
}
extern SaveRec D_801F6148[];
extern s16 D_800CD430;
extern s16 D_800CD432;
extern s16 D_800CD434;
extern s16 D_800CD436;
extern s16 D_800CD51A;
extern s32 D_800CD404;
extern s32 D_80010028[];
extern s16 D_80010018;
extern s16 D_8001001C;
extern s16 D_80010020;
extern s32 D_800CDDE8;
extern s32 D_801F4A80[];
void *func_8009BDC0(s32 size, s32 n);
s16 func_800729C8(s32 i);
s32 func_80070F84(void);
s16 func_8009DB70(s32 a);
void func_8009E2A0(s16 a0, void *a1, s32 a2);
void func_8009DBC8(s32 a, s32 b, s32 c);
void func_8009BD9C(void *a);
void func_800A5778(SaveSrc *o);

void func_800A5BB4(void)
{
    s32 n;
    s32 i;
    s32 size;
    Header *h;
    SaveObj *o;
    SaveSrc *src;
    SaveRec *r;

    n = 0;
    if (D_800CDC9C->unk4E2 < 0)
    {
        return;
    }
    for (i = 0; i < 0xDC; i++)
    {
        if (D_801F6148[i].unk0.a != 0)
        {
            n++;
        }
    }
    size = n * 16 + 0xD2C;
    if (size >= 0x1CE9)
    {
        return;
    }
    h = func_8009BDC0(size, 1);
    o = h->unkD2C;
    h->magic = 0x9276FEED;
    h->version = 8;
    h->size = 0xD2C;
    h->unkC40 = n;
    for (i = 0; i < 0xDC; i++)
    {
        if (D_801F6148[i].unk0.a != 0)
        {
            r = &D_801F6148[i];
            o->unk0 = r->unk0;
            o->unk8 = r->unk8;
            o->unkC = r->unkC;
            o->unkA = r->unkA;
            o++;
        }
    }
    src = D_800CDC9C->unk488;
    if (D_800CDDE8 < src->unk78)
    {
        D_800CDDE8 = src->unk78;
    }
    h->unkC = D_800CDDE8;
    h->unk10 = src->unk78;
    for (i = 0; i < 0x40; i++)
    {
        h->unk14[i] = D_800CDC9C->unk430[i];
    }
    func_800A5778(D_800CDC9C->unk488);
    h->unkC1C = D_800CDA40;
    for (i = 0; i < D_800CDA40; i++)
    {
        h->unk114[i] = D_801F4A80[i];
    }
    for (i = 0; i < 0x20; i++)
    {
        h->unk54[i].unk0 = D_801F4230[i].unk0;
        h->unk54[i].unk2 = D_801F4230[i].unk2;
        h->unk54[i].unk4 = D_801F4230[i].unk4;
    }
    for (i = 0; i < 0xF0; i++)
    {
        h->unk414[i] = D_801F5D88[i];
    }
    h->unkC20 = D_800CDA44;
    for (i = 0; i < 0x3C8; i++)
    {
        h->unk7D4[i] = D_801F8210[i];
    }
    for (i = 0; i < 0x20; i++)
    {
        h->unkB9C[i] = D_801F8630[i];
    }
    h->unkC24 = D_800CDA48;
    h->unkC28.vx = D_800CDC9C->unk54->unk1F4 + D_800CDC9C->unk488->unk68;
    h->unkC28.vy = D_800CDC9C->unk54->unk1F8 + D_800CDC9C->unk488->unk6C;
    h->unkC28.vz = D_800CDC9C->unk54->unk1FC + D_800CDC9C->unk488->unk70;
    h->unkC38 = D_800CDC9C->unk54->unk23C;
    *(s32 *)&D_8001001C = func_800729C8(0);
    *(s32 *)&D_80010018 = func_800729C8(1);
    *(s32 *)&D_80010020 = func_800729C8(2);
    D_80010028[0] = func_80070F84();
    if (D_800CDC9C->unk54->unk60 != 0)
    {
        h->unkC50 |= 1;
    }
    if (D_800CDC9C->unk54->unk364 != 0)
    {
        h->unkC50 |= 2;
    }
    if (D_800CDC9C->unk480 == 1)
    {
        h->unkC50 |= 4;
    }
    if (D_800100B0 != 0)
    {
        h->unkC50 |= 8;
    }
    if (D_800CD51A != 0)
    {
        h->unkC50 |= 0x10;
    }
    if (D_800CCFC4 != 0)
    {
        h->unkC50 |= 0x20;
    }
    h->unkC5C = D_800CD436;
    h->unkC58 = D_800CD432;
    h->unkC54 = D_800CD434;
    h->unkC48 = D_800CDC9C->unk54->unk3E4;
    h->unkC4C = D_800CD430;
    h->unkC60 = D_800CDC9C->unk4E2;
    h->unkC64 = D_800CDC9C->unk168;
    h->unkC68 = D_800CD404;
    func_8009BC28(h->unkC6C, (void *)LOWRAM(0x80010000), 0xC0);
    func_8009E2A0(func_8009DB70(src->unk78), h, size);
    func_8009DBC8(1, 1, 0);
    func_8009BD9C(h);
}

void *func_800A6110(void)
{
    s32 *hdr = (s32 *)LOWRAM(0x80010100);

    if (D_80010060 == 0)
    {
        return 0;
    }
    if (*hdr != 0x9276FEED)
    {
        return 0;
    }
    if (D_80010104 != 8)
    {
        return 0;
    }
    return D_80010108 == 0xD2C ? hdr : 0;
}

s32 D_800CDEC8;
s32 D_800CDDE8;
s32 D_800CDA40;
s32 D_800CDA44;
s32 D_800CDA48;
extern s32 D_80010064;
extern u8 D_800C4BB4[];
extern VECTOR D_801F9B08;
extern SVECTOR D_800CDC70;
extern s32 D_80010024;
extern s32 D_800CD148;

void func_800A617C(void)
{
    s32 keep;
    Header *h;
    s32 i;
    SaveObj *o;

    keep = D_800100B8;
    D_800CDEC8 = 0;
    h = func_800A6110();
    if (h == NULL)
    {
        return;
    }
    if (D_80010064 != -1)
    {
        D_800CDC9C->unk260 = D_800C4BB4[D_80010064 * 17];
    }
    else
    {
        D_800CDC9C->unk260 = h->unkC;
    }
    D_800CDDE8 = h->unkC;
    for (i = 0; i < 0x40; i++)
    {
        D_800CDC9C->unk430[i] = h->unk14[i];
    }
    D_800CDA40 = h->unkC1C;
    for (i = 0; i < h->unkC1C; i++)
    {
        D_801F4A80[i] = h->unk114[i];
    }
    for (i = 0; i < 0x20; i++)
    {
        D_801F4230[i].unk0 = h->unk54[i].unk0;
        D_801F4230[i].unk2 = h->unk54[i].unk2;
        D_801F4230[i].unk4 = h->unk54[i].unk4;
    }
    for (i = 0; i < 0xF0; i++)
    {
        D_801F5D88[i] = h->unk414[i];
    }
    D_800CDA44 = h->unkC20;
    for (i = 0; i < 0x3C8; i++)
    {
        D_801F8210[i] = h->unk7D4[i];
    }
    D_800CDA48 = h->unkC24;
    for (i = 0; i < 0x20; i++)
    {
        D_801F8630[i] = h->unkB9C[i];
    }
    D_801F9B08 = h->unkC28;
    D_800CDC70 = h->unkC38;
    o = h->unkD2C;
    for (i = 0; i < h->unkC40; i++, o++)
    {
        func_800626B0(o, o->unkA, o->unk8, o->unkC);
    }
    D_800CDEC8 = 3;
    if (D_800CDC9C->unk260 != h->unk10)
    {
        D_800CDEC8 = 1;
    }
    else
    {
        D_800CD436 = h->unkC5C;
        D_800CD432 = h->unkC58;
        D_800CD434 = h->unkC54;
        D_800CDC9C->unk54->unk3E4 = h->unkC48;
        D_800CD430 = h->unkC4C;
        D_800CD51A = (h->unkC50 >> 4) & 1;
        if (h->unkC50 & 2)
        {
            func_8008B6E4(0x18, 0, 4);
        }
        if (h->unkC50 & 0x20)
        {
            D_800CCFC4 = 1;
        }
    }
    D_800CD404 = h->unkC68;
    D_800CDC9C->unk4E2 = h->unkC60;
    D_800CDC9C->unk168 = h->unkC64;
    func_8009BC28((void *)LOWRAM(0x80010000), h->unkC6C, 0xC0);
    func_800A65EC();
    func_800729E0(0, D_8001001C);
    func_800729E0(1, D_80010018);
    func_800729E0(2, D_80010020);
    func_80070F40(D_80010028[0]);
    D_800100B8 = keep;
    D_800CD148 = D_80010024;
}

void func_800A656C(void)
{
    Header *h = func_800A6110();

    if (h != 0)
    {
        if (h->unkC50 & 8)
        {
            D_800100B0 = 1;
        }
        if (h->unkC50 & 4)
        {
            D_800CDC9C->unk480 = 1;
        }
    }
}

s32 func_800A65D8(void)
{
    D_800CCFCC = 1;
    return 2;
}

void func_800A65EC(void)
{
    U16x3 a;
    U16x3 b;
    u8 map[8];
    s16 i;
    u8 j;
    u8 v;
    u16 w;

    a = D_800CDA4C;
    b = D_800CDA54;
    func_8009BC28(map, (void *)LOWRAM(0x80010030), 8);
    v = map[0];
    map[0] = map[3];
    map[3] = v;
    for (i = 0; i < 0x100; i++)
    {
        v = 0;
        for (j = 0; j < 8; j++)
        {
            if ((i >> j) & 1)
            {
                v |= D_800C5218[map[j]];
            }
        }
        D_801F6F08[i] = v;
    }
    for (i = 0; i < 7; i++)
    {
        w = 0;
        for (j = 0; j < 3; j++)
        {
            if ((i >> j) & 1)
            {
                if (BOOT_PARAMS->unkB2 == 0)
                {
                    w |= a.v[j];
                }
                else if (BOOT_PARAMS->unkB2 == 1)
                {
                    w |= b.v[j];
                }
            }
        }
        D_801F4220[i] = w;
    }
}

/* Initialised data (.data) of this file. */
extern char X_8001002C[];
extern const char D_80036C4C[];
extern const char D_80036C68[];
extern const char D_80036C88[];
extern const char D_80036CAC[];
extern const char D_80036CD0[];
extern char X_800CD148[];
extern char X_800CD404[];
extern char X_800CD9EC[];
extern char X_800CD9F4[];
extern char X_800CD9FC[];
extern char X_800CDA04[];
extern char X_800CDA08[];
extern char X_800CDD00[];
extern char X_800CDD4C[];
extern char X_800CDD50[];
extern char X_800CDD54[];

char *D_800C4F6C[7] = {0, D_80036CD0, D_80036CAC, D_80036C88, D_80036C68, D_80036C4C, 0};
char *D_800C4F88[3] = {X_800CD9F4, X_800CD9EC, 0};
#ifdef PLATFORM_PC
/* The pause page D_800C4F94 has no terminator of its own: it runs on into
 * D_800C5004 (an optional RETURN TO HUB item, then zeros), as the PS1 .data
 * does. MSVC would place the two apart; grouped sections .data$mn1..2 are
 * merged in name order, so they stay one block. */
#pragma data_seg(".data$mn1")
#endif
MenuItem D_800C4F94[4] = {
    {(char *)D_80036D68, 2, 0, NULL, 0, 0, NULL},
    {(char *)D_80036D58, 14, 0, NULL, 0, 0, NULL},
    {(char *)D_80036D4C, 1, 0, NULL, 0, 0, NULL},
    {(char *)D_80036D40, 4, 0, NULL, 0, 0, NULL},
};
#ifdef PLATFORM_PC
#pragma data_seg(".data$mn2")
#endif
MenuItem D_800C5004[2] = {0};
#ifdef PLATFORM_PC
#pragma data_seg()
#endif
MenuItem D_800C503C[1] = {{(char *)D_80036D78, 3, 0, NULL, 0, 0, NULL}};
MenuItem D_800C5058[5] = {
    {(char *)D_80036DB4, 0, 1, (s32 *)X_800CD404, 0, 0, NULL},
    {(char *)D_80036DA8, 0, 1, (s32 *)X_8001002C, 0, 0, NULL},
    {(char *)D_80036D94, 11, 0, NULL, 0, 0, NULL},
    {(char *)D_80036D88, 12, 0, NULL, 0, 0, NULL},
    {NULL, 0, 0, NULL, 0, 0, NULL},
};
MenuItem D_800C50E4[7] = {
    {(char *)D_80036DF0, 0, 2, (s32 *)X_800CDD50, 0, 0x7F, NULL},
    {(char *)D_80036DE0, 0, 2, (s32 *)X_800CDD4C, 0, 0x7F, NULL},
    {(char *)D_80036DD0, 0, 2, (s32 *)X_800CDD54, 0, 0x7F, NULL},
    {(char *)D_80036DC4, 0, 2, (s32 *)X_800CD148, 0, 10, NULL},
    {X_800CD9FC, 0, 3, (s32 *)X_800CDD00, 0, 0, D_800C4F88},
    {(char *)D_80036D88, 5, 0, NULL, 0, 0, NULL},
    {NULL, 0, 0, NULL, 0, 0, NULL},
};
MenuItem D_800C51A8[3] = {
    {X_800CDA08, 9, 0, NULL, 0, 0, NULL},
    {X_800CDA04, 8, 0, NULL, 0, 0, NULL},
    {NULL, 0, 0, NULL, 0, 0, NULL},
};
T_D_800C51FC D_800C51FC = {{{NULL, 0, 0, NULL, 0, 0, NULL}}, {0x08, 0x02, 0x04, 0x01, 0x10, 0x20, 0x40, 0x80}};
