.syntax unified
.cpu cortex-m0plus
.thumb

.section .isr_vector,"a",%progbits
.align 2
.global vector_table
vector_table:
.word _estack
.word Reset_Handler
.word Default_Handler /* NMI */
.word Default_Handler /* HardFault */
.rept 7
.word 0
.endr
.word Default_Handler /* SVCall */
.word 0
.word 0
.word Default_Handler /* PendSV */
.word Default_Handler /* SysTick (unused) */
.rept 32
.word Default_Handler
.endr

.section .text.Reset_Handler,"ax",%progbits
.global Reset_Handler
.thumb_func
Reset_Handler:
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
1:
    cmp r1, r2
    bcs 2f
    ldr r3, [r0]
    str r3, [r1]
    adds r0, #4
    adds r1, #4
    b 1b
2:
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0
3:
    cmp r1, r2
    bcs 4f
    str r3, [r1]
    adds r1, #4
    b 3b
4:
    bl main
5:
    b 5b

.section .text.Default_Handler,"ax",%progbits
.global Default_Handler
.thumb_func
Default_Handler:
    b Default_Handler
