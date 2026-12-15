/*
 * filename.c: level file name building and file load error messages.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "filename.h"

const char D_80034D80[] = "LEVEL1\\MOVIES";
const char D_80034D90[] = "BLASTO.DAT";
const char D_80034D9C[] = "BLASTO.LFS";
const char D_80034DA8[] = "File %s of size 0 tried to load!\n";

void *D_800CCE48;

void *D_800CCE50;

s32 D_800CCDEC;

s32 D_800CCDF8;

Pool *D_800CDC2C;

s32 func_80050BAC(char *name, s32 a, s32 b, s32 c)
{
    char buf[0x40];
    u8 *n;
    FileHandle *e;
    u32 i;
    char *p;
    s32 size;

    if (strncmp(name, (char *)D_80034D80, 12) != 0 && strcmp(name, D_80034D90) != 0 && strcmp(name, D_80034D9C) != 0)
    {
        strcpy(buf, name);
        n = (u8 *)func_800988E4(buf);
        if (n == NULL)
        {
            return 0;
        }
        e = (FileHandle *)func_80050B50();
        strcpy(e->name, buf);
        e->file.size = *(s32 *)(n + 0x14);
        size = *(s32 *)(n + 0x10);
        e->unk58 = 0;
        e->unk5C = size;
        return (s32)e;
    }
    sprintf(buf, D_800CCE40, name);
    for (i = 0, p = buf; i < strlen(buf); i++, p++)
    {
        *p = toupper(*p);
    }
    strcat(buf, D_800CCE44);
    e = (FileHandle *)func_80051360(buf);
    strcpy(e->name, name);
    if ((u32)((u8 *)e + 1) < 2)
    {
        return 0;
    }
    e->unk58 = 0;
    e->unk5C = 0;
    D_800CCDEC++;
    return (s32)e;
}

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
        sprintf(msg, (char *)D_80034DA8, name);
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

void func_80050FF8(char *name, s32 a1, s32 a2, s32 a3, s32 *out, s32 h)
{
    char buf[0x40];
    s32 handle;

    *out = 0;
    if (name == 0 || (sprintf(buf, D_800CCE4C, name), handle = func_80050BAC(buf, 0, 0, 1)) == 0)
    {
        *out = -1;
    }
    else
    {
        func_80051B88(handle, a2, a3, func_80050FE4, 0, out, a1, 0, h, D_800CCE54, 0x1AE, 1, 0);
        func_800516DC(0);
    }
}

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

u8 *D_800CCE34;

void func_80051130(s32 a0, s32 *a1)
{
    func_8009BC28(a1[0], a0 + *(s32 *)(D_800CCE34 + 0x40), a1[1]);
}
s32 D_800CCE08;

void func_80051168(s32 h, void *p, s32 size)
{
    s32 *item;
    void *tmp;

    if (p == 0)
    {
        return;
    }
    func_80051440(D_800CCE54, 0x1D6, D_800CCE5C);
    if (func_8009B56C() < size + 0x2000)
    {
        func_80051B88(h, -1, size, 0, 0, 0, (s32)p, 0, 0, D_800CCE54, 0x1DA, 0, 0);
        func_80051440(D_800CCE54, 0x1DB, D_800CCE5C);
        return;
    }
    tmp = func_8009BD2C(size + 0x1000, 0, 1);
    item = func_8003C85C(D_800CCE08);
    item[0] = (s32)p;
    item[1] = size;
    func_80051B88(h, -1, size, func_80051130, 0, item, (s32)tmp, 0, 0, D_800CCE54, 0x1E8, 0, 1);
    while (D_800CCE34 != 0)
    {
        func_800516DC(0);
    }
    func_8009BD9C(tmp);
    func_8003C8CC((Pool *)D_800CCE08, (PoolItem *)item);
}

void func_800512E8(s32 *p)
{
    if (p != NULL && *p != 0)
    {
        D_800CCDEC--;
        func_8003C8CC(D_800CDC2C, (void *)*p);
        *p = 0;
    }
}
