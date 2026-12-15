/*
 * exception.c: CPU exception messages.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "exception.h"

extern u8 *D_800CDC9C;
s32 D_800CDF0C;
extern char D_800CCC68[];

/* The exception names, then the report format (in main.c's read-only data). */
extern const char D_800349AC[];
extern const char D_800349C0[];
extern const char D_800349D4[];
extern const char D_800349E8[];
extern const char D_800349FC[];
extern const char D_80034A0C[];
extern const char D_80034A18[];
extern const char D_80034A24[];
extern const char D_80034A38[];
extern const char D_80034A54[];
extern const char D_80034A64[];

extern void func_8007CC08(void);
extern void func_8009BEA4(char *msg);

void func_8003B7E8(void)
{
    const char *msg;
    u32 *r;
    char buf[0x80];

    func_8007CC08();
    D_800CDF0C = 0;
    *(s16 *)(D_800CDC9C + 0x122) = 1;
    switch (((s32)GetCr() >> 2) & 0xF)
    {
        case 0:
            msg = D_800349AC;
            break;
        case 4:
            msg = D_800349C0;
            break;
        case 5:
            msg = D_800349D4;
            break;
        case 6:
            msg = D_800349E8;
            break;
        case 7:
            msg = D_800349FC;
            break;
        case 8:
            msg = D_80034A0C;
            break;
        case 9:
            msg = D_80034A18;
            break;
        case 10:
            msg = D_80034A24;
            break;
        case 11:
            msg = D_80034A38;
            break;
        case 12:
            msg = D_80034A54;
            break;
        default:
            msg = D_800CCC68;
            break;
    }
    r = **(u32 ***)0x108;
    sprintf(buf, (char *)D_80034A64, msg, r[0x88 / 4], r[0x7C / 4]);
    func_8009BEA4(buf);
}
