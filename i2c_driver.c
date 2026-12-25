////////////I2C DRIVER.C///////////                                                                     
#include <LPC21xx.H>
#include "header.h"

void i2c_init(void)
{
    PINSEL0 &= ~0xF0;
    PINSEL0 |= 0x50;

    I2CONSET = (1 << 6);

    I2SCLH = 75;
    I2SCLL = 75;
}

#define SI ((I2CONSET >> 3) & 1)

void i2c_write(u8 sa, u8 mr, u8 data)
{
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    while(SI == 0);

    I2CONCLR = (1 << 5);

    I2DAT = sa & 0xFE;
    I2CONCLR = (1 << 3);

    while(SI == 0);

    if(I2STAT != 0x18)
        goto exit;

    I2DAT = mr;
    I2CONCLR = (1 << 3);

    while(SI == 0);

    if(I2STAT != 0x28)
        goto exit;

    I2DAT = data;
    I2CONCLR = (1 << 3);

    while(SI == 0);

exit:
    I2CONSET = (1 << 4);
    I2CONCLR = (1 << 3);
}

u8 i2c_read(u8 sa, u8 mr)
{
    u8 temp = 0;

    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    while(SI == 0);

    I2CONCLR = (1 << 5);

    I2DAT = sa & 0xFE;
    I2CONCLR = (1 << 3);

    while(SI == 0);

    if(I2STAT != 0x18)
        goto exit;

    I2DAT = mr;
    I2CONCLR = (1 << 3);

    while(SI == 0);

    if(I2STAT != 0x28)
        goto exit;

    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    while(SI == 0);

    I2CONCLR = (1 << 5);

    I2DAT = sa | 0x01;
    I2CONCLR = (1 << 3);

    while(SI == 0);

    if(I2STAT != 0x40)
        goto exit;

    I2CONCLR = (1 << 3);
    I2CONCLR = (1 << 2);

    while(SI == 0);

    if(I2STAT == 0x58)
        temp = I2DAT;

exit:
    I2CONSET = (1 << 4);
    I2CONCLR = (1 << 3);

    return temp;
}
