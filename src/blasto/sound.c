/*
 * sound.c: sound effect playback and volume control.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "sound.h"

s32 D_800CD104;

s16 D_800CD108;

s16 D_800CD10A;

s32 D_800CD110;

s16 D_800CD0D8;

s16 D_800CD0F4;

s16 D_800CD0F6;

s16 D_800CD0F8;

s16 D_800CD100;

BankEntry *D_800CD0C4; /* entries of the bank being played */

Bank *D_800CD0C8; /* bank being played */

s16 D_800CD0CC; /* index of the current entry */

s32 D_800CD0D0;

s32 D_800CD0D4;

s32 D_800CD10C;

s32 D_800CDE94;

Node *D_800CD0F0;

s16 func_80072BDC(Bank *p, s16 id, s16 vol, s16 pan)
{
    BankEntry *e = p->entries;
    s16 ret = id;
    s16 i;
    s16 l;
    s16 r;

    if (id == -1)
    {
        return -1;
    }
    if (p->count - 1 < id)
    {
        func_8009BEA4(D_800352E8, D_800CD114, D_8003531C, 0x548);
        return -1;
    }
    if (D_801F8868[p->vab] == 0 || D_801F8868[e[id].unk2] == 0)
    {
        return -1;
    }
    if ((e[id].flags & 0x1F) == 11)
    {
        for (i = 0; i < e[id].unk5; i++)
        {
            if (e[i + id + 1].vab_tone == -1)
            {
                return func_80072BDC(p, id + (s16)(i + 1), vol, pan);
            }
        }
        return -1;
    }
    if (vol != -2)
    {
        if (vol == -1)
        {
            e[id].unk9 = e[id].unkC;
        }
        else
        {
            e[id].unk9 = vol;
        }
    }
    if (pan != -2)
    {
        if (pan == -1)
        {
            e[id].unkA = e[id].unkE;
        }
        else
        {
            e[id].unkA = pan;
        }
    }
    if (D_800CD100 != 0)
    {
        func_800754A4();
    }
    switch (e[id].flags & 0x1F)
    {
        case 0:
            func_80075BAC(e[id].unk9, e[id].unkA, &l, &r, e[id].unk12[0]);
            if (l != 0 || r != 0)
            {
                EnterCriticalSection();
                SsVoKeyOn((e[id].unk2 << 8) | e[id].unk5, (e[id].unk7 << 8) | e[id].unk8, l, r);
                ExitCriticalSection();
            }
            break;
        case 1:
            D_800CD0D8 = 0;
            if (e[id].vab_tone != -1)
            {
                return -1;
            }
            func_80075BAC(e[id].unk9, e[id].unkA, &l, &r, e[id].unk12[0]);
            EnterCriticalSection();
            *(s32 *)&e[id].unk12[2] = SsVoKeyOn((e[id].unk2 << 8) | e[id].unk5, (e[id].unk7 << 8) | e[id].unk8, 1, 1);
            ExitCriticalSection();
            e[id].vab_tone = 0;
            e[id].unk11 = e[id].unk7;
            for (i = 0; i < 24; i++)
            {
                if ((*(s32 *)&e[id].unk12[2] >> i) & 1)
                {
                    e[id].vab_tone++;
                }
            }
            if (e[id].vab_tone == 0)
            {
                e[id].vab_tone = -1;
            }
            func_800757C4((Sound *)&e[id], l, r);
            break;
        case 2:
            func_80075BAC(e[id].unk9, e[id].unkA, &l, &r, e[id].unk12[0]);
            if (l != 0 || r != 0)
            {
                if (e[id].unk4 == -1)
                {
                    SsSeqSetVol(e[id].unk3, l, r);
                    SsSeqPlay(e[id].unk3, 1, e[id].unk5);
                }
                else
                {
                    SsSepSetVol(e[id].unk3, e[id].unk4, l, r);
                    SsSepPlay(e[id].unk3, e[id].unk4, 1, e[id].unk5);
                }
                break;
            }
        case 7:
        case 8:
        case 9:
        case 10:
            ret = -1;
            break;
    }
    return ret;
}
s32 func_800730C8(SoundFile *p, s16 a, s16 b, s16 c, s16 d, s32 e)
{
    s16 vol[2];
    s32 sector;
    s32 v;
    s16 ch;
    s16 rem;

    ch = a / 15;
    if (ch != 0)
    {
        sector = p->handle + *(s32 *)((u8 *)p + (ch << 2) + 0x88);
    }
    else
    {
        sector = p->handle;
    }
    if (D_800CD104 != 0 && func_800513F0(sector, a, e) != 0)
    {
        D_800CD108 = b;
        D_800CD10A = c;
        v = b * 60 / 100;
        if (v > 127)
        {
            v = 127;
        }
        func_80075BAC(v, c, &vol[0], &vol[1], 2);
        if (vol[0] != 0 || vol[1] != 0)
        {
            SsSetSerialVol(0, vol[0], vol[1]);
            func_80097D90();
            ch = a / 15;
            rem = a - ch * 15;
            if (ch != 0)
            {
                func_80097E5C(p->handle + *(s32 *)((u8 *)p + (ch << 2) + 0x88), (s16)rem, D_800CD110, e);
            }
            else
            {
                func_80097E5C(p->handle, (s16)rem, D_800CD110, e);
            }
            D_800CD110 = d;
            if (D_800CD100 != 0)
            {
                func_800754A4();
            }
        }
        return 1;
    }
    return 0;
}

