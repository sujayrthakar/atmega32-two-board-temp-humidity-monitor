#include <DHT.h>
#include <stdlib.h>

#define DHT_PIN PIN_PB0
#define DHT_TYPE DHT22
#define LED_PIN PIN_PB2
#define BAUD 4800   // must match Board 2

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(BAUD);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  dht.begin();
  delay(2000);
}

void loop() {
  float h = NAN, t = NAN;
  for (byte i = 0; i < 3; i++) {
    h = dht.readHumidity(true);
    t = dht.readTemperature(false, false);
    if (!isnan(h) && !isnan(t)) break;
    delay(600);
  }
  if (isnan(t) || isnan(h)) {
    for (byte i = 0; i < 3; i++) {
      digitalWrite(LED_PIN, HIGH); delay(100);
      digitalWrite(LED_PIN, LOW);  delay(100);
    }
    delay(1500);
    return;
  }
  int t10 = (int)(t * 10.0 + (t >= 0 ? 0.5 : -0.5));
  int h10 = (int)(h * 10.0 + 0.5);
  char body[30];
  snprintf(body, sizeof(body), "T:%d.%d,H:%d.%d",
           t10 / 10, abs(t10 % 10), h10 / 10, abs(h10 % 10));
  byte cs = 0;
  for (byte i = 0; body[i] != '\0'; i++) cs ^= body[i];
  Serial.print('$'); Serial.print(body); Serial.print('*');
  if (cs < 16) Serial.print('0');
  Serial.println(cs, HEX);
  digitalWrite(LED_PIN, HIGH); delay(100);
  digitalWrite(LED_PIN, LOW);
  delay(2000);
}