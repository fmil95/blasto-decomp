/*
 * main.c: main loop, frame setup, loading screen and level/frontend start-up.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "main.h"
#ifdef PLATFORM_PC
#include "psxpc.h"
void pc_player_log(void); /* blasto_pc.c */
#include "aim.h"
s32 pc_start_episode(void); /* blasto_pc.c: episode=N in blasto.ini, once */
void pc_start_with(void); /* start_with.c: blasto.exe -jetpack and -kfc */
#endif

typedef struct FadeTab
{
    u8 c[8][4];
} FadeTab;

/* Read-only data (.rodata) of this file. */
/* Level change movies. */
const char D_80034800[] = "SWPTOEND";
const char D_8003480C[][12] = {
    "SP3TOSWP", "SEW2SPIR", "CIT2SEWR", "SWP2DES1", "DES2SWM3", "DES2SWM2",
    "DES2SWM1", "DES2ANT2", "DES2ANT1", "DESRTSWM", "DESRTANT",
};
/* Colour steps of the screen fade (r, g, b, unused). */
const FadeTab D_80034890 = {{{0, 0, 0, 0},
                             {96, 92, 88, 0},
                             {110, 20, 20, 0},
                             {20, 96, 20, 0},
                             {20, 20, 110, 0},
                             {20, 96, 96, 0},
                             {96, 20, 96, 0},
                             {96, 96, 20, 0}}};
const char D_800348B0[] = "LEVEL1\\PRELOAD\\ASPLAT.TIM";
const char D_800348CC[] = "LEVEL1\\BOF\\ANT.BOF";
const char D_800348E0[] = "LEVEL1\\BLO\\BARB.BLO";
const char D_800348F4[] = "MODULES\\%s.gp";
#ifndef VERSION_BABES
const char D_80034904[] = "LEVEL1\\BOF\\BLASBLK.BOF";
const char D_8003491C[] = "LEVEL1\\BOF\\BLASNUD.BOF";
const char D_80034934[] = "LEVEL1\\BOF\\BLASTO.BOF";
#endif
const char D_8003494C[] = "LEVEL1\\TIM\\DEMO.TIM";
const char D_80034960[] = "LOADIN%d";
const char D_8003496C[] = "CheckForRemoveableLevels";
const char D_80034988[] = "SetupGame";
const char D_80034994[] = "BFNTSMSM";
const char D_800349A0[] = "FRONTEND";

/* The CPU exception names, then the report format: exception.c prints them. */
const char D_800349AC[] = "External Interrupt";
const char D_800349C0[] = "Address read error";
const char D_800349D4[] = "Address write error";
const char D_800349E8[] = "Command bus error";
const char D_800349FC[] = "Data bus error";
const char D_80034A0C[] = "System call";
const char D_80034A18[] = "Break point";
const char D_80034A24[] = "Undefined command";
const char D_80034A38[] = "Co-processor not mounted";
const char D_80034A54[] = "Math overflow";
const char D_80034A64[] = "'%s' at address %x [%x]\n";

Pool *D_800CDE4C;
Pool *D_800CDF04;
Pool *D_800CDC94;
Pool *D_800CDD0C;
s32 D_800CDE50;
s32 *D_800CDE40;
s32 D_800CCC28;
s32 D_800CCC2C;
s32 D_800CDD2C;

/* Clears both draw environments' background colour, then flips to the
 * first buffer. The colour arguments are ignored. */
void func_80037C1C(s32 r, s32 g, s32 b)
{
    D_801FB3F8[0].isbg = D_800CCC98 == 0;
    setRGB0(&D_801FB3F8[0], 0, 0, 0);
    setRGB0(&D_801FB3F8[1], 0, 0, 0);
    PutDrawEnv(&D_801FB3F8[0]);
    PutDispEnv(&D_801FB4B0[1]);
    DrawSync(0);
    VSync(0);
    D_800CCC98 = 1;
}
typedef struct DrPrio
{
    u_long tag;
    u_long code[2];
} DrPrio;

extern DrPrio D_800CDF38[2];
extern DrPrio D_800CDF50[2];
extern void SetPriority(DrPrio *p, s32 pbc, s32 pbw);

#ifdef PLATFORM_PC
/* func_80037CA4's last frame, drawn over the whole of a Hor+ screen: a
 * polygon for each 256 columns of the other wide buffer. */
static void pc_fade_wide(void)
{
    POLY_FT4 *p;
    s32 bx;
    s32 by;
    s32 x;
    s32 w;

    psx_wide_buffer(D_800CDC18 == 0, &bx, &by);
    for (x = 0; x < 0x200 + pc_side * 2; x += 0x100)
    {
        w = 0x200 + pc_side * 2 - x;
        if (w > 0xFF)
        {
            w = 0x100;
        }
        p = (POLY_FT4 *)D_800CDD98;
        setPolyFT4(p);
        D_800CDD98 += sizeof(POLY_FT4);
        setRGB0(p, D_800CDC9C->fadeR, D_800CDC9C->fadeG, D_800CDC9C->fadeB);
        SetSemiTrans(p, 1);
        p->tpage = GetTPage(2, D_800CDC9C->fadeMode, bx + x, by);
        setXY4(p, x - pc_side, -2, x - pc_side + w, -2, x - pc_side, 0x102, x - pc_side + w, 0x102);
        setUV4(p, 0, 0, w - 1, 0, 0, 0xFF, w - 1, 0xFF);
        addPrim(D_800CDCC4 + 4, p);
    }
}
#endif

