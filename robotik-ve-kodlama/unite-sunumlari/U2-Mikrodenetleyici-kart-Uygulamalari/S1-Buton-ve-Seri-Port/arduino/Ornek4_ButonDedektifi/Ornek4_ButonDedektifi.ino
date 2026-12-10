/*
  Proje 3 · Buton Dedektifi
  Kartın butondan ne okuduğunu seri port ekranına yazar.
  Deney: 10 kΩ direnci çıkar, butona dokunma. Ekranda ne görüyorsun?
  Bağlantı: Buton bir bacağı 5V, karşı bacağı D7 + 10 kΩ ile GND.
*/
int buton = 7;
int durum = 0;   // okunan değeri saklar

void setup() {
  pinMode(buton, INPUT);
  Serial.begin(9600);
}

void loop() {
  durum = digitalRead(buton);
  Serial.print("Buton: ");
  Serial.println(durum);
  delay(200);    // saniyede 5 satır
}
/*
  Direnç takılıyken: basılı değilse 0, basılıysa 1.
  Direnç yokken (boşta giriş): 0 ve 1 rastgele karışır.
*/
