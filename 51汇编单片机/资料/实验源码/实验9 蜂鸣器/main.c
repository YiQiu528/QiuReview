#include <REGX52.H>
#include <intrins.h>
typedef unsigned int u16;
typedef unsigned char u8;

sbit beep=P1^5;

void delay(u16 i)
{
	while(i--);
}

void main()
{
    u16 i;

    while(1)
    {
        for(i=0; i<560; i++)
        {
            beep = ~beep;
            delay(70);
        }

        for(i=0; i<1140; i++)
        {
            beep = ~beep;
            delay(53);
        }	
    }
}