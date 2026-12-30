// Pin finder: reports every Nano pin that is pulled to ground (button pressed / wire touched to GND).
// LED pins D8-D11 stay outputs and blink slowly so you know it's running.
const byte LEDS[4] = {8, 9, 10, 11};
const byte INS[] = {2, 3, 4, 5, 6, 7, 12, 13, A0, A1, A2, A3, A4, A5};
const char* NAMES[] = {"D2","D3","D4","D5","D6","D7","D12","D13","A0","A1","A2","A3","A4","A5"};
void setup() {
  for (byte i = 0; i < 4; i++) pinMode(LEDS[i], OUTPUT);
  for (byte i = 0; i < sizeof(INS); i++) pinMode(INS[i], INPUT_PULLUP);
  Serial.begin(9600);
}
void loop() {
  bool on = (millis() / 700) % 2;
  for (byte i = 0; i < 4; i++) digitalWrite(LEDS[i], on);
  static unsigned long last = 0;
  if (millis() - last > 200) {
    last = millis();
    Serial.print("LOW:");
    for (byte i = 0; i < sizeof(INS); i++) if (digitalRead(INS[i]) == LOW) { Serial.print(' '); Serial.print(NAMES[i]); }
    int a6 = analogRead(A6), a7 = analogRead(A7);
    if (a6 < 100) Serial.print(" A6"); if (a7 < 100) Serial.print(" A7");
    Serial.println();
  }
}
