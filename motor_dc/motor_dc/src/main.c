#define F_CPU 8000000UL               
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdio.h>

static void uart_init(void)
{
    UBRRH = 0;
    UBRRL = 51; //9600
    UCSRB = _BV(TXEN);        //to send data                  
    UCSRC = _BV(URSEL) | _BV(UCSZ1) | _BV(UCSZ0);  // Set 8 data bits for USART communication
}
static void uart_putc(char c)
{
    while (!(UCSRA & _BV(UDRE))); //UDRE =1 =>send new data
    UDR = c;
}
static void uart_puts(const char *s)
{
    while (*s) uart_putc(*s++);
}

volatile uint16_t adc_val = 0;

ISR(ADC_vect)                   
{
    adc_val = ADCW;              
}

int main(void)
{
    char msg[24];

    DDRB |= _BV(PB0) | _BV(PB1) | _BV(PB3);  // Set PB3 (OC0) as output for PWM signal
    DDRD |= _BV(PD1);   //rx               

    
    PORTB |=  _BV(PB0);  //in0 =1 in1 =0
    PORTB &= ~_BV(PB1);  

    TCCR0 = _BV(WGM00) | _BV(WGM01)   //fast pwm
          | _BV(COM01)          //Clear on Compare      
          | _BV(CS01);  //prescaler = 8              
    OCR0  = 0;                       

    ADMUX  = _BV(REFS0);   //avcc   adc0                  
    ADCSRA = _BV(ADEN)  | _BV(ADIE) | _BV(ADATE)  
           | _BV(ADSC)  | _BV(ADPS2) | _BV(ADPS1);// Enable ADC, start first conversion, enable auto trigger & interrupt, set prescaler to 64

    SFIOR &= ~(_BV(ADTS2)|_BV(ADTS1)|_BV(ADTS0)); //free running

    uart_init();
    sei();

    while (1)
    {
        uint16_t val = adc_val;          
        uint8_t  duty = val >> 2;       

        OCR0 = duty;                     

        uint8_t pct = (uint32_t)val * 100 / 1023; 
        sprintf(msg, "Speed=%3u%%\r\n", pct);
        uart_puts(msg);

        _delay_ms(100);                  
    }
}
