/*
 * soundsys.c: sound system: SPU, sound banks (VAB) and sequences.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "soundsys.h"

/* Error messages of sound.c. */
const char D_800352E8[] = "PlaySoundVolPan called with an invalid sound id!";
const char D_8003531C[] = "PlaySoundVolPan";
const char D_8003532C[] = "SetSoundVol called with an invalid sound id!";
const char D_8003535C[] = "SetSoundVol";
const char D_80035368[] = "GetSoundVol bad id -->%d";
const char D_80035384[] = "GetSoundVol";
const char D_80035390[] = "SetSoundPan called with an invalid sound id!";
const char D_800353C0[] = "SetSoundPan";
const char D_800353CC[] = "SetSoundNote called with an invalid sound id!";
const char D_800353FC[] = "SetSoundNote";
const u8 D_8003540C[] = "GetSoundNote called with an invalid sound id!";
const u8 D_8003543C[] = "GetSoundNote";
const u8 D_8003544C[] = "StopSound called with an invalid sound id!";
const u8 D_80035478[0x10] = "StopSound";

s16 D_800CD0C0; /* stereo/mono setting */

s16 D_800CD0C2;

s32 D_800CD0DC;

s32 D_800CD0E0;

s32 D_800CD0E4;

s32 D_800CD0E8; /* VAB slot being transferred, -1 if none */

Bank *D_800CD0EC; /* bank being transferred */

s16 D_800CD0F4;

s16 D_800CD0F6;

s16 D_800CD0F8;

s32 D_800CD104;

s32 D_800CD10C;

s32 D_800CDDBC;

s32 D_800CDE94;

s32 func_80070C18(s32 flag)
{
    s16 i;

    SsInit();
    D_800CD104 = flag;
    SsSetTableSize(D_801F8BD8, 1, 0x12);
    for (i = 0; i < 8; i++)
    {
        D_801F9B1A[i].id = -1;
    }
    for (i = 0; i < 16; i++)
    {
        D_801F8868[i] = 0;
    }
    for (i = 0; i < 6; i++)
    {
        D_801F5970[i] = 0;
    }
    for (i = 0; i < 3; i++)
    {
        D_800CDAC8[i] = 0x7F;
    }
    SsSetMVol(0x7F, 0x7F);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    D_800CD0F8 = 0;
    func_800B848C();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    func_80097C60();
    SsSetTickMode(3);
    SsStart();
    func_80070F40(1);
    return 1;
}

void func_80070DB8(void)
{
    void *node = func_8007600C(0xB, 0, 100);

    if (node != 0)
    {
        func_80076138(node);
    }
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    D_800CD0C2 = 0x7F;
}

void func_80070E18(s32 v)
{
    s32 k;
    s16 *e = func_8007600C(0xB, 0, 100);

    if (v == 0)
    {
        if (e != NULL)
        {
            func_80076138(e);
        }
        SsSetSerialVol(0, 0, 0);
        return;
    }
    k = -0x7F;
    if (e == NULL)
    {
        e = func_80075EB0(0xB, 0, 100);
    }
    if (v > -k)
    {
        e[7] = 1;
        e[4] = abs(v / k);
        e[5] = -1;
        e[6] = e[4];
    }
    else
    {
        e[7] = 0;
        e[5] = k / v;
    }
    e[8] = 0;
}

void func_80070F40(s16 mode)
{
    D_800CD0C0 = mode;
    if (mode == 1)
    {
        SsSetStereo();
    }
    else
    {
        SsSetMono();
    }
}

s16 func_80070F84(void)
{
    return D_800CD0C0;
}

Bank *func_80070F90(Bank *bank, u8 *data)
{
    return func_80071038(bank, data, 0);
}

