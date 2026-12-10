/* Örnek 1 · Ekranda tek rakam: 3. Ortak katot 7 segment, a-g -> D2-D8. */
// 7 segment ortak katot: a-g segmentleri D2-D8
void setup() {
  for (int p = 2; p <= 8; p++) {
    pinMode(p, OUTPUT);
  }
  // 3 rakamı: e ve f sönük, ötekiler yanık
  digitalWrite(2, HIGH);  // a
  digitalWrite(3, HIGH);  // b
  digitalWrite(4, HIGH);  // c
  digitalWrite(5, HIGH);  // d
  digitalWrite(6, LOW);   // e
  digitalWrite(7, LOW);   // f
  digitalWrite(8, HIGH);  // g
}

void loop() {
  // rakam setup içinde bir kez yazıldı
}

/* Bağlantı: a-g segmentleri 220 ohm dirençlerle D2-D8 pinlerine, ortak (COM) bacak GND'ye (ortak katot). */
