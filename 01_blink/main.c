#include <msp430.h>
#include <stdint.h>


void main (void)
{
    WDTCTL = WDTPW | WDTHOLD;
    P4DIR |= BIT7;
    while(1){
        P4OUT ^= BIT7;
        for(volatile uint16_t i = 0; i < 30000; i++){


        }


    }
        
}    
