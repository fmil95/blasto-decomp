.include "macro.inc"

/*
 * gtedraw.s: hand-written GTE polygon/sprite drawing routines, and a
 * scratchpad-stack routine that fills a grid of GTE-lit primitives.
 *
 * Not compiler output: these switch $sp to the scratchpad (0x1F8003FC),
 * save registers upwards from 0($sp)/0($fp), keep data in $gp and $fp,
 * set $ra by hand to return from shared tails, and use `break` stubs.
 * The original assembly is kept here and left out of progress tracking.
 *
 * Shared by BLASTO.EXE and BABES.EXE; the four hand-made return addresses
 * are absolute, so they differ per executable (VERSION_BABES).
 */

/* BABES.EXE: data these routines use, under its BABES name (the BLASTO name means something else there). */
.ifdef VERSION_BABES
.set D_800C0CAC, D_800C0BC4
.set D_800C6300, D_800C6218
.set D_800CDC10, D_babes_800CDB20
.set D_800CDC80, D_babes_800CDB90
.set D_800CDC84, D_babes_800CDB94
.set D_800CDD8C, D_babes_800CDC9C
.set D_800CDDA4, D_babes_800CDCB4
.set D_800CDE60, D_babes_800CDD70
.set D_800CDEB0, D_800CDDC0
.set D_800CDEBC, D_800CDDCC
.set D_800CDECC, D_800CDDDC
.endif

.set noat
.set noreorder

.section .text, "ax"


glabel func_8007CC2C
    addiu      $sp, $sp, -0x50
    sw         $fp, 0x48($sp)
    addu       $fp, $sp, $zero
    sw         $s0, 0x0($fp)
    sw         $s1, 0x4($fp)
    sw         $s2, 0x8($fp)
    sw         $s3, 0xC($fp)
    sw         $s4, 0x10($fp)
    sw         $s5, 0x14($fp)
    sw         $s6, 0x18($fp)
    sw         $s7, 0x1C($fp)
    lui        $t4, (0x1F800040 >> 16)
    ori        $t4, $t4, (0x1F800040 & 0xFFFF)
    lw         $v0, 0x280($a0)
    lui        $v1, (0x2FFFFFF >> 16)
    ori        $v1, $v1, (0x2FFFFFF & 0xFFFF)
    and        $v0, $v0, $v1
    lui        $v1, (0x30000000 >> 16)
    or         $v0, $v0, $v1
    sw         $v0, -0x18($t4)
    lw         $v0, 0x284($a0)
    nop
    sw         $v0, -0x14($t4)
    lui        $t0, %hi(D_800CDC80)
    lw         $t0, %lo(D_800CDC80)($t0)
    lui        $s1, %hi(D_800CDE60)
    lw         $s1, %lo(D_800CDE60)($s1)
    lui        $s4, %hi(D_800CDC10)
    lw         $s4, %lo(D_800CDC10)($s4)
    lui        $s5, %hi(D_800CDC84)
    lw         $s5, %lo(D_800CDC84)($s5)
    lui        $s6, %hi(D_800CDCC4)
    lw         $s6, %lo(D_800CDCC4)($s6)
    andi       $s4, $s4, 0x7
    lui        $t8, (0xFFFFFF >> 16)
    ori        $t8, $t8, (0xFFFFFF & 0xFFFF)
    lui        $t9, (0xFF000000 >> 16)
    bgez       $a1, .L8007CCDC
     addu      $t3, $a1, $zero
    lui        $v0, %hi(D_800CDE90)
    lw         $v0, %lo(D_800CDE90)($v0)
    nop
    lw         $t3, 0x1C($v0)
    nop
  .L8007CCDC:
    beqz       $t3, .L8007D094
     nop
    lui        $v1, %hi(D_800CDC9C)
    lw         $v1, %lo(D_800CDC9C)($v1)
    nop
    lw         $a0, 0x64($v1)
    nop
    addu       $a0, $a0, $t3
    sw         $a0, 0x64($v1)
    lui        $v0, %hi(D_800CDDA4)
    lw         $v0, %lo(D_800CDDA4)($v0)
    nop
    beqz       $v0, .L8007CD38
     nop
    ori        $t3, $t3, 0x1000
    lui        $a1, %hi(D_800CDEBC)
    lw         $a1, %lo(D_800CDEBC)($a1)
    lui        $a0, %hi(D_800CDEB0)
    lw         $a0, %lo(D_800CDEB0)($a0)
    lw         $v1, 0x0($v0)
    sw         $a1, -0x3C($t4)
    sw         $a0, -0x40($t4)
    sw         $v1, -0x38($t4)
  .L8007CD38:
    lui        $a2, %hi(D_800CDD98)
    lw         $a2, %lo(D_800CDD98)($a2)
  .L8007CD40:
    lw         $v1, 0x0($t0)
    lh         $a0, 0x4($t0)
    srl        $v0, $v1, 16
    andi       $v1, $v1, 0xFFFF
    sll        $a3, $v1, 2
    addu       $v1, $a3, $t4
    lw         $t5, 0x0($v1)
    sll        $t2, $v0, 2
    addu       $v0, $t2, $t4
    lw         $t6, 0x0($v0)
    sll        $s7, $a0, 2
    addu       $a0, $s7, $t4
    lw         $t7, 0x0($a0)
    mtc2       $t5, $12
    mtc2       $t6, $13
    mtc2       $t7, $14
    lui        $v1, (0x80034440 >> 16)
    ori        $v1, $v1, (0x80034440 & 0xFFFF)
    nclip
    lw         $a0, 0x8($t0)
    addu       $s2, $s4, $zero
    sra        $v0, $t5, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x4
    xor        $s2, $s2, $v0
    mfc2       $v0, $24
    mtc2       $a0, $0
    blez       $v0, .L8007CFAC
     addu      $t1, $a2, $zero
    sra        $v0, $t6, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x2
    xor        $s2, $s2, $v0
    sra        $v0, $t7, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x1
    xor        $s2, $s2, $v0
    lwc2       $1, 0xC($t0)
    lwc2       $2, 0x10($t0)
    lwc2       $3, 0x14($t0)
    lwc2       $4, 0x18($t0)
    lwc2       $5, 0x1C($t0)
    lwc2       $6, 0x20($t0)
    lui        $a1, (0x80034080 >> 16)
    ori        $a1, $a1, (0x80034080 & 0xFFFF)
    addu       $a0, $a3, $a1
    lw         $v1, 0x0($a0)
    ncct
    sw         $t5, 0x8($t1)
    sw         $t6, 0x10($t1)
    sw         $t7, 0x18($t1)
    lw         $a1, -0x14($t4)
    addiu      $v0, $s2, -0x7
    beqz       $v0, .L8007CE2C
     addiu     $v0, $zero, -0x20
    addiu      $v0, $zero, 0x380
  .L8007CE2C:
    addu       $v0, $v0, $a1
    addu       $v1, $v1, $v0
    srl        $v1, $v1, 1
    andi       $v1, $v1, 0x1FFC
    addu       $v1, $v1, $s6
    lw         $v0, 0x0($v1)
    lui        $a1, (0x6000000 >> 16)
    and        $a0, $v0, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, 0x0($v1)
    addiu      $a2, $a2, 0x1C
    andi       $v0, $t3, 0x1000
    beqz       $v0, .L8007CF40
     sw        $t1, -0x1C($t4)
    addu       $t1, $a2, $zero
    lw         $a0, -0x40($t4)
    lw         $a1, -0x3C($t4)
    lui        $s3, (0x80034080 >> 16)
    ori        $s3, $s3, (0x80034080 & 0xFFFF)
    sll        $v0, $t5, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $a3
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t5, $v0, $v1
    sll        $v0, $t6, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $t2
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t6, $v0, $v1
    sll        $v0, $t7, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $s7
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t7, $v0, $v1
    sw         $t5, 0x8($t1)
    sw         $t6, 0xC($t1)
    sw         $t7, 0x10($t1)
    lui        $v0, (0x20808080 >> 16)
    ori        $v0, $v0, (0x20808080 & 0xFFFF)
    sw         $v0, 0x4($t1)
    lw         $v1, -0x38($t4)
    lui        $a1, (0x4000000 >> 16)
    and        $a0, $v1, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, -0x38($t4)
    lw         $t1, -0x1C($t4)
    addiu      $a2, $a2, 0x14
  .L8007CF40:
    mfc2       $s3, $20
    swc2       $21, 0xC($t1)
    sw         $s3, 0x4($t1)
    swc2       $22, 0x14($t1)
    andi       $v0, $s2, 0x7
    xori       $v0, $v0, 0x7
    beqz       $v0, .L8007CF94
     lw        $v1, -0x18($t4)
    nop
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007CF74
     srl       $s2, $s2, 1
    sw         $v1, 0x14($t1)
  .L8007CF74:
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007CF84
     srl       $s2, $s2, 1
    sw         $v1, 0xC($t1)
  .L8007CF84:
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007CF94
     srl       $s2, $s2, 1
    sw         $v1, 0x4($t1)
  .L8007CF94:
    addiu      $t3, $t3, -0x1
    andi       $v0, $t3, 0xFFF
    bnez       $v0, .L8007CD40
     addiu     $t0, $t0, 0x24
    j          .L8007D094
     nop
  .L8007CFAC:
    andi       $v0, $t3, 0x1000
    beqz       $v0, .L8007D084
     addu      $t1, $a2, $zero
    lw         $a0, -0x40($t4)
    lw         $a1, -0x3C($t4)
    lui        $s3, (0x80034080 >> 16)
    ori        $s3, $s3, (0x80034080 & 0xFFFF)
    sll        $v0, $t5, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $a3
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t5, $v0, $v1
    sll        $v0, $t6, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $t2
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t6, $v0, $v1
    sll        $v0, $t7, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $s7
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t7, $v0, $v1
    sw         $t5, 0x8($t1)
    sw         $t6, 0xC($t1)
    sw         $t7, 0x10($t1)
    lui        $v0, (0x20808080 >> 16)
    ori        $v0, $v0, (0x20808080 & 0xFFFF)
    sw         $v0, 0x4($t1)
    lw         $v1, -0x38($t4)
    lui        $a1, (0x4000000 >> 16)
    and        $a0, $v1, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, -0x38($t4)
    addiu      $a2, $a2, 0x14
  .L8007D084:
    addiu      $t3, $t3, -0x1
    andi       $v0, $t3, 0xFFF
    bnez       $v0, .L8007CD40
     addiu     $t0, $t0, 0x24
  .L8007D094:
    lw         $v1, -0x38($t4)
    lui        $v0, %hi(D_800CDDA4)
    lw         $v0, %lo(D_800CDDA4)($v0)
    nop
    sw         $v1, 0x0($v0)
    lui        $at, %hi(D_800CDC80)
    sw         $t0, %lo(D_800CDC80)($at)
    lui        $at, %hi(D_800CDD98)
    sw         $a2, %lo(D_800CDD98)($at)
    lw         $s0, 0x0($fp)
    lw         $s1, 0x4($fp)
    lw         $s2, 0x8($fp)
    lw         $s3, 0xC($fp)
    lw         $s4, 0x10($fp)
    lw         $s5, 0x14($fp)
    lw         $s6, 0x18($fp)
    lw         $s7, 0x1C($fp)
    addu       $sp, $fp, $zero
    lw         $fp, 0x48($sp)
    addiu      $sp, $sp, 0x50
    jr         $ra
     nop
endlabel func_8007CC2C

glabel func_8007D0EC
    addiu      $sp, $sp, -0x50
    sw         $fp, 0x48($sp)
    addu       $fp, $sp, $zero
    sw         $s0, 0x0($fp)
    sw         $s1, 0x4($fp)
    sw         $s2, 0x8($fp)
    sw         $s3, 0xC($fp)
    sw         $s4, 0x10($fp)
    sw         $s5, 0x14($fp)
    sw         $s6, 0x18($fp)
    sw         $s7, 0x1C($fp)
    lui        $t4, (0x1F800040 >> 16)
    ori        $t4, $t4, (0x1F800040 & 0xFFFF)
    lw         $v0, 0x280($a0)
    lui        $v1, (0x2FFFFFF >> 16)
    ori        $v1, $v1, (0x2FFFFFF & 0xFFFF)
    and        $v0, $v0, $v1
    lui        $v1, (0x34000000 >> 16)
    or         $v0, $v0, $v1
    sw         $v0, -0x18($t4)
    lw         $v0, 0x284($a0)
    nop
    sw         $v0, -0x14($t4)
    lui        $t0, %hi(D_800CDC80)
    lw         $t0, %lo(D_800CDC80)($t0)
    lui        $s1, %hi(D_800CDE60)
    lw         $s1, %lo(D_800CDE60)($s1)
    lui        $s4, %hi(D_800CDC10)
    lw         $s4, %lo(D_800CDC10)($s4)
    lui        $s5, %hi(D_800CDC84)
    lw         $s5, %lo(D_800CDC84)($s5)
    lui        $s6, %hi(D_800CDCC4)
    lw         $s6, %lo(D_800CDCC4)($s6)
    andi       $s4, $s4, 0x7
    lui        $t8, (0xFFFFFF >> 16)
    ori        $t8, $t8, (0xFFFFFF & 0xFFFF)
    lui        $t9, (0xFF000000 >> 16)
    bgez       $a1, .L8007D19C
     addu      $t3, $a1, $zero
    lui        $v0, %hi(D_800CDE90)
    lw         $v0, %lo(D_800CDE90)($v0)
    nop
    lw         $t3, 0x24($v0)
    nop
  .L8007D19C:
    beqz       $t3, .L8007D590
     nop
    lui        $v1, %hi(D_800CDC9C)
    lw         $v1, %lo(D_800CDC9C)($v1)
    nop
    lw         $a0, 0x64($v1)
    nop
    addu       $a0, $a0, $t3
    sw         $a0, 0x64($v1)
    lui        $v0, %hi(D_800CDDA4)
    lw         $v0, %lo(D_800CDDA4)($v0)
    nop
    beqz       $v0, .L8007D1F8
     nop
    ori        $t3, $t3, 0x1000
    lui        $a1, %hi(D_800CDEBC)
    lw         $a1, %lo(D_800CDEBC)($a1)
    lui        $a0, %hi(D_800CDEB0)
    lw         $a0, %lo(D_800CDEB0)($a0)
    lw         $v1, 0x0($v0)
    sw         $a1, -0x3C($t4)
    sw         $a0, -0x40($t4)
    sw         $v1, -0x38($t4)
  .L8007D1F8:
    lui        $a2, %hi(D_800CDD98)
    lw         $a2, %lo(D_800CDD98)($a2)
  .L8007D200:
    lw         $v1, 0x0($t0)
    lh         $a0, 0x4($t0)
    srl        $v0, $v1, 16
    andi       $v1, $v1, 0xFFFF
    sll        $a3, $v1, 2
    addu       $v1, $a3, $t4
    lw         $t5, 0x0($v1)
    sll        $t2, $v0, 2
    addu       $v0, $t2, $t4
    lw         $t6, 0x0($v0)
    sll        $s7, $a0, 2
    addu       $a0, $s7, $t4
    lw         $t7, 0x0($a0)
    mtc2       $t5, $12
    mtc2       $t6, $13
    mtc2       $t7, $14
    lui        $v1, (0x80034440 >> 16)
    ori        $v1, $v1, (0x80034440 & 0xFFFF)
    nclip
    lw         $a0, 0x8($t0)
    addu       $s2, $s4, $zero
    sra        $v0, $t5, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x4
    xor        $s2, $s2, $v0
    mfc2       $v0, $24
    mtc2       $a0, $0
    blez       $v0, .L8007D4A8
     addu      $t1, $a2, $zero
    sra        $v0, $t6, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x2
    xor        $s2, $s2, $v0
    sra        $v0, $t7, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x1
    xor        $s2, $s2, $v0
    lwc2       $1, 0xC($t0)
    lwc2       $2, 0x10($t0)
    lwc2       $3, 0x14($t0)
    lwc2       $4, 0x18($t0)
    lwc2       $5, 0x1C($t0)
    lwc2       $6, 0x20($t0)
    lui        $a1, (0x80034080 >> 16)
    ori        $a1, $a1, (0x80034080 & 0xFFFF)
    addu       $a0, $a3, $a1
    lw         $v1, 0x0($a0)
    ncct
    sw         $t5, 0x8($t1)
    sw         $t6, 0x14($t1)
    sw         $t7, 0x20($t1)
    lw         $a1, -0x14($t4)
    addiu      $v0, $s2, -0x7
    beqz       $v0, .L8007D2EC
     addiu     $v0, $zero, -0x20
    addiu      $v0, $zero, 0x380
  .L8007D2EC:
    addu       $v0, $v0, $a1
    addu       $v1, $v1, $v0
    srl        $v1, $v1, 1
    andi       $v1, $v1, 0x1FFC
    addu       $v1, $v1, $s6
    lw         $v0, 0x0($v1)
    lui        $a1, (0x9000000 >> 16)
    and        $a0, $v0, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, 0x0($v1)
    addiu      $a2, $a2, 0x28
    andi       $v0, $t3, 0x1000
    beqz       $v0, .L8007D400
     sw        $t1, -0x1C($t4)
    addu       $t1, $a2, $zero
    lw         $a0, -0x40($t4)
    lw         $a1, -0x3C($t4)
    lui        $s3, (0x80034080 >> 16)
    ori        $s3, $s3, (0x80034080 & 0xFFFF)
    sll        $v0, $t5, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $a3
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t5, $v0, $v1
    sll        $v0, $t6, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $t2
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t6, $v0, $v1
    sll        $v0, $t7, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $s7
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t7, $v0, $v1
    sw         $t5, 0x8($t1)
    sw         $t6, 0xC($t1)
    sw         $t7, 0x10($t1)
    lui        $v0, (0x20808080 >> 16)
    ori        $v0, $v0, (0x20808080 & 0xFFFF)
    sw         $v0, 0x4($t1)
    lw         $v1, -0x38($t4)
    lui        $a1, (0x4000000 >> 16)
    and        $a0, $v1, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, -0x38($t4)
    lw         $t1, -0x1C($t4)
    addiu      $a2, $a2, 0x14
  .L8007D400:
    mfc2       $s3, $20
    swc2       $21, 0x10($t1)
    sw         $s3, 0x4($t1)
    swc2       $22, 0x1C($t1)
    lw         $a0, 0x34($t0)
    lw         $v0, 0x2C($t0)
    srl        $s0, $a0, 16
    beqz       $s0, .L8007D440
     lw        $v1, 0x30($t0)
    addiu      $s0, $s0, -0x1
    sll        $s0, $s0, 4
    srlv       $s0, $s5, $s0
    andi       $s0, $s0, 0xFFFF
    addu       $v0, $v0, $s0
    addu       $v1, $v1, $s0
    addu       $a0, $a0, $s0
  .L8007D440:
    sw         $v0, 0xC($t1)
    sw         $v1, 0x18($t1)
    sw         $a0, 0x24($t1)
    andi       $v0, $s2, 0x7
    xori       $v0, $v0, 0x7
    beqz       $v0, .L8007D490
     lw        $v1, -0x18($t4)
    nop
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007D470
     srl       $s2, $s2, 1
    sw         $v1, 0x1C($t1)
  .L8007D470:
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007D480
     srl       $s2, $s2, 1
    sw         $v1, 0x10($t1)
  .L8007D480:
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007D490
     srl       $s2, $s2, 1
    sw         $v1, 0x4($t1)
  .L8007D490:
    addiu      $t3, $t3, -0x1
    andi       $v0, $t3, 0xFFF
    bnez       $v0, .L8007D200
     addiu     $t0, $t0, 0x38
    j          .L8007D590
     nop
  .L8007D4A8:
    andi       $v0, $t3, 0x1000
    beqz       $v0, .L8007D580
     addu      $t1, $a2, $zero
    lw         $a0, -0x40($t4)
    lw         $a1, -0x3C($t4)
    lui        $s3, (0x80034080 >> 16)
    ori        $s3, $s3, (0x80034080 & 0xFFFF)
    sll        $v0, $t5, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $a3
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t5, $v0, $v1
    sll        $v0, $t6, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $t2
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t6, $v0, $v1
    sll        $v0, $t7, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $s7
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t7, $v0, $v1
    sw         $t5, 0x8($t1)
    sw         $t6, 0xC($t1)
    sw         $t7, 0x10($t1)
    lui        $v0, (0x20808080 >> 16)
    ori        $v0, $v0, (0x20808080 & 0xFFFF)
    sw         $v0, 0x4($t1)
    lw         $v1, -0x38($t4)
    lui        $a1, (0x4000000 >> 16)
    and        $a0, $v1, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, -0x38($t4)
    addiu      $a2, $a2, 0x14
  .L8007D580:
    addiu      $t3, $t3, -0x1
    andi       $v0, $t3, 0xFFF
    bnez       $v0, .L8007D200
     addiu     $t0, $t0, 0x38
  .L8007D590:
    lw         $v1, -0x38($t4)
    lui        $v0, %hi(D_800CDDA4)
    lw         $v0, %lo(D_800CDDA4)($v0)
    nop
    sw         $v1, 0x0($v0)
    lui        $at, %hi(D_800CDC80)
    sw         $t0, %lo(D_800CDC80)($at)
    lui        $at, %hi(D_800CDD98)
    sw         $a2, %lo(D_800CDD98)($at)
    lw         $s0, 0x0($fp)
    lw         $s1, 0x4($fp)
    lw         $s2, 0x8($fp)
    lw         $s3, 0xC($fp)
    lw         $s4, 0x10($fp)
    lw         $s5, 0x14($fp)
    lw         $s6, 0x18($fp)
    lw         $s7, 0x1C($fp)
    addu       $sp, $fp, $zero
    lw         $fp, 0x48($sp)
    addiu      $sp, $sp, 0x50
    jr         $ra
     nop