s32 func_800732F4(SoundFile *p, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f)
{
    if (func_800730C8(p, a, b, c, d, e) != 0)
    {
        D_800CD10C = f;
        D_800CDE94 = -1;
        return 1;
    }
    return 0;
}

s32 func_80073360(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e)
{
    SoundFile *p = func_80075784(id);

    s32 r;

    if (p != 0)
    {
        r = func_800730C8(p, a, b, c, d, e);
    }
    else
    {
        r = 0;
    }
    return r;
}

s32 func_800733F8(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f)
{
    if (func_80073360(id, a, b, c, d, e) != 0)
    {
        D_800CD10C = f;
        D_800CDE94 = -1;
        return 1;
    }
    return 0;
}

s16 func_80073464(s32 id, s16 a, s16 b, s16 c)
{
    Bank *p = func_800755B8(id);

    if (p == 0)
    {
        return -1;
    }
    return func_80072BDC(p, a, b, c);
}

void func_800734D8(Bank *bank, s16 idx, s16 vol, s16 pitch)
{
    BankEntry *entries;

    if (D_800CD0C4 != 0)
    {
        func_800738D0();
    }
    entries = bank->entries;
    if (vol != -2)
    {
        if (vol == -1)
        {
            entries[idx].unk9 = entries[idx].unkC;
        }
        else
        {
            entries[idx].unk9 = vol;
        }
    }
    if (pitch != -2)
    {
        if (pitch == -1)
        {
            entries[idx].unkA = entries[idx].unkE;
        }
        else
        {
            entries[idx].unkA = pitch;
        }
    }
    func_80097C94();
    func_80097C84(entries[idx].unk9, entries[idx].unkA);
    D_800CD0C4 = entries;
    D_800CD0C8 = bank;
    D_800CD0CC = idx;
    D_800CD0D0 = 0;
    D_800CD0D4 = 0;
    if (func_80072BDC(bank, idx, entries[idx].unk9, entries[idx].unkA) == -1)
    {
        D_800CD0D0 = 1;
    }
}

void func_80073670(s32 id, s16 a, s16 b, s16 c)
{
    Bank *p = func_800755B8(id);

    if (p != 0)
    {
        func_800734D8(p, a, b, c);
    }
}

void func_800736D4(s32 pause)
{
    s32 i;
    s32 j;
    s32 n;
    s32 unused[4];
    Seq **slot;
    BankEntry *e;

    if (D_800CD0C4 != 0 && (e = (BankEntry *)(D_800CD0CC * 0x18 + (s32)D_800CD0C4), e->unk4 != -1) &&
        D_800CD0D0 != pause)
    {
        if (pause != 0)
        {
            D_800CD0D4 = 0;
            i = 0;
            n = func_80075704(e->unk3);
            if (D_801F5970[n]->count > 0)
            {
                slot = &D_801F5970[n];
                do
                {
                    if (SsIsEos(D_800CD0C4[D_800CD0CC].unk3, i) != 0)
                    {
                        D_800CD0D0 = 1;
                        D_801F7240[D_800CD0D4] = i;
                        D_800CD0D4++;
                        SsSepPause(D_800CD0C4[D_800CD0CC].unk3, i);
                    }
                    i++;
                } while (i < (*slot)->count);
            }
        }
        else
        {
            D_800CD0D0 = 0;
            if (D_800CD0D4 != 0)
            {
                j = 0;
                EnterCriticalSection();
                if (D_800CD0D4 > 0)
                {
                    do
                    {
                        u8 voice = D_801F7240[j];

                        j++;
                        SsSepReplay(D_800CD0C4[D_800CD0CC].unk3, voice);
                    } while (j < D_800CD0D4);
                }
                D_800CD0D4 = 0;
                ExitCriticalSection();
                return;
            }
            if (func_80072BDC(D_800CD0C8, D_800CD0CC, e->unk9, e->unkA) == -1)
            {
                D_800CD0D0 = 1;
            }
        }
    }
}

void func_800738D0(void)
{
    s32 i;
    s32 unused[2];
    BankEntry *e;
    s32 n;
    Seq **slot;

    if (D_800CD0C4 != 0)
    {
        e = (BankEntry *)(D_800CD0CC * 0x18 + (s32)D_800CD0C4);
        if (e->unk4 != -1)
        {
            i = 0;
            n = func_80075704(e->unk3);
            if (D_801F5970[n]->count > 0)
            {
                slot = &D_801F5970[n];
                do
                {
                    SsSepStop(D_800CD0C4[D_800CD0CC].unk3, i);
                    i++;
                } while (i < (*slot)->count);
            }
            D_800CD0C4 = 0;
        }
    }
}

