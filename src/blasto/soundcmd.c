/*
 * soundcmd.c: script commands that play sounds.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "soundcmd.h"

s16 D_800CD72E;

s32 D_800CD6E0;

s32 D_800CD8D4;

s32 D_800CD6F8;

s32 D_800CD7F0;

s32 D_800CD6DC;

s32 D_800CD7FC;

s32 D_800CD800;

s32 D_800CD804;

s32 D_800CD6F0;

s32 D_800CD758;

void func_80098ED4(s32 a, s32 b)
{
    s32 s0;
    s32 s1 = 0;
    s16 snd;
    s32 r;
    Outer *ctx;

    if (D_800CD6DC != 0 && D_800CD150 != 0)
    {
        return;
    }
    r = D_800CCD08;
    D_800CD6DC = 0;
    if (r != 0)
    {
        return;
    }
    ctx = D_800CDC9C;
    if (*(s16 *)((u8 *)ctx + 0x4E0) != 0 || *(s32 *)((u8 *)ctx + 0x328) != 0 || ctx->unk90 == 4 || D_800CD6C4 != 0)
    {
        return;
    }
    if (b > 0)
    {
        if (a == 0xC || a == 0x65)
        {
            if (a == 0x65)
            {
                snd = 0x23;
                s0 = 5;
            }
            else
            {
                snd = (rand() & 1) ? 0x22 : 0x23;
                s0 = 0xA;
            }
            if (func_80078480(s0, 0x6D646C67, &snd, 1, 0, 0, 0, 1, 0, 0, 0, 0x7F, 0) != -1)
            {
                D_800CD6F0 = D_800CDC9C->frame;
                s0 = 0;
            }
            else if ((u32)(D_800CDC9C->frame - D_800CD6F0) >= 0x5B)
            {
                s1 = 1;
                s0 = 1;
            }
        }
        else
        {
            s0 = 1;
        }
        if (s0 != 0)
        {
            if (D_800CDC9C->unk54->unk3E4 >= 0xFA1)
            {
                if (func_80078480(0x14, 0x6D646C67, D_800C4974, 5, &D_800CD6E8, 0, 0, 1, 0, 0, 0, 0x7F, 0) != -1)
                {
                    s0 = 0;
                }
            }
            if (s0 != 0)
            {
                func_80078824(2, 0x31306462, D_800C4968, 6, &D_800CD6E4, s1, 0);
                D_800CD6E0 = D_800CDC9C->frame + 0x19;
            }
        }
    }
    else
    {
        if (func_80097FE0() != 0)
        {
            func_80097F9C();
        }
        func_80078480(1, 0x6D646C67, D_800C4980, 5, &D_800CD6EC, 0, 1, 1, 0, 0, 0, 0x7F, -100);
        D_800CD6DC = 1;
    }
}

s32 func_800991C0(void)
{
    func_80098ED4(ARG(0), D_800CDC9C->unk54->unk3E4);
    return 2;
}

void func_800991F8(void)
{
    if (func_80078480(1, 0x6D646C67, D_800C498C, 6, &D_800CD6F4, 0, 1, 1, 0, 0, 0, 0x7F, -100) != -1)
    {
        D_800CD6F8 = 1;
    }
}

s16 D_800CD72C;
s32 D_800CD728;
extern u8 D_800C49B4[];
extern u8 D_800C49A8[];
extern u8 D_800C4998[];
extern u8 D_800C49C4[];
extern u8 D_800C49D0[];
extern u8 D_800CD710[];
extern u8 D_800CD71C[];
extern u8 D_800CD704;
extern u8 D_800CD700;
extern u8 D_800CD6FC;
extern u8 D_800CD70C;
extern u8 D_800CD708;
extern u8 D_800CD718;
extern u8 D_800CD724;

void func_8009927C(s32 a)
{
    s16 snd;

    if (D_800CDC9C->unk90 == 4 || D_800CD6E0 > D_800CDC9C->frame)
    {
        return;
    }
    D_800CD6DC = 0;
    switch (a)
    {
        case 1:
            func_80078480(2, 0x6D646C67, D_800C49B4, 7, &D_800CD704, 0, 0, 1, 0, 0, 0, 0x7F, 1);
            break;
        case 5:
            if (D_800CD72C == 0)
            {
                D_800CD72C = 1;
                func_80073360(0x6D646C67, 0x4A, 0x7F, 0, 0, 1);
            }
            break;
        case 3:
            func_80078480(2, 0x6D646C67, D_800C49A8, 6, &D_800CD700, 0, 0, 1, 0, 0, 0, 0x7F, 1);
            break;
        case 2:
        case 4:
        case 7:
            func_80078480(2, 0x6D646C67, D_800C4998, 8, &D_800CD6FC, 0, 0, 1, 0, 0, 0, 0x7F, 1);
            break;
        case 19:
            if (D_800CDC9C->unk54->unk3E4 < 1500)
            {
                func_80078480(1, 0x6D646C67, D_800CD710, 3, &D_800CD70C, 0, 1, 1, 0, 0, 0, 0x7F, 1);
            }
            else
            {
                func_80078480(3, 0x6D646C67, D_800C49C4, 5, &D_800CD708, 0, 0, 1, 0, 0, 0, 0x7F, 1);
            }
            break;
        case 20:
            if (D_800CDC9C->unk54->unk3E4 < 1500 && D_800CDC9C->unk4E2 < 2)
            {
                func_80078480(2, 0x6D646C67, D_800CD710, 3, &D_800CD70C, 0, 1, 1, 0, 0, 0, 0x7F, 1);
            }
            else
            {
                func_80078480(3, 0x6D646C67, D_800CD71C, 4, &D_800CD718, 0, 0, 1, 0, 0, 0, 0x7F, 1);
            }
            break;
        case 22:
            func_80078480(1, 0x6D646C67, D_800CD71C, 4, &D_800CD718, 0, 1, 1, 0, 0, 0, 0x7F, 1);
            break;
        case 23:
            if (D_800CD728 == 0)
            {
                snd = 0x109;
                D_800CD728 = func_80078480(1, 0x6D646C67, &snd, 1, 0, 0, 1, 1, 0, 0, 0, 0x7F, 1) + 1;
            }
            else
            {
                func_80078480(2, 0x6D646C67, D_800C49D0, 5, &D_800CD724, 0, 1, 1, 0, 0, 0, 0x7F, 1);
            }
            break;
    }
}

s32 func_800995C4(void)
{
    if (D_800CD72E == 0 && D_800CDC9C->unk90 != 4 && D_800CD6E0 < D_800CDC9C->frame)
    {
        D_800CD72E = 1;
        func_80073360(0x6D646C67, 0x4B, 0x7F, 0, 0, 1);
    }
    return 2;
}

s32 func_80099640(void)
{
    func_80099670(ARG(0), D_800CDC64 - 1);
    return 2;
}

#define NAME(o) MODEL_NAME(*(char **)((u8 *)(o) + 0x64))
void func_80099670(s32 a, Hdr16 *o)
{
    s32 n;
    s32 m;

    if (D_800CDC9C->unk90 == 4)
    {
        return;
    }
    if (D_800CD6E0 > D_800CDC9C->frame && (u32)(a + 4) >= 2)
    {
        return;
    }
    m = *(s32 *)((u8 *)o + 0x110);
    D_800CD6DC = 0;
    n = 0;
    if (m != 2 && !(*(s32 *)((u8 *)o + 0xC8) & 0x200))
    {
        return;
    }
    func_8009B3A0();
    if ((u32)(a + 4) >= 2 && strcmp(NAME(o), D_800CD764) == 0)
    {
        return;
    }
    switch (a)
    {
        case -3:
            if (strncmp(NAME(o), D_800CD76C, 4) == 0 || strcmp(NAME(o), D_800CD774) == 0 ||
                strncmp(NAME(o), D_800CD77C, 4) == 0)
            {
                n = 0x3F;
            }
            else if (strncmp(NAME(o), D_800CD784, 4) == 0)
            {
                n = 0xF;
            }
        case -4:
            if (strncmp(NAME(o), D_800CD76C, 4) == 0 || strcmp(NAME(o), D_800CD774) == 0 ||
                strncmp(NAME(o), D_800CD77C, 4) == 0)
            {
                func_80078480(1, 0x6D646C67, D_800C4A44, 0x11, D_800CD748, n, 1, 0, *(s32 *)((u8 *)o + 0x1F4),
                              *(s32 *)((u8 *)o + 0x1F8), *(s32 *)((u8 *)o + 0x1FC), 0x7F, 0);
            }
            else if (strncmp(NAME(o), D_800CD78C, 3) == 0)
            {
                func_80078480(1, 0x6D646C67, D_800C4A68, 7, D_800CD74C, n, 1, 0, *(s32 *)((u8 *)o + 0x1F4),
                              *(s32 *)((u8 *)o + 0x1F8), *(s32 *)((u8 *)o + 0x1FC), 0x64, 0);
            }
            else if (strncmp(NAME(o), D_800CD790, 4) == 0)
            {
                func_80078480(1, 0x6D646C67, D_800C4A78, 0xB, D_800CD750, n, 1, 0, *(s32 *)((u8 *)o + 0x1F4),
                              *(s32 *)((u8 *)o + 0x1F8), *(s32 *)((u8 *)o + 0x1FC), 0x6E, 0);
            }
            else if (strncmp(NAME(o), D_800CD784, 4) == 0)
            {
                func_80078480(1, 0x6D646C67, D_800C4A90, 0xB, D_800CD754, n, 1, 0, *(s32 *)((u8 *)o + 0x1F4),
                              *(s32 *)((u8 *)o + 0x1F8), *(s32 *)((u8 *)o + 0x1FC), 0x78, 0);
            }
            return;
        case -2:
            func_80078480(D_800CD12C < 2 ? 4 : 9, 0x6D646C67, D_800C4A2C, 0xB, D_800CD738, 0, 0, 1, 0, 0, 0, 0x7F, 0);
            return;
        case -5:
            if (D_800CD758 == 7)
            {
                return;
            }
            func_80078480(0x14, 0x6D646C67, D_800CD75C, 3, &D_800CD758, 0, 0, 1, 0, 0, 0, 0x7F, 0);
            return;
        case 3:
            if (strncmp(NAME(o), D_800CD798, 4) == 0 || strncmp(NAME(o), D_800CD7A0, 3) == 0 ||
                strcmp(NAME(o), D_800CD7A4) == 0 || strncmp(NAME(o), D_800CD7AC, 4) == 0 ||
                strncmp(NAME(o), D_800CD7B4, 4) == 0)
            {
                n = 3;
            }
            func_80078480(D_800CD12C < 2 ? 4 : 8, 0x6D646C67, D_800CD740, 4, D_800CD73C, n, 0, 1, 0, 0, 0, 0x7F, 0);
            return;
        case 6:
            n = 3;
            if (strncmp(NAME(o), D_800CD798, 4) == 0 || strcmp(NAME(o), D_800CD7A4) == 0 ||
                strncmp(NAME(o), D_800CD7B4, 4) == 0)
            {
                n = 4;
            }
            else if (strcmp(NAME(o), D_800CD7A0) == 0 || strncmp(NAME(o), D_800CD7AC, 4) == 0)
            {
                n = 5;
            }
            if (D_800CD12C < 2)
            {
                if (n != 0)
                {
                    n = D_800C4A14[n];
                }
                func_80078480(4, 0x6D646C67, D_800C4A04, 0xA, D_800CD734, n, 0, 1, 0, 0, 0, 0x7F, 0);
            }
            else
            {
                if (n != 0)
                {
                    n = D_800C49EC[n];
                }
                func_80078480(8, 0x6D646C67, D_800C49DC, 0xA, D_800CD730, n, 0, 1, 0, 0, 0, 0x7F, 0);
            }
            return;
        default:
            if (strncmp(NAME(o), D_800CD798, 4) == 0 || strncmp(NAME(o), D_800CD7BC, 4) == 0 ||
                strncmp(NAME(o), D_800CD7B4, 4) == 0)
            {
                n = 1;
            }
            else if (strcmp(NAME(o), D_800CD7A0) == 0 || strncmp(NAME(o), D_800CD7C4, 4) == 0 ||
                     strcmp(NAME(o), D_800CD7CC) == 0 || strcmp(NAME(o), D_800CD784) == 0 ||
                     strncmp(NAME(o), D_800CD7AC, 4) == 0)
            {
                n = 2;
            }
            if (D_800CD12C < 2)
            {
                if (n != 0)
                {
                    n = D_800C4A14[n];
                }
                func_80078480(4, 0x6D646C67, D_800C4A04, 0xA, D_800CD734, n, 0, 1, 0, 0, 0, 0x7F, 0);
            }
            else
            {
                if (n != 0)
                {
                    n = D_800C49EC[n];
                }
                func_80078480(8, 0x6D646C67, D_800C49DC, 0xA, D_800CD730, n, 0, 1, 0, 0, 0, 0x7F, 0);
            }
            return;
    }
}
#undef NAME

void func_80099DF8(void)
{
    s32 a;

    if (D_800CDC9C->unk90 != 4 && D_800CD6E0 <= D_800CDC9C->frame)
    {
        D_800CD6DC = 0;
        a = 0x1E;
        if (D_800CD12C == 0)
        {
            a = 0xA;
        }
        func_80078480(a, 0x6D646C67, D_800C4AA8, 5, D_800CD7D0, 0, 0, 1, 0, 0, 0, 0x7F, 0);
    }
}

s32 func_80099EA4(s32 arg)
{
    s32 r = 0;

    if (D_800CDC9C->unk90 == 4 || D_800CD6E0 > D_800CDC9C->frame)
    {
        return 0;
    }
    D_800CD6DC = 0;
    switch (arg)
    {
        case 1:
            r = func_80078480(1, 0x6D646C67, D_800C4AB4, 8, D_800CD7D4, 0, 1, 1, 0, 0, 0, 0x7F, 1);
            break;
        case 2:
            r = func_80078480(1, 0x6D646C67, D_800C4AC4, 0xE, D_800CD7D8, 0, 1, 1, 0, 0, 0, 0x7F, 1);
            break;
    }
    return r + 1;
}

s32 func_80099F84(void)
{
    func_80099EA4(ARG(0));
    return 2;
}

s32 func_80099FAC(void)
{
    s32 r;
    s32 op = ARG(0);
    s32 a = ARG(1);
    s32 b = ARG(2);
    s32 c = ARG(3);
    r = -1;
    if (op != 2)
    {
        if (op < 3)
        {
            goto done;
        }
        if (op != 3)
        {
            script->result = -1;
            return 2;
        }
    }
    else
    {
        func_80078480(1, 0x6D646C67, D_800C4AE0, 0x13, D_800CD7DC, 0, 1, 0, a, b, c, 0x46, 0);
    }
    r = func_80078480(1, 0x6D646C67, D_800CD7E4, 3, D_800CD7E0, 0, 1, 0, a, b, c, 0x46, 0);
done:
    script->result = r;
    return 2;
}

s32 func_8009A0D0(void)
{
    s32 a0 = ARG(0);
    s32 a1 = ARG(1);
    s32 a2 = ARG(2);
    s32 t = D_800CDC9C->frame;

    if (D_800CD7F0 + 0x2D < t || t < D_800CD7F0)
    {
        func_800789D4(3, 0x31306462, D_800C4B08, 6, D_800CD7EC, 0, a0, a1, a2);
        D_800CD7F0 = D_800CDC9C->frame;
    }
    return 2;
}

void func_8009A178(void)
{
    if (D_800CDC9C->unk90 != 4 && D_800CD6E0 <= D_800CDC9C->frame)
    {
        D_800CD6DC = 0;
        if ((D_800CD804 == 0 || D_800CDC9C->frame >= D_800CD804 + 0x4650) && D_800CD12C == 0 && D_800CD134 == 0 &&
            D_800CDC9C->frame <= D_800CD7FC + 0x3C && D_800CDC9C->frame >= D_800CD7FC)
        {
            if (++D_800CD800 >= 0xB)
            {
                if (func_80078480(0x1E, 0x6D646C67, D_800CD7F8, 2, D_800CD7F4, 0, 0, 1, 0, 0, 0, 0x7F, 0) != -1)
                {
                    D_800CD804 = D_800CDC9C->frame;
                }
                D_800CD800 = 0;
            }
        }
        else
        {
            D_800CD800 = 0;
        }
        D_800CD7FC = D_800CDC9C->frame;
    }
}

s32 func_8009A2D4(void)
{
    s32 a = ARG(0);
    s32 b = ARG(1);
    s32 c = ARG(2);
    s32 mode = ARG(3);

    if (mode == 0)
    {
        func_80078480(1, 0x6D646C67, &D_800CD880, 4, &D_800CD87C, 0, 1, 0, a, b, c, 0x8C, 1);
    }
    else if (mode == 1)
    {
        if (func_80097FE0() != 0)
        {
            func_80097F9C();
        }
        script->result = -1;
    }
    else
    {
        func_80078204((u8 *)(D_800CDC64 - 1), 0x31306C62, 0x3A);
    }
    return 2;
}

s32 func_8009A3B0(void)
{
    func_80078480(1, 0x6D646C67, &D_800CD8BC, 4, &D_800CD8B8, 0, 1, 0, ARG(0), ARG(1), ARG(2), 0xB1, 1);
    return 2;
}

s32 func_8009A430(void)
{
    func_80078480(1, 0x6D646C67, &D_800CD8C8, 2, &D_800CD8C4, 0, 1, 0, ARG(0), ARG(1), ARG(2), 0x64, 1);
    return 2;
}

/* Plays the sound for a game event, if the player faces the right way. */
#ifdef NON_MATCHING
#define SND_ABS(x) ((x) >= 0 ? (x) : -(x))

