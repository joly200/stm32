#ifndef DATA_H
#define DATA_H

#include <stdint.h>

void     data_init(void);
int      dht11_read(uint8_t out[5]);
uint64_t data_read_byte(void);

#endif /* DATA_H */