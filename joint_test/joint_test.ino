// Joint test: turns D2, D3, D4, D5 on one at a time (1 s each). DON'T press any button while this runs.
// Move the GREEN light's wire from D8 to D2: if the green LED blinks on D2's turn, the D2 joint works. Then try D3, D4, D5.
// The other LEDs keep showing whose turn it is: D2 = green, D3 = red, D4 = yellow, D5 = blue.
const byte PINS[4] = {2, 3, 4, 5};
const byte LEDS[4] = {8, 9, 10, 11};
void setup() { for (byte i = 0; i < 4; i++) { pinMode(PINS[i], OUTPUT); pinMode(LEDS[i], OUTPUT); } }
void loop() {
  for (byte i = 0; i < 4; i++) {
    digitalWrite(PINS[i], HIGH); digitalWrite(LEDS[i], HIGH); delay(1000);
    digitalWrite(PINS[i], LOW);  digitalWrite(LEDS[i], LOW);  delay(300);
  }
  delay(700);
}
