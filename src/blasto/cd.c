/*
 * cd.c: CD-ROM access and asynchronous file loads.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "cd.h"

Node *D_800CCE34;

s32 D_800CCE38;

s32 D_800CCE28;

s32 D_800CCE2C;

s32 D_800CCE3C;

s32 D_800CDC2C;

void func_80051340(void)
{
    CdInit();
}

FileBuf *func_80051360(char *name)
{
    FileBuf *buf;
    u8 pad[8];

    buf = func_8003C85C(D_800CDC2C);
    buf->unk58 = 0;
    if (CdSearchFile(&buf->file, name) == 0)
    {
        func_8003C8CC(D_800CDC2C, buf);
        D_800CCE38 = -1;
        return 0;
    }
    func_80051440(D_800CCE54, 0x225, D_80034DCC);
    D_800CCE38 = -1;
    return buf;
}

s32 func_800513F0(void)
{
    return D_800CCE34 == 0;
}

s32 func_800513FC(char *name)
{
    CdlFILE f;
    u8 pad[0x40];

    if (CdSearchFile(&f, name) == 0)
    {
        D_800CCE38 = -1;
        return 0;
    }
    return CdPosToInt(&f.pos);
}

void func_80051440(char *file, s32 line, char *func)
{
    while (func_80052A40() != 0 || D_800CCE34 != 0)
    {
        func_800516DC(0);
    }
}

INCLUDE_ASM(BLASTO_ASM "/cd", func_80051488);
INCLUDE_ASM(BLASTO_ASM "/cd", func_80051628);
INCLUDE_ASM(BLASTO_ASM "/cd", func_800516DC);
INCLUDE_ASM(BLASTO_ASM "/cd", func_80051A1C);
INCLUDE_ASM(BLASTO_ASM "/cd", func_80051B88);
INCLUDE_ASM(BLASTO_ASM "/cd", func_80051E0C);

void func_800520AC(s32 a)
{
    void (*fn)(s32, s32);
    s32 t;
    s32 d;
    s32 s;

    func_8007CC08();
    s = a & 0xFF;
    if (s == 2)
    {
        CdReadCallback(0);
        if (D_800CCE34 != 0 && D_800CCE34->unk4 == 5)
        {
            D_800CCE34->unk28 = s;
            D_800CCE3C = -1;
            t = D_800CCE34->unkC + D_800CCE34->unk8->unk5C;
            d = t;
            if (t < 0)
            {
                d = t + 0x7FF;
            }
            fn = D_800CCE34->unk14;
            D_800CCE34->unk40 = t - ((d >> 11) << 11);
            if (fn != 0)
            {
                fn(D_800CCE34->unk2C, D_800CCE34->unk24);
            }
        }
    }
    else
    {
        D_800CCE28 = 1;
        D_800CCE2C = s;
        D_800CCE38 = -1;
        D_800CCE3C = -1;
        D_800CCE34->unk28 = 0;
        CdReadCallback(0);
    }
}

INCLUDE_ASM(BLASTO_ASM "/cd", func_80052188);

void func_800524A0(u8 status, u8 *result)
{
    s32 s;

    func_8007CC08();
    s = status;
    if (s == 2)
    {
        CdSyncCallback(0);
        if (D_800CCE34 != 0)
        {
            D_800CCE34->unk28 = 0;
            D_800CCE34->unk4 = 5;
        }
    }
    else
    {
        D_800CCE28 = 1;
        D_800CCE2C = s;
        D_800CCE38 = -1;
        D_800CCE3C = -1;
        D_800CCE34->unk28 = 0;
        CdSyncCallback(0);
    }
}

void func_80052520(s32 a)
{
    CdlLOC loc;
    u8 res;
    s32 s;

    s = a & 0xFF;
    if (s == 2)
    {
        if (CdSync(1, &res) == s)
        {
            D_800CCE34->unk28 = 1;
            CdSyncCallback(func_800524A0);
            CdIntToPos(D_800CCE38, &loc);
            CdControl(0x15, &loc.minute, &res);
            return;
        }
        D_800CCE34->unk4 = 4;
        D_800CCE34->unk28 = 0;
        return;
    }
    D_800CCE28 = 1;
    D_800CCE2C = s;
    D_800CCE38 = -1;
    D_800CCE3C = -1;
    D_800CCE34->unk28 = 0;
    CdSyncCallback(0);
}

void func_800525E4(u8 *a, s32 b)
{
    u8 res[8];
    CdlLOC loc;
    CdlLOC *pos;
    s32 n;

    n = (b + *(s32 *)((u8 *)D_800CCE34->unk8 + 0x5C)) / 2048;
    if (CdSync(1, res) == 2)
    {
        pos = (CdlLOC *)(a + 0x40);
        if (n + CdPosToInt(pos) != D_800CCE38)
        {
            D_800CCE38 = n + CdPosToInt(pos);
            CdIntToPos(D_800CCE38, &loc);
            CdSyncCallback((CdlCB)func_80052520);
            CdControl(2, &loc.minute, res);
        }
        else
        {
            CdSyncCallback(0);
            func_800524A0(2, 0);
        }
    }
    else
    {
        D_800CCE34->unk28 = 0;
    }
}

void func_800526D0(s32 a, void (*fn)(s32, s32), s32 b, s32 c)
{
    s32 r;

    if (a != 0)
    {
        r = func_80050BAC(a, 0, 0, 1);
        if (r == 0)
        {
            fn(0, b);
            return;
        }
        func_80051B88(r, 0, c, fn, 0, b, 0, 0, 0, D_800CCE54, 0x5EB, 1, 1);
    }
}

void func_80052780(char *a, void (*cb)(s32, s32), s32 b, s32 c, char *d, s32 e, s32 f, s32 g, s32 h)
{
    s32 job;
    s32 size;
    s32 buf;

    if (a != 0)
    {
        job = func_80050BAC((s32)a, 0, 0, 1);
        if (job == 0)
        {
            cb(0, b);
            return;
        }
        size = func_80050B44(job);
        if (g == 0)
        {
            if (f != 0)
            {
                if (D_801F20E0 != 0)
                {
                    buf = func_8009BD2C(size + 0x1000, 1, 1);
                }
                else
                {
                    buf = func_8009BD2C(size + 0x1000, 0, 1);
                }
            }
            else
            {
                if (D_801F20E0 != 0)
                {
                    buf = func_8009BD2C(size, 1, 1);
                }
                else
                {
                    buf = func_8009BD2C(size, 0, 1);
                }
            }
        }
        else
        {
            buf = g;
        }
        func_80051B88(job, 0, size, cb, 0, b, buf, 0, h, d, e, 1, f);
    }
}

void func_800528C8(void)
{
}

void func_800528D0(void)
{
    Node *n;
    Node *prev;
    void (*fn)(s32, s32);

    n = D_800CCE34;
    prev = 0;
    if (n != 0)
    {
        do
        {
            if (n->unk28 == 0)
            {
                if (prev != 0)
                {
                    prev->next = n->next;
                }
                else
                {
                    D_800CCE34 = n->next;
                }
                fn = n->unk1C;
                if (fn != 0)
                {
                    fn(n->unk2C, n->unk24);
                    if (n->unk44 != 0)
                    {
                        func_800512E8((u8 *)n + 8);
                    }
                    func_8009BD9C(n);
                }
            }
            prev = n;
            n = n->next;
        } while (n != 0);
    }
}

s32 func_80052980(void)
{
    script->result = 1;
    return 2;
}

char *func_80052990(s32 a, s32 b)
{
    sprintf(D_800CE008, D_80034DD8, b, a, b);
    return D_800CE008;
}

void func_800529D8(s32 a, s32 b, s32 c)
{
    s32 i;
    Entry24 *p;

    for (i = 0; i < 0x20; i++)
    {
        if (D_801F3CE8[i].unk0 == 0)
        {
            p = &D_801F3CE8[i];
            p->unk0 = (void *)a;
            p->unk4 = b;
            p->unk8 = c;
            p->unk10 = 0;
            p->unkC = 0;
            p->unk14 = 0;
            break;
        }
    }
}

void func_80052A38(s32 *p)
{
    *p = 0;
}

INCLUDE_ASM(BLASTO_ASM "/cd", func_80052A40);

s32 func_80052BB8(void)
{
    s32 i;
    s32 n = 0;

    for (i = 0; i < 32; i++)
    {
        if (D_801F3CE8[i].unk0 != 0)
        {
            n++;
        }
    }
    return n;
}

void func_80052BF8(char *fmt, ...)
{
}

s32 func_80052C10(s32 a)
{
    s32 buf;
    s32 r;

    if (a != 0)
    {
        buf = func_80050BAC(a, 1, 0, 1);
        if (buf != 0)
        {
            r = func_80050B44(buf);
            func_800512E8(&buf);
            return r;
        }
    }
    return 0;
}

s32 func_80052C6C(void)
{
    Node *n;

    for (n = D_800CCE34; n != 0; n = n->next)
    {
        if (n->unk30 != 0)
        {
            return 1;
        }
    }
    return 0;
}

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
INCLUDE_ASM(BLASTO_ASM "/cd", func_80052F70);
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
        sprintf(buf2, D_80034DE8, name);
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
    func_80051B88(job, 0, func_80050B44(job), func_80052F70, 0, (s32)node, 0, 0, d, D_800CCE80, 0xC8, 1, 1);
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
