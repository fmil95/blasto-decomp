/*
 * effectsel.c: script command that loads a named scene effect.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "effects.h"
#include "scriptapi.h"
#ifdef PLATFORM_PC
extern s16 D_800CD430;
#endif

s32 func_80082A10(void)
{
    func_80078204((u8 *)*(s32 *)(D_800CDC9C + 0x54), 0x78666D61, 0x3A);
    switch (ARG(0))
    {
        case 0:
        case 1:
            func_80062D60((s32)D_800CDC9C, D_800CD23C, D_800CD244, 0);
            break;
        case 2:
#ifdef PLATFORM_PC
            D_800CD430 = 1; /* the PS1 writes it as D_800CD428 + 8, past that array */
#else
            *(s16 *)&D_800CD428[8] = 1;
#endif
            func_80062D60((s32)D_800CDC9C, D_800CD24C, D_800CD244, 0);
            func_8009465C();
            break;
        case 3:
            func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD254, D_800CD25C, 0);
            break;
        case 4:
            func_80062D60(*(s32 *)(D_800CDC9C + 0x54), D_800CD260, D_800CD25C, 0);
            func_80078204((u8 *)*(s32 *)(D_800CDC9C + 0x54), 0x31306C62, 0x1F);
            break;
        case 8:
        case 9:
            D_800CCFC4 = D_800CCFC4 == 0;
            if (D_800CCFC4 != 0)
            {
                func_8009A4B0(0x4C, *(s16 *)(*(s32 *)(D_800CDC9C + 0x54) + 0x23E));
            }
            break;
        case 6:
            *(u8 *)(*(u8 **)(*(u8 **)(D_800CDC64 + 0x50) + 0x50) + 0xB4) = 1;
            break;
        case 5:
            func_8008B584();
            break;
        case 7:
            func_800927A0();
            break;
    }
    return 2;
}
