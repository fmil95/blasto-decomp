/*
 * boot.c: boot loader: CD and graphics start-up and shut-down.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "boot.h"

s32 D_800CDE20;

struct XF_HDR *D_800CDC60;

extern char D_800CD8F4[];
extern char D_800362F0[];
extern void func_8009C3A4(void);
extern void func_8009C4A0(char *cmd);
extern s32 func_8009C5FC(s32 size, u8 *dst, s32 mode, CdlLOC *pos);

void func_8009C3AC(char *a0)
{
    char buf[0x20];
    char *arg = a0;

    if (arg != 0)
    {
        strcpy((char *)0x8001000C, arg);
        arg = D_800CD8F4;
    }
    else
    {
        arg = (char *)0x8001000C;
    }
    sprintf(buf, D_800362F0, arg);
    func_8009C3A4();
    CdInit();
    func_8009C3A4();
    func_8009C4A0(buf);
    CdReadyCallback(0);
    CdReadCallback(0);
    CdSyncCallback(0);
    VSyncCallback(0);
    DrawSyncCallback(0);
    ResetGraph(3);
    CdFlush();
    StopPAD();
    StopCallback();
    D_800CDC60->exec.s_addr = 0x801FFFF0;
    D_800CDC60->exec.s_size = 0;
    FlushCache();
    EnterCriticalSection();
    Exec(&D_800CDC60->exec, 1, 0);
}
void func_8009C4A0(char *name)
{
    CdlFILE file;
    u8 buf[0x800];
    s32 tries = 0x80;
    s32 i;

    func_8009C3A4();
    i = 0;
    do
    {
        if ((i & 0xF) == 0xF)
        {
            CdInit();
        }
        if (CdSearchFile(&file, name) == 0)
        {
            func_8009C3A4();
            CdControlB(8, 0, 0);
            CdReadyCallback(0);
            CdReadCallback(0);
            CdSyncCallback(0);
        }
        else
        {
            if (func_8009C5FC(0x800, buf, tries, &file.pos) == 0)
            {
                func_8009C3A4();
                i++;
                continue;
            }
            D_800CDC60 = (struct XF_HDR *)buf;
            CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
            if (func_8009C5FC(D_800CDC60->exec.t_size, (u8 *)D_800CDC60->exec.t_addr, tries, &file.pos) != 0)
            {
                CdControlB(9, 0, 0);
                return;
            }
            func_8009C3A4();
            CdControlB(9, 0, 0);
        }
        VSync(0);
        i++;
    } while (i < 100);
    func_8009C3A4();
    exit(1);
}
INCLUDE_ASM(BLASTO_ASM "/boot", func_8009C5FC);

void func_8009C7AC(void)
{
    ResetCallback();
    CdInit();
    ResetGraph(3);
    CdSetDebug(0);
    SetGraphDebug(0);
    InitPAD(&D_800CDB30, 1, &D_800CDB30 + 1, 1);
}

void func_8009C808(void)
{
    func_800738D0();
    DrawSync(0);
    VSync(0);
    VSync(0);
    if (D_800CDE20 != 0)
    {
        EnterCriticalSection();
        DisableEvent(D_800CDE20);
        CloseEvent(D_800CDE20);
        ExitCriticalSection();
    }
    SsEnd();
    SsQuit();
    func_8009B3A0();
    func_8009CC44();
    VSyncCallback(0);
    StopPAD();
    ResetGraph(3);
    StopCallback();
    _96_remove();
    _96_init();
}

void func_8009C8C8(s32 a0, s32 a1, s32 a2, volatile s32 a3)
{
}

INCLUDE_ASM(BLASTO_ASM "/boot", func_8009C8D4);

void func_8009CAA8(void)
{
}
