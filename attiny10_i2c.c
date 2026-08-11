#include <stdint.h>
#include "attiny10_i2c.h"

#define HIGH true
#define LOW false
#define MSB 0x80
#define BYTE_SIZE 8u
#define ATTINY_MAX_PIN 4u

#define SDA_PIN PB0
#define SCL_PIN PB1

#if SDA_PIN == SCL_PIN
#error "SDA and SCL must be different pins"
#endif

#if SDA_PIN > ATTINY_MAX_PIN
#error "Invalid SDA pin"
#endif

#if SCL_PIN > ATTINY_MAX_PIN
#error "Invalid SCL pin"
#endif

static inline void cpu_delay()
{
    __asm__ __volatile__("nop");
}

static void set_data_pin(bool set)
{
    if(false == set)
    {
        (PORTB &= ~(1 << SDA_PIN));
    }
    else 
    {
        (PORTB |= (1 << SDA_PIN));
    }
}

static void set_clock_pin(bool set)
{
    if(false == set)
    {
        (PORTB &= ~(1 << SCL_PIN));
    }
    else 
    {
        (PORTB |= (1 << SCL_PIN));
    }
}

void I2C_Init()
{
    DDRB |= ((1 << SDA_PIN) | (1 << SCL_PIN)); /* set pins direction to output */
}

/*  i2c start sequence */
void I2C_Start()
{
    set_data_pin(HIGH);
    cpu_delay();
    set_clock_pin(HIGH);
    cpu_delay();
    set_data_pin(LOW);
    cpu_delay();
    set_clock_pin(LOW);
    cpu_delay();
}

/*  i2c stop sequence */
void I2C_Stop()
{
    set_data_pin(LOW);
    cpu_delay();
    set_clock_pin(HIGH);
    cpu_delay();
    set_data_pin(HIGH);
    cpu_delay();
}

/* Transmit 8 bit data to slave */
void I2C_Transmit(uint8_t data)
{
    for(uint8_t i = 0; i < BYTE_SIZE; i++)
    {
        if(data & MSB) /* check if current bit is high or low */
        {
            set_data_pin(HIGH);
        }
        else 
        {
            set_data_pin(LOW);
        }
        data = data << 1; /* shift to process next bit */
        cpu_delay();
        set_clock_pin(HIGH);
        cpu_delay();
        set_clock_pin(LOW);
        cpu_delay();
    }

    set_data_pin(HIGH);
    set_clock_pin(HIGH);
    cpu_delay();
    /* here we would check ACK */
    set_clock_pin(LOW);
}