void func_800739A8(void)
{
    s16 vol[2];
    s32 unused[2];
    s32 i;
    s32 slot;

    if (D_800CD0C4 != 0)
    {
        func_80097C84(D_800CD0C4[D_800CD0CC].unk9, D_800CD0C4[D_800CD0CC].unkA);
        func_80075BAC(D_800CD0C4[D_800CD0CC].unk9, D_800CD0C4[D_800CD0CC].unkA, &vol[0], &vol[1],
                      D_800CD0C4[D_800CD0CC].unk12[0]);
        slot = func_80075704(D_800CD0C4[D_800CD0CC].unk3);
        if (slot != -1)
        {
            i = 0;
            if (D_801F5970[slot]->count > 0)
            {
                do
                {
                    SsSepSetVol(D_800CD0C4[D_800CD0CC].unk3, i, vol[0], vol[1]);
                    i++;
                } while (i < D_801F5970[slot]->count);
            }
        }
        if (vol[0] == 0 && vol[1] == 0)
        {
            func_800736D4(1);
        }
        else
        {
            func_800736D4(0);
        }
    }
}

void func_80073B0C(s32 bank, s16 idx, s16 vol, s16 speed, s16 mode)
{
    BankEntry *e;
    BankEntry *ent;
    s16 *n;
    s16 diff;
    s16 stop;
    s16 d2;

    if (idx == -1 || bank == 0)
    {
        return;
    }
    e = ((Bank *)bank)->entries;
    if (vol == -1)
    {
        vol = e[idx].unkC;
    }
    stop = vol == -3;
    if (stop)
    {
        vol = 0;
    }
    if (D_800CD0C4 == 0)
    {
        e[idx].unk9 = vol;
        return;
    }
    if (speed == 0)
    {
        n = func_8007600C(10, bank, idx);
        if (n != 0)
        {
            func_80076138((Node *)n);
        }
        e[idx].unk9 = vol;
        func_800739A8();
        if (stop)
        {
            func_800738D0();
        }
        return;
    }
    ent = (BankEntry *)(idx * 0x18 + (s32)e);
    diff = vol - ent->unk9;
    if (diff == 0)
    {
        return;
    }
    n = func_8007600C(10, bank, idx);
    if (mode == 3 && n != 0)
    {
        d2 = vol - n[8];
        if (d2 == 0)
        {
            ent->unk9 = vol;
            func_800739A8();
            if (stop)
            {
                func_800738D0();
            }
            func_80076138((Node *)n);
            return;
        }
        speed = abs(diff * speed / d2);
        if (speed <= 0)
        {
            speed = 1;
        }
    }
    if (n == 0)
    {
        n = (s16 *)func_80075EB0(10, bank, idx);
    }
    if (speed > abs(diff))
    {
        n[4] = abs(speed / diff);
        n[7] = 1;
        n[6] = n[4];
        if (vol < e[idx].unk9)
        {
            n[5] = -1;
        }
        else
        {
            n[5] = 1;
        }
    }
    else
    {
        n[7] = 0;
        n[5] = diff / speed;
    }
    n[8] = vol;
    if (stop)
    {
        n[10] = 1;
    }
    else
    {
        n[10] = 0;
    }
}
void func_80073EAC(Bank *p, s16 a, s16 vol, s16 c, s16 d)
{
    BankEntry *e;
    BankEntry *ent;
    s16 i;
    s16 *n = 0;
    s16 diff;
    s16 stop;
    s16 d2;
    s16 v[2];
    s32 x;
    s32 y;

    if (a == -1)
    {
        return;
    }
    if (p->count - 1 < a)
    {
        func_8009BEA4(D_8003532C, D_800CD114, D_8003535C, 0x764);
        return;
    }
    e = p->entries;
    if (vol == -1)
    {
        vol = e[a].unkC;
    }
    stop = vol == -3;
    if (stop)
    {
        vol = 0;
    }
    ent = (BankEntry *)(a * 0x18 + (s32)e);
    if ((ent->flags & 0x1F) == 0xB)
    {
        for (i = 0; i < e[a].unk5; i++)
        {
            if (e[i + a + 1].vab_tone == -1)
            {
                func_80073EAC(p, a + (s16)(i + 1), vol, 0, 2);
            }
        }
        return;
    }
    switch (ent->flags & 0x1F)
    {
        case 0:
            ent->unk9 = vol;
            break;
        case 1:
            D_800CD0D8 = 0;
            if (ent->vab_tone == -1)
            {
                ent->unk9 = vol;
                break;
            }
            if (c == 0)
            {
                n = func_8007600C(4, p, a);
                if (n != 0)
                {
                    func_80076138((Node *)n);
                }
                ent->unk9 = vol;
                func_80075BAC(vol & 0xFF, ent->unkA, &v[0], &v[1], ent->unk12[0]);
                func_800757C4((Sound *)ent, v[0], v[1]);
                if (stop)
                {
                    func_80075324(p, a);
                }
                break;
            }
            diff = vol - ent->unk9;
            if (diff == 0)
            {
                break;
            }
            n = func_8007600C(4, p, a);
            if (d == 3 && n != 0)
            {
                d2 = vol - n[8];
                if (d2 == 0)
                {
                    ent->unk9 = vol;
                    func_80075BAC(vol & 0xFF, ent->unkA, &v[0], &v[1], ent->unk12[0]);
                    func_800757C4((Sound *)ent, v[0], v[1]);
                    func_80076138((Node *)n);
                    if (stop)
                    {
                        func_80075324(p, a);
                    }
                    break;
                }
                c = abs(diff * c / d2);
                if (c <= 0)
                {
                    c = 1;
                }
            }
            if (n == 0)
            {
                n = (s16 *)func_80075EB0(4, p, a);
            }
            if (c > abs(diff))
            {
                n[4] = abs(c / diff);
                n[7] = 1;
                n[6] = n[4];
                if (vol < e[a].unk9)
                {
                    n[5] = -1;
                }
                else
                {
                    n[5] = 1;
                }
            }
            else
            {
                n[7] = 0;
                n[5] = diff / c;
            }
            n[8] = vol;
            if (stop)
            {
                n[10] = 1;
            }
            else
            {
                n[10] = 0;
            }
            break;
        case 2:
            x = vol * D_800CDAC8[ent->unk12[0]] / 127;
            y = ent->unk9 * D_800CDAC8[ent->unk12[0]] / 127;
            if (x == y)
            {
                break;
            }
            if (ent->unk4 == -1)
            {
                SsSeqSetCrescendo(ent->unk3, x - y, c);
            }
            else
            {
                SsSepSetCrescendo(ent->unk3, ent->unk4, x - y, c);
            }
            e[a].unk9 = vol;
            if (stop)
            {
                n = (s16 *)func_80075EB0(9, p, a);
                n[7] = 1;
                n[6] = c;
            }
            break;
    }
}

