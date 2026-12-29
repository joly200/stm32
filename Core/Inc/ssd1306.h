#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

void ssd1306_init(void);
void ssd1306_clear(void);
void ssd1306_set_cursor(uint8_t col, uint8_t page);
void ssd1306_putchar(char c);
void ssd1306_puts(const char *s);

extern uint8_t oled_error; /* 0 = OK，非 0 = 有 NACK */

#endif /* SSD1306_H */