/* Draws the screen fade: two semi-transparent quads over the whole screen. */
void func_80037CA4(s32 idx)
{
    FadeTab tab;
    POLY_FT4 *p;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    tab = D_80034890;
    D_800CDC9C->fadeR = tab.c[idx][0];
    D_800CDC9C->fadeG = tab.c[idx][1];
    D_800CDC9C->fadeB = tab.c[idx][2];
    D_800CDC9C->fadeMode = 1;
    SetPriority(&D_800CDF38[D_800CDC18], 0, 1);
    SetPriority(&D_800CDF50[D_800CDC18], 0, 0);
    addPrim(D_800CDCC4 + 0x1FFC, &D_800CDF38[D_800CDC18]);
    addPrim(D_800CDCC4 + 4, &D_800CDF50[D_800CDC18]);

#ifdef PLATFORM_PC
    if (pc_side != 0)
    {
        pc_fade_wide();
        return;
    }
#endif

    p = (POLY_FT4 *)D_800CDD98;
    setlen(p, 9);
    ((POLY_FT4 *)D_800CDD98)->code = 0x2C;
    D_800CDD98 += 0x28;
    p->r0 = D_800CDC9C->fadeR;
    p->g0 = D_800CDC9C->fadeG;
    p->b0 = D_800CDC9C->fadeB;
    SetSemiTrans(p, 1);
    p->tpage = GetTPage(2, D_800CDC9C->fadeMode, 0, 0x100 - (D_800CDC18 << 8));
    left = -4;

    top = -2;
    right = 0x100;
    bottom = 0x102;
    setUV4(p, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
    p->x0 = left;
    p->y0 = top;
    p->x1 = right;
    p->y1 = top;
    p->x2 = -4;
    p->y2 = bottom;
    p->x3 = right;
    p->y3 = bottom;

    addPrim(D_800CDCC4 + 4, p);
    p = (POLY_FT4 *)D_800CDD98;
    setlen(p, 9);
    ((POLY_FT4 *)D_800CDD98)->code = 0x2C;
    D_800CDD98 += 0x28;
    p->r0 = D_800CDC9C->fadeR;
    p->g0 = D_800CDC9C->fadeG;
    p->b0 = D_800CDC9C->fadeB;
    SetSemiTrans(p, 1);
    p->tpage = GetTPage(2, D_800CDC9C->fadeMode, 0x100, 0x100 - (D_800CDC18 << 8));
    setXY4(p, 0x100, -2, 0x204, -2, 0x100, bottom, 0x204, bottom);
    setUV4(p, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
    AddPrim(D_800CDCC4 + 4, p);
}
void func_800380C8(void)
{
    char buf[0x80];
    char *p;
    s32 *q;
    s32 size;
    char *best;
    s32 h;
    s32 i;

    best = 0;
    h = D_800CDCEC;
    sprintf(buf, (char *)D_800348B0);
    size = 0;
    p = buf;
    do
    {
        size += func_80098AA8(p) + 4;
        p = func_80098B8C(p);
    } while (p != 0);
    size += 0x2800;
    D_800CDE50 = func_800989D0(buf);
    D_800CDE40 = (s32 *)func_80050D18(buf, size);
    sprintf(buf, (char *)D_800348B0);
    p = buf;
    do
    {
        q = D_800CDE40 + (func_800989D0(p) - D_800CDE50) / 4;
        if (strcmp(func_80098C70(p), (char *)D_800CCBD4) == 0)
        {
            func_8003E538(func_80098CD0(p), q);
        }
        if (strcmp(func_80098C70(p), D_800CCBD8) == 0)
        {
            func_80054BAC((u8 *)func_80098CD0(p), 1);
        }
        if (strcmp(func_80098C70(p), D_800CCBDC) == 0)
        {
            func_80054BAC((u8 *)func_80098CD0(p), 0);
        }
        if (strcmp(func_80098C70(p), D_800CCBE0) == 0)
        {
            func_8006833C((s32)q);
        }
        p = func_80098B8C(p);
    } while (p != 0);
    func_80055A3C(h, 1);
    func_80050D18(0, 0);
    func_80050E50(0);
    h = D_800CDCEC;
    sprintf(buf, (char *)D_800348CC);
    p = buf;
    do
    {
        if (strcmp(func_80098C70(p), D_800CCBDC) == 0)
        {
            func_80054BAC((u8 *)func_80098CD0(p), 0);
        }
        p = func_80098B8C(p);
    } while (p != 0);
    sprintf(buf, (char *)D_800348E0);
    p = buf;
    do
    {
        if (strcmp(func_80098C70(p), D_800CCBD8) == 0)
        {
            func_80054BAC((u8 *)func_80098CD0(p), 1);
        }
        p = func_80098B8C(p);
    } while (p != 0);
    func_80055A3C(h, 0);
    func_80057A44();
    size = 0;
    func_80050E50(0);
    func_80050D18(0, 0);
    for (i = 0; D_800BFC1C[i] != 0; i++)
    {
        sprintf(buf, (char *)D_800348F4, D_800BFC1C[i]);
        if (best == 0 || strcmp(best, D_800BFC1C[i]) > 0)
        {
            best = D_800BFC1C[i];
        }
        size += func_80098AA8(buf);
    }
    sprintf(buf, (char *)D_800348F4, best);
    D_800CDE50 = func_800989D0(buf);
    D_800CDE40 = (s32 *)func_80050D18(buf, size);
    for (i = 0; D_800BFC1C[i] != 0; i++)
    {
        sprintf(buf, (char *)D_800348F4, D_800BFC1C[i]);
        func_80098AA8(buf);
        q = D_800CDE40 + (func_800989D0(buf) - D_800CDE50) / 4;
        if (q != 0)
        {
            func_80062520((u8 *)q, D_800BFC1C[i]);
        }
    }
    func_800A656C();
#ifndef VERSION_BABES
#ifdef PLATFORM_PC
    if ((D_800100B8 & 0x200) || psx_setting("evil_blasto", 0) != 0) /* the title menu's cheat B, or the launcher */
#else
    if (D_800100B8 & 0x200)
#endif
    {
        sprintf(buf, (char *)D_80034904);
    }
    else if (*(s32 *)((u8 *)D_800CDC9C + 0x480) == 1)
    {
        sprintf(buf, (char *)D_8003491C);
    }
    else
    {
        sprintf(buf, (char *)D_80034934);
    }
    func_8004DF88(func_80050E50(buf), D_800CCBE4);
#endif
    if (D_80010008[0] != 0)
    {
        sprintf(buf, (char *)D_8003494C);
        func_8003E538(D_800CCBEC, func_80050E50(buf));
    }
    func_80050E50(0);
    func_80050D18(0, 0);
}

void func_800385A0(CdlFILE *fp, char *name)
{
    CdSearchFile(fp, name);
}

void func_800385C0(void)
{
}

void func_800385C8(char *name, s32 x, s32 y, s32 w, s32 h)
{
    u8 *e;
    POLY_FT4 *p;

    e = func_8003ECC0(name);
    if (e != NULL)
    {
        p = (POLY_FT4 *)D_800CDD98;
        setlen(p, 9);
        ((POLY_FT4 *)D_800CDD98)->code = 0x2C;
        p->x0 = x;
        p->y0 = y;
        p->x1 = x + w;
        p->y1 = y;
        p->x2 = x;
        p->y2 = y + h;
        p->x3 = x + w;
        p->y3 = y + h;
        D_800CDD98 += 0x28;
        p->r0 = 0xFF;
        p->g0 = 0xFF;
        p->b0 = 0xFF;
        setSemiTrans(p, 1);
        p->tpage = GetTPage(1, 1, *(u16 *)(e + 2) & 0x3C0, *(s32 *)(e + 4) & 0x300);
        p->clut = GetClut(0x300, (*(u32 *)(e + 8) >> 8) & 0xFFF);
        p->u0 = e[7];
        p->v0 = e[8];
        p->u1 = e[7] + 0x3F;
        p->v1 = e[8];
        p->u2 = e[7];
        p->v2 = e[8] + 0x1F;
        p->u3 = e[7] + 0x3F;
        p->v3 = e[8] + 0x1F;
        addPrim(D_800CDCC4 + 4, p);
    }
}
void func_80038780(void)
{
    s32 i;

    if (D_800CDF68[0].tpage == 0)
    {
        for (i = 0; i < 2; i++)
        {
            setPolyFT4(&D_800CDF68[i]);
            setRGB0(&D_800CDF68[i], 0x80, 0x80, 0x80);
            setXY4(&D_800CDF68[i], i * 0xFF, 0, i * 0xFF + 0xFF, 0, i * 0xFF, 0xF0, i * 0xFF + 0xFF, 0xF0);
            setUV4(&D_800CDF68[i], 0, 0, 0xFF, 0, 0, 0xF0, 0xFF, 0xF0);
            D_800CDF68[i].tpage = getTPage(1, 0, 0x300 + i * 0x80, 0x100);
            D_800CDF68[i].clut = getClut(0x300, 0x1F2);
        }
    }
    addPrim(D_800CDCC4, &D_800CDF68[1]);
    addPrim(D_800CDCC4, &D_800CDF68[0]);
    func_800404DC((u_long *)(D_800D4178 + (D_800CCCC4 << 13) + 0x2000) - 1);
    DrawSync(0);
    func_800528C8();
    ClearOTagR((u_long *)(D_800D4178 + (D_800CCCC4 << 13)), 0x800);
    D_800CDCC4 = D_800D4178 + (D_800CCCC4 << 13);
#ifdef PLATFORM_PC
    pc_far_begin();
#endif
    D_800CDD98 = PRIM_BUFFER(D_800CCCC4);
}

void func_80038984(void)
{
    char buf[16];
    void *h;

    sprintf(buf, (char *)D_80034960, (VSync(-1) & 7) + 1);
    func_80037C1C(0x80, 0x5F, 0x40);
    h = func_80050E50(func_80052990(buf, D_800CCBD4));
    if (h != NULL)
    {
        func_8003E838(h);
        VSync(0);
        VSync(0);
        D_800CCC94 = 1;
    }
    func_80050E50(NULL);
}

void func_80038A18(void)
{
    Node *n;
    Node *next;
    s32 found;

    if (*(s32 *)((u8 *)D_800CDC9C + 0x2E4) != -1)
    {
        func_80051440(D_800CCBF4, 0x35A, (char *)D_8003496C);
        found = 0;
        for (n = D_800CDC6C; n != NULL; n = next)
        {
            next = n->next;
            if (n->id78 == *(s32 *)((u8 *)D_800CDC9C + 0x2E4) && *(s32 *)((u8 *)n + 0x84) > 0)
            {
                found = 1;
                func_8003A018(n);
            }
        }
        if (!found)
        {
            *(s32 *)((u8 *)D_800CDC9C + 0x2E4) = -1;
        }
    }
}

s32 D_800CDEA0;
s32 D_800CDC68;
s32 D_800CDEC4;
s32 D_800CCA98;

#define W(T, off) (*(T *)((u8 *)D_800CDC9C + (off)))

void func_80038ADC(s32 *ev, s32 argc, char **argv)
{
    s32 e;
    u8 *a;
    u8 *b;

    ResetCallback();
    D_800CDEA0 = 0;
    D_800CDC68 = 0;
    D_800CDEC4 = 0;
    D_800CDD98 = (u8 *)LOWRAM(0x80010100);
    func_8007CC18();
    e = OpenEvent(0xF0000010, 0x1000, 0x1000, func_8003B7E8);
    *ev = e;
    EnableEvent(e);
    func_80040168(0x200, 0xF0);
    VSyncCallback(func_8003EE40);
    SetDispMask(1);
    func_8006127C();
    func_8009CAB0();
    func_8003DAE0();
    func_8003B648();
    func_80051340();
    W(s32, 0xA4) = 0xDAC;
    W(s32, 0xA8) = 0x2904;
    func_800987D8();
    func_8003B798();
    func_8007627C();
    func_80038984();
    func_80051440(D_800CCBF4, 0x427, (char *)D_80034988);
    func_80037C1C(0xFF, 0xFF, 0xFF);
    func_800380C8();
    D_800CDC4C = -1;
    func_800729E0(0, D_8001001C);
    func_800729E0(1, D_80010018);
    func_800729E0(2, D_80010020);
    func_80070F40(D_80010028);
    D_800CD148 = D_80010024;
    func_800A65EC();
    func_8004D5B8(1);
    func_80062D60(D_800CDC9C, D_800CCBFC, D_800CCBFC, 0);
    func_80062D60(D_800CDC9C, D_800CCC04, D_800CCBFC, 0);
    PushMatrix();
    func_80062E80();
    PopMatrix();
    a = func_8003F728(0, 0);
    W(u8 *, 0x58) = a;
    *(void **)(a + 0xA0) = func_80042174;
#ifdef VERSION_BABES
    b = func_8003F728(0, 0);
    W(u8 *, 0x54) = b;
    *(s32 *)(b + 0x110) = 1;
    *(s16 *)(W(u8 *, 0x54) + 0x484) = 1;
    func_80062D60(W(u8 *, 0x54), D_800CCC0C, D_800CCC14, 0);
#else
    b = func_8003F728(0, D_800CCBE4);
    W(u8 *, 0x54) = b;
    *(s32 *)(b + 0x110) = 1;
    *(void **)(W(u8 *, 0x54) + 0xA0) = func_8004A4A0;
    func_80079E88(D_800CDC9C);
#endif
    D_800CCA98 = -1;
    func_80051440(D_800CCBF4, 0x45B, (char *)D_80034988);
#ifndef VERSION_BABES
    func_80062D60(W(u8 *, 0x54), D_800CCC0C, D_800CCC14, 0);
#endif
    VSync(0);
    func_8005398C();
    func_800A617C();
    func_80066D08();
    D_800CDDAC = 0x80;
    SetBackColor(0x64, 0x64, 0x64);
    SetFarColor(0x10, 0x10, 0x3A);
    SetFogNear(0xBB8, 0x1F4);
    func_800A1180(0x190, 0);
    func_800A11CC(D_800C4CE4, D_80034994, 0);
    D_800C4CE8 = 0;
    func_80050E50(0);
    D_800CDD98 = (u8 *)LOWRAM(0x80010100);
    func_80076EB8();
}

#undef W
#ifdef PLATFORM_PC
/* full_load_screen=1: holds the loading screen until the last of its two (func_8003EE40) has got to `x`, of
 * the PS1's 512 columns. */
static void pc_full_load(s32 x)
{
    if (psx_setting("full_load_screen", 0) != 0)
    {
        while (D_800CCC94 != 0 && D_800CCC98 != 0 && D_800CDCC8 < x)
        {
            VSync(0);
        }
        D_800CDD20 = 0;
    }
}
#endif

s32 func_80038E14(s32 argc, char **argv)
{
    u8 pad[0x60];
    s32 ev;
    Owner *o;
    Obj *p;
    Flagged *f;
    s32 tag;
    s32 ta;
    s32 tb;
    s32 tc;
    Obj *r;
    s32 n;
    s32 frame;
    s32 mode;
    s32 id;
    s32 i;

    __main();
    ev = 0;
    func_8009B3A8(D_800D8178, 0x119800);
    o = func_8009BDC0(0x4E8, 1);
    o->unk122 = 0;
    o->unk88 = 0;
    o->frame = 0;
    o->unk30C = 10;
#ifdef VERSION_BABES
    o->unk260 = 3;
#else
    o->unk260 = 0;
#endif
    D_800CDC9C = o;
#ifdef PLATFORM_PC
    {
        /* start in the episode the launcher chose, as the demo mode below
         * starts in its own */
        s32 episode = pc_start_episode();

        if (episode >= 0)
        {
            o->unk260 = episode;
        }
    }
#endif
    if (D_80010008[0] != 0)
    {
        if (D_80010004 < 0)
        {
            D_80010004 = 0;
        }
        switch (D_80010004++ % 4)
        {
            case 1:
                o->unk260 = 15;
                break;
            case 2:
                o->unk260 = 17;
                break;
            case 3:
                o->unk260 = 8;
                break;
            default:
                D_800CDC9C->unk260 = 1;
                break;
        }
        D_800CDDEC = 1;
    }
    func_80038ADC(&ev, argc, argv);
    do
    {
        char name[8];

        D_800CCDEC = 0;
        D_800CDC4C = 0;
        D_800CDC9C->frame = 0;
        func_8007CB94();
        func_80055908(&D_800CCCC4);
        if (D_800CDDEC == 1)
        {
            func_80061D9C();
        }
        D_800CDC6C = (Node *)func_8003AA70(D_800CDC9C->unk184);
        D_800CCCD0 = -1;
        D_800CDC9C->unk90 = 0;
        D_800CDC9C->unk54->unk60 = 0;
        func_80060B98();
        func_80062D60(D_800CDC9C->unk54, D_800CCC18, D_800CCC14, 0);
        for (p = (Obj *)D_800CDC6C; p != NULL; p = p->next)
        {
            func_80067FC4(p);
            while (p->f84 == 0)
            {
                func_800516DC(0);
                func_80052A40();
            }
        }
#ifdef PLATFORM_PC
        /* before the music, which starts as soon as it is read; what is left to do takes some 45 vblanks */
        pc_full_load(0x200 - 45 * 2);
#endif
        func_80051440(D_800CCBF4, 0x567, D_800CCC20);
        n = 0;
        func_800776F4();
        func_80051440(D_800CCBF4, 0x571, D_800CCC20);
        func_8008B7A4();
        func_8003B92C();
        func_8003A4E0((Checkpoint *)D_800CDC6C);
        D_800CDC9C->unk2E4 = -1;
        D_800CDC9C->unk194 = 1;
        D_800CDC9C->unk54->unk224 = 0;
        D_800CDC9C->unk54->unk228 = 0;
        D_800CDC9C->unk54->unk22C = 0;
        D_800CDC9C->unk54->unk484 = 0;
        D_800CD044 = 0;
        D_800CD048 = 0;
        D_800CCE0C = 0;
        D_800CDC9C->unk54->unk27C = 0xFFFFFF;
        D_800CDC9C->unk318 = 0;
        func_80060B98();
        func_80060D08();
        D_800CDC9C->unk474 = 0;
        D_800CDC9C->unk164 = 0;
        D_800CDC9C->unk260 = -1;
        do
        {
            func_8003A5F0();
            if (D_800CCD0C != 0)
            {
                if (D_800CCC28 == 0)
                {
                    D_800CCC28 = D_800CDC9C->frame;
                }
                if (D_800CCE34 == 0 && func_80097FE0() == 0)
                {
                    D_800CCD0C = 0;
                    D_800CCC28 = 0;
                }
                if (D_800CDC9C->frame - D_800CCC28 >= 451)
                {
                    D_800CCC28 = 0;
                    D_800CCD0C = 0;
                }
            }
            D_800CDD98 = PRIM_BUFFER(D_800CCCC4);
#ifdef PLATFORM_PC
            /* on the PS1 the first primitives go over the loaded save here */
            *(u32 *)PRIM_BUFFERS = 0;
#endif
            func_8003AE68();
            func_8004D588();
            ClearOTagR((u_long *)(D_800D4178 + (D_800CCCC4 << 13)), 0x800);
            D_800CDC18 = D_800CCCC4;
            D_800CDCC4 = D_800D4178 + (D_800CCCC4 << 13);
#ifdef PLATFORM_PC
            pc_far_begin();
#endif
            func_80052A40();
            func_8003EB94();
            tag = func_8004D5C0(0, 0, 40);
            func_80071F8C();
            func_8004D5C8(tag);
            ta = func_8004D5C0(100, 100, 100);
            func_800516DC(0);
            func_80052A40();
            func_8004D5C8(ta);
            tag = func_8004D5C0(255, 100, 64);
            mode = D_800CDC9C->unk260;
            if (D_800CDC9C->frame >= 21 && mode != -1 && D_800CDC9C->unk2E0 == 0)
            {
                D_800CDC9C->unk328 = 1;
            }
            func_8003AC8C(0, 0, &D_801F4788);
            func_800528C8();
            func_800385C0();
            func_8004D5C8(tag);
#ifdef VERSION_BABES
            /* A button turns the coloured fade on and off; its colour changes every 8 frames. */
            if (func_80061190(0, 0x10) != 0)
            {
                D_800CCC2C = D_800CCC2C == 0;
            }
            if (D_800CCC2C != 0)
            {
                func_80037CA4(D_800CCC2C);
                if (!(D_800CDC9C->frame & 7))
                {
                    D_800CCC2C = (D_800CCC2C + 1) & 7;
                    if (D_800CCC2C == 0)
                    {
                        D_800CCC2C = 1;
                    }
                }
            }
#else
            if (D_800CDC9C->frame >= 20 && D_800CCD0C == 0 && D_800CDC9C->unk260 == -1)
            {
                func_800A4F2C();
            }
            if (D_800100B8 & 0x4000)
            {
                func_80037CA4(D_800CCC2C);
                if ((u8)D_800CDC9C->frame == 0)
                {
                    D_800CCC2C = (D_800CCC2C + 1) & 7;
                    if (D_800CCC2C == 0)
                    {
                        D_800CCC2C = 1;
                    }
                }
            }
#endif
            tag = func_8004D5C0(0, 255, 64);
            for (p = (Obj *)D_800CDC6C; p != NULL; p = p->next)
            {
                func_80058024(p);
            }
            func_8004D5C8(tag);
            tag = func_8004D5C0(0, 255, 128);
            if (!(D_800CDC9C->frame & 0x7F))
            {
                func_8003C3A8(0);
            }
            if (func_8009B56C() < 120000)
            {
                func_8003C3A8(1);
            }
            func_8004D5C8(tag);
            if (D_800CCD0C == 0 && D_800CDC9C->unk164 == 0)
            {
                PushMatrix();
                func_80062E80();
                PopMatrix();
            }
#ifdef PLATFORM_PC
            pc_invincibility();
            pc_start_with();
#endif
            func_8003B9D4(0);
            func_800516DC(0);
            func_80052A40();
            if (D_800CCD0C == 0)
            {
                func_8003F114(&D_801F4788, D_800CDC9C->unk44);
            }
            func_800516DC(0);
            func_80052A40();
            if (D_800CDC9C->frame >= 20 && (D_800CDC9C->unk260 == -1 || D_800CDC9C->unk2E0 != 0) && D_800CCD0C == 0)
            {
                func_8008B76C();
                func_800516DC(0);
                func_80052A40();
                tb = func_8004D5C0(255, 255, 255);
                func_80084794(&D_801F4788);
                func_8004D5C8(tb);
                func_8008552C();
                tc = func_8004D5C0(0, 0, 255);
                func_80088B58(&D_801F4788);
                func_8004D5C8(tc);
                func_8008BECC();
#ifdef PLATFORM_PC
                pc_crosshair();
#endif
                tag = func_8004D5C0(100, 0, 40);
                func_80066E14(D_800D4178 + (D_800CCCC4 << 13), D_800CCCC4, D_800CDC9C->unk3E << 16 >> 18,
                              72 - ((D_800CDC9C->unk3C << 20 >> 20) / 4));
                func_8004D5C8(tag);
            }
            if (D_800CCD0C != 0)
            {
                func_800385C8(D_800CCC30, 384, 192, 92, 32);
            }
            if (D_800CDC9C->unk260 == -1 || D_800CDC9C->unk2E0 != 0)
            {
                func_8006B7A0(&D_801F4788, D_800D4178 + (D_800CCCC4 << 13), D_800CCCC4,
                              (D_800CDC9C->unk18 >> 7) + 64 - (D_800CDC9C->unk3C << 20 >> 20) / 4);
            }
            func_800516DC(0);
            func_80052A40();
            if (D_800CDC9C->unk164 != 0 || D_800CCD0C != 0)
            {
                func_8009191C();
            }
            else
            {
                func_80058D3C(D_800CDC9C->list);
                func_80041854(D_800CDC9C->list);
                func_80058E7C();
            }
            func_8003C608();
            D_800CDC9C->unk64 = 0;
            if (D_800CDC9C->frame >= 20)
            {
                func_8004D5D0(D_800D4178 + (D_800CCCC4 << 13), D_800CCCC4);
            }
            func_800516DC(0);
            func_80052A40();
            func_8003DBF0();
            func_800A14A0();
            if (D_800CDD20 < 2)
            {
                VSync(0);
            }
            D_800CDD20 = 0;
            func_800516DC(0);
            func_80052A40();
            if (D_80010008[0] != 0)
            {
                func_800385C8(D_800CCBEC, 430, 18, 64, 16);
            }
            if (D_800CDC9C->frame == 12)
            {
#ifdef PLATFORM_PC
                pc_full_load(0x200);
#endif
                D_800CCC94 = 0;
                func_800402E8(512, 240);
            }
            if (n == 0 && D_800CDC9C->frame >= 21)
            {
#ifdef PLATFORM_PC
                if (D_800CDC9C->unk260 != -1 && D_800CDC9C->unk2E0 == 0)
                {
                    /* leaving: this step has no level in it, and the last of them is never shown, as the
                     * game stays on the one before (GAME OVER) until it is gone */
                    psx_tween_none();
                }
#endif
                func_8004040C(D_800D6174 + (D_800CCCC4 << 13));
            }
            if (D_800CCFCC != 0)
            {
                DrawSync(0);
                func_800A5BB4();
                D_800CCFCC = 0;
            }
#ifdef PLATFORM_PC
            pc_player_log(); /* blasto_pc.c: log_player=1 */
#endif
            if (D_800CDC9C->unk328 == 0 && func_80061190(0, 0x100) != 0 && D_800CDC9C->unk488 != NULL)
            {
                D_800CDC9C->unk6E = D_800CDC9C->unk488->id78 + 1;
            }
            if (D_800CDC9C->unk6E != 0)
            {
                func_80092DF0();
            }
#ifdef VERSION_BABES
            if (func_80061190(0, 0x800) != 0)
            {
                D_800CDC9C->unk260 = -2;
            }
#endif
            if (D_800CDC9C->unk88 != 0)
            {
                func_8009B3A0();
            }
            func_80038A18();
            frame = D_800CDC9C->frame;
            if (frame > 100 && (id = D_800CDC9C->unk260) != -1)
            {
                if (D_800CDC9C->unk2E0 != 0)
                {
                    if (D_800CDD2C + 30 < frame)
                    {
                        if (D_800CDC6C == NULL)
                        {
                            o = (Owner *)func_8003AA70(id, frame);
                            D_800CDC6C = (Node *)o;
                        }
                        else
                        {
                            o = (Owner *)func_8003AA70(id, frame);
                            D_800CDC6C->next = (Node *)o;
                        }
                        func_80067FC4((Obj *)o);
                        D_800CDC9C->unk260 = -1;
                    }
                }
                else if (id == D_800CDC9C->unk184)
                {
                    D_800CDC9C->unk260 = -1;
                }
                else
                {
                    if (D_800CCD08 == 0)
                    {
                        D_800CDC9C->unk474 = 1;
                    }
                    if (D_800CCE34 == 0 && func_80052BB8(id, frame) == 0 &&
                        (D_800CCD08 == 0 || (D_800CDC9C->unk4E2 < 0 && D_800CDC9C->unk168 == 0)))
                    {
                        if (n == 0)
                        {
                            for (f = D_800CDC9C->flagged; f != NULL; f = f->next)
                            {
                                f->flags |= 1;
                            }
                        }
                        if (n >= 5)
                        {
                            func_80039E48();
                        }
                        n++;
                    }
                }
            }
            if (D_800CCE0C < 0)
            {
                D_800CCE0C = 0;
            }
            D_800CDC9C->frame++;
        } while (n < 18);
        D_800CDC9C->unk4E0 = 0;
        sprintf(name, D_800CCC38);
        name[7] = 0;
        r = func_80062F0C(D_800CDC9C->unk54->unk0, name);
        if (r != NULL)
        {
            r->f48 |= 1;
        }
        func_8003C3A8(2);
        D_800CCE0C = 0;
        D_800CDC6C = NULL;
        D_800CDC9C->unk328 = 0;
        if (D_800CDC9C->unk260 >= 0)
        {
            D_800CCE88 = D_800CDC9C->unk260 >> 6;
        }
        else
        {
            D_800CCE88 = 0;
        }
        if (D_800CDC9C->unk260 > 0)
        {
            D_800CDC9C->unk260 &= 0x3F;
        }
        D_800CDC9C->frame = 0;
        D_800CDC9C->unk54->unk360 = 0;
        D_800CDC9C->unk54->unk358 = 0;
        D_800CDC9C->unk54->unk2A4 = 0;
        D_800CDC9C->unk54->unk2A8 = 0;
        D_800CDC9C->unk54->unk2AC = 0;
        D_800CDC9C->unk54->unk2B0 = 0;
        func_800875E0();
        func_80083758();
        func_80054A00();
        if (D_800CDC9C->unk260 == -4)
        {
            D_800CDC9C->unk260 = D_800CDC9C->unk184;
        }
        func_80051440(D_800CCBF4, 0x7C0, D_800CCC20);
        if ((u32)(D_800CDC9C->unk260 + 3) < 2)
        {
            break;
        }
        func_80038984();
        func_80051440(D_800CCBF4, 0x7CA, D_800CCC20);
        func_80037C1C(255, 255, 255);
    } while (1);
    func_8009B3A0();
    func_8003B598();
    func_8009BD9C(D_800CDD60);
    func_8009BD9C(D_800CDCF4);
    func_8003EE14();
    EnterCriticalSection();
    DisableEvent(ev);
    CloseEvent(ev);
    ExitCriticalSection();
    if (D_800CDC9C->unk260 == -3)
    {
        if (D_800CDC9C->unk480 == 0)
        {
            D_800100B4 = 2;
        }
        else
        {
            D_800100B4 = 3;
        }
    }
    D_80010008[0] = 0;
    func_8009C808();
    func_8009B3A0();
    func_8009C3AC(D_800349A0);
    VSync(0);
    return 0;
}
void func_80039E48(void)
{
    u8 *e;
    u8 *next;
    Node *n;
    Node *nn;

    for (e = (u8 *)D_800CDC9C->list; e != NULL; e = next)
    {
        u8 *o = (u8 *)D_800CDC9C;

        next = *(u8 **)(e + 0x1C);
        if (e == *(u8 **)(o + 0x54) || e == *(u8 **)(o + 0x58) || e == *(u8 **)(*(u8 **)(o + 0x54) + 0x60))
        {
            continue;
        }
        if (strcmp(MODEL_NAME(*(char **)(e + 0x64)), D_800CCC40) != 0 || *(s16 *)((u8 *)D_800CDC9C + 0x4E2) <= 0)
        {
            if (strcmp(MODEL_NAME(*(char **)(e + 0x64)), D_800CCC48) == 0)
            {
                if (*(s16 *)((u8 *)D_800CDC9C + 0x4E2) > 0)
                {
                    continue;
                }
                *(s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x364) = 0;
                *(s32 *)(*(u8 **)((u8 *)D_800CDC9C + 0x54) + 0x35C) = 0;
            }
            if (*(s16 *)(e + 0x470) == 0)
            {
                func_8003FBF8(e, 0);
            }
        }
    }
    for (n = D_800CDC6C; n != NULL; n = nn)
    {
        nn = n->next;
        if (*(s32 *)((u8 *)n + 0x84) > 0)
        {
            func_8003A018(n);
        }
    }
}

void func_80039FA8(s32 id)
{
    Entry *e;

    for (e = D_800CDC9C->list; e != NULL; e = e->next)
    {
        if (e->ref[0] == id)
        {
            e->ref[0] = 0;
        }
        if (e->ref[1] == id)
        {
            e->ref[1] = 0;
        }
        if (e->ref[2] == id)
        {
            e->ref[2] = 0;
        }
    }
}

s32 D_800CDD2C;

#define W(T, off) (*(T *)((u8 *)D_800CDC9C + (off)))

void func_8003A018(Node *n)
{
    Obj *o = (Obj *)n;
    s16 v;
    s32 t;
    Obj *list;
    u8 *e, *nx;

    if (o != NULL && o->f84 != 0)
    {
        o->f88 = 0;
        v = W(s16, 0x16E);
        if (v != 0 && v == o->id + 1)
        {
            W(s16, 0x16E) = 0;
        }
        if (W(Obj *, 0x488) == o)
        {
            if (((Obj *)D_800CDC6C)->next != NULL)
            {
                if (o == (Obj *)D_800CDC6C)
                {
                    W(Obj *, 0x488) = ((Obj *)D_800CDC6C)->next;
                }
                else
                {
                    W(Obj *, 0x488) = (Obj *)D_800CDC6C;
                }
            }
            else
            {
                W(Obj *, 0x488) = NULL;
            }
        }
        t = o->f8C;
        if (t == -1)
        {
            func_800578C8(o);
            t = W(s32, 0x60);
            o->f84 = 2;
            o->f8C = t;
            return;
        }
        if (W(s32, 0x60) >= t + 0xA)
        {
            func_80039FA8((s32)o);
            func_8003C3A8(0);
            func_800566B8(o);
            func_8006B390(1, o);
            D_800CDD2C = W(s32, 0x60);
            func_800512E8(&o->f30);
            for (e = W(u8 *, 0x48); e != NULL; e = nx)
            {
                nx = *(u8 **)(e + 0x1C);
                if (*(Obj **)(e + 0x48) == o && *(s16 *)(e + 0x470) == 0 && *(s32 *)(e + 0x2C) != W(s32, 0x54))
                {
                    func_8003FBF8(e, 0);
                }
            }
            if (o == (Obj *)D_800CDC6C)
            {
                list = o->next;
                D_800CDC6C = (Node *)list;
                if (list != NULL)
                {
                    list->prev = NULL;
                }
            }
            else
            {
                if (o->prev != NULL)
                {
                    o->prev->next = o->next;
                }
                if (o->next != NULL)
                {
                    o->next->prev = o->prev;
                }
            }
            func_80067804(o);
            if (o->f60 != 0)
            {
                func_8009BD9C(o->f60);
                o->f60 = 0;
            }
            if (o->f34 != 0)
            {
                func_8009BD9C(o->f34);
                o->f34 = 0;
            }
            if (o->f24 != 0)
            {
                func_8009BD9C(o->f24);
                o->f24 = 0;
            }
            if (o->f2C != 0)
            {
                func_8009BD9C(o->f2C);
                o->f2C = 0;
            }
            if (o->f38 != 0)
            {
                func_8009BD9C(o->f38);
                o->f38 = 0;
            }
            if (o->tab != NULL)
            {
                func_8003C8CC(D_800CDC94, o->tab);
                o->tab = NULL;
            }
            if (o->f20 != 0)
            {
                func_8009BD9C(o->f20);
                o->f20 = 0;
            }
            if (o->f40 != 0)
            {
                func_8009BD9C(o->f40);
                o->f40 = 0;
            }
            if (o->f44 != 0)
            {
                func_8009BD9C(o->f44);
                o->f44 = 0;
            }
            if (o->f4C != 0)
            {
                func_8009BD9C(o->f4C);
                o->f4C = 0;
            }
            if (o->f50 != 0)
            {
                func_8009BD9C(o->f50);
                o->f50 = 0;
            }
            if (o->f54 != 0)
            {
                func_8009BD9C(o->f54);
                o->f54 = 0;
            }
            func_80063878(o);
            if (o->f58 != 0)
            {
                func_8003CAF4(&o->f58);
            }
            func_800549A8(o);
            o->f3C = 0;
            func_8003C8CC(D_800CDF04, o);
            if (D_800CDC6C != NULL)
            {
                W(s32, 0x184) = ((Obj *)D_800CDC6C)->id;
            }
            if (o->f64 != 0)
            {
                func_8009BD9C(o->f64);
            }
        }
    }
}

#undef W

Node *func_8003A424(s32 id)
{
    Node *n = D_800CDC6C;

    while (n != NULL)
    {
        if (n->id78 == id)
        {
            return n;
        }
        n = n->next;
    }
    return NULL;
}

Node *func_8003A460(char *name)
{
    Node *n;

    for (n = D_800CDC6C; n != NULL; n = n->next)
    {
        if (strcmp(D_800BFB50[n->id78], name) == 0)
        {
            return n;
        }
    }
    return NULL;
}

void func_8003A4E0(Checkpoint *r)
{
    s32 t;
    s32 idx;

    if (r->valid != 0)
    {
        D_800CDC9C->rot32[0] = D_800CDC9C->rot[0] = r->rot[0];
        D_800CDC9C->rot32[1] = D_800CDC9C->rot[1] = r->rot[1];
        D_800CDC9C->rot32[2] = D_800CDC9C->rot[2] = r->rot[2];
        D_800CDC9C->unk54->pos = r->pos;
        D_800CDC40 = D_800CDC9C->unk54->pos.vx;
        D_800CDC44 = D_800CDC9C->unk54->pos.vz;
        t = r->unkA0;
        D_800CDC9C->unk2F8 = t;
        D_800CDC9C->unkA4 = t;
        D_800CDC9C->unkA8 = t + 7000;
        D_800CDC9C->unk2FC = 0x80;
        D_800CDC9C->unk300 = 0x80;
        D_800CDC9C->prevTrack = D_800CDC9C->track;
        idx = r->track;
        D_800CDC9C->track = idx;
        func_800671CC(D_800BFB2C[idx], idx);
    }
}

void func_8003A5F0(void)
{
    Checkpoint *c;
    Checkpoint *n;
    BgColor saved;
    s32 idx;
    BgColor col;

    if (D_800CDC6C == NULL || ((Checkpoint *)D_800CDC6C)->unk84 != 1)
    {
        return;
    }
    if (D_800CDC9C->frame >= 0x79)
    {
        if (D_800CDC9C->unk2F8 - D_800CDC9C->unk30C >= D_800CDC9C->unkA4)
        {
            D_800CDC9C->unkA4 += D_800CDC9C->unk30C;
        }
        if (D_800CDC9C->unkA4 >= D_800CDC9C->unk2F8 + D_800CDC9C->unk30C)
        {
            D_800CDC9C->unkA4 -= D_800CDC9C->unk30C;
        }
        n = (Checkpoint *)D_800CDC6C;
        if (n->next == NULL || n->valid != 0)
        {
            c = n;
        }
        else
        {
            c = n->next;
        }
        if (c->valid != 0)
        {
            if (c == (Checkpoint *)D_800CDC6C && D_800CDC9C->frame < 0x14)
            {
                D_800CDC9C->unk54->pos = c->pos;
                D_800CDC40 = D_800CDC9C->unk54->pos.vx;
                D_800CDC44 = D_800CDC9C->unk54->pos.vz;
                func_80040CE8();
            }
            D_800CDC9C->rot32[0] = c->rot[0];
            D_800CDC9C->rot32[1] = c->rot[1];
            D_800CDC9C->rot32[2] = c->rot[2];
            D_800CDC9C->unk2F8 = c->unkA0;
            if (c == (Checkpoint *)D_800CDC6C)
            {
                D_800CDC9C->unk300 = 0x80;
            }
            D_800CDC9C->prevTrack = D_800CDC9C->track;
            idx = c->track;
            D_800CDC9C->track = idx;
            func_800671CC(D_800BFB2C[idx], idx);
        }
        else
        {
            if (c->id78 == 0x1A)
            {
                D_800CDC9C->unk2FC = 0;
            }
            D_800CDC9C->rot32[0] = 0;
            D_800CDC9C->rot32[1] = 0;
            D_800CDC9C->rot32[2] = 0;
            D_800CDC9C->unk300 = 0;
            D_800CDC9C->unk2F8 = 0xDAC;
        }
        if (D_800CD030 != 0)
        {
            D_800CDC9C->unk300 = 0;
        }
        if (D_800CDC9C->unk2FC < D_800CDC9C->unk300)
        {
            D_800CDC9C->unk2FC++;
        }
        if (D_800CDC9C->unk2FC > D_800CDC9C->unk300)
        {
            D_800CDC9C->unk2FC--;
        }
        if (func_8003A460((char *)D_8003480C[0]) != NULL && func_8003A460(D_800CCB7C) != NULL)
        {
            D_800CDC9C->unk2FC = 0;
        }
        if (D_800CDC9C->rot[0] < D_800CDC9C->rot32[0])
        {
            D_800CDC9C->rot[0]++;
        }
        if (D_800CDC9C->rot[1] < D_800CDC9C->rot32[1])
        {
            D_800CDC9C->rot[1]++;
        }
        if (D_800CDC9C->rot[2] < D_800CDC9C->rot32[2])
        {
            D_800CDC9C->rot[2]++;
        }
        if (D_800CDC9C->rot32[0] < D_800CDC9C->rot[0])
        {
            D_800CDC9C->rot[0]--;
        }
        if (D_800CDC9C->rot32[1] < D_800CDC9C->rot[1])
        {
            D_800CDC9C->rot[1]--;
        }
        if (D_800CDC9C->rot32[2] < D_800CDC9C->rot[2])
        {
            D_800CDC9C->rot[2]--;
        }
        memset((u8 *)&col, 0, sizeof(col));
        col.r = D_800CDC9C->rot[0];
        col.g = D_800CDC9C->rot[1];
        col.b = D_800CDC9C->rot[2];
        saved = col;
        func_8006A0E4(saved);
    }
    D_800CDC9C->unkA8 = D_800CDC9C->unkA4 + 7000;
}

s32 D_800CCC50;

Obj *func_8003AA70(s32 id)
{
    Obj *o;
    Obj *p;
    s32 i, t, k;

    o = (Obj *)func_8003C85C(D_800CDF04);
    o->f24 = 0;
    o->f2C = 0;
    o->f30 = 0;
    o->f34 = 0;
    o->f38 = 0;
    o->id = id;
    t = *(s32 *)((u8 *)D_800CDC9C + 0x60);
    o->owner = D_800CDC9C;
    k = D_800CCC50;
    o->f48 = 0;
    o->f8C = -1;
    o->f60 = 0;
    o->f38 = 0;
    o->f108 = 0;
    D_800CCC50 = k + 1;
    o->serial = k;
    o->f94 = -2;
    o->f98 = -2;
    o->f80 = t;
    o->tab = func_8003C85C(D_800CDC94);
    o->f20 = func_8009BDC0(0x6C, 1);
    o->f40 = func_8009BDC0(0x10, 0x96);
    o->f44 = func_8009BDC0(8, 0x40);
    o->f4C = func_8009BDC0(2, 0x40);
    o->f50 = func_8009BDC0(1, 0x200);
    o->f12C = 0;
    func_800A5588(o);
    for (i = 0; i < 0x64; i++)
    {
        *(s16 *)((i * 0x34 + (s32)o->tab) + 0x24) = -1;
        *(s16 *)((i * 0x34 + (s32)o->tab) + 0x28) = -1;
    }
    p = (Obj *)D_800CDC6C;
    o->next = NULL;
    o->prev = NULL;
    o->f88 = 1;
    if (p != NULL)
    {
        while (p->next != NULL)
        {
            p = p->next;
        }
        p->next = o;
        o->prev = p;
    }
    if (strlen(D_800BFB50[id]) < 8)
    {
        func_80062D60(o, D_800BFB50[id], D_800CCC54, 0);
    }
    else
    {
        func_80062D60(o, D_800BFB50[id] + 1, D_800CCC54, 0);
    }
    o->f80 = *(s32 *)((u8 *)D_800CDC9C + 0x60);
    if (func_800A2760(o->id) != 0)
    {
        *(s16 *)((u8 *)D_800CDC9C + 0x16E) = o->id + 1;
    }
    func_8009B3A0();
    return o;
}

s32 func_8003AC8C(s32 unused, s32 ret, MATRIX *out)
{
    MATRIX mm[2];
    u8 *w;

    if (*(s32 *)((u8 *)D_800CDC9C + 0x60) >= 0x14)
    {
        func_800618E0();
        func_8003B468();
    }
    w = (u8 *)D_800CDC9C;
    D_801F85D8.m[0][0] = *(u16 *)(w + 0xE0);
    D_801F85DE = *(u16 *)(w + 0xE2);
    D_801F85E4 = *(u16 *)(w + 0xE4);
    D_801F85DA = *(u16 *)(w + 0xE6);
    D_801F85E0 = *(u16 *)(w + 0xE8);
    D_801F85E6 = *(u16 *)(w + 0xEA);
    D_801F85DC = *(u16 *)(w + 0xEC);
    D_801F85E2 = *(u16 *)(w + 0xEE);
    D_801F85E8 = *(u16 *)(w + 0xF0);
    SetLightMatrix(&D_800D4148);
    SetColorMatrix(&D_801F85D8);
    RotMatrixYXZ((SVECTOR *)((u8 *)D_800CDC9C + 0x3C), &mm[1]);
    ScaleMatrix(&mm[1], (VECTOR *)((u8 *)D_800CDC9C + 0x24));
    *out = mm[1];
    out->m[0][1] = mm[1].m[1][0];
    out->m[0][2] = mm[1].m[2][0];
    out->m[1][2] = mm[1].m[2][1];
    out->m[1][0] = mm[1].m[0][1];
    out->m[2][0] = mm[1].m[0][2];
    out->m[2][1] = mm[1].m[1][2];
    D_800BFC40.vx = 0;
    D_800BFC40.vy = 0;
    D_800BFC40.vz = 0;
    TransMatrix(out, &D_800BFC40);
    SetRotMatrix(out);
    SetTransMatrix(out);
#ifdef PLATFORM_PC
    w = (u8 *)D_800CDC9C;
    psx_tween_camera(out, *(s32 *)(w + 0x14), *(s32 *)(w + 0x18), *(s32 *)(w + 0x1C));
#endif
    return ret;
}

void func_8003AE68(void)
{
    Obj *o;
    s32 any;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dz;

    if (*(s32 *)((u8 *)D_800CDC9C + 0x60) < 0x1E || D_800CDC6C == NULL)
    {
        return;
    }
    if (((Obj *)D_800CDC6C)->f84 != 1 && *(s32 *)((u8 *)D_800CDC9C + 0x2E0) != 0)
    {
        return;
    }
    o = (Obj *)D_800CDC6C;
    while (o != NULL)
    {
        if (o->f84 == 0)
        {
            func_800516DC(0);
            func_80052A40();
            return;
        }
        o = o->next;
    }
    if (*(s32 *)((u8 *)D_800CDC9C + 0x194) == 0)
    {
        return;
    }
    o = (Obj *)D_800CDC6C;
    any = 0;
    if (o != NULL)
    {
        while (o != NULL)
        {
            if (o->f84 == 2)
            {
                func_8003A018((Node *)o);
            }
            o = o->next;
        }
        o = (Obj *)D_800CDC6C;
        any = 0;
        while (o != NULL)
        {
            if (o->f84 != 0)
            {
                any = 1;
            }
            o = o->next;
        }
    }
    if (any == 0)
    {
        return;
    }
    if (((Obj *)D_800CDC6C)->next == NULL)
    {
        if (((Obj *)D_800CDC6C)->f84 == 1 && D_800CCD08 == 0)
        {
            for (i = 100; i < 150; i++)
            {
                VECTOR *pt;

                if ((D_801FBE88[i - 100].kind != 1 ||
                     strcmp(D_801FBE88[i - 100].nameA, D_800BFB50[((Obj *)D_800CDC6C)->id]) == 0) &&
                    (D_801FBE88[i - 100].kind != 2 ||
                     strcmp(D_801FBE88[i - 100].nameB, D_800BFB50[((Obj *)D_800CDC6C)->id]) == 0))
                {
                    pt = (VECTOR *)(i * 16 + (u32)((Obj *)D_800CDC6C)->f40);
                    if (pt->vx != 0 || pt->vz != 0)
                    {
                        u8 *pl = *(u8 **)((u8 *)D_800CDC9C + 0x54);
                        s32 rad;

                        dx = pt->vx - *(s32 *)(pl + 0x1F4);
                        dy = pt->vy - *(s32 *)(pl + 0x1F8);
                        dz = pt->vz - *(s32 *)(pl + 0x1FC);
                        rad = D_801FBE88[i - 100].radius;

                        if (abs(dx) <= rad && abs(dy) <= rad && abs(dz) <= rad &&
                            dx * dx + dy * dy + dz * dz < rad * rad && ((Obj *)D_800CDC6C)->f84 == 1 &&
                            strlen(D_801FBE88[i - 100].nameA) != 0 && strlen(D_801FBE88[i - 100].nameB) != 0)
                        {
                            s32 idA = func_80055888(D_801FBE88[i - 100].nameA);
                            s32 idB = func_80055888(D_801FBE88[i - 100].nameB);

                            if (((Obj *)D_800CDC6C)->id == idA || ((Obj *)D_800CDC6C)->id == idB)
                            {
                                Obj *loaded = func_8003AA70(((Obj *)D_800CDC6C)->id == idA ? idB : idA);

                                D_800CCA98 = i - 100;
                                func_80067FC4(loaded);
                            }
                        }
                    }
                }
            }
        }
    }
    else
    {
        o = ((Obj *)D_800CDC6C)->next;
        if (o->f84 != 0 && *(s32 *)((u8 *)D_800CDC9C + 0x318) == 0 && D_800CCD08 == 0)
        {
            for (i = 100; i < 150; i++)
            {
                VECTOR *pt;

                if (D_800CCD14 == 0)
                {
                    pt = (VECTOR *)(i * 16 + (u32)o->f40);
                    if ((pt->vx != 0 || pt->vz != 0) && func_8003A460(D_801FBE88[i - 100].nameA) != NULL &&
                        func_8003A460(D_801FBE88[i - 100].nameB) != NULL)
                    {
                        VECTOR *pt1 = (VECTOR *)(i * 16 + (u32)o->f40);
                        VECTOR *pt0;
                        u8 *pl = *(u8 **)((u8 *)D_800CDC9C + 0x54);
                        s32 px = *(s32 *)(pl + 0x1F4);
                        s32 py = *(s32 *)(pl + 0x1F8);
                        s32 pz = *(s32 *)(pl + 0x1FC);
                        s32 r;
                        s32 d1;
                        s32 d0;

                        dx = pt1->vx - px;
                        dy = pt1->vy - py;
                        dz = pt1->vz - pz;
                        d1 = dx * dx + dy * dy + dz * dz;
                        pt0 = (VECTOR *)(i * 16 + (u32)((Obj *)D_800CDC6C)->f40);
                        dx = pt0->vx - px;
                        dy = pt0->vy - py;
                        dz = pt0->vz - pz;
                        d0 = dx * dx + dy * dy + dz * dz;
                        r = D_801FBE88[i - 100].radius + 0x400;

                        if (d1 >= r * r && d0 >= r * r)
                        {
                            if (d1 < d0)
                            {
                                o = (Obj *)D_800CDC6C;
                            }
                            if (o->f84 > 0)
                            {
                                func_8003A018((Node *)o);
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_8003B468(void)
{
    u32 cur = D_800CDE80;
    u32 prev = D_800CDC08;
    u32 diff = cur ^ prev;
    u32 pressed = diff & cur;
    u32 released = diff & prev;
    PadMap *m;

    if (pressed != 0)
    {
        func_8006371C(0, 0x10002, pressed);
    }
    if (released != 0)
    {
        func_8006371C(0, 0x10014, pressed);
    }
    if (pressed & 0xF000)
    {
        func_8006371C(0, 0x10003, pressed);
    }
    if (released & 0xF000)
    {
        func_8006371C(0, 0x10015, released);
    }
    if (D_800BFC50[0].mask != 0)
    {
        m = D_800BFC50;
        do
        {
            if (pressed & m->mask)
            {
                func_8006371C(0, m->code, pressed);
            }
            if (released & m->mask)
            {
                func_8006371C(0, m->code + 0x12, released);
            }
            m++;
        } while (m->mask != 0);
    }
}

void func_8003B598(void)
{
}

Node *func_8003B5A0(s32 id)
{
    Node *n = D_800CDC6C;

    while (n != NULL)
    {
        if (n->id7C == id)
        {
            return n;
        }
        n = n->next;
    }
    return NULL;
}

s32 func_8003B5DC(s32 id)
{
    Node *n;

    if (id == 0)
    {
        return 0;
    }
    if (PS1_PTR(id))
    {
        for (n = D_800CDC6C; n != NULL; n = n->next)
        {
            if (n == (Node *)id)
            {
                return 1;
            }
        }
    }
    return func_8003B5A0(id) != NULL;
}

void func_8003B648(void)
{
    char buf[64];

    func_8009B540();
    D_800CCE04 = func_8003C79C(0x90, 0xC);
    D_800CDC2C = func_8003C79C(0x60, 6);
    D_800CCE08 = (s32)func_8003C79C(0x18, 0xC);
    D_800CDE4C = func_8003C79C(0x490, 0x14);
    D_800CCFD4 = func_8003C79C(0x4C, 0x28);
    D_800CCFD8 = func_8003C79C(0x6C, 0x32);
    D_800CCFDC = func_8003C79C(0x30, 0xA);
    D_800CCFE0 = func_8003C79C(0x4C, 0x28);
    D_800CD220 = func_8003C79C(0xC0, 0x18);
    D_800CD224 = func_8003C79C(0x4C, 0x50);
    D_800CCC84 = func_8003C79C(0x30, 0xA);
    D_800CCC80 = func_8003C79C(0xC, 0x19);
    D_800CD2E4 = func_8003C79C(0x64, 0x18);
    D_800CDF04 = func_8003C79C(0x130, 2);
    D_800CDC94 = func_8003C79C(0x1450, 2);
    D_800CDD0C = func_8003C79C(0x34, 0x14);
}

void func_8003B798(void)
{
    D_800CDD9C = func_8003C79C(func_80079614(), 2);
    D_800CDE48 = func_8003C79C(func_80079770(), 1);
}

/* Initialised data (.data) of this file. */
extern char X_800CCAB0[];
extern char X_800CCAB8[];
extern char X_800CCAC0[];
extern char X_800CCAC8[];
extern char X_800CCAD0[];
extern char X_800CCAD8[];
extern char X_800CCAE0[];
extern char X_800CCAE8[];
extern char X_800CCAF4[];
extern char X_800CCAFC[];
extern char X_800CCB04[];
extern char X_800CCB0C[];
extern char X_800CCB14[];
extern char X_800CCB1C[];
extern char X_800CCB24[];
extern char X_800CCB2C[];
extern char X_800CCB34[];
extern char X_800CCB3C[];
extern char X_800CCB44[];
extern char X_800CCB4C[];
extern char X_800CCB54[];
extern char X_800CCB5C[];
extern char X_800CCB64[];
extern char X_800CCB6C[];
extern char X_800CCB74[];
extern char X_800CCB7C[];
extern char X_800CCB84[];
extern char X_800CCB8C[];
extern char X_800CCB94[];
extern char X_800CCB9C[];
extern char X_800CCBA4[];
extern char X_800CCBAC[];
extern char X_800CCBB4[];
extern char X_800CCBBC[];
extern char X_800CCBC4[];
extern char X_800CCBCC[];

char *D_800BFB2C[9] = {X_800CCAE8, X_800CCAE0, X_800CCAD8, X_800CCAD0, X_800CCAC8,
                       X_800CCAC0, X_800CCAB8, X_800CCAB0, 0};
char *D_800BFB50[51] = {X_800CCAE0,
                        X_800CCAD8,
                        X_800CCAD0,
                        X_800CCB8C,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB7C,
                        (char *)D_8003480C[10],
                        (char *)D_8003480C[9],
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB74,
                        X_800CCB84,
                        X_800CCB6C,
                        X_800CCB64,
                        X_800CCB84,
                        X_800CCB5C,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB54,
                        X_800CCB84,
                        X_800CCB4C,
                        X_800CCB44,
                        (char *)D_8003480C[8],
                        (char *)D_8003480C[7],
                        (char *)D_8003480C[6],
                        (char *)D_8003480C[5],
                        (char *)D_8003480C[4],
                        X_800CCB3C,
                        X_800CCB34,
                        (char *)D_8003480C[3],
                        X_800CCB84,
                        X_800CCB2C,
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB24,
                        X_800CCB1C,
                        X_800CCB14,
                        (char *)D_8003480C[2],
                        (char *)D_8003480C[1],
                        X_800CCB84,
                        X_800CCB84,
                        X_800CCB0C,
                        X_800CCB04,
                        X_800CCAFC,
                        (char *)D_8003480C[0],
                        X_800CCAF4,
                        (char *)D_80034800,
                        0};
char *D_800BFC1C[13] = {X_800CCBCC, X_800CCBC4, X_800CCBBC, X_800CCBB4, X_800CCBAC, X_800CCBA4, X_800CCB9C,
                        X_800CCB94, 0,          0,          0,          0,          0};
PadMap D_800BFC50[14] = {
    {0x8000, 0x10006}, {0x1000, 0x10008}, {0x4000, 0x10009}, {0x2000, 0x10007}, {0x0010, 0x1000B},
    {0x0040, 0x1000D}, {0x0080, 0x1000A}, {0x0020, 0x1000C}, {0x0100, 0x1000E}, {0x0800, 0x1000F},
    {0x0004, 0x10010}, {0x0008, 0x10012}, {0x0001, 0x10011}, {0x0002, 0x10013},
};
s32 D_800BFCC0[6] = {0, 100, 100, 0x646464, 0, 36};
