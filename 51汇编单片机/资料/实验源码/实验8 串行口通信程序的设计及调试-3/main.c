#include <reg52.h>

void main()
{
    TMOD = 0x20;
    TH1 = 0xFD;
    TL1 = 0xFD;
    SCON = 0x50;
    PCON = 0x00;
    TR1 = 1;

    while(1)
    {
        if(RI == 1)
        {
            RI = 0;
            if(SBUF == 0x55)
            {
                SBUF = 0x41;
                while(TI == 0);
                TI = 0;
            }
        }
    }
}