/* U2 S5 · Pasif buzzerı elle titretmek
   Pasif buzzer: + bacak D8 → 220 Ω, − bacak GND
   Pin 1 ms açık, 1 ms kapalı: bir tur 2 ms → saniyede 500 tur → 500 Hz */
int buzzer = 8;   // pasif buzzer

void setup() {
  pinMode(buzzer, OUTPUT);
}

void loop() {
  digitalWrite(buzzer, HIGH);
  delay(1);                   // 1 ms açık
  digitalWrite(buzzer, LOW);
  delay(1);                   // 1 ms kapalı
}
/* delay(2) yazılırsa bir tur 4 ms → 250 Hz → daha kalın ses.
   tone() bu aç-kapa işini bizim yerimize yapar. */