void func_800744B0(s32 id, s16 a, s16 b, s16 c, s16 d)
{
    Bank *p = func_800755B8(id);

    if (p != 0)
    {
        func_80073EAC(p, a, b, c, d);
    }
}

s16 func_8007452C(Bank *p, s16 a, s16 b)
{
    char buf[64];

    if (a == -1)
    {
        return -1;
    }
    if (p->count - 1 < a)
    {
        sprintf(buf, D_80035368, a);
        func_8009BEA4(buf, D_800CD114, D_80035384, 0x83F);
        return 0;
    }
    if ((p->entries[a].flags & 0x1F) == 0xB)
    {
        a++;
        b = -1;
    }
    if (b != -2)
    {
        if (b == -1)
        {
            return p->entries[a].unkC;
        }
        return 0;
    }
    return p->entries[a].unk9;
}

s16 func_80074638(s32 id, s16 a, s16 b)
{
    Bank *p = func_800755B8(id);

    if (p == 0)
    {
        return 0;
    }
    return func_8007452C(p, a, b);
}

void func_80074698(s32 on)
{
    s16 saved[3];
    s32 i;
    s32 j;
    s32 n;
    Bank *b;
    BankEntry *e;
    s32 type;

    if (on == D_800CD0D8)
    {
        return;
    }
    if (on != 0)
    {
        for (i = 0; i < 3; i++)
        {
            saved[i] = D_800CDAC8[i];
            D_800CDAC8[i] = 0;
        }
    }
    for (i = 0; i < 16; i++)
    {
        b = (Bank *)D_801F8868[i];
        if (b != NULL)
        {
            n = b->count;
            e = b->entries;
            for (j = 0; j < n; j++)
            {
                type = e[j].flags & 0x1F;
                if ((type == 1 || type == 3) && e[j].vab_tone != -1)
                {
                    func_80073EAC((Bank *)D_801F8868[i], j, e[j].unk9, 0, 2);
                }
            }
        }
    }
    if (on != 0)
    {
        for (i = 0; i < 3; i++)
        {
            D_800CDAC8[i] = saved[i];
        }
    }
    D_800CD0D8 = on;
}
void func_80074808(Bank *p, s16 a, s16 b, s16 c, s16 d)
{
    BankEntry *e;
    BankEntry *ent;
    s16 *n;
    s16 i;
    s32 r;
    s16 voice;
    s16 v[4];

    if (a == -1)
    {
        return;
    }
    if (p->count - 1 < a)
    {
        func_8009BEA4(D_80035390, D_800CD114, D_800353C0, 0x8A3);
        return;
    }
    e = p->entries;
    if (b == -1)
    {
        b = e[a].unkE;
    }
    ent = (BankEntry *)(a * 0x18 + (s32)e);
    if ((ent->flags & 0x1F) == 0xB)
    {
        for (i = 0; i < ent->unk5; i++)
        {
            if (e[i + a + 1].vab_tone == -1)
            {
                func_80074808(p, a + (s16)(i + 1), b, 1, 0);
            }
        }
        return;
    }
    switch (ent->flags & 0x1F)
    {
        case 0:
            ent->unkA = b;
            break;
        case 1:
            if (ent->vab_tone == -1)
            {
                ent->unkA = b;
                break;
            }
            if (d == 0)
            {
                ent->unkA = b;
                func_80075BAC(ent->unk9, b, &v[0], &v[1], ent->unk12[0]);
                for (i = 0; i < e[a].vab_tone; i++)
                {
                    voice = func_80075B5C(*(s32 *)&e[a].unk12[2], i);
                    func_800758C0((u8 *)D_801F8868[e[a].unk2], e[a].unk5, i, v[0], v[1], (u16 *)&v[2], (u16 *)&v[3]);
                    SsUtSetDetVVol(voice, v[2], v[3]);
                }
                break;
            }
            r = func_80075E40(c, ent->unkA, b);
            if ((s16)r == 0)
            {
                break;
            }
            n = (s16 *)func_80075EB0(3, p, a);
            if (d > abs((s16)r))
            {
                n[5] = c;
                n[4] = abs(d / (s16)r);
                n[7] = 1;
                n[6] = n[4];
            }
            else
            {
                n[7] = 0;
                n[5] = (s16)r / d;
            }
            n[8] = b;
            n[9] = -r;
            break;
        case 2:
            if (b == ent->unkA)
            {
                break;
            }
            r = func_80075E40(c, ent->unkA, b);
            n = (s16 *)func_80075EB0(2, p, a);
            if (d > abs((s16)r))
            {
                n[5] = c;
                n[4] = abs(d / (s16)r);
                n[7] = 1;
                n[6] = n[4];
            }
            else
            {
                n[7] = 0;
                n[5] = (s16)r / d;
            }
            n[8] = b;
            n[9] = -r;
            break;
    }
}

