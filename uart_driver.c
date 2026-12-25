////////////UART DRIVER.C//////////////////                                                                                                                 
#include<lpc21xx.h>
#include"header.h"
void uart0_init(unsigned int baud)
{
        unsigned int pclk,result;
        int a[]={15,60,30,0,15};
        pclk=a[VPBDIV]*1000000;
        result=pclk/(16*baud);
        PINSEL0|=0x5;
        U0LCR=0x83;
        U0DLL=result&0xff;
        U0DLM=(result>>8)&0xff;
        U0LCR=0x03;
}
void uart0_tx(unsigned char data)
{
        U0THR=data;
        while(((U0LSR>>5)&1)==0);
}
void uart0_tx_string(char *ptr)
{
        while(*ptr!=0)
        {
                uart0_tx(*ptr);
                ptr++;
        }
}
unsigned char uart0_rx(void)
{
        while((U0LSR&1)==0);
        return U0RBR;
}
void uart0_rx_string(char *p)
{
        int i=0;
        for(i=0;p[i-1]!='\r';i++)
        {
                p[i]=uart0_rx();
                uart0_tx(p[i]);
        }
        p[i-1]='\0';
}
