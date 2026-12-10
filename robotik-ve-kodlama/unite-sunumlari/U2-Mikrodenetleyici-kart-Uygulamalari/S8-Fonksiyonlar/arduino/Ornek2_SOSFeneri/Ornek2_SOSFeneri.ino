/*
  Proje 1 · SOS Acil Durum Feneri
  U2 S8 Fonksiyonlar · Robotik ve Kodlama
  Butona basılı tutulduğu sürece LED mors alfabesiyle SOS verir.
  Bağlantı: D8 -> 220 ohm -> beyaz LED -> GND
            Buton: 5V ile D2 arasında, D2 -> 10 kohm -> GND (pull-down)
*/
const int LED = 8;
const int BUTON = 2;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUTON, INPUT);
}

void loop() {
  if (digitalRead(BUTON) == HIGH) {
    harfS(); harfO(); harfS();
    delay(1000);
  }
}

// harfler:  S = . . .   O = - - -
void harfS() {
  kisa(); kisa(); kisa();
}
void harfO() {
  uzun(); uzun(); uzun();
}

// sinyaller
void kisa() {
  digitalWrite(LED, HIGH); delay(200);
  digitalWrite(LED, LOW);  delay(200);
}
void uzun() {
  digitalWrite(LED, HIGH); delay(600);
  digitalWrite(LED, LOW);  delay(200);
}

/*
  Fonksiyon içinden fonksiyon çağrılabilir: harfS() üç kez kisa() çağırır.
  Ek görev: aynı fonksiyonlarla "OK" (O = - - -, K = - . -) mesajı.
*/
