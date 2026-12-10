/* U2 S5 · Proje 2 · Ambulans Sireni
   Pasif buzzer: + bacak D8 → 220 Ω, − bacak GND
   Frekans for ile 600 Hz'den 1200 Hz'e çıkar, sonra iner. */
int buzzer = 8;

void setup() {
  pinMode(buzzer, OUTPUT);
}

void loop() {
  // yükselen ses: 600 → 1200 Hz
  for (int f = 600; f <= 1200; f += 10) {
    tone(buzzer, f);
    delay(8);
  }
  // alçalan ses: 1200 → 600 Hz
  for (int f = 1200; f >= 600; f -= 10) {
    tone(buzzer, f);
    delay(8);
  }
}
/* Bir yükseliş: 61 adım × 8 ms ≈ 0,5 saniye.
   Ek görev (polis sireni): tone(buzzer, 650); delay(400); tone(buzzer, 950); delay(400); */
