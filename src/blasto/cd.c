/*
 * cd.c: CD-ROM access and asynchronous file loads.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "cd.h"

const char D_80034DCC[] = "CDOpenFile";
const char D_80034DD8[] = "LEVEL1\\%s\\%s.%s";

Node *D_800CCE34;

s32 D_800CCE38;

s32 D_800CCE28;

s32 D_800CCE2C;

s32 D_800CCE3C;

s32 D_800CCE00;

s32 D_800CCDFC;

s32 D_800CCE68;

s32 D_800CCE30;

s32 D_800CDC2C;

s32 D_800CCE04;

s32 D_800CCE6C;

s32 D_800CCE64;

Ctx *D_800CDC9C;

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
    func_80051440(D_800CCE54, 0x225, (char *)D_80034DCC);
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

void func_80051488(void)
{
    Node *best;
    Node *prev = NULL;
    Node *bestPrev = NULL;
    Node *p;
    Node *old;
    s32 bestPri;
    s32 pri;

    best = D_800CCE34;
    old = best;
    if (best == NULL)
    {
        return;
    }
    best = best->next;
    func_8003C8CC(D_800CCE04, old);
    D_800CCE34 = best;
    if (best == NULL)
    {
        return;
    }
    bestPri = 0;
    for (p = best; p != NULL; p = p->next)
    {
        pri = 0;
        if (p->unk20 > 0)
        {
            if (p != D_800CCE34)
            {
                pri = p->unk20;
                if (pri < bestPri)
                {
                    goto next;
                }
            }
            bestPri = pri;
            best = p;
            bestPrev = prev;
        }
next:
        if (p->unk20 < 0)
        {
            if (p != D_800CCE34)
            {
                pri = ((s32(*)(s32, s32))p->unk20)(0, p->unk24);
                if (pri < bestPri)
                {
                    goto skip;
                }
            }
            bestPri = pri;
            best = p;
            bestPrev = prev;
        }
skip:
        prev = p;
    }
    if (best != D_800CCE34)
    {
        if (bestPrev != NULL)
        {
            bestPrev->next = best->next;
        }
        best->next = D_800CCE34;
        D_800CCE34 = best;
    }
    if (D_800CCE34 != NULL && D_800CCE34->unk30 == 0 && D_800CCE34->unk10 != 0)
    {
        if (D_800CCE34->unk3C != 0)
        {
            D_800CCE34->unk30 = func_8009BD2C(D_800CCE34->unk10 + 0x1000, 0, 1);
        }
        else
        {
            D_800CCE34->unk30 = func_8009BD2C(D_800CCE34->unk10, 0, 1);
        }
        D_800CCE34->unk2C = D_800CCE34->unk30;
    }
}
void func_80051628(void)
{
    Node *next = D_800CCE34->next;
    s32 cur = D_800CCE34->unk2C;

    func_8009BC28(D_800CCE34, (u8 *)D_800CCE34 + 0x48, 0x48);
    D_800CCE34->next = next;
    D_800CCE34->unk2C = cur;
    D_800CCE34->unk30 = cur;
    if (D_800CDC9C != NULL)
    {
        if (D_800CDC9C->unk60 < D_800CCE64 + 90)
        {
            CdInit();
        }
        D_800CCE64 = D_800CDC9C->unk60;
    }
    else
    {
        CdInit();
    }
    D_800CCE38 = -1;
    D_800CCE3C = -1;
    D_800CCE28 = 0;
    D_800CCE34->unk28 = 0;
}
void func_800516DC(s32 a)
{
    u8 unused[0x40];
    u8 res[8];
    CdlLOC loc;
    Node *n;

    for (n = D_800CCE34; n != NULL; n = n->next)
    {
    }
    if (D_800CCE28 != 0)
    {
        func_80051628();
    }
    if (func_80097FE0() && D_800CDC9C->unk60 - D_800CCE68 < 900)
    {
        goto reset;
    }
    if (func_80097FEC() && D_800CCE34 != NULL)
    {
        if (func_80097FE0() && D_800CDC9C->unk328 != 0)
        {
            return;
        }
        func_80097E00();
reset:
        D_800CCE38 = -1;
        D_800CCE3C = -1;
        return;
    }
    D_800CCE68 = D_800CDC9C->unk60;
    for (;;)
    {
        if (D_800CCE34 == NULL)
        {
            return;
        }
        if (D_800CCE34->unk28 == 0 && D_800CCE34->unk4 == 2)
        {
            for (;;)
            {
                if (D_800CCE34 == NULL)
                {
                    return;
                }
                if (D_800CCE34->unk18 == 0)
                {
                    break;
                }
                if (((s32(*)(s32, s32))D_800CCE34->unk18)(D_800CCE34->unk30, D_800CCE34->unk24) == 0)
                {
                    break;
                }
                func_80051488();
            }
        }
        if (D_800CCE34->unk28 == 1)
        {
            return;
        }
        if (D_800CCE34->unk28 != 2)
        {
            break;
        }
        if (D_800CCE34->unk44 != 0)
        {
            func_800512E8(&D_800CCE34->unk8);
        }
        func_80051488();
    }
    if (D_800CCE34->unk28 == 0 && D_800CCE34->unk4 == 2 && D_800CDC9C->unk60 >= 0x15 && !func_80052BB8() &&
        !func_80052C6C() && func_8009B56C() <= 0xFDE7)
    {
        return;
    }
    D_800CCE34->unk28 = 1;
    switch (D_800CCE34->unk4)
    {
        default:
            D_800CCE30 = 1;
            D_800CCE34->unk28 = 2;
            func_800516DC(0);
            return;
        case 5:
        case 6:
        case 7:
            if (CdSync(1, res) == CdlComplete)
            {
                func_80052188();
                return;
            }
            break;
        case 2:
            func_800525E4((u8 *)D_800CCE34->unk8, D_800CCE34->unkC, 1);
            return;
        case 4:
            if (CdSync(1, res) == CdlComplete)
            {
                CdSyncCallback((CdlCB)func_800524A0);
                CdIntToPos(D_800CCE38, &loc);
                CdControl(CdlSeekL, (u_char *)&loc, res);
                return;
            }
            break;
    }
    D_800CCE34->unk28 = 0;
}
Node *func_80051A1C(s32 a, s32 b, s32 c, s32 size, s32 e, s32 f, s32 g, s32 buf, s32 cur, s32 h, s32 i, s32 j, s32 k,
                    s32 l, s32 align)
{
    Node *node;
    Node *p;

    EnterCriticalSection();
    node = func_8003C85C(D_800CCE04);
    if (D_800CCE34 == NULL)
    {
        D_800CCE34 = node;
        if (buf == 0)
        {
            if (align)
            {
                buf = func_8009BD2C(size + 0x1000, 0, 1);
            }
            else
            {
                buf = func_8009BD2C(size, 0, 1);
            }
            cur = buf;
        }
    }
    else
    {
        p = D_800CCE34;
        while (p->next != NULL)
        {
            p = p->next;
        }
        p->next = node;
    }
    node->next = NULL;
    node->unk4 = a;
    node->unk8 = (NodeSrc *)b;
    node->unkC = c;
    node->unk10 = size;
    node->unk14 = (void (*)(s32, s32))e;
    node->unk18 = f;
    node->unk1C = (void (*)(s32, s32))h;
    node->unk20 = i;
    node->unk24 = g;
    node->unk28 = 0;
    node->unk30 = buf;
    node->unk2C = cur;
    node->unk38 = 0;
    node->unk3C = align;
    node->unk44 = l;
    node->id = D_800CCE6C;
    func_8009BC28((s32)node + 0x48, (s32)node, 0x48);
    ExitCriticalSection();
    func_800516DC(0);
    return node;
}
s32 func_80051B88(s32 fh, s32 off, s32 size, void (*fn)(s32, s32), s32 d, s32 e, s32 buf, s32 g, s32 h, char *name,
                  s32 line, s32 close, s32 align)
{
    s32 cur;
    s32 ofs;
    s32 n;
    s32 p;
    s32 sec;
    s32 end;

    if (fh == 0)
    {
        *(s32 *)-1 = 0;
    }
    if (off == -1)
    {
        off = ((FileBuf *)fh)->unk58;
    }
    cur = buf;
    if (size == 0)
    {
        for (;;)
        {
        }
    }
    if (CdPosToInt(&((FileBuf *)fh)->file.pos) + (off + ((FileBuf *)fh)->unk5C) / 2048 == D_800CCE3C)
    {
        if (cur == 0)
        {
            if (align)
            {
                buf = func_8009BD2C(size + 0x1000, 0, 1);
            }
            else
            {
                buf = func_8009BD2C(size, 0, 1);
            }
            cur = buf;
        }
        p = off + ((FileBuf *)fh)->unk5C;
        ofs = p / 2048;
        sec = ofs;
        ofs = p - sec * 2048;
        p += size;
        if (sec != (p - 1) / 2048)
        {
            end = 0x800;
        }
        else
        {
            end = ofs + size;
        }
        n = end - ofs;
        func_8009BC28(buf, D_801F20E0 + ofs, n);
        if ((off + ((FileBuf *)fh)->unk5C) / 2048 == (off + ((FileBuf *)fh)->unk5C + size - 1) / 2048)
        {
            if (fn != NULL)
            {
                fn(cur, e);
            }
            ((FileBuf *)fh)->unk58 += size;
            if (close != 0)
            {
                func_800512E8(&fh);
            }
            return 0;
        }
        buf += n;
        off += n;
        size -= n;
    }
    func_80051A1C(2, fh, off, size, (s32)fn, d, e, buf, cur, g, h, (s32)name, line, close, align);
    func_800516DC(0);
    return 0;
}
#ifdef NON_MATCHING
/* CdReadCallback handler: runs the streaming state machine. Only one
 * instruction is out of place: case 7 loads the copy's destination before the
 * source address, the original after it. */
