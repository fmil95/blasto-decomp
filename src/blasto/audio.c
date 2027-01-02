/*
 * audio.c: audio file loading and ambient sound.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "audio.h"

/* Paths and error messages of the audio loader (the XA headers: D_800CD154). */
const char D_800354E4[] = "XA\\CANNED.XH";
const char D_800354F4[] = "XA\\MAINDIAG.XH";
const char D_80035504[] = "InitSoundLevel: sorry... level not found!\n";
const char D_80035530[] = "LEVEL1\\AUDIO\\";
const char D_80035540[] = "Error: couldn't load combined SFX files!\n";
const char D_8003556C[] = "Error: couldn't load the XA header!\n";
const char D_80035594[] = "LEVEL1\\AUDIO\\%s.MMD";
const char D_800355A8[] = "%s%s.VHB";
const char D_800355B4[] = "%s%s.MMD";
const char D_800355C0[] = "Audio header too large to load in 1 chunk!\n";
const char D_800355EC[] = "ERROR:MMD not loaded\n";
const char D_80035604[] = "%c%c%c%c%s";
const char D_80035610[] = "LEVEL1\\AUDIO\\%s.VH";

s32 D_800CD148;

s32 D_800CD1B8;

s32 D_800CDE48;

s32 D_800CD15C;

s32 D_800CD160;

s32 D_800CD124;

s32 D_800CD120;

s32 D_800CD128;

s32 D_800CD168;

s32 D_800CDCB0;

s32 D_800CDD24;

s32 D_800CD144;

s32 D_800CD140;

s32 D_800CD164;

s32 D_800CD150;

s32 D_800CDE38;

s32 D_800CD16C;

s32 D_800CD170;

s32 D_800CDAD0;

s32 D_800CDAD4;

s32 D_800CDAD8;

s32 D_800CDADC;

s32 D_800CDAE0;

s32 D_800CDAE4;

s32 D_800CDAE8;

s32 D_800CDAEC;

s32 D_800CDE34;

s32 D_800CDD9C;

void func_800766C0(u8 *data, s32 *arg)
{
    char name[0x40];
    char path[0x40];
    s32 state;
    s32 *base;
    s32 *q;
    s32 size;
    s32 slot;

    state = arg[0];
    if (data != 0)
    {
        base = (s32 *)(data + arg[5]);
    }
    else
    {
        base = 0;
    }
    func_8003C8CC(D_800CCE08, (s32)arg);
    switch (state)
    {
        case 0:
            func_80079460(D_801F20AC[D_800CDE34], D_800CD174, name);
            sprintf(path, D_800CD17C, D_80035530, name);
            size = func_80052C10(path);
            func_80079460(D_801F20AC[D_800CDE34], D_800CD184, name);
            sprintf(path, D_800CD17C, D_80035530, name);
            D_800CD16C = D_800CDE34;
            size += func_80052C10(path);
            D_800CD170 = 0;
            D_800CDAD0 = func_800989D0(path);
            func_800526D0((s32)path, (void (*)(s32, s32))func_80076BF8, 1, size + 0x400);
            break;
        case 1:
            if (base == 0)
            {
                func_8009BF14(D_80035540);
                D_800CDE34--;
                break;
            }
            func_80079460(D_801F20AC[D_800CDE34], D_800CD184, name);
            sprintf(path, D_800CD17C, D_80035530, name);
            q = base + (func_800989D0(path) - D_800CDAD0) / 4;
            if (strncmp(name, D_800CD188, 2) == 0 || strncmp(name, D_800CD18C, 2) == 0)
            {
                D_800C1598[0] = (s32)func_8003C85C(D_800CDD9C);
            }
            else
            {
                D_800C1598[0] = func_8009BD2C(func_80052C10(path), 0, 1);
            }
            func_8009BC28((void *)D_800C1598[0], q, func_80052C10(path));
            func_80079460(D_801F20AC[D_800CDE34], D_800CD174, name);
            sprintf(path, D_800CD17C, D_80035530, name);
            q = base + (func_800989D0(path) - D_800CDAD0) / 4;
            D_800C159C = data;
            slot = func_800793E0();
            func_8007132C((s32)func_80076BF8, 0, 3);
            D_800C1554[slot] = (s32 *)func_80070F90((Bank *)D_800C1598[0], (u8 *)q);
            break;
        case 3:
            func_8009BD9C(D_800C159C);
            D_800CDE34--;
            break;
        case 4:
            if (base == 0)
            {
                func_8009BF14(D_8003556C);
            }
            else
            {
                D_800CDC58[D_800CD170] = (s32)func_80071340((SoundFile *)base);
            }
            D_800CD170++;
            break;
    }
    if (D_800CD16C != D_800CDE34 && D_800CDE34 > 0)
    {
        func_80076BF8(0, 0);
    }
    if (D_800CDE34 == 0)
    {
        if (D_800CD170 < 2 && D_800CDC58[D_800CD170] == 0)
        {
            func_80052780(D_800CD154[D_800CD170], func_80076BF8, (void *)4, 0, D_800CD190, 0x1B1, 0, 0, 0);
        }
        else
        {
            D_800CD164 = D_800C1594[0];
            func_80071508(D_800C15F4[D_800C1594[0]][1], D_800C15F4[D_800C1594[0]][2]);
            if (D_800C1594[0] == 1)
            {
                SsSetSerialAttr(0, 1, 0);
            }
            else
            {
                SsSetSerialAttr(0, 1, 1);
            }
            D_800C1590 = 0;
            if (D_800C15A4 != 0)
            {
                D_800C15A4 = 0;
                func_8007629C(D_800C15A8);
                func_8009B3A0();
            }
            else if (D_800CD15C != 0)
            {
                func_80076D74(D_800CD15C);
            }
        }
    }
}

