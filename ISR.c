#include "Main.h"

extern unsigned char Idle_Time;
extern unsigned int Block_Time;

// ISR Function
void __interrupt() isr(void)
{
    static unsigned int Count = 0;
    
    // Validating for Timer 2 Interrupt Flag
    if ( TMR2IF )
    {
        // Resetting Count to 0 When Count Reaches ONE_SECOND
        if ( ++Count == ONE_SECOND )
        {
            Count = 0;
            
            // Decrementing Block_Time Untill Idle_Time Reaches 0
            if ( Block_Time )
            Block_Time--;
            
            // Decrementing Idle_Time Untill Idle_Time Reaches 0
            else if ( Idle_Time )
            Idle_Time--;
        }
        
        TMR2IF = OFF;
    }
}
