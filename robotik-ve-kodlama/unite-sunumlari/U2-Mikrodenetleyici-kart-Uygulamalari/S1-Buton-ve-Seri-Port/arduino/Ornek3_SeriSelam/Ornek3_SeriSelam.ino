/*
  Örnek 3 · Seri port ekranına yazdırma (kitap Uygulama 13'ün karşılığı)
  print: yazar, imleç aynı satırda kalır.  println: yazar, alt satıra geçer.
  Devre gerekmez: kartı USB ile bağla, yükle, seri port ekranını aç (9600 baud).
  Not: Türkçe harf kullanılmadı; bazı seri ekranlarda bozuk görünebilir.
*/
int sinif = 10;

void setup() {
  Serial.begin(9600);
  Serial.println("Merhaba, ben Arduino!");
  Serial.print("Sinif: ");
  Serial.println(sinif);
  Serial.print("A");
  Serial.print("B");
  Serial.println("C");
}

void loop() {
}
/*
  Ekranda görünen:
  Merhaba, ben Arduino!
  Sinif: 10
  ABC
*/
