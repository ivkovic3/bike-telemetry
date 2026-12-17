#include <msp430.h>
#include <stdint.h>


void main (void)
{
    WDTCTL = WDTPW | WDTHOLD; //podesavanje watchdog timera
    P1DIR |= BIT0; //out za LED1
    P1DIR &= ~BIT1; //postavljanje pina za taster na ulazni
    P1REN |= BIT1; // omogucavanje pull up ili pull down otpornika
    P1OUT |= BIT1; // postavljanje pull up otpornika
    P1IES |= BIT1; // postavljanje opadajuce ivice za taster
    P1IFG &= ~BIT1; // brisanje flaga
    P1IE |= BIT1; // ukljucivanje interrupta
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

#pragma vector = PORT1_VECTOR
__interrupt void taster_isr(void)
{
    P1IFG &= ~BIT1; // brisem flag
    P1OUT ^= BIT0; //obrcem vrednost led diode
}