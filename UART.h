#ifndef UART_H
#define	UART_H

#define FOSC                20000000
#define ON                  1
#define OFF                 0
#define BAUD_RATE           9600

void init_uart(unsigned long baud);
unsigned char getchar(void);
void putchar(unsigned char data);
void puts(const char *s);

#endif