void func_80051E0C(u8 arg, u8 *result)
{
    CdlLOC loc[2];
    s32 first;
    s32 last;
    s32 p;
    s32 sec;
    s32 ofs;
    s32 cnt;
    s32 n;
    u8 *src;
    s32 status;

    func_8007CC08();
    first = (D_800CCE34->unkC + D_800CCE34->unk8->unk5C) / 2048;
    last = (D_800CCE34->unkC + D_800CCE34->unk8->unk5C + D_800CCE34->unk10 - 1) / 2048 + 1;
    status = arg;
    if (status == CdlComplete)
    {
        CdReadCallback(0);
        if (D_800CCE34 == NULL)
        {
            return;
        }
        switch (D_800CCE34->unk4)
        {
            case 5:
                D_800CCE3C = D_800CCE38 - 1;
                ofs = (D_800CCE34->unkC + D_800CCE34->unk8->unk5C) -
                      ((D_800CCE34->unkC + D_800CCE34->unk8->unk5C) / 2048) * 2048;
                cnt = (D_800CCE34->unkC + D_800CCE34->unk8->unk5C + D_800CCE34->unk10 - 1) / 2048 + 1;
                cnt -= (D_800CCE34->unkC + D_800CCE34->unk8->unk5C) / 2048;
                if (cnt >= 2)
                {
                    func_8009BC28(D_800CCE34->unk30, D_801F20E0 + ofs, 0x800 - ofs);
                    D_800CCE34->unk28 = 0;
                    D_800CCE34->unk30 += 0x800 - ofs;
                    if (cnt >= 3)
                    {
                        D_800CCE34->unk4 = 6;
                    }
                    else
                    {
                        D_800CCE34->unk4 = 7;
                    }
                    return;
                }
                do // FAKE
                {
                    src = D_801F20E0 + ofs;
                } while (0);
                func_8009BC28(D_800CCE34->unk30, src, D_800CCE34->unk10);
                break;
            case 6:
                D_800CCE34->unk4 = 7;
                D_800CCE34->unk28 = 0;
                D_800CCE34->unk30 += (last - first - 2) << 11;
                return;
            case 7:
                D_800CCE3C = D_800CCE38 - 1;
                p = D_800CCE34->unkC + D_800CCE34->unk8->unk5C + D_800CCE34->unk10;
                ofs = p - (p / 2048) * 2048;
                if (ofs == 0)
                {
                    ofs = 0x800;
                }
                func_8009BC28(D_800CCE34->unk30, D_801F20E0, ofs);
                break;
            default:
                return;
        }
        if (D_800CCE34->unk14 != NULL)
        {
            D_800CCE34->unk14(D_800CCE34->unk2C, D_800CCE34->unk24);
        }
        do // FAKE
        {
            D_800CCE34->unk28 = status;
        } while (0);
        return;
    }
    D_800CCE28 = 1;
    D_800CCE2C = status;
    D_800CCE38 = -1;
    D_800CCE3C = -1;
    D_800CCE34->unk28 = 0;
    CdReadCallback(0);
}
#else
INCLUDE_ASM(BLASTO_ASM "/cd", func_80051E0C);
#endif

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

