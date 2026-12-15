/*
 * seqmark.c: the sequence marker callback (SsSetMarkCallback), which drives
 * channel muting and queued sequences from markers in the music data.
 */

#include "seqmark.h"
#include "gp.h"
#include "sound.h"
#include "soundsys.h"

/* Tentative here; sound.c holds the definitions (accessed %gp_rel). */
s32 D_8008368C;
s16 D_80083690;
s16 D_80083692;
s16 D_80083694;
u8 D_80083696; /* queued sequence count */
u8 D_80083697; /* bank select */

s32 func_8004F7A4(s16 access, s16 seq, s16 data)
{
    s16 l;
    s16 r;
    s32 i;
    s32 j;
    s32 v;
    u8 *p;
    u8 sel;

    func_8005E8F4();
    if (access == -1)
    {
        for (i = 7, p = &D_80083B28[7]; i >= 0; i--)
        {
            *p-- = 0;
        }
        for (i = 0; i < 32; i++)
        {
            D_8007A450[i] = 0;
            D_8007A470[i] = 0;
            D_8007A490[i] = 0;
            D_8007A4B0[i] = 0;
            D_8007A3D0[i] = 0;
        }
        for (i = 0; i < 16; i++)
        {
            D_800840F8[i].count = 0;
            D_800840F8[i].sel = 0;
            for (j = 0; j < 16; j++)
            {
                D_800840F8[i].ch[j] = 0;
                D_800840F8[i].lo[j] = 0;
                D_800840F8[i].hi[j] = 0;
            }
            D_800840F8[i].unk32 = 0;
            D_800840F8[i].unk33 = 0;
        }
        D_80083696 = 0;
        return 0;
    }
    if (D_8007A470[seq] != 0)
    {
        switch (D_8007A490[seq])
        {
            case 3:
                D_8007A470[seq] = 1;
                D_8007A490[seq] = 11;
                D_800840F8[D_8007A4B0[seq]].count = data;
                break;
            case 11:
                D_800840F8[D_8007A4B0[seq]].sel = data;
                D_8007A490[seq] = 4;
                D_8007A470[seq] = D_800840F8[D_8007A4B0[seq]].count * 3;
                break;
            case 4:
                i = (D_8007A470[seq] - 1) / 3;
                j = D_8007A470[seq] % 3;
                if (j == 0)
                {
                    D_800840F8[D_8007A4B0[seq]].ch[i] = data;
                }
                else if (j == 2)
                {
                    D_800840F8[D_8007A4B0[seq]].lo[i] = data;
                }
                else if (j == 1)
                {
                    D_800840F8[D_8007A4B0[seq]].hi[i] = data;
                }
                D_8007A470[seq]--;
                break;
            case 1:
                if (D_8007A450[seq] == 0)
                {
                    D_80083B30[D_8007A4B0[seq]] = data;
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                D_8007A470[seq]--;
                break;
            case 2:
                if (D_8007A450[seq] == 0)
                {
                    if (D_80083B30[D_8007A4B0[seq]] != data)
                    {
                        D_8007A450[seq] = 1;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                D_8007A470[seq]--;
                break;
            case 8:
                if (D_8007A450[seq] == 0)
                {
                    if (D_8008368C < data + 1)
                    {
                        D_8007A450[seq] = 1;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                D_8007A470[seq]--;
                break;
            case 9:
                if (D_8007A450[seq] == 0)
                {
                    if (D_8008368C != data)
                    {
                        D_8007A450[seq] = 1;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                D_8007A470[seq]--;
                break;
            case 10:
                if (D_8007A450[seq] == 0)
                {
                    if (data - 1 < D_8008368C)
                    {
                        D_8007A450[seq] = 1;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                D_8007A470[seq]--;
                break;
            case 12:
                if (D_8007A450[seq] == 0)
                {
                    if (D_8007A470[seq] == 2)
                    {
                        D_8007A4B0[seq] = data - 1;
                    }
                    else if (data - 1 < D_80083B30[D_8007A4B0[seq]])
                    {
                        D_8007A450[seq] = 1;
                    }
                }
                else if (D_8007A470[seq] == 1 && D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                D_8007A470[seq]--;
                break;
            case 13:
                if (D_8007A450[seq] == 0)
                {
                    if (D_8007A470[seq] == 2)
                    {
                        D_8007A4B0[seq] = data - 1;
                    }
                    else if (D_80083B30[D_8007A4B0[seq]] < data + 1)
                    {
                        D_8007A450[seq] = 1;
                    }
                }
                else if (D_8007A470[seq] == 1 && D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                D_8007A470[seq]--;
                break;
            case 14:
                D_8007A4B0[seq] = data - 1;
                D_8007A470[seq] = 1;
                D_8007A490[seq] = 15;
                break;
            case 15:
                D_8007A470[seq] = 1;
                D_8007A490[seq] = 16;
                D_801BD330[D_8007A4B0[seq]].count = data;
                break;
            case 16:
                D_801BD330[D_8007A4B0[seq]].data[D_8007A470[seq] - 1] = data;
                D_8007A470[seq]++;
                if (D_801BD330[D_8007A4B0[seq]].count < D_8007A470[seq])
                {
                    D_8007A470[seq] = 0;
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
                D_8007A470[seq] = 1;
                D_8007A4B0[seq] = 0;
                D_8007A490[seq] = data + 8;
                break;
            case 0x03:
                if (D_8007A450[seq] == 0)
                {
                    SsSepStop(access, seq);
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                break;
            case 0x04:
                if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 2;
                }
                break;
            case 0x05:
                if (D_8007A450[seq] == 2)
                {
                    D_8007A450[seq] = 0;
                }
                break;
            case 0x06:
                D_8007A470[seq] = 2;
                D_8007A490[seq] = 12;
                break;
            case 0x07:
                D_8007A470[seq] = 2;
                D_8007A490[seq] = 13;
                break;
            case 0x08:
                if (D_8007A450[seq] == 0)
                {
                    D_80083697 = 1;
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
                }
                break;
            case 0x0B:
                D_8007A470[seq] = 1;
                D_8007A490[seq] = 14;
                break;
            case 0x0C:
            case 0x0D:
            case 0x0E:
            case 0x0F:
                if (D_8007A450[seq] == 0)
                {
                    D_80083694 = 1;
                    for (i = 0; i < D_801BD330[data - 12].count; i++)
                    {
                        if (D_80083694 == 0)
                        {
                            break;
                        }
                        func_8004F7A4(access, seq, D_801BD330[data - 12].data[i]);
                    }
                    D_80083694 = 0;
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                if (D_8007A450[seq] == 0)
                {
                    D_80083694 = 0;
                    SsSepStop(access, seq);
                    func_8004BAB4(D_80083690, D_80083692, &l, &r, 1);
                    SsSepSetVol(access, D_80083B30[data - 0x10] - 1, l, r);
                    SsSepPlay(access, D_80083B30[data - 0x10] - 1, 1, 0);
                    if (D_80083696 != 0)
                    {
                        for (i = 0; i < D_80083696; i++)
                        {
                            SsSepSetVol(access, D_80083B28[i], l, r);
                            SsSepPlay(access, D_80083B28[i], 1, 0);
                        }
                        D_80083696 = 0;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                if (D_8007A450[seq] == 0)
                {
                    D_80083B28[D_80083696] = D_80083B30[data - 0x18] - 1;
                    D_80083696++;
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                D_8007A470[seq] = 1;
                D_8007A4B0[seq] = data - 0x20;
                D_8007A450[seq] = 0;
                D_8007A490[seq] = 3;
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
                if (D_8007A450[seq] == 0)
                {
                    D_8007A4B0[seq] = data - 0x30;
                    sel = D_800840F8[D_8007A4B0[seq]].sel;
                    if (sel == 0)
                    {
                        v = D_8008368C;
                    }
                    else
                    {
                        v = D_80083B30[sel - 1];
                    }
                    for (i = 0; i < D_800840F8[D_8007A4B0[seq]].count; i++)
                    {
                        if (D_800840F8[D_8007A4B0[seq]].lo[i] - 1 < v && v < D_800840F8[D_8007A4B0[seq]].hi[i] + 1)
                        {
                            D_8007A3D0[seq] &= ~(1 << (D_800840F8[D_8007A4B0[seq]].ch[i] - 1));
                        }
                        else
                        {
                            D_8007A3D0[seq] |= 1 << (D_800840F8[D_8007A4B0[seq]].ch[i] - 1);
                        }
                    }
                    SsChannelMute(access, seq, D_8007A3D0[seq]);
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                if (D_8007A450[seq] == 0)
                {
                    D_80083694 = 0;
                    SsSepStop(access, seq);
                    func_8004BAB4(D_80083690, D_80083692, &l, &r, 1);
                    SsSepSetVol(access, data - 0x40 + D_80083697 * 16, l, r);
                    SsSepPlay(access, data - 0x40 + D_80083697 * 16, 1, 0);
                    D_80083697 = 0;
                    if (D_80083696 != 0)
                    {
                        for (i = 0; i < D_80083696; i++)
                        {
                            SsSepSetVol(access, D_80083B28[i], l, r);
                            SsSepPlay(access, D_80083B28[i], 1, 0);
                        }
                        D_80083696 = 0;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                if (D_8007A450[seq] == 0)
                {
                    D_80083B28[D_80083696] = data - 0x50 + D_80083697 * 16;
                    D_80083697 = 0;
                    D_80083696++;
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                D_8007A470[seq] = 1;
                D_8007A4B0[seq] = data - 0x60;
                D_8007A490[seq] = 1;
                break;
            case 0x68:
            case 0x69:
            case 0x6A:
            case 0x6B:
            case 0x6C:
            case 0x6D:
            case 0x6E:
            case 0x6F:
                if (D_8007A450[seq] == 0)
                {
                    if (D_80083B30[data - 0x68] < 126)
                    {
                        D_80083B30[data - 0x68]++;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                if (D_8007A450[seq] == 0)
                {
                    if (D_80083B30[data - 0x70] != 0)
                    {
                        D_80083B30[data - 0x70]--;
                    }
                }
                else if (D_8007A450[seq] == 1)
                {
                    D_8007A450[seq] = 0;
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
                D_8007A470[seq] = 1;
                D_8007A4B0[seq] = data - 0x78;
                D_8007A490[seq] = 2;
                break;
        }
    }
    return 0;
}

/* Initialised data (.data) of this file. */
s32 D_8007A3D0[32] = {0};
u8 D_8007A450[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 D_8007A470[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 D_8007A490[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 D_8007A4B0[228] = {
    0,    0,    0, 0, 0,    0, 0, 0, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0, 0,    0, 0, 0,
    0,    0,    0, 0, 0,    0, 0, 0, 0x64, 0,    0,    0,    0x64, 0,    0,    0,    0x64, 0x64, 0x64, 0, 0,    0, 0, 0,
    0x24, 0,    0, 0, 0x2C, 0, 0, 0, 0x30, 0,    0,    0,    0x38, 0,    0,    0,    0x2C, 0,    0,    0, 0x38, 0, 0, 0,
    0x40, 0,    0, 0, 0x38, 0, 0, 0, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0, 0,    0, 0, 0,
    0,    0,    0, 0, 0,    0, 0, 0, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0, 0x38, 0, 0, 0,
    0,    0,    0, 0, 0,    0, 0, 0, 0x20, 0x30, 0x24, 0x34, 0x28, 0x38, 0x2C, 0x3C, 0,    0,    0,    0, 0,    0, 0, 0,
    0x34, 0x34, 0, 0, 0x20, 0, 0, 0, 0x20, 0,    0,    0,    0x20, 0,    0,    0,    0x20, 0,    0,    0, 0x28, 0, 0, 0,
    0x28, 0,    0, 0, 0x30, 0, 0, 0, 0x28, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0, 0,    0, 0, 0,
    0,    0,    0, 0, 0,    0, 0, 0, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0, 0,    0, 0, 0,
    0x20, 0,    0, 0, 0,    0, 0, 0, 0,    0,    0,    0};
