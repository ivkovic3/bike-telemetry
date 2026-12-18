#include <msp430.h>
#include <stdint.h>

void uart_send_string(const char *s){
    while( *s != '\0'){
        while((UCA1IFG & UCTXIFG) == 0){} //asking if buffer is taken, if it is then do nothing
        UCA1TXBUF = *s;
        s++;
    }
}

void main (void)
{
    WDTCTL = WDTPW | WDTHOLD; // setting watchdog timer

    P4SEL |= BIT4 | BIT5; // selected bit for uart transmitter and receiver respectively 
    UCA1CTL1 |= UCSWRST; // disabled uart
    UCA1BR0 = 109; // baud divider low byte: SMCLK 1048576 / 9600 = 109.23 -> 109
    UCA1BR1 = 0; // baud divider high byte: 109 fits in 8 bits, so 0
    UCA1MCTL |= BIT2; // modulation UCBRS = 2 (fractional part of 109.23) 
    UCA1CTL1 |= UCSSEL1; // enable SMCLK for baud rate

    UCA1CTL1 &= ~UCSWRST; // enabled uart
    __delay_cycles(10486); // ~10 ms idle line (MCLK 1048576 Hz / 100) so the PC receiver recovers from the reset glitch before the first byte
    uart_send_string("Hello \r\n");
    
    P1DIR |= BIT0; //out for LED1

    P1DIR &= ~BIT1; // setting pin for button as input

    P1REN |= BIT1; // enable pullup or pulldown resistor
    P1OUT |= BIT1; // setting pullup resistor
    P1IES |= BIT1; // setting falling edge for button

    P1IFG &= ~BIT1; // clearing flag for button

    P1IE |= BIT1; // S2 setting interrupt for button S2

    P4DIR |= BIT7; //LED2 OUT

    TA1CCTL0 |= CCIE; //setting interrupt for timer A1
    TA1CCR0 = 655-1; // upper value for timer A1: around 20ms for debouncing
    TA1CTL = TASSEL__ACLK | MC__STOP; // aclk on: generating in stop mode

    TA0CCTL0 |= CCIE; //setting interrupt for timer A0
    TA0CCR0 = 16384 - 1; //upper value for timer A0: half a second
    TA0CTL = TASSEL__ACLK | MC__UP; // aclk in up mode
   __enable_interrupt();
    while(1){}
        
}    

#pragma vector = TIMER0_A0_VECTOR
__interrupt void timer0_isr(void)
{
    P4OUT ^= BIT7;
    
}

#pragma vector = PORT1_VECTOR
__interrupt void button_isr(void)
{
    P1IFG &= ~BIT1; // clearing flag for button
    P1OUT ^= BIT0; // inverting value of LED diode
    P1IE &= ~BIT1; //  turning off interrupt for button S2
    TA1CTL |= MC__UP;
}

#pragma vector = TIMER1_A0_VECTOR
__interrupt void timer1_isr(void)
{
    //cheking if button is pressed: if it is wait another 20ms
    if((P1IN & BIT1) != 0){
        P1IFG &= ~BIT1; //clearing the flag for button
        P1IE |= BIT1; // turning on interrupt for button S2
        TA1CTL &= ~MC__UP; //timer stop 
    }
    
}

