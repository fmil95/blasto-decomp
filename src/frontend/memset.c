#include "memset.h"

void *func_8005EAD0(void *dst, s32 c, u32 size) 
{
    asm("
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
        beqz       $t1, L8005EB2C  
        or         $t0, $t0, $a1    
        negu       $t1, $t1         
        addiu      $t1, $t1, 0x4    
        subu       $a2, $a2, $t1    
        bgez       $a2, L8005EB1C  
        addu       $t1, $t1, $a2    
        addu       $a2, $zero, $zero
    L8005EB1C:
        sb         $t0, 0x0($a0)    
        addiu      $t1, $t1, -0x1   
        bnez       $t1, L8005EB1C  
        addiu      $a0, $a0, 0x1    
    L8005EB2C:
        srl        $t1, $a2, 2      
        beqz       $t1, L8005EB44  
    L8005EB34:
        addiu      $t1, $t1, -0x1   
        sw         $t0, 0x0($a0)    
        bnez       $t1, L8005EB34  
        addiu      $a0, $a0, 0x4   
    L8005EB44: 
        andi       $t1, $a2, 0x3    
        beqz       $t1, L8005EB5C  
    L8005EB4C:
        addiu      $t1, $t1, -0x1   
        sb         $t0, 0x0($a0)    
        bnez       $t1, L8005EB4C  
        addiu      $a0, $a0, 0x1    
    L8005EB5C:
    ");
}
