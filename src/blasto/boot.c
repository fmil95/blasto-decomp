/*
 * boot.c: boot loader: CD and graphics start-up and shut-down.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "boot.h"

const char D_800362F0[] = "\\%s.EXE;1";

s32 D_800CDE20;

struct XF_HDR *D_800CDC60;

#ifdef PLATFORM_PC
#include "psxpc.h"

/* Run the next executable: the platform layer unloads this overlay and loads
 * the one named in the boot parameters. Does not return. */
void func_8009C3AC(char *a0)
{
    if (a0 != 0)
    {
        strcpy((char *)LOWRAM(0x8001000C), a0);
    }
    psx_run_executable((char *)LOWRAM(0x8001000C));
}
#else
void func_8009C3AC(char *a0)
{
    char buf[0x20];
    char *arg = a0;

    if (arg != 0)
    {
        strcpy((char *)LOWRAM(0x8001000C), arg);
        arg = D_800CD8F4;
    }
    else
    {
        arg = (char *)LOWRAM(0x8001000C);
    }
    sprintf(buf, (char *)D_800362F0, arg);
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
#endif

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

s32 func_8009C5FC(s32 size, u8 *dst, s32 mode, CdlLOC *pos)
{
    CdlLOC loc;
    u8 param[8];
    u8 result[8];
    CdlLOC cur;
    s32 n;
    s32 i;
    u8 checked;
    s32 want;

    i = 0x800000;
    func_8009C3A4();
    checked = 0;
    CdControl(CdlNop, 0, result);
    if ((result[0] & 0xF0) && !CdControlB(CdlPause, 0, 0))
    {
        func_8009C3A4();
        return 0;
    }
    loc = *pos;
    param[0] = mode;
    if (!CdControl(CdlSetmode, param, 0))
    {
        func_8009C3A4();
        return 0;
    }
    if (!CdControl(CdlReadN, (u8 *)&loc, 0))
    {
        func_8009C3A4();
        return 0;
    }
    n = (size + 0x7FF) / 0x800;
    n--;
    while (n != -1)
    {
        while (CdReady(1, 0) != CdlDataReady)
        {
            if (--i == 0)
            {
                func_8009C3A4();
                return 0;
            }
        }
        if (!checked)
        {
            checked = 1;
            CdControl(CdlGetlocL, 0, result);
            want = CdPosToInt(&loc);
            cur.minute = result[0];
            cur.second = result[1];
            cur.sector = result[2];
            if (want != CdPosToInt(&cur))
            {
                func_8009C3A4();
                return 0;
            }
        }
        CdGetSector(dst, 0x200);
        dst += 0x800;
        n--;
        i = 0x800000;
    }
    func_8009C3A4();
    return 1;
}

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

void func_8009C8D4(void)
{
    POLY_F4 f4;
    POLY_FT3 ft3;
    s32 i;

    D_801FB3F8[D_800CDC18 == 0].isbg = 0;
    D_801FB3F8[D_800CDC18 == 0].dtd = 0;
    DrawSync(0);
    VSync(0);
    PutDispEnv(&D_801FB4B0[D_800CDC18]);
    PutDrawEnv(D_800CDC18 != 0 ? &D_801FB3F8[0] : &D_801FB3F8[1]);
    SetPolyF4(&f4);
    SetSemiTrans(&f4, 1);
    setRGB0(&f4, 8, 8, 8);
    setXY4(&f4, SCREEN_LEFT, 0, SCREEN_RIGHT, 0, SCREEN_LEFT, 0x100, SCREEN_RIGHT, 0x100);
    SetPolyFT3(&ft3);
    SetSemiTrans(&ft3, 1);
    ft3.tpage = GetTPage(2, 2, 0, 0);
    setXY3(&ft3, -10, -10, -10, -10, -10, -10);
    for (i = 0; i < 0x23; i++)
    {
        DrawPrim(&ft3);
        DrawPrim(&f4);
        DrawSync(0);
        VSync(0);
    }
    D_801FB3F8[D_800CDC18 == 0].dtd = 1;
    D_801FB3F8[D_800CDC18 == 0].isbg = 1;
}

void func_8009CAA8(void)
{
}
