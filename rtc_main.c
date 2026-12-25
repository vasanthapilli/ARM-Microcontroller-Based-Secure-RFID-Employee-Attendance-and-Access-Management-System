////////////////RTC MAIN.C////////////////                                                     
#include <LPC21xx.h>
#define LED_PIN (1 << 17)
extern volatile int count,flag;
extern volatile unsigned char temp[12];
int main()
{


unsigned char h, m, s;
unsigned char date, month, year, day;

int j;
int authorized;
                                                                                                                          char authorized_id[] = "4900C8E53F5B";

/* Configure onboard LED */
IODIR0 |= LED_PIN;

/* Initially LED OFF - assuming active-low */
IOSET0 = LED_PIN;

/* Initialize UART0 and I2C */
uart0_init(9600);

uart0_tx_string("MCU UART TEST\r\n");

config_vic_for_uart0();
en_uart0_interrupt();

i2c_init();

uart0_tx_string("\r\nRTC TEST STARTED\r\n");

/* Set initial time and date */
i2c_write(0xD0, 0x02, 0x15);
i2c_write(0xD0, 0x01, 0x20);
i2c_write(0xD0, 0x00, 0x00);

i2c_write(0xD0, 0x04, 0x18);
i2c_write(0xD0, 0x05, 0x12);
i2c_write(0xD0, 0x06, 0x26);
i2c_write(0xD0, 0x03, 0x05);

uart0_tx_string("RTC INITIALIZED\r\n");

while(1)
{
/* Check RFID reception */
if(flag == 1)
{
authorized = 1;

uart0_tx_string("\r\nRFID ID: ");

for(j = 0; j < 12; j++)
{
uart0_tx(temp[j]);

if(temp[j] != authorized_id[j])
{
authorized = 0;
}
}

uart0_tx_string("\r\n");

if(authorized == 1)
{
uart0_tx_string("AUTHORISED CARD\r\n");
}
else
{
uart0_tx_string("UNAUTHORISED CARD\r\n");

/* Blink LED three times */
for(j = 0; j < 3; j++)
{
IOCLR0 = LED_PIN;
delay_ms(300);

IOSET0 = LED_PIN;
delay_ms(300);
}
}

/* Reset RFID reception variables */
count = 0;
flag = 0;
}

/* Read RTC registers */
h = i2c_read(0xD1, 0x02,0x13);
m = i2c_read(0xD1, 0x01,0x50);
s = i2c_read(0xD1, 0x00,0x00);

date = i2c_read(0xD1, 0x04,0x18);
month = i2c_read(0xD1, 0x05,0x12);
year = i2c_read(0xD1, 0x06,0x26);
day = i2c_read(0xD1, 0x03,0x01);

s &= 0x7F;

/* Print time */
uart0_tx_string("\r\nTime : ");

uart0_tx((h/16) + '0');
uart0_tx((h%16) + '0');
uart0_tx(':');

uart0_tx((m/16) + '0');
uart0_tx((m%16) + '0');
uart0_tx(':');

uart0_tx((s/16) + '0');
uart0_tx((s%16) + '0');

/* Print date */
uart0_tx_string("\r\nDate : ");

uart0_tx((date/16) + '0');
uart0_tx((date%16) + '0');
uart0_tx('/');

uart0_tx((month/16) + '0');
uart0_tx((month%16) + '0');
uart0_tx('/');

uart0_tx_string("20");

uart0_tx((year/16) + '0');
uart0_tx((year%16) + '0');

/* Print weekday */
uart0_tx_string("\r\nDay : ");

if(day == 1)
uart0_tx_string("SUN");
else if(day == 2)
uart0_tx_string("MON");
else if(day == 3)
uart0_tx_string("TUE");
else if(day == 4)
uart0_tx_string("WED");
else if(day == 5)
uart0_tx_string("THU");
else if(day == 6)
uart0_tx_string("FRI");
else if(day == 7)
uart0_tx_string("SAT");

uart0_tx_string("\r\n-------------------------");

delay_ms(1000);
}
}
