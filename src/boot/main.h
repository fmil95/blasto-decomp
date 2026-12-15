#ifndef MAIN_H
#define MAIN_H

#include "common.h"
#include "psyq.h"
#ifdef PLATFORM_PC
#include <psxpc.h>
#endif

void LoadExecutable(char *path);
s32 ReadSectors(s32 size, u_long *dest, s32 mode, CdlLOC *pos);

#endif /* MAIN_H */
