// First test for a new Arduino: blinks the little "L" LED on the board.
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}
void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  // LED on
  delay(500);                       // wait half a second  <- change this number to blink faster or slower!
  digitalWrite(LED_BUILTIN, LOW);   // LED off
  delay(500);
}
