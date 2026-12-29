#include "delay.h"

/* asm_funcs.s 中定义，3 个时钟周期/次循环 */
extern void asm_delay(uint32_t cycles);

/*
 * HSI 8MHz: 1µs = 8 个时钟周期
 * asm_delay 每次循环 3 个周期 → 1µs ≈ 8/3 ≈ 3 次循环
 * 用 us*3 略微保守（约 1.125µs/单位），适合大多数时序协议
 */
void delay_us(uint32_t us)
{
    if (us == 0) return;
    asm_delay(us * 3);
}

void delay_ms(uint32_t ms)
{
    while (ms--)
        delay_us(1000);
}
