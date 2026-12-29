#include "data.h"
#include "delay.h"
#include "ssd1306.h"

#define RCC_BASE    0x40021000UL
#define GPIOB_BASE  0x40010C00UL

#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE  + 0x18))
#define GPIOB_CRH   (*(volatile uint32_t *)(GPIOB_BASE + 0x04))
#define GPIOB_ODR   (*(volatile uint32_t *)(GPIOB_BASE + 0x0C))
#define GPIOB_IDR   (*(volatile uint32_t *)(GPIOB_BASE + 0x08))
#define GPIOB_BSRR  (*(volatile uint32_t *)(GPIOB_BASE + 0x10))
#define GPIOB_BRR   (*(volatile uint32_t *)(GPIOB_BASE + 0x14))

/* PB12 = DHT11 DATA */
#define DATA_PIN 12

#define DATA_LOW()   (GPIOB_BRR  = (1U << DATA_PIN))
#define DATA_HIGH()  (GPIOB_BSRR = (1U << DATA_PIN))
#define DATA_READ()  ((GPIOB_IDR >> DATA_PIN) & 1U)

/* 推挽输出 2MHz：主动驱动总线（起始信号拉低阶段用） */
#define DATA_OUT_PP()  (GPIOB_CRH = (GPIOB_CRH & ~(0xFU << 16)) | (0x2U << 16))
/* 上拉输入：释放总线给 DHT11，靠内部上拉读到高电平 */
#define DATA_IN_PU()   (GPIOB_CRH = (GPIOB_CRH & ~(0xFU << 16)) | (0x8U << 16))

/* 等待电平变化，unit ≈ 1.2µs；返回 0 表示超时 */
static int dht_wait_level(int level, uint32_t max_units)
{
    uint32_t t = 0;
    while (DATA_READ() == (unsigned)level) {
        if (++t > max_units)
            return 0;
        delay_us(1);
    }
    return 1;
}

void data_init(void)
{
    RCC_APB2ENR |= (1U << 3);            /* GPIOB 时钟 */

    /* 先置 ODR=1，切输入模式时选中“上拉”（CNF=10 时 ODR 决定上/下拉） */
    DATA_HIGH();
    DATA_IN_PU();                         /* 空闲态：上拉输入，总线释放 */
}

/*
 * 读一帧：湿度整数/小数、温度整数/小数、校验和，共 40 位
 * 返回 0 成功，1 无响应，2 校验错误
 */
int dht11_read(uint8_t out[5])
{
    int i, bit;

    /* ---- 主机起始信号：拉低 >=18ms ---- */
    DATA_OUT_PP();
    DATA_LOW();
    delay_ms(20);
    DATA_HIGH();          /* 推挽下先输出高再切输入，避免出现低脉冲毛刺 */
    DATA_IN_PU();
    delay_us(30);

    /* ---- 等 DHT11 响应：80µs 低 + 80µs 高 ---- */
    if (!dht_wait_level(0, 200)) return 1;   /* 等它拉低 */
    if (!dht_wait_level(1, 200)) return 1;   /* 等低电平结束 */
    if (!dht_wait_level(0, 200)) return 1;   /* 等 80µs 高电平结束 */

    /* ---- 40 位数据：每 bit 先 50µs 低，再 26µs(0)/70µs(1) 高 ---- */
    for (i = 0; i < 5; i++)
        out[i] = 0;

    for (bit = 0; bit < 40; bit++) {
        if (!dht_wait_level(0, 100)) return 1;   /* 50µs 低电平结束 */

        /* 紧循环数高电平宽度：0 位 ≈26µs → ~13 计数，1 位 ≈70µs → ~35 计数 */
        uint32_t cnt = 0;
        while (DATA_READ() == 1) {
            if (++cnt > 200) return 1;
        }
        out[bit / 8] = (out[bit / 8] << 1) | (cnt > 25 ? 1U : 0U);
    }

    /* 校验：前 4 字节之和低 8 位 == 第 5 字节 */
    if ((uint8_t)(out[0] + out[1] + out[2] + out[3]) != out[4])
        return 2;

    return 0;
}

uint64_t data_read_byte(void)
{
    uint8_t d[5];
    if (dht11_read(d) != 0)
        return 0xFFFFFFFFFFFFFFFFULL;
    return ((uint64_t)d[0] << 32) | ((uint64_t)d[1] << 24) |
           ((uint64_t)d[2] << 16) | ((uint64_t)d[3] << 8)  | d[4];
}
