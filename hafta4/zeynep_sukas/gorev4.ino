#include <avr/interrupt.h>

volatile bool estop = false;

ISR(INT0_vect) {
  estop = true;
}

void setup() {
  Serial.begin(9600);

  // D9 PWM output
  DDRB |= (1 << DDB1);

  TCCR1A = 0;
  TCCR1B = 0;

  TCCR1A |= (1 << COM1A1) | (1 << WGM10);
  TCCR1B |= (1 << WGM12) | (1 << CS11);

  // D2 input with internal pull-up
  DDRD &= ~(1 << DDD2);
  PORTD |= (1 << PORTD2);

  // INT0 falling edge
  EICRA |= (1 << ISC01);
  EICRA &= ~(1 << ISC00);

  EIFR |= (1 << INTF0);
  EIMSK |= (1 << INT0);

  // ADC: AVCC reference, channel A0
  ADMUX = (1 << REFS0);

  // Enable ADC, prescaler 128
  ADCSRA = (1 << ADEN) |
           (1 << ADPS2) |
           (1 << ADPS1) |
           (1 << ADPS0);

  sei();
}

void loop() {
  if (estop) {
    OCR1A = 0;
    TCCR1A &= ~((1 << COM1A1) | (1 << COM1A0));
    PORTB &= ~(1 << PORTB1);
    Serial.println("E-STOP");
    while (1);
  }

  // Start ADC conversion
  ADCSRA |= (1 << ADSC);

  // Wait for conversion
  while (ADCSRA & (1 << ADSC)) {
    if (estop) return;
  }

  // Read ADC value
  int adcValue = ADC;

  // Convert 0-1023 to 0-255
  OCR1A = adcValue / 4;

  Serial.print("ADC: ");
  Serial.println(adcValue);

  delay(50);
}
