// "KEEP OUT!" MOTION ALARM
// Point it at the bedroom door. Someone walks in = siren + flashing light!  (Give the sensor 1 minute to wake up.)
// Wiring: PIR sensor: VCC -> 5V, OUT -> D2, GND -> GND   (the two little screws on the PIR = sensitivity + how long it stays on)
//         PAM8302 amp: Vin -> 5V, GND -> GND, A- -> GND, A+ -> 10k resistor -> D8 ; speaker on the amp's + and - screws
const int SPEAKER = 8, PIR = 2;
int caught = 0;
void setup() { pinMode(PIR, INPUT); pinMode(LED_BUILTIN, OUTPUT); Serial.begin(9600); }
void siren() {
  for (int r = 0; r < 3; r++) {
    for (int f = 600; f < 1400; f += 10) { tone(SPEAKER, f); delay(2); }
    for (int f = 1400; f > 600; f -= 10) { tone(SPEAKER, f); delay(2); }
  }
  noTone(SPEAKER);
}
void loop() {
  if (digitalRead(PIR) == HIGH) {
    caught++;
    Serial.print("Intruders caught: "); Serial.println(caught);
    digitalWrite(LED_BUILTIN, HIGH); siren(); digitalWrite(LED_BUILTIN, LOW);
    delay(3000);                            // a little pause before it can go off again
  }
}
