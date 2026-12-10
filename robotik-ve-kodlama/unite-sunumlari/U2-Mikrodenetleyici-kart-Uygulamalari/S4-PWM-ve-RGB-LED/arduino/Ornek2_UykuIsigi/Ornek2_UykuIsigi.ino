/* U2 S4 · Proje 2 · Uyku Işığı (nefes alan LED)
   LED: D9 (~) → 220 Ω → LED → GND
   Dizüstü bilgisayar uykudayken ışığı yavaşça yanıp söner. */
int led = 9;

void setup() {
  pinMode(led, OUTPUT);
}

void loop() {
  // nefes al: 0'dan 255'e yavaşça aydınlan
  for (int i = 0; i <= 255; i++) {
    analogWrite(led, i);
    delay(6);
  }
  // nefes ver: 255'ten 0'a yavaşça karar
  for (int i = 255; i >= 0; i--) {
    analogWrite(led, i);
    delay(6);
  }
  delay(400);   // kısa dinlenme
}
/* Bir nefes ≈ 256 × 6 ms × 2 + 400 ms ≈ 3,5 saniye. */