void func_80074C68(s32 id, s16 a, s16 b, s16 c, s16 d)
{
    Bank *p = func_800755B8(id);

    if (p != 0)
    {
        func_80074808(p, a, b, c, d);
    }
}

void func_80074CE4(Bank *p, s16 a, s16 b, s16 c, s16 d)
{
    BankEntry *e;
    BankEntry *ent;
    s16 *n;
    s32 i;
    s32 diff;
    s32 t;
    char buf[32];

    if (a == -1)
    {
        return;
    }
    if (p->count - 1 < a)
    {
        func_8009BEA4(D_800353CC, D_800CD114, D_800353FC, 0x950);
        return;
    }
    e = p->entries;
    ent = (BankEntry *)(a * 0x18 + (s32)e);
    if ((ent->flags & 0x1F) == 0xB)
    {
        for (i = 0; i < ent->unk5; i++)
        {
            if (e[i + a + 1].vab_tone == -1)
            {
                func_80074CE4(p, a + (s16)(i + 1), b, 0, 2);
            }
        }
        return;
    }
    if (b == -1)
    {
        b = ent->unk3;
    }
    if (b >= 0x80)
    {
        b = 0x7F;
    }
    switch (ent->flags & 0x1F)
    {
        case 0:
            ent->unk7 = b;
            break;
        case 2:
            break;
        case 1:
            if (ent->vab_tone == -1)
            {
                ent->unk7 = b;
                break;
            }
            n = func_8007600C(0, p, a);
            if (c == 0)
            {
                if (n != 0)
                {
                    func_80076138((Node *)n);
                }
                ent->unk7 = b;
                for (i = 0; i < e[a].vab_tone; i++)
                {
                    SsUtChangePitch(func_80075B5C(*(s32 *)&e[a].unk12[2], i), e[a].unk2, e[a].unk5, e[a].unk11, 0,
                                    e[a].unk7, e[a].unk8);
                }
                break;
            }
            diff = b * 127 - (ent->unk7 * 127 + ent->unk8);
            if (diff == 0)
            {
                if (n != 0)
                {
                    func_80076138((Node *)n);
                }
                break;
            }
            if (d == 3 && n != 0)
            {
                t = b * 127 - (((s16)n[8] >> 8) * 127 + (n[8] & 0xFF));
                if (t == 0 || (c = abs(diff * c / t)) <= 0)
                {
                    c = 1;
                }
            }
            if (n == 0)
            {
                n = (s16 *)func_80075EB0(0, p, a);
            }
            if (c > abs(diff))
            {
                n[4] = abs(c / diff);
                n[7] = 1;
                n[6] = n[4];
                if (b < e[a].unk7)
                {
                    n[5] = -1;
                }
                else
                {
                    n[5] = 1;
                }
            }
            else
            {
                n[7] = 0;
                n[5] = diff / c;
            }
            n[8] = e[a].unk8 | (b << 8);
            break;
    }
}

