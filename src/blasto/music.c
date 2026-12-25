/*
 * music.c: music sequence control.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "music.h"

s32 D_800CD69C;
s16 D_800CD6A0;
s16 D_800CD6A2;

#include <libsnd.h>

/* A stored macro: length and its command bytes. */
typedef struct MusMacro
{
    /* 0x00 */ s32 n;
    /* 0x04 */ u8 data[16];
} MusMacro; /* size 0x14 */

extern s32 D_800C4844[32]; /* channel mute masks per sequence */
extern u8 D_800C48C4[32];  /* skip state per sequence */
extern u8 D_800C48E4[32];  /* pending argument count per sequence */
extern u8 D_800C4904[32];  /* pending command per sequence */
extern u8 D_800C4924[32];  /* slot index per sequence */
s16 D_800CD6A4;
u8 D_800CD6A6; /* queued extra sequences in D_800CDB08 */
u8 D_800CD6A7; /* sequence bank selected by command 8 */
extern u8 D_800CDB08[8];
extern MusMacro D_801F9AB0[];
extern void func_8007CC08(void);

/* Handles one marker of a playing sequence. */
s32 func_80096AE8(s16 access, s16 seq, s16 data)
{
    s16 l;
    s16 r;
    s32 i;
    s32 j;
    s32 v;
    u8 *p;
    u8 sel;

    func_8007CC08();
    if (access == -1)
    {
        for (i = 7, p = &D_800CDB08[7]; i >= 0; i--)
        {
            *p-- = 0;
        }
        for (i = 0; i < 32; i++)
        {
            D_800C48C4[i] = 0;
            D_800C48E4[i] = 0;
            D_800C4904[i] = 0;
            D_800C4924[i] = 0;
            D_800C4844[i] = 0;
        }
        for (i = 0; i < 16; i++)
        {
            D_800CE108[i].unk0 = 0;
            D_800CE108[i].unk1 = 0;
            for (j = 0; j < 16; j++)
            {
                D_800CE108[i].a[j] = 0;
                D_800CE108[i].b[j] = 0;
                D_800CE108[i].c[j] = 0;
            }
            D_800CE108[i].pad[0] = 0;
            D_800CE108[i].pad[1] = 0;
        }
        D_800CD6A6 = 0;
        return 0;
    }
    if (D_800C48E4[seq] != 0)
    {
        switch (D_800C4904[seq])
        {
            case 3:
                D_800C48E4[seq] = 1;
                D_800C4904[seq] = 11;
                D_800CE108[D_800C4924[seq]].unk0 = data;
                break;
            case 11:
                D_800CE108[D_800C4924[seq]].unk1 = data;
                D_800C4904[seq] = 4;
                D_800C48E4[seq] = D_800CE108[D_800C4924[seq]].unk0 * 3;
                break;
            case 4:
                i = (D_800C48E4[seq] - 1) / 3;
                j = D_800C48E4[seq] % 3;
                if (j == 0)
                {
                    D_800CE108[D_800C4924[seq]].a[i] = data;
                }
                else if (j == 2)
                {
                    D_800CE108[D_800C4924[seq]].b[i] = data;
                }
                else if (j == 1)
                {
                    D_800CE108[D_800C4924[seq]].c[i] = data;
                }
                D_800C48E4[seq]--;
                break;
            case 1:
                if (D_800C48C4[seq] == 0)
                {
                    D_800CDB10[D_800C4924[seq]] = data;
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                D_800C48E4[seq]--;
                break;
            case 2:
                if (D_800C48C4[seq] == 0)
                {
                    if (D_800CDB10[D_800C4924[seq]] != data)
                    {
                        D_800C48C4[seq] = 1;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                D_800C48E4[seq]--;
                break;
            case 8:
                if (D_800C48C4[seq] == 0)
                {
                    if (D_800CD69C < data + 1)
                    {
                        D_800C48C4[seq] = 1;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                D_800C48E4[seq]--;
                break;
            case 9:
                if (D_800C48C4[seq] == 0)
                {
                    if (D_800CD69C != data)
                    {
                        D_800C48C4[seq] = 1;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                D_800C48E4[seq]--;
                break;
            case 10:
                if (D_800C48C4[seq] == 0)
                {
                    if (data - 1 < D_800CD69C)
                    {
                        D_800C48C4[seq] = 1;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                D_800C48E4[seq]--;
                break;
            case 12:
                if (D_800C48C4[seq] == 0)
                {
                    if (D_800C48E4[seq] == 2)
                    {
                        D_800C4924[seq] = data - 1;
                    }
                    else if (data - 1 < D_800CDB10[D_800C4924[seq]])
                    {
                        D_800C48C4[seq] = 1;
                    }
                }
                else if (D_800C48E4[seq] == 1 && D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                D_800C48E4[seq]--;
                break;
            case 13:
                if (D_800C48C4[seq] == 0)
                {
                    if (D_800C48E4[seq] == 2)
                    {
                        D_800C4924[seq] = data - 1;
                    }
                    else if (D_800CDB10[D_800C4924[seq]] < data + 1)
                    {
                        D_800C48C4[seq] = 1;
                    }
                }
                else if (D_800C48E4[seq] == 1 && D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                D_800C48E4[seq]--;
                break;
            case 14:
                D_800C4924[seq] = data - 1;
                D_800C48E4[seq] = 1;
                D_800C4904[seq] = 15;
                break;
            case 15:
                D_800C48E4[seq] = 1;
                D_800C4904[seq] = 16;
                D_801F9AB0[D_800C4924[seq]].n = data;
                break;
            case 16:
                D_801F9AB0[D_800C4924[seq]].data[D_800C48E4[seq] - 1] = data;
                D_800C48E4[seq]++;
                if (D_801F9AB0[D_800C4924[seq]].n < D_800C48E4[seq])
                {
                    D_800C48E4[seq] = 0;
                }
                break;
        }
    }
    else
    {
        switch (data)
        {
            case 0x00:
            case 0x01:
            case 0x02:
                D_800C48E4[seq] = 1;
                D_800C4924[seq] = 0;
                D_800C4904[seq] = data + 8;
                break;
            case 0x03:
                if (D_800C48C4[seq] == 0)
                {
                    SsSepStop(access, seq);
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x04:
                if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 2;
                }
                break;
            case 0x05:
                if (D_800C48C4[seq] == 2)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x06:
                D_800C48E4[seq] = 2;
                D_800C4904[seq] = 12;
                break;
            case 0x07:
                D_800C48E4[seq] = 2;
                D_800C4904[seq] = 13;
                break;
            case 0x08:
                if (D_800C48C4[seq] == 0)
                {
                    D_800CD6A7 = 1;
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x0B:
                D_800C48E4[seq] = 1;
                D_800C4904[seq] = 14;
                break;
            case 0x0C:
            case 0x0D:
            case 0x0E:
            case 0x0F:
                if (D_800C48C4[seq] == 0)
                {
                    D_800CD6A4 = 1;
                    for (i = 0; i < D_801F9AB0[data - 12].n; i++)
                    {
                        if (D_800CD6A4 == 0)
                        {
                            break;
                        }
                        func_80096AE8(access, seq, D_801F9AB0[data - 12].data[i]);
                    }
                    D_800CD6A4 = 0;
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
                if (D_800C48C4[seq] == 0)
                {
                    D_800CD6A4 = 0;
                    SsSepStop(access, seq);
                    func_80075BAC(D_800CD6A0, D_800CD6A2, &l, &r, 1);
                    SsSepSetVol(access, D_800CDB10[data - 0x10] - 1, l, r);
                    SsSepPlay(access, D_800CDB10[data - 0x10] - 1, 1, 0);
                    if (D_800CD6A6 != 0)
                    {
                        for (i = 0; i < D_800CD6A6; i++)
                        {
                            SsSepSetVol(access, D_800CDB08[i], l, r);
                            SsSepPlay(access, D_800CDB08[i], 1, 0);
                        }
                        D_800CD6A6 = 0;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
                if (D_800C48C4[seq] == 0)
                {
                    D_800CDB08[D_800CD6A6] = D_800CDB10[data - 0x18] - 1;
                    D_800CD6A6++;
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2A:
            case 0x2B:
            case 0x2C:
            case 0x2D:
            case 0x2E:
            case 0x2F:
                D_800C48E4[seq] = 1;
                D_800C4924[seq] = data - 0x20;
                D_800C48C4[seq] = 0;
                D_800C4904[seq] = 3;
                break;
            case 0x30:
            case 0x31:
            case 0x32:
            case 0x33:
            case 0x34:
            case 0x35:
            case 0x36:
            case 0x37:
            case 0x38:
            case 0x39:
            case 0x3A:
            case 0x3B:
            case 0x3C:
            case 0x3D:
            case 0x3E:
            case 0x3F:
                if (D_800C48C4[seq] == 0)
                {
                    D_800C4924[seq] = data - 0x30;
                    sel = D_800CE108[D_800C4924[seq]].unk1;
                    if (sel == 0)
                    {
                        v = D_800CD69C;
                    }
                    else
                    {
                        v = D_800CDB10[sel - 1];
                    }
                    for (i = 0; i < D_800CE108[D_800C4924[seq]].unk0; i++)
                    {
                        if (D_800CE108[D_800C4924[seq]].b[i] - 1 < v && v < D_800CE108[D_800C4924[seq]].c[i] + 1)
                        {
                            D_800C4844[seq] &= ~(1 << (D_800CE108[D_800C4924[seq]].a[i] - 1));
                        }
                        else
                        {
                            D_800C4844[seq] |= 1 << (D_800CE108[D_800C4924[seq]].a[i] - 1);
                        }
                    }
                    SsChannelMute(access, seq, D_800C4844[seq]);
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
            case 0x46:
            case 0x47:
            case 0x48:
            case 0x49:
            case 0x4A:
            case 0x4B:
            case 0x4C:
            case 0x4D:
            case 0x4E:
            case 0x4F:
                if (D_800C48C4[seq] == 0)
                {
                    D_800CD6A4 = 0;
                    SsSepStop(access, seq);
                    func_80075BAC(D_800CD6A0, D_800CD6A2, &l, &r, 1);
                    SsSepSetVol(access, data - 0x40 + D_800CD6A7 * 16, l, r);
                    SsSepPlay(access, data - 0x40 + D_800CD6A7 * 16, 1, 0);
                    D_800CD6A7 = 0;
                    if (D_800CD6A6 != 0)
                    {
                        for (i = 0; i < D_800CD6A6; i++)
                        {
                            SsSepSetVol(access, D_800CDB08[i], l, r);
                            SsSepPlay(access, D_800CDB08[i], 1, 0);
                        }
                        D_800CD6A6 = 0;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x50:
            case 0x51:
            case 0x52:
            case 0x53:
            case 0x54:
            case 0x55:
            case 0x56:
            case 0x57:
            case 0x58:
            case 0x59:
            case 0x5A:
            case 0x5B:
            case 0x5C:
            case 0x5D:
            case 0x5E:
            case 0x5F:
                if (D_800C48C4[seq] == 0)
                {
                    D_800CDB08[D_800CD6A6] = data - 0x50 + D_800CD6A7 * 16;
                    D_800CD6A7 = 0;
                    D_800CD6A6++;
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x60:
            case 0x61:
            case 0x62:
            case 0x63:
            case 0x64:
            case 0x65:
            case 0x66:
            case 0x67:
                D_800C48E4[seq] = 1;
                D_800C4924[seq] = data - 0x60;
                D_800C4904[seq] = 1;
                break;
            case 0x68:
            case 0x69:
            case 0x6A:
            case 0x6B:
            case 0x6C:
            case 0x6D:
            case 0x6E:
            case 0x6F:
                if (D_800C48C4[seq] == 0)
                {
                    if (D_800CDB10[data - 0x68] < 126)
                    {
                        D_800CDB10[data - 0x68]++;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x70:
            case 0x71:
            case 0x72:
            case 0x73:
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77:
                if (D_800C48C4[seq] == 0)
                {
                    if (D_800CDB10[data - 0x70] != 0)
                    {
                        D_800CDB10[data - 0x70]--;
                    }
                }
                else if (D_800C48C4[seq] == 1)
                {
                    D_800C48C4[seq] = 0;
                }
                break;
            case 0x78:
            case 0x79:
            case 0x7A:
            case 0x7B:
            case 0x7C:
            case 0x7D:
            case 0x7E:
            case 0x7F:
                D_800C48E4[seq] = 1;
                D_800C4924[seq] = data - 0x78;
                D_800C4904[seq] = 2;
                break;
        }
    }
    return 0;
}

void func_80097BDC(s32 idx, s16 val)
{
    if (val >= 0x80)
    {
        val = 0x7F;
    }
    if (val < 0)
    {
        val = 0;
    }
    D_800CDB10[idx] = val;
}

u8 func_80097C1C(s32 i)
{
    return D_800CDB10[i];
}

void func_80097C30(u8 a0)
{
    if (a0 >= 0x80)
    {
        a0 = 0x7F;
    }
    D_800CD69C = a0;
}

u8 func_80097C54(void)
{
    return *(u8 *)&D_800CD69C;
}

void func_80097C60(void)
{
    s32 i;
    s32 *p;
    for (i = 15, p = &D_800C4880; i >= 0; i--)
    {
        *p-- = 0;
    }
}

void func_80097C84(s16 a0, s16 a1)
{
    D_800CD6A0 = a0;
    D_800CD6A2 = a1;
}

s32 func_80097C94(void)
{
    return func_80096AE8(-1, 0, 0);
}

void func_80097CBC(s32 slot, s32 i, s32 *a, s32 *b, s32 *c)
{
    *a = D_800CE108[slot].a[i];
    *b = D_800CE108[slot].b[i];
    *c = D_800CE108[slot].c[i];
}

void func_80097D18(s32 slot, s32 i, u8 a, u8 b, s32 c)
{
    D_800CE108[slot].a[i] = a;
    D_800CE108[slot].b[i] = b;
    D_800CE108[slot].c[i] = c;
}

u8 func_80097D68(s32 i)
{
    return D_800CE108[i].unk0;
}

/* Initialised data (.data) of this file. */
/* Channel mute masks per sequence. */
s32 D_800C4844[32] = {0};
u8 D_800C48C4[32] = {0};
u8 D_800C48E4[32] = {0};
u8 D_800C4904[32] = {0};
u8 D_800C4924[32] = {0};
