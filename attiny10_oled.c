#include "attiny10_oled.h"

#define ADDR 0b01111000 /* OLED address plus write bit */
#define INIT_LEN 26

#define NUMBER_OF_COLUMNS 128

const uint8_t Init[INIT_LEN] = {
  0xAE,             // Display off
  0xA8, 0x1F,       // set multiplex (HEIGHT-1): 0x1F for 128x32, 0x3F for 128x64
  0xD3, 0x00,       // Display offset to 0
  0x40,             // Set display start line to 0
  0x8D, 0x14,       // Charge pump enabled
  0x20, 0x00,       // Memory addressing mode 0x00 Horizontal, 0x01 Vertical
  0xDA, 0x02,       // Set COM Pins hardware configuration to sequential
  0x81, 0x80,       // Set contrast
  0xD9, 0xF1,       // Set pre-charge period
  0xDB, 0x40,       // Set vcom detect  
  0x22, 0x00, 0x03, // Page min to max
  0x21, 0x00, 0x7F, // Column min to max
  0xAF              // Display on
};

void OLED_Init()
{
  /* Display Initialization */
  I2C_Init();
  I2C_Start();
  I2C_Transmit(ADDR);
  I2C_Transmit(0x00);
  for (uint8_t i = 0; i < INIT_LEN; i++)
  {
      I2C_Transmit(Init[i]);
  }
  I2C_Stop();
}

void OLED_Clear()
{
  /* Clear the display */
    I2C_Start();
    I2C_Transmit(ADDR);
    I2C_Transmit(0x40);
    for (uint16_t i = 0; i < NUMBER_OF_COLUMNS; i++)
    {
        I2C_Transmit(0x00);
        I2C_Transmit(0x00);
        I2C_Transmit(0x00);
        I2C_Transmit(0x00);
    }
    I2C_Stop();
}

void OLED_SetCursor(const uint8_t column, const uint8_t row)
{
   /* Set position for the text */
    I2C_Start();
    I2C_Transmit(ADDR);
    I2C_Transmit(0x00);
    I2C_Transmit(0x21);   /* Set column */
    I2C_Transmit(column); /* Start at column 25 */
    I2C_Transmit(0x7F);   /* End at 128 */
    I2C_Transmit(0x22);   /* Set page */
    I2C_Transmit(row);    /* Start at page 1 */
    I2C_Transmit(row);    /* End at page 1 */
    I2C_Stop();
}

void OLED_WriteText(const uint8_t* const input, const uint8_t length)
{
  /* Write the message*/
    I2C_Start();
    I2C_Transmit(ADDR);
    I2C_Transmit(0x40);
    for (uint8_t i = 0; i < length; i++)
    {
        I2C_Transmit(*(input + i));
    }
    I2C_Stop();
}