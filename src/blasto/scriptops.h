#ifndef SCRIPTOPS_H
#define SCRIPTOPS_H

/*
 * scriptops.c: script interpreter arithmetic and logic opcodes.
 */

#include "blasto.h"
#include <libsnd.h>
#include <libspu.h>
#include "scriptapi.h"

s32 func_8006F2F4(s32 a, s32 b);
extern u8 *D_800CDC6C;
extern u8 *func_8006CA64(s32 x, s32 y, u8 *obj);

/* A node of a script variable's list (see func_80062988). */
typedef struct ListNode
{
    struct ListNode *next;
    s32 unk4;
    s32 value;
} ListNode;

extern s32 func_80062904();

s32 func_80062988(void *list, s32 index);

extern s32 *func_800629E4();

/* Script variable slot at the given offset. */
#define SLOT(off) ((void *)((u8 *)script + (off)))

/* Write the result through the pointer in the first argument. */
#define STORE_RESULT()                                                                                                 \
    if (ARGS[0].type == 2)                                                                                             \
    {                                                                                                                  \
        *(s16 *)ARGS[0].ptr = script->result;                                                                          \
    }                                                                                                                  \
    else                                                                                                               \
    {                                                                                                                  \
        *(s32 *)ARGS[0].ptr = script->result;                                                                          \
    }

/* Second script operand. */
#define OPERAND func_80062904((ScriptArg *)((u8 *)script + 0x1C))

void func_8006F2CC(void);
void func_8006F2D4(void);
void func_8006F2DC(void);
void func_8006F2E4(void);
void func_8006F2EC(void);
s32 func_8006F540(void);
s32 func_8006F574(void);
s32 func_8006F66C(void);
s32 func_8006F684(void);
s32 func_8006F6B0(void);
s32 func_8006F6E4(void);
s32 func_8006F708(void);
s32 func_8006F72C(void);
s32 func_8006F74C(void);
s32 func_8006F76C(void);
s32 func_8006F790(void);
s32 func_8006F7B4(void);
s32 func_8006F804(void);
s32 func_8006F854(void);
s32 func_8006F874(void);
s32 func_8006F894(void);
s32 func_8006F8B8(void);
s32 func_8006F904(void);
s32 func_8006F924(void);
void func_8006F944(void);
s32 func_8006F94C(void);
s32 func_8006F96C(void);
s32 func_8006F98C(void);
void func_8006F9D4(void);
void func_8006F9DC(void);
void func_8006F9E4(void);
s32 func_8006F9EC(void);
void func_8006FA14(void);
void func_8006FA1C(void);
void func_8006FA24(void);
s32 func_8006FA2C(void);
s32 func_8006FA64(void);
s32 func_8006FA94(void);
s32 func_8006FAC8(void);
s32 func_8006FAFC(void);
void func_8006FB2C(void);
s32 func_8006FB34(void);
s32 func_8006FB68(void);
s32 func_8006FB9C(void);
s32 func_8006FBCC(void);
s32 func_8006FBFC(void);
s32 func_8006FC30(void);
s32 func_8006FC88(void);
s32 func_8006FCB8(void);
s32 func_8006FCE8(void);
s32 func_8006FD18(void);
s32 func_8006FD48(void);
void func_8006FD78(void);
void func_8006FD80(void);
s32 func_8006FD88(void);
s32 func_8006FDC0(void);
void func_8006FDF8(void);
void func_8006FE00(void);
s32 func_8006FE08(void);
void func_8006FE40(void);
void func_8006FE48(void);
void func_8006FE50(void);
void func_8006FE58(void);
s32 func_8006FE60(void);
s32 func_8006FE9C(void);
void func_8006FED8(void);
void func_8006FEE0(void);
void func_8006FEE8(void);
void func_8006FEF0(void);
s32 func_8006FEF8(void);
s32 func_8006FF34(void);
s32 func_8006FF70(void);
s32 func_8006FFB4(void);
s32 func_8007001C(void);
s32 func_80070058(void);
s32 func_80070094(void);
void func_800700D0(void);
void func_800700D8(void);
s32 func_800700E0(void);
void func_80070148(void);
void func_80070150(void);
void func_80070158(void);
void func_80070160(void);
void func_80070168(void);
void func_80070170(void);
void func_80070178(void);
void func_80070180(void);
void func_80070188(void);
void func_80070190(void);
void func_80070198(void);
void func_800701A0(void);
void func_800701A8(void);
void func_800701B0(void);
void func_800701B8(void);
void func_800701C0(void);
s32 func_800701C8(void);
s32 func_80070204(void);
s32 func_80070240(void);
s32 func_80070284(void);
s32 func_800702EC(void);
s32 func_80070328(void);
void func_80070364(void);
void func_8007036C(void);
void func_80070374(void);
void func_8007037C(void);
void func_80070384(void);
void func_8007038C(void);
void func_80070394(void);
void func_8007039C(void);
void func_800703A4(void);
s32 func_800703AC(void);
s32 func_80070408(void);
s32 func_80070464(void);
s32 func_800704EC(void);
void func_8007054C(void);
s32 func_80070554(void);
s32 func_800705B0(void);
s32 func_8007060C(void);
s32 func_80070668(void);
s32 func_800706AC(void);
s32 func_80070708(void);
void func_80070764(void);
void func_8007076C(void);
void func_80070774(void);
void func_8007077C(void);
void func_80070784(void);
void func_8007078C(void);
void func_80070794(void);
void func_8007079C(void);
void func_800707A4(void);
void func_800707AC(void);
void func_800707B4(void);
void func_800707BC(void);
s32 func_800707C4(void);
void func_80070840(void);
void func_80070848(void);
void func_80070850(void);
void func_80070858(void);
void func_80070860(void);
void func_80070868(void);
void func_80070870(void);
s32 func_80070878(void);
void func_800708D8(void);
void func_800708E0(void);
void func_800708E8(void);
void func_800708F0(void);
void func_800708F8(void);
void func_80070900(void);
void func_80070908(void);
void func_80070910(void);
void func_80070918(void);
void func_80070920(void);
void func_80070928(void);
void func_80070930(void);
void func_80070938(void);
void func_80070940(void);
void func_80070948(void);
s32 func_80070950(void);
void func_80070978(void);
void func_80070980(void);
void func_80070988(void);
void func_80070990(void);
void func_80070998(void);
void func_800709A0(void);
void func_800709A8(void);
s32 func_800709B0(void);
s32 func_800709E4(void);
void func_80070A18(void);
s32 func_80070A20(void);
void func_80070A48(void);
void func_80070A50(void);
void func_80070A58(void);
void func_80070A60(void);
void func_80070A68(void);
s32 func_80070A70(void);
s32 func_80070AAC(void);
s32 func_80070ACC(void);
s32 func_80070AE4(void);
s32 func_80070AFC(void);
s32 func_80070B14(void);
s32 func_80070B44(void);

extern s16 D_801FB588[];
extern s16 D_801F5988[];
extern s16 D_801F598A[];
extern s16 D_801F598C[];

#endif /* SCRIPTOPS_H */