void func_80076BF8(s32 a, s32 b)
{
    s32 *p = func_8003C85C(D_800CCE08);
    s32 *q = D_800CCE34;
    p[0] = b;
    p[0x14 / 4] = 0;
    if (q != 0)
    {
        p[0x14 / 4] = q[0x40 / 4];
    }
    func_800529D8(func_800766C0, a, (s32)p);
}

void func_80076C68(char *a)
{
    D_800C1584 = 1;
    func_80076CF0(a);
}

void func_80076C94(char *a)
{
    D_800C1584 = 0;
    func_80076CF0(a);
}

s32 func_80076CBC(void)
{
    D_800C1584 = 1;
    func_80076D74(ARG(0));
    return 2;
}

void func_80076CF0(char *a)
{
    s32 v;
    func_8009B3A0();
    v = func_80079364(a);
    if (v != -1)
    {
        if (v == D_800CD168)
        {
            if (D_800C1584 == 1)
            {
                func_8007784C(-1);
            }
        }
        else
        {
            func_8009B3A0();
            func_80076D74(v);
        }
    }
}

void func_80076D74(s32 a)
{
    if (D_800C1574[0] != 0)
    {
        if (a != D_800C1578)
        {
            D_800C1588 = 1;
            D_800C158C = a;
            func_8009B3A0();
        }
    }
    else
    {
        func_800754D4();
        if (D_800CDCB0 != 0)
        {
            func_800738D0();
            if (D_800CDD24 != 0)
            {
                func_80071DC0(D_800CDD24);
            }
            if (strcmp(D_800C15E8 + D_800CD168 * 0x50, D_800C15E8 + a * 0x50) != 0)
            {
                func_80071CDC(D_800CDCB0);
                func_8003C8CC(D_800CDE48, D_800CDCB0);
                D_800CDCB0 = 0;
            }
        }
        D_800CDD24 = 0;
        D_800CD124 = 1;
        D_800CD128 = 0;
        D_800CD168 = -1;
        if (D_800C1590 != 0)
        {
            D_800CD15C = a;
            return;
        }
        D_800C1574[0] = 1;
        D_800CD15C = 0;
        D_800C1578 = a;
        func_800776C0(0, 0);
    }
}

void func_80076EB8(void)
{
    char buf[64];
    char *p;
    s32 max;
    s32 n;
    if (D_800CD120 == 0)
    {
        max = 0;
        p = D_800C15DC;
        while (strcmp(p, D_800CD198) != 0)
        {
            sprintf(buf, D_80035594, p);
            n = func_80052C10(buf);
            if (max < n)
            {
                max = n;
            }
            p += 0x50;
        }
        D_800CD120 = func_8009BD2C(max, 0, 1);
    }
}

/* Music track streaming state machine. */

extern char D_800CD1A0[];
extern const char D_800355A8[];
extern const char D_800355B4[];
extern const char D_800355C0[];
extern const char D_800355EC[];
s32 func_80070FB0(s32 bank, s32 data, s32 size);
s32 func_80071038(s32 bank, s32 data, s32 size);
s16 func_800713C0(s32 data);
void func_800714F0(s32 a);
void func_8009BEA4(char *msg);
s32 func_80050BAC(char *name, s32 a, s32 b, s32 c);
s32 func_80051B88(s32 a, s32 b, s32 c, void (*fn)(s32, s32), s32 d, s32 e, s32 f, s32 g, s32 h, char *name, s32 line,
                  s32 i, s32 j);
