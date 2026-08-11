#include "attiny10_oled.h"
#include <util/delay.h>

const uint8_t ATTINY4[] = {
    CHAR_A,
    CHAR_T,
    CHAR_T,
    CHAR_I,
    CHAR_N,
    CHAR_Y,
    CHAR_4,
};

const uint8_t IS[] = {
     CHAR_I,
     CHAR_S,
};

const uint8_t PAIN[] = {
    CHAR_P,
    CHAR_A,
    CHAR_I,
    CHAR_N,
};

const uint8_t IN[] = {
     CHAR_I,
     CHAR_N,
};

const uint8_t THE[] = {
     CHAR_T,
     CHAR_H,
     CHAR_E,
};

const uint8_t ASS[] = {
     CHAR_A,
     CHAR_S,
     CHAR_S,
};

int main(void)
{
    CCP = 0xD8;      /* unlock registers */
    CLKPSR = 0x00;   /* prescaler = 1 = CPU freq. 8 MHz */

    OLED_Init();
    OLED_Clear();

    while(1)
    {
        OLED_Clear();
        OLED_SetCursor(46, 3);
        OLED_WriteText(ATTINY4, ARRAY_SIZE(ATTINY4));    
        _delay_ms(400);

        OLED_Clear();
        OLED_SetCursor(46, 3);
        OLED_WriteText(IS, ARRAY_SIZE(IS));
        _delay_ms(400);

        OLED_Clear();
        OLED_SetCursor(46, 3);
        OLED_WriteText(PAIN, ARRAY_SIZE(PAIN));
        _delay_ms(400);

        OLED_Clear();
        OLED_SetCursor(46, 3);
        OLED_WriteText(IN, ARRAY_SIZE(IN));
        _delay_ms(400);

        OLED_Clear();
        OLED_SetCursor(46, 3);
        OLED_WriteText(THE, ARRAY_SIZE(THE));
        _delay_ms(400);

        OLED_Clear();
        OLED_SetCursor(46, 3);
        OLED_WriteText(ASS, ARRAY_SIZE(ASS));
        _delay_ms(400);
    }

}