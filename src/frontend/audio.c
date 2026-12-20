/*
 * audio.c: the music system (sequences, .SEP channels, VAB transfer).
 */

#include "audio.h"
#include <rand.h>
#include "../engine/heap.h"
#include "../engine/script.h"
#include "cd.h"
#include "lfs.h"
#include "main.h"
#include "math.h"
#include "sound.h"
#include "soundsys.h"
#include "texture.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

s32 D_80083CE0; /* sbss; defined by the data blob, COMMON keeps %gp_rel */
s32 D_80083C0C; /* likewise */
s32 D_80083C5C;
s16 D_80083682; /* COMMON; sound.c holds the definition */
s32 D_80083C74; /* sbss, like the above */
s32 D_80083CDC;
s32 D_80083B08;
s32 D_80083B0C;
s32 D_80083B10;
s32 D_80083B14;
s32 D_80083B18;
s32 D_80083B1C;
s32 D_80083B20;
s32 D_80083B24;
s32 D_80083CE8; /* sbss, like the above */

/* Fixed argument slots of the script being executed. */
#define SCRIPT_ARG0  (*(s32 *)SCRATCHPAD_ADDR(0x8))
#define SCRIPT_STR0  ((char *)SCRATCHPAD_ADDR(0xC))
#define SCRIPT_ARG1  (*(s16 *)SCRATCHPAD_ADDR(0x24))
#define SCRIPT_UARG1 (*(u8 *)SCRATCHPAD_ADDR(0x24))

/* String literals of this file, in address order. */
const char D_80035614[16] = "XA\\CANNED.XH";
const char D_80035624[16] = "XA\\MAINDIAG.XH";
const char D_80035634[44] = "InitSoundLevel: sorry... level not found!\n";
const char D_80035660[16] = "LEVEL1\\AUDIO\\";
const char D_80035670[44] = "Error: couldn't load combined SFX files!\n";
const char D_8003569C[40] = "Error: couldn't load the XA header!\n";
const char D_800356C4[20] = "LEVEL1\\AUDIO\\%s.MMD";
const char D_800356D8[12] = "%s%s.VHB";
const char D_800356E4[12] = "%s%s.MMD";
const char D_800356F0[44] = "Audio header too large to load in 1 chunk!\n";
const char D_8003571C[24] = "ERROR:MMD not loaded\n";
const char D_80035734[12] = "%c%c%c%c%s";
const char D_80035740[20] = "LEVEL1\\AUDIO\\%s.VH";

/* Small data owned by this file, in address order. */
char D_800835E8[8] = "audio.c";
s32 D_800835F0 = 0;
s32 D_800835F4 = 0;
s32 D_800835F8 = 0;
s32 D_800835FC = 0;
s32 D_80083600 = 0;
s32 D_80083604 = 0;
s32 D_80083608 = 0;
s32 D_8008360C = 0;
s32 D_80083610 = 0;
s32 D_80083614 = 0xB4;
s32 D_80083618 = 0x258;
s32 D_8008361C = 0xA;
u8 D_80083620 = 0;
u8 D_80083621 = 0;
u8 D_80083622 = 0;
u8 D_80083623 = 0;
s32 D_80083624 = 0;
const char *D_80083628[2] = {D_80035624, D_80035614};
s32 D_80083630 = 0;
s32 D_80083634 = 0;
s32 D_80083638 = -1;
s32 D_8008363C = -1;
s32 D_80083640 = 0;
s32 D_80083644 = 0;
char D_80083648[8] = ".VHB";
char D_80083650[8] = "%s%s";
char D_80083658[4] = ".VH";
char D_8008365C[4] = "am";
char D_80083660[4] = "en";