void func_800512E8(s32 *p);
void func_80076F54(s32 buf, s32 state)
{
    s32 pos;
    char name[64];
    char name2[64];
    char name3[64];
    s32 len[4];
    s32 base;
    s32 off;
    s32 d;
    s32 h;
    s32 t;
    s32 st;

    off = 0;
    len[0] = 0;
    st = state;
    func_80076EB8();
    base = 0;
    if (buf != 0)
    {
        base = buf + D_800CDE38;
    }
    if (D_800CDCB0 != 0 && st == 0)
    {
        st = 99;
    }
    if (st == 0 && D_800C1574[5] != 0)
    {
        D_800C1574[5] = 0;
        D_800C1574[1] = D_800C1574[6];
    }
    sprintf(name, D_800CD1A0, D_80035530, D_800C15E8 + D_800C1574[1] * 0x50);
    sprintf(name2, D_800355A8, D_80035530, D_800C15E8 + D_800C1574[1] * 0x50);
    sprintf(name3, D_800355B4, D_80035530, D_800C15E8 - 12 + D_800C1574[1] * 0x50);
    switch (st)
    {
        case 0:
            D_800CDAD4 = func_800989D0(name);
            D_800CDAE0 = func_80052C10(name) + func_80052C10(name2);
            if (func_80052C10(name) > 0x10000)
            {
                func_8009BEA4(D_800355C0);
                *(s32 *)-1 = 0;
            }
            h = func_80050BAC(name, 0, 0, 1);
            D_800CDAD8 = h;
            if (h != 0)
            {
                D_800CDADC = D_800CDAE0;
                if (D_800CDAE0 > 0x10000)
                {
                    D_800CDADC = 0x10000;
                }
                D_800CDAE8 = 0;
                D_800CDAE4 = 0;
                func_80051B88(h, 0, D_800CDADC, func_8007766C, 0, 1, 0, 0, 0, D_800CD190, 669, 0, 1);
            }
            return;
        case 1:
            if (D_800C1574[5] != 0)
            {
                if (buf != 0)
                {
                    func_8009BD9C(buf);
                }
                D_800C1574[5] = 0;
                D_800C1574[1] = D_800C1574[6];
                func_800776C0(0, 0);
                return;
            }
            D_800C1574[2] = (s32)func_8003C85C(D_800CDE48);
            off = base + (func_800989D0(name) - D_800CDAD4) / 4 * 4;
            func_8009BC28((void *)D_800C1574[2], off, func_80052C10(name));
            d = (func_800989D0(name2) - D_800CDAD4) / 4 * 4;
            off = base + d;
            t = D_800CDADC - d;
            len[0] = t;
        case 2:
            D_800C1574[3] = buf;
            pos = D_800CDAE4;
            pos += D_800CDADC;
            D_800CDAE4 = pos;
            t = D_800CDAE0 - D_800CDADC;
            D_800CDAE0 = t;
            func_8007132C((s32)func_800776C0, 0, 5, D_800CDADC);
            if (D_800CDAE8 == 0)
            {
                D_800CDCB0 = func_80071038(D_800C1574[2], off, len[0]);
                D_800CDAEC = off;
            }
            else
            {
                D_800CDCB0 = func_80070FB0(D_800C1574[2], base, D_800CDADC);
                D_800CDAEC = base;
            }
            D_800CDAE8++;
            return;
        case 5:
            func_8009BD9C(D_800C1574[3]);
            if (D_800CDAE0 > 0)
            {
                D_800CDADC = D_800CDAE0;
                if (D_800CDAE0 > 0x10000)
                {
                    D_800CDADC = 0x10000;
                }
                D_800CDAD4 = 0;
                func_80051B88(D_800CDAD8, D_800CDAE4, D_800CDADC, func_8007766C, 0, 2, 0, 0, 0, D_800CD190, 733, 0, 1);
                return;
            }
            func_800512E8(&D_800CDAD8);
            if (D_800C1574[5] != 0)
            {
                func_80071CDC(D_800CDCB0);
                func_8003C8CC(D_800CDE48, D_800CDCB0);
                D_800CDCB0 = 0;
                D_800C1574[5] = 0;
                D_800C1574[1] = D_800C1574[6];
                func_800776C0(0, 0);
                return;
            }
            func_80052780(name3, func_8007766C, (void *)4, 0, D_800CD190, 754, 0, D_800CD120, 0);
            return;
        case 99:
            func_80052780(name3, func_8007766C, (void *)4, 0, D_800CD190, 792, 0, D_800CD120, 0);
            return;
        case 4:
            if (D_800C1574[5] != 0)
            {
                func_80071CDC(D_800CDCB0);
                func_8003C8CC(D_800CDE48, D_800CDCB0);
                D_800CDCB0 = 0;
                if (buf != 0 && buf != D_800CD120)
                {
                    func_8009BD9C(buf);
                }
                D_800C1574[5] = 0;
                D_800C1574[1] = D_800C1574[6];
                func_800776C0(0, 0);
                return;
            }
            D_800CDD24 = base;
            if (base == 0 || func_800713C0(base) == 0)
            {
                func_8009BF14(D_800355EC);
                func_80071CDC(D_800CDCB0);
                func_8003C8CC(D_800CDE48, D_800CDCB0);
                if (buf != 0 && buf != D_800CD120)
                {
                    func_8009BD9C(buf);
                }
                D_800CDCB0 = 0;
                D_800CD168 = -1;
            }
            else
            {
                if (D_800CD164 != -1)
                {
                    func_800714F0(D_800CDCB0);
                    func_80071508(D_800C15F4[D_800CD164][1], D_800C15F4[D_800CD164][2]);
                }
                if (D_800C1584 != 0)
                {
                    func_800734D8(D_800CDCB0, D_800C15F4[D_800C1574[1]][0], -2, -2);
                    D_800CD124 = 0;
                }
                D_800CD168 = D_800C1574[1];
            }
            D_800C1574[0] = 0;
            if (D_800CD160 != 0)
            {
                func_8007629C(D_800CD160);
            }
            break;
    }
}

void func_8007766C(s32 a, s32 b)
{
    if (D_800CCE34 != 0)
    {
        D_800CDE38 = D_800CCE34[0x40 / 4];
    }
    else
    {
        D_800CDE38 = 0;
    }
    func_800529D8(func_80076F54, a, b);
}

void func_800776C0(s32 a, s32 b)
{
    D_800CDE38 = 0;
    func_800529D8(func_80076F54, a, b);
}

void func_800776F4(void)
{
    while (D_800C1590 != 0 || D_800C1574[0] != 0 || D_800CD15C != 0 || D_800CD160 != 0)
    {
        VSync(0);
        func_80071F8C();
        func_80052A40();
        func_800516DC(0);
    }
}

void func_80077780(s32 a)
{
    if (a == -1)
    {
        a = 90;
    }
    if (D_800CDCB0 != 0 && D_800CDD24 != 0 && D_800CD128 == 0)
    {
        func_80073B0C(D_800CDCB0, D_800C15F4[D_800CD168][0], 0, a, 3);
        D_800CD128 = 1;
    }
}

s32 func_80077810(void)
{
    s32 v;
    if (D_800CDEFC == 0)
    {
        v = -1;
    }
    else
    {
        v = ARG(0);
    }
    func_80077780(v);
    return 2;
}

void func_8007784C(s32 a)
{
    if (a == -1)
    {
        a = 90;
    }
    if (D_800CDCB0 != 0 && D_800CDD24 != 0)
    {
        func_80073B0C(D_800CDCB0, D_800C15F4[D_800CD168][0], -1, a, 3);
    }
    D_800CD128 = 0;
}