void func_8007514C(s32 id, s16 a, s16 b, s16 c, s16 d)
{
    Bank *p = func_800755B8(id);

    if (p != 0)
    {
        func_80074CE4(p, a, b, c, d);
    }
}

s16 func_800751C8(Bank *bank, s16 idx, s16 mode)
{
    if (idx == -1)
    {
        return -1;
    }
    if (bank->count - 1 < idx)
    {
        func_8009BEA4(D_8003540C, D_800CD114, D_8003543C, 0x9CC);
        return 0;
    }
    if ((bank->entries[idx].flags & 0x1F) == 0xB)
    {
        idx++;
        mode = -1;
    }
    if (mode != -2)
    {
        if (mode == -1)
        {
            return bank->entries[idx].unk3;
        }
        return 0;
    }
    return bank->entries[idx].unk7;
}

s16 func_800752C4(s32 id, s16 a, s16 b)
{
    Bank *p = func_800755B8(id);

    if (p == 0)
    {
        return 0;
    }
    return func_800751C8(p, a, b);
}

void func_80075324(Bank *bank, s32 idx)
{
    BankEntry *e;

    if ((s16)idx == -1)
    {
        return;
    }
    if (bank->count - 1 < (s16)idx)
    {
        func_8009BEA4(D_8003544C, D_800CD114, D_80035478, 0xA36);
        return;
    }
    e = (BankEntry *)((s16)idx * 0x18 + (s32)bank->entries);
    switch (e->flags & 0x1F)
    {
        case 1:
            if (e->vab_tone != -1)
            {
                SsVoKeyOff((e->unk2 << 8) | e->unk5, (e->unk11 << 8) | e->unk8);
                e->vab_tone = -1;
                func_80076194((s32 *)bank, idx);
            }
            break;
        case 2:
            if (e->unk4 == -1)
            {
                SsSeqStop(e->unk3);
            }
            else
            {
                SsSepStop(e->unk3, e->unk4);
            }
            break;
        case 0:
        default:
            break;
    }
}

void func_80075468(s32 a, s16 b)
{
    Bank *p = func_800755B8(a);

    if (p != 0)
    {
        func_80075324(p, b);
    }
}

void func_800754A4(void)
{
    D_800CD0F8 = 1;
    D_800CD100 = 0;
    SsUtSetReverbDepth(D_800CD0F6, D_800CD0F6);
}

void func_800754D4(void)
{
    D_800CD0F8 = 0;
    D_800CD100 = 0;
    SsUtSetReverbDepth(0, 0);
}

void func_80075500(s16 type, s16 depth)
{
    if (type != -1)
    {
        if (type != D_800CD0F4)
        {
            func_800B848C();
            SsUtSetReverbDepth(0, 0);
            SsUtSetReverbType(type);
            SpuClearReverbWorkArea(type);
            D_800CD100 = 1;
            SsUtReverbOn();
            D_800CD0F4 = type;
        }
        D_800CD0F6 = depth;
        if (D_800CD100 == 0)
        {
            func_800754A4();
        }
    }
    else
    {
        func_800754D4();
    }
}

Bank *func_800755B8(s32 id)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        Bank *p = (Bank *)D_801F8868[i];

        if (p != 0 && p->unk0 == id)
        {
            return p;
        }
    }
    return 0;
}

Bank *func_80075600(s32 id)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        Bank *p = (Bank *)D_801F8868[i];

        if (p != 0 && p->vab == id)
        {
            return p;
        }
    }
    return 0;
}

s32 func_80075648(void)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        if (D_801F8868[i] == 0)
        {
            return i;
        }
    }
    return -1;
}

s32 *func_80075680(s32 id)
{
    Seq **pp;

    for (pp = D_801F5970; *pp != 0; pp++)
    {
        if ((*pp)->unk0 == id)
        {
            return (s32 *)*pp;
        }
    }
    return 0;
}

s32 func_800756CC(void)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801F5970[i] == 0)
        {
            return i;
        }
    }
    return -1;
}

s32 func_80075704(s16 id)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801F5970[i]->handle == id)
        {
            return i;
        }
    }
    return -1;
}

s32 func_8007574C(void)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801F5930[i] == 0)
        {
            return i;
        }
    }
    return -1;
}

SoundFile *func_80075784(s32 id)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801F5930[i]->id == id)
        {
            return D_801F5930[i];
        }
    }
    return 0;
}

