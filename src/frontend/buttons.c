/*
 * FRONTEND: controller button tables.
 */

#include "buttons.h"
#include "../engine/heap.h"

/* Builds the button remapping tables from the configured button map. */
void func_8005E918(void)
{
    u16 bitsA[3] = {0x1000, 0x2000, 0x4000};
    u16 bitsB[3] = {0x4000, 0x2000, 0x1000};
    u8 map[8];
    s16 i;
    u8 j;
    u16 bits;
    s32 bits2;

    func_8003D9C4(map, BUTTON_MAP, 8);
    bits = map[0];
    map[0] = map[3];
    map[3] = bits;

    for (i = 0; i < 0x100; i++)
    {
        bits = 0;
        for (j = 0; j < 8; j++)
        {
            if ((i >> j) & 1)
            {
                bits |= D_8007ABFC[map[j]];
            }
        }
        D_801BBE68[i] = bits;
    }

    for (i = 0; i < 7; i++)
    {
        bits2 = 0;
        for (j = 0; j < 3; j++)
        {
            if ((i >> j) & 1)
            {
                if (BOOT_PARAMS->unkB2 == 0)
                {
                    bits2 |= bitsA[j];
                }
                else if (BOOT_PARAMS->unkB2 == 1)
                {
                    bits2 |= bitsB[j];
                }
            }
        }
        D_801BB480[i] = bits2;
    }
}
