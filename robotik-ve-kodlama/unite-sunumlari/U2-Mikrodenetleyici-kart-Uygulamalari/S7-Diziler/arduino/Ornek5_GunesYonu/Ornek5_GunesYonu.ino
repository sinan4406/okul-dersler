/* U2 S7 · Proje 2 · Güneş Paneli Yön Testi
   LDR: 5V → LDR → A0 → 10 kΩ → GND (gerilim bölücü)
   Buton: 5V ve D2, D2 → 10 kΩ → GND (pull-down)
   4 LED (Kuzey, Doğu, Güney, Batı): D4, D5, D6, D7 → 220 Ω → LED → GND
   LDR'yi bir yöne çevir, butona bas: o yönün ışığı ölçülür ve saklanır.
   4 ölçüm bitince en aydınlık yön bulunur, yalnız onun LED'i yanar. */
const int BUTON = 2;
int ledler[4] = {4, 5, 6, 7};            // K, D, G, B LED pinleri
String yon[4] = {"Kuzey", "Dogu", "Guney", "Bati"};
int olcum[4];                            // 4 olcum buraya yazilacak
int sira = 0;                            // kacinci olcumdeyiz

void setup() {
  pinMode(BUTON, INPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(ledler[i], OUTPUT);
  }
  Serial.begin(9600);
}

void loop() {
  if (digitalRead(BUTON) == HIGH) {
    olcum[sira] = analogRead(A0);        // olcum sira. kutuya
    digitalWrite(ledler[sira], HIGH);    // o yonun LED'i yanar
    Serial.println(yon[sira] + ": " + olcum[sira]);
    sira++;                              // sonraki yone gec
    delay(400);                          // bir basis = bir olcum
  }
  if (sira == 4) {                       // 4 yon de olculdu
    int enIyi = 0;                       // sampiyon: once Kuzey
    for (int i = 1; i < 4; i++) {
      if (olcum[i] > olcum[enIyi]) {
        enIyi = i;
      }
    }
    for (int i = 0; i < 4; i++) {
      digitalWrite(ledler[i], LOW);      // butun LED'ler soner
    }
    digitalWrite(ledler[enIyi], HIGH);   // yalniz en iyi yon yanar
    Serial.println("Paneli " + yon[enIyi] + " yonune kur");
    sira = 0;                            // yeni test icin basa don
  }
}
/* Ek görev: 8 yön (KD, GD, GB, KB eklenir) için dizileri büyüt. */
