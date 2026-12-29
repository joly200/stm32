#ifndef I2C_SOFT_H
#define I2C_SOFT_H

#include <stdint.h>

void    i2c_init(void);
void    i2c_start(void);
void    i2c_stop(void);
uint8_t i2c_write_byte(uint8_t byte); /* 0 = ACK, 1 = NACK */

#endif /* I2C_SOFT_H */
