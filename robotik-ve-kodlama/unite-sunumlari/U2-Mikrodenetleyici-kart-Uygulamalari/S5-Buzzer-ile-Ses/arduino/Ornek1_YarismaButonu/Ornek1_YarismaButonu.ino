/* U2 S5 · Proje 1 · Bilgi Yarışması Butonu (AKTİF buzzer)
   Aktif buzzer: + bacak D8, − bacak GND
   Kırmızı LED: D7 → 220 Ω → LED, kısa bacak GND
   Buton: bir yanı 5V, öbür yanı D2 ve 10 kΩ ile GND (pull-down)
   Butona basılı tutulunca buzzer öter ve LED yanar. */
int buzzer = 8;   // aktif buzzer + bacağı
int lamba = 7;    // kırmızı LED
int buton = 2;    // buton (10 kΩ pull-down)

void setup() {
  pinMode(buzzer, OUTPUT);
  pinMode(lamba, OUTPUT);
  pinMode(buton, INPUT);
}

void loop() {
  if (digitalRead(buton) == HIGH) {
    digitalWrite(buzzer, HIGH);  // ses: aktif buzzer kendi titrer
    digitalWrite(lamba, HIGH);   // ışık
  } else {
    digitalWrite(buzzer, LOW);   // sessiz
    digitalWrite(lamba, LOW);
  }
}
/* Not: Aynı kod PASİF buzzerda yalnız "tık" sesi çıkarır.
   Ek görev: if içinde HIGH, delay(150), LOW, delay(150) ile bip-bip sesi. */
