/* context_switch.s - PendSV Handler for Context Switching */

    .syntax unified
    .cpu cortex-m4
    .thumb

    .global PendSV_Handler
    .extern current_tcb
    .extern next_tcb

    .text
    .thumb_func

/* =================================================================
 * PendSV_Handler - Context Switch Implementation
 * =================================================================*/
PendSV_Handler:
    /* Disable interrupts during context switch */
    CPSID   I

    /* Get current task's PSP */
    MRS     r0, PSP
    
    /* Check if this is first task switch */
    LDR     r2, =current_tcb
    LDR     r1, [r2]
    CBZ     r1, restore_context     /* If current_tcb is NULL, skip save */

    /* Save context of current task */
    /* Save r4-r11 (callee-saved registers) */
    STMDB   r0!, {r4-r11}
    
    /* Save current PSP to TCB */
    /* Assuming PSP is at offset 8 in TCB (after magic_number and task_id) */
    STR     r0, [r1, #8]

restore_context:
    /* Load next task's TCB */
    LDR     r2, =next_tcb
    LDR     r1, [r2]
    
    /* Update current_tcb = next_tcb */
    LDR     r2, =current_tcb
    STR     r1, [r2]
    
    /* Load next task's PSP from TCB */
    LDR     r0, [r1, #8]
    
    /* Restore r4-r11 from new task's stack */
    LDMIA   r0!, {r4-r11}
    
    /* Update PSP to new task's stack */
    MSR     PSP, r0
    
    /* Ensure changes take effect */
    ISB
    
    /* Enable interrupts */
    CPSIE   I
    
    /* Return using PSP, return to Thread mode */
    LDR     lr, =0xFFFFFFFD
    BX      lr

    .end