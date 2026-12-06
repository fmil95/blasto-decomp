#ifndef ASCII_H
#define ASCII_H

#include "common.h"
#include "psyq.h"

/* libc's character class table (_ctype_ + 1, indexed by character). */
extern u8 D_80066C65[];
#define CTYPE_PRINT_MASK 0x97

typedef struct SjisRange
{
    u_short sjis;  /* Shift-JIS code of the first character */
    u_short ascii; /* first ASCII character of the range */
} SjisRange;

s32 func_8005A39C(u8 *text, u8 *out, s32 line);
u_short func_8005A45C(u8 c);
void func_8005A5D8(char *text, u8 *out);
void func_8005A644(u8 *text, u8 *out);
s32 func_8005A6C0(u8 *text);

#endif /* ASCII_H */
