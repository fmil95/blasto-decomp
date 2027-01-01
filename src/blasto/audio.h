#ifndef AUDIO_H
#define AUDIO_H

/*
 * audio.c: audio file loading and ambient sound.
 */

#include "blasto.h"
#include "scriptapi.h"

extern const char D_80035594[];

extern const char D_80035604[];

extern const char D_80035610[];

extern char D_800C15E8[];

extern s32 D_800C1578;

extern s32 D_800C1588;

extern s32 D_800C158C;

void func_8003C8CC(s32, s32);

void func_80071CDC(s32);

void func_80071DC0(s32);

void func_80097CBC(s32, s32, s32 *, s32 *, s32 *);

void func_800516DC(s32);

void func_80052A40(void);

void func_80071F8C(void);

void func_800734D8(s32, s16, s32, s32);

extern s32 D_800C1590;

s32 func_8009BD2C(s32, s32, s32);

s32 func_80052C10(char *);

extern char D_800C15DC[];

void func_80097D18(s32, s32, s32, s32, s32);

extern char D_800CD198[];

extern s16 D_800C15F4[][40];

void func_80077FF0(s32, s32, s32, s32, s32);

void func_80077EA4(s32, s32, s32, s32);

extern s32 D_800C15B8[][20];

extern s32 D_800C15C8[][20];

extern s32 *D_800CCE34;

extern s32 D_800CD1B0[];

extern s32 D_800CD1B4[];

extern s16 D_800C1C8C[];

extern s16 D_800C1CA0[];

void func_8009B3A0(void);

void func_800744B0(s32, s32, s32, s32, s32);

void func_80074C68(s32, s32, s32, s32, s32);

void func_8007514C(s32, s32, s32, s32, s32);

void func_800729E0(s32, s32);

s16 func_80074638(s32, s32, s32);

s16 func_800752C4(s32, s32, s32);

s16 func_800729C8(s32);

s32 *func_8007989C(s32 i, s32 id);

s32 func_80073360(s32, s32, s32, s32, s32, s32);

extern s32 D_800C15C0[][20];

extern s32 *D_800C1554[8];

typedef struct
{
    u8 pad0[0x54];
    s32 *p54;
    u8 pad58[8];
    s32 f60;
    u8 pad1a[0x90 - 0x64];
    s32 f90;
    u8 pad1b[0x23C - 0x94];
    s32 f23C;
    u8 pad240[0x308 - 0x240];
    s32 f308;
} Ctx;

extern Ctx *D_800CDC9C;

void func_80063528(s32 *, s32, s32, s32);

#define ARG_S16(i) (*(s16 *)&ARG(i))

#define ARG_U8(i) (*(u8 *)&ARG(i))

void func_80075468(s32, s32);

void func_80097BDC(s32, u8);

void func_80075500(s16, s16);

void func_800529D8(void *, s32, s32);

void func_800766C0(u8 *data, s32 *arg);

void func_80076F54(s32 buf, s32 state);

s16 func_80073464(s32, s16, s16, s32);

void func_80097C30(u8);

extern s32 D_800C1584;

extern s32 D_800C1574[];

s32 func_80097C54(void);

void func_80076698(void *);

void func_80076BF8(s32 a, s32 b);
void func_80076C68(char *a);
void func_80076C94(char *a);
s32 func_80076CBC(void);
void func_80076CF0(char *a);
void func_80076D74(s32 a);
void func_80076EB8(void);
void func_8007766C(s32 a, s32 b);
void func_800776C0(s32 a, s32 b);
void func_800776F4(void);
void func_80077780(s32 a);
s32 func_80077810(void);
void func_8007784C(s32 a);
s32 func_800778C8(void);
s32 func_80077904(void);
s32 func_8007793C(void);
s32 func_8007798C(void);
void func_80077D28(s32 a, s16 b, s32 c);
s32 func_80077DA0(s32 a, s32 b);
void func_80077F74(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_80078044(s32 *a, s32 b, s32 c, s32 d);
s16 func_80078204(s32 *a, s32 b, s32 c);
s32 func_80078B90(s32 n, s32 *mask, s32 c);
s32 func_80078C70(void);
s32 func_80078CA4(void);
s32 func_80078CDC(void);
s32 func_80078D1C(void);
s32 func_80078D64(void);
s32 func_80078DA8(void);
s32 func_80078DD8(void);
s32 func_80078E14(void);
s32 func_80078E5C(void);
s32 func_80078EB0(void);
s32 func_80078EE0(void);
s32 func_80078F08(void);
s32 func_80078F58(void);
s32 func_80078FD4(void);
void func_800790A4(void);
s32 func_80079138(void);
s32 func_80079158(void);
s32 func_80079184(void);
s32 func_800791C0(void);
s32 func_80079208(void);
s32 func_8007924C(void);
s32 func_80079270(void);
s32 func_80079294(void);
s32 func_800792B8(void);
s32 func_800792D8(void);
s32 func_800792F8(void);
s32 func_80079328(void);
s32 func_800793E0(void);
s32 func_80079418(s32 a);
void func_80079460(s32 id, char *name, char *buf);
void func_800794B0(void);
void func_800794E8(s32 a);
s32 func_80079538(void);
s32 func_80079560(void);
void func_80079574(void);
void func_800795C4(void);
s32 func_80079810(void);
s32 func_80079834(void);
s32 func_80079858(void);
s32 func_8007987C(void);
s32 func_80079934(s32 a, s32 id);
s32 func_80079974(s32 a, s32 id);

typedef union Slot
{
    struct
    {
        u32 : 16;
        u32 start : 11;
        u32 : 5;
    } hi;
    struct
    {
        u32 : 27;
        u32 count : 5;
    } top;
    struct
    {
        u32 : 17;
        u32 count : 4;
        u32 : 11;
    } mid;
    struct
    {
        u32 base : 11;
        u32 : 21;
    } lo;
    struct
    {
        u32 : 11;
        u32 count : 6;
        u32 : 15;
    } num;
    struct
    {
        u32 pad[2];
        u32 : 11;
        u32 count : 6;
        u32 : 15;
    } num8;
    u8 pad[0x64];
} Slot;

extern char D_800CD1A8[];
extern s32 D_800C15D8[][20];
extern char D_800CD184[];
extern char D_800CD188[];
extern char D_800CD18C[];
extern char D_800CD17C[];
extern const char D_80035530[];
extern Slot D_800C1D08[];

extern Slot D_800C1D0C[];
extern Slot D_800C1D10[];
extern u8 D_801F28D8[];

extern void func_8009A4B0();
extern void func_80097F9C(void);
extern s32 func_80097FE0(void);

extern s32 D_801F20AC[];
extern char D_800CD174[];
extern char D_800CD190[];
extern const char D_80035540[];
extern const char D_8003556C[];
extern s32 D_800C1598[];
extern u8 *D_800C159C;
extern s32 D_800CDC58[];
extern char *D_800CD154[];
extern s32 D_800C1594[];
extern s32 D_800C15A4;
extern s32 D_800C15A8;
void func_80071508(s32 a, s32 b);
Bank *func_80070F90(Bank *bank, u8 *data);

#endif /* AUDIO_H */
