/* U2 S4 · Proje 6 · Gökkuşağı Akıllı Ampul
   Ortak katot RGB LED: R → D11, G → D10, B → D9 (220 Ω)
   Kırmızı → yeşil → mavi → kırmızı yumuşak geçiş. */
int R = 11;
int G = 10;
int B = 9;

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
}

void loop() {
  for (int i = 0; i <= 255; i++) { // K→Y
    analogWrite(R, 255 - i);
    analogWrite(G, i);
    delay(10);
  }
  for (int i = 0; i <= 255; i++) { // Y→M
    analogWrite(G, 255 - i);
    analogWrite(B, i);
    delay(10);
  }
  for (int i = 0; i <= 255; i++) { // M→K
    analogWrite(B, 255 - i);
    analogWrite(R, i);
    delay(10);
  }
}
/* Bir tur: 3 × 256 × 10 ms ≈ 7,7 saniye. */