#define MDLG 0x6D646C67
#define CAND 0x63616E64

extern s32 D_800CD818;
extern s32 D_800CD81C;
extern s32 D_800CD83C;
extern s32 D_800CD88C;
extern s32 D_800CD890;
extern s32 D_800CD898;
extern s32 D_800CD8B4;
extern s16 D_800CD432;
extern s32 D_800CD150;
extern u8 D_800C4B14[];
extern u8 D_800C4B24[];
extern u8 D_800C4B30[];
extern u8 D_800C4B3C[];
extern u8 D_800C4B48[];
extern u8 D_800C4B58[];
extern u8 D_800C4B64[];
extern u8 D_800C4B70[];
extern u8 D_800CD808[];
extern u8 D_800CD80C[];
extern u8 D_800CD810[];
extern u8 D_800CD820[];
extern u8 D_800CD824[];
extern u8 D_800CD82C[];
extern u8 D_800CD830[];
extern u8 D_800CD834[];
extern u8 D_800CD840[];
extern u8 D_800CD844[];
extern u8 D_800CD848[];
extern u8 D_800CD84C[];
extern u8 D_800CD850[];
extern u8 D_800CD858[];
extern u8 D_800CD85C[];
extern u8 D_800CD860[];
extern u8 D_800CD864[];
extern u8 D_800CD868[];
extern u8 D_800CD870[];
extern u8 D_800CD874[];
extern u8 D_800CD878[];
extern u8 D_800CD888[];
extern u8 D_800CD894[];
extern u8 D_800CD89C[];
extern u8 D_800CD8A0[];
extern u8 D_800CD8A8[];
extern u8 D_800CD8AC[];
extern u8 D_800CD8B0[];
extern u8 D_800CD8CC[];
extern s32 func_80041810(s32 a, s32 b, s32 c);
extern void func_80097BDC(s32 a, s32 b);
extern void func_80076C68(u8 *a);
extern void func_80077780(s32 a);

