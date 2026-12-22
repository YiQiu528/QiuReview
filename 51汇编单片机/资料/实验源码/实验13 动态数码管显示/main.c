#include "reg52.h"

typedef unsigned int u16;
typedef unsigned char u8;

sbit LSA = P2^2;
sbit LSB = P2^3;
sbit LSC = P2^4;

u8 code smgduan[37] = {
    // 0~9
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F,

    // A~F
    0x77, 0x7C, 0x39, 0x5E, 0x79, 0x71,

    // G~L
    0x3D, 0x76, 0x06, 0x1E, 0x75, 0x38,

    // M~R
    0x37, 0x54, 0x3F, 0x73, 0x67, 0x50,

    // S~Z
    0x6D, 0x78, 0x3E, 0x1C,
    0x2A, 0x76, 0x6E, 0x5B,

    // 消隐
    0x00
};
u8 code display[8] = {
36, 36, 0, 5, 2, 27, 29, 28};

void delay(u16 i)
{
    while(i--);
}

void DigDisplay()
{
    u8 i;

    for(i = 0; i < 8; i++)
    {
        switch(i)
        {
            case 0:
                LSA=0; LSB=0; LSC=0; break;
            case 1:
                LSA=1; LSB=0; LSC=0; break;
            case 2:
                LSA=0; LSB=1; LSC=0; break;
            case 3:
                LSA=1; LSB=1; LSC=0; break;
            case 4:
                LSA=0; LSB=0; LSC=1; break;
            case 5:
                LSA=1; LSB=0; LSC=1; break;
            case 6:
                LSA=0; LSB=1; LSC=1; break;
            case 7:
                LSA=1; LSB=1; LSC=1; break;
        }

		P0 = smgduan[display[i]];        delay(100);      // 扫描延时
        P0 = 0x00;       // 消隐
    }
}

void main()
{
    while(1)
    {
        DigDisplay();
    }
}