s32 func_800778C8(void)
{
    s32 v;
    if (D_800CDEFC == 0)
    {
        v = -1;
    }
    else
    {
        v = ARG(0);
    }
    func_8007784C(v);
    return 2;
}

s32 func_80077904(void)
{
    if (D_800CD164 == -1)
    {
        return 0;
    }
    return D_800C15C0[D_800CD164][0];
}

s32 func_8007793C(void)
{
    if (D_800CD164 == -1)
    {
        func_8009B3A0();
        return 0;
    }
    return D_800C15C8[D_800CD164][0];
}

s32 func_8007798C(void)
{
    if (D_800CD164 == -1)
    {
        func_8009B3A0();
        return 0;
    }
    return D_800C15B8[D_800CD164][0];
}

s32 D_800CD12C;

s32 D_800CD130;

s32 D_800CD134;

s32 D_800CD11C;

void func_800779DC(void)
{
    u8 *n;
    s32 prev = D_800CD130;
    s32 score;
    s32 d;
    s32 lo;
    s32 span;
    s32 per;
    s32 q;
    s32 v;
    s32 t;

    n = *(u8 **)((u8 *)D_800CDC9C + 0x48);
    D_800CD12C = 0;
    D_800CD134 = 0;
    D_800CD130 = 0;
    score = 0;
    for (; n != NULL; n = *(u8 **)(n + 0x1C))
    {
        d = csqrt(*(s32 *)(n + 0x198)) >> 6;
        if (d <= 0 || *(s32 *)((u8 *)D_800CDC9C + 0x294) < d || *(s16 *)(n + 0x3E4) <= 0)
        {
            continue;
        }
        if (strncmp(MODEL_NAME(*(u8 **)(n + 0x64)), D_800CD1A8, 4) == 0)
        {
            D_800CD130 = 1;
            if (D_800CD164 == 0xD && func_80097C1C(7) == 0)
            {
                func_80097BDC(7, 1);
            }
        }
        switch (*(s32 *)(n + 0x110))
        {
            case 0x2:
            case 0x800:
            case 0x4000:
                lo = *(s32 *)((u8 *)D_800CDC9C + 0x290);
                t = d - lo;
                if (t < 0)
                {
                    t = 0;
                }
                per = 100 / *(s32 *)((u8 *)D_800CDC9C + 0x298);
                span = *(s32 *)((u8 *)D_800CDC9C + 0x294) - lo;
                q = per * (span - t) / span;
                D_800CD12C++;
                score += q;
                break;
            case 0x40:
            case 0x8:
            case 0x400:
                D_800CD134++;
                break;
        }
    }
    if (prev != 0 && D_800CD130 == 0)
    {
        func_8009A4B0(0x47, *(s16 *)((u8 *)D_800CDC9C->p54 + 0x23E));
    }
    if (score > 0x64)
    {
        score = 0x64;
    }
    if (score < 0)
    {
        score = 0;
    }
    if (D_800CD12C != 0 && score < 10)
    {
        score = 10;
    }
    v = D_800CD11C;
    if (score < v)
    {
        if ((score == 0 ? (score = v, D_800CDC9C->f60 & 1) : (score = v, D_800CDC9C->f60 & 7)) == 0)
        {
            score--;
        }
    }
    func_80097C30(score);
    D_800CD11C = score;
    if (D_800CDC9C->f308 != 0)
    {
        func_8009B3A0();
    }
    if (*(s16 *)((u8 *)D_800CDC9C + 0x4E0) == 1)
    {
        func_80097BDC(5, 1);
    }
    else
    {
        func_80097BDC(5, 0);
    }
}

void func_80077D28(s32 a, s16 b, s32 c)
{
    s32 v = func_80077DA0(c, func_80074638(a, b, -1));
    if (v != 0)
    {
        func_80073464(a, b, v, -2);
    }
}

s32 func_80077DA0(s32 a, s32 b)
{
    s32 d = csqrt(a) >> 6;
    s32 v;
    if (D_800CDC9C->f23C == 0)
    {
        D_800CDC9C->f23C = 0xED8;
    }
    d -= 0x2BC;
    if (d <= 0)
    {
        d = 1;
    }
    v = b * D_800CDC9C->f23C / d;
    if (b < v)
    {
        v = b;
    }
    if (v < 0)
    {
        v = 0;
    }
    return v;
}

s32 func_80077E70(void)
{
    script->result = func_80077DA0(*(s32 *)SCRATCHPAD_ADDR(0x8), *(s32 *)SCRATCHPAD_ADDR(0x24));
    return 2;
}

void func_80077EA4(s32 a, s32 id, s32 cc, s32 d)
{
    s16 c = cc;
    s32 v = func_80077DA0(a, func_80074638(id, c, -1));

    v += d * v / 100;
    if (v >= 0x80)
    {
        v = 0x7F;
    }
    if (v < 0)
    {
        v = 0;
    }
    func_800744B0(id, c, (s16)v, 0, 2);
}

void func_80077F74(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s32 *p = D_800CDC9C->p54;
    s32 x = a - p[0x1F4 / 4];
    s32 y = b - p[0x1F8 / 4];
    s32 z = c - p[0x1FC / 4];
    func_80077EA4(x * x + y * y + z * z, d, e, 0);
}

void func_80077FF0(s32 a, s32 b, s32 c, s32 id, s32 d)
{
    func_80074C68(id, (s16)d, (s16)func_80086944(a, b, c), 1, 0);
}

void func_80078044(s32 *a, s32 b, s32 c, s32 d)
{
    func_80077FF0(a[0x1F4 / 4], a[0x1F8 / 4], a[0x1FC / 4], b, c);
    func_80077EA4(a[0x19C / 4], b, c, d);
}

