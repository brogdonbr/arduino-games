// Game Box (Arduino Nano): 4 buttons + 4 LEDs + speaker.
// MENU: lights chase. Press a color to pick a game:
//   GREEN = Simon   RED = Whack-a-Light   YELLOW = Quick Draw (GREEN vs BLUE)   BLUE = Music Box
// Hold GREEN + BLUE for 2 seconds = back to the menu (any game).
// Hold any button while plugging in = quiet mode (lights only).
// Scores: BLUE blinks = tens, GREEN blinks = ones (one long YELLOW = zero).
// Wiring: buttons D2 D3 D4 D5 (green red yellow blue) to GND; LEDs D8 D9 D10 D11 via 220 ohm; sound D12 -> resistor -> amp A+.

const byte BTN[4]  = {2, 3, 4, 5};
const byte LED[4]  = {8, 9, 10, 11};
const int  NOTE[4] = {196, 262, 330, 392};    // low G, C, E, G
const byte SPK = 12;
const byte GREEN = 0, RED = 1, YELLOW = 2, BLUE = 3;
bool quiet = false;
bool goBack = false;                          // set when GREEN+BLUE held 2 s
unsigned long comboSince = 0;

// ---------- basics ----------
void beep(int f, int ms) { if (!quiet) tone(SPK, f, ms); }
void led(byte i, bool on) { digitalWrite(LED[i], on ? HIGH : LOW); }
void allLeds(bool on) { for (byte i = 0; i < 4; i++) led(i, on); }
bool down(byte i) { return digitalRead(BTN[i]) == LOW; }
bool anyDown() { for (byte i = 0; i < 4; i++) if (down(i)) return true; return false; }

void checkCombo() {                           // call often; sets goBack
  if (down(GREEN) && down(BLUE)) {
    if (!comboSince) comboSince = millis();
    if (millis() - comboSince > 2000 && !goBack) {
      goBack = true; allLeds(false); beep(150, 300);
      while (anyDown()) delay(5);
      delay(200);
    }
  } else comboSince = 0;
}
// wait ms, watching for the back combo; returns true if we must leave
bool wait(unsigned long ms) {
  unsigned long t = millis();
  while (millis() - t < ms) { checkCombo(); if (goBack) return true; delay(2); }
  return goBack;
}
// next press (0-3), -1 on timeout, -2 if back combo. Lights + plays the button while held.
int readPress(unsigned long timeoutMs) {
  unsigned long t = millis();
  while (timeoutMs == 0 || millis() - t < timeoutMs) {
    checkCombo(); if (goBack) return -2;
    for (byte i = 0; i < 4; i++) {
      if (down(i)) {
        if ((i == GREEN && down(BLUE)) || (i == BLUE && down(GREEN))) continue;   // combo in progress
        delay(15); if (!down(i)) continue;   // debounce
        return i;
      }
    }
    delay(2);
  }
  return -1;
}
void waitRelease(byte i) { led(i, true); beep(NOTE[i], 200); while (down(i)) { checkCombo(); delay(2); } led(i, false); delay(20); }
void flash(byte i, int ms) { led(i, true); beep(NOTE[i], ms); wait(ms); led(i, false); wait(ms / 3); }

void ding()  { beep(659, 90); wait(100); beep(880, 160); wait(200); }
void buzz()  { for (byte r = 0; r < 2; r++) { allLeds(true); beep(95, 380); wait(420); allLeds(false); wait(120); } }
void spin(byte rounds) { for (byte r = 0; r < rounds; r++) for (byte i = 0; i < 4; i++) flash(i, 60); }
void showScore(int n) {
  if (wait(500)) return;
  if (n == 0) { led(YELLOW, true); wait(1000); led(YELLOW, false); return; }
  for (int k = 0; k < n / 10; k++) { led(BLUE, true);  beep(NOTE[BLUE], 120);  if (wait(250)) return; led(BLUE, false);  if (wait(250)) return; }
  if (wait(500)) return;
  for (int k = 0; k < n % 10; k++) { led(GREEN, true); beep(NOTE[GREEN], 120); if (wait(250)) return; led(GREEN, false); if (wait(250)) return; }
  wait(800);
}

// ---------- 1 GREEN: Simon ----------
void simon() {
  byte seq[60]; int level = 0;
  if (wait(800)) return;
  while (level < 60) {
    seq[level++] = random(4);
    int speed = max(150, 450 - level * 15);
    for (int i = 0; i < level; i++) { flash(seq[i], speed); if (goBack) return; }
    for (int i = 0; i < level; i++) {
      int got = readPress(5000);
      if (got == -2) return;
      if (got >= 0) waitRelease(got);
      if (got != seq[i]) { buzz(); showScore(level - 1); return; }
    }
    ding(); if (wait(450)) return;
    if (level % 5 == 0) { spin(3); if (wait(400)) return; }
  }
  spin(6);
}

