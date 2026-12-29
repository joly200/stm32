#ifndef __GY_302_H
#define __GY_302_H

#include "delay.h"
#include <stdint.h>

int32_t gy_302_write_byte(uint8_t* byte,uint32_t len);
int32_t gy_302_init(void);
int16_t gy_302_cmd(uint8_t* cmd,int16_t len);
int gy_302_test(void);
int16_t gy_302_cmd1(uint8_t* cmd,int16_t len);
int16_t gy_302_read_byte1(uint8_t* byte,uint32_t len);










void i2c_gpio_init(void);
int wait_sr1(uint32_t flag);
int i2c1_start(uint8_t addr);
int bh1750_cmd(uint8_t cmd);
int bh1750_read(uint16_t *raw);
#endif /* __GY_302_H */