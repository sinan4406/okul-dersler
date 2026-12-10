/*
  Örnek 1 · SOS ışığı (fonksiyonlu)
  U2 S8 Fonksiyonlar · Robotik ve Kodlama
  D8'deki LED mors alfabesiyle SOS verir:  . . .  - - -  . . .
  Bağlantı: D8 -> 220 ohm -> LED uzun bacak; kısa bacak -> GND
*/
const int LED = 8;

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  kisa(); kisa(); kisa();   // S
  uzun(); uzun(); uzun();   // O
  kisa(); kisa(); kisa();   // S
  delay(2000);              // sözcük arası
}

// kısa sinyal: 200 ms yanar
void kisa() {
  digitalWrite(LED, HIGH);
  delay(200);
  digitalWrite(LED, LOW);
  delay(200);
}

// uzun sinyal: 600 ms yanar
void uzun() {
  digitalWrite(LED, HIGH);
  delay(600);
  digitalWrite(LED, LOW);
  delay(200);
}

/*
  Fonksiyonlar loop'un DIŞINA yazılır. Arduino IDE, loop'tan sonra yazılan
  fonksiyonları da tanır. Kısa sinyalin süresini değiştirmek için yalnız
  kisa() içindeki 200'ü değiştirmek yeter.
*/