void func_80052188(void)
{
    u8 res[8];
    CdlLOC loc;
    s32 first;
    s32 last;
    s32 cnt;
    s32 invalid;

    invalid = -1;
    if (D_800CCE34->unk8 == NULL)
    {
        return;
    }
    if (D_800CCE34->unkC == invalid)
    {
        D_800CCE34->unkC = D_800CCE34->unk8->unk58;
    }
    if (D_800CCE34->unk10 == 0)
    {
        D_800CCE34->unk10 = D_800CCE34->unk8->file.size - D_800CCE34->unkC;
    }
    first = (D_800CCE34->unkC + D_800CCE34->unk8->unk5C) / 2048;
    last = (D_800CCE34->unkC + D_800CCE34->unk8->unk5C + D_800CCE34->unk10 - 1) / 2048 + 1;
    switch (D_800CCE34->unk4)
    {
        case 5:
            CdReadCallback(0);
            CdIntToPos(D_800CCE38, &loc);
            CdControl(CdlSetloc, (u_char *)&loc, res);
            if (D_800CCE34->unk3C != 0)
            {
                D_800CCE00++;
                CdReadCallback((CdlCB)func_800520AC);
                CdRead(last - first, (u_long *)D_800CCE34->unk30, CdlModeSpeed);
                D_800CCE38 = CdPosToInt(&D_800CCE34->unk8->file.pos) + first + last;
            }
            else
            {
                D_800CCDFC++;
                CdReadCallback((CdlCB)func_80051E0C);
                CdRead(1, (u_long *)D_801F20E0, CdlModeSpeed);
                D_800CCE38 = CdPosToInt(&D_800CCE34->unk8->file.pos) + first + 1;
            }
            D_800CCE3C = invalid;
            break;
        case 6:
            cnt = last - first;
            if (cnt >= 3)
            {
                CdReadCallback(0);
                CdIntToPos(D_800CCE38, &loc);
                CdControl(CdlSetloc, (u_char *)&loc, res);
                CdReadCallback((CdlCB)func_80051E0C);
                CdRead(cnt - 2, (u_long *)D_800CCE34->unk30, CdlModeSpeed);
            }
            else
            {
                func_80051E0C(CdlComplete, NULL);
            }
            D_800CCE38 = CdPosToInt(&D_800CCE34->unk8->file.pos) + last - 1;
            break;
        case 7:
            CdReadCallback(0);
            CdIntToPos(D_800CCE38, &loc);
            CdControl(CdlSetloc, (u_char *)&loc, res);
            CdReadCallback((CdlCB)func_80051E0C);
            CdRead(1, (u_long *)D_801F20E0, CdlModeSpeed);
            D_800CCE38 = CdPosToInt(&D_800CCE34->unk8->file.pos) + last;
            D_800CCE3C = invalid;
            break;
    }
    D_800CCE34->unk8->unk58 = D_800CCE34->unkC + D_800CCE34->unk10;
}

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