void func_800780B8(u8 *a, s32 id, s32 c, s32 d)
{
    s32 r1 = csqrt(*(s32 *)(a + 0x19C));
    s32 r2 = csqrt(*(s32 *)(a + 0x1A0));
    s32 diff = (r2 >> 6) - (r1 >> 6);
    s32 v;
    s32 vol;

    if ((diff < 0 ? -diff : diff) < 5)
    {
        v = (s16)func_800752C4(id, (s16)c, -1);
    }
    else
    {
        s32 base = (s16)func_800752C4(id, (s16)c, -1);
        s32 k;
        s32 t;

        if (diff > 100)
        {
            diff = 100;
        }
        if (diff < -100)
        {
            diff = -100;
        }
        k = 1;
        if (diff < 0)
        {
            k = 2;
        }
        t = diff * 2;
        v = base + k * t / 100;
    }
    vol = v + d;
    if (vol < 0)
    {
        vol = 0;
    }
    if (vol >= 0x80)
    {
        vol = 0x7F;
    }
    func_8007514C(id, (s16)c, (s16)vol, 5, 2);
}

s16 func_80078204(s32 *a, s32 b, s32 c)
{
    if (a != 0)
    {
        func_80078044(a, b, c, 0);
    }
    return func_80073464(b, c, -2, -2);
}

s16 D_800CD1AE;
extern u8 *func_80083364(s32 *p);

s16 func_80078260(s32 *o, s32 b, s32 flags)
{
    s32 kind;
    s32 n;
    s32 v;
    s32 *p;
    s32 r;

    kind = flags & 0xF;
    if (kind == 0 || kind == 10 || kind == 6 || kind == 4)
    {
        if (o != NULL)
        {
            v = *(s16 *)((u8 *)o + 0x48C);
        }
        else
        {
            v = D_800CD1AE;
        }
        if (v == -1)
        {
            kind = D_800C15F4[D_800CD164][3];
        }
        else
        {
            kind = v;
        }
    }
    p = o;
    if (p == NULL)
    {
        p = D_800CDC9C->p54;
    }
    if (D_800CD164 == 8 && (*(u16 *)(NULLSAFE(u8 *, func_80083364(p)) + 0xE) & 0x200) && kind == 11)
    {
        kind = 3;
    }
    switch (kind)
    {
        case 0:
        case 1:
        case 2:
            n = 0x30;
            break;
        case 12:
        case 13:
            n = 0xA;
            break;
        case 8:
        case 9:
            n = 0xF;
            break;
        case 5:
        case 7:
            n = 0x14;
            break;
        case 3:
            n = 0x19;
            break;
        case 14:
        default:
            return -1;
    }
    n += (flags >> 8) - 1;
    if (o != NULL)
    {
        func_80078044(o, b, n, 0);
    }
    else
    {
        func_800744B0(b, (s16)n, -1, 0, 0);
        func_80074C68(b, (s16)n, -1, 1, 0);
    }
    r = func_80073464(b, n, -2, -2);
    if (o != NULL && kind != 5 && kind != 7)
    {
        *(s16 *)((u8 *)o + 0x48C) = kind;
    }
    else if (o == NULL && kind != 5 && kind != 7)
    {
        D_800CD1AE = kind;
    }
    return r;
}
s32 D_800CD13C;

