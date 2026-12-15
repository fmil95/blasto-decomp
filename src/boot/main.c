/*
 * Boot loader, shared by three executables built from this one source:
 *
 *   SCUS_944.12 (VERSION_SCUS)    first program on the disc: initialises the
 *                                 hardware, fills in the boot parameter block
 *                                 and chain-loads FRONTEND.EXE.
 *   BOOTUP.EXE  (VERSION_BOOTUP)  runs whatever executable the previous
 *                                 program stored in the boot parameter block.
 *   INIT2.EXE   (VERSION_INIT2)   link the loader functions only (no main(),
 *   FRONTEND.EXE (VERSION_FRONTEND) to start the next program; FRONTEND keeps the
 *                                 defaults table, INIT2 doesn't).
 */

#include "main.h"
#include "boot.h"

#if defined(VERSION_SCUS) || defined(VERSION_BOOTUP) || defined(VERSION_FRONTEND)
/* Copied into the boot parameters; meaning unknown. */
u8 unk30Defaults[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
#endif

/* Executable that receives a named target (see RunExecutable). */
char bootupExeName[8] = "BOOTUP";

/* Uninitialised globals end up as COMMON symbols: psylink allocates them in
 * .sbss, interleaved with other objects' commons. */
char padBuffers[2];       /* pad buffers */
struct XF_HDR *exeHeader; /* header of the executable being loaded */

/* Called at every step of the boot sequence; empty in the release build. */
void DebugHook(void)
{
}

#ifdef PLATFORM_PC
/* Run the next executable: the platform layer unloads this overlay and loads
 * the one named in the boot parameters. Does not return. */
void RunExecutable(char *name)
{
    if (name != NULL)
    {
        strcpy(BOOT_PARAMS->exeName, name);
    }
    psx_run_executable(BOOT_PARAMS->exeName);
}
#else
/* Load "\<name>.EXE;1" from the disc and run it. With a name, store it in
 * the boot parameters and go through BOOTUP instead. */
void RunExecutable(char *name)
{
    char path[32];

    if (name != NULL)
    {
        strcpy(BOOT_PARAMS->exeName, name);
        name = bootupExeName;
    }
    else
    {
        name = BOOT_PARAMS->exeName;
    }
    sprintf(path, "\\%s.EXE;1", name);
    DebugHook();
    CdInit();
    DebugHook();
    LoadExecutable(path);
    CdReadyCallback(NULL);
    CdReadCallback(NULL);
    CdSyncCallback(NULL);
    VSyncCallback(NULL);
    DrawSyncCallback(NULL);
    ResetGraph(3);
    CdFlush();
    StopPAD();
    StopCallback();
    exeHeader->exec.s_addr = 0x801FFFF0;
    exeHeader->exec.s_size = 0;
    FlushCache();
    EnterCriticalSection();
    Exec(&exeHeader->exec, 1, NULL);
}

/* Find an executable on the disc and load it at its text address. Retries
 * up to 100 times (re-initialising the CD every 16 tries), then gives up. */
void LoadExecutable(char *path)
{
    CdlFILE file;
    u_long header[0x800 / 4];
    s32 i;
    s32 mode = CdlModeSpeed;

    DebugHook();
    for (i = 0; i < 100; i++)
    {
        if ((i & 0xF) == 0xF)
        {
            CdInit();
        }
        if (CdSearchFile(&file, path) == NULL)
        {
            DebugHook();
            CdControlB(CdlStop, NULL, NULL);
            CdReadyCallback(NULL);
            CdReadCallback(NULL);
            CdSyncCallback(NULL);
        }
        else
        {
            if (ReadSectors(0x800, header, mode, &file.pos) == 0)
            {
                DebugHook();
                continue;
            }
            exeHeader = (struct XF_HDR *)header;
            CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
            if (ReadSectors(exeHeader->exec.t_size, (u_long *)exeHeader->exec.t_addr, mode, &file.pos) != 0)
            {
                CdControlB(CdlPause, NULL, NULL);
                return;
            }
            DebugHook();
            CdControlB(CdlPause, NULL, NULL);
        }
        VSync(0);
    }
    DebugHook();
    exit(1);
}

/* Read `size` bytes (rounded up to whole sectors) starting at `pos`.
 * Returns 1 on success, 0 if the drive errors out or times out. */
s32 ReadSectors(s32 size, u_long *dest, s32 mode, CdlLOC *pos)
{
    CdlLOC loc;
    u_char param[8];
    u_char result[8];
    CdlLOC cur;
    s32 sectors;
    s32 timeout;
    s32 lba;
    u_char checked;

    timeout = 0x800000;
    DebugHook();
    CdControl(CdlNop, NULL, result);
    checked = 0;
    if ((result[0] & 0xF0) && !CdControlB(CdlPause, NULL, NULL))
    {
        DebugHook();
        return 0;
    }
    loc = *pos;
    param[0] = mode;
    if (!CdControl(CdlSetmode, param, NULL))
    {
        DebugHook();
        return 0;
    }
    if (!CdControl(CdlReadN, (u_char *)&loc, NULL))
    {
        DebugHook();
        return 0;
    }
    sectors = (size + 0x7FF) / 0x800;
    while (--sectors != -1)
    {
        while (CdReady(1, NULL) != 1)
        {
            if (--timeout == 0)
            {
                DebugHook();
                return 0;
            }
        }
        if (!checked)
        {
            checked = 1;
            CdControl(CdlGetlocL, NULL, result);
            lba = CdPosToInt(&loc);
            cur.minute = result[0];
            cur.second = result[1];
            cur.sector = result[2];
            if (lba != CdPosToInt(&cur))
            {
                DebugHook();
                return 0;
            }
        }
        CdGetSector(dest, 0x800 / 4);
        dest += 0x800 / 4;
        timeout = 0x800000;
    }
    DebugHook();
    return 1;
}

#endif /* PLATFORM_PC */

void InitSystem(void)
{
    ResetCallback();
    CdInit();
    ResetGraph(3);
    CdSetDebug(0);
    SetGraphDebug(0);
    InitPAD(padBuffers, 1, padBuffers + 1, 1);
}

#if defined(VERSION_SCUS)
void main(void)
{
    InitSystem();
    memset((u8 *)BOOT_PARAMS, 0, sizeof(BootParams));
    memcpy(BOOT_PARAMS->exeName, "FRONTEND", 9);
    BOOT_PARAMS->unk18 = 110;
    BOOT_PARAMS->unk1C = 110;
    BOOT_PARAMS->unk20 = 127;
    BOOT_PARAMS->unk24 = 10;
    BOOT_PARAMS->unk28 = 1;
    memcpy(BOOT_PARAMS->unk30, unk30Defaults, 12);
    RunExecutable(NULL);
}
#elif defined(VERSION_BOOTUP)
void main(void)
{
    InitSystem();
    RunExecutable(NULL);
}
#elif !defined(VERSION_INIT2) && !defined(VERSION_FRONTEND)
#error "boot/main.c is built for VERSION_SCUS, VERSION_BOOTUP, VERSION_INIT2 or VERSION_FRONTEND"
#endif
