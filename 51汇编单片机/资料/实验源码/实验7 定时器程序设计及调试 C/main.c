#include <reg52.h>

unsigned char count = 0;
unsigned char i = 0;

unsigned char code table[] = {
    0x01, 0x02, 0x04, 0x08,
    0x10, 0x20, 0x40, 0x80
};

void Timer1_Init(void)
{
    TMOD = 0x10;
    TH1 = 0x63;
    TL1 = 0xC0;
    ET1 = 1;
    EA = 1;
    TR1 = 1;
}

void main(void)
{
    P2 = 0xFF;
    Timer1_Init();

    while (1);
}

void Timer1_ISR(void) interrupt 3
{
    TR1 = 0;
    TH1 = 0x63;
    TL1 = 0xC0;
    TR1 = 1;

    count++;

    if (count == 20)
    {
        count = 0;
        P2 = ~table[i];
        i++;

        if (i == 8)
            i = 0;
    }
}