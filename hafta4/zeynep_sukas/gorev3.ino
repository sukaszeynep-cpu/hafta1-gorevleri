#include <avr/interrupt.h>

volatile bool estop = false;

ISR(INT0_vect) {
  estop = true;
}

void setup() {
  Serial.begin(9600);

  DDRB |= (1 << DDB1);

  TCCR1A = 0;
  TCCR1B = 0;

  TCCR1A |= (1 << COM1A1) | (1 << WGM10);
  TCCR1B |= (1 << WGM12) | (1 << CS11);

  OCR1A = 0;

  DDRD &= ~(1 << DDD2);
  PORTD |= (1 << PORTD2);

  EICRA |= (1 << ISC01);
  EICRA &= ~(1 << ISC00);

  EIFR |= (1 << INTF0);
  EIMSK |= (1 << INT0);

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

  for (int i = 0; i <= 255; i++) {
    if (estop) return;
    OCR1A = i;
    delay(10);
  }

  for (int i = 255; i >= 0; i--) {
    if (estop) return;
    OCR1A = i;
    delay(10);
  }
}
