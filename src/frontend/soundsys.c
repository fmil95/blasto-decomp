/*
 * soundsys.c: sound banks (VAB), sequences and sound channel playback.
 */

#include "frontend.h"

struct SndChan *func_8004BF14(s16 a, s32 b, s16 c);
s32 func_8004B60C(s16 id);
struct SndChan *func_8004C040(struct SndChan *a);
struct VabWork *func_80046F40(struct VabWork *vab, s32 body, s32 size);
void SsSetSerialAttr(s32 a, s32 b, s32 c);
void SsSetSerialVol(s32 a, s32 b, s32 c);
s16 SsVabTransBodyPartly(s32 a, s32 b, s16 vab);
s16 SsVabTransCompleted(s32 a);
s32 func_8004B654(void);
s32 func_80051304(s32 a);
extern struct VabWork *D_801BC390[];
extern struct SeqEntry *D_801BBC18[];
/* A VAB transfer (func_80046EB8). */
typedef struct Tone
{
    /* 0x00 */ u16 flags; /* low 5 bits: type */
    /* 0x02 */ u8 slot;   /* D_801BC390 index */
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 vol;
    /* 0x0A */ s16 pan;
    /* 0x0C */ u8 defVol;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s16 defPan;
    /* 0x10 */ s8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ s32 voices; /* bit mask */
} Tone;                    /* size 0x18 */
/* VAB program attributes (libsnd ProgAtr). */
typedef struct VabProg
{
    /* 0x00 */ u8 tones;
    /* 0x01 */ u8 mvol;
    /* 0x02 */ u8 prior;
    /* 0x03 */ u8 mode;
    /* 0x04 */ u8 mpan;
    /* 0x05 */ u8 pad5[0x3];
    /* 0x08 */ s32 vags; /* index of the program's block of 16 tones */
    /* 0x0C */ u8 padC[0x4];
} VabProg; /* size 0x10 */
/* VAB tone attributes (libsnd VagAtr). */
typedef struct VabVag
{
    /* 0x00 */ u8 prior;
    /* 0x01 */ u8 mode;
    /* 0x02 */ u8 vol;
    /* 0x03 */ u8 pan;
    /* 0x04 */ u8 pad4[0x1C];
} VabVag; /* size 0x20 */
/* A loaded sound bank: a VAB header with some fields reused. */
typedef struct VabWork
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Tone *tones;
    /* 0x08 */ s32 vabId;
    /* 0x0C */ u8 count;
    /* 0x0D */ u8 padD[0xB];
    /* 0x18 */ u8 mvol;
    /* 0x19 */ u8 pan;
    /* 0x1A */ u8 pad1A[0x6];
    /* 0x20 */ VabProg progs[128];
    /* 0x820 */ VabVag vags[1];
} VabWork;
/* An open sequence (func_800473F8). */
typedef struct SeqEntry
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4[0x8];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10[0x74];
    /* 0x84 */ s32 unk84;    /* base of the track data */
    /* 0x88 */ s32 unk88[1]; /* offset of each bank of 15 tracks */
} SeqEntry;
/* A sound entry (D_801BBC48). */
typedef struct SfxEntry
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4; /* 0: SEQ, else SEP */
    /* 0x06 */ s16 unk6; /* number of sequences */
    /* 0x08 */ s32 unk8; /* VAB id */
    /* 0x0C */ s16 unkC; /* access number */
    /* 0x0E */ u8 unkE[0x2];
    /* 0x10 */ u32 data[1];
} SfxEntry;
/* A playing sound channel, linked through `next` (D_800835C4). */
typedef struct SndChan
{
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14; /* stop when done */
    /* 0x16 */ u8 unk16[0x2];
    /* 0x18 */ struct SndChan *next;
} SndChan; /* size 0x1C */
extern s16 D_80083B00[];
extern SfxEntry *D_801BBC48[];
void SsUtSetReverbDepth(s16 l, s16 r);
void SsSetStereo(void);
void SsSetMono(void);
void func_8004B22C(VabWork *vab, s16 id);
VabWork *func_8004B4C0(s32 id);
s16 func_8004A434(VabWork *vab, s16 a, s16 b);
void func_8004B7C8(VabWork *vab, s16 a, s16 b, s16 c, s16 d, s16 *l, s16 *r);
s16 func_8004BA64(s32 mask, s16 n);
s16 func_8004B0D0(VabWork *vab, s16 a, s16 b);
void func_800709B4(void);
void SsUtSetReverbType(s16 type);
void SpuClearReverbWorkArea(s16 mode);
void func_80047984(void);
void func_80052C24(void);
void SsEnd(void);
void SsQuit(void);
s16 SsVabOpenHeadSticky(VabWork *vab, s16 vabId, u32 addr);
s16 SsVabTransBody(s32 body, s16 vabId);
extern u32 D_80079C34[]; /* SPU address of each VAB slot */
void func_8004B3AC(void);
void func_8004B3DC(void);
s32 func_800512F8(s32 data, s16 track, s32 arg2);
void func_80052BB4(void);
void func_80052C80(s32 data, s16 track, s32 prev, s32 arg3);
void func_800498B0(void);
s16 SsIsEos(s16 access, s16 seq);
void SsSepPause(s16 access, s16 seq);
void SsSepReplay(s16 access, s16 seq);
extern u8 D_801BC180[]; /* paused SEP numbers */
void SsInit(void);
void SsSetTableSize(char *table, s16 seqs, s16 seps);
void SsSetTickMode(s32 mode);
void SsStart(void);
void SsSeqClose(s16 seq);
void SsSepClose(s16 sep);
void SsSetMVol(s16 l, s16 r);
void func_8005091C(void);
extern char D_801BC6C8[]; /* SEQ/SEP attribute table */
void func_80050950(void);
void SsSepSetVol(s16 access, s16 seq, s16 l, s16 r);
void func_80050940(s32 a, s16 b);
void func_8004BAB4(s16 vol, s16 angle, s16 *l, s16 *r, s16 channel);
void func_800495DC(s32 mute);
SndChan *func_8004BFD8(void);
int abs(int x);
s16 SsSeqOpen(u32 *data, s16 vabId);
s16 SsSepOpen(u32 *data, s16 vabId, s16 count);
void SsSetMarkCallback(s16 access, s16 seq, void (*proc)());
void func_8004F7A4(s32 a, s32 b, s32 c);
struct SndChan *func_8004BDB8(s16 a, s32 b, s16 c);
s32 SsVoKeyOff(s32 vabPro, s32 pitch);
void SsSeqStop(s16 seq);
void func_8004C09C(VabWork *vab, s16 id);
void SsVabClose(s16 vabId);
void SsUtSetDetVVol(s16 voice, s16 l, s16 r);
extern char D_800835E8[]; /* "audio.c" */
/* Fatal error from the sound code; it also passes the file, function and line. */
#define SOUND_ERROR(msg, func, line)                                                                                   \
    ((void (*)(const char *, const char *, const char *, s32))func_8003DC40)(msg, D_800835E8, func, line)
void SsSepStop(s16 access, s16 seq);
void SsUtReverbOn(void);
s32 func_80048FD0(struct SeqEntry *seq, s16 track, s16 vol, s16 pan, s16 next, s32 arg5);
s16 func_80048AE4(VabWork *vab, s16 a, s16 b, s16 c);
void func_80049DB4(VabWork *vab, s16 a, s16 b, s16 c, s16 d);
void func_8004A710(VabWork *vab, s16 a, s16 b, s16 c, s16 d);
void func_8004ABEC(VabWork *vab, s16 a, s16 b, s16 c, s16 d);
struct SeqEntry *func_8004B68C(s32 id);
void func_8004B6CC(Tone *tone, s16 a, s16 b);
s16 func_8004BD48(s16 flags, s16 a, s16 b);
s32 func_80052E1C(void);
void SsSeqSetCrescendo(s16 access, s16 vol, s16 time);
void SsSepSetCrescendo(s16 access, s16 seq, s16 vol, s16 time);
s16 SsUtChangePitch(s16 voice, s16 vabId, s16 prog, s16 oldNote, s16 oldFine, s16 newNote, s16 newFine);
s32 SsVoKeyOn(s32 vabPro, s32 pitch, u16 volL, u16 volR);
void SsSeqSetVol(s16 access, s16 l, s16 r);
void SsSeqPlay(s16 access, char mode, s16 times);
void SsSepPlay(s16 access, s16 seq, char mode, s16 times);
extern SndChan D_801BD388[8]; /* pool of channels */
/* Error messages, with the name of the reporting function. */
const char D_80035418[] = "PlaySoundVolPan called with an invalid sound id!";
const char D_8003544C[] = "PlaySoundVolPan";
const char D_8003545C[] = "SetSoundVol called with an invalid sound id!";
const char D_8003548C[] = "SetSoundVol";
const char D_80035498[] = "GetSoundVol bad id -->%d";
const char D_800354B4[] = "GetSoundVol";
const char D_800354C0[] = "SetSoundPan called with an invalid sound id!";
const char D_800354F0[] = "SetSoundPan";
const char D_800354FC[] = "SetSoundNote called with an invalid sound id!";
const char D_8003552C[] = "SetSoundNote";
const char D_8003553C[] = "GetSoundNote called with an invalid sound id!";
const char D_8003556C[] = "GetSoundNote";
const char D_8003557C[] = "StopSound called with an invalid sound id!";
const char D_800355A8[] = "StopSound";

