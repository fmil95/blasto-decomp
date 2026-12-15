#ifndef FRONTEND_H
#define FRONTEND_H

/*
 * Common header of the front end (FRONTEND.EXE): every module header
 * includes it. The declarations of each module are in its own header
 * (audio.h for audio.c, ...).
 */

#include "common.h"
#include "psyq.h"
#include "../engine/engine.h"
#include "boot.h"

/* The button remapping table of the boot parameter block (BootParams.unk30). */
#define BUTTON_MAP ((u8 *)BOOT_PARAMS + 0x30)

/* Runs another executable (boot/main.c, also linked into FRONTEND.EXE). */
void RunExecutable(char *name);

#endif /* FRONTEND_H */
