// Simon Says for the littles
// 4 buttons (Adafruit Button Pad A/B/X/Y) + 4 LEDs + optional speaker.
//
// WIRING
//   Buttons: one side of each button -> pin below, other side -> GND
//            (pins use INPUT_PULLUP, so pressed = LOW; no resistors needed)
//   LEDs:    pin -> 220-330 ohm resistor -> LED long leg (+); short leg (-) -> GND
//   Speaker: pin 12 -> PAM8302 A+ (A- to GND) or a piezo buzzer -> GND
//
// QUIET MODE: hold any button while powering on / pressing reset = no sound.

const byte BUTTON_PINS[4] = {2, 3, 4, 5};
const byte LED_PINS[4]    = {8, 9, 10, 11};
const int  TONES[4]       = {196, 262, 330, 392};   // low G, C, E, G (mellower)
const byte SPEAKER_PIN    = 12;
const int  MAX_STEPS      = 50;

byte sequence[MAX_STEPS];
int  level = 0;
bool quiet = false;

void beep(int freq, int ms) {
  if (!quiet) tone(SPEAKER_PIN, freq, ms);
}

void flash(byte i, int ms) {
  digitalWrite(LED_PINS[i], HIGH);
  beep(TONES[i], ms);
  delay(ms);
  digitalWrite(LED_PINS[i], LOW);
  delay(ms / 3);
}

int readButton() {               // waits for a press; returns 0-3, or -1 on timeout
  unsigned long start = millis();
  while (millis() - start < 5000) {
    for (byte i = 0; i < 4; i++) {
      if (digitalRead(BUTTON_PINS[i]) == LOW) {
        digitalWrite(LED_PINS[i], HIGH);
        beep(TONES[i], 200);
        delay(30);                                      // debounce
        while (digitalRead(BUTTON_PINS[i]) == LOW) {}   // wait for release
        digitalWrite(LED_PINS[i], LOW);
        delay(30);
        return i;
      }
    }
  }
  return -1;
}

void allLeds(bool on) {
  for (byte i = 0; i < 4; i++) digitalWrite(LED_PINS[i], on ? HIGH : LOW);
}

void ding() {                    // bright two-note "ding" for a right round
  beep(659, 90); delay(100);
  beep(880, 160); delay(200);
}

void winSpin() {                 // little celebration every 5 levels
  for (byte r = 0; r < 3; r++)
    for (byte i = 0; i < 4; i++) flash(i, 60);
}

void gameOver() {
  for (byte r = 0; r < 3; r++) {
    allLeds(true);  beep(95, 380); delay(420);   // low buzz = wrong
    allLeds(false); delay(150);
  }
  // show the score: blink LED 0 once per level reached
  delay(500);
  for (int i = 0; i < level - 1; i++) {
    digitalWrite(LED_PINS[0], HIGH); delay(200);
    digitalWrite(LED_PINS[0], LOW);  delay(200);
  }
  delay(1000);
}

void setup() {
  for (byte i = 0; i < 4; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    pinMode(LED_PINS[i], OUTPUT);
  }
  for (byte i = 0; i < 4; i++)
    if (digitalRead(BUTTON_PINS[i]) == LOW) quiet = true;
  randomSeed(analogRead(A0));    // floating pin = random noise
}

void loop() {
  // attract mode: wait for any button to start
  level = 0;
  byte idle = 0;
  bool pressed = false;
  while (!pressed) {
    digitalWrite(LED_PINS[idle], HIGH);
    for (byte t = 0; t < 30 && !pressed; t++) {          // 150 ms, but check the buttons every 5 ms
      delay(5);
      for (byte i = 0; i < 4; i++) if (digitalRead(BUTTON_PINS[i]) == LOW) pressed = true;
    }
    digitalWrite(LED_PINS[idle], LOW);
    idle = (idle + 1) % 4;
  }
  while (true) { bool any = false;
    for (byte i = 0; i < 4; i++) if (digitalRead(BUTTON_PINS[i]) == LOW) any = true;
    if (!any) break; }
  randomSeed(micros());
  delay(800);

  while (level < MAX_STEPS) {
    sequence[level++] = random(4);

    int speed = max(150, 450 - level * 15);   // gets faster as you go
    for (int i = 0; i < level; i++) flash(sequence[i], speed);

    for (int i = 0; i < level; i++) {
      if (readButton() != sequence[i]) { gameOver(); return; }
    }
    ding();                       // got the whole round right
    delay(450);
    if (level % 5 == 0) { winSpin(); delay(500); }
  }
  winSpin(); winSpin();          // beat all 50!
}
