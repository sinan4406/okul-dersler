/* Proje 1 · Roket fırlatma geri sayımı: 9 -> 0, her rakam için bir fonksiyon (kitap Uygulama 33 yöntemi). */
void setup() {
  for (int p = 2; p <= 8; p++) {
    pinMode(p, OUTPUT);
  }
}

void loop() {
  dokuz(); delay(1000);
  sekiz(); delay(1000);
  yedi(); delay(1000);
  alti(); delay(1000);
  bes(); delay(1000);
  dort(); delay(1000);
  uc(); delay(1000);
  iki(); delay(1000);
  bir(); delay(1000);
  sifir(); delay(3000);  // ATEŞLE! sonra baştan
}

// her rakama bir fonksiyon: 1 yanık, 0 sönük
void sifir() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 1);  // d
  digitalWrite(6, 1);  // e
  digitalWrite(7, 1);  // f
  digitalWrite(8, 0);  // g
}

void bir() {
  digitalWrite(2, 0);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 0);  // d
  digitalWrite(6, 0);  // e
  digitalWrite(7, 0);  // f
  digitalWrite(8, 0);  // g
}

void iki() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 0);  // c
  digitalWrite(5, 1);  // d
  digitalWrite(6, 1);  // e
  digitalWrite(7, 0);  // f
  digitalWrite(8, 1);  // g
}

void uc() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 1);  // d
  digitalWrite(6, 0);  // e
  digitalWrite(7, 0);  // f
  digitalWrite(8, 1);  // g
}

void dort() {
  digitalWrite(2, 0);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 0);  // d
  digitalWrite(6, 0);  // e
  digitalWrite(7, 1);  // f
  digitalWrite(8, 1);  // g
}

void bes() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 0);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 1);  // d
  digitalWrite(6, 0);  // e
  digitalWrite(7, 1);  // f
  digitalWrite(8, 1);  // g
}

void alti() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 0);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 1);  // d
  digitalWrite(6, 1);  // e
  digitalWrite(7, 1);  // f
  digitalWrite(8, 1);  // g
}

void yedi() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 0);  // d
  digitalWrite(6, 0);  // e
  digitalWrite(7, 0);  // f
  digitalWrite(8, 0);  // g
}

void sekiz() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 1);  // d
  digitalWrite(6, 1);  // e
  digitalWrite(7, 1);  // f
  digitalWrite(8, 1);  // g
}

void dokuz() {
  digitalWrite(2, 1);  // a
  digitalWrite(3, 1);  // b
  digitalWrite(4, 1);  // c
  digitalWrite(5, 1);  // d
  digitalWrite(6, 0);  // e
  digitalWrite(7, 1);  // f
  digitalWrite(8, 1);  // g
}

/* Bağlantı: a-g segmentleri 220 ohm dirençlerle D2-D8 pinlerine, ortak (COM) bacak GND'ye (ortak katot). */
