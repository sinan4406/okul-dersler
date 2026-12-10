/*
  Proje 1 · Bas-Konuş Telsizi (kitap Uygulama 11'in karşılığı)
  Butona basılı tutulduğu sürece kırmızı "YAYINDA" LED'i yanar,
  bırakılınca yeşil "DİNLEMEDE" LED'i yanar.
  Bağlantı: Buton bir bacağı 5V, karşı bacağı D4 + 10 kΩ ile GND (pull-down).
            D2 → 220 Ω → kırmızı LED → GND,  D3 → 220 Ω → yeşil LED → GND
*/
int buton = 4;    // butonun okunduğu pin
int kirmizi = 2;  // YAYINDA lambası
int yesil = 3;    // DİNLEMEDE lambası

void setup() {
  pinMode(buton, INPUT);
  pinMode(kirmizi, OUTPUT);
  pinMode(yesil, OUTPUT);
}

void loop() {
  if (digitalRead(buton) == HIGH) {
    digitalWrite(kirmizi, HIGH); // yayında
    digitalWrite(yesil, LOW);
  } else {
    digitalWrite(kirmizi, LOW);
    digitalWrite(yesil, HIGH);   // dinlemede
  }
}
/*
  Dene: Butonu bırakınca hangi LED yanıyor? Butona çok kısa basınca ne oluyor?
*/
