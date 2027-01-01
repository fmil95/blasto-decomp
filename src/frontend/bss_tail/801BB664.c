/*
 * Uninitialised game data at 0x801BB664-0x801BB668, between library variables:
 * the base particle.c indexes its emitters from (the first one is at 0x801BB690).
 */

#include "common.h"

u8 D_801BB664[4];
