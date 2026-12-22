
#include <REG52.H>

sbit LED = P2^0;   
void main(void)
{
    LED = 1;       

    IT0 = 1;        
    EX0 = 1;        
    EA = 1;         

    while(1)
    {
       
    }
}


void INT0_ISR(void) interrupt 0
{
    LED = !LED;    
}