Bank *func_80070FB0(Bank *bank, u8 *addr, u32 size)
{
    s16 res = SsVabTransBodyPartly(addr, size, (s16)bank->vab);

    if (res == -1)
    {
        D_800CD0E8 = res;
        D_800CD0EC = 0;
        return 0;
    }
    D_800CD0EC = bank;
    D_800CD0E8 = bank->vab;
    if (res == -2)
    {
        return 0;
    }
    if (res == bank->vab)
    {
        return bank;
    }
    return 0;
}

Bank *func_80071038(Bank *bank, u8 *data, s32 size)
{
    BankEntryWords tmp[69];
    s32 i;
    s32 vab;
    s32 off;
    s32 hdr;
    s32 n;
    BankEntry *e;
    s32 r;
    s32 t;

    if (bank->vab == -1)
    {
        for (r = 8; r < 16; r++)
        {
            if (D_801F8868[r] == 0)
            {
                break;
            }
        }
        if (r == 16)
        {
            return 0;
        }
        bank->vab = r;
    }
    vab = bank->vab;
    if (D_800C1514[vab] == 0)
    {
        return 0;
    }
    off = (s32)bank->entries;
    n = bank->count;
    hdr = bank->unk0;
    e = (BankEntry *)((u8 *)bank + off);
    for (i = 0; i < n; i++)
    {
        tmp[i] = ((BankEntryWords *)e)[i];
    }
    bank->unk0 = 0x56414270;
    bank->entries = (BankEntry *)7;
    r = SsVabOpenHeadSticky((u8 *)bank, bank->vab, D_800C1514[bank->vab]);
    if (r == -1)
    {
        return 0;
    }
    bank->vab = r;
    if (size == 0)
    {
        r = SsVabTransBody(data, (s16)r);
    }
    else
    {
        r = SsVabTransBodyPartly(data, size, (s16)r);
    }
    D_800CD0EC = bank;
    bank->unk0 = hdr;
    bank->entries = e;
    D_800CD0E8 = bank->vab;
    for (i = 0; i < n; i++)
    {
        ((BankEntryWords *)e)[i] = tmp[i];
        t = e[i].flags & 0x1F;
        if (t != 7 && t != 8 && t != 9 && t != 10)
        {
            e[i].unk2 = vab;
            if (t != 2)
            {
                e[i].unk3 = e[i].unk7;
            }
        }
    }
    if (r == -1)
    {
        bank->entries = (BankEntry *)off;
        D_800CD0E8 = r;
        D_800CD0EC = 0;
        return 0;
    }
    if (size == 0)
    {
        return bank;
    }
    if (r >= 0)
    {
        return bank;
    }
    return 0;
}

s16 func_800712D0(void)
{
    s16 done = SsVabTransCompleted(0);

    if (done != 0)
    {
        if (D_800CD0E8 != -1)
        {
            s32 slot = D_800CD0E8;

            D_800CD0E8 = -1;
            D_801F8868[slot] = (s32 *)D_800CD0EC;
        }
    }
    return done;
}

void func_8007132C(s32 a, s32 b, s32 c)
{
    D_800CD0DC = a;
    D_800CD0E0 = b;
    D_800CD0E4 = c;
}

SoundFile *func_80071340(SoundFile *file)
{
    if (D_800CD104 != 0)
    {
        s16 i = func_8007574C();

        if (i != -1)
        {
            D_801F5930[i] = file;
            file->handle = func_800513FC(file->name);
            return file;
        }
    }
    return 0;
}

void func_800713AC(s32 a, s32 b, s32 c)
{
    D_800CD10C = a;
    D_800CDE94 = b;
    D_800CDDBC = c;
}

