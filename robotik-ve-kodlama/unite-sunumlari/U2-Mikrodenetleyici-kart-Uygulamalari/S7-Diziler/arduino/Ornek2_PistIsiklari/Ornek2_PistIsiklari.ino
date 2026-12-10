/* U2 S7 · Proje 1 · Pist Yaklaşma Işıkları
   6 LED: D2, D4, D7, D8, D12, D13 → her biri 220 Ω → LED → GND
   Pinler sıralı değil; bu yüzden pin numaraları bir dizide tutulur.
   Işıklar uçaktan piste doğru sırayla çakar ("koşan ışık"). */
int pinler[6] = {2, 4, 7, 8, 12, 13};    // pistten uzaktan yakina
int bekle = 120;                         // bir isigin yanma suresi (ms)

void setup() {
  for (int i = 0; i < 6; i++) {
    pinMode(pinler[i], OUTPUT);          // 6 pin tek dongu ile cikis
  }
}

void loop() {
  for (int i = 0; i < 6; i++) {
    digitalWrite(pinler[i], HIGH);       // i numarali isik yanar
    delay(bekle);
    digitalWrite(pinler[i], LOW);        // soner, siradakine gecilir
  }
  delay(600);                            // seri basa donmeden kisa ara
}
/* Ek görev: ışıklar sondan başa da koşsun (i = 5'ten 0'a). */
