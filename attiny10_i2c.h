#ifndef ATTINY10_I2C
#define ATTINY10_I2C

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#include <avr/io.h>

void I2C_Init();
void I2C_Start();
void I2C_Stop();
void I2C_Transmit(uint8_t dat);

#ifdef __cplusplus
}
#endif

#endif