endlabel func_8007D0EC

glabel func_8007D5E8
    jr         $ra
    nop
endlabel func_8007D5E8

glabel func_8007D5F0
    jr         $ra
    nop
endlabel func_8007D5F0

glabel func_8007D5F8
    addiu      $a0, $zero, 0x20E
    break      1, 6
    jr         $ra
     nop
endlabel func_8007D5F8

glabel func_8007D608
    addiu      $sp, $sp, -0x50
    sw         $fp, 0x48($sp)
    addu       $fp, $sp, $zero
    sw         $s0, 0x0($fp)
    sw         $s1, 0x4($fp)
    sw         $s2, 0x8($fp)
    sw         $s3, 0xC($fp)
    sw         $s4, 0x10($fp)
    sw         $s5, 0x14($fp)
    sw         $s6, 0x18($fp)
    sw         $s7, 0x1C($fp)
    lui        $t4, (0x1F800040 >> 16)
    ori        $t4, $t4, (0x1F800040 & 0xFFFF)
    lw         $v0, 0x280($a0)
    lui        $v1, (0x2FFFFFF >> 16)
    ori        $v1, $v1, (0x2FFFFFF & 0xFFFF)
    and        $v0, $v0, $v1
    lui        $v1, (0x34000000 >> 16)
    or         $v0, $v0, $v1
    sw         $v0, -0x18($t4)
    lw         $v0, 0x284($a0)
    nop
    sw         $v0, -0x14($t4)
    lui        $t0, %hi(D_800CDC80)
    lw         $t0, %lo(D_800CDC80)($t0)
    lui        $s1, %hi(D_800CDE60)
    lw         $s1, %lo(D_800CDE60)($s1)
    lui        $s4, %hi(D_800CDC10)
    lw         $s4, %lo(D_800CDC10)($s4)
    lui        $s5, %hi(D_800CDC84)
    lw         $s5, %lo(D_800CDC84)($s5)
    lui        $s6, %hi(D_800CDCC4)
    lw         $s6, %lo(D_800CDCC4)($s6)
    andi       $s4, $s4, 0x7
    lui        $t8, (0xFFFFFF >> 16)
    ori        $t8, $t8, (0xFFFFFF & 0xFFFF)
    lui        $t9, (0xFF000000 >> 16)
    bgez       $a1, .L8007D6B8
     addu      $t3, $a1, $zero
    lui        $v0, %hi(D_800CDE90)
    lw         $v0, %lo(D_800CDE90)($v0)
    nop
    lw         $t3, 0x58($v0)
    nop
  .L8007D6B8:
    beqz       $t3, .L8007DA90
     nop
    lui        $v1, %hi(D_800CDC9C)
    lw         $v1, %lo(D_800CDC9C)($v1)
    nop
    lw         $a0, 0x64($v1)
    nop
    addu       $a0, $a0, $t3
    sw         $a0, 0x64($v1)
    lui        $v0, %hi(D_800CDDA4)
    lw         $v0, %lo(D_800CDDA4)($v0)
    nop
    beqz       $v0, .L8007D714
     nop
    ori        $t3, $t3, 0x1000
    lui        $a1, %hi(D_800CDEBC)
    lw         $a1, %lo(D_800CDEBC)($a1)
    lui        $a0, %hi(D_800CDEB0)
    lw         $a0, %lo(D_800CDEB0)($a0)
    lw         $v1, 0x0($v0)
    sw         $a1, -0x3C($t4)
    sw         $a0, -0x40($t4)
    sw         $v1, -0x38($t4)
  .L8007D714:
    lui        $a2, %hi(D_800CDD98)
    lw         $a2, %lo(D_800CDD98)($a2)
  .L8007D71C:
    lw         $v1, 0x0($t0)
    lh         $a0, 0x4($t0)
    srl        $v0, $v1, 16
    andi       $v1, $v1, 0xFFFF
    sll        $a3, $v1, 2
    addu       $v1, $a3, $t4
    lw         $t5, 0x0($v1)
    sll        $t2, $v0, 2
    addu       $v0, $t2, $t4
    lw         $t6, 0x0($v0)
    sll        $s7, $a0, 2
    addu       $a0, $s7, $t4
    lw         $t7, 0x0($a0)
    mtc2       $t5, $12
    mtc2       $t6, $13
    mtc2       $t7, $14
    lui        $v1, (0x80034440 >> 16)
    ori        $v1, $v1, (0x80034440 & 0xFFFF)
    nclip
    lw         $a0, 0x8($t0)
    addu       $s2, $s4, $zero
    sra        $v0, $t5, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x4
    xor        $s2, $s2, $v0
    mfc2       $v0, $24
    mtc2       $a0, $0
    blez       $v0, .L8007D9A8
     mtc2      $a1, $1
    addu       $t1, $a2, $zero
    sra        $v0, $t6, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x2
    xor        $s2, $s2, $v0
    sra        $v0, $t7, 16
    subu       $v0, $v0, $s1
    sra        $v0, $v0, 31
    andi       $v0, $v0, 0x1
    xor        $s2, $s2, $v0
    lwc2       $1, 0xC($t0)
    sw         $t6, 0x14($t1)
    sw         $t7, 0x20($t1)
    mvmva      1, 0, 0, 0, 0
    lw         $a1, -0x14($t4)
    addiu      $v0, $s2, -0x7
    beqz       $v0, .L8007D7E4
     addiu     $v0, $zero, -0x20
    addiu      $v0, $zero, 0x380
  .L8007D7E4:
    addu       $v0, $v0, $a1
    lui        $a1, (0x80034080 >> 16)
    ori        $a1, $a1, (0x80034080 & 0xFFFF)
    addu       $a0, $a3, $a1
    lw         $v1, 0x0($a0)
    lui        $a1, (0x9000000 >> 16)
    addu       $v1, $v1, $v0
    srl        $v1, $v1, 1
    andi       $v1, $v1, 0x1FFC
    addu       $v1, $v1, $s6
    lw         $v0, 0x0($v1)
    nop
    and        $a0, $v0, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, 0x0($v1)
    mfc2       $a0, $25
    mfc2       $a1, $26
    lw         $s3, 0x20($t0)
    lwc2       $0, 0x10($t0)
    lwc2       $1, 0x14($t0)
    sw         $s3, 0x10($t1)
    sw         $s3, 0x1C($t1)
    mvmva      1, 0, 0, 0, 0
    lui        $s0, %hi(D_800C0CAC)
    addiu      $s0, $s0, %lo(D_800C0CAC)
    sra        $a0, $a0, 5
    addi       $a0, $a0, -0x400
    negu       $a0, $a0
    andi       $a0, $a0, 0x7FE
    addu       $a0, $a0, $s0
    lh         $v0, 0x0($a0)
    sra        $a1, $a1, 5
    addi       $a1, $a1, -0x400
    negu       $a1, $a1
    andi       $a1, $a1, 0x7FE
    addu       $a1, $a1, $s0
    lh         $v1, 0x0($a1)
    lui        $a0, (0x700000 >> 16)
    sra        $v0, $v0, 5
    andi       $v0, $v0, 0xFF
    sll        $v1, $v1, 3
    andi       $v1, $v1, 0xFF00
    or         $v0, $v0, $v1
    or         $v0, $v0, $a0
    sw         $v0, 0xC($t1)
    sw         $t5, 0x8($t1)
    sw         $s3, 0x4($t1)
    mfc2       $a0, $25
    mfc2       $a1, $26
    lwc2       $0, 0x18($t0)
    lwc2       $1, 0x1C($t0)
    addiu      $a2, $a2, 0x28
    nop
    mvmva      1, 0, 0, 0, 0
    sra        $a0, $a0, 5
    addi       $a0, $a0, -0x400
    negu       $a0, $a0
    andi       $a0, $a0, 0x7FE
    addu       $a0, $a0, $s0
    lh         $v0, 0x0($a0)
    sra        $a1, $a1, 5
    addi       $a1, $a1, -0x400
    negu       $a1, $a1
    andi       $a1, $a1, 0x7FE
    addu       $a1, $a1, $s0
    lh         $v1, 0x0($a1)
    lui        $a0, (0xB80000 >> 16)
    sra        $v0, $v0, 5
    andi       $v0, $v0, 0xFF
    sll        $v1, $v1, 3
    andi       $v1, $v1, 0xFF00
    or         $v0, $v0, $v1
    or         $v0, $v0, $a0
    sw         $v0, 0x18($t1)
    andi       $v0, $s2, 0x7
    xori       $v0, $v0, 0x7
    beqz       $v0, .L8007D958
     lw        $v1, -0x18($t4)
    nop
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007D938
     srl       $s2, $s2, 1
    sw         $v1, 0x1C($t1)
  .L8007D938:
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007D948
     srl       $s2, $s2, 1
    sw         $v1, 0x10($t1)
  .L8007D948:
    andi       $v0, $s2, 0x1
    bnez       $v0, .L8007D958
     srl       $s2, $s2, 1
    sw         $v1, 0x4($t1)
  .L8007D958:
    mfc2       $a0, $25
    mfc2       $a1, $26
    sra        $a0, $a0, 5
    addi       $a0, $a0, -0x400
    negu       $a0, $a0
    andi       $a0, $a0, 0x7FE
    addu       $a0, $a0, $s0
    lh         $v0, 0x0($a0)
    sra        $a1, $a1, 5
    addi       $a1, $a1, -0x400
    negu       $a1, $a1
    andi       $a1, $a1, 0x7FE
    addu       $a1, $a1, $s0
    lh         $v1, 0x0($a1)
    sra        $v0, $v0, 5
    andi       $v0, $v0, 0xFF
    sll        $v1, $v1, 3
    andi       $v1, $v1, 0xFF00
    or         $v0, $v0, $v1
    sw         $v0, 0x24($t1)
  .L8007D9A8:
    andi       $v0, $t3, 0x1000
    beqz       $v0, .L8007DA80
     addu      $t1, $a2, $zero
    lw         $a0, -0x40($t4)
    lw         $a1, -0x3C($t4)
    lui        $s3, (0x80034080 >> 16)
    ori        $s3, $s3, (0x80034080 & 0xFFFF)
    sll        $v0, $t5, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $a3
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t5, $v0, $v1
    sll        $v0, $t6, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $t2
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t6, $v0, $v1
    sll        $v0, $t7, 16
    sra        $v0, $v0, 17
    subu       $v0, $v0, $a0
    addu       $v1, $s3, $s7
    lw         $v1, 0x0($v1)
    andi       $v0, $v0, 0xFFFF
    negu       $v1, $v1
    sra        $v1, $v1, 3
    addu       $v1, $v1, $a1
    sll        $v1, $v1, 16
    or         $t7, $v0, $v1
    sw         $t5, 0x8($t1)
    sw         $t6, 0xC($t1)
    sw         $t7, 0x10($t1)
    lui        $v0, (0x20808080 >> 16)
    ori        $v0, $v0, (0x20808080 & 0xFFFF)
    sw         $v0, 0x4($t1)
    lw         $v1, -0x38($t4)
    lui        $a1, (0x4000000 >> 16)
    and        $a0, $v1, $t8
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t1)
    and        $a1, $t1, $t8
    sw         $a1, -0x38($t4)
    addiu      $a2, $a2, 0x14
  .L8007DA80:
    addiu      $t3, $t3, -0x1
    andi       $v0, $t3, 0xFFF
    bnez       $v0, .L8007D71C
     addiu     $t0, $t0, 0x24
  .L8007DA90:
    lw         $v1, -0x38($t4)
    lui        $v0, %hi(D_800CDDA4)
    lw         $v0, %lo(D_800CDDA4)($v0)
    nop
    sw         $v1, 0x0($v0)
    lui        $at, %hi(D_800CDC80)
    sw         $t0, %lo(D_800CDC80)($at)
    lui        $at, %hi(D_800CDD98)
    sw         $a2, %lo(D_800CDD98)($at)
    lw         $s0, 0x0($fp)
    lw         $s1, 0x4($fp)
    lw         $s2, 0x8($fp)
    lw         $s3, 0xC($fp)
    lw         $s4, 0x10($fp)
    lw         $s5, 0x14($fp)
    lw         $s6, 0x18($fp)
    lw         $s7, 0x1C($fp)
    addu       $sp, $fp, $zero
    lw         $fp, 0x48($sp)
    addiu      $sp, $sp, 0x50
    jr         $ra
     nop
