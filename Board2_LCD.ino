#include <LiquidCrystal.h>
#include <stdlib.h>
#include <string.h>

#define BAUD 4800   // must match Board 1
#define LED_PIN PIN_PB2

//                RS       E        D4       D5       D6       D7
LiquidCrystal lcd(PIN_PC0, PIN_PC1, PIN_PD4, PIN_PD5, PIN_PD6, PIN_PD7);

char buf[40];
byte len = 0;
bool inPacket = false;
unsigned long ledOff = 0, lastGood = 0, lastAnim = 0;
bool noData = true, gotFirst = false, heartbeat = false;
byte dots = 0;

void blinkLed(unsigned int ms) {
  digitalWrite(LED_PIN, HIGH);
  ledOff = millis() + ms;
}

void badPacket() {
  blinkLed(500);   // long blink = bad packet
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(BAUD);
  lcd.begin(16, 2);

  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("    Welcome!    ");
  lcd.setCursor(0, 1); lcd.print("Temp/Hum Monitor");
  delay(2500);

  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Reading sensor  ");
  lcd.setCursor(0, 1); lcd.print("Please wait     ");
}

void handlePacket() {
  buf[len] = '\0';
  char *s = strchr(buf, '*');
  if (s == NULL || strlen(s + 1) != 2) { badPacket(); return; }
  char *end;
  long rcs = strtol(s + 1, &end, 16);
  if (*end != '\0' || rcs < 0 || rcs > 255) { badPacket(); return; }
  byte cs = 0;
  for (char *p = buf; p < s; p++) cs ^= *p;
  if (cs != (byte)rcs) { badPacket(); return; }
  *s = '\0';
  if (buf[0] != 'T' || buf[1] != ':') { badPacket(); return; }
  char *c = strchr(buf, ',');
  if (c == NULL || strncmp(c + 1, "H:", 2) != 0) { badPacket(); return; }
  float t = atof(buf + 2);
  float h = atof(c + 3);

  blinkLed(100);   // short blink = good packet
  lastGood = millis();
  noData = false;
  gotFirst = true;

  lcd.setCursor(0, 0); lcd.print("Temp: "); lcd.print(t, 1); lcd.print((char)223); lcd.print("C  ");
  lcd.setCursor(0, 1); lcd.print("Hum : "); lcd.print(h, 1); lcd.print(" %   ");
  heartbeat = !heartbeat;
  lcd.setCursor(15, 0); lcd.print(heartbeat ? '*' : ' ');
}

void loop() {
  while (Serial.available() > 0) {
    char ch = Serial.read();
    if (ch == '$') { len = 0; inPacket = true; }
    else if (ch == '\n' && inPacket) { handlePacket(); inPacket = false; }
    else if (inPacket && ch != '\r') {
      if (len < sizeof(buf) - 1) buf[len++] = ch;
      else inPacket = false;
    }
  }

  if (!gotFirst && millis() - lastAnim >= 500) {
    lastAnim = millis();
    dots = (dots + 1) % 4;
    lcd.setCursor(0, 1);
    lcd.print("Please wait");
    for (byte i = 0; i < 3; i++) lcd.print(i < dots ? '.' : ' ');
    lcd.print("  ");
  }

  if (ledOff && (long)(millis() - ledOff) >= 0) {
    digitalWrite(LED_PIN, LOW);
    ledOff = 0;
  }

  if (!noData && millis() - lastGood > 5000) {
    noData = true;
    lcd.setCursor(0, 0); lcd.print("No new data     ");
    lcd.setCursor(0, 1); lcd.print("Check UART      ");
  }
}