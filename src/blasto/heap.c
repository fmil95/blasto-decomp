/*
 * heap.c: heap, debug messages and fatal errors.
 */

#include "include_asm.h"
#include "heap.h"

const char D_800361BC[] = "Heap size is too large - change main.h!\n";
const char D_800361E8[] = "NewMalloc almost ran out of space allocating %d, largest block %d";
const char D_8003622C[] = "NewMalloc ran out of space trying %d, largest block %d, total free %d";
const char D_80036274[] = "MALLOC Block %d %d available wanted %d\n";
const char D_8003629C[] = "Frame %d, FATAL ERROR :%s\n";
const char D_800362B8[] = "FATAL ERROR :%s\n";
const char D_800362CC[] = "Frame %d MESSAGE %s\n";
const char D_800362E4[] = "MESSAGE %s\n";

Block *D_800CDCF8;

s32 D_800CD8D8;

s32 D_800CD8F0;

void func_8009B398(void)
{
}

void func_8009B3A0(void)
{
}

void func_8009B3A8(Block *b, u32 size)
{
    D_800CDCF8 = b;
    b->next = 0;
    b->prev = 0;
    b->size = size;
    D_800CD8D8 = 0;
#ifndef PLATFORM_PC
    /* The PS1 data running into the stack at the top of RAM. */
    if ((u32)D_801FCA98 > 0x801FCFFF)
    {
        func_8009BEA4((char *)D_800361BC);
    }
#endif
}

void func_8009B400(void)
{
}

