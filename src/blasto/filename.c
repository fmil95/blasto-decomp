/*
 * filename.c: level file name building and file load error messages.
 */

#include "include_asm.h"
#include "filename.h"

void *D_800CCE48;

void *D_800CCE50;

s32 D_800CCDEC;

s32 D_800CCDF8;

Pool *D_800CDC2C;

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/filename", func_80050BAC);

void *func_80050D18(char *name, s32 size)
{
    char buf[0x40];
    s32 h;
    void *p;

    if (D_800CCE48 != NULL)
    {
        func_8009BD9C(D_800CCE48);
    }
    D_800CCE48 = NULL;
    if (name != NULL)
    {
        sprintf(buf, D_800CCE4C, name);
        h = func_80050BAC(buf, 0, 0, 1);
        if (h != 0)
        {
            p = func_8009BD2C(size, 1, 1);
            D_800CCE48 = p;
            func_80051168(h, p, size);
            func_800512E8(&h);
            return D_800CCE48;
        }
    }
    return NULL;
}

void *func_80050DCC(char *name, void *b)
{
    char buf[0x50];
    s32 h;

    if (name != NULL)
    {
        sprintf(buf, D_800CCE4C, name);
        h = func_80050BAC(buf, 0, 0, 1);
        if (h != 0)
        {
            func_80051168(h, b, func_80050B44((u8 *)h));
            func_800512E8(&h);
            return b;
        }
    }
    return NULL;
}

void *func_80050E50(char *name)
{
    char buf[0x50];
    s32 h;
    s32 size;
    void *p;

    if (D_800CCE50 != NULL)
    {
        func_8009BD9C(D_800CCE50);
    }
    D_800CCE50 = NULL;
    if (name != NULL)
    {
        sprintf(buf, D_800CCE4C, name);
        h = func_80050BAC(buf, 0, 0, 1);
        if (h != 0)
        {
            size = func_80050B44((u8 *)h);
            p = func_8009BD2C(size, 1, 1);
            D_800CCE50 = p;
            func_80051168(h, p, size);
            func_800512E8(&h);
            return D_800CCE50;
        }
    }
    return NULL;
}

void *func_80050F08(char *name)
{
    char buf[0x40];
    char msg[0x40];
    s32 h;
    s32 size;
    void *p;

    if (name == NULL)
    {
        return NULL;
    }
    sprintf(buf, D_800CCE4C, name);
    h = func_80050BAC(buf, 0, 0, 1);
    if (h == 0)
    {
        D_800CCDF8 = 0;
        return NULL;
    }
    size = func_80050B44((u8 *)h);
    if (size == 0)
    {
        sprintf(msg, D_80034DA8, name);
        func_8009BEA4(msg);
    }
    D_800CCDF8 = size;
    p = func_8009BDC0(size, 1);
    func_80051168(h, p, size);
    func_800512E8(&h);
    return p;
}

void func_80050FE4(s32 a, s32 *out)
{
    *out = a ? 1 : -1;
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/filename", func_80050FF8);

void func_800510E4(s32 a, s32 *p)
{
    s32 dst = p[1];
    s32 len = p[2];

    if (a != 0)
    {
        func_8009BC28(dst, a, len);
    }
    p[0] = 0;
    func_8009BD9C(p);
}

INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/filename", func_80051130);
INCLUDE_ASM("../asm/blasto/nonmatchings/blasto/filename", func_80051168);

void func_800512E8(s32 *p)
{
    if (p != NULL && *p != 0)
    {
        D_800CCDEC--;
        func_8003C8CC(D_800CDC2C, (void *)*p);
        *p = 0;
    }
}
