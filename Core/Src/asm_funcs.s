@ C + Assembly 混用示例
@ 编译器: arm-none-eabi-gcc, .s 文件由 GCC 预处理后送汇编器

    .syntax unified
    .cpu    cortex-m3
    .thumb

@ -------------------------------------------------------
@ uint32_t asm_add(uint32_t a, uint32_t b)
@   参数: r0=a, r1=b   返回: r0
@ -------------------------------------------------------
    .section .text.asm_add
    .global  asm_add
    .type    asm_add, %function
asm_add:
    add     r0, r0, r1
    bx      lr
    .size   asm_add, . - asm_add

@ -------------------------------------------------------
@ void asm_delay(uint32_t cycles)
@   参数: r0=cycles
@   用 Cortex-M3 指令计循环，每次循环 ~3 个时钟周期
@ -------------------------------------------------------
    .section .text.asm_delay
    .global  asm_delay
    .type    asm_delay, %function
asm_delay:
    cbz     r0, .Ldelay_done    @ cycles==0 直接返回
.Ldelay_loop:
    subs    r0, r0, #1
    bne     .Ldelay_loop
.Ldelay_done:
    bx      lr
    .size   asm_delay, . - asm_delay

    .end