void func_800757C4(Sound *snd, s16 vol, s16 pan)
{
    s16 left;
    s16 right;
    s16 i;

    for (i = 0; i < snd->voiceCount; i++)
    {
        s16 voice = func_80075B5C(snd->voiceMask, i);

        func_800758C0((u8 *)D_801F8868[snd->bank], snd->unk5, snd->unk6 + i, vol, pan, (u16 *)&left, (u16 *)&right);
        SsUtSetDetVVol(voice, left, right);
    }
}

void func_800758C0(u8 *vh, s16 prog, s16 tone, s16 vol, s16 pan, u16 *outL, u16 *outR)
{
    s16 lvl;
    s16 pos;
    u8 *base;
    u8 *tb;
    u8 *prg;
    u32 vl;
    u32 vr;
    u32 v;

    if (pan < vol)
    {
        lvl = vol;
        if (vol == 0)
        {
            vol = 1;
        }
        pos = (pan << 6) / vol;
    }
    else
    {
        lvl = pan;
        if (pan == 0)
        {
            pan = 1;
        }
        pos = 127 - (vol * 63) / pan;
    }
    base = vh + 0x20;
    prg = (u8 *)((prog << 4) + (s32)base);
    tb = base + 0x800 + *(s32 *)(prg + 8) * 0x200;
    v = vh[0x18] * 43;
    v = v * prg[1] / 127;
    v = v * tb[tone * 32 + 2] / 127;
    v = v * lvl / 127;
    if (vh[0x19] <= 64)
    {
        vl = v;
        vr = v * vh[0x19] / 64;
    }
    else
    {
        vr = v;
        vl = v * (127 - vh[0x19]) / 64;
    }
    if (base[prog * 16 + 4] <= 64)
    {
        vr = vr * base[prog * 16 + 4] / 64;
    }
    else
    {
        vl = vl * (127 - base[prog * 16 + 4]) / 64;
    }
    if (tb[tone * 32 + 3] <= 64)
    {
        vr = vr * tb[tone * 32 + 3] / 64;
    }
    else
    {
        vl = vl * (127 - tb[tone * 32 + 3]) / 64;
    }
    if (pos <= 64)
    {
        vr = vr * pos / 64;
    }
    else
    {
        vl = vl * (127 - pos) / 64;
    }
    *outL = vl;
    *outR = vr;
}

s16 func_80075B5C(s32 mask, s16 n)
{
    s32 count = -1;
    s32 i;

    for (i = 0; i < 24; i++)
    {
        if ((mask >> i) & 1)
        {
            count++;
            if (count == n)
            {
                return i;
            }
        }
    }
    return -1;
}

s16 D_800CD0C0;

void func_80075BAC(s16 vol, s16 pan, s16 *l, s16 *r, s16 idx)
{
    s16 v;
    s32 att;
    s16 p;
    s16 q;

    v = vol * D_800CDAC8[idx] / 127;
    if (v == 0)
    {
        *r = 0;
        *l = 0;
        return;
    }
    p = pan;
    att = 0;
    if (pan > 90 && pan < 270)
    {
        att = 90 - abs(pan - 180);
        p = 180 - pan;
        if (p < 0)
        {
            p += 360;
        }
    }
    if (p > 90)
    {
        p -= 360;
    }
    q = (p + 91) * 127 / 180;
    if (D_800CD0C0 == 0)
    {
        if (att != 0)
        {
            *l = *r = v * 95 / 100;
        }
        else
        {
            *r = v;
            *l = v;
        }
    }
    else
    {
        if (q == 64)
        {
            *l = v;
            *r = v;
        }
        else if (q < 64)
        {
            *l = v;
            *r = v * q / 64;
        }
        else
        {
            *l = v * (127 - q) / 64;
            *r = v;
        }
        if (att != 0)
        {
            *l = *l - *l / 4 * att / 90;
            *r = *r - *r / 4 * att / 90;
        }
    }
    if (*l == 0)
    {
        *l = 1;
    }
    if (*r == 0)
    {
        *r = 1;
    }
}
s32 func_80075E40(s32 arg0, s32 arg1, s32 arg2)
{
    s16 b = arg1;
    s16 a = arg2;
    s32 t;
    s32 ret;

    if ((s16)arg0 < 0)
    {
        if (a > b)
        {
            t = b + 0x168;
            ret = a - t;
        }
        else
        {
            ret = a - b;
        }
    }
    else if ((s16)arg2 < (s16)arg1)
    {
        t = arg2 + 0x168;
        ret = t - arg1;
    }
    else
    {
        ret = arg2 - arg1;
    }
    return (s16)ret;
}

