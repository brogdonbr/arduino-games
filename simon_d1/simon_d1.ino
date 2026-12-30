// Simon for the Wemos D1 mini (ESP8266) + D1 mini battery shield + LiPo.
// Same game as the Nano version. Differences:
//  * pins (see below), 3.3 V logic
//  * Wi-Fi switched OFF to save battery
//  * after 2 minutes of nobody playing it goes to sleep (lights off, almost no power);
//    press the RESET button (on the D1 mini, or a "wake" button from RST to GND) to wake it
//  * quiet mode: hold GREEN or RED while it starts (not YELLOW/BLUE: those pins must be free at startup)
//
// WIRING (D1 mini pin -> part):
//   Buttons (diagonal corner to GND): GREEN D1   RED D2   YELLOW D3   BLUE D4
//   LEDs (pin -> resistor -> long leg; short leg -> GND): GREEN D5  RED D6  YELLOW D7  BLUE D8
//   Speaker: D0 -> 220 ohm -> speaker -> GND
//   GND: the "G" pin
#include <ESP8266WiFi.h>
const byte BUTTON_PINS[4] = {D1, D2, D3, D4};
const byte LED_PINS[4]    = {D5, D6, D7, D8};
const int  TONES[4]       = {196, 262, 330, 392};   // low G, C, E, G (mellower)
const byte SPEAKER_PIN    = D0;
const unsigned long SLEEP_AFTER_MS = 120000;   // 2 minutes idle -> sleep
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
  while (millis() - start < 5000) { yield();
    for (byte i = 0; i < 4; i++) {
      if (digitalRead(BUTTON_PINS[i]) == LOW) {
        digitalWrite(LED_PINS[i], HIGH);
        beep(TONES[i], 200);
        delay(30);                                      // debounce
        while (digitalRead(BUTTON_PINS[i]) == LOW) { yield(); }   // wait for release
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
  WiFi.mode(WIFI_OFF); WiFi.forceSleepBegin(); delay(1);      // radio off = much longer battery life
  for (byte i = 0; i < 4; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  delay(20);
  if (digitalRead(BUTTON_PINS[0]) == LOW || digitalRead(BUTTON_PINS[1]) == LOW) quiet = true;
  randomSeed(analogRead(A0) ^ micros());
}

void goToSleep() {
  for (byte r = 0; r < 2; r++) { allLeds(true); delay(80); allLeds(false); delay(120); }   // "goodnight" blink
  beep(330, 120); delay(150); beep(196, 200); delay(250);
  allLeds(false); noTone(SPEAKER_PIN);
  ESP.deepSleep(0);                                  // sleeps until RESET is pressed
}

void loop() {
  // attract mode: wait for any button to start
  level = 0;
  byte idle = 0;
  bool pressed = false;
  unsigned long idleSince = millis();
  while (!pressed) {
    if (millis() - idleSince > SLEEP_AFTER_MS) goToSleep();
    yield();
    digitalWrite(LED_PINS[idle], HIGH);
    for (byte t = 0; t < 30 && !pressed; t++) {          // 150 ms, but check the buttons every 5 ms
      delay(5);
      for (byte i = 0; i < 4; i++) if (digitalRead(BUTTON_PINS[i]) == LOW) pressed = true;
    }
    digitalWrite(LED_PINS[idle], LOW);
    idle = (idle + 1) % 4;
  }
  while (true) { yield(); bool any = false;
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
