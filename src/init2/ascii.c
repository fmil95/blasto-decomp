/*
 * INIT2 text helpers: line extraction and ASCII to Shift-JIS conversion
 * (for printing dongle text with the Kanji font).
 */

#include "init2.h"

/* libc's character class table (_ctype_ + 1, indexed by character). */
extern u8 D_80066C65[];
#define CTYPE_PRINT_MASK 0x97

typedef struct SjisRange
{
    u_short sjis;  /* Shift-JIS code of the first character */
    u_short ascii; /* first ASCII character of the range */
} SjisRange;

/* '0'-'9', 'A'-'Z' and 'a'-'z' map onto contiguous Shift-JIS ranges. */
SjisRange D_80066C04[3] = {
    {0x824F, '0'},
    {0x8260, 'A'},
    {0x8281, 'a'},
};

/* Shift-JIS codes for the ASCII punctuation in 0x20-0x2F, 0x3A-0x40,
 * 0x5B-0x60 and 0x7B-0x7E. */
u_short D_80066C10[33] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196,
    0x817B, 0x8143, 0x817C, 0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148,
    0x8197, 0x816D, 0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170, 0x8150,
};

/* Copy line `line` (1-based) of `text` into `out`, upper-cased. Returns 1
 * if the line exists. */
s32 func_8005A39C(u8 *text, u8 *out, s32 line)
{
    s32 n;
    u8 c;

    for (n = 1; n <= line; n++)
    {
        if (n == line)
        {
            c = *text;
            while (c != '\n' && c != 0)
            {
                *out = c;
                if (c >= 'a' && c <= 'z')
                {
                    *out = c - 'a' + 'A';
                }
                c = *++text;
                out++;
            }
            out[-1] = 0;
            return 1;
        }
        while (*text != '\n')
        {
            if (*text == 0)
            {
                return 0;
            }
            text++;
        }
        if (*text == 0)
        {
            return 0;
        }
        text++;
    }
    return 0;
}

/* Shift-JIS code for an ASCII character, 0 if it has none. */
u_short func_8005A45C(u8 c)
{
    s32 range = 0;
    u8 punct = 0;
    u_short code;

    printf("ASCII Code of %c is %d or Hex %x\n", c, c, c);
    if (c >= 0x20 && c < 0x30)
    {
        punct = 1;
    }
    else if (c >= '0' && c <= '9')
    {
    }
    else if (c >= 0x3A && c < 0x41)
    {
        punct = 0xB;
    }
    else if (c >= 'A' && c <= 'Z')
    {
        range = 1;
    }
    else if (c >= 0x5B && c < 0x61)
    {
        punct = 0x25;
    }
    else if (c >= 'a' && c <= 'z')
    {
        range = 2;
    }
    else if (c >= 0x7B && c < 0x7F)
    {
        punct = 0x3F;
    }
    else
    {
        printf("bad ASCII code 0x%x\n", c);
        return 0;
    }
    if (punct != 0)
    {
        code = D_80066C10[c - 0x1F - punct];
    }
    else
    {
        code = D_80066C04[range].sjis + c - D_80066C04[range].ascii;
    }
    return code;
}

void func_8005A5D8(char *text, u8 *out)
{
    s32 len = strlen(text);
    s32 i;

    out[0] = 0x82;
    for (i = 1; i <= len; i++)
    {
    }
    out[i] = 0;
    out[i + 1] = 0;
    out[i + 2] = 0;
    printf("Loop %d\n", i);
}

/* Convert an ASCII string to a Shift-JIS string. */
void func_8005A644(u8 *text, u8 *out)
{
    u8 *end = text + strlen((char *)text);
    u_short code;

    while (text < end)
    {
        code = func_8005A45C(*text++);
        *out++ = code >> 8;
        *out++ = code;
    }
    out[0] = 0;
    out[1] = 0;
}

/* Dump up to 64 characters of `text` in hex; returns 1 if they're all
 * printable and at least four are letters or digits. */
s32 func_8005A6C0(u8 *text)
{
    s32 count = 0;
    s32 len = strlen((char *)text);
    u8 *p;

    if (len > 64)
    {
        len = 64;
    }
    for (p = text; p < text + len; p++)
    {
        printf("x%x ", *p);
    }
    for (p = text; p < text + len; p++)
    {
        if (!(D_80066C65[*p] & CTYPE_PRINT_MASK))
        {
            return 0;
        }
        if ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9'))
        {
            count++;
        }
        if (*p == 0x82 || *p == 0x60)
        {
            count--;
        }
    }
    return count >= 4;
}
