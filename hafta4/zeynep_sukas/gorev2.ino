void setup() {
  DDRB |= (1 << DDB1);

  TCCR1A = 0;
  TCCR1B = 0;

  TCCR1A |= (1 << COM1A1) | (1 << WGM10);
  TCCR1B |= (1 << WGM12) | (1 << CS11);

  OCR1A = 0;
}

void loop() {
  for (int i = 0; i <= 255; i++) {
    OCR1A = i;
    delay(10);
  }

  for (int i = 255; i >= 0; i--) {
    OCR1A = i;
    delay(10);
  }
}
