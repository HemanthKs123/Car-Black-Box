#include "Main.h"

void init_digital_keypad(void)
{
    KEYPAD_REG = KEYPAD_REG | INPUT_LINES; 
}

unsigned char read_digital_keypad(void)
{
    static unsigned char Short_Key, Long_Key, Once = 1;
    unsigned char Key = KEYPAD_PORT & INPUT_LINES;

    if ( Key != ALL_RELEASED && !Once )
    {
        Once = 1; 
        Long_Key = 0; 
        Short_Key = Key;
    }
    
    else if ( Key == ALL_RELEASED && Once )
    {
        Once = 0;

        if ( Long_Key < 15 )
        return Short_Key;
    }

    if ( Once && Long_Key < 16 )
    Long_Key++;
    

    else if ( Once && Long_Key == 16 && Key == SW4 )
    {
        Long_Key++;
        return SW4_LP;
    }

    else if ( Once && Long_Key == 16 && Key == SW5 )
    {
        Long_Key++;
        return SW5_LP;
    }

    return ALL_RELEASED;
}