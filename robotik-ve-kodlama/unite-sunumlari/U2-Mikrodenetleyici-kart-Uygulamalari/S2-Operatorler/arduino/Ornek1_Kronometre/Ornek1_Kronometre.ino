/*
  U2 S2 · Proje 1 · Kronometre
  Geçen saniyeyi sayar; tam sayı bölmesi (/) ile dakikayı,
  kalan (%) ile saniyeyi bulur ve seri port ekranına "2 dk 15 sn" biçiminde yazar.
  Karttaki L ışığı (D13) çift saniyelerde yanar, tek saniyelerde söner.
  Malzeme: yalnız Arduino Uno + USB kablosu. Seri port ekranı: 9600 baud.
*/
int sure = 0;     // geçen toplam saniye
int dakika = 0;
int saniye = 0;
int led = 13;     // karttaki L ışığı

void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);
}

void loop() {
  dakika = sure / 60;  // tam dakikalar
  saniye = sure % 60;  // artan saniyeler
  Serial.print(dakika);
  Serial.print(" dk ");
  Serial.print(saniye);
  Serial.println(" sn");
  if (saniye % 2 == 0) digitalWrite(led, HIGH);
  else digitalWrite(led, LOW);
  delay(1000);         // 1 saniye bekle
  sure++;              // 1 saniye eklendi
}
/*
  Not: int en çok 32767 tutar; kronometre yaklaşık 9 saat sonra taşar (veri tipleri S6'da).
  Ek görev: saat = sure / 3600; dakika = (sure / 60) % 60; ile "1 sa 2 dk 5 sn" yazdır.
*/
