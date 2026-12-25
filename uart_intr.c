/////////////////////UART INTR.C////////////////                                                                                        
#include <LPC21xx.h>

volatile unsigned char temp[13];
volatile unsigned int count = 0;
volatile unsigned int flag = 0;

void UART0_Handler(void) __irq
{
unsigned int num;
unsigned char ch;

num = U0IIR;

if ((num & 0x0E) == 0x04)
{
while (U0LSR & 1)
{
ch = U0RBR;

if (flag == 0 && count < 12)
{
temp[count++] = ch;

if (count == 12)
{
temp[12] = '\0';
flag = 1;
}
}
}
}

VICVectAddr = 0;
}

void config_vic_for_uart0(void)
{
VICIntSelect = 0;
VICVectAddr0 = (unsigned int)UART0_Handler;
VICVectCntl0 = 6 | (1 << 5);
VICIntEnable |= (1 << 6);
}

void en_uart0_interrupt(void)
{
U0IER = 1;
}
