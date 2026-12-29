#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include "i2c_soft.h"
#include "ssd1306.h"
#include "delay.h"
#include "data.h"
#include "gy_302.h"

/* 简单的 snprintf 实现（仅支持 %d 和 %0*d） */
static int my_snprintf(char *buf, size_t size, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    int len = 0;
    int i = 0;
    while (fmt[i] && len < (int)size - 1) {
        if (fmt[i] == '%') {
            i++;
            if (fmt[i] == 'd') {
                int val = va_arg(args, int);
                if (val < 0) {
                    buf[len++] = '-';
                    val = -val;
                }
                char tmp[12];
                int n = 0;
                do {
                    tmp[n++] = '0' + (val % 10);
                    val /= 10;
                } while (val > 0 && n < 12);
                while (n > 0) buf[len++] = tmp[--n];
            } else if (fmt[i] == '0' && fmt[i+1] == '*' && fmt[i+2] == 'd') {
                int width = va_arg(args, int);
                int val = va_arg(args, int);
                char tmp[12];
                int n = 0;
                do {
                    tmp[n++] = '0' + (val % 10);
                    val /= 10;
                } while (val > 0 && n < 12);
                while (n < width && len < (int)size - 1) {
                    buf[len++] = '0';
                }
                while (n > 0 && len < (int)size - 1) {
                    buf[len++] = tmp[--n];
                }
                i += 2;
            }
        } else {
            buf[len++] = fmt[i++];
        }
    }
    buf[len] = '\0';
    va_end(args);
    return len;
}

/* PC13 板载 LED (低电平亮) */
#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018UL)
#define GPIOC_CRH   (*(volatile uint32_t *)0x40011004UL)
#define GPIOC_BSRR  (*(volatile uint32_t *)0x40011010UL)
#define GPIOC_BRR   (*(volatile uint32_t *)0x40011014UL)
#define LED_ON()    (GPIOC_BRR  = (1U << 13))
#define LED_OFF()   (GPIOC_BSRR = (1U << 13))

static void led_init(void)
{
    RCC_APB2ENR |= (1U << 4);               /* GPIOC 时钟 */
    GPIOC_CRH = (GPIOC_CRH & ~(0xFU << 20)) | (0x2U << 20); /* PC13 推挽输出 */
    LED_OFF();
}


void float_to_str(float val, char *buf, int decimals) {
    int int_part = (int)val;
    float frac = val - int_part;
    if (frac < 0) frac = -frac;
    int scale = 1;
    for (int i = 0; i < decimals; i++) scale *= 10;
    int frac_part = (int)(frac * scale + 0.5f);
    my_snprintf(buf, 32, "%d.%0*d", int_part, decimals, frac_part);
}
void SystemInit(void) {}
void uint16_to_str(uint16_t num, char* buf) {
    char* ptr = buf;
    
    if (num == 0) {
        *ptr++ = '0';
    } else {
        char tmp[6];
        int i = 0;
        while (num > 0) {
            tmp[i++] = '0' + (num % 10);
            num /= 10;
        }
        while (i-- > 0) {
            *ptr++ = tmp[i];
        }
    }
    *ptr = '\0';
}
int main(void)
{
    led_init();

    ssd1306_init();
    ssd1306_clear();
    ssd1306_set_cursor(0, 0);
    ssd1306_puts("Hello, jacob!");
    data_init();
    i2c_gpio_init();
    if (oled_error) {
        /* OLED 没有应答（NACK）：LED 快闪，提示接线或地址有问题 */
        while (1) {
            LED_ON();  delay_ms(100);
            LED_OFF(); delay_ms(100);
        }
    }
    

    uint8_t d[5];
    char buf[20];

    bh1750_cmd(0x46);
    bh1750_cmd(0X01);
    bh1750_cmd(0X07);

    delay_ms(180);
    while (1) {
        int st = dht11_read(d);

        ssd1306_set_cursor(0, 26);
        if (st == 0) {
            __itoa(d[0], buf, 10); ssd1306_puts(buf);
            ssd1306_puts("%RH            ");
        } else if (st == 1) {
            //ssd1306_puts("DHT11 no resp  ");
        } else {
            //ssd1306_puts("DHT11 cksum err");
        }

        ssd1306_set_cursor(0, 4);
        if (st == 0) {
            __itoa(d[2], buf, 10); ssd1306_puts(buf);
            ssd1306_puts("C");
        } else {
            //ssd1306_puts("                ");
        }
        ssd1306_set_cursor(0, 4);

        bh1750_cmd(0x47);
        
        uint16_t lux = 0;
        bh1750_read(&lux);

        
        //ssd1306_puts("lux");
        ssd1306_set_cursor(1, 5);
        //float_to_str(((float)lux)/1.2, buf, 10); ssd1306_puts(buf);
        if(lux)
        {

        }
        
        uint16_to_str(lux, buf);
        ssd1306_puts(buf);

        
        delay_ms(200);   /* DHT11 两次读取需间隔 >=1s */
    }

    //gy_302_cmd(tx_data,1);
    //gy_302_test();
}
