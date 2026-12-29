#include "gy_302.h"
#include "delay.h"
#include "ssd1306.h"
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>



#define RCC_APB1ENR  REG32(0x4002101Cu)
#define CR1    REG32(0x40005400u)
#define CR2    REG32(0x40005404u)
#define DR     REG32(0x40005410u)
#define SR1    REG32(0x40005414u)
#define SR2    REG32(0x40005418u)
#define CCR    REG32(0x4000541Cu)
#define TRISE  REG32(0x40005420u)


#define PCLK1_MHZ 8u 


#define RCC_BASE    0x40021000UL
#define GPIOC_BASE  0x40011000UL

#define GPIOC_CRH (*(volatile uint32_t *)(GPIOC_BASE + 0x04))

#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE  + 0x18))
#define PIN_PC13_SCL 13
#define PIN_PC14_SDA 14


#define GPIOC_IDR   (*(volatile uint32_t *)(GPIOC_BASE + 0x08))
#define GPIOC_BSRR  (*(volatile uint32_t *)(GPIOC_BASE + 0x10))
#define GPIOC_BRR   (*(volatile uint32_t *)(GPIOC_BASE + 0x14))





#define REG32(addr)  (*(volatile uint32_t *)(addr))

#define RCC_APB2ENR  REG32(0x40021018u)
#define GPIOB_CRL    REG32(0x40010C00u)
#define GPIOB_IDR    REG32(0x40010C08u)
#define GPIOB_BSRR   REG32(0x40010C10u)
#define GPIOB_BRR    REG32(0x40010C14u)

#define SCL_HIGH()   (GPIOB_BSRR = (1u << 6))
#define SCL_LOW()    (GPIOB_BRR  = (1u << 6))
#define SDA_HIGH()   (GPIOB_BSRR = (1u << 7))
#define SDA_LOW()    (GPIOB_BRR  = (1u << 7))
#define SDA_READ()   ((GPIOB_IDR >> 7) & 1u)

void i2c_gpio_init(void)
{
    RCC_APB2ENR |= (1u << 3) | (1u << 0);   // GPIOB、AFIO
    RCC_APB1ENR |= (1u << 21);              // I2C1
    GPIOB_CRL = (GPIOB_CRL & 0x00FFFFFFu) | 0xEE000000u; // 复用开漏

    CR1 = (1u << 15);  CR1 = 0;             // 复位 I2C
    CR2 = PCLK1_MHZ;
    CCR = PCLK1_MHZ * 5u;                   // 100 kHz
    TRISE = PCLK1_MHZ + 1u;
    CR1 = 1u;                               // PE
}


int wait_sr1(uint32_t flag)
{
    for (uint32_t t = 100000; t; t--)
        if (SR1 & flag) return 0;
    CR1 |= (1u << 9);                       // 超时，发 STOP
    SR1 &= ~(1u << 10);                     // 清 NACK 标志
    return -1;
}

int i2c1_start(uint8_t addr)
{
    for (uint32_t t = 100000; (CR1 & (1u << 9)) && t; t--) {}
    CR1 |= (1u << 8);                       // START
    if (wait_sr1(1u << 0)) return -1;       // SB
    DR = addr;
    return wait_sr1(1u << 1);               // ADDR
}

int bh1750_cmd(uint8_t cmd)
{
    if (i2c1_start(0x46)) return -1;
    (void)SR1; (void)SR2;                   // 清 ADDR
    DR = cmd;
    if (wait_sr1(1u << 2)) return -1;       // BTF
    CR1 |= (1u << 9);
    return 0;
}





int bh1750_read(uint16_t *raw)
{
    CR1 |= (1u << 10) | (1u << 11);         // ACK、POS
    if (i2c1_start(0x47)) return -1;
    (void)SR1; (void)SR2;
    CR1 &= ~(1u << 10);                     // 第 2 字节回 NACK
    if (wait_sr1(1u << 2)) return -1;
    CR1 |= (1u << 9);
    uint8_t hi = DR, lo = DR;
    CR1 &= ~(1u << 11);
    *raw = ((uint16_t)hi << 8) | lo;
    return 0;
}










// ack=1：继续读；ack=0：最后一个字节
static uint8_t i2c_read_byte(int ack)
{
    uint8_t v = 0;
    SDA_HIGH();                  // 读之前释放 SDA
    for (int i = 0; i < 8; i++) {
        delay_us(5);
        SCL_HIGH();
        delay_us(5);
        v = (v << 1) | SDA_READ();
        SCL_LOW();
    }
    if (ack) SDA_LOW(); else SDA_HIGH();
    delay_us(5);
    SCL_HIGH();
    delay_us(5);
    SCL_LOW();
    SDA_HIGH();
    return v;
}









// #define SCL_HIGH() SCL_HIGH()
// #define SCL_LOW()  SCL_LOW()
// #define SDA_HIGH() SDA_HIGH()
// #define SDA_LOW()  SDA_LOW()
// #define SDA_READ() SDA_READ() 
#define printf_info(c) ssd1306_set_cursor(0, 6); \
                       ssd1306_puts(c);

