/*
  Örnek 4 · Celsius -> Fahrenheit çevirici (değer döndüren fonksiyon)
  U2 S8 Fonksiyonlar · Robotik ve Kodlama
  Devre gerekmez; sonuçlar seri port ekranında (9600 baud) görünür.
*/
void setup() {
  Serial.begin(9600);
  for (int c = 0; c <= 40; c += 10) {
    float f = fahrenheit(c);
    Serial.print(c);
    Serial.print(" C = ");
    Serial.print(f);
    Serial.println(" F");
  }
}

void loop() {
}

// Celsius'u Fahrenheit'a çevirir, sonucu geri verir
float fahrenheit(float c) {
  return c * 1.8 + 32;
}

/*
  Beklenen çıktı:
  0 C = 32.00 F
  10 C = 50.00 F
  20 C = 68.00 F
  30 C = 86.00 F
  40 C = 104.00 F
*/
