/*
 * music.c: music sequence control.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "music.h"

s32 D_800CD69C;
s16 D_800CD6A0;
s16 D_800CD6A2;

#ifdef NON_MATCHING
/* Same logic; differs in register allocation and in how the shared skip-state tails are laid out. */
#include <libsnd.h>

/* A stored macro: length and its command bytes. */
typedef struct MusMacro
{
    /* 0x00 */ s32 n;
    /* 0x04 */ u8 data[16];
} MusMacro; /* size 0x14 */

typedef struct MusPlay
{
    u8 count; /* queued extra sequences in D_800CDB08 */
    u8 bank;  /* sequence bank selected by command 8 */
} MusPlay;

extern s32 D_800C4844[32]; /* channel mute masks per sequence */
extern u8 D_800C48C4[32];  /* skip state per sequence */
extern u8 D_800C48E4[32];  /* pending argument count per sequence */
extern u8 D_800C4904[32];  /* pending command per sequence */
extern u8 D_800C4924[32];  /* slot index per sequence */
extern s16 D_800CD6A4;
extern MusPlay D_800CD6A6;
extern u8 D_800CDB08[8];
extern MusMacro D_801F9AB0[];
extern void func_8007CC08(void);
extern void func_80075BAC(s16 a, s16 b, s16 *l, s16 *r, s32 c);

#define MSKIP(s) D_800C48C4[s]
#define MPEND(s) D_800C48E4[s]
#define MCMD(s)  D_800C4904[s]
#define MSLOT(s) D_800C4924[s]

