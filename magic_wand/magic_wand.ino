// MAGIC WAND
// Hide a magnet in the tip of a wand (pencil + fridge magnet + tape). Wave it over the secret spot = a spell happens!
// Wiring: reed switch: one leg -> D2, other leg -> GND
//         PAM8302 amp: Vin -> 5V, GND -> GND, A- -> GND, A+ -> 10k resistor -> D8 ; speaker on the amp's + and - screws
const int SPEAKER = 8, REED = 2;
int spell = 0;
void setup() { pinMode(REED, INPUT_PULLUP); pinMode(LED_BUILTIN, OUTPUT); }
void sparkle() { for (int i = 0; i < 12; i++) { tone(SPEAKER, random(1500, 4000), 40); digitalWrite(LED_BUILTIN, i % 2); delay(50); } }
void rise()    { for (int f = 300; f < 2500; f += 25) { tone(SPEAKER, f); delay(4); } noTone(SPEAKER); }
void tadaa()   { int n[] = {523, 659, 784, 1047}; for (int i = 0; i < 4; i++) { tone(SPEAKER, n[i], 150); delay(170); } }
void loop() {
  if (digitalRead(REED) == LOW) {            // magnet is near!
    if (spell == 0) sparkle(); else if (spell == 1) rise(); else tadaa();
    spell = (spell + 1) % 3;                 // a different spell every wave
    digitalWrite(LED_BUILTIN, LOW);
    while (digitalRead(REED) == LOW) delay(10);   // wait until the wand moves away
    delay(300);
  }
}
