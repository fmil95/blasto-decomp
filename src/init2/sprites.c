/*
 * The start of INIT2's read-only data: the sprite sheet the dongle checker
 * draws its screens from, then the card status messages. They are an object
 * of their own because main.c's switch tables are 8-byte aligned from the
 * start of its .rodata.
 */

#include "main.h"

/* The sprite sheet: a TIM image of 256x256 16-bit VRAM words, loaded at
 * (320, 0); the pixels start at D_80034814. Its bytes come from the user's
 * INIT2.EXE: the build extracts them to build/assets/init2/sprites.inc. */
const u32 D_80034800[] = {
#include "init2/sprites.inc"
};

/* The card status messages (D_800669E4). */
const char D_80054814[] = "NO CARD FOUND";
const char D_80054824[] = "BAD CARD";
const char D_80054830[] = "CARD UNFORMATTED";
const char D_80054844[] = "CARD FORMATTED";
