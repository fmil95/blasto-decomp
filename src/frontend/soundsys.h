#ifndef SOUNDSYS_H
#define SOUNDSYS_H

/*
 * soundsys.c: sound banks (VAB), sequences and sound channel playback.
 */

#include "frontend.h"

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

/* ---- .rodata: error messages, with the name of the reporting function ---- */
extern const char D_80035418[];
extern const char D_8003544C[];
extern const char D_8003545C[];
extern const char D_8003548C[];
extern const char D_80035498[];
extern const char D_800354B4[];
extern const char D_800354C0[];
extern const char D_800354F0[];
extern const char D_800354FC[];
extern const char D_8003552C[];
extern const char D_8003553C[];
extern const char D_8003556C[];
extern const char D_8003557C[];
extern const char D_800355A8[];

/* ---- .sdata ------------------------------------------------------------- */
extern s16 D_80083594;
extern s16 D_80083596;
extern Tone *D_80083598;
extern struct VabWork *D_8008359C;
extern s16 D_800835A0;
extern s16 D_800835A2;
extern s32 D_800835A4;
extern s32 D_800835A8;
extern s16 D_800835AE;
extern s32 D_800835B0;
extern s32 D_800835B4;
extern s32 D_800835B8;
extern s32 D_800835BC;
extern void *D_800835C0;
extern SndChan *D_800835C4;
extern s16 D_800835C8;
extern s16 D_800835CA;
extern s16 D_800835CC;
extern s16 D_800835CE;
extern s32 D_800835D0;
extern s16 D_800835D4;
extern s16 D_800835D6;
extern s32 D_800835D8;
extern s16 D_800835DC;
extern s16 D_800835DE;
extern s32 D_800835E0;
extern s32 D_800835E4;
/* D_800835AC (an s16 here) is not declared: movie.c uses it as a u8. */

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083C84;
extern s32 D_80083D08;

/* ---- defined by the data blobs ------------------------------------------ */
extern u32 D_80079C34[]; /* SPU address of each VAB slot */
extern s16 D_80083B00[];
extern SeqEntry *D_801BBC18[];
extern SfxEntry *D_801BBC48[];
extern u8 D_801BC180[]; /* paused SEP numbers */
extern VabWork *D_801BC390[];
extern char D_801BC6C8[];     /* SEQ/SEP attribute table */
extern SndChan D_801BD388[8]; /* pool of channels */

/* ---- libsnd (declared here with the types the front end uses; libsnd.h
 * has char parameters where the code passes words) ------------------------ */
void SsInit(void);
void SsStart(void);
void SsEnd(void);
void SsQuit(void);
void SsSetTableSize(char *table, s16 seqs, s16 seps);
void SsSetTickMode(s32 mode);
void SsSetMVol(s16 l, s16 r);
void SsSetStereo(void);
void SsSetMono(void);
void SsSetSerialAttr(s32 a, s32 b, s32 c);
void SsSetSerialVol(s32 a, s32 b, s32 c);
s16 SsVabOpenHeadSticky(VabWork *vab, s16 vabId, u32 addr);
s16 SsVabTransBody(s32 body, s16 vabId);
s16 SsVabTransBodyPartly(s32 a, s32 b, s16 vab);
s16 SsVabTransCompleted(s32 a);
void SsVabClose(s16 vabId);
s16 SsSeqOpen(u32 *data, s16 vabId);
void SsSeqClose(s16 seq);
void SsSeqPlay(s16 access, char mode, s16 times);
void SsSeqStop(s16 seq);
void SsSeqSetVol(s16 access, s16 l, s16 r);
void SsSeqSetCrescendo(s16 access, s16 vol, s16 time);
s16 SsSepOpen(u32 *data, s16 vabId, s16 count);
void SsSepClose(s16 sep);
void SsSepPlay(s16 access, s16 seq, char mode, s16 times);
void SsSepStop(s16 access, s16 seq);
void SsSepPause(s16 access, s16 seq);
void SsSepReplay(s16 access, s16 seq);
void SsSepSetVol(s16 access, s16 seq, s16 l, s16 r);
void SsSepSetCrescendo(s16 access, s16 seq, s16 vol, s16 time);
s16 SsIsEos(s16 access, s16 seq);
void SsChannelMute(s16 access, s16 seq, s32 channels);
void SsSetMarkCallback(s16 access, s16 seq, s32 (*proc)(s16, s16, s16));
s32 SsVoKeyOn(s32 vabPro, s32 pitch, u16 volL, u16 volR);
s32 SsVoKeyOff(s32 vabPro, s32 pitch);
s16 SsUtChangePitch(s16 voice, s16 vabId, s16 prog, s16 oldNote, s16 oldFine, s16 newNote, s16 newFine);
void SsUtSetDetVVol(s16 voice, s16 l, s16 r);
void SsUtAllKeyOff(s16 mode);
void SsUtReverbOn(void);
void SsUtSetReverbType(s16 type);
void SsUtSetReverbDepth(s16 l, s16 r);
void SpuClearReverbWorkArea(s16 mode);
#ifdef PLATFORM_PC
#define func_800709B4 SsUtReverbOff
#else
void func_800709B4(void); /* libsnd (ut_roff.s) */
#endif