char buf[20];

#define offset(x) (4U * ((x) - 8))
int32_t gy_302_init(void)
{
    /* 开 GPIOC 时钟（APB2ENR bit 4 = IOPCEN） */
    i2c_gpio_init();
    return 0;
}

static int32_t gy_302_start(void)
{

    


    SCL_HIGH();
    SDA_HIGH();
    delay_us(5);
    SDA_LOW();  /* SCL 高时 SDA 下降沿 = START */
    delay_us(5);
    SCL_LOW();
    delay_us(5);
    return 0;
}
static int32_t gy_302_stop(void)
{
    SDA_LOW();

    

    delay_us(5);
    SCL_HIGH();
    delay_us(5);
    SDA_HIGH();
    delay_us(5);
    return 0;
}
static int32_t gy_302_write_byte_ack(uint8_t byte)
{
    for(int j=0;j<8;j++)
    {
        if((byte & (0x80>>j))!=0)
        {
            SDA_HIGH();
            
        }
        else
        {
            SDA_LOW();
        }
        delay_us(5);
        SCL_HIGH();
        delay_us(5);
        SCL_LOW();
        delay_us(5);
    }
    /* 读取 ACK 应答 */
    SDA_HIGH();  /* 释放 SDA */
    delay_us(5);
    SCL_HIGH();
    delay_us(5);
    uint8_t ack = SDA_READ();  /* 0 = ACK, 1 = NACK */
    SCL_LOW();
    delay_us(5);
    return ack ? -1 : 0;
}

int32_t gy_302_write_byte(uint8_t* byte,uint32_t len)
{
    gy_302_start();
    for(uint32_t i=0;i<len;i++)
    {
        if(gy_302_write_byte_ack(byte[i]) != 0)
        {

            return -1;
        }    
        

    }
    gy_302_stop();
    return 0;
}
static int32_t gy_302_read_byte_ack(uint8_t* byte, uint8_t last)
{
    *byte = 0;
    for(int j=0;j<8;j++)
    {
        SCL_HIGH();
        delay_us(5);
        if(SDA_READ()!=0)
        {
            *byte |= (0x80>>j);
            __itoa(*byte, buf, 16); 
            //printf_info("g_ack: byte = 0x");
        }
        SCL_LOW();
        delay_us(5);
    }
    /* 发送 ACK 或 NACK */
    if (last)
        SDA_HIGH();  // NACK - 最后一个字节
    else
        SDA_LOW();   // ACK - 继续读取
    delay_us(5);
    SCL_HIGH();
    delay_us(5);
    SCL_LOW();
    SDA_HIGH();  // 恢复 SDA
    delay_us(5);
    return 0;
}
int count = 0;
int16_t gy_302_read_byte(uint8_t* byte,uint32_t len)
{
    gy_302_start();
    // 发送读地址 0x8D (0x46 << 1 | 1)
    if(gy_302_write_byte_ack(0x8D) != 0)
    {
        //printf_info("gy_302_read_byte: NACK on address");
        return -1;
    }
        
    
    for(uint32_t i=0;i<len;i++)
    {
        uint8_t last = (i == len - 1);
        if(gy_302_read_byte_ack(&byte[i], last) != 0)
        {
            
            return -1;
        }
        
        __itoa(count, buf, 10);
        count++;
        
            
    }

    gy_302_stop();
    return 0;
}
int16_t gy_302_cmd(uint8_t* cmd,int16_t len)
{
    uint8_t tx_data[2];
    uint8_t rx_data[2];
    int32_t ret;

    // 写命令：设备地址(写) + 命令字节

    ret = gy_302_write_byte(cmd, len);
    if (ret != 0)
    {

        return -1;

    }

    delay_ms(15); // BH1750 需要至少 15ms 执行命令

    // 读取数据（2字节）
    ret = gy_302_read_byte(rx_data, 2);
    if (ret != 0) 
    {
        
        return -1;
    }

    return ((uint16_t)rx_data[0] << 8) | rx_data[1];
}
int16_t gy_302_cmd1(uint8_t* cmd,int16_t len)
{
    int32_t ret;
    // 写命令：设备地址(写) + 命令字节
    ret = gy_302_write_byte(cmd, len);
    if (ret != 0)
    {

        return -1;

    }
}
int16_t gy_302_read_byte1(uint8_t* byte,uint32_t len)
{
    gy_302_start();
    // 发送读地址 0x8D (0x46 << 1 | 1)
    if(gy_302_write_byte_ack(0x8D) != 0)
    {
        return -1;
    }

    for(uint32_t i=0;i<len;i++)
    {
        uint8_t last = (i == len - 1);
        if(gy_302_read_byte_ack(&byte[i], last) != 0)
        {
            return -1;
        }
    }

    gy_302_stop();
    return 0;
}


int gy_302_test(void)
{
    // int count = 10;
    while(1)
    {
        // SDA_HIGH();
        // delay_us(1);
    
        SDA_LOW();
        delay_us(1);
    }
    return 0;
}