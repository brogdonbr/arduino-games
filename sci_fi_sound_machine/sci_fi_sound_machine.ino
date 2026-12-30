// SCI-FI SOUND MACHINE  (joystick theremin)
// Push the joystick: LEFT/RIGHT = pitch (low to high), UP/DOWN = wobble speed. Press the stick = laser blast!
// Wiring: joystick VRx -> A0, VRy -> A1, SW -> D2, +5V -> 5V, GND -> GND
//         PAM8302 amp: Vin -> 5V, GND -> GND, A- -> GND, A+ -> 10k resistor -> D8 ; speaker on the amp's + and - screws
const int SPEAKER = 8, STICK_BTN = 2;
void setup() { pinMode(STICK_BTN, INPUT_PULLUP); pinMode(LED_BUILTIN, OUTPUT); }
void loop() {
  int x = analogRead(A0);                    // 0..1023
  int y = analogRead(A1);
  if (digitalRead(STICK_BTN) == LOW) {       // LASER!  (sweep down)
    for (int f = 3000; f > 200; f -= 40) { tone(SPEAKER, f); delay(3); }
    noTone(SPEAKER); delay(80); return;
  }
  int pitch = map(x, 0, 1023, 150, 1500);    // change these numbers for lower/higher sounds!
  int wobble = map(y, 0, 1023, 5, 60);       // how fast it warbles
  if (abs(x - 512) < 40 && abs(y - 512) < 40) { noTone(SPEAKER); digitalWrite(LED_BUILTIN, LOW); return; }  // stick in the middle = quiet
  tone(SPEAKER, pitch);         digitalWrite(LED_BUILTIN, HIGH); delay(wobble);
  tone(SPEAKER, pitch * 1.06);  digitalWrite(LED_BUILTIN, LOW);  delay(wobble);
}