void func_8004C09C(s32 a, s16 b)
{
    u8 *e = (u8 *)(b * 24 + *(s32 *)(a + 4));
    s32 r;

    if ((*(u16 *)e & 0x1F) == 1)
    {
        r = (s32)func_8004BF14(4, a, b);
        if (r != 0)
        {
            e[9] = *(u16 *)(r + 0x10);
            func_8004C040((SndChan *)r);
        }
        r = (s32)func_8004BF14(3, a, b);
        if (r != 0)
        {
            *(s16 *)(e + 0xA) = *(u16 *)(r + 0x10);
            func_8004C040((SndChan *)r);
        }
        r = (s32)func_8004BF14(0, a, b);
        if (r != 0)
        {
            e[7] = *(u16 *)(r + 0x10) >> 8;
            e[8] = *(u16 *)(r + 0x10);
            func_8004C040((SndChan *)r);
        }
    }
}
void func_8004C184(void)
{
    func_80046B20(1);
}
void func_8004C1A4(s32 song)
{
    s32 i;
    s32 j;
    s32 found;
    s32 n;
    s32 r;

    if (D_80079CB0[0] != 0)
    {
        D_80079CC4 = 1;
        D_80079CC8 = song;
        return;
    }
    if (D_80079C94 != 0)
    {
        D_80083634 = song;
        return;
    }
    D_80083634 = 0;
    D_80079CB0[1] = song;
    D_80083620 = 0;
    if (song == -1)
    {
        func_8003DCB0((char *)D_80035634);
        return;
    }
    func_8004B3DC();
    if (D_80083638 != -1)
    {
        for (i = 0; i < D_80079CCC[D_80083638].count; i++)
        {
            found = 0;
            for (j = 0; j < D_80079CCC[D_80079CB0[1]].count; j++)
            {
                if (D_80079CCC[D_80083638].ids[i] == D_80079CCC[D_80079CB0[1]].ids[j])
                {
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                r = func_8004F320(D_80079CCC[D_80083638].ids[i]);
                if (r >= 0)
                {
                    if (D_80079C74[r] != 0)
                    {
                        func_80047BE4((VabWork *)D_80079C74[r]);
                        func_80054944(D_80083C74, (s32)D_80079C74[r]);
                        D_80079C74[r] = 0;
                    }
                }
            }
        }
        D_80083CDC = 0;
        for (i = 0; i < D_80079CCC[D_80079CB0[1]].count; i++)
        {
            found = 0;
            for (j = 0; j < D_80079CCC[D_80083638].count; j++)
            {
                if (D_80079CCC[D_80083638].ids[j] == D_80079CCC[D_80079CB0[1]].ids[i])
                {
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                D_801BA4C0[D_80083CDC++] = D_80079CCC[D_80079CB0[1]].ids[i];
            }
        }
    }
    else
    {
        D_80083CDC = n = D_80079CCC[D_80079CB0[1]].count;
        for (i = 0; i < D_80083CDC; i++)
        {
            D_801BA4C0[i] = D_80079CCC[D_80079CB0[1]].ids[i];
        }
    }
    if (D_80083CDC != 0)
    {
        D_80079CB0[0] = 1;
        func_8004CB00(0, 0);
    }
}

/* Plays the song whose .VH name matches `name`. */
void func_8004C5A0(char *name)
{
    func_8004C1A4(func_8004F26C(name));
}

void func_8004C5C8(s32 base, s32 *req)
{
    char name[0x40];
    char path[0x40];
    s32 kind = req[0];
    s32 data;
    s32 size;
    s32 off;
    s32 slot;

    if (base != 0)
    {
        data = base + req[5];
    }
    else
    {
        data = 0;
    }
    func_80054944(D_800836B4, (s32)req);
    switch (kind)
    {
        case 0:
            func_8004F368(D_801BA4BC[D_80083CDC], D_80083648, name);
            sprintf(path, D_80083650, D_80035660, name);
            size = func_80052B18((s32)path);
            func_8004F368(D_801BA4BC[D_80083CDC], D_80083658, name);
            sprintf(path, D_80083650, D_80035660, name);
            D_80083640 = D_80083CDC;
            size += func_80052B18((s32)path);
            D_80083644 = 0;
            D_80083B08 = func_8005E148(path);
            func_800525D8(path, func_8004CB00, 1, size + 0x400);
            break;
        case 1:
            if (data == 0)
            {
                func_8003DCB0((char *)D_80035670);
                D_80083CDC--;
                break;
            }
            func_8004F368(D_801BA4BC[D_80083CDC], D_80083658, name);
            sprintf(path, D_80083650, D_80035660, name);
            off = data + (func_8005E148(path) - D_80083B08) / 4 * 4;
            if (strncmp(name, D_8008365C, 2) == 0 || strncmp(name, D_80083660, 2) == 0)
            {
                D_80079CB8[0] = func_800548D4(D_80083C74);
            }
            else
            {
                D_80079CB8[0] = (s32)func_8003DAC8(func_80052B18((s32)path), 0, 1);
            }
            func_8003D9C4((void *)D_80079CB8[0], (void *)off, func_80052B18((s32)path));
            func_8004F368(D_801BA4BC[D_80083CDC], D_80083648, name);
            sprintf(path, D_80083650, D_80035660, name);
            off = data + (func_8005E148(path) - D_80083B08) / 4 * 4;
            D_80079CBC = base;
            slot = func_8004F2E8();
            func_80047234((s32)func_8004CB00, 0, 3);
            D_80079C74[slot] = (s32 *)func_80046E98(D_80079CB8[0], off);
            break;
        case 3:
            func_8003DB38((void *)D_80079CBC);
            D_80083CDC--;
            break;
        case 4:
            if (data == 0)
            {
                func_8003DCB0((char *)D_8003569C);
            }
            else
            {
                D_80083BE8[D_80083644] = (s32)func_80047248((void *)data);
            }
            D_80083644++;
            break;
    }
    if (D_80083640 != D_80083CDC && D_80083CDC > 0)
    {
        func_8004CB00(0, 0);
    }
    if (D_80083CDC == 0)
    {
        if (D_80083644 < 2 && D_80083BE8[D_80083644] == 0)
        {
            func_80052688((char *)D_80083628[D_80083644], func_8004CB00, 4, 0, (s32)D_80083664, 0x1B1, 0, 0, 0);
            return;
        }
        D_80083638 = D_80079CB4[0];
        func_80047410(D_80079D16[D_80083638 * 40], D_80079D18[D_80083638 * 40]);
        if (D_80079CB4[0] == 1)
        {
            SsSetSerialAttr(0, 1, 0);
        }
        else
        {
            SsSetSerialAttr(0, 1, 1);
        }
        D_80079CB0[0] = 0;
        if (D_80079CC4 != 0)
        {
            D_80079CC4 = 0;
            func_8004C1A4(D_80079CC8);
            func_8003D13C();
        }
        else if (D_80083630 != 0)
        {
            func_8004CC7C(D_80083630);
        }
    }
}

void func_8004CB00(s32 a, s32 b)
{
    void *e;
    s32 *p;

    p = (s32 *)func_800548D4(D_800836B4);
    e = D_800836E0;
    p[0] = b;
    p[5] = 0;
    if (e != 0)
    {
        p[5] = *(s32 *)((s32)e + 0x40);
    }
    func_800528E0((s32)func_8004C5C8, a, (s32)p);
}
void func_8004CB70(char *name)
{
    D_80079CA4 = 1;
    func_8004CBF8(name);
}

void func_8004CB9C(char *name)
{
    D_80079CA4 = 0;
    func_8004CBF8(name);
}
s32 func_8004CBC4(void)
{
    s32 a = SCRIPT_ARG0;

    D_80079CA4 = 1;
    func_8004CC7C(a);
    return 2;
}
void func_8004CBF8(char *name)
{
    s32 v;

    func_8003D13C();
    v = func_8004F26C(name);
    if (v == -1)
    {
        return;
    }
    if (v == D_8008363C)
    {
        if (D_80079CA4 == 1)
        {
            func_8004D754(-1);
        }
    }
    else
    {
        func_8003D13C();
        func_8004CC7C(v);
    }
}
void func_8004CC7C(s32 a)
{
    if (D_80079C94 != 0)
    {
        if (a != D_80079C98)
        {
            D_80079CA8[0] = 1;
            D_80079CAC = a;
            func_8003D13C();
        }
        return;
    }
    func_8004B3DC();
    if (D_80083C0C != 0)
    {
        func_800497D8();
        if (D_80083C5C != 0)
        {
            func_80047CC8((SfxEntry *)D_80083C5C);
        }
        if (strcmp((char *)&D_80079D08[D_8008363C], (char *)&D_80079D08[a]) != 0)
        {
            func_80047BE4((VabWork *)D_80083C0C);
            func_80054944(D_80083CE8, D_80083C0C);
            D_80083C0C = 0;
        }
    }
    D_80083C5C = 0;
    D_800835F8 = 1;
    D_800835FC = 0;
    D_8008363C = -1;
    if (D_80079CB0[0] != 0)
    {
        D_80083630 = a;
    }
    else
    {
        D_80079C94 = 1;
        D_80083630 = 0;
        D_80079C98 = a;
        func_8004D5C8(0, 0);
    }
}
void func_8004CDC0(void)
{
    char buf[0x40];

    if (D_800835F4 == 0)
    {
        s32 best = 0;
        char *p = (char *)D_80079CFC;

        for (; strcmp(p, D_8008366C) != 0; p += 0x50)
        {
            s32 v;

            sprintf(buf, (char *)D_800356C4, p);
            v = func_80052B18((s32)buf);
            if (best < v)
            {
                best = v;
            }
        }
        D_800835F4 = (s32)func_8003DAC8(best, 0, 1);
    }
}
static inline void func_8004CE5C_reset(void)
{
    D_80079CA8[0] = 0;
    D_80079C98 = D_80079CAC;
    func_8004D5C8(0, 0);
}

void func_8004CE5C(s32 base, s32 arg1)
{
    char vh[0x40];
    char vhb[0x40];
    char mmd[0x40];
    s32 left = 0;
    s32 seq = 0;
    s32 step = arg1;
    s32 data;
    s32 off;
    s32 h;

    func_8004CDC0();
    /* no-op: (u8)step >> 8 is always 0 */
    step |= (u8)step >> 8 & (u8)step;
    data = 0;
    if (base != 0)
    {
        data = base + D_80083CE0;
    }
    if (D_80083C0C != 0 && step == 0)
    {
        step = 99;
    }
    if (step == 0 && D_80079CA8[0] != 0)
    {
        D_80079CA8[0] = 0;
        D_80079C98 = D_80079CAC;
    }
    sprintf(vh, D_80083674, D_80035660, D_80079CCC[D_80079C98].vab);
    sprintf(vhb, (char *)D_800356D8, D_80035660, D_80079CCC[D_80079C98].vab);
    sprintf(mmd, (char *)D_800356E4, D_80035660, D_80079CCC[D_80079C98].mmd);
    switch (step)
    {
        case 0:
            D_80083B0C = func_8005E148(vh);
            D_80083B18 = func_80052B18((s32)vh) + func_80052B18((s32)vhb);
            if (func_80052B18((s32)vh) > 0x10000)
            {
                func_8003DC40((char *)D_800356F0);
                *(s32 *)-1 = 0;
            }
            h = func_80050AB4(vh, 0, 0, 1);
            D_80083B10 = h;
            if (h != 0)
            {
                D_80083B14 = D_80083B18;
                if (D_80083B14 > 0x10000)
                {
                    D_80083B14 = 0x10000;
                }
                D_80083B20 = 0;
                D_80083B1C = 0;
                func_80051A90(h, 0, D_80083B14, func_8004D574, 0, 1, 0, 0, 0, (s32)D_80083664, 0x29D, 0, 1);
            }
            break;
        case 1:
            if (D_80079CA8[0] != 0)
            {
                if (base != 0)
                {
                    func_8003DB38((void *)base);
                }
                func_8004CE5C_reset();
                break;
            }
            D_80079C9C = func_800548D4(D_80083CE8);
            seq = data + (func_8005E148(vh) - D_80083B0C) / 4 * 4;
            func_8003D9C4((void *)D_80079C9C, (void *)seq, func_80052B18((s32)vh));
            off = (func_8005E148(vhb) - D_80083B0C) / 4 * 4;
            seq = data + off;
            left = D_80083B14 - off;
            /* fallthrough */
        case 2:
            D_80079CA0 = base;
            D_80083B1C += D_80083B14;
            D_80083B18 -= D_80083B14;
            func_80047234((s32)func_8004D5C8, 0, 5);
            if (D_80083B20 == 0)
            {
                D_80083C0C = (s32)func_80046F40((VabWork *)D_80079C9C, seq, left);
                D_80083B24 = seq;
            }
            else
            {
                D_80083C0C = (s32)func_80046EB8((VabWork *)D_80079C9C, data, D_80083B14);
                D_80083B24 = data;
            }
            D_80083B20++;
            break;
        case 5:
            func_8003DB38((void *)D_80079CA0);
            if (D_80083B18 > 0)
            {
                D_80083B14 = D_80083B18;
                if (D_80083B14 > 0x10000)
                {
                    D_80083B14 = 0x10000;
                }
                D_80083B0C = 0;
                func_80051A90(D_80083B10, D_80083B1C, D_80083B14, func_8004D574, 0, 2, 0, 0, 0, (s32)D_80083664, 0x2DD,
                              0, 1);
                break;
            }
            func_800511F0(&D_80083B10);
            if (D_80079CA8[0] != 0)
            {
                func_80047BE4((VabWork *)D_80083C0C);
                func_80054944(D_80083CE8, D_80083C0C);
                D_80083C0C = 0;
                func_8004CE5C_reset();
                break;
            }
            func_80052688(mmd, func_8004D574, 4, 0, (s32)D_80083664, 0x2F2, 0, D_800835F4, 0);
            break;
        case 99:
            func_80052688(mmd, func_8004D574, 4, 0, (s32)D_80083664, 0x318, 0, D_800835F4, 0);
            break;
        case 4:
            if (D_80079CA8[0] != 0)
            {
                func_80047BE4((VabWork *)D_80083C0C);
                func_80054944(D_80083CE8, D_80083C0C);
                D_80083C0C = 0;
                if (base != 0 && base != D_800835F4)
                {
                    func_8003DB38((void *)base);
                }
                D_80079CA8[0] = 0;
                D_80079C98 = D_80079CAC;
                func_8004D5C8(0, 0);
                break;
            }
            D_80083C5C = data;
            if (data == 0 || (s16)func_800472C8((SfxEntry *)data) == 0)
            {
                func_8003DCB0((char *)D_8003571C);
                func_80047BE4((VabWork *)D_80083C0C);
                func_80054944(D_80083CE8, D_80083C0C);
                if (base != 0 && base != D_800835F4)
                {
                    func_8003DB38((void *)base);
                }
                D_80083C0C = 0;
                D_8008363C = -1;
            }
            else
            {
                if (D_80083638 != -1)
                {
                    func_800473F8((SeqEntry *)D_80083C0C);
                    func_80047410(D_80079D16[D_80083638 * 40], D_80079D18[D_80083638 * 40]);
                }
                if (D_80079CA4 != 0)
                {
                    func_800493E0(D_80083C0C, D_80079D14[D_80079C98 * 40], -2, -2);
                    D_800835F8 = 0;
                }
                D_8008363C = D_80079C98;
            }
            D_80079C94 = 0;
            if (D_80083634 != 0)
            {
                func_8004C1A4(D_80083634);
            }
            break;
    }
}

void func_8004D574(s32 a, s32 b)
{
    if (D_800836E0 != 0)
    {
        D_80083CE0 = *(s32 *)((s32)D_800836E0 + 0x40);
    }
    else
    {
        D_80083CE0 = 0;
    }
    func_800528E0((s32)func_8004CE5C, a, b);
}
void func_8004D5C8(s32 a, s32 b)
{
    D_80083CE0 = 0;
    func_800528E0((s32)func_8004CE5C, a, b);
}
void func_8004D5FC(void)
{
    while (D_80079CB0[0] != 0 || D_80079C94 != 0 || D_80083630 != 0 || D_80083634 != 0)
    {
        VSync(0);
        func_80047E94();
        func_80052948();
        func_800515E4(0);
    }
}
void func_8004D688(s32 a)
{
    if (a == -1)
    {
        a = 0x5A;
    }
    if (D_80083C0C != 0 && D_80083C5C != 0 && D_800835FC == 0)
    {
        func_80049A14((VabWork *)D_80083C0C, D_80079D08[D_8008363C].unkC, 0, (s16)a, 3);
        D_800835FC = 1;
    }
}
s32 func_8004D718(void)
{
    s32 a;

    if (D_80083D20 == 0)
    {
        a = -1;
    }
    else
    {
        a = SCRIPT_ARG0;
    }
    func_8004D688(a);
    return 2;
}
void func_8004D754(s32 a)
{
    if (a == -1)
    {
        a = 0x5A;
    }
    if (D_80083C0C != 0 && D_80083C5C != 0)
    {
        func_80049A14((VabWork *)D_80083C0C, D_80079D08[D_8008363C].unkC, -1, (s16)a, 3);
    }
    D_800835FC = 0;
}
s32 func_8004D7D0(void)
{
    s32 a;

    if (D_80083D20 == 0)
    {
        a = -1;
    }
    else
    {
        a = SCRIPT_ARG0;
    }
    func_8004D754(a);
    return 2;
}
s32 func_8004D80C(void)
{
    s32 v = D_80083638;

    if (v == -1)
    {
        return 0;
    }
    return D_80079CE0[v * 20];
}
s32 func_8004D844(void)
{
    s32 v;

    if (D_80083638 != -1)
    {
        v = D_80079CE8[D_80083638 * 20];
    }
    else
    {
        func_8003D13C();
        v = 0;
    }
    return v;
}
s32 func_8004D894(void)
{
    s32 v;

    if (D_80083638 != -1)
    {
        v = D_80079CD8[D_80083638 * 20];
    }
    else
    {
        func_8003D13C();
        v = 0;
    }
    return v;
}
void func_8004D8E4(void)
{
    s32 had = D_80083604;
    u8 *o = *(u8 **)((u8 *)D_80083C04 + 0x48);
    s32 vol = 0;
    s32 dist;
    s32 prev;
    s32 on;

    D_80083600 = 0;
    D_80083608 = 0;
    D_80083604 = 0;
    while (o != 0)
    {
        dist = csqrt(*(s32 *)(o + 0x198)) >> 6;
        if (dist > 0 && dist <= GS(s32, 0x294) && *(s16 *)(o + 0x3E4) > 0)
        {
            if (strncmp(MODEL_NAME(*(char **)(o + 0x64)), D_8008367C, 4) == 0)
            {
                D_80083604 = 1;
                if (D_80083638 == 0xD && ((s32(*)(s32))func_800508D8)(7) == 0)
                {
                    func_80050898(7, 1);
                }
            }
            switch (*(s32 *)(o + 0x110))
            {
                case 0x2:
                case 0x800:
                case 0x4000:
                {
                    s32 near = GS(s32, 0x290);
                    s32 d = dist - near;
                    s32 range;

                    if (d < 0)
                    {
                        d = 0;
                    }
                    range = GS(s32, 0x294) - near;
                    vol += 100 / GS(s32, 0x298) * (range - d) / range;
                    D_80083600++;
                    break;
                }
                case 0x8:
                case 0x40:
                case 0x400:
                    D_80083608++;
                    break;
            }
        }
        o = *(u8 **)(o + 0x1C);
    }
    if (had != 0 && D_80083604 == 0)
    {
        ((void (*)(s32, s32))func_8003C7CC)(0x47, *(s16 *)(D_80083C04->unk54 + 0x23E));
    }
    if (vol > 100)
    {
        vol = 100;
    }
    if (vol < 0)
    {
        vol = 0;
    }
    if (D_80083600 != 0 && vol < 10)
    {
        vol = 10;
    }
    prev = D_800835F0;
    if (vol < prev)
    {
        s32 m;

        if (vol == 0)
        {
            vol = prev;
            m = D_80083C04->frame & 1;
        }
        else
        {
            vol = prev;
            m = D_80083C04->frame & 7;
        }
        if (m == 0)
        {
            vol--;
        }
    }
    ((void (*)(u8))func_800508EC)(vol);
    on = GS(s32, 0x308);
    D_800835F0 = vol;
    if (on != 0)
    {
        func_8003D13C();
    }
    if (GS(s16, 0x4E0) == 1)
    {
        func_80050898(5, 1);
    }
    else
    {
        func_80050898(5, 0);
    }
}

void func_8004DC30(s32 a, s16 b, s32 c)
{
    s16 v;
    s32 r;

    v = func_8004A540(a, b, -1);
    r = func_8004DCA8(c, v);
    if (r != 0)
    {
        func_8004936C(a, b, (s16)r, -2);
    }
}
s32 func_8004DCA8(s32 a, s32 b)
{
    s32 d = csqrt(a) >> 6;
    s32 r;

    if (D_80083C04->unk23C == 0)
    {
        D_80083C04->unk23C = 0xED8;
    }
    d -= 0x2BC;
    if (d <= 0)
    {
        d = 1;
    }
    r = b * D_80083C04->unk23C / d;
    if (b < r)
    {
        r = b;
    }
    if (r < 0)
    {
        r = 0;
    }
    return r;
}
s32 func_8004DD78(void)
{
    script->result = func_8004DCA8(SCRIPT_ARG0, *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}
/* Old-style definition on purpose: callers pass c as a full word (audio.h
 * declares it s32) and the body narrows it to s16, like the original. */
void func_8004DDAC(a, b, c, d) s32 a;
s32 b;
s16 c;
s32 d;
{
    s32 r;

    r = func_8004DCA8(a, (s16)func_8004A540(b, c, -1));
    r += d * r / 100;
    if (r >= 0x80)
    {
        r = 0x7F;
    }
    if (r < 0)
    {
        r = 0;
    }
    func_8004A3B8(b, c, (s16)r, 0, 2);
}
void func_8004DE7C(s32 x, s32 y, s32 z, s32 a, s32 b)
{
    s32 *v = (s32 *)D_80083C04->unk54;

    func_8004DDAC((x - v[0x7D]) * (x - v[0x7D]) + (y - v[0x7E]) * (y - v[0x7E]) + (z - v[0x7F]) * (z - v[0x7F]), a, b,
                  0);
}
void func_8004DEF8(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    func_8004AB70(d, (s16)e, (s16)func_8005B4EC(a, b, c), 1, 0);
}
void func_8004DF4C(s32 a, s32 b, s32 c, s32 d)
{
    func_8004DEF8(((s32 *)a)[0x7D], ((s32 *)a)[0x7E], ((s32 *)a)[0x7F], b, c);
    func_8004DDAC(((s32 *)a)[0x67], b, c, d);
}
void func_8004DFC0(s32 *a, s32 b, s32 c, s32 d)
{
    s32 p = csqrt(a[0x67]);
    s32 diff = (csqrt(a[0x68]) >> 6) - (p >> 6);
    s32 v;
    s32 t;
    s32 m;
    s32 u;

    if (ABS(diff) < 5)
    {
        t = (s16)func_8004B1CC(b, (s16)c, -1);
    }
    else
    {
        u = (s16)func_8004B1CC(b, (s16)c, -1);
        if (diff > 100)
        {
            diff = 100;
        }
        if (diff < -100)
        {
            diff = -100;
        }
        m = 1;
        if (diff < 0)
        {
            m = 2;
        }
        t = u + m * (diff << 1) / 100;
    }
    v = t + d;
    if (v < 0)
    {
        v = 0;
    }
    if (v >= 0x80)
    {
        v = 0x7F;
    }
    func_8004B054(b, (s16)c, (s16)v, 5, 2);
}
s16 func_8004E10C(s32 a, s32 b, s32 c)
{
    if (a != 0)
    {
        func_8004DF4C(a, b, c, 0);
    }
    return func_8004936C(b, (s16)c, -2, -2);
}
s16 func_8004E168(s32 obj, s32 id, s32 flags)
{
    s32 base;
    s32 kind;
    s32 o;
    s32 r;

    kind = flags & 0xF;
    if (kind == 0 || kind == 10 || kind == 6 || kind == 4)
    {
        s32 t = obj != 0 ? *(s16 *)(obj + 0x48C) : D_80083682;

        if (t == -1)
        {
            kind = D_80079D1A[D_80083638 * 40];
        }
        else
        {
            kind = t;
        }
    }
    o = obj;
    if (obj == 0)
    {
        o = D_80083C04->unk54;
    }
    if (D_80083638 == 8 && (*(u16 *)(((s32(*)(s32))func_8003C7D4)(o) + 0xE) & 0x200) && kind == 11)
    {
        kind = 3;
    }
    switch (kind)
    {
        case 0:
        case 1:
        case 2:
            base = 0x30;
            break;
        case 12:
        case 13:
            base = 10;
            break;
        case 8:
        case 9:
            base = 15;
            break;
        case 5:
        case 7:
            base = 20;
            break;
        case 3:
            base = 25;
            break;
        case 14:
        default:
            return -1;
    }
    base += (flags >> 8) - 1;
    if (obj != 0)
    {
        func_8004DF4C(obj, id, base, 0);
    }
    else
    {
        func_8004A3B8(id, base, -1, 0, 0);
        func_8004AB70(id, base, -1, 1, 0);
    }
    r = func_8004936C(id, (s16)base, -2, -2);
    if (obj != 0 && kind != 5 && kind != 7)
    {
        *(s16 *)(obj + 0x48C) = kind;
    }
    else if (obj == 0 && kind != 5 && kind != 7)
    {
        D_80083682 = kind;
    }
    return r;
}

s32 func_8004E388(s32 chance, s32 id, s16 *sounds, s32 count, s32 *used, s32 c, s32 force, s32 stream, s32 x, s32 y,
                  s32 z, s32 vol, s32 e)
{
    s32 n = -1;
    s32 dt;
    s32 flag;
    s32 pan;
    s32 vl;
    s32 *v;

    if (D_8008361C == 0)
    {
        return 1;
    }
    if (stream != 0)
    {
        if (D_80083C04->frame < D_80083610)
        {
            D_80083610 = 0;
        }
        dt = D_80083C04->frame - D_80083610;
        if (force == 0 && dt < D_80083614)
        {
            return -1;
        }
        chance *= (11 - D_8008361C) * 3 / 10 + 1;
        if (dt > D_80083618)
        {
            dt -= D_80083618;
            chance >>= dt / ((10 - D_8008361C) * 30 + 150);
        }
    }
    if (chance == 0 || rand() % chance == 0)
    {
        if (count >= 2)
        {
            n = func_8004EA98(count, used, c);
        }
        else
        {
            n = 0;
        }
        if (stream != 0)
        {
            flag = 0;
            if (e < -99)
            {
                flag = 1;
                e = 1;
            }
            if (func_80049300(id, sounds[n], (s16)vol, 0, flag, e, (s32)func_8004F3B8) != 0)
            {
                func_8003D13C();
                D_80083624 = 1;
                func_8003C73C(D_80083C04->unk54, 0x29, 1, 0x14);
                if (force == 0)
                {
                    D_80083610 = D_80083C04->frame;
                }
                if (count >= 2)
                {
                    *used |= 1 << n;
                }
            }
            else
            {
                n = -1;
            }
        }
        else
        {
            pan = func_8005B4EC(x, y, z);
            v = (s32 *)D_80083C04->unk54;
            x -= v[0x7D];
            y -= v[0x7E];
            z -= v[0x7F];
            vl = func_8004DCA8(x * x + y * y + z * z, vol);
            if (func_80052E04() == 0 && func_80049268(id, sounds[n], vl, pan, 1, e) != 0)
            {
                func_8003D13C();
                D_80083624 = 0;
                if (count >= 2)
                {
                    *used |= 1 << n;
                }
            }
            else
            {
                n = -1;
            }
        }
    }
    return n;
}

void func_8004E72C(s32 chance, s32 id, s16 *sounds, s32 count, s32 *used, s32 c, s32 force)
{
    s32 dt;
    s32 n;

    if (D_80083C04->frame < D_8008360C)
    {
        D_8008360C = 0;
    }
    dt = D_80083C04->frame - D_8008360C;
    if (force == 0 && dt < 15)
    {
        return;
    }
    if (dt > D_80083618)
    {
        dt -= D_80083618;
        chance >>= dt / 150;
    }
    if (chance != 0 && rand() % chance != 0)
    {
        return;
    }
    n = 0;
    if (count >= 2)
    {
        n = func_8004EA98(count, used, c);
    }
    if (func_80052E04() != 0 && D_80083624 != 0)
    {
        func_80052DC0();
        func_8003D13C();
    }
    func_8004936C(id, sounds[n], -2, -2);
    func_8003D13C();
    if (count >= 2)
    {
        *used |= 1 << n;
    }
    D_8008360C = D_80083C04->frame;
}
void func_8004E8DC(s32 chance, s32 id, s16 *sounds, s32 count, s32 *used, s32 c, s32 x, s32 y, s32 z)
{
    s32 n;
    s16 pan;
    s32 *v;

    if (chance != 0 && rand() % chance != 0)
    {
        return;
    }
    if (count >= 2)
    {
        n = func_8004EA98(count, used, c);
    }
    else
    {
        n = 0;
    }
    pan = func_8005B4EC(x, y, z);
    v = (s32 *)D_80083C04->unk54;
    x -= v[0x7D];
    y -= v[0x7E];
    z -= v[0x7F];
    func_8004936C(id, sounds[n], (s16)func_8004DCA8(x * x + y * y + z * z, (s16)func_8004A540(id, sounds[n], -1)), pan);
    if (count >= 2)
    {
        *used |= 1 << n;
    }
    D_8008360C = D_80083C04->frame;
}
s32 func_8004EA98(s32 count, s32 *used, s32 c)
{
    s32 i;
    s32 start;
    s32 bits;

    i = rand() % count;
    bits = *used;
    start = i;
    while (((bits >> i) & 1) || ((c >> i) & 1))
    {
        i++;
        if (i >= count)
        {
            i = 0;
        }
        if (i == start)
        {
            if (c == 0)
            {
                *used = 0;
                break;
            }
            bits = *used = *used & c;
        }
    }
    return i;
}
s32 func_8004EB78(void)
{
    func_8004936C(SCRIPT_ARG0, SCRIPT_ARG1, -1, -2);
    return 2;
}
s32 func_8004EBAC(void)
{
    func_8004936C(SCRIPT_ARG0, SCRIPT_ARG1, *(s16 *)SCRATCHPAD_ADDR(0x40), -2);
    return 2;
}
s32 func_8004EBE4(void)
{
    func_8004936C(SCRIPT_ARG0, SCRIPT_ARG1, *(s16 *)SCRATCHPAD_ADDR(0x40), *(s16 *)SCRATCHPAD_ADDR(0x5C));
    return 2;
}
s32 func_8004EC24(void)
{
    func_8004A3B8(SCRIPT_ARG0, SCRIPT_ARG1, *(s16 *)SCRATCHPAD_ADDR(0x40), *(s16 *)SCRATCHPAD_ADDR(0x5C), *(s16 *)SCRATCHPAD_ADDR(0x78));
    return 2;
}
s32 func_8004EC6C(void)
{
    script->result = (s16)func_8004A540(SCRIPT_ARG0, SCRIPT_ARG1, *(s16 *)SCRATCHPAD_ADDR(0x40));
    return 2;
}
s32 func_8004ECB0(void)
{
    func_8004B370(SCRIPT_ARG0, SCRIPT_ARG1);
    return 2;
}
s32 func_8004ECE0(void)
{
    func_80049268(SCRIPT_ARG0, SCRIPT_ARG1, 0x7F, 0, 0, 0);
    return 2;
}
s32 func_8004ED1C(void)
{
    func_800488E8(0, *(s16 *)SCRATCHPAD_ADDR(0x8));
    func_800488E8(1, SCRIPT_ARG1);
    func_800488E8(2, *(s16 *)SCRATCHPAD_ADDR(0x40));
    return 2;
}
s32 func_8004ED64(void)
{
    func_8004CC7C(SCRIPT_ARG0);
    return 2;
}
s32 func_8004ED8C(void)
{
    script->result = ((s32(*)(s32))func_800508D8)(SCRIPT_ARG0);
    return 2;
}
s32 func_8004EDB8(void)
{
    func_80050898(SCRIPT_ARG0, SCRIPT_UARG1);
    return 2;
}
s32 func_8004EDE8(void)
{
    func_800508EC(*(u8 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}
s32 func_8004EE10(void)
{
    script->result = ((s32(*)(void))func_80050910)();
    return 2;
}
s32 func_8004EE34(void)
{
    script->result = ((s32(*)(s32))func_80050A24)(SCRIPT_ARG0);
    return 2;
}
s32 func_8004EE60(void)
{
    s32 a = SCRIPT_ARG0;
    s32 b = *(s32 *)SCRATCHPAD_ADDR(0x24);

    if (a < 0)
    {
        a = 0;
    }
    if (a >= 0x10)
    {
        a = 0xF;
    }
    if (b < 0)
    {
        b = 0;
    }
    if (b >= 0x10)
    {
        b = 0xF;
    }
    func_800509D4(a, b, *(s32 *)SCRATCHPAD_ADDR(0x40), *(s32 *)SCRATCHPAD_ADDR(0x5C), *(s32 *)SCRATCHPAD_ADDR(0x78));
    return 2;
}
s32 func_8004EEDC(void)
{
    s32 a = SCRIPT_ARG0;
    s32 b = *(s32 *)SCRATCHPAD_ADDR(0x24);
    s32 x;
    s32 y;
    s32 z;

    if (a < 0)
    {
        a = 0;
    }
    if (a >= 0x10)
    {
        a = 0xF;
    }
    if (b < 0)
    {
        b = 0;
    }
    if (b >= 0x10)
    {
        b = 0xF;
    }
    func_80050978(a, b, &x, &y, &z);
    switch (*(s32 *)SCRATCHPAD_ADDR(0x40))
    {
        case 0:
            script->result = x;
            break;
        case 1:
            script->result = y;
            break;
        case 2:
            script->result = z;
            break;
    }
    return 2;
}
void func_8004EFAC(void)
{
    if (D_80079C94 != 0)
    {
        D_80079CA4 = 1;
    }
    else if (D_80083C0C != 0)
    {
        if (D_800835F8 != 0)
        {
            func_800493E0(D_80083C0C, D_80079D08[D_8008363C].unkC, -1, -2);
            D_800835F8 = 0;
        }
        else
        {
            func_8004D754(-1);
        }
    }
}
s32 func_8004F040(void)
{
    func_8004EFAC();
    return 2;
}
s32 func_8004F060(void)
{
    if (D_80079C94 == 0)
    {
        func_800497D8();
    }
    return 2;
}
s32 func_8004F08C(void)
{
    func_80049268(SCRIPT_ARG0, SCRIPT_ARG1, 0x7F, 0, 0, 0);
    return 2;
}
s32 func_8004F0C8(void)
{
    func_8004B054(SCRIPT_ARG0, SCRIPT_ARG1, *(s16 *)SCRATCHPAD_ADDR(0x40), *(s16 *)SCRATCHPAD_ADDR(0x5C), *(s16 *)SCRATCHPAD_ADDR(0x78));
    return 2;
}
s32 func_8004F110(void)
{
    script->result = (s16)func_8004B1CC(SCRIPT_ARG0, SCRIPT_ARG1, *(s16 *)SCRATCHPAD_ADDR(0x40));
    return 2;
}
s32 func_8004F154(void)
{
    script->result = func_8004D80C();
    return 2;
}
s32 func_8004F178(void)
{
    script->result = func_8004D844();
    return 2;
}
s32 func_8004F19C(void)
{
    script->result = func_8004D894();
    return 2;
}
s32 func_8004F1C0(void)
{
    func_8004B3AC();
    return 2;
}
s32 func_8004F1E0(void)
{
    func_8004B3DC();
    return 2;
}
s32 func_8004F200(void)
{
    func_8004B408(*(s16 *)SCRATCHPAD_ADDR(0x8), SCRIPT_ARG1);
    return 2;
}
s32 func_8004F230(void)
{
    if ((u32)SCRIPT_ARG0 < 3)
    {
        script->result = (s16)func_800488D0(SCRIPT_ARG0);
    }
    return 2;
}
s32 func_8004F26C(void *name)
{
    s32 i = 0;
    char *p = D_80079CCC[0].name;

    while (strcmp(D_8008366C, p) != 0)
    {
        if (strcmp(name, p) == 0)
        {
            return i;
        }
        p += 0x50;
        i++;
    }
    return -1;
}
s32 func_8004F2E8(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (D_80079C74[i] == 0)
        {
            return i;
        }
    }
    return -1;
}
s32 func_8004F320(s32 a)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (D_80079C74[i] != 0 && *D_80079C74[i] == a)
        {
            return i;
        }
    }
    return -1;
}
void func_8004F368(s32 a, char *b, char *dst)
{
    sprintf(dst, (char *)D_80035734, a & 0xFF, (a >> 8) & 0xFF, (a >> 16) & 0xFF, (u32)a >> 24, b);
}
void func_8004F3B8(void)
{
    D_80083624 = 0;
    func_8003C73C(D_80083C04->unk54, 0x29, 1, 0);
}
void func_8004F3F0(s32 a)
{
    D_80083618 = (11 - a) * 600;
    D_8008361C = a;
    D_80083614 = ((12 - a) >> 2) * 180;
}
s32 func_8004F440(void)
{
    func_8004F3F0(SCRIPT_ARG0);
    return 2;
}
s32 func_8004F468(void)
{
    script->result = D_8008361C;
    return 2;
}
void func_8004F47C(void)
{
    s32 n = func_8004EA98(0xA, &D_80083684, 0);
    s16 v = *(s16 *)&D_8007A3AC[n * 2];

    func_8004936C(0x31306C62, v, -2, -2);
}
void func_8004F4CC(void)
{
    s32 n = func_8004EA98(8, &D_80083688, 0);

    func_8004936C(0x4C4C4853, D_8007A3C0[n], -2, -2);
}
s32 func_8004F51C(void)
{
    char name[0x40];
    char path[0x40];
    s32 best = 0;
    s32 i;
    s32 j;
    s32 v;

    for (i = 0; strcmp(D_80079CCC[i].name, D_8008366C) != 0; i++)
    {
        for (j = 0; j < D_80079CCC[i].count; j++)
        {
            func_8004F368(D_80079CCC[i].ids[j], D_80083658, name);
            if (strncmp(name, D_8008365C, 2) == 0 || strncmp(name, D_80083660, 2) == 0)
            {
                sprintf(path, D_80083650, D_80035660, name);
                v = func_80052B18((s32)path);
                if (best < v)
                {
                    best = v;
                }
            }
        }
    }
    func_8003D13C();
    return best;
}
s32 func_8004F678(void)
{
    char buf[0x40];
    s32 best = 0;
    s32 i;
    s32 v;

    for (i = 0; strcmp(D_80079CCC[i].name, D_8008366C) != 0; i++)
    {
        sprintf(buf, (char *)D_80035740, D_80079CCC[i].vab);
        v = func_80052B18((s32)buf);
        if (best < v)
        {
            best = v;
        }
    }
    func_8003D13C();
    return best;
}
s32 func_8004F718(void)
{
    func_8004C5A0(SCRIPT_STR0);
    return 2;
}
s32 func_8004F73C(void)
{
    func_8004CB70(SCRIPT_STR0);
    return 2;
}
s32 func_8004F760(void)
{
    func_8004CB9C(SCRIPT_STR0);
    return 2;
}
s32 func_8004F784(void)
{
    SsUtAllKeyOff(0);
    return 2;
}

/* Initialised data (.data) of this file. */
s32 *D_80079C74[22] = {0, 0, 0, 0, 0, 0, 0, 0, 0, (s32 *)0xFFFFFFFF, 0, 0, 0, 0, 0, 0, (s32 *)0xFFFFFFFF,
                       0, 0, 0, 0, 0};
/* The music of each level: the song ids it uses, its MMD and VAB names. */
SongEntry D_80079CCC[22] = {
    {"DEFAULT",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "SPORT1",
     "SPORT1",
     {0, 1, 12, 2}},
    {"SHELL", {ID4('S', 'H', 'L', 'L'), 0, 0, 0, 0, 0, 0, 0}, 1, "THEME", "THEME", {0, 4, 50, 2}},
    {"BABES",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "BABE",
     "BABE",
     {0, 1, 25, 2}},
    {"SPORT1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "SPORT1",
     "SPORT1",
     {0, 1, 25, 2}},
    {"SPORT2",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "SPORT2",
     "SPORT2",
     {0, 1, 25, 2}},
    {"SPORT3",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "SPORT3",
     "SPORT3",
     {0, 1, 25, 2}},
    {"SWAMP_A",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2'), 0, 0, 0},
     5,
     "SWAMP",
     "SWAMP",
     {0, 1, 25, 4}},
    {"SWAMPSWM",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2'), 0, 0, 0},
     5,
     "DSWIM",
     "DSWIM",
     {0, 1, 12, 12}},
    {"DESERT1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3'), 0, 0, 0},
     5,
     "DESERT",
     "DESERT",
     {0, 1, 12, 12}},
    {"DESRTANT",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3'), 0, 0, 0},
     5,
     "DESRTANT",
     "DESERT",
     {1, 1, 12, 12}},
    {"DESRTSWM",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2'), 0, 0, 0},
     5,
     "DSWIM",
     "DSWIM",
     {0, 3, 31, 12}},
    {"VORTEX",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', 'v', 't'), 0, 0, 0},
     5,
     "DESERT",
     "DESERT",
     {0, 1, 12, 12}},
    {"VORTCITY",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', 'v', 't'), 0, 0, 0},
     5,
     "CITY",
     "CITY",
     {0, 1, 25, 12}},
    {"CITY1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "CITY",
     "CITY",
     {0, 1, 25, 2}},
    {"CITY2",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "CITY",
     "CITY",
     {0, 1, 25, 2}},
    {"CITY3",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2'), 0, 0, 0},
     5,
     "DSWIM",
     "DSWIM",
     {0, 3, 31, 9}},
    {"SPIRE1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3'), 0, 0, 0},
     5,
     "SPIRES",
     "SPIRES",
     {0, 3, 25, 13}},
    {"FORT1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "FORTRESS",
     "FORTRESS",
     {0, 3, 27, 2}},
    {"FORT5",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', 'r', 'b'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1'), 0, 0, 0},
     5,
     "ROBOT",
     "ROBOT",
     {0, 3, 27, 2}},
    {"FORT7",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3'), 0, 0, 0},
     5,
     "CAVERNS",
     "CAVERNS",
     {0, 3, 31, 12}},
    {"FORT8",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3'), 0, 0, 0},
     5,
     "CAVERNS",
     "CAVERNS",
     {0, 3, 31, 12}},
    {"NULL", {0, 0, 0, 0, 0, 0, 0, 0}, 0, "NULL", "", {0, 0, 0, 0}},
};

s8 D_8007A3AC[20] = {28, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7, 0, 8, 0, 20, 0, 23, 0};
s16 D_8007A3C0[8] = {3, 4, 5, 6, 7, 8, 9, 10};
