/*
  U2 S3 · Proje 2 · Yakıt Göstergesi (kitap Uyg. 22'ye dayanır)
  Bağlantı: pot GND-A0-5V (şamandıra kolu); 5 LED D2-D6, her biri 220 ohm ile GND'ye.
  D2 kırmızı (yedek), D3 sarı, D4-D6 yeşil.
*/
int i;          // for sayacı
int seviye;     // yanacak LED: 0-5

void setup() {
  for (i = 2; i <= 6; i++) pinMode(i, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int pot = analogRead(A0);          // 0-1023
  seviye = map(pot, 0, 1023, 0, 5);  // 0-5 LED
  Serial.print("Pot: ");
  Serial.print(pot);
  Serial.print("  Seviye: ");
  Serial.println(seviye);
  for (i = 1; i <= 5; i++) {
    digitalWrite(i + 1, i <= seviye); // LED i
  }
  delay(200);
}
/* Not: map tam sayı ile hesaplar; seviye 5'e ancak pot tam sona gelince (1023) ulaşır. */
