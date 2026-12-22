#include <reg52.h>

void main()
{
    TMOD = 0x20;
    TH1 = 0xF4;
    TL1 = 0xF4;
    SCON = 0x50;
    PCON = 0x80;
    TR1 = 1;

    while(1)
    {
        if(RI == 1)
        {
            RI = 0;

            if(SBUF == 0x41)
                SBUF = 0x43;
            else if(SBUF == 0x42)
                SBUF = 0x44;
            else
                SBUF = 0x45;

            while(TI == 0);
            TI = 0;
        }
    }
}