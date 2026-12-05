#ifndef SYSTEM_H
#define SYSTEM_H

/*
 * system.c: system shutdown and screen fade-out.
 */

#include "frontend.h"

/* ---- small .bss (COMMON) ------------------------------------------------ */
extern s32 D_80083CD0; /* event handle, closed on shutdown */

void func_8005E64C(void);
void func_8005E70C(s32 a0, s32 a1, s32 a2, s32 a3, ...);
void func_8005E718(void);
void func_8005E8EC(void);

#endif /* SYSTEM_H */
