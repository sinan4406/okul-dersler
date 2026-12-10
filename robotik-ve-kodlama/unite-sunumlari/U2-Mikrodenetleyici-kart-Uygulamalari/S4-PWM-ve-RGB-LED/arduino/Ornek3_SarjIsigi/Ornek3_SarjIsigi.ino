/* U2 S4 · Proje 3 · Şarj İstasyonu Durum Işığı
   Ortak katot RGB LED: uzun bacak GND
   R → D11, G → D10, B → D9 (her biri 220 Ω ile)
   Durumları sırayla gösterir: hazır, şarj, doldu, arıza. */
int R = 11;
int G = 10;
int B = 9;

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
}

void loop() {
  // HAZIR: yeşil
  digitalWrite(R, 0); digitalWrite(G, 1);
  digitalWrite(B, 0); delay(2000);
  // ŞARJ OLUYOR: mavi
  digitalWrite(R, 0); digitalWrite(G, 0);
  digitalWrite(B, 1); delay(2000);
  // DOLDU: beyaz (üçü birden)
  digitalWrite(R, 1); digitalWrite(G, 1);
  digitalWrite(B, 1); delay(2000);
  // ARIZA: kırmızı
  digitalWrite(R, 1); digitalWrite(G, 0);
  digitalWrite(B, 0); delay(2000);
}
/* Ortak anot RGB LED kullanılırsa uzun bacak 5V'a bağlanır ve
   bütün 1'ler 0, bütün 0'lar 1 yapılır (ters mantık). */
