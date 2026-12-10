/* U2 S6 · Proje 3 · Adım Sayar Bileklik
   Buton (adım sensörü yerine): bir yanı 5V, öbür yanı D2 ve 10 kΩ ile GND
   Yeşil LED (hedef): D8 → 220 Ω → LED → GND
   Her basış bir adım sayılır; hedefe ulaşınca yeşil LED yanar. */
const int SENSOR = 2;         // adım sensörü (buton)
const int HEDEF_LED = 8;      // hedef ışığı
const long HEDEF = 10000;     // günlük hedef adım
const float ADIM_BOYU = 0.7;  // bir adım ≈ 0,7 metre
long adim = 0;                // GENEL: turlar boyunca birikir

void setup() {
  pinMode(SENSOR, INPUT);
  pinMode(HEDEF_LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (digitalRead(SENSOR) == HIGH) {
    adim++;                              // bir adım daha
    float km = adim * ADIM_BOYU / 1000;  // metre → km
    Serial.print(adim);
    Serial.print(" adim  ");
    Serial.print(km);
    Serial.println(" km");
    delay(250);                          // bir basış = bir adım
  }
  digitalWrite(HEDEF_LED, adim >= HEDEF);  // hedefe ulaşıldı mı?
}
/* Not: Denemek için HEDEF'i geçici olarak 20 yapın.
   adim int olsaydı 32 767'den sonra −32 768'e düşerdi (taşma).
   Ek görev: her 1000 adımda bir seri ekrana "Tebrikler!" yazılsın (adim % 1000 == 0). */
