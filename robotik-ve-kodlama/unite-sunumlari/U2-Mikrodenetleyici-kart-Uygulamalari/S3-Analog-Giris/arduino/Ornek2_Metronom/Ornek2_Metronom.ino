/*
  U2 S3 · Proje 1 · Ayarlı Metronom (kitap Uyg. 21'e dayanır)
  Bağlantı: pot GND-A0-5V; LED D8 -> 220 ohm -> LED -> GND.
  Pot çevrildikçe iki tik arasındaki bekleme 100-1123 ms arasında değişir.
*/
int led = 8;                  // tik ışığı

void setup() {
  pinMode(led, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int bekle = analogRead(A0); // 0-1023 ms
  bekle = bekle + 100;        // en az 100 ms
  Serial.println(bekle);      // beklemeyi göster
  digitalWrite(led, HIGH);    // tik: kısa flaş
  delay(50);
  digitalWrite(led, LOW);
  delay(bekle);               // tempoyu pot belirler
}
/* Ek görev: dakikadaki vuruş sayısını (60000 / (bekle + 50)) seri porta yaz. */
