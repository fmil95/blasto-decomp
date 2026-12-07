.include "macro.inc"

/* memset (hand-written assembly): fill size bytes at dst with c. */

.set noat
.set noreorder

.section .text, "ax"

glabel func_800A67A4
    andi       $a1, $a1, 0xFF
    addu       $t0, $a1, $zero
    sll        $t0, $t0, 8
    or         $t0, $t0, $a1
    sll        $t0, $t0, 8
    or         $t0, $t0, $a1
    sll        $t0, $t0, 8
    addiu      $t2, $zero, -0x1
    addiu      $t3, $zero, -0x4
    andi       $t1, $a0, 0x3
    beqz       $t1, .L800A6800
     or        $t0, $t0, $a1
    negu       $t1, $t1
    addiu      $t1, $t1, 0x4
    subu       $a2, $a2, $t1
    bgez       $a2, .L800A67F0
     nop
    addu       $t1, $t1, $a2
    addu       $a2, $zero, $zero
.L800A67F0:
    sb         $t0, 0x0($a0)
    addiu      $t1, $t1, -0x1
    bnez       $t1, .L800A67F0
     addiu     $a0, $a0, 0x1
.L800A6800:
    srl        $t1, $a2, 2
    beqz       $t1, .L800A6818
.L800A6808:
     addiu     $t1, $t1, -0x1
    sw         $t0, 0x0($a0)
    bnez       $t1, .L800A6808
     addiu     $a0, $a0, 0x4
.L800A6818:
    andi       $t1, $a2, 0x3
    beqz       $t1, .L800A6830
.L800A6820:
     addiu     $t1, $t1, -0x1
    sb         $t0, 0x0($a0)
    bnez       $t1, .L800A6820
     addiu     $a0, $a0, 0x1
.L800A6830:
    jr         $ra
     nop
endlabel func_800A67A4
