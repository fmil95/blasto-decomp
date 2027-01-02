/*
 * scriptops.c: script interpreter arithmetic and logic opcodes.
 */

#include "include_asm.h"
#include "asmpath.h"
#include "scriptops.h"
#ifdef PLATFORM_PC
#include "aim.h"

extern u8 *D_800CDC64, *D_800CDC9C;
#endif

void func_8006F2CC(void)
{
}

void func_8006F2D4(void)
{
}

void func_8006F2DC(void)
{
}

void func_8006F2E4(void)
{
}

void func_8006F2EC(void)
{
}

s32 func_8006F2F4(s32 x, s32 z)
{
    VECTOR v;
    s32 r;
    u8 *g;
    u8 *info;
    s32 gx;
    s32 gz;
    s32 px;
    s32 pz;
    s32 i;
    s32 j;
    u8 *c;
    u8 *p;

    for (r = 0; r <= 0; r++)
    {
        for (g = D_800CDC6C; g != NULL; g = *(u8 **)(g + 0x14))
        {
            if (*(s32 *)(g + 0x84) != 1)
            {
                continue;
            }
            px = x + *(s32 *)(g + 0x68);
            pz = z + *(s32 *)(g + 0x70);
            v.vx = px;
            v.vy = 0;
            v.vz = pz;
            info = *(u8 **)(g + 0x20);
            gz = (v.vz - *(s32 *)(info + 0x14)) / *(s32 *)(info + 0x20);
            gx = (v.vx - *(s32 *)(info + 0xC)) / *(s32 *)(info + 0x18);
            for (j = gz - r; j <= gz + r; j++)
            {
                for (i = gx - r; i <= gx + r; i++)
                {
                    c = func_8006CA64(i, j, g);
                    if (c != NULL && *(s16 *)(c + 0x24) == i && *(s16 *)(c + 0x28) == j &&
                        (*(s16 *)(c + 0xC) != 0 || *(s16 *)(c + 0x12) != 0))
                    {
                        p = *(u8 **)c + (*(s16 *)(c + 0x8) * 0x2C + 0x60) + *(s16 *)(c + 0xE) * 0x20 +
                            *(s16 *)(c + 0xA) * 0x38 + *(s16 *)(c + 0x10) * 0x20;
                        return *(s16 *)(p + 0xA) - *(s32 *)(g + 0x6C);
                    }
                }
            }
        }
    }
    return 0xFFFFFF;
}

s32 func_8006F540(void)
{
    script->result = func_8006F2F4(SCRIPT_ARG(0), SCRIPT_ARG(1));
    return 2;
}

s32 func_8006F574(void)
{
    script->result = func_8006F2F4(SCRIPT_ARG(0), SCRIPT_ARG(1));
    return 2;
}

void func_8006F5A8(s32 a)
{
    s32 i = 0;
    s32 off = 0;
    s16 *p = D_801FB588;
    s32 ang;
    s32 v, t;

    do
    {
        ang = i << 5;
        v = a * (rsin(ang) >> 6);
        *p = v + ((s16)v >> 1);
        t = rsin(ang) >> 4;
        *(s16 *)((u8 *)D_801F5988 + off) = t;
        t = -0x3A98;
        *(s16 *)((u8 *)D_801F598A + off) = t;
        *(s16 *)((u8 *)D_801F598C + off) = 0;
        off += 8;
        p++;
        i++;
    } while (i < 0x80);
}

