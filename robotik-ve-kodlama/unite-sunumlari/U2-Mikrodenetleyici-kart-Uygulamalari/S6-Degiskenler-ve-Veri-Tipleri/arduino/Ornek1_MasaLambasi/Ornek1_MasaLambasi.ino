/* U2 S6 · Proje 1 · Tek Tuşlu Masa Lambası
   Buton: bir yanı 5V, öbür yanı D2 ve 10 kΩ ile GND (pull-down)
   LED: D9 → 220 Ω → LED → GND
   Her basışta lamba durum değiştirir: yanıksa söner, sönükse yanar. */
const int BUTON = 2;      // buton pini (değişmez)
const int LAMBA = 9;      // LED pini (değişmez)
boolean yanik = false;    // GENEL: lamba şu an yanık mı?

void setup() {
  pinMode(BUTON, INPUT);
  pinMode(LAMBA, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (digitalRead(BUTON) == HIGH) {
    yanik = !yanik;              // durumu tersine çevir
    digitalWrite(LAMBA, yanik);  // true → yanar, false → söner
    Serial.println(yanik);       // seri ekrana 1 ya da 0
    delay(300);                  // bir basış = bir değişim
  }
}
/* Not: yanik değişkeni loop içinde tanımlansaydı her turda false olurdu;
   lamba hiçbir zaman yanık kalmazdı. Bu yüzden GENEL tanımlandı.
   Ek görev: ikinci bir buton (D3) lambayı her durumda söndürsün (yanik = false). */
