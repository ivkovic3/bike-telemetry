#include <msp430.h>
#include <stdint.h>


void main (void)
{
    WDTCTL = WDTPW | WDTHOLD; //podesavanje watchdog timera
    P4DIR |= BIT7; //postavljanje diode na out
    TA0CCTL0 |= CCIE; //ukljucivanje interrupta 
    TA0CCR0 = 16384 - 1; //podesavanje vrednosti dokle ce tajmer da broji
    TA0CTL = TASSEL__ACLK | MC__UP; //podesavanje tajmera da bude aclk u up modu
   __enable_interrupt();
    while(1){}
        
}    

#pragma vector = TIMER0_A0_VECTOR
__interrupt void tajmer_isr(void)
{
    P4OUT ^= BIT7;
}