/* Matches but for the block placement of the out-of-range early exit. */
s32 func_8009A4B0(s32 id, s32 angle)
{
    s16 snd;
    s32 r;

    r = -1;
    if (D_800CDC9C->unk90 == 4)
    {
        return -1;
    }
    D_800CD6DC = 0;
    if (SND_ABS(func_80041810(D_800CDC9C->unk54->unk23C.vy, angle, 0x1000)) >= 0x2BD)
    {
        r = -1;
    }
    else
    {
        switch (id)
        {
            case 0x32:
                r = func_80078480(1, MDLG, D_800C4B14, 7, D_800CD808, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x33:
                func_80097BDC(7, 1);
                r = func_80078480(1, MDLG, D_800CD810, 3, D_800CD80C, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                if (r != -1)
                {
                    D_800CD6DC = 1;
                }
                break;
            case 0x34:
                if (D_800CD818 == 0)
                {
                    snd = 0x94;
                    r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                    D_800CD818 = 1;
                }
                else
                {
                    func_8009B3A0();
                    if (D_800CD81C == 0 && D_800CD432 == 8)
                    {
                        r = func_80078480(1, MDLG, D_800CD824, 4, D_800CD820, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                        D_800CD81C = 1;
                    }
                }
                break;
            case 0x45:
                snd = 0x9C;
                r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x46:
                if (D_800CD890 >= 6)
                {
                    D_800CD890 = -15;
                    if (D_800CD88C < 2)
                    {
                        r = func_80078480(D_800CD88C * 4 + 1, MDLG, D_800CD894, 2, D_800CD888, 0, 1, 1, 0, 0, 0, 0x7F,
                                          1);
                        if (r != -1)
                        {
                            D_800CD88C++;
                        }
                    }
                    else
                    {
                        r = 1;
                    }
                }
                D_800CD890++;
                break;
            case 0x47:
                if (D_800CD898 != 0)
                {
                    r = 1;
                }
                else if (D_800CD88C == 0 && D_800CD890 == 0)
                {
                    r = 1;
                }
                else
                {
                    snd = 0x97;
                    r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                    if (r != -1)
                    {
                        D_800CD6DC = 1;
                        D_800CD898 = 1;
                    }
                }
                break;
            case 0x48:
                if (D_800CD8B4 != 0)
                {
                    r = 1;
                }
                else
                {
                    snd = 0xD2;
                    r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 0, 1, 0, 0, 0, 0x7F, 1);
                    if (r != -1)
                    {
                        D_800CD8B4 = 1;
                    }
                }
                break;
            case 0x35:
                r = func_80078480(1, MDLG, D_800C4B24, 5, D_800CD82C, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x36:
                if (D_800CD12C == 0)
                {
                    snd = 0xC5;
                    r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                }
                else
                {
                    r = -1;
                }
                break;
            case 0x37:
                snd = 0xC1;
                r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x43:
                r = func_80099EA4(3);
                break;
            case 0x38:
                snd = 0xC2;
                r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x39:
                if (D_800CD83C != 3)
                {
                    r = func_80078480(1, MDLG, D_800CD834, 3, D_800CD830, 0, 0, 1, 0, 0, 0, 0x7F, 1);
                    if (r != -1)
                    {
                        D_800CD83C++;
                    }
                }
                else
                {
                    r = 1;
                }
                break;
            case 0x3A:
                r = func_80078480(1, MDLG, D_800CD844, 2, D_800CD840, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x3B:
                r = func_80078480(1, MDLG, D_800C4B30, 5, D_800CD848, 0, 1, 1, 0, 0, 0, 0x7F, 0);
                break;
            case 0x3C:
                r = func_80078480(1, MDLG, D_800CD850, 4, D_800CD84C, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x3D:
                r = func_80078480(1, MDLG, D_800C4B3C, 5, D_800CD858, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x3E:
                r = func_80078480(1, MDLG, D_800CD860, 2, D_800CD85C, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x3F:
                r = func_80078480(1, MDLG, D_800CD868, 3, D_800CD864, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x40:
                if (D_800CD12C == 0)
                {
                    r = func_80078480(1, MDLG, D_800C4B58, 6, D_800CD874, 0, 0, 1, 0, 0, 0, 0x7F, 1);
                }
                break;
            case 0x44:
                r = func_80078480(7, MDLG, D_800C4B64, 5, D_800CD878, 0, 0, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x41:
                if (D_800CD12C == 0 && func_80099EA4(1) != 0)
                {
                    r = 1;
                }
                else
                {
                    r = -1;
                }
                break;
            case 0xC8:
                r = -1;
                func_800991F8();
                if (D_800CD6F8 != 0)
                {
                    r = 1;
                }
                break;
            case 0xCB:
                snd = (rand() & 1) ? 0xC6 : 0xC7;
                r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x4B:
                snd = 0x14A;
                r = func_80078480(1, MDLG, &snd, 1, NULL, 0, 1, 0, D_800CDC9C->unk54->unk1F4, D_800CDC9C->unk54->unk1F8,
                                  D_800CDC9C->unk54->unk1FC, 0x46, 1);
                break;
            case 0x42:
                if (D_800CD6F8 != 0)
                {
                    D_800CD6F8 = 0;
                    r = 1;
                }
                else
                {
                    r = func_80078480(1, MDLG, D_800C4B48, 7, D_800CD870, 0, 1, 1, 0, 0, 0, 0x46, -101);
                }
                break;
            case 0x49:
                r = func_80078480(1, MDLG, D_800CD8A0, 4, D_800CD89C, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x4C:
                r = func_80078480(1, MDLG, D_800C4B70, 5, D_800CD8A8, 0, 1, 1, 0, 0, 0, 0x7F, 1);
                break;
            case 0x4A:
                r = func_80078480(0x8C, MDLG, D_800CD8B0, 2, D_800CD8AC, 0, 0, 1, 0, 0, 0, 0x7F, 3);
                break;
            case 0x4D:
                snd = 4;
                r = func_80078480(1, CAND, &snd, 1, NULL, 0, 1, 1, 0, 0, 0, 0x7F, 3);
                break;
            case 0x3E8:
                D_800CDC9C->unk2E0 = 1;
                D_800CDC9C->unk260 = 1;
                D_800CDC9C->unk2E4 = 7;
                r = 1;
                break;
            case 0x3E9:
                func_80077780(-1);
                r = 1;
                break;
            case 0x3EA:
                func_80076C68(D_800CD8CC);
                break;
            case 0x7D0:
                if (func_80097FE0() != 0 && D_800CD150 != 0)
                {
                    func_80097F9C();
                }
                break;
        }
    }
    return r;
}
#else
INCLUDE_ASM(BLASTO_ASM "/soundcmd", func_8009A4B0);
#endif

s32 func_8009B274(void)
{
    script->result = func_8009A4B0(ARG(0), ARG(1));
    return 2;
}

void func_8009B2A8(void)
{
    s32 i;

    if (func_80097FE0() == 0)
    {
        i = func_80078B90(5, &D_800CD8D4, 0);
        func_80073360(0x6D646C67, D_800C4B7C[i], 0x7F, 0, 0, 0);
        D_800CD8D4 |= 1 << i;
    }
}

void func_8009B328(s32 i)
{
    if (i < 10)
    {
        if (func_80097FE0() != 0)
        {
            func_80097F9C();
        }
        func_80073360(0x6D646C67, D_800C4B88[i], 0x7F, 0, 0, 0);
    }
}

/* Initialised data (.data) of this file. */

u8 D_800C4968[12] = {4, 0, 0, 0, 1, 0, 2, 0, 3, 0, 5, 0};
u8 D_800C4974[12] = {0x18, 0, 0x19, 0, 0x1A, 0, 0x1B, 0, 0x1C, 0, 0, 0};
u8 D_800C4980[12] = {0x1D, 0, 0x1E, 0, 0x1F, 0, 0x20, 0, 0x21, 0, 0, 0};
u8 D_800C498C[12] = {0xB, 1, 0xC, 1, 0xD, 1, 0xE, 1, 0xF, 1, 0x10, 1};
u8 D_800C4998[16] = {0x24, 0, 0x25, 0, 0x26, 0, 0x27, 0, 0x28, 0, 0x29, 0, 0x2A, 0, 0x2B, 0};
u8 D_800C49A8[12] = {0x2C, 0, 0x2D, 0, 0x2E, 0, 0x2F, 0, 0x30, 0, 0x31, 0};
u8 D_800C49B4[16] = {0x32, 0, 0x33, 0, 0x34, 0, 0x35, 0, 0x36, 0, 0x37, 0, 0x38, 0, 0, 0};
u8 D_800C49C4[12] = {0x39, 0, 0x3A, 0, 0x3B, 0, 0x3C, 0, 0x3D, 0, 0, 0};
u8 D_800C49D0[12] = {0x45, 0, 0x46, 0, 0x47, 0, 0x48, 0, 0x49, 0, 0, 0};
u8 D_800C49DC[16] = {0x4C, 0, 0x4D, 0, 0x4E, 0, 0x4F, 0, 0x50, 0, 0x51, 0, 0x52, 0, 0x53, 0};
s32 D_800C49EC[6] = {17236052, 31, 151, 0, 31, 31};
u8 D_800C4A04[16] = {0x55, 0, 0x56, 0, 0x57, 0, 0x58, 0, 0x59, 0, 0x5A, 0, 0x5B, 0, 0x5C, 0};
s32 D_800C4A14[6] = {6160477, 67, 81, 99, 99, 99};
u8 D_800C4A2C[24] = {0x5F, 0, 0x60, 0, 0x61, 0, 0x62, 0, 0x63, 0, 0x64, 0, 0x65, 0, 0x66, 0, 0x67, 0, 6, 1, 8, 1, 0, 0};
u8 D_800C4A44[36] = {0x40, 1, 0x41, 1, 0x42, 1, 0x43, 1, 0x44, 1, 0x45, 1, 0x35, 1, 0x36, 1, 0x37, 1,
                     0x38, 1, 0x39, 1, 0x3A, 1, 0x3B, 1, 0x3C, 1, 0x3D, 1, 0x3E, 1, 0x3F, 1, 0,    0};
u8 D_800C4A68[16] = {0x28, 1, 0x29, 1, 0x23, 1, 0x24, 1, 0x25, 1, 0x26, 1, 0x27, 1, 0, 0};
u8 D_800C4A78[24] = {0x2A, 1, 0x2B, 1, 0x2C, 1, 0x2D, 1, 0x2E, 1, 0x2F, 1,
                     0x30, 1, 0x31, 1, 0x32, 1, 0x33, 1, 0x34, 1, 0,    0};
u8 D_800C4A90[24] = {0x1F, 1, 0x20, 1, 0x21, 1, 0x22, 1, 0x18, 1, 0x19, 1,
                     0x1A, 1, 0x1B, 1, 0x1C, 1, 0x1D, 1, 0x1E, 1, 0,    0};
u8 D_800C4AA8[12] = {0x6C, 0, 0x6D, 0, 0x6E, 0, 0x6F, 0, 0x70, 0, 0, 0};
u8 D_800C4AB4[16] = {0x71, 0, 0x72, 0, 0x73, 0, 0x74, 0, 0x75, 0, 0x76, 0, 0x77, 0, 0x78, 0};
u8 D_800C4AC4[28] = {0x79, 0, 0x7A, 0, 0x7B, 0, 0x7C, 0, 0x7D, 0, 0x7E, 0, 0x7F, 0,
                     0x80, 0, 0x81, 0, 0x82, 0, 0x83, 0, 0x84, 0, 0x85, 0, 0x86, 0};
u8 D_800C4AE0[40] = {0,   0, 1,   0, 2,   0, 3,   0, 4,   0, 5,   0, 6,    0, 7,    0, 8,    0, 9, 0,
                     0xA, 0, 0xB, 0, 0xC, 0, 0xD, 0, 0xE, 0, 0xF, 0, 0x10, 0, 0x11, 0, 0x12, 0, 0, 0};
u8 D_800C4B08[12] = {7, 0, 8, 0, 9, 0, 0xA, 0, 0xB, 0, 0xC, 0};
u8 D_800C4B14[16] = {0x89, 0, 0x8A, 0, 0x8B, 0, 0x8C, 0, 0x8D, 0, 0x8E, 0, 0x8F, 0, 0, 0};
u8 D_800C4B24[12] = {0x9D, 0, 0x9E, 0, 0x9F, 0, 0xA0, 0, 0xA1, 0, 0, 0};
u8 D_800C4B30[12] = {0xA9, 0, 0xAA, 0, 0xAB, 0, 0xAC, 0, 0xAD, 0, 0, 0};
u8 D_800C4B3C[12] = {0xB1, 0, 0xB2, 0, 0xB3, 0, 0xB4, 0, 0xB5, 0, 0, 0};
u8 D_800C4B48[16] = {0x11, 1, 0x12, 1, 0x13, 1, 0x14, 1, 0x15, 1, 0x16, 1, 0x17, 1, 0, 0};
u8 D_800C4B58[12] = {0xBB, 0, 0xBC, 0, 0xBD, 0, 0xBE, 0, 0xBF, 0, 0xC0, 0};
u8 D_800C4B64[12] = {0xCA, 0, 0xCB, 0, 0xCC, 0, 0xCD, 0, 0xCE, 0, 0, 0};
u8 D_800C4B70[12] = {0xF4, 0, 0xF5, 0, 0xF6, 0, 0xF8, 0, 0xEF, 0, 0, 0};
s16 D_800C4B7C[6] = {103, 262, 84, 48, 101, 0};