/* Plays a sound for an actor. */
s32 func_80078480(s32 chance, s32 id, s16 *sounds, s32 count, s32 *used, s32 c, s32 force, s32 stream, s32 x, s32 y,
                  s32 z, s32 vol, s32 e)
{
    s32 n = -1;
    s32 dt;
    s32 flag;
    s32 pan;
    s32 vl;
    s32 *v;

    if (D_800CD148 == 0)
    {
        return 1;
    }
    if (stream != 0)
    {
        if (D_800CDC9C->f60 < D_800CD13C)
        {
            D_800CD13C = 0;
        }
        dt = D_800CDC9C->f60 - D_800CD13C;
        if (force == 0 && dt < D_800CD140)
        {
            return -1;
        }
        chance *= (11 - D_800CD148) * 3 / 10 + 1;
        if (dt > D_800CD144)
        {
            dt -= D_800CD144;
            chance >>= dt / ((10 - D_800CD148) * 30 + 150);
        }
    }
    if (chance == 0 || rand() % chance == 0)
    {
        if (count >= 2)
        {
            n = func_80078B90(count, used, c);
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
            if (func_800733F8(id, sounds[n], (s16)vol, 0, flag, e, func_800794B0) != 0)
            {
                func_8009B3A0();
                D_800CD150 = 1;
                func_80063528(D_800CDC9C->p54, 0x29, 1, 0x14);
                if (force == 0)
                {
                    D_800CD13C = D_800CDC9C->f60;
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
            pan = func_80086944(x, y, z);
            v = (s32 *)D_800CDC9C->p54;
            x -= v[0x7D];
            y -= v[0x7E];
            z -= v[0x7F];
            vl = func_80077DA0(x * x + y * y + z * z, vol);
            if (func_80097FE0() == 0 && func_80073360(id, sounds[n], (s16)vl, (s16)pan, 1, e) != 0)
            {
                func_8009B3A0();
                D_800CD150 = 0;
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

s32 D_800CD138;

void func_80078824(s32 a0, s32 a1, s16 *a2, s32 a3, s32 *a4, s32 a5, s32 a6)
{
    s32 d;
    s32 idx;

    if (D_800CDC9C->f60 < D_800CD138)
    {
        D_800CD138 = 0;
    }
    d = D_800CDC9C->f60 - D_800CD138;
    if (a6 != 0 || d >= 0xF)
    {
        if (D_800CD144 < d)
        {
            d -= D_800CD144;
            a0 >>= d / 150;
        }
        if (a0 == 0 || rand() % a0 == 0)
        {
            idx = 0;
            if (a3 >= 2)
            {
                idx = func_80078B90(a3, a4, a5);
            }
            if (func_80097FE0() != 0 && D_800CD150 != 0)
            {
                func_80097F9C();
                func_8009B3A0();
            }
            func_80073464(a1, a2[idx], -2, -2);
            func_8009B3A0();
            if (a3 >= 2)
            {
                *a4 |= 1 << idx;
            }
            D_800CD138 = D_800CDC9C->f60;
        }
    }
}

void func_800789D4(s32 a, s32 id, s16 *arr, s32 n, s32 *mask, s32 c, s32 x, s32 y, s32 z)
{
    s32 idx;
    s32 vol;
    s32 *p;
    s32 v;
    s16 *ap;

    if (a == 0 || rand() % a == 0)
    {
        idx = n >= 2 ? func_80078B90(n, mask, c) : 0;
        vol = func_80086944(x, y, z);
        ap = (s16 *)(idx * 2 + (s32)arr);
        p = D_800CDC9C->p54;
        x -= p[0x1F4 / 4];
        y -= p[0x1F8 / 4];
        z -= p[0x1FC / 4];
        v = func_80074638(id, *ap, -1);
        v = func_80077DA0(x * x + y * y + z * z, (s16)v);
        func_80073464(id, *ap, (s16)v, (s16)vol);
        if (n >= 2)
        {
            *mask |= 1 << idx;
        }
        D_800CD138 = D_800CDC9C->f60;
    }
}

s32 func_80078B90(s32 n, s32 *mask, s32 c)
{
    s32 i = rand() % n;
    s32 start = i;
    s32 m = *mask;
    while (((m >> i) & 1) || ((c >> i) & 1))
    {
        i++;
        if (i >= n)
        {
            i = 0;
        }
        if (i == start)
        {
            if (c == 0)
            {
                *mask = 0;
                break;
            }
            m = *mask &= c;
        }
    }
    return i;
}

s32 func_80078C70(void)
{
    func_80073464(ARG(0), ARG_S16(1), -1, -2);
    return 2;
}

s32 func_80078CA4(void)
{
    func_80073464(ARG(0), ARG_S16(1), ARG_S16(2), -2);
    return 2;
}

s32 func_80078CDC(void)
{
    func_80073464(ARG(0), ARG_S16(1), ARG_S16(2), ARG_S16(3));
    return 2;
}

s32 func_80078D1C(void)
{
    func_800744B0(ARG(0), ARG_S16(1), ARG_S16(2), ARG_S16(3), ARG_S16(4));
    return 2;
}

s32 func_80078D64(void)
{
    script->result = func_80074638(ARG(0), ARG_S16(1), ARG_S16(2));
    return 2;
}

s32 func_80078DA8(void)
{
    func_80075468(ARG(0), ARG_S16(1));
    return 2;
}

s32 func_80078DD8(void)
{
    func_80073360(ARG(0), ARG_S16(1), 0x7F, 0, 0, 0);
    return 2;
}

s32 func_80078E14(void)
{
    func_800729E0(0, ARG_S16(0));
    func_800729E0(1, ARG_S16(1));
    func_800729E0(2, ARG_S16(2));
    return 2;
}

s32 func_80078E5C(void)
{
    func_80076D74(ARG(0));
    return 2;
}

s32 func_80078E84(void)
{
    script->result = func_80097C1C(*(s32 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}

s32 func_80078EB0(void)
{
    func_80097BDC(ARG(0), ARG_U8(1));
    return 2;
}

s32 func_80078EE0(void)
{
    func_80097C30(*(u8 *)&ARG(0));
    return 2;
}

s32 func_80078F08(void)
{
    script->result = func_80097C54();
    return 2;
}

s32 func_80078F2C(void)
{
    script->result = func_80097D68(*(s32 *)SCRATCHPAD_ADDR(0x8));
    return 2;
}

s32 func_80078F58(void)
{
    s32 a = ARG(0);
    s32 b = ARG(1);
    if (a < 0)
    {
        a = 0;
    }
    if (a >= 16)
    {
        a = 15;
    }
    if (b < 0)
    {
        b = 0;
    }
    if (b >= 16)
    {
        b = 15;
    }
    func_80097D18(a, b, ARG(2), ARG(3), ARG(4));
    return 2;
}

s32 func_80078FD4(void)
{
    s32 a = ARG(0);
    s32 b = ARG(1);
    s32 v0;
    s32 v1;
    s32 v2;
    if (a < 0)
    {
        a = 0;
    }
    if (a >= 16)
    {
        a = 15;
    }
    if (b < 0)
    {
        b = 0;
    }
    if (b >= 16)
    {
        b = 15;
    }
    func_80097CBC(a, b, &v0, &v1, &v2);
    switch (ARG(2))
    {
        case 0:
            script->result = v0;
            break;
        case 1:
            script->result = v1;
            break;
        case 2:
            script->result = v2;
            break;
    }
    return 2;
}

void func_800790A4(void)
{
    if (D_800C1574[0] != 0)
    {
        D_800C1584 = 1;
        return;
    }
    if (D_800CDCB0 != 0)
    {
        if (D_800CD124 != 0)
        {
            func_800734D8(D_800CDCB0, D_800C15F4[D_800CD168][0], -1, -2);
            D_800CD124 = 0;
            return;
        }
        func_8007784C(-1);
    }
}

s32 func_80079138(void)
{
    func_800790A4();
    return 2;
}

s32 func_80079158(void)
{
    if (D_800C1574[0] == 0)
    {
        func_800738D0();
    }
    return 2;
}

s32 func_80079184(void)
{
    func_80073360(ARG(0), ARG_S16(1), 0x7F, 0, 0, 0);
    return 2;
}

s32 func_800791C0(void)
{
    func_8007514C(ARG(0), ARG_S16(1), ARG_S16(2), ARG_S16(3), ARG_S16(4));
    return 2;
}

s32 func_80079208(void)
{
    script->result = func_800752C4(ARG(0), ARG_S16(1), ARG_S16(2));
    return 2;
}

s32 func_8007924C(void)
{
    script->result = func_80077904();
    return 2;
}

s32 func_80079270(void)
{
    script->result = func_8007793C();
    return 2;
}

s32 func_80079294(void)
{
    script->result = func_8007798C();
    return 2;
}

s32 func_800792B8(void)
{
    func_800754A4();
    return 2;
}

s32 func_800792D8(void)
{
    func_800754D4();
    return 2;
}

s32 func_800792F8(void)
{
    func_80075500(ARG_S16(0), ARG_S16(1));
    return 2;
}

s32 func_80079328(void)
{
    if ((u32)ARG(0) < 3)
    {
        script->result = func_800729C8(ARG(0));
    }
    return 2;
}

s32 func_80079364(char *name)
{
    s32 i = 0;
    char *p = D_800C15AC[0].name;

    while (strcmp(D_800CD198, p) != 0)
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

s32 func_800793E0(void)
{
    s32 i;
    s32 **p;
    for (i = 0, p = D_800C1554; i < 8; i++, p++)
    {
        if (*p == 0)
        {
            return i;
        }
    }
    return -1;
}

s32 func_80079418(s32 a)
{
    s32 i;
    s32 **p;
    for (i = 0, p = D_800C1554; i < 8; i++, p++)
    {
        if (*p != 0 && **p == a)
        {
            return i;
        }
    }
    return -1;
}

void func_80079460(s32 id, char *name, char *buf)
{
    sprintf(buf, D_80035604, id & 0xFF, (id >> 8) & 0xFF, (id >> 16) & 0xFF, (u32)id >> 24, name);
}

void func_800794B0(void)
{
    D_800CD150 = 0;
    func_80063528(D_800CDC9C->p54, 0x29, 1, 0);
}

void func_800794E8(s32 a)
{
    D_800CD144 = (11 - a) * 600;
    D_800CD148 = a;
    D_800CD140 = ((12 - a) >> 2) * 180;
}

s32 func_80079538(void)
{
    func_800794E8(ARG(0));
    return 2;
}

s32 func_80079560(void)
{
    script->result = D_800CD148;
    return 2;
}

void func_80079574(void)
{
    s32 v = func_80078B90(10, D_800CD1B0, 0);
    func_80073464(0x31306C62, D_800C1C8C[v], -2, -2);
}

void func_800795C4(void)
{
    s32 v = func_80078B90(8, D_800CD1B4, 0);
    func_80073464(0x4C4C4853, D_800C1CA0[v], -2, -2);
}

s32 func_80079614(void)
{
    char tmp[64];
    char buf[64];
    s32 max = 0;
    s32 i = 0;
    s32 j;
    s32 n;

    while (strcmp(D_800C15AC[i].name, D_800CD198) != 0)
    {
        for (j = 0; j < D_800C15D8[i][0]; j++)
        {
            func_80079460(D_800C15B8[i][j], D_800CD184, tmp);
            if (strncmp(tmp, D_800CD188, 2) == 0 || strncmp(tmp, D_800CD18C, 2) == 0)
            {
                sprintf(buf, D_800CD17C, D_80035530, tmp);
                n = func_80052C10(buf);
                if (max < n)
                {
                    max = n;
                }
            }
        }
        i++;
    }
    func_8009B3A0();
    return max;
}

s32 func_80079770(void)
{
    char buf[64];
    char *p;
    char *q;
    char *base;
    s32 max = 0;
    s32 n;
    base = (char *)D_800C15AC;
    q = base + 0x3C;
    p = base;
    while (strcmp(p, D_800CD198) != 0)
    {
        sprintf(buf, D_80035610, q);
        n = func_80052C10(buf);
        if (max < n)
        {
            max = n;
        }
        q += 0x50;
        p += 0x50;
    }
    func_8009B3A0();
    return max;
}

s32 func_80079810(void)
{
    func_80076698((void *)SCRATCHPAD_ADDR(0xC));
    return 2;
}

s32 func_80079834(void)
{
    func_80076C68((void *)SCRATCHPAD_ADDR(0xC));
    return 2;
}

s32 func_80079858(void)
{
    func_80076C94((void *)SCRATCHPAD_ADDR(0xC));
    return 2;
}

s32 func_8007987C(void)
{
    SsUtAllKeyOff(0);
    return 2;
}

s32 *func_8007989C(s32 i, s32 id)
{
    s32 j;
    s32 end;
    s32 off;
    u8 *p;

    j = D_800C1D08[i].hi.start;
    end = D_800C1D08[i].hi.start + D_800C1D10[i].num.count;
    for (off = j * 4; j < end; j++, off += 4)
    {
        if (*((u8 *)D_801F28E0 + off) == id)
        {
            p = (u8 *)D_801F28E0;
            p += off;
            return (s32 *)p;
        }
    }
    return 0;
}

s32 func_80079934(s32 a, s32 id)
{
    s32 *p = func_8007989C(a, id);
    s32 v;
    if (p == 0)
    {
        v = -1;
    }
    else
    {
        v = (*p << 12) >> 20;
    }
    return v;
}

s32 func_80079974(s32 a, s32 id)
{
    s32 *p = func_8007989C(a, id);
    s32 v;
    if (p == 0)
    {
        v = -1;
    }
    else
    {
        v = *p >> 20;
    }
    return v;
}

void func_800799B0(s32 i, s32 id, s32 a, s32 b)
{
    if (D_800C1D08[i].num8.count == 0)
    {
        D_800C1D08[i].hi.start = D_800CD1B8;
    }
    D_801F28E0[D_800CD1B8].id = id;
    D_801F28E0[D_800CD1B8].a = a;
    D_801F28E0[D_800CD1B8].b = b;
    D_800CD1B8++;
    D_800C1D08[i].num8.count++;
}

s16 *func_80079ABC(s32 i)
{
    if (D_800C1D10[i].mid.count == 0)
    {
        D_800C1D0C[i].hi.start = D_800CD1B8;
    }
    D_800C1D10[i].mid.count = D_800C1D10[i].mid.count + 1;
    D_800CD1B8 += 2;
    return (s16 *)(D_801F28D8 + D_800CD1B8 * 4);
}

void func_80079B80(s32 i, s32 a, s32 b)
{
    s32 idx = D_800CD1B8;

    if (D_800C1D08[i].top.count == 0)
    {
        D_800C1D10[i].lo.base = D_800CD1B8;
    }
    if (a == -1)
    {
        idx = D_800C1D10[i].lo.base;
        if (D_800C1D08[i].top.count != 0)
        {
            goto store;
        }
    }
    D_800C1D08[i].top.count++;
    D_800CD1B8++;
store:
    ((s16 *)D_801F28E0)[idx * 2] = a;
    D_801F28E2[idx * 2] = b;
}

/* Initialised data (.data) of this file. */
s32 *D_800C1554[8] = {0};
s32 D_800C1574[14] = {0, -1, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0};
/* Per-level sound setup: sound bank ids, music file and VAB names. */
BlastoSongEntry D_800C15AC[22] = {
    {"DEFAULT",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "SPORT1",
     "SPORT1",
     {0, 1, 12, 2}},
    {"SHELL", {ID4('S', 'H', 'L', 'L')}, 1, "THEME", "THEME", {0, 4, 50, 2}},
    {"BABES",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "BABE",
     "BABE",
     {0, 1, 25, 2}},
    {"SPORT1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "SPORT1",
     "SPORT1",
     {0, 1, 25, 2}},
    {"SPORT2",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "SPORT2",
     "SPORT2",
     {0, 1, 25, 2}},
    {"SPORT3",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '1'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "SPORT3",
     "SPORT3",
     {0, 1, 25, 2}},
    {"SWAMP_A",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2')},
     5,
     "SWAMP",
     "SWAMP",
     {0, 1, 25, 4}},
    {"SWAMPSWM",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2')},
     5,
     "DSWIM",
     "DSWIM",
     {0, 1, 12, 12}},
    {"DESERT1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3')},
     5,
     "DESERT",
     "DESERT",
     {0, 1, 12, 12}},
    {"DESRTANT",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3')},
     5,
     "DESRTANT",
     "DESERT",
     {1, 1, 12, 12}},
    {"DESRTSWM",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2')},
     5,
     "DSWIM",
     "DSWIM",
     {0, 3, 31, 12}},
    {"VORTEX",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', 'v', 't')},
     5,
     "DESERT",
     "DESERT",
     {0, 1, 12, 12}},
    {"VORTCITY",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', 'v', 't')},
     5,
     "CITY",
     "CITY",
     {0, 1, 25, 12}},
    {"CITY1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "CITY",
     "CITY",
     {0, 1, 25, 2}},
    {"CITY2",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "CITY",
     "CITY",
     {0, 1, 25, 2}},
    {"CITY3",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '2'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '2')},
     5,
     "DSWIM",
     "DSWIM",
     {0, 3, 31, 9}},
    {"SPIRE1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3')},
     5,
     "SPIRES",
     "SPIRES",
     {0, 3, 25, 13}},
    {"FORT1",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '4'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "FORTRESS",
     "FORTRESS",
     {0, 3, 27, 2}},
    {"FORT5",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', 'r', 'b'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '1')},
     5,
     "ROBOT",
     "ROBOT",
     {0, 3, 27, 2}},
    {"FORT7",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3')},
     5,
     "CAVERNS",
     "CAVERNS",
     {0, 3, 31, 12}},
    {"FORT8",
     {ID4('a', 'm', 'f', 'x'), ID4('b', 'l', '0', '1'), ID4('e', 'n', '0', '3'), ID4('b', 'd', '0', '1'),
      ID4('a', 'm', '0', '3')},
     5,
     "CAVERNS",
     "CAVERNS",
     {0, 3, 31, 12}},
    {"NULL", {0}, 0, "NULL", "", {0, 0, 0, 0}},
};
s16 D_800C1C8C[10] = {28, 2, 3, 4, 5, 6, 7, 8, 20, 23};
#ifdef PLATFORM_PC
/* On the PS1 D_800C1CA0, D_800C1CC4, D_800C1CD8 and D_800C3690 are one run
 * of memory that the code also reads through other names: the 80 AnimSets
 * at D_800C1CB0 cover 0x800C1CB0-0x800C3BF0. PC keeps it one object; the
 * other names are placed inside it at link time (tools/coff_alias.py). */
s16 D_800C1CA0[0x1F50 / 2] = {3, 4, 5, 6, 7, 8, 9, 10};
#else
s16 D_800C1CA0[18] = {3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 D_800C1CC4[20] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 D_800C1CD8[0x19B8] = {0};
u8 D_800C3690[0x560] = {0};
#endif