/* Small data owned by this file, in address order. */
s16 D_80083594 = 1;
s16 D_80083596 = 0;
Tone *D_80083598 = 0;
struct VabWork *D_8008359C = 0;
s16 D_800835A0 = 0;
s16 D_800835A2 = 0;
s32 D_800835A4 = 0;
s32 D_800835A8 = 0;
s16 D_800835AC = 0;
s16 D_800835AE = 0;
s32 D_800835B0 = 0;
s32 D_800835B4 = 0;
s32 D_800835B8 = 0;
s32 D_800835BC = -1;
void *D_800835C0 = 0;
SndChan *D_800835C4 = 0;
s16 D_800835C8 = -1;
s16 D_800835CA = 0;
s16 D_800835CC = 0;
s16 D_800835CE = 0;
s32 D_800835D0 = 0;
s16 D_800835D4 = 0;
s16 D_800835D6 = 0;
s32 D_800835D8 = 0;
s16 D_800835DC = 0;
s16 D_800835DE = 0;
s32 D_800835E0 = 0;
s32 D_800835E4 = 0;
s32 D_80083C84;
s32 D_80083D08;

s32 func_80046B20(s32 arg0)
{
    s16 i;

    SsInit();
    D_800835D8 = arg0;
    SsSetTableSize(D_801BC6C8, 1, 0x12);
    for (i = 0; i < 8; i++)
    {
        D_801BD388[i].unk2 = -1;
    }
    for (i = 0; i < 16; i++)
    {
        D_801BC390[i] = 0;
    }
    for (i = 0; i < 6; i++)
    {
        D_801BBC48[i] = 0;
    }
    for (i = 0; i < 3; i++)
    {
        D_80083B00[i] = 0x7F;
    }
    SsSetMVol(0x7F, 0x7F);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    D_800835CC = 0;
    func_800709B4();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    func_8005091C();
    SsSetTickMode(3);
    SsStart();
    func_80046E48(1);
    return 1;
}

/* Stops sequence 0xB and resets the serial volume. */
void func_80046CC0(void)
{
    struct SndChan *seq = func_8004BF14(0xB, 0, 0x64);

    if (seq != 0)
    {
        func_8004C040(seq);
    }
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    D_80083596 = 0x7F;
}

void func_80046D20(s32 vol)
{
    SndChan *chan = func_8004BF14(0xB, 0, 0x64);
    s32 min;
    s32 max;

    if (vol == 0)
    {
        if (chan != 0)
        {
            func_8004C040(chan);
        }
        SsSetSerialVol(0, 0, 0);
        return;
    }
    min = -0x7F;
    if (chan == 0)
    {
        chan = func_8004BDB8(0xB, 0, 0x64);
    }
    max = 0x7F;
    if (vol > max)
    {
        chan->unkE = 1;
        chan->unk8 = abs(vol / min);
        chan->unkA = -1;
        chan->unkC = chan->unk8;
    }
    else
    {
        chan->unkE = 0;
        chan->unkA = min / vol;
    }
    chan->unk10 = 0;
}

void func_80046E48(s32 mode)
{
    D_80083594 = mode;
    if ((s16)mode == 1)
    {
        SsSetStereo();
    }
    else
    {
        SsSetMono();
    }
}

s16 func_80046E8C(void)
{
    return D_80083594;
}

void func_80046E98(s32 a, s32 b)
{
    func_80046F40((struct VabWork *)a, b, 0);
}

/* Transfers a VAB body; remembers the progress in D_800835BC/D_800835C0. */
void *func_80046EB8(VabWork *vab, s32 arg1, s32 arg2)
{
    s16 r;

    r = SsVabTransBodyPartly(arg1, arg2, vab->vabId);
    if (r == -1)
    {
        D_800835BC = r;
        D_800835C0 = 0;
        return 0;
    }
    D_800835C0 = vab;
    D_800835BC = vab->vabId;
    if (r == -2)
    {
        return 0;
    }
    if (r == vab->vabId)
    {
        return vab;
    }
    return 0;
}

VabWork *func_80046F40(VabWork *vab, s32 body, s32 size)
{
    Tone saved[69];
    s32 id;
    s32 j;
    s32 slot;
    s32 offset;
    s32 count;
    s32 magic;
    Tone *tones;
    s32 type;

    if (vab->vabId == -1)
    {
        for (id = 8; id < 16; id++)
        {
            if (D_801BC390[id] == 0)
            {
                break;
            }
        }
        if (id == 16)
        {
            return 0;
        }
        vab->vabId = id;
    }
    slot = vab->vabId;
    if (D_80079C34[slot] == 0)
    {
        return 0;
    }
    offset = (s32)vab->tones;
    count = vab->count;
    magic = vab->unk0;
    tones = (Tone *)((u8 *)vab + offset);
    for (j = 0; j < count; j++)
    {
        saved[j] = tones[j];
    }
    vab->unk0 = 0x56414270; /* "pBAV" */
    vab->tones = (Tone *)7;
    id = SsVabOpenHeadSticky(vab, vab->vabId, D_80079C34[vab->vabId]);
    if (id == -1)
    {
        return 0;
    }
    vab->vabId = id;
    if (size == 0)
    {
        id = SsVabTransBody(body, vab->vabId);
    }
    else
    {
        id = SsVabTransBodyPartly(body, size, vab->vabId);
    }
    D_800835C0 = vab;
    vab->unk0 = magic;
    vab->tones = tones;
    D_800835BC = vab->vabId;
    for (j = 0; j < count; j++)
    {
        tones[j] = saved[j];
        type = tones[j].flags & 0x1F;
        if (type != 7 && type != 8 && type != 9 && type != 10)
        {
            tones[j].slot = slot;
            if (type != 2)
            {
                tones[j].unk3 = tones[j].unk7;
            }
        }
    }
    if (id == -1)
    {
        vab->tones = (Tone *)offset;
        D_800835BC = id;
        D_800835C0 = 0;
        return 0;
    }
    if (size == 0)
    {
        return vab;
    }
    if (id >= 0)
    {
        return vab;
    }
    return 0;
}

/* Checks the pending VAB transfer and unregisters it when done. */
s16 func_800471D8(void)
{
    s16 r = SsVabTransCompleted(0);

    if (r != 0 && D_800835BC != -1)
    {
        s32 id = D_800835BC;

        D_800835BC = -1;
        D_801BC390[id] = D_800835C0;
    }
    return r;
}

void func_80047234(s32 a, s32 b, s32 c)
{
    D_800835B0 = a;
    D_800835B4 = b;
    D_800835B8 = c;
}

/* Registers `arg0` in a free sequence slot. */
void *func_80047248(void *arg0)
{
    if (D_800835D8 != 0)
    {
        s16 slot = func_8004B654();

        if (slot != -1)
        {
            D_801BBC18[slot] = arg0;
            *(s32 *)((u8 *)arg0 + 0x84) = func_80051304((s32)((u8 *)arg0 + 4));
            return arg0;
        }
    }
    return 0;
}

void func_800472B4(s32 a, s32 b, s32 c)
{
    D_800835E0 = a;
    D_80083D08 = b;
    D_80083C84 = c;
}

s32 func_800472C8(SfxEntry *seq)
{
    VabWork *vab = func_8004B4C0(seq->unk8);
    s32 vabId;
    s16 slot;
    s32 i;

    if (vab == 0)
    {
        return 0;
    }
    vabId = vab->vabId;
    slot = func_8004B5D4();
    if (slot == -1)
    {
        return 0;
    }
    D_801BBC48[slot] = seq;
    if (seq->unk4 == 0)
    {
        D_801BBC48[slot]->unkC = SsSeqOpen(seq->data, vabId);
        SsSetMarkCallback(D_801BBC48[slot]->unkC, 0, func_8004F7A4);
        return 1;
    }
    D_801BBC48[slot]->unkC = SsSepOpen(seq->data, vabId, seq->unk6);
    for (i = 0; i < seq->unk6; i++)
    {
        SsSetMarkCallback(D_801BBC48[slot]->unkC, i, func_8004F7A4);
    }
    return 1;
}

