/*
  U2 S3 · Örnek 1 · Potansiyometreyi Oku (kitap Uyg. 20)
  Bağlantı: pot sol bacak GND, orta bacak A0, sağ bacak 5V.
  Seri port ekranı 9600 baud. Araçlar > Seri Çizici ile grafik de görülebilir.
*/
void setup() {
  Serial.begin(9600);  // seri hattı aç
}

void loop() {
  int deger = analogRead(A0); // 0-1023
  Serial.println(deger);  // ekrana yaz
  delay(100);  // saniyede 10 ölçüm
}
/* Aynı kod LDR'nin en az / en çok değerini ölçmek için de kullanılır (Proje 4). */