s32 func_8006F66C(void)
{
    script->result = SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F684(void)
{
    script->result = script->result && SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F6B0(void)
{
    script->result = script->result || SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F6E4(void)
{
    script->result = script->result == SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F708(void)
{
    script->result = script->result != SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F72C(void)
{
    script->result = script->result >> SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F74C(void)
{
    script->result = script->result << SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F76C(void)
{
    script->result = script->result >= SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F790(void)
{
    script->result = script->result <= SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F7B4(void)
{
    SCRIPT_OUT(SCRIPT_ARG(0) + 1);
    return 2;
}

s32 func_8006F804(void)
{
    SCRIPT_OUT(SCRIPT_ARG(0) - 1);
    return 2;
}

s32 func_8006F854(void)
{
    script->result = script->result + SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F874(void)
{
    script->result = script->result - SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F894(void)
{
    script->result = script->result * SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F8B8(void)
{
    script->result = script->result / SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F904(void)
{
    script->result = script->result & SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F924(void)
{
    script->result = script->result | SCRIPT_ARG(0);
    return 2;
}

void func_8006F944(void)
{
}

s32 func_8006F94C(void)
{
    script->result = script->result < SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F96C(void)
{
    script->result = script->result > SCRIPT_ARG(0);
    return 2;
}

s32 func_8006F98C(void)
{
    script->result = script->result % SCRIPT_ARG(0);
    return 2;
}

void func_8006F9D4(void)
{
}

void func_8006F9DC(void)
{
}

void func_8006F9E4(void)
{
}

s32 func_8006F9EC(void)
{
    if (script->result > ARG(0))
    {
        script->result = ARG(0);
    }
    return 2;
}

void func_8006FA14(void)
{
}

void func_8006FA1C(void)
{
}

void func_8006FA24(void)
{
}

s32 func_8006FA2C(void)
{
    s32 v = OPERAND;

    script->result = script->result ? v != 0 : 0;
    return 2;
}

s32 func_8006FA64(void)
{
    script->result |= OPERAND;
    return 2;
}

s32 func_8006FA94(void)
{
    script->result = script->result == OPERAND;
    return 2;
}

s32 func_8006FAC8(void)
{
    script->result = script->result != OPERAND;
    return 2;
}

s32 func_8006FAFC(void)
{
    script->result = OPERAND >> script->result;
    return 2;
}

void func_8006FB2C(void)
{
}

s32 func_8006FB34(void)
{
    script->result = !(OPERAND < script->result);
    return 2;
}

s32 func_8006FB68(void)
{
    script->result = !(script->result < OPERAND);
    return 2;
}

s32 func_8006FB9C(void)
{
    script->result += OPERAND;
    return 2;
}

s32 func_8006FBCC(void)
{
    script->result = OPERAND - script->result;
    return 2;
}

s32 func_8006FBFC(void)
{
    script->result *= OPERAND;
    return 2;
}

s32 func_8006FC30(void)
{
    script->result = OPERAND / script->result;
    return 2;
}

s32 func_8006FC88(void)
{
    script->result &= OPERAND;
    return 2;
}

s32 func_8006FCB8(void)
{
    script->result |= OPERAND;
    return 2;
}

s32 func_8006FCE8(void)
{
    script->result ^= OPERAND;
    return 2;
}

s32 func_8006FD18(void)
{
    script->result = OPERAND < script->result;
    return 2;
}

s32 func_8006FD48(void)
{
    script->result = script->result < OPERAND;
    return 2;
}

void func_8006FD78(void)
{
}

void func_8006FD80(void)
{
}

s32 func_8006FD88(void)
{
    {
        s32 v = OPERAND;
        if (v >= script->result)
        {
            script->result = v;
        }
    }
    return 2;
}

s32 func_8006FDC0(void)
{
    {
        s32 v = OPERAND;
        if (script->result >= v)
        {
            script->result = v;
        }
    }
    return 2;
}

void func_8006FDF8(void)
{
}

void func_8006FE00(void)
{
}

s32 func_8006FE08(void)
{
    script->result = ARG(0);
    func_80062834(SLOT(0x20), script->result, (s32)ARGS[0].ptr);
    return 2;
}

void func_8006FE40(void)
{
}

void func_8006FE48(void)
{
}

void func_8006FE50(void)
{
}

void func_8006FE58(void)
{
}

s32 func_8006FE60(void)
{
    script->result = script->result >> ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_8006FE9C(void)
{
    script->result = script->result << ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_8006FED8(void)
{
}

void func_8006FEE0(void)
{
}

void func_8006FEE8(void)
{
}

void func_8006FEF0(void)
{
}

s32 func_8006FEF8(void)
{
    script->result = script->result + ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_8006FF34(void)
{
    script->result = script->result - ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_8006FF70(void)
{
    script->result = script->result * ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_8006FFB4(void)
{
    script->result = script->result / ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_8007001C(void)
{
    script->result = script->result & ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_80070058(void)
{
    script->result = script->result | ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_80070094(void)
{
    script->result = script->result ^ ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_800700D0(void)
{
}

void func_800700D8(void)
{
}

s32 func_800700E0(void)
{
    script->result = script->result % ARG(0);
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_80070148(void)
{
}

void func_80070150(void)
{
}

void func_80070158(void)
{
}

void func_80070160(void)
{
}

void func_80070168(void)
{
}

void func_80070170(void)
{
}

void func_80070178(void)
{
}

void func_80070180(void)
{
}

void func_80070188(void)
{
}

void func_80070190(void)
{
}

void func_80070198(void)
{
}

void func_800701A0(void)
{
}

void func_800701A8(void)
{
}

void func_800701B0(void)
{
}

void func_800701B8(void)
{
}

void func_800701C0(void)
{
}

s32 func_800701C8(void)
{
    script->result = script->result + OPERAND;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_80070204(void)
{
    script->result = OPERAND - script->result;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_80070240(void)
{
    script->result = script->result * OPERAND;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_80070284(void)
{
    script->result = OPERAND / script->result;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_800702EC(void)
{
    script->result = script->result & OPERAND;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_80070328(void)
{
    script->result = script->result | OPERAND;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_80070364(void)
{
}

void func_8007036C(void)
{
}

void func_80070374(void)
{
}

void func_8007037C(void)
{
}

void func_80070384(void)
{
}

void func_8007038C(void)
{
}

void func_80070394(void)
{
}

void func_8007039C(void)
{
}

void func_800703A4(void)
{
}

s32 func_800703AC(void)
{
    script->result = script->result + ARG(0);
    STORE_RESULT();
    return 2;
}

s32 func_80070408(void)
{
    script->result = ARG(0) - script->result;
    STORE_RESULT();
    return 2;
}

s32 func_80070464(void)
{
    script->result = ARG(0) / script->result;
    STORE_RESULT();
    return 2;
}

s32 func_800704EC(void)
{
    script->result = script->result * ARG(0);
    STORE_RESULT();
    return 2;
}

void func_8007054C(void)
{
}

s32 func_80070554(void)
{
    script->result = ARG(0) & script->result;
    STORE_RESULT();
    return 2;
}

s32 func_800705B0(void)
{
    script->result = ARG(0) ^ script->result;
    STORE_RESULT();
    return 2;
}

s32 func_8007060C(void)
{
    script->result = script->result | ARG(0);
    STORE_RESULT();
    return 2;
}

s32 func_80070668(void)
{
    if (ARGS[0].type == 2)
    {
        *(s16 *)ARGS[0].ptr = script->result;
#ifdef PLATFORM_PC
        if ((u8 *)ARGS[0].ptr == D_800CDC64 - 0x10 + 0x3E4 && D_800CDC64 - 0x10 != D_800CDC9C)
        {
            *(s16 *)ARGS[0].ptr = pc_enemy_health(D_800CDC64 - 0x10, script->result);
        }
#endif
    }
    else
    {
        *(s32 *)ARGS[0].ptr = script->result;
    }
    return 2;
}

s32 func_800706AC(void)
{
    script->result = ARG(0) >> script->result;
    STORE_RESULT();
    return 2;
}

s32 func_80070708(void)
{
    script->result = ARG(0) << script->result;
    STORE_RESULT();
    return 2;
}

void func_80070764(void)
{
}

void func_8007076C(void)
{
}

void func_80070774(void)
{
}

void func_8007077C(void)
{
}

void func_80070784(void)
{
}

void func_8007078C(void)
{
}

void func_80070794(void)
{
}

void func_8007079C(void)
{
}

void func_800707A4(void)
{
}

void func_800707AC(void)
{
}

void func_800707B4(void)
{
}

void func_800707BC(void)
{
}

s32 func_800707C4(void)
{
    script->result = ARG(0) + script->result;
    STORE_RESULT();
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_80070840(void)
{
}

void func_80070848(void)
{
}

void func_80070850(void)
{
}

void func_80070858(void)
{
}

void func_80070860(void)
{
}

void func_80070868(void)
{
}

void func_80070870(void)
{
}

s32 func_80070878(void)
{
    STORE_RESULT();
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_800708D8(void)
{
}

void func_800708E0(void)
{
}

void func_800708E8(void)
{
}

void func_800708F0(void)
{
}

void func_800708F8(void)
{
}

void func_80070900(void)
{
}

void func_80070908(void)
{
}

void func_80070910(void)
{
}

void func_80070918(void)
{
}

void func_80070920(void)
{
}

void func_80070928(void)
{
}

void func_80070930(void)
{
}

void func_80070938(void)
{
}

void func_80070940(void)
{
}

void func_80070948(void)
{
}

s32 func_80070950(void)
{
    func_80062834(SLOT(0x1C), script->result, 0);
    return 2;
}

void func_80070978(void)
{
}

void func_80070980(void)
{
}

void func_80070988(void)
{
}

void func_80070990(void)
{
}

void func_80070998(void)
{
}

void func_800709A0(void)
{
}

void func_800709A8(void)
{
}

s32 func_800709B0(void)
{
    script->result = -script->result;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

s32 func_800709E4(void)
{
    script->result = !script->result;
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_80070A18(void)
{
}

s32 func_80070A20(void)
{
    func_80062834(SLOT(0x20), script->result, 0);
    return 2;
}

void func_80070A48(void)
{
}

void func_80070A50(void)
{
}

void func_80070A58(void)
{
}

void func_80070A60(void)
{
}

void func_80070A68(void)
{
}

s32 func_80070A70(void)
{
    if (script->result < 0)
    {
        script->result = -1;
    }
    else if (script->result > 0)
    {
        script->result = 1;
    }
    else
    {
        script->result = 0;
    }
    return 2;
}

s32 func_80070AAC(void)
{
    if (script->result < 0)
    {
        script->result = -script->result;
    }
    return 2;
}

s32 func_80070ACC(void)
{
    script->result = -script->result;
    return 2;
}

s32 func_80070AE4(void)
{
    script->result = !script->result;
    return 2;
}

s32 func_80070AFC(void)
{
    script->result = ~script->result;
    return 2;
}

s32 func_80070B14(void)
{
    if (script->result != ARG(0))
    {
        return -ARG(1);
    }
    return 2;
}

s32 func_80070B44(void)
{
    s32 count;
    s32 sum;
    ListNode *node;

    if (*(s32 *)SLOT(0x1C) == 0)
    {
        count = ARG(0);
        sum = 0;
        for (node = *(ListNode **)SLOT(0x20); node != 0; node = node->next)
        {
            sum += node->value;
        }
        count -= sum;
    }
    else
    {
        count = ARG(0) - func_80062988(SLOT(0x1C), -1);
    }
    if (count >= 0)
    {
        if (*(s32 *)SLOT(0x1C) != 0)
        {
            *func_800629E4(SLOT(0x1C), -1) = ARG(0);
        }
        while (count > 0)
        {
            func_80062834(SLOT(0x20), 0, 0);
            count--;
        }
    }
    return 2;
}
