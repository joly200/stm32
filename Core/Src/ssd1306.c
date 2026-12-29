#include "ssd1306.h"
#include "i2c_soft.h"

#define OLED_ADDR 0x78 /* 7 位地址 0x3C 左移 1 位 */

static uint8_t cur_col  = 0;
static uint8_t cur_page = 0;

uint8_t oled_error = 0; /* 任意一次 NACK 置 1 */

static void send_cmd(uint8_t cmd)
{
    i2c_start();
    oled_error |= i2c_write_byte(OLED_ADDR);
    oled_error |= i2c_write_byte(0x00); /* 控制字节：命令 */
    oled_error |= i2c_write_byte(cmd);
    i2c_stop();
}

static void send_data(uint8_t data)
{
    i2c_start();
    oled_error |= i2c_write_byte(OLED_ADDR);
    oled_error |= i2c_write_byte(0x40); /* 控制字节：数据 */
    oled_error |= i2c_write_byte(data);
    i2c_stop();
}

void ssd1306_init(void)
{
    i2c_init();

    send_cmd(0xAE); /* 关显示 */
    send_cmd(0x20); /* 设置内存寻址模式 */
    send_cmd(0x02); /* 页寻址模式 */
    send_cmd(0xB0); /* 页起始地址 = 0 */
    send_cmd(0xC8); /* COM 输出扫描方向：反向 */
    send_cmd(0x00); /* 列起始地址低 4 位 = 0 */
    send_cmd(0x10); /* 列起始地址高 4 位 = 0 */
    send_cmd(0x40); /* 显示起始行 = 0 */
    send_cmd(0x81); /* 设置对比度 */
    send_cmd(0x7F);
    send_cmd(0xA1); /* 段重映射：列 127 映射到 SEG0 */
    send_cmd(0xA6); /* 正常显示（非反色） */
    send_cmd(0xA8); /* 多路复用比 1/64 */
    send_cmd(0x3F);
    send_cmd(0xA4); /* 关闭全亮点亮测试 */
    send_cmd(0xD3); /* 显示偏移 = 0 */
    send_cmd(0x00);
    send_cmd(0xD5); /* 设置时钟分频/振荡频率 */
    send_cmd(0x80);
    send_cmd(0xD9); /* 预充电周期 */
    send_cmd(0x22);
    send_cmd(0xDA); /* COM 引脚硬件配置 */
    send_cmd(0x12);
    send_cmd(0xDB); /* VCOMH 电压 */
    send_cmd(0x30);
    send_cmd(0x8D); /* 电荷泵 */
    send_cmd(0x14); /* 开启 */
    send_cmd(0xAF); /* 开显示 */
}

void ssd1306_clear(void)
{
    for (uint8_t page = 0; page < 8; page++) {
        ssd1306_set_cursor(0, page);
        for (uint8_t col = 0; col < 128; col++)
            send_data(0x00);
    }
    ssd1306_set_cursor(0, 0);
}

void ssd1306_set_cursor(uint8_t col, uint8_t page)
{
    cur_col  = col;
    cur_page = page;

    send_cmd(0xB0 | page);               /* 页地址 */
    send_cmd(0x00 | (col & 0x0F));        /* 列地址低 4 位 */
    send_cmd(0x10 | ((col >> 4) & 0x0F)); /* 列地址高 4 位 */
}

void ssd1306_putchar(char c)
{
    extern const uint8_t font5x8[95][5];

    if (c < 32 || c > 126)
        c = '?';
    if (cur_col > 128 - 6)
        return;
    
    const uint8_t *glyph = font5x8[c - 32];

    for (uint8_t i = 0; i < 5; i++)
        send_data(glyph[i]);
    send_data(0x00); /* 字符间距 */

    cur_col += 6;
}

void ssd1306_puts(const char *s)
{
    while (*s)
        ssd1306_putchar(*s++);
}
