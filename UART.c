#include <xc.h>
#include "UART.h"

// init_uart Function Defintion
void init_uart(unsigned long baud)
{
    SPEN = TXEN = CREN = BRGH = ON;
    
    /* Baud Rate Setting Register */
    SPBRG = (unsigned char) ((FOSC / (16 * baud)) - 1);
}

// getchar Function Definition
/*unsigned char getchar(void)
{
    // Wait for the byte to be received
    while (RCIF != 1)
    continue;
    
    // Clear the interrupt flag
    RCIF = 0;
    
    // Return the data to the caller
    return RCREG;
}*/

// putchar Function Definition
void putchar(unsigned char data)
{
    /* Transmit the data to the Serial Port */
    TXREG = data;
    
    /* Wait till the transmission is complete */
    
    while (TXIF != 1)
    continue;
    
    /* Clear the interrupt flag */
    TXIF = OFF;
}

// puts Function Definition
void puts(const char *s)
{
    while (*s)
    putchar(*s++);
}