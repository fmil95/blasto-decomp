#ifndef BOOT_H
#define BOOT_H

/*
 * boot.c: boot loader: CD and graphics start-up and shut-down.
 */

#include "blasto.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include <libapi.h>
#include <libcd.h>
#include <kernel.h>
#include "scriptapi.h"

void func_8009B3A0(void);

extern u8 D_800CDB30;

void func_8009C7AC(void);
void func_8009C808(void);
void func_8009C8C8(s32 a0, s32 a1, s32 a2, volatile s32 a3);
void func_8009CAA8(void);

extern char D_800CD8F4[];
extern const char D_800362F0[];
extern void func_8009C4A0(char *cmd);
extern DRAWENV D_801FB3F8[2];
extern DISPENV D_801FB4B0[2];
extern s32 func_8009C5FC(s32 size, u8 *dst, s32 mode, CdlLOC *pos);

#endif /* BOOT_H */