Node *func_80075EB0(a, b, c)
s16 a;
s32 b;
s16 c;
{
    Node *n;
    Node *h;

    if (D_800CD0F0 == 0)
    {
        h = (Node *)D_801F9B18;
        D_800CD0F0 = h;
        D_801F9B30 = 0;
        h->unk0 = a;
        D_801F9B1A = c;
        D_801F9B1C = b;
        return h;
    }
    n = D_800CD0F0;
    if (n->unk2 == c && n->unk0 == a && n->unk4 == b)
    {
        return n;
    }
    while (n->next != 0)
    {
        n = n->next;
        if (n != 0 && n->unk2 == c && n->unk0 == a && n->unk4 == b)
        {
            return n;
        }
    }
    n->next = (Node *)func_800760D0();
    if (n->next != 0)
    {
        n->next->next = 0;
        n->next->unk0 = a;
        n->next->unk2 = c;
        n->next->unk4 = b;
    }
    return n->next;
}

void *func_8007600C(a, b, c)
s16 a;
s32 b;
s16 c;
{
    Node *h = D_800CD0F0;
    Node *n;

    if (h == 0)
    {
        return 0;
    }
    n = h;
    if (n->unk2 == c && n->unk0 == a && n->unk4 == b)
    {
        return n;
    }
    while (n->next != 0)
    {
        n = n->next;
        if (n != 0 && n->unk2 == c && n->unk0 == a && n->unk4 == b)
        {
            return n;
        }
    }
    return 0;
}

Item *func_800760D0(void)
{
    s16 i;
    for (i = 0; i < 8; i++)
    {
        if (D_801F9B18[i].b == -1)
        {
            return &D_801F9B18[i];
        }
    }
    return 0;
}

Node *func_80076138(Node *n)
{
    Node *p = D_800CD0F0;
    Node *prev;
    Node *next;
    if (p == n)
    {
        next = n->next;
        n->unk2 = -1;
        D_800CD0F0 = next;
        return next;
    }
    prev = p;
    while ((p = prev->next) != n)
    {
        prev = p;
    }
    prev->next = n->next;
    n->unk2 = -1;
    return prev->next;
}

void func_80076194(s32 *a, s16 b)
{
    u8 *e = (u8 *)(b * 0x18 + a[1]);
    Node *n;
    if ((*(u16 *)e & 0x1F) == 1)
    {
        n = func_8007600C(4, a, b);
        if (n != 0)
        {
            e[9] = n->unk10;
            func_80076138(n);
        }
        n = func_8007600C(3, a, b);
        if (n != 0)
        {
            *(u16 *)(e + 0xA) = n->unk10;
            func_80076138(n);
        }
        n = func_8007600C(0, a, b);
        if (n != 0)
        {
            e[7] = n->unk10 >> 8;
            e[8] = n->unk10;
            func_80076138(n);
        }
    }
}

void func_8007627C(void)
{
    func_80070C18(1);
}

s32 D_800CD160;
s32 D_800CD164;
u8 D_800CD14C;
s32 D_800CDE34;
s32 D_800CDD9C;

void func_8007629C(s32 song)
{
    s32 i;
    s32 j;
    s32 found;
    s32 n;
    s32 r;

    if (D_800C1590[0] != 0)
    {
        D_800C15A4 = 1;
        D_800C15A8 = song;
        return;
    }
    if (D_800C1574[0] != 0)
    {
        D_800CD160 = song;
        return;
    }
    D_800CD160 = 0;
    D_800C1590[1] = song;
    D_800CD14C = 0;
    if (song == -1)
    {
        func_8009BF14(D_80035504);
        return;
    }
    func_800754D4();
    if (D_800CD164 != -1)
    {
        for (i = 0; i < D_800C15AC[D_800CD164].count; i++)
        {
            found = 0;
            for (j = 0; j < D_800C15AC[D_800C1590[1]].count; j++)
            {
                if (D_800C15AC[D_800CD164].ids[i] == D_800C15AC[D_800C1590[1]].ids[j])
                {
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                r = func_80079418(D_800C15AC[D_800CD164].ids[i]);
                if (r >= 0)
                {
                    if (D_800C1554[r] != 0)
                    {
                        func_80071CDC(D_800C1554[r]);
                        func_8003C8CC(D_800CDD9C, D_800C1554[r]);
                        D_800C1554[r] = 0;
                    }
                }
            }
        }
        D_800CDE34 = 0;
        for (i = 0; i < D_800C15AC[D_800C1590[1]].count; i++)
        {
            found = 0;
            for (j = 0; j < D_800C15AC[D_800CD164].count; j++)
            {
                if (D_800C15AC[D_800CD164].ids[j] == D_800C15AC[D_800C1590[1]].ids[i])
                {
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                D_801F20B0[D_800CDE34++] = D_800C15AC[D_800C1590[1]].ids[i];
            }
        }
    }
    else
    {
        D_800CDE34 = n = D_800C15AC[D_800C1590[1]].count;
        for (i = 0; i < D_800CDE34; i++)
        {
            D_801F20B0[i] = D_800C15AC[D_800C1590[1]].ids[i];
        }
    }
    if (D_800CDE34 != 0)
    {
        D_800C1590[0] = 1;
        func_80076BF8(0, 0);
    }
}

void func_80076698(void *a)
{
    func_8007629C(func_80079364(a));
}
