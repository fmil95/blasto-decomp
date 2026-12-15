/*
 * cdload.c: file load requests and their completion callbacks.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "cd.h"

const char D_80034DE8[] = "Error:Asynch call couldn't open file %s\n";

s32 func_80052CA4(void)
{
    return 2;
}

s32 func_80052CAC(u8 *a)
{
    u8 *n;

    if ((u8 *)D_800CDC9C == a)
    {
        return 1;
    }
    for (n = *(u8 **)((u8 *)D_800CDC9C + 0x48); n != 0; n = *(u8 **)(n + 0x1C))
    {
        if (n == a)
        {
            return 1;
        }
    }
    for (n = D_800CDC6C; n != 0; n = NEXT14(n))
    {
        if (n == a)
        {
            return 1;
        }
    }
    for (n = D_800CD228; n != 0; n = NEXT14(n))
    {
        if (n == a)
        {
            return 1;
        }
    }
    for (n = D_800CCC74; n != 0; n = NEXT14(n))
    {
        if (n == a)
        {
            return 1;
        }
    }
    for (n = *(u8 **)((u8 *)D_800CDC9C + 0x50); n != 0; n = NEXT14(n))
    {
        if (n == a)
        {
            return 1;
        }
    }
    return 0;
}

void func_80052DB4(u8 *data, LoadReq *req, LoadJob *job)
{
    void (*fn)();
    u8 *owner;
    u8 *ent;
    s32 offset;
    char *name;
    s32 tag;

    if (req == 0)
    {
        if (job->unkC == 0)
        {
            func_8009BD9C(data);
            D_800CCE0C--;
        }
        return;
    }
    name = req->name;
    owner = req->owner;
    fn = req->fn;
    tag = req->tag;
    offset = req->offset;
    if (func_8003DEC4(name) != 0)
    {
        func_80063528(owner, 1, 0);
        goto fail;
    }
    ent = func_80054A9C(name);
    if (D_800CCE0C != 0)
    {
        job->unkC = 1;
        return;
    }
    func_8003C8CC(D_800CCE08, req);
    if (ent != 0)
    {
        ent[9] = 2;
    }
    if (func_80052CAC(owner) != 0 && owner[0x13] == tag)
    {
        fn(data + offset, name);
        func_80063528(owner, 1, 0);
        job->unkC = 2;
        job->unk8 = 0;
    }
    else
    {
        if (ent != 0)
        {
            ent[9] = 0;
        }
fail:
        do
        {
            func_8009BD9C(data);
            func_8009BD9C(name);
            owner[0x13] = 0;
        } while (0);
        return;
    }
    D_800CCE0C++;
    owner[0x13] = 0;
    func_8009BD9C(name);
    job->unk8 = 0;
}
void func_80052F70(s32 a, s32 *b)
{
    b[5] = 0;
    if (D_800CCE34 != NULL)
    {
        b[5] = D_800CCE34->unk40;
        b[4] = *(s32 *)D_800CCE34;
    }
    func_800529D8(func_80052DB4, a, (s32)b);
}
extern void func_8009BEA4(char *a);

void func_80052FC8(s32 name, u8 *a, char *b, s32 c, s32 d)
{
    char buf[0x50];
    char buf2[0x80];
    s32 job;
    s32 *node;
    char *copy;

    if (name == 0)
    {
        return;
    }
    sprintf(buf, D_800CCE7C, name);
    job = func_80050BAC((s32)buf, 0, 0, 1);
    if (job == 0)
    {
        sprintf(buf2, (char *)D_80034DE8, name);
        func_8009BEA4(buf2);
        return;
    }
    node = (s32 *)func_8003C85C(D_800CCE08);
    node[0] = (s32)a;
    node[1] = c;
    copy = (char *)func_8009BD2C(strlen(b) + 1, 1, 1);
    strcpy(copy, b);
    node[2] = (s32)copy;
    func_80050B44(job);
    a[0x13] = D_800CCE6C;
    D_800CCE1C = *(s32 *)((u8 *)D_800CDC9C + 0x60);
    func_80051B88(job, 0, func_80050B44(job), (void (*)(s32, s32))func_80052F70, 0, (s32)node, 0, 0, d, D_800CCE80,
                  0xC8, 1, 1);
    D_800CCE6C++;
    if (D_800CCE6C == 0x100)
    {
        D_800CCE6C = 1;
    }
    func_800516DC(0);
}

void func_80053180(Script *s)
{
}

s32 func_80053188(void)
{
    return 2;
}

s32 func_80053190(void)
{
    return 2;
}

void func_80053198(Chain *c0, s32 inc)
{
    s16 v;
    Chain *c = c0;
    if (c != 0)
    {
        do
        {
            if (inc != 0)
            {
                c->unk32++;
            }
            else
            {
                v = c->unk32 - 1;
                c->unk32 = v;
                if (v < 0)
                {
                    c->unk32 = 0;
                }
            }
            if (c->child != 0)
            {
                func_80053198(c->child, inc);
            }
            c = c->next;
        } while (c != 0);
    }
}

s32 func_80053230(void)
{
    func_80053198((Chain *)((s32 *)D_800CDC64)[-4], ARG(0));
    return 2;
}

s32 func_80053264(void)
{
    return 2;
}

Tree *func_8005326C(Tree *head, Tree *target)
{
    Tree *t = head;
    Tree *r;

    while (t != 0)
    {
        if (t == target)
        {
            return t;
        }
        if (t->child != 0)
        {
            r = func_8005326C(t->child, target);
            if (r != 0)
            {
                return r;
            }
        }
        t = t->next;
    }
    return 0;
}

s32 func_800532DC(void)
{
    func_80053180(script);
    return 2;
}

s32 func_800532FC(void)
{
    script->result = (s32)func_8005326C(D_800CDC9C->unk44, (Tree *)((u8 *)D_800CDC64 - 0x10));
    return 2;
}

s32 func_80053334(void)
{
    script->result = func_8005326C(D_800CDC9C->unk44, (Tree *)((u8 *)D_800CDC64 - 0x10)) == 0;
    return 2;
}

s32 func_80053370(void)
{
    script->result = D_800CDC64->entries[ARG(0)].b12;
    return 2;
}

s32 func_800533A8(void)
{
    script->result = D_800CDC64->entries[ARG(0)].b13;
    return 2;
}

s32 func_800533E0(void)
{
    script->result = D_800CDC64->entries[ARG(0)].b10;
    return 2;
}

s32 func_80053418(void)
{
    script->result = D_800CDC64->entries[ARG(0)].b11;
    return 2;
}

s32 func_80053450(void)
{
    script->result = (D_800CDC64->entries[ARG(0)].flags >> 20) & 0xF;
    return 2;
}

s32 func_80053490(void)
{
    script->result = D_800CDC64->entries[ARG(0)].flags & 0x3FF;
    return 2;
}

s32 func_800534CC(void)
{
    script->result = (D_800CDC64->entries[ARG(0)].flags >> 10) & 0x3FF;
    return 2;
}

s32 func_8005350C(void)
{
    script->result = D_800CDC64->entries[ARG(0)].unk18;
    return 2;
}

s32 func_80053544(void)
{
    return 2;
}

s32 func_8005354C(void)
{
    return 2;
}

s32 func_80053554(void)
{
    return 2;
}

s32 func_8005355C(void)
{
    return 2;
}

s32 func_80053564(void)
{
    return 2;
}

s32 func_8005356C(void)
{
    return 2;
}

s32 func_80053574(void)
{
    return 2;
}

s32 func_8005357C(void)
{
    return 2;
}

s32 func_80053584(void)
{
    return 2;
}

s32 func_8005358C(void)
{
    return 2;
}

s32 func_80053594(void)
{
    return 2;
}

s32 func_8005359C(void)
{
    return 2;
}

s32 func_800535A4(void)
{
    return 2;
}

s32 func_800535AC(void)
{
    return 2;
}

s32 func_800535B4(void)
{
    return 2;
}

s32 func_800535BC(void)
{
    return 2;
}

s32 func_800535C4(void)
{
    return 2;
}

s32 func_800535CC(void)
{
    return 2;
}

s32 func_800535D4(void)
{
    return 2;
}

s32 func_800535DC(void)
{
    return 2;
}

s32 func_800535E4(void)
{
    return 2;
}

s32 func_800535EC(void)
{
    return 2;
}

void func_800535F4(void)
{
}
