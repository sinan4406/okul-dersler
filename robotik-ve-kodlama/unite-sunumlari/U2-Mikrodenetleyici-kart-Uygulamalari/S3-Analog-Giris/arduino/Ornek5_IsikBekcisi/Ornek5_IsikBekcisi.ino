/*
  U2 S3 · Proje 4 · Saksı Işık Bekçisi (kitap Uyg. 24'e dayanır)
  Bağlantı: 5V -> LDR -> A0 -> 10 kohm -> GND; kırmızı LED D8 -> 220 ohm -> GND.
  enAz ve enCok, Örnek 1 ile sınıfta ölçülen değerlerle değiştirilir (kalibrasyon).
*/
int enAz = 100;   // ölçülen en karanlık
int enCok = 800;  // ölçülen en aydınlık
int uyari = 8;    // kırmızı LED

void setup() {
  pinMode(uyari, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int isik = analogRead(A0);
  int yuzde = map(isik, enAz, enCok, 0, 100);
  if (yuzde > 100) yuzde = 100; // sınırda dur
  if (yuzde < 0) yuzde = 0;
  Serial.print("Isik: %");
  Serial.println(yuzde);
  digitalWrite(uyari, yuzde < 30); // az ışık
  delay(500);
}
/* Ek görev: yüzdeyi 5 LED'li çubukla da göster (Proje 2'deki gibi). */
