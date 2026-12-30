// Button + LED test for the Simon board.
// Hold a button: its own LED lights. Nothing pressed: all LEDs blink slowly together.
// Also prints the button states on the USB serial line (9600 baud).
const byte BUTTON_PINS[4] = {2, 3, 4, 5};      // green, red, yellow, blue
const byte LED_PINS[4]    = {8, 9, 10, 11};
const char* NAMES[4] = {"GREEN", "RED", "YELLOW", "BLUE"};
void setup() {
  for (byte i = 0; i < 4; i++) { pinMode(BUTTON_PINS[i], INPUT_PULLUP); pinMode(LED_PINS[i], OUTPUT); }
  Serial.begin(9600);
}
void loop() {
  bool any = false; static unsigned long last = 0;
  for (byte i = 0; i < 4; i++) {
    bool down = digitalRead(BUTTON_PINS[i]) == LOW;
    digitalWrite(LED_PINS[i], down ? HIGH : LOW);
    if (down) any = true;
  }
  if (!any) {                                       // idle: slow blink of all 4 = "I'm alive"
    bool on = (millis() / 700) % 2;
    for (byte i = 0; i < 4; i++) digitalWrite(LED_PINS[i], on ? HIGH : LOW);
  }
  if (millis() - last > 300) {
    last = millis();
    for (byte i = 0; i < 4; i++) { Serial.print(NAMES[i]); Serial.print(digitalRead(BUTTON_PINS[i]) == LOW ? "=DOWN " : "=up "); }
    Serial.println();
  }
}
