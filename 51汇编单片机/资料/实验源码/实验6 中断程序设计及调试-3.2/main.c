
#include <REG52.H>

sbit LED = P2^3;   

void main(void)
{
    LED = 1;       

    IT1 = 1;       
    EX1 = 1;     
    EA = 1;        

    while(1)
    {
      
    }
}


void INT1_ISR(void) interrupt 2
{
    LED = !LED;  
}
