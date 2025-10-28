#include "Main.h"

void init_timer2(void)
{
    /* Selecting the scale as 1:16 */
    T2CKPS0 = ON;
    T2CKPS1 = ON;

    /* Loading the Pre Load register with 250 */
    PR2 = 250;
    
    /* The timer interrupt is enabled */
    TMR2IE = ON;
       
    /* Switching on the Timer2 */
    TMR2ON = ON;
}
