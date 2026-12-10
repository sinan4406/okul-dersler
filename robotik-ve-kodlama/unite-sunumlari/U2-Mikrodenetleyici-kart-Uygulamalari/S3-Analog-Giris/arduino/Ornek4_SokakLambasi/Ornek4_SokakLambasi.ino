/*
  U2 S3 · Proje 3 · Otomatik Sokak Lambası (kitap Uyg. 23'e dayanır)
  Bağlantı: 5V -> LDR -> A0 -> 10 kohm -> GND (gerilim bölücü); LED D8 -> 220 ohm -> GND.
  Karanlıkta LDR'nin direnci artar, A0 değeri düşer.
*/
int lamba = 8;     // lamba LED'i
int esik = 300;    // bundan azsa karanlık

void setup() {
  pinMode(lamba, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int isik = analogRead(A0); // 0-1023
  Serial.println(isik);
  if (isik < esik) {
    digitalWrite(lamba, HIGH); // karanlık
  } else {
    digitalWrite(lamba, LOW);  // aydınlık
  }
  delay(200);
}
/* esik değeri, sınıfta Örnek 1 ile ölçülen değerlere göre değiştirilir. */
