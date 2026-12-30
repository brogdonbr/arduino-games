// THE EXPLOSION BUTTON
// Wave a hand over the motion sensor -> the big arcade button lights up and pulses ("ARMED!")
// Press the glowing button within 10 seconds -> KABOOM (explosion sound + strobe), then it resets.
//
// Wiring (Arduino Uno/Nano):
//   PIR sensor:    VCC -> 5V,  OUT -> D2,  GND -> GND
//   Arcade button: switch wires -> D3 and GND ;  light wires: (+) -> 220 ohm resistor -> D5,  (-) -> GND
//   PAM8302 amp:   Vin -> 5V, GND -> GND, A- -> GND, A+ -> 10k resistor -> D8 ; speaker on the amp's + and - screws
const int PIR = 2, BUTTON = 3, BUTTON_LIGHT = 5, SPEAKER = 8;
const unsigned long ARMED_TIME = 10000;   // milliseconds to press the button  <- change me!

void setup() {
  pinMode(PIR, INPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(BUTTON_LIGHT, OUTPUT);
  pinMode(SPEAKER, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  randomSeed(analogRead(A5));
}

// Static crackle that slowly gets lower and sparser = a rumbling explosion.
// (The Arduino can only switch the speaker on/off, so we fake "fading" by leaving longer gaps.)
void explosion() {
  noTone(SPEAKER);
  unsigned long start = millis();
  while (millis() - start < 1800) {                 // 1.8 second boom  <- change me!
    unsigned long t = millis() - start;
    int gap = 40 + t / 3;                            // starts as loud hiss, gets lower and rumblier
    digitalWrite(SPEAKER, random(2));
    delayMicroseconds(random(gap, gap * 3));
    if (random(0, 400) == 0) digitalWrite(BUTTON_LIGHT, !digitalRead(BUTTON_LIGHT));   // strobe flicker
  }
  digitalWrite(SPEAKER, LOW);
}

void armedSound() { tone(SPEAKER, 880, 80); delay(100); tone(SPEAKER, 1320, 120); }

void loop() {
  digitalWrite(BUTTON_LIGHT, LOW);
  if (digitalRead(PIR) == HIGH) {                    // hand detected -> ARMED
    armedSound();
    unsigned long armedAt = millis();
    while (millis() - armedAt < ARMED_TIME) {
      int glow = (millis() / 4) % 512;               // pulse the button light up and down
      analogWrite(BUTTON_LIGHT, glow < 256 ? glow : 511 - glow);
      if (digitalRead(BUTTON) == LOW) {              // PRESSED!
        digitalWrite(LED_BUILTIN, HIGH);
        for (int i = 0; i < 6; i++) { digitalWrite(BUTTON_LIGHT, i % 2); delay(60); }   // flash flash flash
        explosion();
        digitalWrite(LED_BUILTIN, LOW);
        delay(2000);                                 // cool-down before it can arm again
        return;
      }
    }
    tone(SPEAKER, 300, 300);                         // too slow: sad "fizzle"
    delay(3000);
  }
}