// ---------- 2 RED: Whack-a-Light (30 s) ----------
void whack() {
  for (int n = 3; n >= 1; n--) { led(n, true); beep(NOTE[n], 150); if (wait(600)) return; led(n, false); }
  unsigned long end = millis() + 30000; int hits = 0, litMs = 1200;
  while (millis() < end) {
    byte target = random(4); led(target, true);
    int got = readPress(litMs); led(target, false);
    if (got == -2) return;
    if (got == target) { hits++; beep(NOTE[target] * 2, 70); litMs = max(380, litMs - 35); while (down(got)) delay(2); }
    else if (got >= 0) { beep(110, 150); while (down(got)) delay(2); if (wait(300)) return; }
    if (wait(random(50, 300))) return;
  }
  for (byte i = 0; i < 4; i++) flash(i, 100);
  showScore(hits);
}

// ---------- 3 YELLOW: Quick Draw (GREEN vs BLUE, first to 3) ----------
void quickDraw() {
  int wins[2] = {0, 0};
  while (wins[0] < 3 && wins[1] < 3) {
    led(RED, true); led(YELLOW, true);                    // get ready...
    unsigned long go = millis() + random(1500, 5000); int cheat = -1;
    while (millis() < go) {
      checkCombo(); if (goBack) return;
      if (down(GREEN) && !down(BLUE)) { cheat = GREEN; break; }
      if (down(BLUE) && !down(GREEN)) { cheat = BLUE; break; }
      delay(2);
    }
    led(RED, false); led(YELLOW, false);
    int winner;
    if (cheat >= 0) { winner = (cheat == GREEN) ? BLUE : GREEN; beep(90, 300); if (wait(600)) return; }
    else {
      beep(880, 150); winner = -1;                          // GO!
      while (winner < 0) { checkCombo(); if (goBack) return; if (down(GREEN)) winner = GREEN; else if (down(BLUE)) winner = BLUE; }
    }
    wins[winner == GREEN ? 0 : 1]++;
    for (byte r = 0; r < 3; r++) { led(winner, true); beep(NOTE[winner], 100); if (wait(150)) return; led(winner, false); if (wait(100)) return; }
    while (anyDown()) delay(2);
    if (wait(1000)) return;
  }
  byte champ = wins[0] == 3 ? GREEN : BLUE;
  for (byte r = 0; r < 6; r++) { led(champ, true); if (wait(120)) return; led(champ, false); if (wait(120)) return; }
  spin(2);
}

// ---------- 4 BLUE: Music Box ----------
void musicBox() {
  int playing = -1;
  while (true) {
    checkCombo(); if (goBack) { noTone(SPK); return; }
    int now = -1;
    for (byte i = 0; i < 4; i++) { bool d = down(i); led(i, d); if (d && now < 0) now = i; }
    if (down(GREEN) && down(BLUE)) now = -1;
    if (now != playing) { if (now >= 0 && !quiet) tone(SPK, NOTE[now]); else noTone(SPK); playing = now; }
    delay(5);
  }
}

// ---------- menu ----------
void setup() {
  for (byte i = 0; i < 4; i++) { pinMode(BTN[i], INPUT_PULLUP); pinMode(LED[i], OUTPUT); }
  delay(20);
  if (anyDown()) quiet = true;
  while (anyDown()) delay(5);
  randomSeed(analogRead(A0) ^ micros());
}

void loop() {
  goBack = false; comboSince = 0; allLeds(false);
  byte k = 0; int pick = -1;
  while (pick < 0) {                                       // chase until a color is pressed
    led(k, true);
    for (byte t = 0; t < 30 && pick < 0; t++) { delay(5); for (byte i = 0; i < 4; i++) if (down(i)) pick = i; }
    led(k, false); k = (k + 1) % 4;
  }
  for (byte r = 0; r < 2; r++) { led(pick, true); beep(NOTE[pick], 120); delay(150); led(pick, false); delay(100); }
  while (anyDown()) delay(5);
  randomSeed(micros());
  delay(300);
  if (pick == GREEN) simon();
  else if (pick == RED) whack();
  else if (pick == YELLOW) quickDraw();
  else musicBox();
  noTone(SPK); allLeds(false); delay(500);
}
