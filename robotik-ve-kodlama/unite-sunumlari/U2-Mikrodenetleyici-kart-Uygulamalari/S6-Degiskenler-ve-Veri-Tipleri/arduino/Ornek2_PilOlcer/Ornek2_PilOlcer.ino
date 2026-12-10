/* U2 S6 · Proje 2 · Pil Ölçer (1,5 V kalem pil)
   Pil: + ucu A0'a, − ucu GND'ye. (Tinkercad'de pil yerine potansiyometre de olur.)
   LED'ler: yeşil D6, sarı D5, kırmızı D4 (her biri 220 Ω ile GND'ye)
   UYARI: A0'a en çok 5 V verilir. 9 V pil bağlamak ya da pili ters bağlamak kartı bozar. */
const int PIL = A0;       // ölçüm pini
const int YESIL = 6;      // dolu
const int SARI = 5;       // zayıf
const int KIRMIZI = 4;    // bitti
const float VREF = 5.0;   // kartın ölçüm gerilimi (volt)

void setup() {
  pinMode(YESIL, OUTPUT);
  pinMode(SARI, OUTPUT);
  pinMode(KIRMIZI, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int ham = analogRead(PIL);         // 0 … 1023
  float volt = ham * VREF / 1023;    // 0.00 … 5.00 V
  String durum = "BITTI";
  if (volt >= 1.0 && volt < 1.3) durum = "ZAYIF";
  if (volt >= 1.3) durum = "DOLU";
  digitalWrite(YESIL, volt >= 1.3);
  digitalWrite(SARI, volt >= 1.0 && volt < 1.3);
  digitalWrite(KIRMIZI, volt < 1.0);
  Serial.print(volt);                // 2 basamak: 1.43
  Serial.print(" V  ");
  Serial.println("Pil: " + durum);   // Pil: DOLU
  delay(500);
}
/* Not: "ham * 5 / 1023" yazılsaydı işlem tam sayılarla yapılır, sonuç yalnız 0, 1, 2 … gibi tam sayılar çıkardı.
   VREF bir float olduğu için işlem ondalıklı yapılır.
   Ek görev: seri bağlı iki kalem pil (3 V) ölçülsün; sınırları 2.0 ve 2.6 yap. */
