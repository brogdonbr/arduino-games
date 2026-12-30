// Secret Doorbell - BUZZER side
// Wemos D1 mini + Buzzer shield (buzzer on D5).
// 1 press = ding-dong, 2 presses = fanfare, 3 presses = silly song.
#include <ESP8266WiFi.h>
#include <espnow.h>

const int BUZZER = D5;
const int LED = LED_BUILTIN;

struct Ring { char secret[8]; uint8_t presses; };
volatile int song = 0;

void onRing(uint8_t *mac, uint8_t *data, uint8_t len) {
  if (len != sizeof(Ring)) return;
  Ring r;
  memcpy(&r, data, sizeof(r));
  if (strncmp(r.secret, "DING", 8) == 0) song = r.presses;
}

void note(int freq, int ms) {
  if (freq) tone(BUZZER, freq, ms);
  delay(ms * 1.2);
}

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, HIGH);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  if (esp_now_init() != 0) return;
  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);
  esp_now_register_recv_cb(onRing);
  note(1047, 60);  // tiny "I'm on" beep
}

void loop() {
  if (song == 0) return;
  int s = song;
  song = 0;
  digitalWrite(LED, LOW);
  if (s == 1) {                       // ding-dong
    note(659, 400); note(523, 600);
  } else if (s == 2) {                // fanfare
    note(523, 120); note(659, 120); note(784, 120); note(1047, 400);
  } else {                            // silly song
    for (int i = 0; i < 3; i++) { note(880, 80); note(0, 40); }
    note(440, 200); note(988, 120); note(392, 400);
  }
  noTone(BUZZER);
  digitalWrite(LED, HIGH);
}
