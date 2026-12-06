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

#endif /* ASCII_H */