s32 func_800713C0(Seq *seq)
{
    s32 i;
    s32 j;
    s32 unused[2];
    s32 vab;
    Seq **slot;
    Bank *bank = func_800755B8(seq->bank);

    if (bank == 0)
    {
        return 0;
    }
    vab = bank->vab;
    i = (s16)func_800756CC();
    if (i == -1)
    {
        return 0;
    }
    i = i * 4;
    slot = (Seq **)(i + (s32)D_801F5970);
    *slot = seq;
    if (seq->isSep == 0)
    {
        (*slot)->handle = SsSeqOpen((unsigned long *)seq->data, vab);
        SsSetMarkCallback((*slot)->handle, 0, (SsMarkCallbackProc)func_80096AE8);
        return 1;
    }
    (*slot)->handle = SsSepOpen((unsigned long *)seq->data, vab, seq->count);
    j = 0;
    if (seq->count > 0)
    {
        do
        {
            SsSetMarkCallback((*slot)->handle, j, (SsMarkCallbackProc)func_80096AE8);
            j++;
        } while (j < seq->count);
    }
    return 1;
}

void func_800714F0(u32 *p)
{
    p[3] &= 0x7FFFFFFF;
}

void func_80071508(s16 arg0, s16 arg1)
{
    s32 i;
    s16 j;
    s32 count;
    Seq *seq;
    s16 type;
    u8 idx;
    BankEx *ref;

    for (i = 0; i < 16; i++)
    {
        if (((BankEx **)D_801F8868)[i] != NULL)
        {
            if ((((BankEx **)D_801F8868)[i]->flags & 0x80000000) == 0)
            {
                count = ((BankEx **)D_801F8868)[i]->flags & 0xFF;
                for (j = 0; j < count; j++)
                {
                    if ((((BankEx **)D_801F8868)[i]->entries[j].flags & 0x1F) == 2)
                    {
                        seq = func_80075680(*(s32 *)&((BankEx **)D_801F8868)[i]->entries[j].unk12[2]);
                        if (seq != NULL)
                        {
                            ((BankEx **)D_801F8868)[i]->entries[j].unk3 = seq->handle;
                        }
                        else
                        {
                            ((BankEx **)D_801F8868)[i]->entries[j].unk3 = 0xFF;
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < 16; i++)
    {
        if (((BankEx **)D_801F8868)[i] != NULL)
        {
            count = (u8)((BankEx **)D_801F8868)[i]->flags;
            for (j = 0; j < count; j++)
            {
                type = ((BankEx **)D_801F8868)[i]->entries[j].flags & 0x1F;
                if (((BankEx **)D_801F8868)[i]->flags < 0)
                {
                    if (((s16)((BankEx **)D_801F8868)[i]->entries[j].flags >> 5) != 0)
                    {
                        type = ((s16)((BankEx **)D_801F8868)[i]->entries[j].flags & 0x8000) ? 10 : 9;
                        *(s32 *)&((BankEx **)D_801F8868)[i]->entries[j].unk12[2] =
                            ((s16)((BankEx **)D_801F8868)[i]->entries[j].flags >> 11) & 0xF;
                        ((BankEx **)D_801F8868)[i]->entries[j].unk2 =
                            (((BankEx **)D_801F8868)[i]->entries[j].flags >> 5) & 0x3F;
                    }
                }
                if (type == 7 || type == 8 || type == 9 || type == 10)
                {
                    idx = ((BankEx **)D_801F8868)[i]->entries[j].unk2;
                    if (type == 7 || type == 8)
                    {
                        ref = (BankEx *)func_800755B8(*(s32 *)&((BankEx **)D_801F8868)[i]->entries[j].unk12[2]);
                    }
                    else
                    {
                        ref = (BankEx *)func_80075600(*(s32 *)&((BankEx **)D_801F8868)[i]->entries[j].unk12[2]);
                    }
                    if (ref != NULL)
                    {
                        ((BankEx **)D_801F8868)[i]->entries[j].unk2 = ref->vab;
                        ((BankEx **)D_801F8868)[i]->entries[j].unk3 = ref->entries[idx].unk3;
                        ((BankEx **)D_801F8868)[i]->entries[j].unk4 = ref->entries[idx].unk4;
                        ((BankEx **)D_801F8868)[i]->entries[j].unk5 = ref->entries[idx].unk5;
                        ((BankEx **)D_801F8868)[i]->entries[j].unk6 = ref->entries[idx].unk6;
                        if (type == 7 || type == 9)
                        {
                            ((BankEx **)D_801F8868)[i]->entries[j].unk7 = ref->entries[idx].unk7;
                            ((BankEx **)D_801F8868)[i]->entries[j].unk8 = ref->entries[idx].unk8;
                            ((BankEx **)D_801F8868)[i]->entries[j].unk9 = ref->entries[idx].unk9;
                            ((BankEx **)D_801F8868)[i]->entries[j].unkA = ref->entries[idx].unkA;
                            ((BankEx **)D_801F8868)[i]->entries[j].unkC = ref->entries[idx].unkC;
                            ((BankEx **)D_801F8868)[i]->entries[j].unkE = ref->entries[idx].unkE;
                            ((BankEx **)D_801F8868)[i]->entries[j].unk12[0] = ref->entries[idx].unk12[0];
                            if (type == 9)
                            {
                                ((BankEx **)D_801F8868)[i]->entries[j].flags =
                                    (ref->entries[idx].flags & 0x1F) | (idx << 5) |
                                    (*(s32 *)&((BankEx **)D_801F8868)[i]->entries[j].unk12[2] << 11);
                            }
                            else
                            {
                                ((BankEx **)D_801F8868)[i]->entries[j].flags = ref->entries[idx].flags;
                            }
                        }
                        else if (type == 10)
                        {
                            ((BankEx **)D_801F8868)[i]->entries[j].flags =
                                (ref->entries[idx].flags & 0x1F) | (idx << 5) |
                                (*(s32 *)&((BankEx **)D_801F8868)[i]->entries[j].unk12[2] << 11) | 0x8000;
                        }
                        else
                        {
                            ((BankEx **)D_801F8868)[i]->entries[j].flags = ref->entries[idx].flags;
                        }
                    }
                }
                else
                {
                    ((BankEx **)D_801F8868)[i]->entries[j].unk2 = ((BankEx **)D_801F8868)[i]->vab;
                }
                if ((((BankEx **)D_801F8868)[i]->entries[j].flags & 0x1F) != 2 &&
                    ((BankEx **)D_801F8868)[i]->flags >= 0)
                {
                    ((BankEx **)D_801F8868)[i]->entries[j].unk3 = ((BankEx **)D_801F8868)[i]->entries[j].unk7;
                }
            }
            ((BankEx **)D_801F8868)[i]->flags |= 0x80000000;
        }
    }
    func_80075500(arg0, arg1);
}

void func_80071A7C(void)
{
    s32 i;
    s16 j;
    s32 k;
    s32 count;
    BankEntry *entries;

    if (D_800CD0C4 != 0)
    {
        func_800738D0();
    }
    for (i = 0; i < 16; i++)
    {
        if (D_801F8868[i] != NULL)
        {
            count = ((Bank *)D_801F8868[i])->count;
            entries = ((Bank *)D_801F8868[i])->entries;
            for (j = 0; j < count; j++)
            {
                if (((entries[j].flags & 0x1F) == 1 || (entries[j].flags & 0x1F) == 3) && entries[j].vab_tone != -1)
                {
                    func_80075324((Bank *)D_801F8868[i], j);
                }
            }
        }
    }
    k = 0;
    do
    {
        if (D_801F5970[k] != NULL)
        {
            Seq *seq = D_801F5970[k];

            if (seq->isSep == 0)
            {
                SsSeqStop(seq->handle);
                SsSetMarkCallback(D_801F5970[k]->handle, 0, 0);
                SsSeqClose(D_801F5970[k]->handle);
            }
            else
            {
                seq = D_801F5970[k];
                for (j = 0; j < D_801F5970[k]->count; j++)
                {
                    SsSepStop(D_801F5970[k]->handle, j);
                    SsSetMarkCallback(D_801F5970[k]->handle, j, 0);
                }
                SsSepClose(D_801F5970[k]->handle);
            }
            D_801F5970[k] = NULL;
        }
    } while (0);
    SsUtAllKeyOff(0);
    for (k = 0; k < 16; k++)
    {
        if (D_801F8868[k] != NULL)
        {
            SsVabClose(((Bank *)D_801F8868[k])->vab);
            D_801F8868[k] = NULL;
        }
    }
    SsEnd();
    SsStart();
}

void func_80071CDC(Bank *bank)
{
    s16 i;
    u8 count = bank->count;
    s32 entries = (s32)bank->entries;

    for (i = 0; i < count; i++)
    {
        BankEntry *e = (BankEntry *)(i * 0x18 + entries);
        s32 type = e->flags & 0x1F;

        if ((type == 1 || type == 3) && e->vab_tone != -1)
        {
            func_80075324(bank, i);
        }
    }
    SsVabClose(bank->vab);
    D_801F8868[bank->vab] = 0;
}

void func_80071DC0(Seq *seq)
{
    s16 i = 0;
    s16 j;

    while (D_801F5970[i] != seq)
    {
        if (i >= 6)
        {
            break;
        }
        i++;
    }
    if (i == 6)
    {
        return;
    }
    if (D_801F5970[i]->isSep == 0)
    {
        SsSeqStop(D_801F5970[i]->handle);
        SsSeqClose(D_801F5970[i]->handle);
    }
    else
    {
        j = 0;
        if (D_801F5970[i]->count > 0)
        {
            do
            {
                SsSepStop(D_801F5970[i]->handle, j);
                SsSetMarkCallback(D_801F5970[i]->handle, j, 0);
                j++;
            } while (j < D_801F5970[i]->count);
        }
        SsSepClose(D_801F5970[i]->handle);
    }
    while (i < 5)
    {
        D_801F5970[i] = D_801F5970[i + 1];
        i++;
    }
    D_801F5970[i] = 0;
}

/* A running fade or slide on a bank entry (list D_800CD0F0). */
typedef struct Fade
{
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 idx;
    /* 0x04 */ Bank *bank;
    /* 0x08 */ s16 reload;
    /* 0x0A */ s16 step;
    /* 0x0C */ s16 count;
    /* 0x0E */ s16 mode;
    /* 0x10 */ s16 target;
    /* 0x12 */ s16 accum;
    /* 0x14 */ s16 flag;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ struct Fade *next;
} Fade;

Fade *D_800CD0F0;
extern void func_800757C4(BankEntry *snd, s16 vol, s16 pan);
extern s16 func_80075B5C(s32 mask, s16 n);
extern s32 func_80097FE0(void);
extern s32 func_80097FF8(void);
extern void func_800739A8(void);

/* Steps every running fade once per frame, then runs the pending stream callbacks. */
void func_80071F8C(void)
{
    Fade *n;
    BankEntry *entries;
    s32 hi;
    s32 lo;
    s16 v;
    s16 i;
    s16 l;
    s16 r;
    s32 pos;
    void (*f)(s32, s32, s32);

    n = D_800CD0F0;
    while (n != NULL)
    {
        if (n->mode == 1)
        {
            if (--n->count != -1)
            {
                break;
            }
            if (n->mode == 1)
            {
                n->count = n->reload;
            }
        }
        entries = n->bank->entries;
        switch (n->type)
        {
            case 0:
                if (entries[n->idx].vab_tone != -1)
                {
                    hi = entries[n->idx].unk7;
                    lo = entries[n->idx].unk8 + n->step;
                    if (hi == n->target >> 8)
                    {
                        if ((n->step < 0 && lo < (n->target & 0xFF)) || (n->step > 0 && (n->target & 0xFF) < lo))
                        {
                            lo = (u8)n->target;
                        }
                    }
                    else
                    {
                        if (lo >= 0x80)
                        {
                            hi++;
                            lo = 0;
                        }
                        if (lo < 0)
                        {
                            hi--;
                            lo = hi != n->target >> 8 ? 0x7F : 0;
                        }
                    }
                    for (i = 0; i < entries[n->idx].vab_tone; i++)
                    {
                        SsUtChangePitch(func_80075B5C(*(s32 *)&entries[n->idx].unk12[2], i), entries[n->idx].unk2,
                                        entries[n->idx].unk5, entries[n->idx].unk11, 0, hi, lo);
                    }
                    entries[n->idx].unk7 = hi;
                    entries[n->idx].unk8 = lo;
                }
                else
                {
                    entries[n->idx].unk7 = n->target >> 8;
                    entries[n->idx].unk8 = n->target;
                }
                if (entries[n->idx].unk7 == n->target >> 8 && entries[n->idx].unk8 == (n->target & 0xFF))
                {
                    n = func_80076138(n);
                }
                else
                {
                    n = n->next;
                }
                break;
            case 1:
                n = n->next;
                break;
            case 9:
                func_80075324(n->bank, n->idx);
                n = func_80076138(n);
                break;
            case 2:
                entries[n->idx].unkA += n->step;
                n->accum += n->step;
                if (entries[n->idx].unkA < 0)
                {
                    entries[n->idx].unkA += 360;
                }
                else if (entries[n->idx].unkA > 360)
                {
                    entries[n->idx].unkA -= 360;
                }
                if ((n->step > 0 && n->accum > 0) || (n->step < 0 && n->accum < 0))
                {
                    entries[n->idx].unkA = n->target;
                }
                func_80075BAC(entries[n->idx].unk9, entries[n->idx].unkA, &l, &r, entries[n->idx].unk12[0]);
                if (entries[n->idx].unk4 == -1)
                {
                    SsSeqSetVol(entries[n->idx].unk3, l, r);
                }
                else
                {
                    SsSepSetVol(entries[n->idx].unk3, entries[n->idx].unk4, l, r);
                }
                if (entries[n->idx].unkA == n->target)
                {
                    n = func_80076138(n);
                }
                else
                {
                    n = n->next;
                }
                break;
            case 3:
                if (entries[n->idx].vab_tone != -1)
                {
                    entries[n->idx].unkA += n->step;
                    n->accum += n->step;
                    if (entries[n->idx].unkA < 0)
                    {
                        entries[n->idx].unkA += 360;
                    }
                    else if (entries[n->idx].unkA > 360)
                    {
                        entries[n->idx].unkA -= 360;
                    }
                    if ((n->step > 0 && n->accum > 0) || (n->step < 0 && n->accum < 0))
                    {
                        entries[n->idx].unkA = n->target;
                    }
                    func_80075BAC(entries[n->idx].unk9, entries[n->idx].unkA, &l, &r, entries[n->idx].unk12[0]);
                    func_800757C4(entries + n->idx, l, r);
                }
                else
                {
                    entries[n->idx].unkA = n->target;
                }
                if (entries[n->idx].unkA == n->target)
                {
                    n = func_80076138(n);
                }
                else
                {
                    n = n->next;
                }
                break;
            case 4:
                if (entries[n->idx].vab_tone != -1)
                {
                    v = entries[n->idx].unk9 + n->step;
                    if ((n->step > 0 && v > n->target) || (n->step < 0 && v < n->target))
                    {
                        v = n->target;
                    }
                    func_80075BAC(v, entries[n->idx].unkA, &l, &r, entries[n->idx].unk12[0]);
                    entries[n->idx].unk9 = v;
                    func_800757C4(entries + n->idx, l, r);
                }
                else
                {
                    entries[n->idx].unk9 = n->target;
                }
                if (entries[n->idx].unk9 == n->target)
                {
                    if (n->flag == 1)
                    {
                        func_80075324(n->bank, n->idx);
                    }
                    n = func_80076138(n);
                }
                else
                {
                    n = n->next;
                }
                break;
            case 10:
                if (D_800CD0C4 != 0)
                {
                    v = entries[n->idx].unk9 + n->step;
                    if ((n->step > 0 && v > n->target) || (n->step < 0 && v < n->target))
                    {
                        v = n->target;
                    }
                    entries[n->idx].unk9 = v;
                    func_800739A8();
                }
                else
                {
                    entries[n->idx].unk9 = n->target;
                }
                if (entries[n->idx].unk9 == n->target)
                {
                    if (n->flag == 1)
                    {
                        func_800738D0();
                    }
                    n = func_80076138(n);
                }
                else
                {
                    n = n->next;
                }
                break;
            case 11:
                v = D_800CD0C2 + n->step;
                if ((n->step > 0 && v > n->target) || (n->step < 0 && v < n->target))
                {
                    v = n->target;
                }
                D_800CD0C2 = v;
                SsSetSerialVol(0, v, v);
                if (v == n->target)
                {
                    n = func_80076138(n);
                }
                else
                {
                    n = n->next;
                }
                break;
        }
    }
    if (D_800CD0E8 != -1 && func_800712D0() != 0 && D_800CD0DC != 0)
    {
        ((void (*)(s32, s32))D_800CD0DC)(D_800CD0E0, D_800CD0E4);
        D_800CD0DC = 0;
    }
    if (D_800CD10C != 0)
    {
        f = (void (*)(s32, s32, s32))D_800CD10C;
        if (D_800CDE94 == -1 && func_80097FE0() == 0)
        {
            D_800CD10C = 0;
            f(D_800CDE94, -1, D_800CDDBC);
        }
        else if (D_800CDE94 != -1)
        {
            if (func_80097FE0() != 0)
            {
                pos = func_80097FF8();
                if (pos >= D_800CDE94)
                {
                    D_800CD10C = 0;
                    f(D_800CDE94, pos, D_800CDDBC);
                }
            }
            else
            {
                D_800CD10C = 0;
                f(D_800CDE94, -1, D_800CDDBC);
            }
        }
    }
}

void func_8007295C(void)
{
    D_800CD0F8 = 0;
    D_800CD0F4 = 0;
    D_800CD0F6 = 0;
    func_800B848C();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    SpuClearReverbWorkArea(D_800CD0F4);
    func_80071A7C();
    func_80097E00();
    SsEnd();
    SsQuit();
}

s16 func_800729C8(s32 i)
{
    return D_800CDAC8[i];
}

BankEntry *D_800CD0C4;

s16 D_800CD0CC;

s16 D_800CD108;

s16 D_800CD10A;

void func_800729E0(s32 cat, s16 vol)
{
    s16 left;
    s16 right;
    s16 j;
    s32 v;
    s32 k;
    s16 n;
    BankEntry *ent;
    BankEntry *e;

    D_800CDAC8[cat] = vol;
    if (vol >= 0x80)
    {
        D_800CDAC8[cat] = 0x7F;
    }
    if (D_800CD0C4 != 0 && cat == D_800CD0C4[D_800CD0CC].unk12[0])
    {
        func_800739A8();
    }
    if (cat == 2)
    {
        v = D_800CD108 * 60 / 100;
        func_80075BAC((s16)v < 0x80 ? v : 0x7F, D_800CD10A, &left, &right, cat);
        SsSetSerialVol(0, left, right);
    }
    for (k = 0; k < 16; k++)
    {
        if (D_801F8868[k] != 0)
        {
            n = ((Bank *)D_801F8868[k])->count;
            ent = ((Bank *)D_801F8868[k])->entries;
            for (j = 0; j < n; j++)
            {
                e = (BankEntry *)(j * sizeof(BankEntry) + (s32)ent);
                if (((e->flags & 0x1F) == 1 || (e->flags & 0x1F) == 3) && e->vab_tone != -1)
                {
                    func_80073EAC((Bank *)D_801F8868[k], j, e->unk9, 0, 2);
                }
            }
        }
    }
}

/* Initialised data (.data) of this file. */
u32 D_800C1514[16] = {0x1040, 0x6FA40, 0x31D00, 0x42640, 0x55840, 0, 0, 0, 0x47740, 0, 0, 0, 0, 0, 0, 0};
