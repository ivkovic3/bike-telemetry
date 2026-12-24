#include <msp430.h>
#include <stdint.h>

volatile uint8_t flag_button_tx = 0; //global flag tx
volatile uint8_t flag_new_byte_rx = 0;  // set in RX ISR when a new byte arrives, cleared in main
volatile char received_byte; // last byte received over UART, written in RX ISR, read in main

void uart_send_string(const char *s){
    while( *s != '\0'){
        while((UCA1IFG & UCTXIFG) == 0){} //asking if buffer is taken, if it is then do nothing
        UCA1TXBUF = *s;
        s++;
    }
}

void main (void)
{
    WDTCTL = WDTPW | WDTHOLD; // stop watchdog 

    P4SEL |= BIT4 | BIT5; // selected bit for uart transmitter and receiver respectively 
    UCA1CTL1 |= UCSWRST; // hold USCI_A1 in reset during configuration
    UCA1BR0 = 109; // baud divider low byte: SMCLK 1048576 / 9600 = 109.23 -> 109
    UCA1BR1 = 0; // baud divider high byte: 109 fits in 8 bits, so 0
    UCA1MCTL |= BIT2; // modulation UCBRS = 2 (fractional part of 109.23) 
    UCA1CTL1 |= UCSSEL1; // clock source: SMCLK

    UCA1CTL1 &= ~UCSWRST; // enabled uart
    __delay_cycles(10486); // ~10 ms idle line (MCLK 1048576 Hz / 100) so the PC receiver recovers from the reset glitch before the first byte

    UCA1IE |= UCRXIE; // enable RX interrupt (after releasing UCSWRST, because reset clears it)
    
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
    while(1){
        if(flag_button_tx == 1){ //asking if flag is up
            flag_button_tx = 0; //clear before sending, so a press during sending isnt lost
            uart_send_string("Hello\r\n");
        }
        if(flag_new_byte_rx == 1){ //new byte received?
            flag_new_byte_rx = 0; // clear before sending
            while((UCA1IFG & UCTXIFG) == 0){} //wait until TX buffer os free
            UCA1TXBUF = received_byte; // echo the byte back to the PC

        }
    }
        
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
    flag_button_tx = 1; // tell main to send Hello
}

#pragma vector = TIMER1_A0_VECTOR
__interrupt void timer1_isr(void)
{
    //button released: re-arm button interrupt and stop timer; still pressed: check again in 20 ms
    if((P1IN & BIT1) != 0){
        P1IFG &= ~BIT1; //clearing the flag for button
        P1IE |= BIT1; // turning on interrupt for button S2
        TA1CTL &= ~MC__UP; //timer stop 
    }
    
}

#pragma vector = USCI_A1_VECTOR
__interrupt void uart_rx_isr(void)
{
    received_byte = UCA1RXBUF; // reading RXBUF also clears UCRXUFG
    flag_new_byte_rx = 1; // tell main a new byte is waiting
    



}
