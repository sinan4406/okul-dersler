/*
  Proje 2 · Klima Arıza Kodu Işığı
  U2 S8 Fonksiyonlar · Robotik ve Kodlama
  Normalde yeşil LED yanar. Bir sensör arıza bildirince kırmızı LED
  arıza kodu kadar yanıp söner (filtre tıkalı = 2, gaz az = 3).
  Bağlantı: D7 -> 220 ohm -> yeşil LED, D8 -> 220 ohm -> kırmızı LED
            D2 ve D3: buton + 10 kohm pull-down (sensör yerine)
*/
const int YESIL = 7;     // normal çalışma
const int KIRMIZI = 8;   // arıza ışığı
const int FILTRE = 2;    // filtre sensörü
const int GAZ = 3;       // gaz az sensörü

void setup() {
  pinMode(YESIL, OUTPUT);
  pinMode(KIRMIZI, OUTPUT);
  pinMode(FILTRE, INPUT);
  pinMode(GAZ, INPUT);
}

void loop() {
  digitalWrite(YESIL, HIGH);       // normal
  if (digitalRead(FILTRE) == HIGH) {
    kodGoster(2);                  // arıza 2
  }
  if (digitalRead(GAZ) == HIGH) {
    kodGoster(3);                  // arıza 3
  }
}

// kırmızıyı "kez" defa yakıp söndürür
void kodGoster(int kez) {
  digitalWrite(YESIL, LOW);
  for (int i = 0; i < kez; i++) {
    digitalWrite(KIRMIZI, HIGH);
    delay(300);
    digitalWrite(KIRMIZI, LOW);
    delay(300);
  }
  delay(1500);       // kodlar arası
}

/*
  kodGoster(2) çağrısında 2 değeri "kez" parametresine kopyalanır.
  Ek görev: 3. buton (D4) = arıza 4; kodGoster(int pin, int kez) yapıp
  arıza kodunu farklı renkte göstermek.
*/