/* Clears the top bit of the sequence handle (marks it stopped). */
void func_800473F8(SeqEntry *arg0)
{
    arg0->unkC &= 0x7FFFFFFF;
}

void func_8004B408(s16 type, s16 depth);
VabWork *func_8004B508(s32 id);
SfxEntry *func_8004B588(s32 id);

/* The word at VabWork 0x0C: low byte is the tone count, bit 31 marks the bank's tones as resolved. */
#define VAB_FLAGS(vab) (*(s32 *)&(vab)->count)

/* Resolves every loaded bank's tones against the sound tables, then sets the reverb. */
void func_80047410(s32 type, s32 depth)
{
    s32 j;
    VabWork *src;
    SfxEntry *sfx;
    s32 count;
    s16 i;
    s16 kind;
    u8 slot;

    for (j = 0; j < 16; j++)
    {
        if (D_801BC390[j] != 0 && !(VAB_FLAGS(D_801BC390[j]) & 0x80000000))
        {
            count = VAB_FLAGS(D_801BC390[j]) & 0xFF;
            for (i = 0; i < count; i++)
            {
                if ((D_801BC390[j]->tones[i].flags & 0x1F) == 2)
                {
                    sfx = func_8004B588(D_801BC390[j]->tones[i].voices);
                    if (sfx != 0)
                    {
                        D_801BC390[j]->tones[i].unk3 = sfx->unkC;
                    }
                    else
                    {
                        D_801BC390[j]->tones[i].unk3 = 0xFF;
                    }
                }
            }
        }
    }
    for (j = 0; j < 16; j++)
    {
        if (D_801BC390[j] == 0)
        {
            continue;
        }
        count = D_801BC390[j]->count;
        for (i = 0; i < count; i++)
        {
            kind = D_801BC390[j]->tones[i].flags & 0x1F;
            if (VAB_FLAGS(D_801BC390[j]) < 0 && (s16)D_801BC390[j]->tones[i].flags >> 5 != 0)
            {
                kind = 9;
                if ((s16)D_801BC390[j]->tones[i].flags & 0x8000)
                {
                    kind = 10;
                }
                D_801BC390[j]->tones[i].voices = ((s16)D_801BC390[j]->tones[i].flags >> 11) & 0xF;
                D_801BC390[j]->tones[i].slot = (D_801BC390[j]->tones[i].flags >> 5) & 0x3F;
            }
            if (kind == 7 || kind == 8 || kind == 9 || kind == 10)
            {
                slot = D_801BC390[j]->tones[i].slot;
                if (kind == 7 || kind == 8)
                {
                    src = func_8004B4C0(D_801BC390[j]->tones[i].voices);
                }
                else
                {
                    src = func_8004B508(D_801BC390[j]->tones[i].voices);
                }
                if (src != 0)
                {
                    D_801BC390[j]->tones[i].slot = src->vabId;
                    D_801BC390[j]->tones[i].unk3 = src->tones[slot].unk3;
                    D_801BC390[j]->tones[i].unk4 = src->tones[slot].unk4;
                    D_801BC390[j]->tones[i].unk5 = src->tones[slot].unk5;
                    D_801BC390[j]->tones[i].unk6 = src->tones[slot].unk6;
                    if (kind == 7 || kind == 9)
                    {
                        D_801BC390[j]->tones[i].unk7 = src->tones[slot].unk7;
                        D_801BC390[j]->tones[i].unk8 = src->tones[slot].unk8;
                        D_801BC390[j]->tones[i].vol = src->tones[slot].vol;
                        D_801BC390[j]->tones[i].pan = src->tones[slot].pan;
                        D_801BC390[j]->tones[i].defVol = src->tones[slot].defVol;
                        D_801BC390[j]->tones[i].defPan = src->tones[slot].defPan;
                        D_801BC390[j]->tones[i].unk12 = src->tones[slot].unk12;
                        if (kind == 9)
                        {
                            D_801BC390[j]->tones[i].flags =
                                (src->tones[slot].flags & 0x1F) | (slot << 5) | (D_801BC390[j]->tones[i].voices << 11);
                        }
                        else
                        {
                            D_801BC390[j]->tones[i].flags = src->tones[slot].flags;
                        }
                    }
                    else if (kind == 10)
                    {
                        D_801BC390[j]->tones[i].flags = (src->tones[slot].flags & 0x1F) | (slot << 5) |
                                                        (D_801BC390[j]->tones[i].voices << 11) | 0x8000;
                    }
                    else
                    {
                        D_801BC390[j]->tones[i].flags = src->tones[slot].flags;
                    }
                }
            }
            else
            {
                D_801BC390[j]->tones[i].slot = D_801BC390[j]->vabId;
            }
            if ((D_801BC390[j]->tones[i].flags & 0x1F) != 2 && VAB_FLAGS(D_801BC390[j]) >= 0)
            {
                D_801BC390[j]->tones[i].unk3 = D_801BC390[j]->tones[i].unk7;
            }
        }
        VAB_FLAGS(D_801BC390[j]) |= 0x80000000;
    }
    func_8004B408(type, depth);
}
void func_80047984(void)
{
    s32 i;
    s16 j;
    s32 k;
    s32 count;
    Tone *tones;

    if (D_80083598 != 0)
    {
        func_800497D8();
    }
    for (i = 0; i < 16; i++)
    {
        if (D_801BC390[i] != 0)
        {
            count = D_801BC390[i]->count;
            tones = D_801BC390[i]->tones;
            for (j = 0; j < count; j++)
            {
                if (((tones[j].flags & 0x1F) == 1 || (tones[j].flags & 0x1F) == 3) && tones[j].unk10 != -1)
                {
                    func_8004B22C(D_801BC390[i], j);
                }
            }
        }
    }
    k = 0;
    do
    {
        if (D_801BBC48[k] != 0)
        {
            SfxEntry *seq = D_801BBC48[k];

            if (seq->unk4 == 0)
            {
                SsSeqStop(seq->unkC);
                SsSetMarkCallback(D_801BBC48[k]->unkC, 0, 0);
                SsSeqClose(D_801BBC48[k]->unkC);
            }
            else
            {
                seq = D_801BBC48[k];
                for (j = 0; j < D_801BBC48[k]->unk6; j++)
                {
                    SsSepStop(D_801BBC48[k]->unkC, j);
                    SsSetMarkCallback(D_801BBC48[k]->unkC, j, 0);
                }
                SsSepClose(D_801BBC48[k]->unkC);
            }
            D_801BBC48[k] = 0;
        }
    } while (0);
    SsUtAllKeyOff(0);
    for (k = 0; k < 16; k++)
    {
        if (D_801BC390[k] != 0)
        {
            SsVabClose(D_801BC390[k]->vabId);
            D_801BC390[k] = 0;
        }
    }
    SsEnd();
    SsStart();
}
void func_80047BE4(VabWork *vab)
{
    s16 i;
    u8 count = vab->count;
    Tone *tones = vab->tones;
    s32 type;

    for (i = 0; i < count; i++)
    {
        type = tones[i].flags & 0x1F;
        if ((type == 1 || type == 3) && tones[i].unk10 != -1)
        {
            func_8004B22C(vab, i);
        }
    }
    SsVabClose(vab->vabId);
    D_801BC390[vab->vabId] = 0;
}
void func_80047CC8(SfxEntry *seq)
{
    s16 i;
    s16 j;

    i = 0;
    while (D_801BBC48[i] != seq && i < 6)
    {
        i++;
    }
    if (i == 6)
    {
        return;
    }
    if (D_801BBC48[i]->unk4 == 0)
    {
        SsSeqStop(D_801BBC48[i]->unkC);
        SsSeqClose(D_801BBC48[i]->unkC);
    }
    else
    {
        for (j = 0; j < D_801BBC48[i]->unk6; j++)
        {
            SsSepStop(D_801BBC48[i]->unkC, j);
            SsSetMarkCallback(D_801BBC48[i]->unkC, j, 0);
        }
        SsSepClose(D_801BBC48[i]->unkC);
    }
    for (; i < 5; i++)
    {
        D_801BBC48[i] = D_801BBC48[i + 1];
    }
    D_801BBC48[i] = 0;
}
void func_80047E94(void)
{
    SndChan *chan = D_800835C4;
    Tone *tones;
    s32 note;
    s32 fine;
    s16 vol;
    s16 i;
    s16 l;
    s16 r;
    s32 pos;
    void (*cb)(s32, s32, s32);

    if (chan != 0)
    {
loop:
        if (chan->unkE == 1)
        {
            if (--chan->unkC != -1)
            {
                goto end;
            }
            if (chan->unkE == 1)
            {
                chan->unkC = chan->unk8;
            }
        }
        tones = ((VabWork *)chan->unk4)->tones;
        switch (chan->unk0)
        {
            case 0:
                if (tones[chan->unk2].unk10 != -1)
                {
                    note = tones[chan->unk2].unk7;
                    fine = tones[chan->unk2].unk8 + chan->unkA;
                    if (note == chan->unk10 >> 8)
                    {
                        if ((chan->unkA < 0 && fine < (chan->unk10 & 0xFF)) ||
                            (chan->unkA > 0 && fine > (chan->unk10 & 0xFF)))
                        {
                            fine = chan->unk10 & 0xFF;
                        }
                    }
                    else
                    {
                        if (fine >= 0x80)
                        {
                            note++;
                            fine = 0;
                        }
                        if (fine < 0)
                        {
                            note--;
                            fine = (note != chan->unk10 >> 8) ? 0x7F : 0;
                        }
                    }
                    for (i = 0; i < tones[chan->unk2].unk10; i++)
                    {
                        SsUtChangePitch(func_8004BA64(tones[chan->unk2].voices, i), tones[chan->unk2].slot,
                                        tones[chan->unk2].unk5, tones[chan->unk2].unk11, 0, note, fine);
                    }
                    tones[chan->unk2].unk7 = note;
                    tones[chan->unk2].unk8 = fine;
                }
                else
                {
                    tones[chan->unk2].unk7 = (u16)chan->unk10 >> 8;
                    tones[chan->unk2].unk8 = chan->unk10;
                }
                if (tones[chan->unk2].unk7 == chan->unk10 >> 8 && tones[chan->unk2].unk8 == (chan->unk10 & 0xFF))
                {
                    chan = func_8004C040(chan);
                    break;
                }
                chan = chan->next;
                break;
            case 9:
                func_8004B22C((VabWork *)chan->unk4, chan->unk2);
                chan = func_8004C040(chan);
                break;
            case 2:
                tones[chan->unk2].pan += chan->unkA;
                chan->unk12 += chan->unkA;
                if (tones[chan->unk2].pan < 0)
                {
                    tones[chan->unk2].pan += 360;
                }
                else if (tones[chan->unk2].pan > 360)
                {
                    tones[chan->unk2].pan -= 360;
                }
                if ((chan->unkA > 0 && chan->unk12 > 0) || (chan->unkA < 0 && chan->unk12 < 0))
                {
                    tones[chan->unk2].pan = chan->unk10;
                }
                func_8004BAB4(tones[chan->unk2].vol, tones[chan->unk2].pan, &l, &r, tones[chan->unk2].unk12);
                if (tones[chan->unk2].unk4 == -1)
                {
                    SsSeqSetVol(tones[chan->unk2].unk3, l, r);
                }
                else
                {
                    SsSepSetVol(tones[chan->unk2].unk3, tones[chan->unk2].unk4, l, r);
                }
pan_done:
                if (tones[chan->unk2].pan == chan->unk10)
                {
                    chan = func_8004C040(chan);
                    break;
                }
                chan = chan->next;
                break;
            case 3:
                if (tones[chan->unk2].unk10 != -1)
                {
                    tones[chan->unk2].pan += chan->unkA;
                    chan->unk12 += chan->unkA;
                    if (tones[chan->unk2].pan < 0)
                    {
                        tones[chan->unk2].pan += 360;
                    }
                    else if (tones[chan->unk2].pan > 360)
                    {
                        tones[chan->unk2].pan -= 360;
                    }
                    if ((chan->unkA > 0 && chan->unk12 > 0) || (chan->unkA < 0 && chan->unk12 < 0))
                    {
                        tones[chan->unk2].pan = chan->unk10;
                    }
                    func_8004BAB4(tones[chan->unk2].vol, tones[chan->unk2].pan, &l, &r, tones[chan->unk2].unk12);
                    func_8004B6CC(&tones[chan->unk2], l, r);
                }
                else
                {
                    tones[chan->unk2].pan = chan->unk10;
                }
                goto pan_done;
            case 4:
                if (tones[chan->unk2].unk10 != -1)
                {
                    vol = tones[chan->unk2].vol + chan->unkA;
                    if ((chan->unkA > 0 && vol > chan->unk10) || (chan->unkA < 0 && vol < chan->unk10))
                    {
                        vol = chan->unk10;
                    }
                    func_8004BAB4(vol, tones[chan->unk2].pan, &l, &r, tones[chan->unk2].unk12);
                    tones[chan->unk2].vol = vol;
                    func_8004B6CC(&tones[chan->unk2], l, r);
                }
                else
                {
                    tones[chan->unk2].vol = chan->unk10;
                }
                if (tones[chan->unk2].vol == chan->unk10)
                {
                    if (chan->unk14 == 1)
                    {
                        func_8004B22C((VabWork *)chan->unk4, chan->unk2);
                    }
                    chan = func_8004C040(chan);
                    break;
                }
                chan = chan->next;
                break;
            case 10:
                if (D_80083598 != 0)
                {
                    vol = tones[chan->unk2].vol + chan->unkA;
                    if ((chan->unkA > 0 && vol > chan->unk10) || (chan->unkA < 0 && vol < chan->unk10))
                    {
                        vol = chan->unk10;
                    }
                    tones[chan->unk2].vol = vol;
                    func_800498B0();
                }
                else
                {
                    tones[chan->unk2].vol = chan->unk10;
                }
                if (tones[chan->unk2].vol == chan->unk10)
                {
                    if (chan->unk14 == 1)
                    {
                        func_800497D8();
                    }
                    chan = func_8004C040(chan);
                    break;
                }
                chan = chan->next;
                break;
            case 11:
                vol = D_80083596 + chan->unkA;
                if ((chan->unkA > 0 && vol > chan->unk10) || (chan->unkA < 0 && vol < chan->unk10))
                {
                    vol = chan->unk10;
                }
                D_80083596 = vol;
                SsSetSerialVol(0, vol, vol);
                if (vol == chan->unk10)
                {
                    chan = func_8004C040(chan);
                    break;
                }
                chan = chan->next;
                break;
            case 1:
                chan = chan->next;
                break;
        }
        if (chan != 0)
        {
            goto loop;
        }
    }
end:
    if (D_800835BC != -1 && func_800471D8() != 0 && D_800835B0 != 0)
    {
        ((void (*)(s32, s32))D_800835B0)(D_800835B4, D_800835B8);
        D_800835B0 = 0;
    }
    if (D_800835E0 != 0)
    {
        cb = (void (*)(s32, s32, s32))D_800835E0;
        if (D_80083D08 == -1 && func_80052E04() == 0)
        {
            D_800835E0 = 0;
            cb(D_80083D08, -1, D_80083C84);
        }
        else if (D_80083D08 != -1)
        {
            if (func_80052E04() != 0)
            {
                pos = func_80052E1C();
                if (pos >= D_80083D08)
                {
                    D_800835E0 = 0;
                    cb(D_80083D08, pos, D_80083C84);
                }
            }
            else
            {
                D_800835E0 = 0;
                cb(D_80083D08, -1, D_80083C84);
            }
        }
    }
}
void func_80048864(void)
{
    D_800835CC = 0;
    D_800835C8 = 0;
    D_800835CA = 0;
    func_800709B4();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    SpuClearReverbWorkArea(D_800835C8);
    func_80047984();
    func_80052C24();
    SsEnd();
    SsQuit();
}
s16 func_800488D0(s32 i)
{
    return D_80083B00[i];
}
void func_800488E8(s32 channel, s16 volume)
{
    s16 vol;
    s16 l;
    s16 r;
    s32 i;
    s16 j;
    s16 count;
    Tone *tones;

    D_80083B00[channel] = volume;
    if (volume >= 0x80)
    {
        D_80083B00[channel] = 0x7F;
    }
    if (D_80083598 != 0 && channel == D_80083598[D_800835A0].unk12)
    {
        func_800498B0();
    }
    if (channel == 2)
    {
        vol = D_800835DC * 60 / 100;
        if (vol >= 0x80)
        {
            vol = 0x7F;
        }
        func_8004BAB4(vol, D_800835DE, &l, &r, channel);
        SsSetSerialVol(0, l, r);
    }
    for (i = 0; i < 16; i++)
    {
        if (D_801BC390[i] != 0)
        {
            count = D_801BC390[i]->count;
            tones = D_801BC390[i]->tones;
            for (j = 0; j < count; j++)
            {
                if (((tones[j].flags & 0x1F) == 1 || (tones[j].flags & 0x1F) == 3) && tones[j].unk10 != -1)
                {
                    func_80049DB4(D_801BC390[i], j, tones[j].vol, 0, 2);
                }
            }
        }
    }
}
s16 func_80048AE4(VabWork *vab, s16 id, s16 vol, s16 pan)
{
    Tone *tones = vab->tones;
    s16 ret = id;
    s16 i;
    s16 l;
    s16 r;

    if (id == -1)
    {
        return -1;
    }
    if (vab->count - 1 < id)
    {
        SOUND_ERROR(D_80035418, D_8003544C, 0x548);
        return -1;
    }
    if (D_801BC390[vab->vabId] == 0 || D_801BC390[tones[id].slot] == 0)
    {
        return -1;
    }
    if ((tones[id].flags & 0x1F) == 11)
    {
        for (i = 0; i < tones[id].unk5; i++)
        {
            if (tones[i + id + 1].unk10 == -1)
            {
                return func_80048AE4(vab, id + (s16)(i + 1), vol, pan);
            }
        }
        return -1;
    }
    if (vol != -2)
    {
        if (vol == -1)
        {
            tones[id].vol = tones[id].defVol;
        }
        else
        {
            tones[id].vol = vol;
        }
    }
    if (pan != -2)
    {
        if (pan == -1)
        {
            tones[id].pan = tones[id].defPan;
        }
        else
        {
            tones[id].pan = pan;
        }
    }
    if (D_800835D4 != 0)
    {
        func_8004B3AC();
    }
    switch (tones[id].flags & 0x1F)
    {
        case 0:
            func_8004BAB4(tones[id].vol, tones[id].pan, &l, &r, tones[id].unk12);
            if (l != 0 || r != 0)
            {
                EnterCriticalSection();
                SsVoKeyOn((tones[id].slot << 8) | tones[id].unk5, (tones[id].unk7 << 8) | tones[id].unk8, l, r);
                ExitCriticalSection();
            }
            break;
        case 1:
            D_800835AC = 0;
            if (tones[id].unk10 != -1)
            {
                return -1;
            }
            func_8004BAB4(tones[id].vol, tones[id].pan, &l, &r, tones[id].unk12);
            EnterCriticalSection();
            tones[id].voices =
                SsVoKeyOn((tones[id].slot << 8) | tones[id].unk5, (tones[id].unk7 << 8) | tones[id].unk8, 1, 1);
            ExitCriticalSection();
            tones[id].unk10 = 0;
            tones[id].unk11 = tones[id].unk7;
            for (i = 0; i < 24; i++)
            {
                if ((tones[id].voices >> i) & 1)
                {
                    tones[id].unk10++;
                }
            }
            if (tones[id].unk10 == 0)
            {
                tones[id].unk10 = -1;
            }
            func_8004B6CC(&tones[id], l, r);
            break;
        case 2:
            func_8004BAB4(tones[id].vol, tones[id].pan, &l, &r, tones[id].unk12);
            if (l != 0 || r != 0)
            {
                if (tones[id].unk4 == -1)
                {
                    SsSeqSetVol(tones[id].unk3, l, r);
                    SsSeqPlay(tones[id].unk3, 1, tones[id].unk5);
                }
                else
                {
                    SsSepSetVol(tones[id].unk3, tones[id].unk4, l, r);
                    SsSepPlay(tones[id].unk3, tones[id].unk4, 1, tones[id].unk5);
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
/* Offset of a bank of 15 tracks in the sequence data (seq->unk88[bank]). */
#define SEQ_BANK_OFFSET(seq, bank) (*(s32 *)((u8 *)(seq) + ((bank) << 2) + 0x88))

/* Starts a sequence track if the sound system is up; sets the serial (CD) volume from vol/pan. */
s32 func_80048FD0(SeqEntry *seq, s16 track, s16 vol, s16 pan, s16 next, s32 arg5)
{
    s32 data;
    s16 bank;
    s32 v;
    s16 index;
    s16 l;
    s16 r;

    bank = track / 15;
    if (bank != 0)
    {
        data = seq->unk84 + SEQ_BANK_OFFSET(seq, bank);
    }
    else
    {
        data = seq->unk84;
    }
    if (D_800835D8 != 0 && func_800512F8(data, track, arg5) != 0)
    {
        D_800835DC = vol;
        D_800835DE = pan;
        v = vol * 60 / 100;
        if (v >= 0x80)
        {
            v = 0x7F;
        }
        func_8004BAB4(v, pan, &l, &r, 2);
        if (l != 0 || r != 0)
        {
            SsSetSerialVol(0, l, r);
            func_80052BB4();
            bank = track / 15;
            index = track - bank * 15;
            if (bank != 0)
            {
                func_80052C80(seq->unk84 + SEQ_BANK_OFFSET(seq, bank), index, D_800835E4, arg5);
            }
            else
            {
                func_80052C80(seq->unk84, index, D_800835E4, arg5);
            }
            D_800835E4 = next;
            if (D_800835D4 != 0)
            {
                func_8004B3AC();
            }
        }
        return 1;
    }
    return 0;
}
s32 func_800491FC(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f)
{
    if (func_80048FD0((struct SeqEntry *)id, a, b, c, d, e) != 0)
    {
        D_800835E0 = f;
        D_80083D08 = -1;
        return 1;
    }
    return 0;
}
s32 func_80049268(s32 id, s16 track, s16 vol, s16 pan, s16 next, s32 arg5)
{
    struct SeqEntry *seq = func_8004B68C(id);
    s32 ret;

    if (seq != NULL)
    {
        ret = func_80048FD0(seq, track, vol, pan, next, arg5);
    }
    else
    {
        ret = 0;
    }
    return ret;
}
s32 func_80049300(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f)
{
    if (func_80049268(id, a, b, c, d, e) != 0)
    {
        D_800835E0 = f;
        D_80083D08 = -1;
        return 1;
    }
    return 0;
}
s16 func_8004936C(s32 id, s32 a, s32 b, s32 c)
{
    VabWork *vab = func_8004B4C0(id);
    s32 ret;

    if (vab != 0)
    {
        ret = func_80048AE4(vab, a, b, c);
    }
    else
    {
        ret = -1;
    }
    return ret;
}
void func_800493E0(s32 vab, s32 arg1, s32 arg2, s32 arg3)
{
    s16 id = arg1;
    s16 vol = arg2;
    s16 pan = arg3;
    Tone *tones;

    if (D_80083598 != 0)
    {
        func_800497D8();
    }
    tones = ((VabWork *)vab)->tones;
    if (vol != -2)
    {
        if (vol == -1)
        {
            tones[id].vol = tones[id].defVol;
        }
        else
        {
            tones[id].vol = vol;
        }
    }
    if (pan != -2)
    {
        if (pan == -1)
        {
            tones[id].pan = tones[id].defPan;
        }
        else
        {
            tones[id].pan = pan;
        }
    }
    func_80050950();
    func_80050940(tones[id].vol, tones[id].pan);
    D_80083598 = tones;
    D_8008359C = (VabWork *)vab;
    D_800835A0 = id;
    D_800835A4 = 0;
    D_800835A8 = 0;
    if (func_80048AE4((VabWork *)vab, id, tones[id].vol, tones[id].pan) == -1)
    {
        D_800835A4 = 1;
    }
}
void func_80049578(s32 id, s32 a, s32 b, s32 c)
{
    VabWork *vab = func_8004B4C0(id);

    if (vab != 0)
    {
        func_800493E0((s32)vab, (s16)a, (s16)b, (s16)c);
    }
}
void func_800495DC(s32 pause)
{
    s32 idx;
    s32 i;

    if (D_80083598 == 0)
    {
        return;
    }
    if (D_80083598[D_800835A0].unk4 == -1 || D_800835A4 == pause)
    {
        return;
    }
    if (pause != 0)
    {
        D_800835A8 = 0;
        idx = func_8004B60C(D_80083598[D_800835A0].unk3);
        for (i = 0; i < D_801BBC48[idx]->unk6; i++)
        {
            if (SsIsEos(D_80083598[D_800835A0].unk3, i))
            {
                D_800835A4 = 1;
                D_801BC180[D_800835A8] = i;
                D_800835A8++;
                SsSepPause(D_80083598[D_800835A0].unk3, i);
            }
        }
        return;
    }
    D_800835A4 = 0;
    if (D_800835A8 != 0)
    {
        EnterCriticalSection();
        for (i = 0; i < D_800835A8; i++)
        {
            SsSepReplay(D_80083598[D_800835A0].unk3, D_801BC180[i]);
        }
        D_800835A8 = 0;
        ExitCriticalSection();
        return;
    }
    if (func_80048AE4(D_8008359C, D_800835A0, D_80083598[D_800835A0].vol, D_80083598[D_800835A0].pan) == -1)
    {
        D_800835A4 = 1;
    }
}
void func_800497D8(void)
{
    s32 idx;
    s32 i;

    if (D_80083598 != 0 && D_80083598[D_800835A0].unk4 != -1)
    {
        idx = func_8004B60C(D_80083598[D_800835A0].unk3);
        for (i = 0; i < D_801BBC48[idx]->unk6; i++)
        {
            SsSepStop(D_80083598[D_800835A0].unk3, i);
        }
        D_80083598 = 0;
    }
}
void func_800498B0(void)
{
    s16 l;
    s16 r;
    s32 idx;
    s32 i;

    if (D_80083598 != 0)
    {
        func_80050940(D_80083598[D_800835A0].vol, D_80083598[D_800835A0].pan);
        func_8004BAB4(D_80083598[D_800835A0].vol, D_80083598[D_800835A0].pan, &l, &r, D_80083598[D_800835A0].unk12);
        idx = func_8004B60C(D_80083598[D_800835A0].unk3);
        if (idx != -1)
        {
            for (i = 0; i < D_801BBC48[idx]->unk6; i++)
            {
                SsSepSetVol(D_80083598[D_800835A0].unk3, i, l, r);
            }
        }
        if (l == 0 && r == 0)
        {
            func_800495DC(1);
        }
        else
        {
            func_800495DC(0);
        }
    }
}
void func_80049A14(VabWork *vab, s16 id, s16 vol, s16 time, s16 mode)
{
    Tone *tones;
    SndChan *chan;
    s16 diff;
    s16 div;
    s16 stop;

    if (id == -1 || vab == 0)
    {
        return;
    }
    tones = vab->tones;
    if (vol == -1)
    {
        vol = tones[id].defVol;
    }
    stop = vol == -3;
    if (stop)
    {
        vol = 0;
    }
    if (D_80083598 == 0)
    {
        tones[id].vol = vol;
        return;
    }
    if (time == 0)
    {
        chan = func_8004BF14(10, (s32)vab, id);
        if (chan != 0)
        {
            func_8004C040(chan);
        }
        tones[id].vol = vol;
        func_800498B0();
        if (stop)
        {
            func_800497D8();
        }
        return;
    }
    diff = vol - tones[id].vol;
    if (diff == 0)
    {
        return;
    }
    chan = func_8004BF14(10, (s32)vab, id);
    if (mode == 3)
    {
        if (chan == 0)
        {
            goto alloc;
        }
        div = vol - chan->unk10;
        if (div == 0)
        {
            tones[id].vol = vol;
            func_800498B0();
            if (stop)
            {
                func_800497D8();
            }
            func_8004C040(chan);
            return;
        }
        time = abs(diff * time / div);
        if (time <= 0)
        {
            time = 1;
        }
    }
    if (chan == 0)
    {
alloc:
        chan = func_8004BDB8(10, (s32)vab, id);
    }
    if (time > abs(diff))
    {
        chan->unk8 = abs(time / diff);
        chan->unkE = 1;
        chan->unkC = chan->unk8;
        if (vol < tones[id].vol)
        {
            chan->unkA = -1;
        }
        else
        {
            chan->unkA = 1;
        }
    }
    else
    {
        chan->unkA = diff / time;
        chan->unkE = 0;
    }
    chan->unk10 = vol;
    if (stop)
    {
        chan->unk14 = 1;
    }
    else
    {
        chan->unk14 = 0;
    }
}
void func_80049DB4(VabWork *vab, s16 id, s16 vol, s16 time, s16 mode)
{
    Tone *tones;
    SndChan *chan = 0;
    s16 diff;
    s16 div;
    s16 stop;
    s16 i;
    s16 l;
    s16 r;
    s32 newVol;
    s32 oldVol;

    if (id == -1)
    {
        return;
    }
    if (vab->count - 1 < id)
    {
        SOUND_ERROR(D_8003545C, D_8003548C, 0x764);
        return;
    }
    tones = vab->tones;
    if (vol == -1)
    {
        vol = tones[id].defVol;
    }
    stop = vol == -3;
    if (stop)
    {
        vol = 0;
    }
    if ((tones[id].flags & 0x1F) == 11)
    {
        for (i = 0; i < tones[id].unk5; i++)
        {
            if (tones[i + id + 1].unk10 == -1)
            {
                func_80049DB4(vab, id + (s16)(i + 1), vol, 0, 2);
            }
        }
        return;
    }
    switch (tones[id].flags & 0x1F)
    {
        case 0:
            tones[id].vol = vol;
            break;
        case 1:
            D_800835AC = 0;
            if (tones[id].unk10 == -1)
            {
                tones[id].vol = vol;
                break;
            }
            if (time == 0)
            {
                chan = func_8004BF14(4, (s32)vab, id);
                if (chan != 0)
                {
                    func_8004C040(chan);
                }
                tones[id].vol = vol;
                func_8004BAB4(vol & 0xFF, tones[id].pan, &l, &r, tones[id].unk12);
                func_8004B6CC(&tones[id], l, r);
                if (stop)
                {
                    func_8004B22C(vab, id);
                }
                break;
            }
            diff = vol - tones[id].vol;
            if (diff == 0)
            {
                break;
            }
            chan = func_8004BF14(4, (s32)vab, id);
            if (mode == 3)
            {
                if (chan == 0)
                {
                    goto alloc;
                }
                div = vol - chan->unk10;
                if (div == 0)
                {
                    tones[id].vol = vol;
                    func_8004BAB4(vol & 0xFF, tones[id].pan, &l, &r, tones[id].unk12);
                    func_8004B6CC(&tones[id], l, r);
                    func_8004C040(chan);
                    if (stop)
                    {
                        func_8004B22C(vab, id);
                    }
                    break;
                }
                time = abs(diff * time / div);
                if (time <= 0)
                {
                    time = 1;
                }
            }
            if (chan == 0)
            {
alloc:
                chan = func_8004BDB8(4, (s32)vab, id);
            }
            if (time > abs(diff))
            {
                chan->unk8 = abs(time / diff);
                chan->unkE = 1;
                chan->unkC = chan->unk8;
                if (vol < tones[id].vol)
                {
                    chan->unkA = -1;
                }
                else
                {
                    chan->unkA = 1;
                }
            }
            else
            {
                chan->unkA = diff / time;
                chan->unkE = 0;
            }
            chan->unk10 = vol;
            if (stop)
            {
                chan->unk14 = 1;
            }
            else
            {
                chan->unk14 = 0;
            }
            break;
        case 2:
            newVol = vol * D_80083B00[tones[id].unk12] / 127;
            oldVol = tones[id].vol * D_80083B00[tones[id].unk12] / 127;
            if (newVol != oldVol)
            {
                if (tones[id].unk4 == -1)
                {
                    SsSeqSetCrescendo(tones[id].unk3, newVol - oldVol, time);
                }
                else
                {
                    SsSepSetCrescendo(tones[id].unk3, tones[id].unk4, newVol - oldVol, time);
                }
                tones[id].vol = vol;
                if (stop)
                {
                    chan = func_8004BDB8(9, (s32)vab, id);
                    chan->unkE = 1;
                    chan->unkC = time;
                }
            }
            break;
    }
}
void func_8004A3B8(s32 id, s16 a, s16 b, s16 c, s16 d)
{
    VabWork *vab = func_8004B4C0(id);

    if (vab != 0)
    {
        func_80049DB4(vab, a, b, c, d);
    }
}
s16 func_8004A434(VabWork *vab, s16 id, s16 which)
{
    char text[64];

    if (id == -1)
    {
        return -1;
    }
    if (vab->count - 1 < id)
    {
        sprintf(text, (char *)D_80035498, id);
        SOUND_ERROR(text, D_800354B4, 0x83F);
        return 0;
    }
    if ((vab->tones[id].flags & 0x1F) == 0xB)
    {
        id++;
        which = -1;
    }
    switch (which)
    {
        case -1:
            return vab->tones[id].defVol;
        case -2:
            return vab->tones[id].vol;
    }
    return 0;
}
s16 func_8004A540(s32 id, s16 a, s16 b)
{
    VabWork *vab = func_8004B4C0(id);
    s32 ret;

    if (vab != 0)
    {
        ret = func_8004A434(vab, a, b);
    }
    else
    {
        ret = 0;
    }
    return ret;
}
void func_8004A5A0(s32 paused)
{
    s16 saved[3];
    s32 i;
    s32 j;
    s32 count;
    Tone *tones;

    if (paused == D_800835AC)
    {
        return;
    }
    if (paused != 0)
    {
        for (i = 0; i < 3; i++)
        {
            saved[i] = D_80083B00[i];
            D_80083B00[i] = 0;
        }
    }
    for (i = 0; i < 16; i++)
    {
        if (D_801BC390[i] != 0)
        {
            count = D_801BC390[i]->count;
            tones = D_801BC390[i]->tones;
            for (j = 0; j < count; j++)
            {
                if (((tones[j].flags & 0x1F) == 1 || (tones[j].flags & 0x1F) == 3) && tones[j].unk10 != -1)
                {
                    func_80049DB4(D_801BC390[i], j, tones[j].vol, 0, 2);
                }
            }
        }
    }
    if (paused != 0)
    {
        for (i = 0; i < 3; i++)
        {
            D_80083B00[i] = saved[i];
        }
    }
    D_800835AC = paused;
}
void func_8004A710(VabWork *vab, s16 id, s16 pan, s16 dir, s16 time)
{
    Tone *tones;
    SndChan *chan;
    s16 diff;
    s16 i;
    s16 voice;
    s16 l;
    s16 r;
    s16 vl;
    s16 vr;

    if (id == -1)
    {
        return;
    }
    if (vab->count - 1 < id)
    {
        SOUND_ERROR(D_800354C0, D_800354F0, 0x8A3);
        return;
    }
    tones = vab->tones;
    if (pan == -1)
    {
        pan = tones[id].defPan;
    }
    if ((tones[id].flags & 0x1F) == 11)
    {
        for (i = 0; i < tones[id].unk5; i++)
        {
            if (tones[i + id + 1].unk10 == -1)
            {
                func_8004A710(vab, id + (s16)(i + 1), pan, 1, 0);
            }
        }
        return;
    }
    switch (tones[id].flags & 0x1F)
    {
        case 0:
            tones[id].pan = pan;
            break;
        case 1:
            if (tones[id].unk10 == -1)
            {
                tones[id].pan = pan;
                break;
            }
            if (time == 0)
            {
                tones[id].pan = pan;
                func_8004BAB4(tones[id].vol, pan, &l, &r, tones[id].unk12);
                for (i = 0; i < tones[id].unk10; i++)
                {
                    voice = func_8004BA64(tones[id].voices, i);
                    func_8004B7C8(D_801BC390[tones[id].slot], tones[id].unk5, i, l, r, &vl, &vr);
                    SsUtSetDetVVol(voice, vl, vr);
                }
                break;
            }
            diff = func_8004BD48(dir, tones[id].pan, pan);
            if (diff == 0)
            {
                break;
            }
            chan = func_8004BDB8(3, (s32)vab, id);
            if (time > abs(diff))
            {
                chan->unkA = dir;
                chan->unk8 = abs(time / diff);
                chan->unkE = 1;
                chan->unkC = chan->unk8;
            }
            else
            {
                chan->unkA = diff / time;
                chan->unkE = 0;
            }
            chan->unk10 = pan;
            chan->unk12 = -diff;
            break;
        case 2:
            if (pan == tones[id].pan)
            {
                break;
            }
            diff = func_8004BD48(dir, tones[id].pan, pan);
            chan = func_8004BDB8(2, (s32)vab, id);
            if (time > abs(diff))
            {
                chan->unkA = dir;
                chan->unk8 = abs(time / diff);
                chan->unkE = 1;
                chan->unkC = chan->unk8;
            }
            else
            {
                chan->unkA = diff / time;
                chan->unkE = 0;
            }
            chan->unk10 = pan;
            chan->unk12 = -diff;
            break;
    }
}
void func_8004AB70(s32 id, s16 a, s16 b, s16 c, s16 d)
{
    VabWork *vab = func_8004B4C0(id);

    if (vab != 0)
    {
        func_8004A710(vab, a, b, c, d);
    }
}
void func_8004ABEC(VabWork *vab, s16 id, s16 note, s16 time, s16 mode)
{
    Tone *tones;
    SndChan *chan;
    s32 i;
    s32 target;
    s32 diff;
    s32 div;
    char text[32]; /* unused */

    if (id == -1)
    {
        return;
    }
    if (vab->count - 1 < id)
    {
        SOUND_ERROR(D_800354FC, D_8003552C, 0x950);
        return;
    }
    tones = vab->tones;
    if ((tones[id].flags & 0x1F) == 11)
    {
        for (i = 0; i < tones[id].unk5; i++)
        {
            if (tones[i + id + 1].unk10 == -1)
            {
                func_8004ABEC(vab, id + (s16)(i + 1), note, 0, 2);
            }
        }
        return;
    }
    if (note == -1)
    {
        note = tones[id].unk3;
    }
    if (note >= 0x80)
    {
        note = 0x7F;
    }
    switch (tones[id].flags & 0x1F)
    {
        case 0:
            tones[id].unk7 = note;
            break;
        case 1:
            if (tones[id].unk10 == -1)
            {
                tones[id].unk7 = note;
                break;
            }
            chan = func_8004BF14(0, (s32)vab, id);
            if (time == 0)
            {
                if (chan != 0)
                {
                    func_8004C040(chan);
                }
                tones[id].unk7 = note;
                for (i = 0; i < tones[id].unk10; i++)
                {
                    SsUtChangePitch(func_8004BA64(tones[id].voices, i), tones[id].slot, tones[id].unk5, tones[id].unk11,
                                    0, tones[id].unk7, tones[id].unk8);
                }
                break;
            }
            target = note * 127;
            diff = target - (tones[id].unk7 * 127 + tones[id].unk8);
            if (diff == 0)
            {
                if (chan != 0)
                {
                    func_8004C040(chan);
                }
                break;
            }
            if (mode == 3)
            {
                if (chan == 0)
                {
                    goto alloc;
                }
                div = target - ((chan->unk10 >> 8) * 127 + (chan->unk10 & 0xFF));
                if (div == 0)
                {
                    time = 1;
                }
                else
                {
                    time = abs(diff * time / div);
                    if (time <= 0)
                    {
                        time = 1;
                    }
                }
            }
            if (chan == 0)
            {
alloc:
                chan = func_8004BDB8(0, (s32)vab, id);
            }
            if (time > abs(diff))
            {
                chan->unk8 = abs(time / diff);
                chan->unkE = 1;
                chan->unkC = chan->unk8;
                if (note < tones[id].unk7)
                {
                    chan->unkA = -1;
                }
                else
                {
                    chan->unkA = 1;
                }
            }
            else
            {
                chan->unkA = diff / time;
                chan->unkE = 0;
            }
            chan->unk10 = tones[id].unk8 | (note << 8);
            break;
        case 2:
            break;
    }
}
void func_8004B054(s32 id, s16 a, s16 b, s16 c, s16 d)
{
    VabWork *vab = func_8004B4C0(id);

    if (vab != 0)
    {
        func_8004ABEC(vab, a, b, c, d);
    }
}
s16 func_8004B0D0(VabWork *vab, s16 id, s16 which)
{
    if (id == -1)
    {
        return -1;
    }
    if (vab->count - 1 < id)
    {
        SOUND_ERROR(D_8003553C, D_8003556C, 0x9CC);
        return 0;
    }
    if ((vab->tones[id].flags & 0x1F) == 0xB)
    {
        id++;
        which = -1;
    }
    switch (which)
    {
        case -1:
            return vab->tones[id].unk3;
        case -2:
            return vab->tones[id].unk7;
    }
    return 0;
}
s16 func_8004B1CC(s32 id, s16 a, s16 b)
{
    VabWork *vab = func_8004B4C0(id);
    s32 ret;

    if (vab != 0)
    {
        ret = func_8004B0D0(vab, a, b);
    }
    else
    {
        ret = 0;
    }
    return ret;
}
void func_8004B22C(VabWork *vab, s16 id)
{
    Tone *tone;

    if (id == -1)
    {
        return;
    }
    if (vab->count - 1 < id)
    {
        SOUND_ERROR(D_8003557C, D_800355A8, 0xA36);
        return;
    }
    tone = (Tone *)(id * sizeof(Tone) + (u32)vab->tones);
    switch (tone->flags & 0x1F)
    {
        case 1:
            if (tone->unk10 != -1)
            {
                SsVoKeyOff((tone->slot << 8) | tone->unk5, (tone->unk11 << 8) | tone->unk8);
                tone->unk10 = -1;
                func_8004C09C(vab, id);
            }
            break;
        case 2:
            if (tone->unk4 == -1)
            {
                SsSeqStop(tone->unk3);
            }
            else
            {
                SsSepStop(tone->unk3, tone->unk4);
            }
            break;
        case 0:
            break;
    }
}
void func_8004B370(s32 id, s32 a)
{
    VabWork *vab = func_8004B4C0(id);

    if (vab != 0)
    {
        func_8004B22C(vab, a);
    }
}
void func_8004B3AC(void)
{
    D_800835CC = 1;
    D_800835D4 = 0;
    SsUtSetReverbDepth(D_800835CA, D_800835CA);
}
void func_8004B3DC(void)
{
    D_800835CC = 0;
    D_800835D4 = 0;
    SsUtSetReverbDepth(0, 0);
}
void func_8004B408(s16 type, s16 depth)
{
    if (type != -1)
    {
        if (type != D_800835C8)
        {
            func_800709B4();
            SsUtSetReverbDepth(0, 0);
            SsUtSetReverbType(type);
            SpuClearReverbWorkArea(type);
            D_800835D4 = 1;
            SsUtReverbOn();
            D_800835C8 = type;
        }
        D_800835CA = depth;
        if (D_800835D4 == 0)
        {
            func_8004B3AC();
        }
    }
    else
    {
        func_8004B3DC();
    }
}
VabWork *func_8004B4C0(s32 id)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        if (D_801BC390[i] != 0 && D_801BC390[i]->unk0 == id)
        {
            return D_801BC390[i];
        }
    }
    return 0;
}
VabWork *func_8004B508(s32 id)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        if (D_801BC390[i] != 0 && D_801BC390[i]->vabId == id)
        {
            return D_801BC390[i];
        }
    }
    return 0;
}
s32 func_8004B550(void)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        if (D_801BC390[i] == 0)
        {
            return i;
        }
    }
    return -1;
}
SfxEntry *func_8004B588(s32 id)
{
    SfxEntry **p = D_801BBC48;

    while (*p != 0)
    {
        if ((*p)->unk0 == id)
        {
            return *p;
        }
        p++;
    }
    return 0;
}
s32 func_8004B5D4(void)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801BBC48[i] == 0)
        {
            return i;
        }
    }
    return -1;
}
s32 func_8004B60C(s16 id)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801BBC48[i]->unkC == id)
        {
            return i;
        }
    }
    return -1;
}
s32 func_8004B654(void)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801BBC18[i] == 0)
        {
            return i;
        }
    }
    return -1;
}
SeqEntry *func_8004B68C(s32 id)
{
    s32 i;

    for (i = 0; i < 6; i++)
    {
        if (D_801BBC18[i]->unk0 == id)
        {
            return D_801BBC18[i];
        }
    }
    return 0;
}
void func_8004B6CC(Tone *tone, s16 a, s16 b)
{
    s16 i;
    s16 voice;
    s16 l;
    s16 r;

    for (i = 0; i < tone->unk10; i++)
    {
        voice = func_8004BA64(tone->voices, i);
        func_8004B7C8(D_801BC390[tone->slot], tone->unk5, tone->unk6 + i, a, b, &l, &r);
        SsUtSetDetVVol(voice, l, r);
    }
}
/* Left/right volume of a VAB tone from the VAB, program and tone volume and pan settings. */
void func_8004B7C8(VabWork *vab, s16 prog, s16 tone, s16 vol, s16 pan, s16 *lp, s16 *rp)
{
    VabProg *progs;
    VabVag *vags;
    s16 v;
    u32 r;
    u32 mix;
    u32 l;

    if (pan < vol)
    {
        v = vol;
        if (vol == 0)
        {
            vol = 1;
        }
        pan = (pan << 6) / vol;
    }
    else
    {
        v = pan;
        if (pan == 0)
        {
            pan = 1;
        }
        pan = 127 - vol * 63 / pan;
    }
    progs = vab->progs;
    vags = (VabVag *)((u8 *)progs + (progs[prog].vags * 0x200 + 0x800));
    mix = vab->mvol * 43;
    mix = mix * progs[prog].mvol / 127;
    mix = mix * vags[tone].vol / 127;
    mix = mix * v / 127;
    if (vab->pan <= 64)
    {
        l = mix;
        r = l * vab->pan / 64;
    }
    else
    {
        l = mix * (127 - vab->pan) / 64;
        r = mix;
    }
    if (progs[prog].mpan <= 64)
    {
        r = r * progs[prog].mpan / 64;
    }
    else
    {
        l = l * (127 - progs[prog].mpan) / 64;
    }
    if (vags[tone].pan <= 64)
    {
        r = r * vags[tone].pan / 64;
    }
    else
    {
        l = l * (127 - vags[tone].pan) / 64;
    }
    if (pan <= 64)
    {
        r = r * pan / 64;
    }
    else
    {
        l = l * (127 - pan) / 64;
    }
    *lp = l;
    *rp = r;
}
s16 func_8004BA64(s32 mask, s16 n)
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
void func_8004BAB4(s16 vol, s16 angle, s16 *l, s16 *r, s16 channel)
{
    s16 v = vol * D_80083B00[channel] / 127;
    s16 a;
    s32 back;
    s16 pan;

    if (v == 0)
    {
        *r = 0;
        *l = 0;
        return;
    }
    a = angle;
    back = 0;
    if (angle > 90 && angle < 270)
    {
        back = 90 - abs(angle - 180);
        a = 180 - angle;
        if (a < 0)
        {
            a += 360;
        }
    }
    if (a > 90)
    {
        a -= 360;
    }
    pan = (a + 91) * 127 / 180;
    if (D_80083594 == 0)
    {
        if (back != 0)
        {
            *l = *r = v * 95 / 100;
        }
        else
        {
            *l = *r = v;
        }
    }
    else
    {
        if (pan == 64)
        {
            *l = v;
            *r = v;
        }
        else if (pan < 64)
        {
            *l = v;
            *r = v * pan / 64;
        }
        else
        {
            *l = v * (127 - pan) / 64;
            *r = v;
        }
        if (back != 0)
        {
            *l = *l - *l / 4 * back / 90;
            *r = *r - *r / 4 * back / 90;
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
/* Signed angle difference from a to b (degrees); flags bit 15 picks the direction. */
s16 func_8004BD48(s16 flags, s16 a, s16 b)
{
    s32 diff;
    s16 ret;

    if (flags < 0)
    {
        if (b > a)
        {
            diff = a + 360;
            diff = b - diff;
        }
        else
        {
            diff = b - a;
        }
        return diff;
    }
    if (b < a)
    {
        b += 360;
        ret = b - a;
    }
    else
    {
        ret = b - a;
    }
    return ret;
}
SndChan *func_8004BDB8(s16 a, s32 b, s16 c)
{
    SndChan *p;

    if (D_800835C4 == 0)
    {
        D_800835C4 = D_801BD388;
        D_801BD388[0].next = 0;
        D_801BD388[0].unk0 = a;
        D_801BD388[0].unk2 = c;
        D_801BD388[0].unk4 = b;
        return D_801BD388;
    }
    p = D_800835C4;
    if (p->unk2 == c && p->unk0 == a && p->unk4 == b)
    {
        return p;
    }
    while (p->next != 0)
    {
        p = p->next;
        if (p != 0 && p->unk2 == c && p->unk0 == a && p->unk4 == b)
        {
            return p;
        }
    }
    p->next = func_8004BFD8();
    if (p->next != 0)
    {
        p->next->next = 0;
        p->next->unk0 = a;
        p->next->unk2 = c;
        p->next->unk4 = b;
    }
    return p->next;
}
SndChan *func_8004BF14(s16 a, s32 b, s16 c)
{
    SndChan *p;

    if (D_800835C4 == 0)
    {
        return 0;
    }
    p = D_800835C4;
    if (p->unk2 == c && p->unk0 == a && p->unk4 == b)
    {
        return p;
    }
    while (p->next != 0)
    {
        p = p->next;
        if (p != 0 && p->unk2 == c && p->unk0 == a && p->unk4 == b)
        {
            return p;
        }
    }
    return 0;
}
SndChan *func_8004BFD8(void)
{
    s16 i;

    for (i = 0; i < 8; i++)
    {
        if (D_801BD388[i].unk2 == -1)
        {
            return &D_801BD388[i];
        }
    }
    return 0;
}
SndChan *func_8004C040(SndChan *chan)
{
    SndChan *p;
    SndChan *next;

    if (D_800835C4 == chan)
    {
        chan->unk2 = -1;
        return D_800835C4 = chan->next;
    }
    p = D_800835C4;
    while ((next = p->next) != chan)
    {
        p = next;
    }
    p->next = chan->next;
    chan->unk2 = -1;
    return p->next;
}
