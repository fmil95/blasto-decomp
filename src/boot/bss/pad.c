/*
 * Uninitialised data of boot/main.c: the two controllers' buffers, between
 * library variables.
 */

#include "common.h"

char padBuffers[4]; /* main.c uses a byte for each controller */
