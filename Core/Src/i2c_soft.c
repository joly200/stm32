#include "i2c_soft.h"

/* STM32F103 寄存器定义：GPIOB、RCC */
#define RCC_BASE    0x40021000UL
#define GPIOB_BASE  0x40010C00UL

#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE  + 0x18))
#define GPIOB_CRL   (*(volatile uint32_t *)(GPIOB_BASE + 0x00))
#define GPIOB_CRH   (*(volatile uint32_t *)(GPIOB_BASE + 0x04))
#define GPIOB_IDR   (*(volatile uint32_t *)(GPIOB_BASE + 0x08))
#define GPIOB_BSRR  (*(volatile uint32_t *)(GPIOB_BASE + 0x10))
#define GPIOB_BRR   (*(volatile uint32_t *)(GPIOB_BASE + 0x14))

/* PB9 = SCL, PB8 = SDA */
#define SCL_PIN 9
#define SDA_PIN 8

#define SCL_HIGH() (GPIOB_BSRR = (1U << SCL_PIN))
#define SCL_LOW()  (GPIOB_BRR  = (1U << SCL_PIN))
#define SDA_HIGH() (GPIOB_BSRR = (1U << SDA_PIN))
#define SDA_LOW()  (GPIOB_BRR  = (1U << SDA_PIN))
#define SDA_READ() ((GPIOB_IDR >> SDA_PIN) & 1U)

static void i2c_delay(void)
{
    for (volatile uint32_t i = 0; i < 20; i++)
        ;
}

void i2c_init(void)
{
    /* 开 GPIOB 时钟（APB2ENR bit3 = IOPBEN） */
    RCC_APB2ENR |= (1U << 3);

    /* PB8 (SDA)：开漏输出 2MHz -> CRH bits[3:0] = 0110 */
    GPIOB_CRH = (GPIOB_CRH & ~(0xFU << 0)) | (0x6U << 0);

    /* PB9 (SCL)：开漏输出 2MHz -> CRH bits[7:4] = 0110 */
    GPIOB_CRH = (GPIOB_CRH & ~(0xFU << 4)) | (0x6U << 4);

    SCL_HIGH();
    SDA_HIGH();
    i2c_delay();
}

void i2c_start(void)
{
    SDA_HIGH();
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    SDA_LOW();  /* SCL 高时 SDA 下降沿 = START */
    i2c_delay();
    SCL_LOW();
    i2c_delay();
}

void i2c_stop(void)
{
    SDA_LOW();
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    SDA_HIGH(); /* SCL 高时 SDA 上升沿 = STOP */
    i2c_delay();
}

uint8_t i2c_write_byte(uint8_t byte)
{
    for (int8_t i = 7; i >= 0; i--) {
        if ((byte >> i) & 1U)
            SDA_HIGH();
        else
            SDA_LOW();
        i2c_delay();
        SCL_HIGH();
        i2c_delay();
        SCL_LOW();
        i2c_delay();
    }

    /* 第 9 个时钟：读 ACK */
    SDA_HIGH();     /* 释放 SDA */
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    uint8_t nack = SDA_READ(); /* 0 = ACK */
    SCL_LOW();
    i2c_delay();
    return nack;
}
