/*
 * Movie (STR) playback.
 */

#include "frontend.h"

/* ---- .rodata (the movie files, used from the asm .data) ------------------- */
const char D_80035110[] = "\\LEVEL1\\MOVIES\\ENDINGN.STR;1";
const char D_80035130[] = "\\LEVEL1\\MOVIES\\ENDING.STR;1";
const char D_8003514C[] = "\\LEVEL1\\MOVIES\\BLASTINT.STR;1";
const char D_8003516C[] = "\\LEVEL1\\MOVIES\\BOSCINT.STR;1";
const char D_8003518C[] = "\\LEVEL1\\MOVIES\\EXIT.STR;1";
const char D_800351A8[] = "\\LEVEL1\\MOVIES\\INT.STR;1";

/* ---- .sdata ------------------------------------------------------------- */
u8 D_80083540 = 1;
u8 D_80083541 = 0;
s16 D_80083542 = 0;
s16 D_80083544 = 0;
s16 D_80083546 = 0;
s16 D_80083548 = 0;
s16 D_8008354A = 0;
s16 D_8008354C = 0;
s16 D_8008354E = 0;
u8 D_80083550 = 0;
u8 D_80083551 = 0;
u8 D_80083552 = 0;
s16 D_80083554 = 320;
s16 D_80083556 = 240;
s16 D_80083558 = 1;
s32 D_8008355C = 1;
u8 D_80083560 = 0;
u8 D_80083561 = 1;
s32 D_80083564 = 0;
s32 D_80083568 = 0;
u8 D_8008356C = 1;

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044038);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044060);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044078);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044088);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044370);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800443DC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800444AC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800445BC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044720);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044820);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044BAC);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044D78);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044E28);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80044E40);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_8004507C);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80045100);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_8004533C);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800453E0);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80045434);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800454E0);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_80045580);

INCLUDE_ASM("../asm/frontend/nonmatchings/frontend/movie", func_800455FC);
