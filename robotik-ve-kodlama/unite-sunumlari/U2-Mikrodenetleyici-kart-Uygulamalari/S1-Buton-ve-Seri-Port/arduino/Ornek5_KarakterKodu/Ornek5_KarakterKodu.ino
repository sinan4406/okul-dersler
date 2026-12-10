/*
  Örnek 5 · Gönderilen harfin kodu (kitap Uygulama 14'ün karşılığı)
  Seri port ekranından bir harf gönder; kart harfin kodunu ve kendisini yazar.
  Devre gerekmez. Seri port ekranı 9600 baud.
*/
int gelen = 0;   // gelen karakterin kodu

void setup() {
  Serial.begin(9600);
}

void loop() {
  if (Serial.available()) {
    gelen = Serial.read();
    Serial.print("Kod: ");
    Serial.print(gelen);
    Serial.print("  Harf: ");
    Serial.println((char)gelen);
  }
}
/*
  "a" gönderince:  Kod: 97  Harf: a
  Satır sonu "Yeni satır" seçiliyse ayrıca:  Kod: 10  Harf: (görünmez)
*/