s32 func_8009B408(void)
{
    Block *a;
    Block *b;
    s32 merged;
    s32 any = 0;

    do
    {
        merged = 0;
        for (a = D_800CDCF8; a != 0; a = a->next)
        {
            for (b = D_800CDCF8; b != 0; b = b->next)
            {
                if (b == a)
                {
                    continue;
                }
                if ((u8 *)b + b->size == (u8 *)a)
                {
                    b->size += a->size;
                    if (a->next != 0)
                    {
                        a->next->prev = a->prev;
                    }
                    if (a->prev != 0)
                    {
                        a->prev->next = a->next;
                    }
                    else
                    {
                        D_800CDCF8 = a->next;
                    }
                    merged = 1;
                    break;
                }
                if ((u8 *)a + a->size == (u8 *)b)
                {
                    a->size += b->size;
                    if (b->next != 0)
                    {
                        b->next->prev = b->prev;
                    }
                    if (b->prev != 0)
                    {
                        b->prev->next = b->next;
                    }
                    else
                    {
                        D_800CDCF8 = b->next;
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

u32 func_8009B540(void)
{
    u32 total = 0;
    Block *b;
    for (b = D_800CDCF8; b != 0; b = b->next)
    {
        total += b->size;
    }
    return total;
}

u32 func_8009B56C(void)
{
    u32 max = 0;
    Block *b;
    for (b = D_800CDCF8; b != 0; b = b->next)
    {
        if (max < b->size)
        {
            max = b->size;
        }
    }
    return max;
}

u32 func_8009B5AC(void)
{
    Block *b;
    u32 second;
    u32 largest;

    second = (u8)D_800CD8D8 >> 8;
    largest = second;
    for (b = D_800CDCF8; b != 0; b = b->next)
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

void func_8009B604(void *ptr)
{
    Block *block = (Block *)((u32 *)ptr - 1);
    Block *b;
    Block *c;
    u32 header;
    u32 size;

    D_800CD8F0--;
    header = *(u32 *)block;
    *(u32 *)block = 0;
    if ((header & 0xFF000000) != 0xAA000000)
    {
        func_8009B3A0();
        return;
    }
    size = header & 0xFFFFFF;
    if (D_800CDCF8 == 0)
    {
        block->size = size;
        block->next = 0;
        block->prev = 0;
        D_800CDCF8 = block;
        return;
    }
    for (b = D_800CDCF8; b != 0; b = b->next)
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
            if (b->next != 0)
            {
                b->next->prev = b;
            }
            if (b->prev != 0)
            {
                b->prev->next = b;
            }
            else
            {
                D_800CDCF8 = b;
            }
            break;
        }
    }
    if (b == 0)
    {
        b = block;
        b->size = size;
        b->next = D_800CDCF8;
        if (D_800CDCF8 != 0)
        {
            D_800CDCF8->prev = b;
        }
        b->prev = 0;
        D_800CDCF8 = b;
        b->size = size;
        return;
    }
    for (c = D_800CDCF8; c != 0; c = c->next)
    {
        if (c == b)
        {
            continue;
        }
        if ((u8 *)c + c->size == (u8 *)b)
        {
            c->size += b->size;
            if (b->next != 0)
            {
                b->next->prev = b->prev;
            }
            if (b->prev != 0)
            {
                b->prev->next = b->next;
            }
            else
            {
                D_800CDCF8 = b->next;
            }
            break;
        }
        if ((u8 *)b + b->size == (u8 *)c)
        {
            b->size += c->size;
            if (c->next != 0)
            {
                c->next->prev = c->prev;
            }
            if (c->prev != 0)
            {
                c->prev->next = c->next;
            }
            else
            {
                D_800CDCF8 = c->next;
            }
            break;
        }
    }
    if (c == 0)
    {
        return;
    }
    for (c = D_800CDCF8; c != 0; c = c->next)
    {
        if (c == b)
        {
            continue;
        }
        if ((u8 *)c + c->size == (u8 *)b)
        {
            c->size += b->size;
            if (b->next != 0)
            {
                b->next->prev = b->prev;
            }
            if (b->prev != 0)
            {
                b->prev->next = b->next;
            }
            else
            {
                D_800CDCF8 = b->next;
            }
            break;
        }
        if ((u8 *)b + b->size == (u8 *)c)
        {
            b->size += c->size;
            if (c->next != 0)
            {
                c->next->prev = c->prev;
            }
            if (c->prev != 0)
            {
                c->prev->next = c->next;
            }
            else
            {
                D_800CDCF8 = c->next;
            }
            break;
        }
    }
}

void *func_8009B950(u32 size, s32 fromLargest)
{
    char text[0x80];
    u32 request;
    Block *block = 0;
    Block *b;
    u32 largestSize;
    Block *largest;
    u32 topAddr;
    Block *top;

    request = size;
    size = (request + 7) & ~3;
    D_800CD8F0++;
    if (size < 12)
    {
        size = 12;
    }
    topAddr = 0;
    largestSize = 0;
    largest = 0;
    top = 0;
    for (b = D_800CDCF8; b != 0; b = b->next)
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
        if (largest != 0)
        {
            block = largest;
            if (block->size - size >= 12)
            {
                b = (Block *)((u8 *)block + size);
                b->prev = block->prev;
                b->next = block->next;
                b->size = block->size - size;
                if (b->next != 0)
                {
                    b->next->prev = b;
                }
                if (b->prev != 0)
                {
                    b->prev->next = b;
                }
                else
                {
                    D_800CDCF8 = b;
                }
            }
            else
            {
                size = block->size;
                if (b->next != 0)
                {
                    block->next->prev = block->prev;
                }
                if (b->prev != 0)
                {
                    block->prev->next = block->next;
                }
                else
                {
                    D_800CDCF8 = block->next;
                }
            }
        }
    }
    else if (top != 0)
    {
        b = top;
        if (b->size - size >= 12)
        {
            b->size -= size;
            block = (Block *)((u8 *)b + b->size);
        }
        else
        {
            block = b;
            size = b->size;
            if (block->next != 0)
            {
                block->next->prev = block->prev;
            }
            if (block->prev != 0)
            {
                block->prev->next = block->next;
            }
            else
            {
                D_800CDCF8 = block->next;
            }
        }
    }
    if (block != 0)
    {
        *(u32 *)block = size | 0xAA000000;
        block = (Block *)((u32 *)block + 1);
    }
    else
    {
        if (func_8009B408())
        {
            sprintf(text, (char *)D_800361E8, size, func_8009B56C());
            func_8009BF14(text);
            return func_8009B950(request, fromLargest);
        }
        sprintf(text, (char *)D_8003622C, size, func_8009B56C(), func_8009B540());
        func_8009BEA4(text);
        sprintf(text, (char *)D_80036274, func_8009B56C(), func_8009B540(), size);
        func_8009BEA4(text);
    }
    return block;
}

void func_8009BC28(void *dst, void *src, s32 size)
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

void func_8009BD24(void)
{
}

void *func_8009BD2C(u32 size, s32 b, s32 clear)
{
    void *ptr = func_8009B950(size, b);

    if (ptr == 0)
    {
        func_8009B3A0();
        return 0;
    }
    if (clear)
    {
        func_800A67A4(ptr, 0, size);
    }
    return ptr;
}

void func_8009BD9C(void *ptr)
{
    if (ptr != 0)
    {
        func_8009B604(ptr);
    }
}

void *func_8009BDC0(u32 count, u32 size)
{
    return func_8009BD2C(count * size, 0, 1);
}

void *func_8009BDEC(void *ptr, u32 size)
{
    u32 old = 0;
    u32 aligned = (size + 3) & ~3;
    void *new;

    if (ptr != 0)
    {
        old = ((u32 *)ptr)[-1];
    }
    old &= 0xFFFFFF;
    old -= 4;
    if (old == aligned)
    {
        return ptr;
    }
    new = func_8009BD2C(aligned, 0, 1);
    if (old < aligned)
    {
        func_8009BC28(new, ptr, old);
    }
    else
    {
        func_8009BC28(new, ptr, aligned);
    }
    func_8009BD9C(ptr);
    return new;
}

void func_8009BEA4(char *a0)
{
    char buf[0x100];

    D_800CDC9C->unk122 = 1;
    if (D_800CDC9C != 0)
    {
        sprintf(buf, (char *)D_8003629C, D_800CDC9C->frame, a0);
    }
    else
    {
        sprintf(buf, (char *)D_800362B8, a0);
    }
    func_8009B3A0();
    *(s32 *)-1 = 0x63;
}

void func_8009BF14(char *a0)
{
    char buf[0x100];
    s32 saved = D_800CDC9C->unk122;

    if (D_800CDC9C != 0)
    {
        if (D_800CDC9C->unk166 != 0)
        {
            return;
        }
        sprintf(buf, (char *)D_800362CC, D_800CDC9C->frame, a0);
    }
    else
    {
        sprintf(buf, (char *)D_800362E4, a0);
    }
    D_800CDC9C->unk122 = 1;
    func_8009B3A0();
    D_800CDC9C->unk122 = saved;
}

void *func_8009BFAC(void *ptr)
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
    Block *best;
    Block *b;

    if (D_800CDC9C->frame < 20)
    {
        return 0;
    }
    D_800CD8F0++;
    size = *((u32 *)ptr - 1);
    size &= 0xFFFFFF;
    size -= 4;
    needed = (size + 7) & ~3;
    if (needed < 12)
    {
        needed = 12;
    }
    best = 0;
    adjacent = 0;
    for (b = D_800CDCF8; b != 0; b = b->next)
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
    if (best == 0 || (u8 *)best < (u8 *)ptr)
    {
        return 0;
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
            if (((Block *)new)->next != 0)
            {
                ((Block *)new)->next->prev = ((Block *)new)->prev;
            }
            if (((Block *)new)->prev != 0)
            {
                ((Block *)new)->prev->next = ((Block *)new)->next;
            }
            else
            {
                D_800CDCF8 = ((Block *)new)->next;
            }
        }
        *new ++ = needed | 0xAA000000;
        func_8009BC28(new, ptr, size);
        func_8009BD9C(ptr);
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
    func_8009BD9C(ptr);
    new = func_8009BD2C(size, 0, 0);
    p = new;
    memmove((u8 *)new, ptr, size);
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

s32 func_8009C24C(void **a, void **b, void **c, void **d)
{
    void *ptr;
    void *moved;

    if (D_800CDC4C >= 0 || D_800CCFC8 != 0)
    {
        return 0;
    }
    ptr = *a;
    if (b != 0)
    {
        if (ptr == 0)
        {
            ptr = *b;
        }
        else if (ptr != *b)
        {
            return 0;
        }
    }
    if (c != 0)
    {
        if (ptr == 0)
        {
            ptr = *c;
        }
        else if (ptr != *c)
        {
            return 0;
        }
    }
    if (d != 0)
    {
        if (ptr == 0)
        {
            ptr = *d;
        }
        else if (ptr != *d)
        {
            return 0;
        }
    }
    if (ptr == 0)
    {
        return 0;
    }
    if ((((u32 *)ptr)[-1] & 0xFF000000) != 0xAA000000)
    {
        return 0;
    }
    moved = func_8009BFAC(ptr);
    if (moved == 0)
    {
        return 0;
    }
    if (a != 0)
    {
        *a = moved;
    }
    if (b != 0)
    {
        *b = moved;
    }
    if (c != 0)
    {
        *c = moved;
    }
    if (d != 0)
    {
        *d = moved;
    }
    return 1;
}

void func_8009C3A4(void)
{
}
