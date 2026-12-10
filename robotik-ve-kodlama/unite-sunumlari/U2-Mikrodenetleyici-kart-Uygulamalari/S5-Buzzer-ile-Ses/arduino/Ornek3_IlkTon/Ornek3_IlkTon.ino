/* U2 S5 · tone ile ilk ses
   Pasif buzzer: + bacak D8 → 220 Ω, − bacak GND
   Yarım saniye La (440 Hz), yarım saniye sessizlik. */
int buzzer = 8;   // pasif buzzer

void setup() {
  pinMode(buzzer, OUTPUT);
}

void loop() {
  tone(buzzer, 440);   // 440 Hz ses başlar
  delay(500);          // ses çalarken bekle
  noTone(buzzer);      // ses durur
  delay(500);          // sessiz bekle
}
/* tone() sesi başlatır ve hemen sonraki satıra geçer; ses arka planda sürer.
   delay olmazsa ses duyulmaz, noTone olmazsa ses hiç susmaz. */