endlabel func_8007D608

glabel func_8007DAE8
    addu       $v0, $sp, $zero
    lui        $sp, (0x1F8003FC >> 16)
    ori        $sp, $sp, (0x1F8003FC & 0xFFFF)
    sw         $v0, 0x0($sp)
    addiu      $sp, $sp, -0x2C
    sw         $s0, 0x0($sp)
    sw         $s1, 0x4($sp)
    sw         $s2, 0x8($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x10($sp)
    sw         $s5, 0x14($sp)
    sw         $s6, 0x18($sp)
    sw         $s7, 0x1C($sp)
    sw         $fp, 0x20($sp)
    sw         $gp, 0x24($sp)
    sw         $ra, 0x28($sp)
    lui        $t9, (0x1F800094 >> 16)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lh         $v1, 0x14E($v0)
    nop
    sw         $v1, (0x1F800088 & 0xFFFF)($t9)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lw         $v1, 0x170($v0)
    nop
    sll        $v1, $v1, 8
    sw         $v1, (0x1F80007C & 0xFFFF)($t9)
    sw         $a2, (0x1F800094 & 0xFFFF)($t9)
    sll        $a3, $a3, 1
    sw         $a3, (0x1F800098 & 0xFFFF)($t9)
    lh         $t0, 0x8($a0)
    nop
    beqz       $t0, .L8007DFD0
     nop
    lui        $v0, %hi(D_800CDECC)
    lw         $v0, %lo(D_800CDECC)($v0)
    nop
    addu       $v0, $v0, $t0
    lui        $at, %hi(D_800CDECC)
    sw         $v0, %lo(D_800CDECC)($at)
    lw         $t1, 0x0($a0)
    nop
    addiu      $t1, $t1, 0x60
    addiu      $s1, $zero, 0x251C
    lui        $s0, %hi(D_800CDC9C)
    lw         $s0, %lo(D_800CDC9C)($s0)
    nop
    lw         $s0, 0x488($s0)
    nop
    beqz       $s0, .L8007DBD4
     nop
    lw         $s0, 0x90($s0)
    nop
    beqz       $s0, .L8007DBD4
     nop
    addu       $s1, $s0, $zero
  .L8007DBD4:
    sw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    subu       $s0, $s0, $s1
    lh         $s1, 0xA($t1)
  .L8007DBE8:
    addiu      $t0, $t0, -0x1
    slt        $at, $s0, $s1
    bnez       $at, .L8007DC08
     addiu     $t1, $t1, 0x2C
    bnez       $t0, .L8007DBE8
     lh        $s1, 0xA($t1)
    j          .L8007DFD0
     nop
  .L8007DC08:
    addiu      $t0, $t0, 0x1
    addiu      $t1, $t1, -0x2C
    lw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    addu       $s0, $s0, $s1
    addiu      $s2, $zero, 0x2C
    multu      $t0, $s2
    nop
    nop
    mflo       $s2
    addiu      $s2, $s2, -0x2C
    addu       $s2, $s2, $t1
    lh         $s1, 0xA($s2)
  .L8007DC40:
    addiu      $t0, $t0, -0x1
    slt        $at, $s1, $s0
    bnez       $at, .L8007DC60
     addiu     $s2, $s2, -0x2C
    bnez       $t0, .L8007DC40
     lh        $s1, 0xA($s2)
    j          .L8007DFD0
     nop
  .L8007DC60:
    addiu      $t0, $t0, 0x1
    lui        $t2, %hi(D_800CDCC4)
    lw         $t2, %lo(D_800CDCC4)($t2)
    lui        $t3, (0xFFFFFF >> 16)
    ori        $t3, $t3, (0xFFFFFF & 0xFFFF)
    lui        $t4, %hi(D_800CDD98)
    lw         $t4, %lo(D_800CDD98)($t4)
    lui        $t6, %hi(D_800CDD8C)
    lw         $t6, %lo(D_800CDD8C)($t6)
    lui        $s4, (0x1F80002C >> 16)
    lw         $s4, (0x1F80002C & 0xFFFF)($s4)
  .L8007DC8C:
    lw         $t7, 0x1C($t1)
    lw         $v0, 0xC($t1)
    lwc2       $0, 0x8($t1)
    lwc2       $2, 0x10($t1)
    lwc2       $3, 0x14($t1)
    lwc2       $4, 0x18($t1)
    mtc2       $t7, $5
    mtc2       $v0, $1
    nop
    nop
  .L8007DCB4:
    rtpt
    lw         $t8, 0x34($t1)
    lw         $gp, 0x38($t1)
    lw         $s5, 0x3C($t1)
    lw         $s6, 0x40($t1)
    addiu      $t0, $t0, -0x1
    addiu      $t1, $t1, 0x2C
    nclip
    lw         $s7, 0x18($t1)
    lw         $fp, 0x1C($t1)
    mfc2       $v1, $24
    mtc2       $t8, $0
    blez       $v1, .L8007DF94
     mtc2      $gp, $1
    mfc2       $s0, $12
    mfc2       $s1, $13
    mfc2       $s2, $14
    srl        $a0, $t7, 11
    andi       $a0, $a0, 0x1E0
    avsz3
    lw         $v0, (0x1F800088 & 0xFFFF)($t9)
    lw         $a1, (0x1F80007C & 0xFFFF)($t9)
    beqz       $v0, .L8007DD84
     sra       $v0, $s0, 14
    lui        $a2, %hi(D_800C6300)
    addiu      $a2, $a2, %lo(D_800C6300)
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s0, $s0, $v0
    sra        $v0, $s1, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s1, $s1, $v0
    sra        $v0, $s2, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s2, $s2, $v0
  .L8007DD84:
    sw         $s0, 0x8($t4)
    sw         $s1, 0x10($t4)
    sw         $s2, 0x18($t4)
    mfc2       $t5, $7
    addu       $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8007DDB0
     addiu     $v1, $zero, -0x7D0
    negu       $v0, $v0
  .L8007DDB0:
    addu       $t5, $t5, $v0
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    mfc2       $s0, $17
    mfc2       $s1, $18
    mfc2       $s2, $19
    addiu      $v0, $s0, -0x30
    addiu      $v1, $s1, -0x30
    and        $v0, $v0, $v1
    addiu      $v1, $s2, -0x30
    and        $v0, $v0, $v1
    bltz       $v0, .L8007DF94
     nop
    slti       $at, $s3, -0x7D0
    beqz       $at, .L8007DE64
     addu      $v0, $a0, $t5
    lw         $s0, -0xC($t1)
    lw         $s1, -0x8($t1)
    lw         $s2, -0x4($t1)
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x6000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    addiu      $t4, $t4, 0x1C
    sw         $s0, -0x18($t4)
    sw         $s1, -0x10($t4)
    sw         $s2, -0x8($t4)
    mtc2       $s5, $2
    mtc2       $s6, $3
    mtc2       $s7, $4
    mtc2       $fp, $5
    addu       $v0, $gp, $zero
    bnez       $t0, .L8007DCB4
     addu      $t7, $fp, $zero
    j          .L8007DFC8
     nop
  .L8007DE64:
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    lw         $v0, -0xC($t1)
    subu       $s0, $s0, $t6
    sll        $s0, $s0, 2
    bgez       $s0, .L8007DE90
     mtc2      $v0, $6
    addu       $s0, $zero, $zero
  .L8007DE90:
    slti       $at, $s0, 0x1000
    bnez       $at, .L8007DEA0
     sll       $v0, $v0, 6
    addiu      $s0, $zero, 0x1000
  .L8007DEA0:
    bltz       $v0, .L8007DECC
     sll       $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $21
    srl        $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $22
    srl        $v0, $s4, 12
    andi       $v0, $v0, 0xFF0
    j          .L8007DED8
     ctc2      $v0, $23
  .L8007DECC:
    ctc2       $zero, $21
    ctc2       $zero, $22
    ctc2       $zero, $23
  .L8007DED8:
    mtc2       $s0, $8
    subu       $s1, $s1, $t6
    sll        $s1, $s1, 2
    dpcs
    bgez       $s1, .L8007DEF4
     lw        $v0, -0x8($t1)
    addu       $s1, $zero, $zero
  .L8007DEF4:
    slti       $at, $s1, 0x1000
    bnez       $at, .L8007DF04
     nop
    addiu      $s1, $zero, 0x1000
  .L8007DF04:
    swc2       $22, 0x4($t4)
    mtc2       $v0, $6
    mtc2       $s1, $8
    subu       $s2, $s2, $t6
    sll        $s2, $s2, 2
    dpcs
    bgez       $s2, .L8007DF28
     lw        $v0, -0x4($t1)
    addu       $s2, $zero, $zero
  .L8007DF28:
    slti       $at, $s2, 0x1000
    bnez       $at, .L8007DF38
     nop
    addiu      $s2, $zero, 0x1000
  .L8007DF38:
    swc2       $22, 0xC($t4)
    mtc2       $v0, $6
    mtc2       $s2, $8
    addu       $v0, $t2, $t5
    and        $a2, $t4, $t3
    dpcs
    lw         $v1, 0x0($v0)
    lui        $a1, (0x6000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    sw         $a2, 0x0($v0)
    addiu      $t4, $t4, 0x1C
    swc2       $22, -0x8($t4)
    mtc2       $s5, $2
    mtc2       $s6, $3
    mtc2       $s7, $4
    mtc2       $fp, $5
    addu       $v0, $gp, $zero
    bnez       $t0, .L8007DCB4
     addu      $t7, $fp, $zero
    j          .L8007DFC8
     nop
  .L8007DF94:
    mtc2       $s5, $2
    mtc2       $s6, $3
    mtc2       $s7, $4
    mtc2       $fp, $5
    addu       $v0, $gp, $zero
    bnez       $t0, .L8007DCB4
     addu      $t7, $fp, $zero
    j          .L8007DFC8
     nop
    bnez       $t0, .L8007DC8C
     addiu     $t4, $t4, 0x1C
    bnez       $t0, .L8007DC8C
     nop
  .L8007DFC8:
    lui        $at, %hi(D_800CDD98)
    sw         $t4, %lo(D_800CDD98)($at)
  .L8007DFD0:
    lw         $s0, 0x0($sp)
    lw         $s1, 0x4($sp)
    lw         $s2, 0x8($sp)
    lw         $s3, 0xC($sp)
    lw         $s4, 0x10($sp)
    lw         $s5, 0x14($sp)
    lw         $s6, 0x18($sp)
    lw         $s7, 0x1C($sp)
    lw         $fp, 0x20($sp)
    lw         $gp, 0x24($sp)
    lw         $ra, 0x28($sp)
    addiu      $sp, $sp, 0x2C
    lw         $sp, 0x0($sp)
    jr         $ra
     nop
endlabel func_8007DAE8

glabel func_8007E00C
    addu       $v0, $sp, $zero
    lui        $sp, (0x1F8003FC >> 16)
    ori        $sp, $sp, (0x1F8003FC & 0xFFFF)
    sw         $v0, 0x0($sp)
    addiu      $sp, $sp, -0x2C
    sw         $s0, 0x0($sp)
    sw         $s1, 0x4($sp)
    sw         $s2, 0x8($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x10($sp)
    sw         $s5, 0x14($sp)
    sw         $s6, 0x18($sp)
    sw         $s7, 0x1C($sp)
    sw         $fp, 0x20($sp)
    sw         $gp, 0x24($sp)
    sw         $ra, 0x28($sp)
    lui        $t9, (0x1F80008C >> 16)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lh         $v1, 0x14E($v0)
    nop
    sw         $v1, (0x1F800088 & 0xFFFF)($t9)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lw         $v1, 0x170($v0)
    nop
    sll        $v1, $v1, 8
    sw         $v1, (0x1F80007C & 0xFFFF)($t9)
    sw         $a2, (0x1F800094 & 0xFFFF)($t9)
    sll        $a3, $a3, 1
    sw         $a3, (0x1F800098 & 0xFFFF)($t9)
    beqz       $a1, .L8007E12C
     nop
    lh         $t0, 0xC($a0)
    nop
    beqz       $t0, .L8007E640
     nop
    lh         $v0, 0x8($a0)
    addiu      $v1, $zero, 0x2C
    multu      $v0, $v1
    lw         $t1, 0x0($a0)
    nop
    mflo       $v1
    lh         $t2, 0xE($a0)
    addiu      $a1, $zero, 0x20
    multu      $t2, $a1
    nop
    nop
    mflo       $v0
    addu       $t1, $t1, $v1
    addu       $t1, $t1, $v0
    lh         $v0, 0xA($a0)
    addiu      $v1, $zero, 0x38
    multu      $v0, $v1
    nop
    nop
    mflo       $v1
    lh         $t2, 0x10($a0)
    addiu      $a1, $zero, 0x20
    multu      $t2, $a1
    nop
    nop
    mflo       $v0
    addu       $t1, $t1, $v1
    addu       $t1, $t1, $v0
    addiu      $t1, $t1, 0x60
    addiu      $v0, $zero, 0x1
    sw         $v0, (0x1F800090 & 0xFFFF)($t9)
    j          .L8007E240
     nop
  .L8007E12C:
    lh         $t0, 0xA($a0)
    nop
    beqz       $t0, .L8007E640
     nop
    lh         $v0, 0x8($a0)
    addiu      $v1, $zero, 0x2C
    multu      $v0, $v1
    lw         $t1, 0x0($a0)
    nop
    mflo       $v1
    lh         $a0, 0xE($a0)
    addiu      $a1, $zero, 0x20
    multu      $a0, $a1
    nop
    nop
    mflo       $v0
    addu       $t1, $t1, $v1
    addu       $t1, $t1, $v0
    addiu      $t1, $t1, 0x60
    addiu      $s1, $zero, 0x251C
    lui        $s0, %hi(D_800CDC9C)
    lw         $s0, %lo(D_800CDC9C)($s0)
    nop
    lw         $s0, 0x488($s0)
    nop
    beqz       $s0, .L8007E1AC
     nop
    lw         $s0, 0x90($s0)
    nop
    beqz       $s0, .L8007E1AC
     nop
    addu       $s1, $s0, $zero
  .L8007E1AC:
    sw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    subu       $s0, $s0, $s1
    lh         $s1, 0xA($t1)
  .L8007E1C0:
    addiu      $t0, $t0, -0x1
    slt        $at, $s0, $s1
    bnez       $at, .L8007E1E0
     addiu     $t1, $t1, 0x38
    bnez       $t0, .L8007E1C0
     lh        $s1, 0xA($t1)
    j          .L8007E640
     nop
  .L8007E1E0:
    addiu      $t0, $t0, 0x1
    addiu      $t1, $t1, -0x38
    lw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    addu       $s0, $s0, $s1
    addiu      $s2, $zero, 0x38
    multu      $t0, $s2
    nop
    nop
    mflo       $s2
    addiu      $s2, $s2, -0x38
    addu       $s2, $s2, $t1
    lh         $s1, 0xA($s2)
  .L8007E218:
    addiu      $t0, $t0, -0x1
    slt        $at, $s1, $s0
    bnez       $at, .L8007E238
     addiu     $s2, $s2, -0x38
    bnez       $t0, .L8007E218
     lh        $s1, 0xA($s2)
    j          .L8007E640
     nop
  .L8007E238:
    addiu      $t0, $t0, 0x1
    sw         $zero, (0x1F800090 & 0xFFFF)($t9)
  .L8007E240:
    lui        $v0, %hi(D_800CDECC)
    lw         $v0, %lo(D_800CDECC)($v0)
    nop
    addu       $v0, $v0, $t0
    lui        $at, %hi(D_800CDECC)
    sw         $v0, %lo(D_800CDECC)($at)
    lui        $t2, %hi(D_800CDCC4)
    lw         $t2, %lo(D_800CDCC4)($t2)
    lui        $t3, (0xFFFFFF >> 16)
    ori        $t3, $t3, (0xFFFFFF & 0xFFFF)
    lui        $t4, %hi(D_800CDD98)
    lw         $t4, %lo(D_800CDD98)($t4)
    lui        $t6, %hi(D_800CDD8C)
    lw         $t6, %lo(D_800CDD8C)($t6)
    lui        $s4, (0x1F80002C >> 16)
    lw         $s4, (0x1F80002C & 0xFFFF)($s4)
  .L8007E280:
    lw         $t7, 0x1C($t1)
    lw         $v0, 0xC($t1)
    lwc2       $0, 0x8($t1)
    lwc2       $1, 0xC($t1)
    lwc2       $2, 0x10($t1)
    lwc2       $3, 0x14($t1)
    lwc2       $4, 0x18($t1)
    mtc2       $t7, $5
    mtc2       $v0, $1
    nop
    nop
  .L8007E2AC:
    rtpt
    lw         $t8, 0x40($t1)
    lw         $gp, 0x44($t1)
    lw         $s5, 0x48($t1)
    lw         $s6, 0x4C($t1)
    lw         $v1, (0x1F800090 & 0xFFFF)($t9)
    addiu      $t0, $t0, -0x1
    bnez       $v1, .L8007E67C
     addiu     $t1, $t1, 0x38
    nclip
  .L8007E2D4:
    lw         $s7, 0x18($t1)
    lw         $fp, 0x1C($t1)
    mfc2       $v1, $24
    mtc2       $t8, $0
    blez       $v1, .L8007E604
     mtc2      $gp, $1
    sll        $v1, $v0, 6
    bgez       $v1, .L8007E30C
     sw        $zero, (0x1F80008C & 0xFFFF)($t9)
    lw         $v1, (0x1F80007C & 0xFFFF)($t9)
    nop
    srl        $v1, $v1, 8
    andi       $v1, $v1, 0x1F
    sw         $v1, (0x1F80008C & 0xFFFF)($t9)
  .L8007E30C:
    mfc2       $s0, $12
    mfc2       $s1, $13
    mfc2       $s2, $14
    srl        $a0, $t7, 11
    andi       $a0, $a0, 0x1E0
    avsz3
    lw         $v0, (0x1F800088 & 0xFFFF)($t9)
    lw         $a1, (0x1F80007C & 0xFFFF)($t9)
    beqz       $v0, .L8007E3A4
     sra       $v0, $s0, 14
    lui        $a2, %hi(D_800C6300)
    addiu      $a2, $a2, %lo(D_800C6300)
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s0, $s0, $v0
    sra        $v0, $s1, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s1, $s1, $v0
    sra        $v0, $s2, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s2, $s2, $v0
  .L8007E3A4:
    sw         $s0, 0x8($t4)
    sw         $s1, 0x14($t4)
    sw         $s2, 0x20($t4)
    mfc2       $t5, $7
    addu       $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8007E3D0
     addiu     $v1, $zero, -0x7D0
    negu       $v0, $v0
  .L8007E3D0:
    addu       $t5, $t5, $v0
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    mfc2       $s0, $17
    mfc2       $s1, $18
    mfc2       $s2, $19
    addiu      $v0, $s0, -0x30
    addiu      $v1, $s1, -0x30
    and        $v0, $v0, $v1
    addiu      $v1, $s2, -0x30
    and        $v0, $v0, $v1
    bltz       $v0, .L8007E604
     nop
    slti       $at, $s3, -0x7D0
    beqz       $at, .L8007E4AC
     addu      $v0, $a0, $t5
    lw         $s0, -0x18($t1)
    lw         $s1, -0x14($t1)
    lw         $s2, -0x10($t1)
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x9000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    addiu      $t4, $t4, 0x28
    sw         $s0, -0x24($t4)
    sw         $s1, -0x18($t4)
    sw         $s2, -0xC($t4)
    mtc2       $s5, $2
    mtc2       $s6, $3
    mtc2       $s7, $4
    mtc2       $fp, $5
    lw         $v0, (0x1F80008C & 0xFFFF)($t9)
    lw         $s0, -0xC($t1)
    lw         $s1, -0x8($t1)
    lw         $s2, -0x4($t1)
    addu       $s0, $s0, $v0
    addu       $s1, $s1, $v0
    addu       $s2, $s2, $v0
    addu       $t7, $fp, $zero
    addu       $v0, $gp, $zero
    sw         $s0, -0x1C($t4)
    sw         $s1, -0x10($t4)
    bnez       $t0, .L8007E2AC
     sw        $s2, -0x4($t4)
    j          .L8007E638
     nop
  .L8007E4AC:
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    lw         $v0, -0x18($t1)
    subu       $s0, $s0, $t6
    sll        $s0, $s0, 2
    bgez       $s0, .L8007E4D8
     mtc2      $v0, $6
    addu       $s0, $zero, $zero
  .L8007E4D8:
    slti       $at, $s0, 0x1000
    bnez       $at, .L8007E4E8
     sll       $v0, $v0, 6
    addiu      $s0, $zero, 0x1000
  .L8007E4E8:
    bltz       $v0, .L8007E514
     sll       $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $21
    srl        $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $22
    srl        $v0, $s4, 12
    andi       $v0, $v0, 0xFF0
    j          .L8007E520
     ctc2      $v0, $23
  .L8007E514:
    ctc2       $zero, $21
    ctc2       $zero, $22
    ctc2       $zero, $23
  .L8007E520:
    mtc2       $s0, $8
    subu       $s1, $s1, $t6
    sll        $s1, $s1, 2
    dpcs
    bgez       $s1, .L8007E53C
     lw        $v0, -0x14($t1)
    addu       $s1, $zero, $zero
  .L8007E53C:
    slti       $at, $s1, 0x1000
    bnez       $at, .L8007E54C
     nop
    addiu      $s1, $zero, 0x1000
  .L8007E54C:
    swc2       $22, 0x4($t4)
    mtc2       $v0, $6
    mtc2       $s1, $8
    subu       $s2, $s2, $t6
    sll        $s2, $s2, 2
    dpcs
    bgez       $s2, .L8007E570
     lw        $v0, -0x10($t1)
    addu       $s2, $zero, $zero
  .L8007E570:
    slti       $at, $s2, 0x1000
    bnez       $at, .L8007E580
     nop
    addiu      $s2, $zero, 0x1000
  .L8007E580:
    swc2       $22, 0x10($t4)
    mtc2       $v0, $6
    mtc2       $s2, $8
    addu       $v0, $t2, $t5
    and        $a2, $t4, $t3
    dpcs
    lw         $v1, 0x0($v0)
    lui        $a1, (0x9000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    sw         $a2, 0x0($v0)
    addiu      $t4, $t4, 0x28
    swc2       $22, -0xC($t4)
    mtc2       $s5, $2
    mtc2       $s6, $3
    mtc2       $s7, $4
    mtc2       $fp, $5
    lw         $v0, (0x1F80008C & 0xFFFF)($t9)
    lw         $s0, -0xC($t1)
    lw         $s1, -0x8($t1)
    lw         $s2, -0x4($t1)
    addu       $s0, $s0, $v0
    addu       $s1, $s1, $v0
    addu       $s2, $s2, $v0
    sw         $s0, -0x1C($t4)
    sw         $s1, -0x10($t4)
    addu       $t7, $fp, $zero
    addu       $v0, $gp, $zero
    bnez       $t0, .L8007E2AC
     sw        $s2, -0x4($t4)
    j          .L8007E638
     nop
  .L8007E604:
    mtc2       $s5, $2
    mtc2       $s6, $3
    mtc2       $s7, $4
    mtc2       $fp, $5
    addu       $v0, $gp, $zero
    bnez       $t0, .L8007E2AC
     addu      $t7, $fp, $zero
    j          .L8007E638
     nop
    bnez       $t0, .L8007E280
     addiu     $t4, $t4, 0x28
    bnez       $t0, .L8007E280
     nop
  .L8007E638:
    lui        $at, %hi(D_800CDD98)
    sw         $t4, %lo(D_800CDD98)($at)
  .L8007E640:
    lw         $s0, 0x0($sp)
    lw         $s1, 0x4($sp)
    lw         $s2, 0x8($sp)
    lw         $s3, 0xC($sp)
    lw         $s4, 0x10($sp)
    lw         $s5, 0x14($sp)
    lw         $s6, 0x18($sp)
    lw         $s7, 0x1C($sp)
    lw         $fp, 0x20($sp)
    lw         $gp, 0x24($sp)
    lw         $ra, 0x28($sp)
    addiu      $sp, $sp, 0x2C
    lw         $sp, 0x0($sp)
    jr         $ra
     nop
  .L8007E67C:
    addiu      $v1, $zero, 0x1
    j          .L8007E2D4
     mtc2      $v1, $24
endlabel func_8007E00C

glabel func_8007E688
    addu       $v0, $sp, $zero
    lui        $sp, (0x1F8003FC >> 16)
    ori        $sp, $sp, (0x1F8003FC & 0xFFFF)
    sw         $v0, 0x0($sp)
    addiu      $sp, $sp, -0x2C
    sw         $s0, 0x0($sp)
    sw         $s1, 0x4($sp)
    sw         $s2, 0x8($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x10($sp)
    sw         $s5, 0x14($sp)
    sw         $s6, 0x18($sp)
    sw         $s7, 0x1C($sp)
    sw         $fp, 0x20($sp)
    sw         $gp, 0x24($sp)
    sw         $ra, 0x28($sp)
    lui        $t9, (0x1F800094 >> 16)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lh         $v1, 0x14E($v0)
    nop
    sw         $v1, (0x1F800088 & 0xFFFF)($t9)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lw         $v1, 0x170($v0)
    nop
    sll        $v1, $v1, 8
    sw         $v1, (0x1F80007C & 0xFFFF)($t9)
    sw         $a2, (0x1F800094 & 0xFFFF)($t9)
    sll        $a3, $a3, 1
    sw         $a3, (0x1F800098 & 0xFFFF)($t9)
    addu       $v0, $zero, $zero
    lh         $t0, 0x8($a0)
    nop
    beqz       $t0, .L8007F038
     nop
    lui        $v0, %hi(D_800CDECC)
    lw         $v0, %lo(D_800CDECC)($v0)
    nop
    addu       $v0, $v0, $t0
    lui        $at, %hi(D_800CDECC)
    sw         $v0, %lo(D_800CDECC)($at)
    lw         $t1, 0x0($a0)
    nop
    addiu      $t1, $t1, 0x60
    addiu      $s1, $zero, 0x251C
    lui        $s0, %hi(D_800CDC9C)
    lw         $s0, %lo(D_800CDC9C)($s0)
    nop
    lw         $s0, 0x488($s0)
    nop
    beqz       $s0, .L8007E778
     nop
    lw         $s0, 0x90($s0)
    nop
    beqz       $s0, .L8007E778
     nop
    addu       $s1, $s0, $zero
  .L8007E778:
    sw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    subu       $s0, $s0, $s1
    lh         $s1, 0xA($t1)
  .L8007E78C:
    addiu      $t0, $t0, -0x1
    slt        $at, $s0, $s1
    bnez       $at, .L8007E7AC
     addiu     $t1, $t1, 0x2C
    bnez       $t0, .L8007E78C
     lh        $s1, 0xA($t1)
    j          .L8007F038
     nop
  .L8007E7AC:
    addiu      $t0, $t0, 0x1
    addiu      $t1, $t1, -0x2C
    lw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    addu       $s0, $s0, $s1
    addiu      $s2, $zero, 0x2C
    multu      $t0, $s2
    nop
    nop
    mflo       $s2
    addiu      $s2, $s2, -0x2C
    addu       $s2, $s2, $t1
    lh         $s1, 0xA($s2)
  .L8007E7E4:
    addiu      $t0, $t0, -0x1
    slt        $at, $s1, $s0
    bnez       $at, .L8007E804
     addiu     $s2, $s2, -0x2C
    bnez       $t0, .L8007E7E4
     lh        $s1, 0xA($s2)
    j          .L8007F038
     nop
  .L8007E804:
    addiu      $t0, $t0, 0x1
    lui        $t2, %hi(D_800CDCC4)
    lw         $t2, %lo(D_800CDCC4)($t2)
    lui        $t3, (0xFFFFFF >> 16)
    ori        $t3, $t3, (0xFFFFFF & 0xFFFF)
    lui        $t4, %hi(D_800CDD98)
    lw         $t4, %lo(D_800CDD98)($t4)
    lui        $t6, %hi(D_800CDD8C)
    lw         $t6, %lo(D_800CDD8C)($t6)
    lw         $t7, 0x1C($t1)
    lw         $v0, 0xC($t1)
    lwc2       $0, 0x8($t1)
    lwc2       $2, 0x10($t1)
    lwc2       $3, 0x14($t1)
    lwc2       $4, 0x18($t1)
    mtc2       $t7, $5
    mtc2       $v0, $1
    nop
    nop
  .L8007E850:
    rtpt
    lw         $a0, 0x34($t1)
    lw         $a1, 0x38($t1)
    sw         $a0, (0x1F800058 & 0xFFFF)($t9)
    lw         $a0, 0x3C($t1)
    sw         $a1, (0x1F80005C & 0xFFFF)($t9)
    lw         $a1, 0x40($t1)
    sw         $a0, (0x1F800060 & 0xFFFF)($t9)
    sw         $a1, (0x1F800064 & 0xFFFF)($t9)
    nclip
    lw         $a0, 0x44($t1)
    lw         $a1, 0x48($t1)
    sw         $a0, (0x1F800068 & 0xFFFF)($t9)
    sw         $a1, (0x1F80006C & 0xFFFF)($t9)
    addiu      $t0, $t0, -0x1
    sll        $v1, $v0, 8
    bgez       $v1, .L8007EB84
     mfc2      $v0, $24
    lwc2       $0, (0x1F800058 & 0xFFFF)($t9)
    blez       $v0, .L8007F010
     lwc2      $1, (0x1F80005C & 0xFFFF)($t9)
    mfc2       $s0, $12
    mfc2       $s1, $13
    mfc2       $s2, $14
    srl        $a0, $t7, 11
    andi       $a0, $a0, 0x1E0
    avsz3
    lw         $v0, (0x1F800088 & 0xFFFF)($t9)
    lw         $a1, (0x1F80007C & 0xFFFF)($t9)
    beqz       $v0, .L8007E93C
     sra       $v0, $s0, 14
    lui        $a2, %hi(D_800C6300)
    addiu      $a2, $a2, %lo(D_800C6300)
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s0, $s0, $v0
    sra        $v0, $s1, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s1, $s1, $v0
    sra        $v0, $s2, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s2, $s2, $v0
  .L8007E93C:
    sw         $s0, 0x8($t4)
    sw         $s1, 0x10($t4)
    sw         $s2, 0x18($t4)
    mfc2       $t5, $7
    nop
    sll        $v0, $t5, 2
    slti       $at, $v0, -0xC8
    bnez       $at, .L8007F010
     addu      $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8007E978
     addiu     $v1, $zero, -0x7D0
    negu       $v0, $v0
  .L8007E978:
    addu       $t5, $t5, $v0
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    addu       $v0, $a0, $t5
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
  .L8007E99C:
    mfc2       $s0, $17
    mfc2       $s1, $18
    mfc2       $s2, $19
    addiu      $v0, $s0, -0x30
    addiu      $v1, $s1, -0x30
    and        $v0, $v0, $v1
    addiu      $v1, $s2, -0x30
    and        $v0, $v0, $v1
    bltz       $v0, .L8007F008
     nop
    slti       $at, $s3, -0x7D0
    beqz       $at, .L8007EA34
     nop
    lw         $s0, 0x20($t1)
    lw         $s1, 0x24($t1)
    lw         $s2, 0x28($t1)
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x6000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    addiu      $t4, $t4, 0x1C
    sw         $s0, -0x18($t4)
    sw         $s1, -0x10($t4)
    sw         $s2, -0x8($t4)
    lw         $t7, (0x1F80006C & 0xFFFF)($t9)
    lw         $v0, (0x1F80005C & 0xFFFF)($t9)
    lwc2       $2, (0x1F800060 & 0xFFFF)($t9)
    lwc2       $3, (0x1F800064 & 0xFFFF)($t9)
    lwc2       $4, (0x1F800068 & 0xFFFF)($t9)
    mtc2       $t7, $5
    bnez       $t0, .L8007E850
     addiu     $t1, $t1, 0x2C
    j          .L8007F030
     nop
  .L8007EA34:
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x6000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    lw         $v0, 0x20($t1)
    subu       $s0, $s0, $t6
    sll        $s0, $s0, 2
    bgez       $s0, .L8007EA6C
     nop
    addu       $s0, $zero, $zero
  .L8007EA6C:
    slti       $at, $s0, 0x1000
    bnez       $at, .L8007EA7C
     nop
    addiu      $s0, $zero, 0x1000
  .L8007EA7C:
    mtc2       $v0, $6
    sll        $v0, $v0, 6
    bltz       $v0, .L8007EAC4
     nop
    lui        $s4, (0x1F80002C >> 16)
    lw         $s4, (0x1F80002C & 0xFFFF)($s4)
    nop
    sll        $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $21
    nop
    srl        $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $22
    srl        $v0, $s4, 12
    andi       $v0, $v0, 0xFF0
    j          .L8007EAD4
     ctc2      $v0, $23
  .L8007EAC4:
    addu       $v0, $zero, $zero
    ctc2       $v0, $21
    ctc2       $v0, $22
    ctc2       $v0, $23
  .L8007EAD4:
    mtc2       $s0, $8
    subu       $s1, $s1, $t6
    sll        $s1, $s1, 2
    dpcs
    bgez       $s1, .L8007EAF0
     nop
    addu       $s1, $zero, $zero
  .L8007EAF0:
    slti       $at, $s1, 0x1000
    bnez       $at, .L8007EB00
     nop
    addiu      $s1, $zero, 0x1000
  .L8007EB00:
    lw         $v0, 0x24($t1)
    swc2       $22, 0x4($t4)
    mtc2       $v0, $6
    mtc2       $s1, $8
    subu       $s2, $s2, $t6
    sll        $s2, $s2, 2
    dpcs
    bgez       $s2, .L8007EB28
     nop
    addu       $s2, $zero, $zero
  .L8007EB28:
    slti       $at, $s2, 0x1000
    bnez       $at, .L8007EB38
     nop
    addiu      $s2, $zero, 0x1000
  .L8007EB38:
    lw         $v0, 0x28($t1)
    swc2       $22, 0xC($t4)
    mtc2       $v0, $6
    mtc2       $s2, $8
    nop
    nop
    dpcs
    addiu      $t4, $t4, 0x1C
    addiu      $t1, $t1, 0x2C
    lw         $t7, (0x1F80006C & 0xFFFF)($t9)
    lw         $v0, (0x1F80005C & 0xFFFF)($t9)
    lwc2       $2, (0x1F800060 & 0xFFFF)($t9)
    lwc2       $3, (0x1F800064 & 0xFFFF)($t9)
    lwc2       $4, (0x1F800068 & 0xFFFF)($t9)
    mtc2       $t7, $5
    bnez       $t0, .L8007E850
     swc2      $22, -0x8($t4)
    j          .L8007F030
     nop
  .L8007EB84:
    cfc2       $v1, $31
    mfc2       $s5, $17
    mfc2       $s6, $18
    mfc2       $v0, $24
    mfc2       $s7, $19
    bltz       $v1, .L8007EBA4
     nop
    blez       $v0, .L8007F008
  .L8007EBA4:
     mfc2      $s0, $12
    mfc2       $s1, $13
    mfc2       $s2, $14
    lw         $v0, (0x1F800088 & 0xFFFF)($t9)
    lw         $a1, (0x1F80007C & 0xFFFF)($t9)
    beqz       $v0, .L8007EC30
     sra       $v0, $s0, 14
    lui        $a2, %hi(D_800C6300)
    addiu      $a2, $a2, %lo(D_800C6300)
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s0, $s0, $v0
    sra        $v0, $s1, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s1, $s1, $v0
    sra        $v0, $s2, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s2, $s2, $v0
  .L8007EC30:
    sw         $s0, 0x8($t4)
    sw         $s1, 0x10($t4)
    sw         $s2, 0x18($t4)
    and        $v0, $s5, $s6
    and        $v0, $v0, $s7
    bltz       $v0, .L8007F008
     swc2      $25, (0x1F800048 & 0xFFFF)($t9)
    swc2       $26, (0x1F80004C & 0xFFFF)($t9)
    swc2       $27, (0x1F800050 & 0xFFFF)($t9)
    ori        $v1, $zero, 0x8000
    and        $v0, $s0, $s1
    and        $v0, $v0, $s2
    and        $v0, $v0, $v1
    bnez       $v0, .L8007F008
     and       $v0, $s0, $s1
    and        $v0, $v0, $s2
    bltz       $v0, .L8007F008
     lui       $v1, (0x2000000 >> 16)
    sll        $v0, $s0, 16
    subu       $v0, $v0, $v1
    sll        $a0, $s1, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    sll        $a0, $s2, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8007F008
     lui       $v1, (0xF00000 >> 16)
    subu       $v0, $s0, $v1
    subu       $a0, $s1, $v1
    or         $v0, $v0, $a0
    subu       $a0, $s2, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8007F008
     addu      $a1, $zero, $zero
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s5
    bnez       $at, .L8007EE20
     addiu     $a1, $a1, -0x1
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s6
    bnez       $at, .L8007EE20
     addiu     $a1, $a1, -0x1
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s7
    bnez       $at, .L8007EE20
     addiu     $a1, $a1, -0x1
    avsz3
    srl        $a0, $t7, 11
    andi       $a0, $a0, 0x1E0
    mfc2       $t5, $7
    nop
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    sll        $v0, $t5, 2
    slti       $at, $v0, -0xC8
    bnez       $at, .L8007F008
     addu      $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8007EDF0
     addiu     $v1, $zero, -0x7D0
    negu       $v0, $v0
  .L8007EDF0:
    addu       $t5, $t5, $v0
    addu       $v0, $a0, $t5
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    lwc2       $0, (0x1F800058 & 0xFFFF)($t9)
    j          .L8007E99C
     lwc2      $1, (0x1F80005C & 0xFFFF)($t9)
    nop
    nop
  .L8007EE20:
    avsz3
    addiu      $v0, $zero, 0x3
    sw         $v0, (0x1F800078 & 0xFFFF)($t9)
    lui        $a0, (0x1F80001C >> 16)
    cfc2       $v0, $0
    cfc2       $v1, $1
    sw         $v0, (0x1F800000 & 0xFFFF)($a0)
    cfc2       $v0, $2
    sw         $v1, (0x1F800004 & 0xFFFF)($a0)
    cfc2       $v1, $3
    sw         $v0, (0x1F800008 & 0xFFFF)($a0)
    cfc2       $v0, $4
    sw         $v1, (0x1F80000C & 0xFFFF)($a0)
    cfc2       $v1, $5
    sw         $v0, (0x1F800010 & 0xFFFF)($a0)
    cfc2       $v0, $6
    sw         $v1, (0x1F800014 & 0xFFFF)($a0)
    cfc2       $v1, $7
    sw         $v0, (0x1F800018 & 0xFFFF)($a0)
    sw         $v1, (0x1F80001C & 0xFFFF)($a0)
    mfc2       $t5, $7
    nop
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    addu       $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8007EE9C
     nop
    negu       $v0, $v0
  .L8007EE9C:
    addu       $t5, $t5, $v0
    srl        $v0, $t7, 11
    andi       $v0, $v0, 0x1E0
    addu       $v0, $v0, $t5
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    addu       $t8, $a1, $zero
    mvmva      1, 0, 0, 0, 0
    lw         $v0, (0x1F800048 & 0xFFFF)($t9)
    lw         $v1, (0x1F80004C & 0xFFFF)($t9)
    lw         $a0, (0x1F800050 & 0xFFFF)($t9)
    sll        $v1, $v1, 16
    sw         $a0, (0x1F800044 & 0xFFFF)($t9)
    andi       $v0, $v0, 0xFFFF
    or         $v0, $v0, $v1
    sw         $v0, (0x1F800040 & 0xFFFF)($t9)
    mfc2       $v0, $25
    mfc2       $v1, $26
    swc2       $27, (0x1F800034 & 0xFFFF)($t9)
    mfc2       $a0, $2
    mfc2       $a1, $3
    mtc2       $a0, $0
    mtc2       $a1, $1
    sll        $v1, $v1, 16
    andi       $v0, $v0, 0xFFFF
    mvmva      1, 0, 0, 0, 0
    or         $v1, $v1, $v0
    sw         $v1, (0x1F800030 & 0xFFFF)($t9)
    mfc2       $v0, $25
    mfc2       $v1, $26
    swc2       $27, (0x1F80003C & 0xFFFF)($t9)
    sll        $v1, $v1, 16
    andi       $v0, $v0, 0xFFFF
    or         $v1, $v1, $v0
    sw         $v1, (0x1F800038 & 0xFFFF)($t9)
    lh         $v0, (0x1F800034 & 0xFFFF)($t9)
    lh         $v1, (0x1F80003C & 0xFFFF)($t9)
    lh         $a0, (0x1F800044 & 0xFFFF)($t9)
    addiu      $v0, $v0, -0x30
    addiu      $v1, $v1, -0x30
    addiu      $a0, $a0, -0x30
    and        $v0, $v0, $v1
    and        $v0, $v0, $a0
    bltz       $v0, .L8007EFAC
     nop
    addiu      $v0, $zero, 0x1000
    ctc2       $v0, $0
    ctc2       $zero, $1
    ctc2       $v0, $2
    ctc2       $zero, $3
    ctc2       $v0, $4
    ctc2       $zero, $5
    ctc2       $zero, $6
    ctc2       $zero, $7
    lw         $v0, 0x20($t1)
    lw         $v1, 0x24($t1)
    lw         $a0, 0x28($t1)
    sw         $v0, 0x4($t4)
    sw         $v1, 0xC($t4)
    sw         $a0, 0x14($t4)
    addu       $a3, $t4, $zero
    addiu      $t4, $t4, 0x1C
.ifdef VERSION_BABES
    lui        $ra, (0x8007EEC4 >> 16)
.else
    lui        $ra, (0x8007EFAC >> 16)
.endif
    b          .L8007F074
.ifdef VERSION_BABES
     ori       $ra, $ra, (0x8007EEC4 & 0xFFFF)
.else
     ori       $ra, $ra, (0x8007EFAC & 0xFFFF)
.endif
  .L8007EFAC:
    lui        $a0, (0x1F80001C >> 16)
    lw         $v0, (0x1F800000 & 0xFFFF)($a0)
    lw         $v1, (0x1F800004 & 0xFFFF)($a0)
    ctc2       $v0, $0
    lw         $v0, (0x1F800008 & 0xFFFF)($a0)
    ctc2       $v1, $1
    lw         $v1, (0x1F80000C & 0xFFFF)($a0)
    ctc2       $v0, $2
    lw         $v0, (0x1F800010 & 0xFFFF)($a0)
    ctc2       $v1, $3
    lw         $v1, (0x1F800014 & 0xFFFF)($a0)
    ctc2       $v0, $4
    lw         $v0, (0x1F800018 & 0xFFFF)($a0)
    ctc2       $v1, $5
    lw         $v1, (0x1F80001C & 0xFFFF)($a0)
    ctc2       $v0, $6
    ctc2       $v1, $7
    nop
    j          .L8007F008
     nop
    j          .L8007F008
     nop
    addiu      $t4, $t4, 0x1C
  .L8007F008:
    lwc2       $0, (0x1F800058 & 0xFFFF)($t9)
    lwc2       $1, (0x1F80005C & 0xFFFF)($t9)
  .L8007F010:
    lw         $t7, (0x1F80006C & 0xFFFF)($t9)
    lw         $v0, (0x1F80005C & 0xFFFF)($t9)
    lwc2       $2, (0x1F800060 & 0xFFFF)($t9)
    lwc2       $3, (0x1F800064 & 0xFFFF)($t9)
    lwc2       $4, (0x1F800068 & 0xFFFF)($t9)
    mtc2       $t7, $5
    bnez       $t0, .L8007E850
     addiu     $t1, $t1, 0x2C
  .L8007F030:
    lui        $at, %hi(D_800CDD98)
    sw         $t4, %lo(D_800CDD98)($at)
  .L8007F038:
    lw         $s0, 0x0($sp)
    lw         $s1, 0x4($sp)
    lw         $s2, 0x8($sp)
    lw         $s3, 0xC($sp)
    lw         $s4, 0x10($sp)
    lw         $s5, 0x14($sp)
    lw         $s6, 0x18($sp)
    lw         $s7, 0x1C($sp)
    lw         $fp, 0x20($sp)
    lw         $gp, 0x24($sp)
    lw         $ra, 0x28($sp)
    addiu      $sp, $sp, 0x2C
    lw         $sp, 0x0($sp)
    jr         $ra
     nop
  .L8007F074:
    addiu      $at, $zero, 0x3
    beq        $t8, $at, .L8007F14C
     lui       $t9, (0x1F800054 >> 16)
    addiu      $at, $zero, 0x2
    beq        $t8, $at, .L8007F110
     nop
    addiu      $at, $zero, 0x1
    beq        $t8, $at, .L8007F0D4
     nop
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
  .L8007F0D4:
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
  .L8007F110:
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
  .L8007F14C:
    addu       $t8, $t4, $zero
    addiu      $t4, $t4, 0x1C
    slt        $at, $s6, $s5
    beqz       $at, .L8007F198
     nop
    slt        $at, $s7, $s5
    beqz       $at, .L8007F198
     nop
    lw         $v1, 0x4($a3)
    lw         $v0, 0xC($a3)
    sw         $v1, (0x1F800054 & 0xFFFF)($t9)
    lw         $v1, 0x14($a3)
    sw         $v0, 0xC($t8)
    sw         $v1, 0x14($t8)
    sw         $s1, 0x10($t8)
    sw         $s2, 0x18($t8)
    addiu      $s5, $zero, 0x0
    j          .L8007F1EC
     addiu     $s6, $zero, 0x8
  .L8007F198:
    slt        $at, $s7, $s6
    beqz       $at, .L8007F1C8
     addiu     $s5, $zero, 0x8
    lw         $v0, 0x4($a3)
    lw         $v1, 0x14($a3)
    sw         $v0, (0x1F800054 & 0xFFFF)($t9)
    sw         $v0, 0x4($t8)
    sw         $v1, 0x14($t8)
    sw         $s0, 0x8($t8)
    sw         $s2, 0x18($t8)
    j          .L8007F1EC
     addiu     $s6, $zero, 0x10
  .L8007F1C8:
    addiu      $s5, $zero, 0x10
    addiu      $s6, $zero, 0x0
    lw         $v0, 0x4($a3)
    lw         $v1, 0xC($a3)
    sw         $v0, (0x1F800054 & 0xFFFF)($t9)
    sw         $v0, 0x4($t8)
    sw         $v1, 0xC($t8)
    sw         $s0, 0x8($t8)
    sw         $s1, 0x10($t8)
  .L8007F1EC:
    addiu      $a1, $t9, %lo(D_1F800030)
    addu       $a0, $s5, $a1
    lw         $s3, 0x0($a0)
    lw         $s4, 0x4($a0)
    addu       $a2, $s6, $a1
    lw         $s7, 0x0($a2)
    lw         $a1, 0x4($a2)
    sll        $v0, $s3, 16
    sll        $v1, $s7, 16
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    srl        $a0, $v0, 16
    sra        $v0, $s3, 16
    sra        $v1, $s7, 16
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    sll        $v0, $v0, 16
    or         $a0, $a0, $v0
    sw         $s4, (0x1F800070 & 0xFFFF)($t9)
    sw         $a1, (0x1F800074 & 0xFFFF)($t9)
    addu       $v0, $s4, $a1
    sra        $a1, $v0, 1
    mtc2       $a0, $0
    mtc2       $a1, $1
    sw         $a0, (0x1F800048 & 0xFFFF)($t9)
    sw         $a1, (0x1F80004C & 0xFFFF)($t9)
    rtps
    addu       $a2, $s5, $t8
    addu       $a0, $s5, $a3
    addu       $a1, $s6, $a3
    lui        $s7, (0xFEFEFF >> 16)
    ori        $s7, $s7, (0xFEFEFF & 0xFFFF)
    lw         $s4, (0x1F800054 & 0xFFFF)($t9)
    lw         $v0, 0x4($a0)
    lw         $v1, 0x4($a1)
    srl        $s4, $s4, 24
    sll        $s4, $s4, 24
    and        $v0, $v0, $s7
    and        $v1, $v1, $s7
    addu       $v0, $v0, $v1
    srl        $v0, $v0, 1
    or         $v0, $v0, $s4
    sw         $v0, 0x4($a1)
    sw         $v0, 0x4($a2)
    swc2       $14, 0x8($a1)
    swc2       $14, 0x8($a2)
    addu       $s3, $s5, $zero
    addu       $fp, $s6, $zero
    lw         $s0, 0x8($a3)
    lw         $s1, 0x10($a3)
    lw         $s2, 0x18($a3)
    lw         $v0, (0x1F800074 & 0xFFFF)($t9)
    lw         $v1, (0x1F80004C & 0xFFFF)($t9)
    nop
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    slti       $at, $v0, -0xC8
    bnez       $at, .L8007F460
     nop
    lw         $v0, (0x1F800078 & 0xFFFF)($t9)
    nop
    beqz       $v0, .L8007F440
     nop
    ori        $v1, $zero, 0x8000
    and        $v0, $s0, $s1
    and        $v0, $v0, $s2
    and        $v0, $v0, $v1
    bnez       $v0, .L8007F460
     and       $v0, $s0, $s1
    and        $v0, $v0, $s2
    bltz       $v0, .L8007F460
     lui       $v1, (0x2000000 >> 16)
    sll        $v0, $s0, 16
    subu       $v0, $v0, $v1
    sll        $a0, $s1, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    sll        $a0, $s2, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8007F460
     lui       $v1, (0xF00000 >> 16)
    subu       $v0, $s0, $v1
    subu       $a0, $s1, $v1
    or         $v0, $v0, $a0
    subu       $a0, $s2, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8007F460
     addu      $a1, $zero, $zero
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s5
    bnez       $at, .L8007F62C
     addiu     $a1, $a1, -0x1
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s6
    bnez       $at, .L8007F62C
     addiu     $a1, $a1, -0x1
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s7
    bnez       $at, .L8007F62C
     addiu     $a1, $a1, -0x1
  .L8007F440:
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x6000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($a3)
    and        $a1, $a3, $t3
    sw         $a1, 0x0($v0)
  .L8007F460:
    lw         $s0, 0x8($t8)
    lw         $s1, 0x10($t8)
    lw         $s2, 0x18($t8)
    lw         $v0, (0x1F800070 & 0xFFFF)($t9)
    lw         $v1, (0x1F80004C & 0xFFFF)($t9)
    nop
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    slti       $at, $v0, -0xC8
    bnez       $at, .L8007F614
     nop
    lw         $v0, (0x1F800078 & 0xFFFF)($t9)
    nop
    beqz       $v0, .L8007F5F4
     nop
    ori        $v1, $zero, 0x8000
    and        $v0, $s0, $s1
    and        $v0, $v0, $s2
    and        $v0, $v0, $v1
    bnez       $v0, .L8007F614
     and       $v0, $s0, $s1
    and        $v0, $v0, $s2
    bltz       $v0, .L8007F614
     lui       $v1, (0x2000000 >> 16)
    sll        $v0, $s0, 16
    subu       $v0, $v0, $v1
    sll        $a0, $s1, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    sll        $a0, $s2, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8007F614
     lui       $v1, (0xF00000 >> 16)
    subu       $v0, $s0, $v1
    subu       $a0, $s1, $v1
    or         $v0, $v0, $a0
    subu       $a0, $s2, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8007F614
     addu      $a1, $zero, $zero
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s5
    bnez       $at, .L8007F61C
     addiu     $a1, $a1, -0x1
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s6
    bnez       $at, .L8007F61C
     addiu     $a1, $a1, -0x1
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
    lui        $a0, (0x27100 >> 16)
    ori        $a0, $a0, (0x27100 & 0xFFFF)
    slt        $at, $a0, $s7
    bnez       $at, .L8007F61C
     addiu     $a1, $a1, -0x1
  .L8007F5F4:
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x6000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t8)
    and        $a1, $t8, $t3
    sw         $a1, 0x0($v0)
  .L8007F614:
    jr         $ra
     nop
  .L8007F61C:
    addu       $a0, $t9, $s3
    addiu      $a0, $a0, %lo(D_1F800030)
    j          .L8007F634
     addu      $a3, $t8, $zero
  .L8007F62C:
    addu       $a0, $t9, $fp
    addiu      $a0, $a0, %lo(D_1F800030)
  .L8007F634:
    lw         $v0, (0x1F800078 & 0xFFFF)($t9)
    nop
    addiu      $v0, $v0, -0x1
    sw         $v0, (0x1F800078 & 0xFFFF)($t9)
    lw         $v0, 0x0($a0)
    lw         $v1, 0x4($a0)
    lw         $s7, (0x1F800048 & 0xFFFF)($t9)
    lw         $fp, (0x1F80004C & 0xFFFF)($t9)
    sw         $s7, 0x0($a0)
    sw         $fp, 0x4($a0)
    addiu      $sp, $sp, -0x28
    sw         $s3, 0x0($sp)
    sw         $fp, 0x4($sp)
    sw         $s7, 0x8($sp)
    sw         $fp, 0xC($sp)
    sw         $v0, 0x10($sp)
    sw         $v1, 0x14($sp)
    sw         $a0, 0x18($sp)
    sw         $a3, 0x1C($sp)
    sw         $t8, 0x20($sp)
    sw         $ra, 0x24($sp)
    addu       $t8, $a1, $zero
.ifdef VERSION_BABES
    lui        $ra, (0x8007F5B0 >> 16)
.else
    lui        $ra, (0x8007F698 >> 16)
.endif
    b          .L8007F074
.ifdef VERSION_BABES
     ori       $ra, $ra, (0x8007F5B0 & 0xFFFF)
.else
     ori       $ra, $ra, (0x8007F698 & 0xFFFF)
.endif
    lw         $s3, 0x0($sp)
    lw         $fp, 0x4($sp)
    lw         $s7, 0x8($sp)
    lw         $fp, 0xC($sp)
    lw         $v0, 0x10($sp)
    lw         $v1, 0x14($sp)
    lw         $a0, 0x18($sp)
    lw         $a3, 0x1C($sp)
    lw         $t8, 0x20($sp)
    lw         $ra, 0x24($sp)
    addiu      $sp, $sp, 0x28
    sw         $s7, 0x48($t9)
    sw         $fp, 0x4C($t9)
    sw         $v0, 0x0($a0)
    sw         $v1, 0x4($a0)
    lw         $v0, 0x78($t9)
    nop
    addiu      $v0, $v0, 0x1
    sw         $v0, 0x78($t9)
    bne        $a3, $t8, .L8007F460
     nop
    jr         $ra
     nop
endlabel func_8007E688

glabel func_8007F6F4
    addu       $v0, $sp, $zero
    lui        $sp, (0x1F8003FC >> 16)
    ori        $sp, $sp, (0x1F8003FC & 0xFFFF)
    sw         $v0, 0x0($sp)
    addiu      $sp, $sp, -0x2C
    sw         $s0, 0x0($sp)
    sw         $s1, 0x4($sp)
    sw         $s2, 0x8($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x10($sp)
    sw         $s5, 0x14($sp)
    sw         $s6, 0x18($sp)
    sw         $s7, 0x1C($sp)
    sw         $fp, 0x20($sp)
    sw         $gp, 0x24($sp)
    sw         $ra, 0x28($sp)
    lui        $t9, (0x1F80005C >> 16)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lh         $v1, 0x14E($v0)
    nop
    sw         $v1, (0x1F800088 & 0xFFFF)($t9)
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lw         $v1, 0x170($v0)
    nop
    sll        $v1, $v1, 8
    sw         $v1, (0x1F80007C & 0xFFFF)($t9)
    sw         $a2, (0x1F800094 & 0xFFFF)($t9)
    sll        $a3, $a3, 1
    sw         $a3, (0x1F800098 & 0xFFFF)($t9)
    addu       $v0, $zero, $zero
    beqz       $a1, .L8007F818
     nop
    lh         $t0, 0xC($a0)
    nop
    beqz       $t0, .L80080200
     nop
    lh         $v0, 0x8($a0)
    addiu      $v1, $zero, 0x2C
    multu      $v0, $v1
    lw         $t1, 0x0($a0)
    nop
    mflo       $v1
    lh         $t2, 0xE($a0)
    addiu      $a1, $zero, 0x20
    multu      $t2, $a1
    nop
    nop
    mflo       $v0
    addu       $t1, $t1, $v1
    addu       $t1, $t1, $v0
    lh         $v0, 0xA($a0)
    addiu      $v1, $zero, 0x38
    multu      $v0, $v1
    nop
    nop
    mflo       $v1
    lh         $t2, 0x10($a0)
    addiu      $a1, $zero, 0x20
    multu      $t2, $a1
    nop
    nop
    mflo       $v0
    addu       $t1, $t1, $v1
    addu       $t1, $t1, $v0
    addiu      $t1, $t1, 0x60
    addiu      $v0, $zero, 0x1
    sw         $v0, (0x1F800090 & 0xFFFF)($t9)
    j          .L8007F92C
     nop
  .L8007F818:
    lh         $t0, 0xA($a0)
    nop
    beqz       $t0, .L80080200
     nop
    lh         $v0, 0x8($a0)
    addiu      $v1, $zero, 0x2C
    multu      $v0, $v1
    lw         $t1, 0x0($a0)
    nop
    mflo       $v1
    lh         $a0, 0xE($a0)
    addiu      $a1, $zero, 0x20
    multu      $a0, $a1
    nop
    nop
    mflo       $v0
    addu       $t1, $t1, $v1
    addu       $t1, $t1, $v0
    addiu      $t1, $t1, 0x60
    addiu      $s1, $zero, 0x251C
    lui        $s0, %hi(D_800CDC9C)
    lw         $s0, %lo(D_800CDC9C)($s0)
    nop
    lw         $s0, 0x488($s0)
    nop
    beqz       $s0, .L8007F898
     nop
    lw         $s0, 0x90($s0)
    nop
    beqz       $s0, .L8007F898
     nop
    addu       $s1, $s0, $zero
  .L8007F898:
    sw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    subu       $s0, $s0, $s1
    lh         $s1, 0xA($t1)
  .L8007F8AC:
    addiu      $t0, $t0, -0x1
    slt        $at, $s0, $s1
    bnez       $at, .L8007F8CC
     addiu     $t1, $t1, 0x38
    bnez       $t0, .L8007F8AC
     lh        $s1, 0xA($t1)
    j          .L80080200
     nop
  .L8007F8CC:
    addiu      $t0, $t0, 0x1
    addiu      $t1, $t1, -0x38
    lw         $s1, (0x1F8000A0 & 0xFFFF)($t9)
    lw         $s0, (0x1F800094 & 0xFFFF)($t9)
    nop
    addu       $s0, $s0, $s1
    addiu      $s2, $zero, 0x38
    multu      $t0, $s2
    nop
    nop
    mflo       $s2
    addiu      $s2, $s2, -0x38
    addu       $s2, $s2, $t1
    lh         $s1, 0xA($s2)
  .L8007F904:
    addiu      $t0, $t0, -0x1
    slt        $at, $s1, $s0
    bnez       $at, .L8007F924
     addiu     $s2, $s2, -0x38
    bnez       $t0, .L8007F904
     lh        $s1, 0xA($s2)
    j          .L80080200
     nop
  .L8007F924:
    addiu      $t0, $t0, 0x1
    sw         $zero, (0x1F800090 & 0xFFFF)($t9)
  .L8007F92C:
    lui        $v0, %hi(D_800CDECC)
    lw         $v0, %lo(D_800CDECC)($v0)
    nop
    addu       $v0, $v0, $t0
    lui        $at, %hi(D_800CDECC)
    sw         $v0, %lo(D_800CDECC)($at)
    lui        $t2, %hi(D_800CDCC4)
    lw         $t2, %lo(D_800CDCC4)($t2)
    lui        $t3, (0xFFFFFF >> 16)
    ori        $t3, $t3, (0xFFFFFF & 0xFFFF)
    lui        $t4, %hi(D_800CDD98)
    lw         $t4, %lo(D_800CDD98)($t4)
    lui        $t6, %hi(D_800CDD8C)
    lw         $t6, %lo(D_800CDD8C)($t6)
    lw         $t7, 0x1C($t1)
    lw         $v0, 0xC($t1)
    lwc2       $0, 0x8($t1)
    lwc2       $2, 0x10($t1)
    lwc2       $3, 0x14($t1)
    lwc2       $4, 0x18($t1)
    mtc2       $t7, $5
    mtc2       $v0, $1
    nop
    nop
  .L8007F98C:
    rtpt
    lw         $a0, 0x40($t1)
    lw         $a1, 0x44($t1)
    sw         $a0, (0x1F800058 & 0xFFFF)($t9)
    lw         $a0, 0x48($t1)
    sw         $a1, (0x1F80005C & 0xFFFF)($t9)
    lw         $a1, 0x4C($t1)
    lw         $v1, (0x1F800090 & 0xFFFF)($t9)
    sw         $a0, (0x1F800060 & 0xFFFF)($t9)
    bnez       $v1, .L8008023C
     sw        $a1, (0x1F800064 & 0xFFFF)($t9)
    nclip
  .L8007F9BC:
    lw         $a0, 0x50($t1)
    lw         $a1, 0x54($t1)
    sw         $a0, (0x1F800068 & 0xFFFF)($t9)
    sw         $a1, (0x1F80006C & 0xFFFF)($t9)
    addiu      $t0, $t0, -0x1
    sll        $v1, $v0, 6
    bgez       $v1, .L8007F9F0
     sw        $zero, (0x1F80008C & 0xFFFF)($t9)
    lw         $v1, (0x1F80007C & 0xFFFF)($t9)
    nop
    srl        $v1, $v1, 8
    andi       $v1, $v1, 0x1F
    sw         $v1, (0x1F80008C & 0xFFFF)($t9)
  .L8007F9F0:
    sll        $v1, $v0, 8
    bgez       $v1, .L8007FD38
     mfc2      $v0, $24
    lwc2       $0, (0x1F800058 & 0xFFFF)($t9)
    blez       $v0, .L800801D8
     lwc2      $1, (0x1F80005C & 0xFFFF)($t9)
    mfc2       $s0, $12
    mfc2       $s1, $13
    mfc2       $s2, $14
    srl        $a0, $t7, 11
    andi       $a0, $a0, 0x1E0
    avsz3
    lw         $v0, (0x1F800088 & 0xFFFF)($t9)
    lw         $a1, (0x1F80007C & 0xFFFF)($t9)
    beqz       $v0, .L8007FAA0
     sra       $v0, $s0, 14
    lui        $a2, %hi(D_800C6300)
    addiu      $a2, $a2, %lo(D_800C6300)
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s0, $s0, $v0
    sra        $v0, $s1, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s1, $s1, $v0
    sra        $v0, $s2, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s2, $s2, $v0
  .L8007FAA0:
    sw         $s0, 0x8($t4)
    sw         $s1, 0x14($t4)
    sw         $s2, 0x20($t4)
    mfc2       $t5, $7
    nop
    sll        $v0, $t5, 2
    slti       $at, $v0, -0xC8
    bnez       $at, .L800801D8
     addu      $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8007FADC
     addiu     $v1, $zero, -0x7D0
    negu       $v0, $v0
  .L8007FADC:
    addu       $t5, $t5, $v0
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    addu       $v0, $a0, $t5
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
  .L8007FB00:
    mfc2       $s0, $17
    mfc2       $s1, $18
    mfc2       $s2, $19
    addiu      $v0, $s0, -0x30
    addiu      $v1, $s1, -0x30
    and        $v0, $v0, $v1
    addiu      $v1, $s2, -0x30
    and        $v0, $v0, $v1
    bltz       $v0, .L800801D0
     nop
    slti       $at, $s3, -0x7D0
    beqz       $at, .L8007FBC0
     nop
    lw         $s0, 0x20($t1)
    lw         $s1, 0x24($t1)
    lw         $s2, 0x28($t1)
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x9000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    addiu      $t4, $t4, 0x28
    sw         $s0, -0x24($t4)
    sw         $s1, -0x18($t4)
    sw         $s2, -0xC($t4)
    lw         $t7, (0x1F80006C & 0xFFFF)($t9)
    lwc2       $2, (0x1F800060 & 0xFFFF)($t9)
    lwc2       $3, (0x1F800064 & 0xFFFF)($t9)
    lwc2       $4, (0x1F800068 & 0xFFFF)($t9)
    mtc2       $t7, $5
    lw         $v0, (0x1F80008C & 0xFFFF)($t9)
    lw         $s0, 0x2C($t1)
    lw         $s1, 0x30($t1)
    lw         $s2, 0x34($t1)
    addu       $s0, $s0, $v0
    addu       $s1, $s1, $v0
    addu       $s2, $s2, $v0
    sw         $s0, -0x1C($t4)
    sw         $s1, -0x10($t4)
    sw         $s2, -0x4($t4)
    lw         $v0, (0x1F80005C & 0xFFFF)($t9)
    bnez       $t0, .L8007F98C
     addiu     $t1, $t1, 0x38
    j          .L800801F8
     nop
  .L8007FBC0:
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x9000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    lw         $v0, 0x20($t1)
    subu       $s0, $s0, $t6
    sll        $s0, $s0, 2
    bgez       $s0, .L8007FBF8
     nop
    addu       $s0, $zero, $zero
  .L8007FBF8:
    slti       $at, $s0, 0x1000
    bnez       $at, .L8007FC08
     nop
    addiu      $s0, $zero, 0x1000
  .L8007FC08:
    mtc2       $v0, $6
    sll        $v0, $v0, 6
    bltz       $v0, .L8007FC50
     nop
    lui        $s4, (0x1F80002C >> 16)
    lw         $s4, (0x1F80002C & 0xFFFF)($s4)
    nop
    sll        $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $21
    nop
    srl        $v0, $s4, 4
    andi       $v0, $v0, 0xFF0
    ctc2       $v0, $22
    srl        $v0, $s4, 12
    andi       $v0, $v0, 0xFF0
    j          .L8007FC60
     ctc2      $v0, $23
  .L8007FC50:
    addu       $v0, $zero, $zero
    ctc2       $v0, $21
    ctc2       $v0, $22
    ctc2       $v0, $23
  .L8007FC60:
    mtc2       $s0, $8
    subu       $s1, $s1, $t6
    sll        $s1, $s1, 2
    dpcs
    bgez       $s1, .L8007FC7C
     nop
    addu       $s1, $zero, $zero
  .L8007FC7C:
    slti       $at, $s1, 0x1000
    bnez       $at, .L8007FC8C
     nop
    addiu      $s1, $zero, 0x1000
  .L8007FC8C:
    lw         $v0, 0x24($t1)
    swc2       $22, 0x4($t4)
    mtc2       $v0, $6
    mtc2       $s1, $8
    subu       $s2, $s2, $t6
    sll        $s2, $s2, 2
    dpcs
    bgez       $s2, .L8007FCB4
     nop
    addu       $s2, $zero, $zero
  .L8007FCB4:
    slti       $at, $s2, 0x1000
    bnez       $at, .L8007FCC4
     nop
    addiu      $s2, $zero, 0x1000
  .L8007FCC4:
    lw         $v0, 0x28($t1)
    swc2       $22, 0x10($t4)
    mtc2       $v0, $6
    mtc2       $s2, $8
    nop
    nop
    dpcs
    addiu      $t4, $t4, 0x28
    addiu      $t1, $t1, 0x38
    lw         $t7, (0x1F80006C & 0xFFFF)($t9)
    lwc2       $2, (0x1F800060 & 0xFFFF)($t9)
    lwc2       $3, (0x1F800064 & 0xFFFF)($t9)
    lwc2       $4, (0x1F800068 & 0xFFFF)($t9)
    mtc2       $t7, $5
    lw         $v0, (0x1F80008C & 0xFFFF)($t9)
    lw         $s0, -0xC($t1)
    lw         $s1, -0x8($t1)
    lw         $s2, -0x4($t1)
    addu       $s0, $s0, $v0
    addu       $s1, $s1, $v0
    addu       $s2, $s2, $v0
    sw         $s0, -0x1C($t4)
    sw         $s1, -0x10($t4)
    sw         $s2, -0x4($t4)
    lw         $v0, (0x1F80005C & 0xFFFF)($t9)
    bnez       $t0, .L8007F98C
     swc2      $22, -0xC($t4)
    j          .L800801F8
     nop
  .L8007FD38:
    mfc2       $s5, $17
    mfc2       $s6, $18
    mfc2       $s7, $19
    mfc2       $v0, $24
    nop
    blez       $v0, .L800801D0
     mfc2      $s0, $12
    mfc2       $s1, $13
    mfc2       $s2, $14
    lw         $v0, (0x1F800088 & 0xFFFF)($t9)
    lw         $a1, (0x1F80007C & 0xFFFF)($t9)
    beqz       $v0, .L8007FDDC
     sra       $v0, $s0, 14
    lui        $a2, %hi(D_800C6300)
    addiu      $a2, $a2, %lo(D_800C6300)
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s0, $s0, $v0
    sra        $v0, $s1, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s1, $s1, $v0
    sra        $v0, $s2, 14
    sll        $v0, $v0, 6
    addu       $v0, $v0, $a1
    andi       $v0, $v0, 0x3FFC
    addu       $v0, $v0, $a2
    lw         $v0, 0x0($v0)
    nop
    sra        $v0, $v0, 25
    addu       $s2, $s2, $v0
  .L8007FDDC:
    sw         $s0, 0x8($t4)
    sw         $s1, 0x14($t4)
    sw         $s2, 0x20($t4)
    and        $v0, $s5, $s6
    and        $v0, $v0, $s7
    bltz       $v0, .L800801D0
     swc2      $25, (0x1F800048 & 0xFFFF)($t9)
    swc2       $26, (0x1F80004C & 0xFFFF)($t9)
    swc2       $27, (0x1F800050 & 0xFFFF)($t9)
    ori        $v1, $zero, 0x8000
    and        $v0, $s0, $s1
    and        $v0, $v0, $s2
    and        $v0, $v0, $v1
    bnez       $v0, .L800801D0
     and       $v0, $s0, $s1
    and        $v0, $v0, $s2
    bltz       $v0, .L800801D0
     lui       $v1, (0x2000000 >> 16)
    sll        $v0, $s0, 16
    subu       $v0, $v0, $v1
    sll        $a0, $s1, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    sll        $a0, $s2, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L800801D0
     lui       $v1, (0xF00000 >> 16)
    subu       $v0, $s0, $v1
    subu       $a0, $s1, $v1
    or         $v0, $v0, $a0
    subu       $a0, $s2, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L800801D0
     addu      $a1, $zero, $zero
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s5
    bnez       $at, .L8007FFC0
     addiu     $a1, $a1, -0x1
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s6
    bnez       $at, .L8007FFC0
     addiu     $a1, $a1, -0x1
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s7
    bnez       $at, .L8007FFC0
     addiu     $a1, $a1, -0x1
    avsz3
    srl        $a0, $t7, 11
    andi       $a0, $a0, 0x1E0
    mfc2       $t5, $7
    nop
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    sll        $v0, $t5, 2
    slti       $at, $v0, -0xC8
    bnez       $at, .L800801D0
     addu      $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8007FF90
     addiu     $v1, $zero, -0x7D0
    negu       $v0, $v0
  .L8007FF90:
    addu       $t5, $t5, $v0
    addu       $v0, $a0, $t5
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    lwc2       $0, (0x1F800058 & 0xFFFF)($t9)
    j          .L8007FB00
     lwc2      $1, (0x1F80005C & 0xFFFF)($t9)
    nop
    nop
  .L8007FFC0:
    avsz3
    addiu      $v0, $zero, 0x3
    sw         $v0, (0x1F800078 & 0xFFFF)($t9)
    lui        $a0, (0x1F80001C >> 16)
    cfc2       $v0, $0
    cfc2       $v1, $1
    sw         $v0, (0x1F800000 & 0xFFFF)($a0)
    cfc2       $v0, $2
    sw         $v1, (0x1F800004 & 0xFFFF)($a0)
    cfc2       $v1, $3
    sw         $v0, (0x1F800008 & 0xFFFF)($a0)
    cfc2       $v0, $4
    sw         $v1, (0x1F80000C & 0xFFFF)($a0)
    cfc2       $v1, $5
    sw         $v0, (0x1F800010 & 0xFFFF)($a0)
    cfc2       $v0, $6
    sw         $v1, (0x1F800014 & 0xFFFF)($a0)
    cfc2       $v1, $7
    sw         $v0, (0x1F800018 & 0xFFFF)($a0)
    sw         $v1, (0x1F80001C & 0xFFFF)($a0)
    mfc2       $t5, $7
    nop
    sll        $s3, $t5, 2
    subu       $s3, $s3, $t6
    addu       $v0, $s0, $s1
    addu       $v0, $v0, $s2
    sra        $v0, $v0, 18
    addiu      $v0, $v0, -0x60
    bgez       $v0, .L8008003C
     nop
    negu       $v0, $v0
  .L8008003C:
    addu       $t5, $t5, $v0
    srl        $v0, $t7, 11
    andi       $v0, $v0, 0x1E0
    addu       $v0, $v0, $t5
    lw         $a0, (0x1F800098 & 0xFFFF)($t9)
    sll        $v0, $v0, 1
    addiu      $v0, $v0, 0x96
    addu       $v0, $v0, $a0
    andi       $t5, $v0, 0x1FFC
    addu       $t8, $a1, $zero
    mvmva      1, 0, 0, 0, 0
    lw         $v0, (0x1F800048 & 0xFFFF)($t9)
    lw         $v1, (0x1F80004C & 0xFFFF)($t9)
    lw         $a0, (0x1F800050 & 0xFFFF)($t9)
    sll        $v1, $v1, 16
    sw         $a0, (0x1F800044 & 0xFFFF)($t9)
    andi       $v0, $v0, 0xFFFF
    or         $v0, $v0, $v1
    sw         $v0, (0x1F800040 & 0xFFFF)($t9)
    mfc2       $v0, $25
    mfc2       $v1, $26
    swc2       $27, (0x1F800034 & 0xFFFF)($t9)
    mfc2       $a0, $2
    mfc2       $a1, $3
    mtc2       $a0, $0
    mtc2       $a1, $1
    sll        $v1, $v1, 16
    andi       $v0, $v0, 0xFFFF
    mvmva      1, 0, 0, 0, 0
    or         $v1, $v1, $v0
    sw         $v1, (0x1F800030 & 0xFFFF)($t9)
    mfc2       $v0, $25
    mfc2       $v1, $26
    swc2       $27, (0x1F80003C & 0xFFFF)($t9)
    sll        $v1, $v1, 16
    andi       $v0, $v0, 0xFFFF
    or         $v1, $v1, $v0
    sw         $v1, (0x1F800038 & 0xFFFF)($t9)
    lh         $v0, (0x1F800034 & 0xFFFF)($t9)
    lh         $v1, (0x1F80003C & 0xFFFF)($t9)
    lh         $a0, (0x1F800044 & 0xFFFF)($t9)
    addiu      $v0, $v0, -0x30
    addiu      $v1, $v1, -0x30
    addiu      $a0, $a0, -0x30
    and        $v0, $v0, $v1
    and        $v0, $v0, $a0
    bltz       $v0, .L80080174
     nop
    addiu      $v0, $zero, 0x1000
    ctc2       $v0, $0
    ctc2       $zero, $1
    ctc2       $v0, $2
    ctc2       $zero, $3
    ctc2       $v0, $4
    ctc2       $zero, $5
    ctc2       $zero, $6
    ctc2       $zero, $7
    lw         $v0, 0x20($t1)
    lw         $v1, 0x24($t1)
    lw         $a0, 0x28($t1)
    sw         $v0, 0x4($t4)
    sw         $v1, 0x10($t4)
    sw         $a0, 0x1C($t4)
    lw         $a3, (0x1F80008C & 0xFFFF)($t9)
    lw         $v0, 0x2C($t1)
    lw         $v1, 0x30($t1)
    lw         $a0, 0x34($t1)
    addu       $v0, $v0, $a3
    addu       $v1, $v1, $a3
    addu       $a0, $a0, $a3
    sw         $v0, 0xC($t4)
    sw         $v1, 0x18($t4)
    sw         $a0, 0x24($t4)
    addu       $a3, $t4, $zero
    addiu      $t4, $t4, 0x28
.ifdef VERSION_BABES
    lui        $ra, (0x8008008C >> 16)
.else
    lui        $ra, (0x80080174 >> 16)
.endif
    b          .L8008024C
.ifdef VERSION_BABES
     ori       $ra, $ra, (0x8008008C & 0xFFFF)
.else
     ori       $ra, $ra, (0x80080174 & 0xFFFF)
.endif
  .L80080174:
    lui        $a0, (0x1F80001C >> 16)
    lw         $v0, (0x1F800000 & 0xFFFF)($a0)
    lw         $v1, (0x1F800004 & 0xFFFF)($a0)
    ctc2       $v0, $0
    lw         $v0, (0x1F800008 & 0xFFFF)($a0)
    ctc2       $v1, $1
    lw         $v1, (0x1F80000C & 0xFFFF)($a0)
    ctc2       $v0, $2
    lw         $v0, (0x1F800010 & 0xFFFF)($a0)
    ctc2       $v1, $3
    lw         $v1, (0x1F800014 & 0xFFFF)($a0)
    ctc2       $v0, $4
    lw         $v0, (0x1F800018 & 0xFFFF)($a0)
    ctc2       $v1, $5
    lw         $v1, (0x1F80001C & 0xFFFF)($a0)
    ctc2       $v0, $6
    ctc2       $v1, $7
    nop
    j          .L800801D0
     nop
    j          .L800801D0
     nop
    addiu      $t4, $t4, 0x28
  .L800801D0:
    lwc2       $0, (0x1F800058 & 0xFFFF)($t9)
    lwc2       $1, (0x1F80005C & 0xFFFF)($t9)
  .L800801D8:
    lw         $t7, (0x1F80006C & 0xFFFF)($t9)
    lw         $v0, (0x1F80005C & 0xFFFF)($t9)
    lwc2       $2, (0x1F800060 & 0xFFFF)($t9)
    lwc2       $3, (0x1F800064 & 0xFFFF)($t9)
    lwc2       $4, (0x1F800068 & 0xFFFF)($t9)
    mtc2       $t7, $5
    bnez       $t0, .L8007F98C
     addiu     $t1, $t1, 0x38
  .L800801F8:
    lui        $at, %hi(D_800CDD98)
    sw         $t4, %lo(D_800CDD98)($at)
  .L80080200:
    lw         $s0, 0x0($sp)
    lw         $s1, 0x4($sp)
    lw         $s2, 0x8($sp)
    lw         $s3, 0xC($sp)
    lw         $s4, 0x10($sp)
    lw         $s5, 0x14($sp)
    lw         $s6, 0x18($sp)
    lw         $s7, 0x1C($sp)
    lw         $fp, 0x20($sp)
    lw         $gp, 0x24($sp)
    lw         $ra, 0x28($sp)
    addiu      $sp, $sp, 0x2C
    lw         $sp, 0x0($sp)
    jr         $ra
     nop
  .L8008023C:
    addiu      $v1, $zero, 0x1
    j          .L8007F9BC
     mtc2      $v1, $24
    nop
  .L8008024C:
    addiu      $at, $zero, 0x3
    beq        $t8, $at, .L80080324
     lui       $t9, (0x1F800054 >> 16)
    addiu      $at, $zero, 0x2
    beq        $t8, $at, .L800802E8
     nop
    addiu      $at, $zero, 0x1
    beq        $t8, $at, .L800802AC
     nop
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
  .L800802AC:
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
  .L800802E8:
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
  .L80080324:
    addu       $t8, $t4, $zero
    addiu      $t4, $t4, 0x28
    slt        $at, $s6, $s5
    beqz       $at, .L80080370
     nop
    slt        $at, $s7, $s5
    beqz       $at, .L80080370
     nop
    lw         $v1, 0x4($a3)
    lw         $v0, 0x10($a3)
    sw         $v1, (0x1F800054 & 0xFFFF)($t9)
    lw         $v1, 0x1C($a3)
    sw         $v0, 0x10($t8)
    sw         $v1, 0x1C($t8)
    sw         $s1, 0x14($t8)
    sw         $s2, 0x20($t8)
    addiu      $s5, $zero, 0x0
    j          .L800803C4
     addiu     $s6, $zero, 0x8
  .L80080370:
    slt        $at, $s7, $s6
    beqz       $at, .L800803A0
     addiu     $s5, $zero, 0x8
    lw         $v0, 0x4($a3)
    lw         $v1, 0x1C($a3)
    sw         $v0, (0x1F800054 & 0xFFFF)($t9)
    sw         $v0, 0x4($t8)
    sw         $v1, 0x1C($t8)
    sw         $s0, 0x8($t8)
    sw         $s2, 0x20($t8)
    j          .L800803C4
     addiu     $s6, $zero, 0x10
  .L800803A0:
    addiu      $s5, $zero, 0x10
    addiu      $s6, $zero, 0x0
    lw         $v0, 0x4($a3)
    lw         $v1, 0x10($a3)
    sw         $v0, (0x1F800054 & 0xFFFF)($t9)
    sw         $v0, 0x4($t8)
    sw         $v1, 0x10($t8)
    sw         $s0, 0x8($t8)
    sw         $s1, 0x14($t8)
  .L800803C4:
    addiu      $a1, $t9, %lo(D_1F800030)
    addu       $a0, $s5, $a1
    lw         $s3, 0x0($a0)
    lw         $s4, 0x4($a0)
    addu       $a2, $s6, $a1
    lw         $s7, 0x0($a2)
    lw         $a1, 0x4($a2)
    sll        $v0, $s3, 16
    sll        $v1, $s7, 16
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    srl        $a0, $v0, 16
    sra        $v0, $s3, 16
    sra        $v1, $s7, 16
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    sll        $v0, $v0, 16
    or         $a0, $a0, $v0
    sw         $s4, (0x1F800070 & 0xFFFF)($t9)
    sw         $a1, (0x1F800074 & 0xFFFF)($t9)
    addu       $v0, $s4, $a1
    sra        $a1, $v0, 1
    mtc2       $a0, $0
    mtc2       $a1, $1
    sw         $a0, (0x1F800048 & 0xFFFF)($t9)
    sw         $a1, (0x1F80004C & 0xFFFF)($t9)
    rtps
    sra        $v0, $s5, 1
    sra        $v1, $s6, 1
    addu       $a2, $s5, $t8
    addu       $a2, $a2, $v0
    addu       $a0, $s5, $a3
    addu       $a0, $a0, $v0
    addu       $a1, $s6, $a3
    addu       $a1, $a1, $v1
    lui        $s7, (0xFEFEFF >> 16)
    ori        $s7, $s7, (0xFEFEFF & 0xFFFF)
    lw         $s4, (0x1F800054 & 0xFFFF)($t9)
    lw         $v0, 0x4($a0)
    lw         $v1, 0x4($a1)
    srl        $s4, $s4, 24
    sll        $s4, $s4, 24
    and        $v0, $v0, $s7
    and        $v1, $v1, $s7
    addu       $v0, $v0, $v1
    srl        $v0, $v0, 1
    or         $v0, $v0, $s4
    sw         $v0, 0x4($a1)
    sw         $v0, 0x4($a2)
    lw         $v0, 0xC($a3)
    lw         $v1, 0x18($a3)
    sw         $v0, 0xC($t8)
    lw         $v0, 0x24($a3)
    sw         $v1, 0x18($t8)
    sw         $v0, 0x24($t8)
    lh         $v0, 0xC($a0)
    lh         $v1, 0xC($a1)
    andi       $s3, $v0, 0xFF
    andi       $fp, $v1, 0xFF
    addu       $s7, $s3, $fp
    srl        $s7, $s7, 1
    andi       $s7, $s7, 0xFF
    srl        $v0, $v0, 8
    srl        $v1, $v1, 8
    addu       $v0, $v0, $v1
    srl        $v0, $v0, 1
    sll        $v0, $v0, 8
    or         $v0, $v0, $s7
    sh         $v0, 0xC($a1)
    sh         $v0, 0xC($a2)
    swc2       $14, 0x8($a1)
    swc2       $14, 0x8($a2)
    addu       $s3, $s5, $zero
    addu       $fp, $s6, $zero
    lw         $s0, 0x8($a3)
    lw         $s1, 0x14($a3)
    lw         $s2, 0x20($a3)
    lw         $v0, (0x1F800074 & 0xFFFF)($t9)
    lw         $v1, (0x1F80004C & 0xFFFF)($t9)
    nop
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    slti       $at, $v0, -0xC8
    bnez       $at, .L80080694
     nop
    lw         $v0, (0x1F800078 & 0xFFFF)($t9)
    nop
    beqz       $v0, .L80080674
     nop
    ori        $v1, $zero, 0x8000
    and        $v0, $s0, $s1
    and        $v0, $v0, $s2
    and        $v0, $v0, $v1
    bnez       $v0, .L80080694
     and       $v0, $s0, $s1
    and        $v0, $v0, $s2
    bltz       $v0, .L80080694
     lui       $v1, (0x2000000 >> 16)
    sll        $v0, $s0, 16
    subu       $v0, $v0, $v1
    sll        $a0, $s1, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    sll        $a0, $s2, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L80080694
     lui       $v1, (0xF00000 >> 16)
    subu       $v0, $s0, $v1
    subu       $a0, $s1, $v1
    or         $v0, $v0, $a0
    subu       $a0, $s2, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L80080694
     addu      $a1, $zero, $zero
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s5
    bnez       $at, .L80080854
     addiu     $a1, $a1, -0x1
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s6
    bnez       $at, .L80080854
     addiu     $a1, $a1, -0x1
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s7
    bnez       $at, .L80080854
     addiu     $a1, $a1, -0x1
  .L80080674:
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x9000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($a3)
    and        $a1, $a3, $t3
    sw         $a1, 0x0($v0)
  .L80080694:
    lw         $s0, 0x8($t8)
    lw         $s1, 0x14($t8)
    lw         $s2, 0x20($t8)
    lw         $v0, (0x1F800070 & 0xFFFF)($t9)
    lw         $v1, (0x1F80004C & 0xFFFF)($t9)
    nop
    addu       $v0, $v0, $v1
    sra        $v0, $v0, 1
    slti       $at, $v0, -0xC8
    bnez       $at, .L8008083C
     nop
    lw         $v0, (0x1F800078 & 0xFFFF)($t9)
    nop
    beqz       $v0, .L8008081C
     nop
    ori        $v1, $zero, 0x8000
    and        $v0, $s0, $s1
    and        $v0, $v0, $s2
    and        $v0, $v0, $v1
    bnez       $v0, .L8008083C
     and       $v0, $s0, $s1
    and        $v0, $v0, $s2
    bltz       $v0, .L8008083C
     lui       $v1, (0x2000000 >> 16)
    sll        $v0, $s0, 16
    subu       $v0, $v0, $v1
    sll        $a0, $s1, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    sll        $a0, $s2, 16
    subu       $a0, $a0, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8008083C
     lui       $v1, (0xF00000 >> 16)
    subu       $v0, $s0, $v1
    subu       $a0, $s1, $v1
    or         $v0, $v0, $a0
    subu       $a0, $s2, $v1
    or         $v0, $v0, $a0
    bgez       $v0, .L8008083C
     addu      $a1, $zero, $zero
    sra        $v0, $s0, 16
    sra        $v1, $s1, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s0, $s1
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s5, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s5
    bnez       $at, .L80080844
     addiu     $a1, $a1, -0x1
    sra        $v0, $s1, 16
    sra        $v1, $s2, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s1, $s2
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s6, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s6
    bnez       $at, .L80080844
     addiu     $a1, $a1, -0x1
    sra        $v0, $s2, 16
    sra        $v1, $s0, 16
    subu       $v0, $v0, $v1
    subu       $v1, $s2, $s0
    sll        $v1, $v1, 16
    sra        $v1, $v1, 16
    mtc2       $v0, $9
    mtc2       $v1, $10
    nop
    nop
    sqr        0
    mfc2       $v0, $25
    mfc2       $v1, $26
    nop
    addu       $s7, $v0, $v1
    ori        $a0, $zero, 0x9C40
    slt        $at, $a0, $s7
    bnez       $at, .L80080844
     addiu     $a1, $a1, -0x1
  .L8008081C:
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, (0x9000000 >> 16)
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t8)
    and        $a1, $t8, $t3
    sw         $a1, 0x0($v0)
  .L8008083C:
    jr         $ra
     nop
  .L80080844:
    addu       $a0, $t9, $s3
    addiu      $a0, $a0, %lo(D_1F800030)
    j          .L8008085C
     addu      $a3, $t8, $zero
  .L80080854:
    addu       $a0, $t9, $fp
    addiu      $a0, $a0, %lo(D_1F800030)
  .L8008085C:
    lw         $v0, (0x1F800078 & 0xFFFF)($t9)
    nop
    addiu      $v0, $v0, -0x1
    sw         $v0, (0x1F800078 & 0xFFFF)($t9)
    lw         $v0, 0x0($a0)
    lw         $v1, 0x4($a0)
    lw         $s7, (0x1F800048 & 0xFFFF)($t9)
    lw         $fp, (0x1F80004C & 0xFFFF)($t9)
    sw         $s7, 0x0($a0)
    sw         $fp, 0x4($a0)
    addiu      $sp, $sp, -0x28
    sw         $s3, 0x0($sp)
    sw         $fp, 0x4($sp)
    sw         $s7, 0x8($sp)
    sw         $fp, 0xC($sp)
    sw         $v0, 0x10($sp)
    sw         $v1, 0x14($sp)
    sw         $a0, 0x18($sp)
    sw         $a3, 0x1C($sp)
    sw         $t8, 0x20($sp)
    sw         $ra, 0x24($sp)
    addu       $t8, $a1, $zero
.ifdef VERSION_BABES
    lui        $ra, (0x800807D8 >> 16)
.else
    lui        $ra, (0x800808C0 >> 16)
.endif
    b          .L8008024C
.ifdef VERSION_BABES
     ori       $ra, $ra, (0x800807D8 & 0xFFFF)
.else
     ori       $ra, $ra, (0x800808C0 & 0xFFFF)
.endif
    lw         $s3, 0x0($sp)
    lw         $fp, 0x4($sp)
    lw         $s7, 0x8($sp)
    lw         $fp, 0xC($sp)
    lw         $v0, 0x10($sp)
    lw         $v1, 0x14($sp)
    lw         $a0, 0x18($sp)
    lw         $a3, 0x1C($sp)
    lw         $t8, 0x20($sp)
    lw         $ra, 0x24($sp)
    addiu      $sp, $sp, 0x28
    sw         $s7, 0x48($t9)
    sw         $fp, 0x4C($t9)
    sw         $v0, 0x0($a0)
    sw         $v1, 0x4($a0)
    lw         $v0, 0x78($t9)
    nop
    addiu      $v0, $v0, 0x1
    sw         $v0, 0x78($t9)
    bne        $a3, $t8, .L80080694
     nop
    jr         $ra
     nop
endlabel func_8007F6F4

dlabel D_8008091C
    .word 0x492759A0
    .word 0x2F3789EC
enddlabel D_8008091C

glabel func_80080924
    addu       $v0, $sp, $zero
    lui        $sp, 0x1F80
    ori        $sp, $sp, 0x3FC
    sw         $v0, 0x0($sp)
    addiu      $sp, $sp, -0x30
    sw         $s0, 0x0($sp)
    sw         $s1, 0x4($sp)
    sw         $s2, 0x8($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x10($sp)
    sw         $s5, 0x14($sp)
    sw         $s6, 0x18($sp)
    sw         $s7, 0x1C($sp)
    sw         $fp, 0x20($sp)
    sw         $gp, 0x24($sp)
    sw         $fp, 0x28($sp)
    sw         $ra, 0x2C($sp)
    ctc2       $zero, $21
    ctc2       $zero, $22
    ctc2       $zero, $23
    sll        $t6, $a0, 16
    sll        $t7, $a1, 16
    ori        $t7, $t7, 0x2000
    addiu      $t8, $zero, 0x20
    addiu      $t9, $zero, 0x2020
    add        $t6, $t6, $a2
    add        $t7, $t7, $a2
    add        $t8, $t8, $a2
    add        $t9, $t9, $a2
    lui        $fp, %hi(D_8008091C)
    lw         $fp, %lo(D_8008091C)($fp)
    lui        $gp, %hi(D_8008091C + 4)
    lw         $gp, %lo(D_8008091C + 4)($gp)
    lui        $t4, %hi(D_800CDD98)
    lw         $t4, %lo(D_800CDD98)($t4)
    lui        $t3, 0xFF
    ori        $t3, $t3, 0xFFFF
    addiu      $t1, $zero, 0x9
    addiu      $s1, $zero, -0x7530
  .L800809C0:
    addiu      $sp, $sp, -0x4
    sw         $gp, 0x0($sp)
    addiu      $t0, $zero, 0x3
    lui        $v0, %hi(D_800CDC9C)
    lw         $v0, %lo(D_800CDC9C)($v0)
    nop
    lw         $v1, 0x134($v0)
    ori        $s0, $zero, 0xA240
    sll        $v1, $v1, 16
    or         $s0, $s0, $v1
    addiu      $t4, $t4, 0x34
    lui        $t2, %hi(D_800CDCC4)
    lw         $t2, %lo(D_800CDCC4)($t2)
    addiu      $t5, $zero, 0x1EF8
    mtc2       $a3, $6
  .L800809FC:
    lui        $at, 0x1FF
    and        $v0, $fp, $at
    addu       $v0, $v0, $s0
    mtc2       $v0, $0
    mtc2       $s1, $1
    addiu      $s1, $s1, 0x1770
    lui        $at, 0x1FF
    and        $v0, $gp, $at
    addu       $v0, $v0, $s0
    mtc2       $v0, $2
    mtc2       $s1, $3
    addiu      $s0, $s0, 0x1770
    addiu      $s1, $s1, -0x1770
    lui        $at, 0x1FF
    and        $v0, $fp, $at
    addu       $v0, $v0, $s0
    mtc2       $v0, $4
    mtc2       $s1, $5
    addiu      $s1, $s1, 0x1770
    nop
    rtpt
    sw         $t6, 0xC($t4)
    sw         $t7, 0x18($t4)
    sw         $t8, 0x24($t4)
    sw         $t9, 0x30($t4)
    mfc2       $s5, $17
    mfc2       $s6, $18
    mfc2       $s7, $19
    nop
    slti       $at, $s5, 0x3E8
    bnez       $at, .L80080AB4
     nop
    slti       $at, $s5, 0x5771
    beqz       $at, .L80080AB4
     nop
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, 0xC00
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    swc2       $12, 0x8($t4)
    swc2       $13, 0x14($t4)
    swc2       $14, 0x20($t4)
  .L80080AB4:
    swc2       $12, -0x14($t4)
    swc2       $13, -0x8($t4)
    swc2       $14, 0x3C($t4)
    slti       $at, $s5, 0x3FFD
    bnez       $at, .L80080AD0
     sra        $v1, $s5, 2
    addiu      $v1, $zero, 0xFFF
  .L80080AD0:
    mtc2       $v1, $8
    nop
    nop
    dpcs
    mfc2       $v0, $22
    slti       $at, $s6, 0x3FFD
    bnez       $at, .L80080AF4
     sra        $v1, $s6, 2
    addiu      $v1, $zero, 0xFFF
  .L80080AF4:
    mtc2       $v1, $8
    sw         $v0, 0x4($t4)
    sw         $v0, -0x18($t4)
    dpcs
    mfc2       $v0, $22
    slti       $at, $s7, 0x3FFD
    bnez       $at, .L80080B18
     sra        $v1, $s7, 2
    addiu      $v1, $zero, 0xFFF
  .L80080B18:
    mtc2       $v1, $8
    sw         $v0, 0x10($t4)
    sw         $v0, -0xC($t4)
    dpcs
    mfc2       $v0, $22
    nop
    sw         $v0, 0x1C($t4)
    sw         $v0, 0x38($t4)
    lui        $at, 0x1FF
    and        $v0, $gp, $at
    addu       $v0, $v0, $s0
    mtc2       $v0, $0
    mtc2       $s1, $1
    addiu      $s0, $s0, 0x1770
    addiu      $s1, $s1, -0x1770
    lui        $at, 0x1FF
    and        $v0, $fp, $at
    addu       $v0, $v0, $s0
    mtc2       $v0, $2
    mtc2       $s1, $3
    addiu      $s1, $s1, 0x1770
    lui        $at, 0x1FF
    and        $v0, $gp, $at
    addu       $v0, $v0, $s0
    mtc2       $v0, $4
    mtc2       $s1, $5
    addiu      $s1, $s1, -0x1770
    addiu      $s0, $s0, 0x1770
    rtpt
    addiu      $t4, $t4, 0x34
    slti       $at, $s7, 0x3E8
    bnez       $at, .L80080BE4
     nop
    slti       $at, $s7, 0x5771
    beqz       $at, .L80080BE4
     nop
    sw         $t6, 0xC($t4)
    sw         $t7, 0x18($t4)
    sw         $t8, 0x24($t4)
    sw         $t9, 0x30($t4)
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, 0xC00
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    swc2       $12, 0x14($t4)
    swc2       $13, 0x20($t4)
    swc2       $14, 0x2C($t4)
  .L80080BE4:
    swc2       $12, -0x8($t4)
    swc2       $13, 0x3C($t4)
    swc2       $14, 0x48($t4)
    mfc2       $s5, $17
    mfc2       $s6, $18
    mfc2       $s7, $19
    slti       $at, $s5, 0x3FFD
    bnez       $at, .L80080C0C
     sra        $v1, $s5, 2
    addiu      $v1, $zero, 0xFFF
  .L80080C0C:
    mtc2       $v1, $8
    nop
    nop
    dpcs
    srl        $v0, $fp, 24
    sll        $v1, $fp, 8
    or         $v1, $v1, $v0
    subu       $fp, $fp, $v1
    mfc2       $v0, $22
    slti       $at, $s6, 0x3FFD
    bnez       $at, .L80080C40
     sra        $v1, $s6, 2
    addiu      $v1, $zero, 0xFFF
  .L80080C40:
    mtc2       $v1, $8
    sw         $v0, 0x10($t4)
    sw         $v0, -0xC($t4)
    dpcs
    srl        $v0, $gp, 24
    sll        $v1, $gp, 8
    or         $v1, $v1, $v0
    subu       $gp, $gp, $v1
    mfc2       $v0, $22
    slti       $at, $s7, 0x3FFD
    bnez       $at, .L80080C74
     sra        $v1, $s7, 2
    addiu      $v1, $zero, 0xFFF
  .L80080C74:
    mtc2       $v1, $8
    sw         $v0, 0x1C($t4)
    sw         $v0, 0x38($t4)
    dpcs
    mfc2       $v0, $22
    nop
    sw         $v0, 0x28($t4)
    sw         $v0, 0x44($t4)
    addiu      $t4, $t4, 0x34
    addiu      $t0, $t0, -0x1
    beqz       $t0, .L80080CEC
     nop
    slti       $at, $s7, 0x3E8
    bnez       $at, .L80080CEC
     nop
    slti       $at, $s7, 0x5771
    beqz       $at, .L80080CEC
     nop
    addu       $v0, $t2, $t5
    lw         $v1, 0x0($v0)
    lui        $a1, 0xC00
    and        $a0, $v1, $t3
    or         $a0, $a0, $a1
    sw         $a0, 0x0($t4)
    and        $a1, $t4, $t3
    sw         $a1, 0x0($v0)
    sw         $t6, 0xC($t4)
    sw         $t7, 0x18($t4)
    sw         $t8, 0x24($t4)
    sw         $t9, 0x30($t4)
  .L80080CEC:
    bnez       $t0, .L800809FC
     addiu      $t4, $t4, 0x34
    lw         $fp, 0x0($sp)
    addiu      $sp, $sp, 0x4
    addiu      $t1, $t1, -0x1
    bnez       $t1, .L800809C0
     addiu      $s1, $s1, 0x1770
    lui        $at, %hi(D_800CDD98)
    sw         $t4, %lo(D_800CDD98)($at)
    lw         $s0, 0x0($sp)
    lw         $s1, 0x4($sp)
    lw         $s2, 0x8($sp)
    lw         $s3, 0xC($sp)
    lw         $s4, 0x10($sp)
    lw         $s5, 0x14($sp)
    lw         $s6, 0x18($sp)
    lw         $s7, 0x1C($sp)
    lw         $fp, 0x20($sp)
    lw         $gp, 0x24($sp)
    lw         $fp, 0x28($sp)
    lw         $ra, 0x2C($sp)
    addiu      $sp, $sp, 0x30
    lw         $sp, 0x0($sp)
    jr         $ra
     nop
endlabel func_80080924