void func_800525E4(u8 *a, s32 b, s32 c)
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
    sprintf(D_800CE008, (char *)D_80034DD8, b, a, b);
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

s32 func_80052A40(void)
{
    s32 i;
    s32 n = 0;
    s32 t;

    if (D_800CCE28 != 0)
    {
        func_80051628();
    }
    for (i = 0; i < 0x20; i++)
    {
        if (D_801F3CE8[i].unk0 != NULL && D_801F3CE8[i].unk10 == 0)
        {
            if (D_800CDC9C != NULL)
            {
                t = D_800CDC9C->unk60;
                if (t != 0 && t == D_801F3CE8[i].unk14)
                {
                    continue;
                }
                D_801F3CE8[i].unk14 = t;
            }
            n++;
            if (D_801F3CE8[i].unkC != 0)
            {
                (&D_801F3CE8[i])->unkC = D_801F3CE8[i].unkC - 1;
            }
            D_801F3CE8[i].unk10 = 1;
            ((void (*)(s32, s32, Entry24 *))D_801F3CE8[i].unk0)(D_801F3CE8[i].unk4, D_801F3CE8[i].unk8, &D_801F3CE8[i]);
            D_801F3CE8[i].unk10 = 0;
            if (D_801F3CE8[i].unkC == 0)
            {
                func_80052A38((s32 *)&D_801F3CE8[i]);
            }
        }
    }
    return n;
}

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
