// Sound test: D12 plays a ding-dong (880 Hz, then 660 Hz) every second, and the GREEN light (D8) flashes with each note.
void setup() { pinMode(8, OUTPUT); }
void loop() {
  digitalWrite(8, HIGH); tone(12, 880, 300); delay(350);
  digitalWrite(8, LOW);  tone(12, 660, 300); delay(1000);
}
