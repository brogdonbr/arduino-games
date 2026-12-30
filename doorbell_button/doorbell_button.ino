// Secret Doorbell - BUTTON side
// Wemos D1 mini + 1-Button shield (button on D3 -> GND).
// Press 1, 2 or 3 times quickly: the buzzer plays a different song for each.
// Talks to the buzzer side with ESP-NOW (no Wi-Fi router needed).
#include <ESP8266WiFi.h>
#include <espnow.h>

const int BUTTON = D3;        // 1-Button shield
const int LED = LED_BUILTIN;  // blue LED on the D1 mini (LOW = on)
uint8_t everyone[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

struct Ring { char secret[8]; uint8_t presses; };

int presses = 0;
unsigned long lastPress = 0;
bool wasDown = false;

void flash(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED, LOW); delay(80);
    digitalWrite(LED, HIGH); delay(80);
  }
}

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, HIGH);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  if (esp_now_init() != 0) { while (true) flash(1); }  // fast blink forever = problem
  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);
  esp_now_add_peer(everyone, ESP_NOW_ROLE_COMBO, 1, NULL, 0);
  flash(2);  // ready
}

void loop() {
  bool down = digitalRead(BUTTON) == LOW;
  if (down && !wasDown && millis() - lastPress > 60) {  // new press (debounced)
    presses++;
    lastPress = millis();
    digitalWrite(LED, LOW);
  }
  if (!down) digitalWrite(LED, HIGH);
  wasDown = down;

  // Wait 0.8 s after the last press, then send how many presses it was
  if (presses > 0 && millis() - lastPress > 800) {
    Ring r;
    strcpy(r.secret, "DING");
    r.presses = min(presses, 3);
    esp_now_send(everyone, (uint8_t *)&r, sizeof(r));
    presses = 0;
    flash(r.presses);
  }
}
