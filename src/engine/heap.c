/*
 * The heap (a free list of blocks), memory copies and the debug message /
 * fatal error handlers. Shared by FRONTEND.EXE and the game.
 */

#include "engine.h"

extern u8 D_801BFC50[];                          /* end of the executable's .bss */
void *func_8005EAD0(void *dst, s32 c, u32 size); /* memset */

typedef struct NamedId
{
    /* 0x00 */ char name[0x10];
    /* 0x10 */ u8 id;
} NamedId; /* size 0x11 */

extern NamedId D_8007950C[];
extern s32 D_80083BDC;
extern s32 D_8008374C;

/* ---- .sdata ------------------------------------------------------------- */
s32 D_80083488 = 0;
s32 D_8008348C = 0;
s32 D_80083490 = 0;
s32 D_80083494 = 0;
s32 D_80083498 = 0;
s32 D_8008349C = 0;
s32 D_800834A0 = 0; /* blocks moved by func_8003DD48 */

/* ---- small .bss (COMMON) ------------------------------------------------ */
HeapBlock *D_80083C44; /* the free list */

void func_8003D10C(char *message)
{
    func_8003DC40(message);
}

void func_8003D12C(void)
{
}

void func_8003D134(void)
{
}

/* Debug output (compiled out). */
void func_8003D13C(void)
{
}

/* Make `heap` (`size` bytes) the whole free list. */
void func_8003D144(HeapBlock *heap, u32 size)
{
    D_80083C44 = heap;
    heap->next = NULL;
    heap->prev = NULL;
    heap->size = size;
    D_80083488 = 0;
    if ((u32)D_801BFC50 > 0x801FCFFF)
    {
        func_8003DC40("Heap size is too large - change main.h!\n");
    }
}

void func_8003D19C(void)
{
}

/* Merge free blocks that touch. Returns 1 if any were merged. */
s32 func_8003D1A4(void)
{
    HeapBlock *a;
    HeapBlock *b;
    s32 merged;
    s32 any = 0;

    do
    {
        merged = 0;
        for (a = D_80083C44; a != NULL; a = a->next)
        {
            for (b = D_80083C44; b != NULL; b = b->next)
            {
                if (b == a)
                {
                    continue;
                }
                if ((u8 *)b + b->size == (u8 *)a)
                {
                    b->size += a->size;
                    if (a->next != NULL)
                    {
                        a->next->prev = a->prev;
                    }
                    if (a->prev != NULL)
                    {
                        a->prev->next = a->next;
                    }
                    else
                    {
                        D_80083C44 = a->next;
                    }
                    merged = 1;
                    break;
                }
                if ((u8 *)a + a->size == (u8 *)b)
                {
                    a->size += b->size;
                    if (b->next != NULL)
                    {
                        b->next->prev = b->prev;
                    }
                    if (b->prev != NULL)
                    {
                        b->prev->next = b->next;
                    }
                    else
                    {
                        D_80083C44 = b->next;
                    }
                    merged = 1;
                    break;
                }
            }
            if (merged)
            {
                any = 1;
                break;
            }
        }
    } while (merged);
    return any;
}

/* Total free memory. */
u32 func_8003D2DC(void)
{
    HeapBlock *b;
    u32 total = 0;

    for (b = D_80083C44; b != NULL; b = b->next)
    {
        total += b->size;
    }
    return total;
}

/* Size of the largest free block. */
u32 func_8003D308(void)
{
    HeapBlock *b;
    u32 largest = 0;

    for (b = D_80083C44; b != NULL; b = b->next)
    {
        if (largest < b->size)
        {
            largest = b->size;
        }
    }
    return largest;
}

/* Size of the second largest free block. */
#ifdef NON_MATCHING
/* Matches except that the original sets `largest` with a copy of `second`
 * ($a1) instead of $zero. */
