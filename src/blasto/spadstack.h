#ifndef SPADSTACK_H
#define SPADSTACK_H

/*
 * Run a call on a stack in the scratchpad: the old $sp is saved at the top
 * of the new stack and restored afterwards.
 */

#define SPAD_STACK_TOP 0x1F8003FC

#ifdef PLATFORM_PC
/* The PC stack is not size-limited: stay on it. */
#define SetSpadStack(addr)
#define ResetSpadStack()
#else
#define SetSpadStack(addr)                                                                                             \
    {                                                                                                                  \
        __asm__ volatile("move $8, %0" : : "r"(addr) : "$8", "memory");                                                \
        __asm__ volatile("sw $sp, 0($8)" : : : "$8", "memory");                                                        \
        __asm__ volatile("addiu $8, $8, -4" : : : "$8", "memory");                                                     \
        __asm__ volatile("move $sp, $8" : : : "$8", "memory");                                                         \
    }

#define ResetSpadStack()                                                                                               \
    {                                                                                                                  \
        __asm__ volatile("addiu $sp, $sp, 4" : : : "$sp", "memory");                                                   \
        __asm__ volatile("lw $sp, 0($sp)" : : : "$sp", "memory");                                                      \
    }

#endif /* PLATFORM_PC */

#endif