s32 func_80046B20(s32 arg0);
void func_80046CC0(void);
void func_80046D20(s32 vol);
void func_80046E48(s32 mode);
s16 func_80046E8C(void);
VabWork *func_80046E98(s32 a, s32 b);
void *func_80046EB8(VabWork *vab, s32 arg1, s32 arg2);
VabWork *func_80046F40(VabWork *vab, s32 body, s32 size);
s16 func_800471D8(void);
void func_80047234(s32 a, s32 b, s32 c);
void *func_80047248(void *arg0);
void func_800472B4(s32 a, s32 b, s32 c);
s32 func_800472C8(SfxEntry *seq);
void func_800473F8(SeqEntry *arg0);
void func_80047410(s32 type, s32 depth);
void func_80047984(void);
void func_80047BE4(VabWork *vab);
void func_80047CC8(SfxEntry *seq);
void func_80047E94(void);
void func_80048864(void);
s16 func_800488D0(s32 i);
void func_800488E8(s32 channel, s16 volume);
s16 func_80048AE4(VabWork *vab, s16 id, s16 vol, s16 pan);
s32 func_80048FD0(SeqEntry *seq, s16 track, s16 vol, s16 pan, s16 next, s32 arg5);
s32 func_800491FC(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f);
s32 func_80049268(s32 id, s16 track, s16 vol, s16 pan, s16 next, s32 arg5);
s32 func_80049300(s32 id, s16 a, s16 b, s16 c, s16 d, s32 e, s32 f);
s16 func_8004936C(s32 id, s32 a, s32 b, s32 c);
void func_800493E0(s32 vab, s32 arg1, s32 arg2, s32 arg3);
void func_80049578(s32 id, s32 a, s32 b, s32 c);
void func_800495DC(s32 pause);
void func_800497D8(void);
void func_800498B0(void);
void func_80049A14(VabWork *vab, s16 id, s16 vol, s16 time, s16 mode);
void func_80049DB4(VabWork *vab, s16 id, s16 vol, s16 time, s16 mode);
void func_8004A3B8(s32 id, s16 a, s16 b, s16 c, s16 d);
s16 func_8004A434(VabWork *vab, s16 id, s16 which);
s16 func_8004A540(s32 id, s16 a, s16 b);
void func_8004A5A0(s32 paused);
void func_8004A710(VabWork *vab, s16 id, s16 pan, s16 dir, s16 time);
void func_8004AB70(s32 id, s16 a, s16 b, s16 c, s16 d);
void func_8004ABEC(VabWork *vab, s16 id, s16 note, s16 time, s16 mode);
void func_8004B054(s32 id, s16 a, s16 b, s16 c, s16 d);
s16 func_8004B0D0(VabWork *vab, s16 id, s16 which);
s16 func_8004B1CC(s32 id, s16 a, s16 b);
void func_8004B22C(VabWork *vab, s16 id);
void func_8004B370(s32 id, s32 a);
void func_8004B3AC(void);
void func_8004B3DC(void);
void func_8004B408(s16 type, s16 depth);
VabWork *func_8004B4C0(s32 id);
VabWork *func_8004B508(s32 id);
s32 func_8004B550(void);
SfxEntry *func_8004B588(s32 id);
s32 func_8004B5D4(void);
s32 func_8004B60C(s16 id);
s32 func_8004B654(void);
SeqEntry *func_8004B68C(s32 id);
void func_8004B6CC(Tone *tone, s16 a, s16 b);
void func_8004B7C8(VabWork *vab, s16 prog, s16 tone, s16 vol, s16 pan, s16 *lp, s16 *rp);
s16 func_8004BA64(s32 mask, s16 n);
void func_8004BAB4(s16 vol, s16 angle, s16 *l, s16 *r, s16 channel);
s16 func_8004BD48(s16 flags, s16 a, s16 b);
SndChan *func_8004BDB8(s16 a, s32 b, s16 c);
SndChan *func_8004BF14(s16 a, s32 b, s16 c);
SndChan *func_8004BFD8(void);
SndChan *func_8004C040(SndChan *chan);

#endif /* SOUNDSYS_H */