u32 func_8003D348(void)
{
    HeapBlock *b;
    u32 second;
    u32 largest;

    largest = second = 0;
    for (b = D_80083C44; b != NULL; b = b->next)
    {
        if (b->size >= largest)
        {
            second = largest;
            largest = b->size;
        }
        else if (b->size >= second)
        {
            second = b->size;
        }
    }
    return second;
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/engine/heap", func_8003D348);
#endif

/* free: put the block back on the free list, merging it with its neighbours. */
void func_8003D3A0(void *ptr)
{
    HeapBlock *block = (HeapBlock *)((u32 *)ptr - 1);
    HeapBlock *b;
    HeapBlock *c;
    u32 header;
    u32 size;

    D_800834A0--;
    header = *(u32 *)block;
    *(u32 *)block = 0;
    if ((header & 0xFF000000) != 0xAA000000)
    {
        func_8003D13C();
        return;
    }
    size = header & 0xFFFFFF;
    if (D_80083C44 == NULL)
    {
        block->size = size;
        block->next = NULL;
        block->prev = NULL;
        D_80083C44 = block;
        return;
    }
    for (b = D_80083C44; b != NULL; b = b->next)
    {
        if (b->size + (u32)b == (u32)block)
        {
            b->size += size;
            break;
        }
        if ((u8 *)b == (u8 *)block + size)
        {
            block->next = b->next;
            block->prev = b->prev;
            block->size = b->size + size;
            b = block;
            if (b->next != NULL)
            {
                b->next->prev = b;
            }
            if (b->prev != NULL)
            {
                b->prev->next = b;
            }
            else
            {
                D_80083C44 = b;
            }
            break;
        }
    }
    if (b == NULL)
    {
        b = block;
        b->size = size;
        b->next = D_80083C44;
        if (D_80083C44 != NULL)
        {
            D_80083C44->prev = b;
        }
        b->prev = NULL;
        D_80083C44 = b;
        b->size = size;
        return;
    }
    for (c = D_80083C44; c != NULL; c = c->next)
    {
        if (c == b)
        {
            continue;
        }
        if ((u8 *)c + c->size == (u8 *)b)
        {
            c->size += b->size;
            if (b->next != NULL)
            {
                b->next->prev = b->prev;
            }
            if (b->prev != NULL)
            {
                b->prev->next = b->next;
            }
            else
            {
                D_80083C44 = b->next;
            }
            break;
        }
        if ((u8 *)b + b->size == (u8 *)c)
        {
            b->size += c->size;
            if (c->next != NULL)
            {
                c->next->prev = c->prev;
            }
            if (c->prev != NULL)
            {
                c->prev->next = c->next;
            }
            else
            {
                D_80083C44 = c->next;
            }
            break;
        }
    }
    if (c == NULL)
    {
        return;
    }
    for (c = D_80083C44; c != NULL; c = c->next)
    {
        if (c == b)
        {
            continue;
        }
        if ((u8 *)c + c->size == (u8 *)b)
        {
            c->size += b->size;
            if (b->next != NULL)
            {
                b->next->prev = b->prev;
            }
            if (b->prev != NULL)
            {
                b->prev->next = b->next;
            }
            else
            {
                D_80083C44 = b->next;
            }
            break;
        }
        if ((u8 *)b + b->size == (u8 *)c)
        {
            b->size += c->size;
            if (c->next != NULL)
            {
                c->next->prev = c->prev;
            }
            if (c->prev != NULL)
            {
                c->prev->next = c->next;
            }
            else
            {
                D_80083C44 = c->next;
            }
            break;
        }
    }
}

/* malloc: take `size` bytes from the free block highest in memory, or with
 * `fromLargest` from the largest one. */
#ifdef NON_MATCHING
/* Matches except for the `top` branch: the original copies `top` to `b`
 * ($a0) and works on that, where this works on `top` itself. */
void *func_8003D6EC(u32 size, s32 fromLargest)
{
    char text[0x80];
    u32 request;
    HeapBlock *block = NULL;
    HeapBlock *b;
    u32 largestSize;
    HeapBlock *largest;
    u32 topAddr;
    HeapBlock *top;

    request = size;
    size = (request + 7) & ~3;
    D_800834A0++;
    if (size < 12)
    {
        size = 12;
    }
    topAddr = 0;
    largestSize = 0;
    largest = NULL;
    top = NULL;
    for (b = D_80083C44; b != NULL; b = b->next)
    {
        if (b->size >= size && topAddr < (u32)b)
        {
            topAddr = (u32)b;
            top = b;
        }
        if (largestSize < b->size && b->size >= size)
        {
            largestSize = b->size;
            largest = b;
        }
    }
    if (fromLargest)
    {
        if (largest != NULL)
        {
            block = largest;
            if (block->size - size >= 12)
            {
                b = (HeapBlock *)((u8 *)block + size);
                b->prev = block->prev;
                b->next = block->next;
                b->size = block->size - size;
                if (b->next != NULL)
                {
                    b->next->prev = b;
                }
                if (b->prev != NULL)
                {
                    b->prev->next = b;
                }
                else
                {
                    D_80083C44 = b;
                }
            }
            else
            {
                size = block->size;
                /* (tests `b`, which is NULL here, instead of `block`) */
                if (b->next != NULL)
                {
                    block->next->prev = block->prev;
                }
                if (b->prev != NULL)
                {
                    block->prev->next = block->next;
                }
                else
                {
                    D_80083C44 = block->next;
                }
            }
        }
    }
    else if (top != NULL)
    {
        b = top;
        block = b;
        if (b->size - size >= 12)
        {
            b->size -= size;
            block = (HeapBlock *)((u8 *)b + b->size);
        }
        else
        {
            size = b->size;
            if (block->next != NULL)
            {
                block->next->prev = block->prev;
            }
            if (block->prev != NULL)
            {
                block->prev->next = block->next;
            }
            else
            {
                D_80083C44 = block->next;
            }
        }
    }
    if (block != NULL)
    {
        *(u32 *)block = size | 0xAA000000;
        block = (HeapBlock *)((u32 *)block + 1);
    }
    else
    {
        if (func_8003D1A4())
        {
            sprintf(text, "NewMalloc almost ran out of space allocating %d, largest block %d", size, func_8003D308());
            func_8003DCB0(text);
            return func_8003D6EC(request, fromLargest);
        }
        sprintf(text, "NewMalloc ran out of space trying %d, largest block %d, total free %d", size, func_8003D308(),
                func_8003D2DC());
        func_8003DC40(text);
        sprintf(text, "MALLOC Block %d %d available wanted %d\n", func_8003D308(), func_8003D2DC(), size);
        func_8003DC40(text);
    }
    return block;
}
#else
const char D_80034BE8[] = "NewMalloc almost ran out of space allocating %d, largest block %d";
const char D_80034C2C[] = "NewMalloc ran out of space trying %d, largest block %d, total free %d";
const char D_80034C74[] = "MALLOC Block %d %d available wanted %d\n";
INCLUDE_ASM("../asm/frontend/nonmatchings/engine/heap", func_8003D6EC);
#endif

/* memcpy, a word at a time when both pointers are aligned. */
void func_8003D9C4(void *dst, void *src, s32 size)
{
    u8 *s;
    u8 *d;
    s32 i;
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;

    s = src;
    d = dst;
    if (((u32)d & 3) || ((u32)s & 3))
    {
        for (i = 0; i < size; i++)
        {
            *d++ = *s++;
        }
    }
    else
    {
        for (i = 0; i < size - 15; i += 16)
        {
            w0 = *(u32 *)s;
            s += 4;
            w1 = *(u32 *)s;
            s += 4;
            w2 = *(u32 *)s;
            s += 4;
            w3 = *(u32 *)s;
            s += 4;
            *(u32 *)d = w0;
            d += 4;
            *(u32 *)d = w1;
            d += 4;
            *(u32 *)d = w2;
            d += 4;
            *(u32 *)d = w3;
            d += 4;
        }
        for (; i < size - 3; i += 4)
        {
            *(u32 *)d = *(u32 *)s;
            s += 4;
            d += 4;
        }
        for (; i < size; i++)
        {
            *d++ = *s++;
        }
    }
}

void func_8003DAC0(void)
{
}

/* Allocate `size` bytes, cleared if `clear`. */
void *func_8003DAC8(u32 size, s32 b, s32 clear)
{
    void *ptr = func_8003D6EC(size, b);

    if (ptr == NULL)
    {
        func_8003D13C();
        return NULL;
    }
    if (clear)
    {
        func_8005EAD0(ptr, 0, size);
    }
    return ptr;
}

void func_8003DB38(void *ptr)
{
    if (ptr != NULL)
    {
        func_8003D3A0(ptr);
    }
}

void *func_8003DB5C(u32 count, u32 size)
{
    return func_8003DAC8(count * size, 0, 1);
}

void *func_8003DB88(void *ptr, u32 size)
{
    u32 old = 0;
    u32 aligned = (size + 3) & ~3;
    void *new;

    if (ptr != NULL)
    {
        old = ((u32 *)ptr)[-1];
    }
    old &= 0xFFFFFF;
    old -= 4;
    if (old == aligned)
    {
        return ptr;
    }
    new = func_8003DAC8(aligned, 0, 1);
    if (old < aligned)
    {
        func_8003D9C4(new, ptr, old);
    }
    else
    {
        func_8003D9C4(new, ptr, aligned);
    }
    func_8003DB38(ptr);
    return new;
}

void func_8003DC40(char *message)
{
    char text[0x100];

    D_80083C04->unk122 = 1;
    if (D_80083C04 != NULL)
    {
        sprintf(text, "Frame %d, FATAL ERROR :%s\n", D_80083C04->frame, message);
    }
    else
    {
        sprintf(text, "FATAL ERROR :%s\n", message);
    }
    func_8003D13C();
    *(s32 *)-1 = 99;
}

void func_8003DCB0(char *message)
{
    char text[0x100];
    s32 saved = D_80083C04->unk122;

    if (D_80083C04 != NULL)
    {
        if (D_80083C04->unk166 != 0)
        {
            return;
        }
        sprintf(text, "Frame %d MESSAGE %s\n", D_80083C04->frame, message);
    }
    else
    {
        sprintf(text, "MESSAGE %s\n", message);
    }
    D_80083C04->unk122 = 1;
    func_8003D13C();
    D_80083C04->unk122 = saved;
}

/* Move the allocation `ptr` to a free block higher in memory (or slide it
 * down into the free block right before it). Returns the new address, or
 * NULL if it was not moved. */
#ifdef NON_MATCHING
/* Same code; the original increments D_800834A0 before reading the header
 * and keeps `needed` in $v1, `best` in $a3 and `b` in $a1. */
void *func_8003DD48(void *ptr)
{
    u32 saved[3];
    u32 needed;
    u32 *new;
    s32 i;
    u32 *p;
    s32 adjacent;
    s32 last;
    s32 words;
    u32 size;
    u32 lastWord;
    HeapBlock *best;
    HeapBlock *b;

    if (D_80083C04->frame < 20)
    {
        return NULL;
    }
    D_800834A0++;
    size = ((u32 *)ptr)[-1];
    size &= 0xFFFFFF;
    size -= 4;
    needed = (size + 7) & ~3;
    best = NULL;
    if (needed < 12)
    {
        needed = 12;
    }
    adjacent = 0;
    for (b = D_80083C44; b != NULL; b = b->next)
    {
        if (best < b && (u8 *)ptr < (u8 *)b)
        {
            if (b->size >= needed)
            {
                best = b;
                adjacent = 0;
            }
            else if (needed == (u8 *)b - (u8 *)ptr + 4)
            {
                best = b;
                adjacent = 1;
            }
        }
    }
    if (best == NULL || (u8 *)best < (u8 *)ptr)
    {
        return NULL;
    }
    words = size >> 2;
    if (!adjacent)
    {
        if (best->size - needed >= 12)
        {
            best->size -= needed;
            new = (u32 *)((u8 *)best + best->size);
        }
        else
        {
            new = (u32 *)best;
            needed = best->size;
            if (((HeapBlock *)new)->next != NULL)
            {
                ((HeapBlock *)new)->next->prev = ((HeapBlock *)new)->prev;
            }
            if (((HeapBlock *)new)->prev != NULL)
            {
                ((HeapBlock *)new)->prev->next = ((HeapBlock *)new)->next;
            }
            else
            {
                D_80083C44 = ((HeapBlock *)new)->next;
            }
        }
        *new ++ = needed | 0xAA000000;
        func_8003D9C4(new, ptr, size);
        func_8003DB38(ptr);
        return new;
    }
    last = (u8 *)ptr - (u8 *)best;
    last = (last + size + best->size) / 4 - 1;
    p = ptr;
    lastWord = p[last];
    for (i = 0; i < 3; i++)
    {
        if (i >= words)
        {
            break;
        }
        saved[i] = p[i];
    }
    func_8003DB38(ptr);
    new = func_8003DAC8(size, 0, 0);
    p = new;
    memmove(new, ptr, size);
    if (last > 0 && last < words)
    {
        new[last] = lastWord;
    }
    for (i = 0; i < 3; i++)
    {
        if (i >= words)
        {
            break;
        }
        p[i] = saved[i];
    }
    return new;
}
#else
INCLUDE_ASM("../asm/frontend/nonmatchings/engine/heap", func_8003DD48);
#endif

/* Move the allocation that *a (and *b, *c, *d, which must point to the same
 * one) refer to lower in the heap, and update the pointers. */
s32 func_8003DFE8(void **a, void **b, void **c, void **d)
{
    void *ptr;
    void *moved;

    if (D_80083BDC >= 0 || D_8008374C != 0)
    {
        return 0;
    }
    ptr = *a;
    if (b != NULL)
    {
        if (ptr == NULL)
        {
            ptr = *b;
        }
        else if (ptr != *b)
        {
            return 0;
        }
    }
    if (c != NULL)
    {
        if (ptr == NULL)
        {
            ptr = *c;
        }
        else if (ptr != *c)
        {
            return 0;
        }
    }
    if (d != NULL)
    {
        if (ptr == NULL)
        {
            ptr = *d;
        }
        else if (ptr != *d)
        {
            return 0;
        }
    }
    if (ptr == NULL)
    {
        return 0;
    }
    if ((((u32 *)ptr)[-1] & 0xFF000000) != 0xAA000000)
    {
        return 0;
    }
    moved = func_8003DD48(ptr);
    if (moved == NULL)
    {
        return 0;
    }
    if (a != NULL)
    {
        *a = moved;
    }
    if (b != NULL)
    {
        *b = moved;
    }
    if (c != NULL)
    {
        *c = moved;
    }
    if (d != NULL)
    {
        *d = moved;
    }
    return 1;
}

/* Index of the entry of D_8007950C with `id`, or -1. */
s32 func_8003E140(s32 id)
{
    s32 i;

    for (i = 0; D_8007950C[i].name[0] != 0; i++)
    {
        if (D_8007950C[i].id == id)
        {
            return i;
        }
    }
    return -1;
}
