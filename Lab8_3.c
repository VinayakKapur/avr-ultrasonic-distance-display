#include "avr/io.h"
#include "util/delay.h"
#define PERSISTENCE 5
#define TRIG PC5    
#define ECHO PC4    
#define RANGE_PER_CLOCK 1.098
void send_display(unsigned int);
void timer0_init(void);

int main(void) 
{
   unsigned char rising_edge_clocks, falling_edge_clocks, 
                                        echo_width_clocks;
    float target_range;
    DDRC = 1<<TRIG;         // TRIG is output pin;
    PORTC &= ~(1<<TRIG);    // Set the TRIG pin low
    timer0_init();          // Initialize timer0

    while(1){
        TCNT0 = 0;          // Load counter with 0
        PORTC |= 1<<TRIG;   // These three lines of code
        _delay_us(10);      // Put a 10 usec pulse on the
        PORTC &= ~(1<<TRIG);// TRIG pin.

        // Wait till the ECHO pulse goes high
        while ((PINC & (1<<ECHO)) ==0);
        rising_edge_clocks = TCNT0; // Note the time
        // Now wait till the ECHO pulse goes low
        while (!(PINC & (1<<ECHO))==0);
        falling_edge_clocks = TCNT0;
        
        if (falling_edge_clocks > rising_edge_clocks){
            // Compute target range and send it to the serial monitor
            echo_width_clocks = falling_edge_clocks - rising_edge_clocks;
            target_range = echo_width_clocks * RANGE_PER_CLOCK;
        } 
        for (int i = 0; i < 15; i++) {
                send_display((unsigned int)target_range);
                _delay_ms(1);
            }
    }
}

void send_display(unsigned int i){
    unsigned char ledDigits[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D,
    0x07, 0x7F, 0x67};
    unsigned char DIG1, DIG2, DIG3, DIG4;
    DDRD = 0xFF;
    DDRB = 0xFF;
    PORTB = 0XFF;

        DIG4 = i%10;
        PORTD = ledDigits[DIG4];
        PORTB = ~ (1<<1);
        _delay_ms(PERSISTENCE);

        DIG3= (i/10)%10;
        PORTD = ledDigits[DIG3];
        PORTB = ~ (1<<2) ;
        _delay_ms(PERSISTENCE) ;

        DIG2 = (i/100)%10;
        PORTD = ledDigits[DIG2];
        PORTB = ~ (1<<3) ;
        _delay_ms(PERSISTENCE) ;

        DIG1 = (i/1000);
        PORTD = ledDigits[DIG1];
        PORTB = ~ (1<<4) ;
        _delay_ms(PERSISTENCE) ;
    }

void timer0_init(){
    TCCR0A = 0;         // Timer 1 Normal mode (count up)
    TCCR0B = 5;         // Divide clock by 1024
    TCNT0=0;            // Start the timer at 0

    }