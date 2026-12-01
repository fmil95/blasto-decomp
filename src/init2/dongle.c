/*
 * INIT2 dongle file: reads [DONGLE] records from a text file on the PC and
 * writes / verifies the dongle save file on the memory card.
 */

#include "init2.h"
#include "card.h"

/* The original calls the PC file server without libsn.h's prototypes in
 * scope (PCopen gets only two arguments), so they are declared without. */
extern int PCinit();
extern int PCopen();
extern int PCread();
extern int PCclose();

DongleInfo D_80066BBC = {
    "                    ",
    "                    ",
    "                    ",
    "  /  /  ",
};

s32 D_80069228 = 0;

/* Write the dongle file for `info` to the card in `port`. Returns 1 if
 * there's no card, 0 if the write failed, 2 on success. */
s32 func_80059C18(s32 port, DongleInfo *info, s32 key)
{
    char name[20];
    u8 *p;
    u8 fill;
    s32 i;

    if (func_80058D2C() == 0)
    {
        return 1;
    }
    fill = 0xFF;
    p = (u8 *)&D_80080808;
    for (i = sizeof(DongleFile) - 1; i >= 0; i--)
    {
        p[i] = fill;
    }
    sprintf(name, "BESCES-00000DONGLE");
    if (func_80058A64(port, name) != 0)
    {
        func_80058AC4(port, name);
    }
    D_80080808.magic[0] = 'S';
    D_80080808.magic[1] = 'C';
    D_80080808.iconType = 0;
    D_80080808.blocks = 1;
    func_8005A644((u8 *)"DONGLE FILE TITLE", D_80080808.title);
    func_80059E94(info, &D_80080808, key);
    if (func_80058AFC(port, name, 1, &D_80080808) != 0)
    {
        func_800566F8();
        return 0;
    }
    return 2;
}

/* Check the dongle file read from the card against `info`. Returns 0 if it
 * matches. */
s32 func_80059D30(s32 port, DongleInfo *info, s32 key)
{
    printf("CFD Before DecryptDongleInfo\n");
    if (D_80069228 != 0 && func_80059F28(info, &D_80080808, key) == 0)
    {
        printf("CFD Dongle Found\n");
        return 0;
    }
    printf("CFD Dongle Not Found\n");
    return 1;
}

/* Look for the dongle file in the card directory and read it. Returns 0 if
 * found. */
s32 func_80059DC0(s32 port)
{
    s32 i;

    D_80069228 = 0;
    printf("File Count: %d\n", D_800692CC);
    for (i = 0; i < D_800692CC; i++)
    {
        if (strncmp(D_8007F598[i].name, "BESCES-00000DONGLE", 11) == 0)
        {
            D_80069228 = 1;
            func_80058C44(port, D_8007F598[i].name, 1, &D_80080808);
            return 0;
        }
    }
    return 1;
}

void func_80059E94(DongleInfo *info, DongleFile *file, s32 key)
{
    strcpy(file->tag, "DONGLE");
    strcpy(file->name, info->title);
    strcpy(file->company, info->company);
    strcpy(file->person, info->person);
    strcpy(file->date, info->date);
}

s32 func_80059F28(DongleInfo *info, DongleFile *file, s32 key)
{
    char tag[8];

    strcpy(tag, file->tag);
    if (strcmp(tag, "DONGLE") != 0)
    {
        return 1;
    }
    strncpy(info->title, file->name, 20);
    strncpy(info->company, file->company, 20);
    strncpy(info->person, file->person, 20);
    strncpy(info->date, file->date, 8);
    return 0;
}

/* Load the dongle text file from the PC. */
s32 func_80059FC0(char *path)
{
    char name[80];
    s32 fd;

    PCinit();
    fd = PCopen(path, 0);
    if (fd == -1)
    {
        return 0;
    }
    PCread(fd, D_800848F8, sizeof(D_800848F8));
    PCclose(fd);
    return 1;
}

/* Number of [DONGLE] records in the text file. */
s32 func_8005A028(void)
{
    DongleInfo info;
    s32 key;
    s32 n;

    for (n = 1; func_8005A06C(&info, &key, n) != 0; n++)
    {
    }
    return n - 1;
}

s32 func_8005A06C(DongleInfo *info, s32 *key, s32 n)
{
    DongleRecord record;

    if (func_8005A0F8(&record, D_800848F8, n) != 0)
    {
        strcpy(info->title, record.info.title);
        strcpy(info->person, record.info.company);
        strcpy(info->company, record.info.person);
        strcpy(info->date, record.info.date);
        *key = atoi(record.key);
        return 1;
    }
    return 0;
}

/* Parse the n-th [DONGLE] record: the five lines after the marker are the
 * title, company, person, date and key. */
s32 func_8005A0F8(DongleRecord *record, char *text, s32 n)
{
    char line[80];
    s32 i;
    s32 found;

    i = 1;
    found = 0;
    strcpy(record->info.title, "                    ");
    strcpy(record->info.company, "                    ");
    strcpy(record->info.person, "                    ");
    while (func_8005A39C((u8 *)text, (u8 *)line, i) != 0)
    {
        if (strncmp(line, "[DONGLE]", 8) == 0)
        {
            found++;
        }
        if (found == n)
        {
            func_8005A39C((u8 *)text, (u8 *)line, i + 1);
            strncpy(record->info.title, line, strlen(line));
            record->info.title[strlen(line)] = ' ';
            func_8005A39C((u8 *)text, (u8 *)line, i + 2);
            strncpy(record->info.company, line, strlen(line));
            record->info.company[strlen(line)] = ' ';
            func_8005A39C((u8 *)text, (u8 *)line, i + 3);
            strncpy(record->info.person, line, strlen(line));
            record->info.person[strlen(line)] = ' ';
            func_8005A39C((u8 *)text, (u8 *)line, i + 4);
            strncpy(record->info.date, line, 8);
            func_8005A39C((u8 *)text, (u8 *)line, i + 5);
            strncpy(record->key, line, 2);
            return 1;
        }
        i++;
    }
    return 0;
}