s32 func_80096AE8(s32 a, s32 b, s32 c)
{
    s16 acc;
    s16 seq;
    u8 v;
    s16 l;
    s16 r;
    s32 i;
    s32 j;
    s32 val;
    s32 n;
    Slot *sl;

    acc = a;
    seq = b;
    v = c;
    func_8007CC08();
    if (acc == -1)
    {
        for (i = 7; i >= 0; i--)
        {
            D_800CDB08[i] = 0;
        }
        for (i = 0; i < 32; i++)
        {
            MSKIP(i) = 0;
            MPEND(i) = 0;
            MCMD(i) = 0;
            MSLOT(i) = 0;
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
        D_800CD6A6.count = 0;
        return 0;
    }
    if (MPEND(seq) != 0)
    {
        switch (MCMD(seq))
        {
            case 3:
                MPEND(seq) = 1;
                MCMD(seq) = 11;
                D_800CE108[MSLOT(seq)].unk0 = v;
                return 0;
            case 11:
                D_800CE108[MSLOT(seq)].unk1 = v;
                MCMD(seq) = 4;
                MPEND(seq) = D_800CE108[MSLOT(seq)].unk0 * 3;
                return 0;
            case 4:
                switch (MPEND(seq) % 3)
                {
                    case 0:
                        D_800CE108[MSLOT(seq)].a[(MPEND(seq) - 1) / 3] = v;
                        break;
                    case 2:
                        D_800CE108[MSLOT(seq)].b[(MPEND(seq) - 1) / 3] = v;
                        break;
                    case 1:
                        D_800CE108[MSLOT(seq)].c[(MPEND(seq) - 1) / 3] = v;
                        break;
                }
                break;
            case 1:
                if (MSKIP(seq) == 0)
                {
                    D_800CDB10[MSLOT(seq)] = v;
                }
                else if (MSKIP(seq) == 1)
                {
                    MSKIP(seq) = 0;
                }
                break;
            case 2:
                if (MSKIP(seq) == 0)
                {
                    if (D_800CDB10[MSLOT(seq)] != (s16)v)
                    {
                        MSKIP(seq) = 1;
                    }
                }
                else if (MSKIP(seq) == 1)
                {
                    MSKIP(seq) = 0;
                }
                break;
            case 8:
                if (MSKIP(seq) == 0)
                {
                    if (D_800CD69C < (s16)v + 1)
                    {
                        MSKIP(seq) = 1;
                    }
                }
                else if (MSKIP(seq) == 1)
                {
                    MSKIP(seq) = 0;
                }
                break;
            case 9:
                if (MSKIP(seq) == 0)
                {
                    if (D_800CD69C != (s16)v)
                    {
                        MSKIP(seq) = 1;
                    }
                }
                else if (MSKIP(seq) == 1)
                {
                    MSKIP(seq) = 0;
                }
                break;
            case 10:
                if (MSKIP(seq) == 0)
                {
                    if ((s16)v - 1 < D_800CD69C)
                    {
                        MSKIP(seq) = 1;
                    }
                }
                else if (MSKIP(seq) == 1)
                {
                    MSKIP(seq) = 0;
                }
                break;
            case 12:
                if (MSKIP(seq) == 0)
                {
                    if (MPEND(seq) == 2)
                    {
                        MSLOT(seq) = v - 1;
                    }
                    else if ((s16)v - 1 < D_800CDB10[MSLOT(seq)])
                    {
                        MSKIP(seq) = 1;
                    }
                }
                else if (MPEND(seq) == 1 && MSKIP(seq) == 1)
                {
                    MSKIP(seq) = 0;
                }
                break;
            case 13:
                if (MSKIP(seq) == 0)
                {
                    if (MPEND(seq) == 2)
                    {
                        MSLOT(seq) = v - 1;
                    }
                    else if (D_800CDB10[MSLOT(seq)] < (s16)v + 1)
                    {
                        MSKIP(seq) = 1;
                    }
                }
                else if (MPEND(seq) == 1 && MSKIP(seq) == 1)
                {
                    MSKIP(seq) = 0;
                }
                break;
            case 14:
                MSLOT(seq) = v - 1;
                MPEND(seq) = 1;
                MCMD(seq) = 15;
                return 0;
            case 15:
                MPEND(seq) = 1;
                MCMD(seq) = 16;
                D_801F9AB0[MSLOT(seq)].n = (s16)v;
                return 0;
            case 16:
                D_801F9AB0[MSLOT(seq)].data[MPEND(seq) - 1] = v;
                MPEND(seq)++;
                if (D_801F9AB0[MSLOT(seq)].n < MPEND(seq))
                {
                    MPEND(seq) = 0;
                }
                return 0;
            default:
                return 0;
        }
        MPEND(seq)--;
        return 0;
    }
    switch ((s16)v)
    {
        case 0x00:
        case 0x01:
        case 0x02:
            MPEND(seq) = 1;
            MSLOT(seq) = 0;
            MCMD(seq) = v + 8;
            return 0;
        case 0x03:
            if (MSKIP(seq) == 0)
            {
                SsSepStop(acc, seq);
            }
            else if (MSKIP(seq) == 1)
            {
                MSKIP(seq) = 0;
            }
            return 0;
        case 0x04:
            if (MSKIP(seq) == 1)
            {
                MSKIP(seq) = 2;
            }
            return 0;
        case 0x05:
            if (MSKIP(seq) == 2)
            {
                MSKIP(seq) = 0;
            }
            return 0;
        case 0x06:
            MPEND(seq) = 2;
            MCMD(seq) = 12;
            return 0;
        case 0x07:
            MPEND(seq) = 2;
            MCMD(seq) = 13;
            return 0;
        case 0x08:
            if (MSKIP(seq) == 0)
            {
                D_800CD6A6.bank = 1;
                return 0;
            }
            break;
        case 0x0B:
            MPEND(seq) = 1;
            MCMD(seq) = 14;
            return 0;
        case 0x0C:
        case 0x0D:
        case 0x0E:
        case 0x0F:
            if (MSKIP(seq) == 0)
            {
                D_800CD6A4 = 1;
                for (i = 0; i < D_801F9AB0[(s16)v - 0xC].n && D_800CD6A4 != 0; i++)
                {
                    func_80096AE8(acc, seq, D_801F9AB0[(s16)v - 0xC].data[i]);
                }
                D_800CD6A4 = 0;
                return 0;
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
            if (MSKIP(seq) == 0)
            {
                D_800CD6A4 = 0;
                SsSepStop(acc, seq);
                func_80075BAC(D_800CD6A0, D_800CD6A2, &l, &r, 1);
                SsSepSetVol(acc, D_800CDB10[(s16)v - 0x10] - 1, l, r);
                SsSepPlay(acc, D_800CDB10[(s16)v - 0x10] - 1, 1, 0);
                if (D_800CD6A6.count != 0)
                {
                    for (i = 0; i < D_800CD6A6.count; i++)
                    {
                        SsSepSetVol(acc, D_800CDB08[i], l, r);
                        SsSepPlay(acc, D_800CDB08[i], 1, 0);
                    }
                    D_800CD6A6.count = 0;
                }
                return 0;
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
            if (MSKIP(seq) == 0)
            {
                D_800CDB08[D_800CD6A6.count] = D_800CDB10[(s16)v - 0x18] - 1;
                D_800CD6A6.count++;
                return 0;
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
            MPEND(seq) = 1;
            MSLOT(seq) = v - 0x20;
            MSKIP(seq) = 0;
            MCMD(seq) = 3;
            return 0;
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
            if (MSKIP(seq) == 0)
            {
                MSLOT(seq) = v - 0x30;
                sl = &D_800CE108[MSLOT(seq)];
                if (sl->unk1 == 0)
                {
                    val = D_800CD69C;
                }
                else
                {
                    val = D_800CDB10[sl->unk1 - 1];
                }
                for (i = 0; i < D_800CE108[MSLOT(seq)].unk0; i++)
                {
                    sl = &D_800CE108[MSLOT(seq)];
                    if (sl->b[i] - 1 < val && val < sl->c[i] + 1)
                    {
                        D_800C4844[seq] &= ~(1 << (sl->a[i] - 1));
                    }
                    else
                    {
                        D_800C4844[seq] |= 1 << (sl->a[i] - 1);
                    }
                }
                SsChannelMute(acc, seq, D_800C4844[seq]);
                return 0;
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
            if (MSKIP(seq) == 0)
            {
                D_800CD6A4 = 0;
                SsSepStop(acc, seq);
                func_80075BAC(D_800CD6A0, D_800CD6A2, &l, &r, 1);
                n = (u8)(v + D_800CD6A6.bank * 16 - 0x40);
                SsSepSetVol(acc, n, l, r);
                SsSepPlay(acc, n, 1, 0);
                D_800CD6A6.bank = 0;
                if (D_800CD6A6.count != 0)
                {
                    for (i = 0; i < D_800CD6A6.count; i++)
                    {
                        SsSepSetVol(acc, D_800CDB08[i], l, r);
                        SsSepPlay(acc, D_800CDB08[i], 1, 0);
                    }
                    D_800CD6A6.count = 0;
                }
                return 0;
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
            if (MSKIP(seq) == 0)
            {
                D_800CDB08[D_800CD6A6.count] = v - 0x50 + D_800CD6A6.bank * 16;
                D_800CD6A6.bank = 0;
                D_800CD6A6.count++;
                return 0;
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
            MPEND(seq) = 1;
            MSLOT(seq) = v - 0x60;
            MCMD(seq) = 1;
            return 0;
        case 0x68:
        case 0x69:
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
        case 0x6F:
            if (MSKIP(seq) == 0)
            {
                if (D_800CDB10[(s16)v - 0x68] < 0x7E)
                {
                    D_800CDB10[(s16)v - 0x68]++;
                }
                return 0;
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
            if (MSKIP(seq) == 0)
            {
                if (D_800CDB10[(s16)v - 0x70] != 0)
                {
                    D_800CDB10[(s16)v - 0x70]--;
                }
                return 0;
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
            MPEND(seq) = 1;
            MSLOT(seq) = v - 0x78;
            MCMD(seq) = 2;
            return 0;
        default:
            return 0;
    }
    if (MSKIP(seq) == 1)
    {
        MSKIP(seq) = 0;
    }
    return 0;
}
#else
INCLUDE_ASM(BLASTO_ASM "/music", func_80096AE8);
#endif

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
