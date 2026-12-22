#include "reg51.h"
#include <intrins.h>

typedef unsigned int u16;
typedef unsigned char u8;

sbit SRCLK = P3^6;
sbit RCLK = P3^5;
sbit SER = P3^4;

u8 code ledduan[4][8] =
{
    {0x00,0x00,0x22,0x41,0x49,0x49,0x36,0x00}, //3
    {0x00,0x00,0x3e,0x41,0x41,0x41,0x3e,0x00}, //0
    {0x00,0x00,0x22,0x41,0x49,0x49,0x36,0x00}, //3
    {0x00,0x00,0x36,0x49,0x49,0x49,0x36,0x00}  //8
};

u8 code ledwei[8] =
{
    0x7f,0xbf,0xdf,0xef,
    0xf7,0xfb,0xfd,0xfe
};

void delay(u16 i)
{
    while(i--);
}

void Hc595SendByte(u8 dat)
{
    u8 a;

    SRCLK = 0;
    RCLK = 0;

    for(a=0;a<8;a++)
    {
        SER = dat>>7;
        dat <<= 1;

        SRCLK = 1;
        _nop_();
        _nop_();
        SRCLK = 0;
    }

    RCLK = 1;
    _nop_();
    _nop_();
    RCLK = 0;
}

void main()
{
    u8 i,j,k;

    P0 = 0xff;
    Hc595SendByte(0x00);

    while(1)
    {
        for(k=0;k<4;k++)
        {
            for(j=0;j<100;j++)
            {
                for(i=0;i<8;i++)
                {
                    P0 = ledwei[i];
                    Hc595SendByte(ledduan[k][i]);
                    delay(100);
                    Hc595SendByte(0x00);
                }
            }
        }
    }
}