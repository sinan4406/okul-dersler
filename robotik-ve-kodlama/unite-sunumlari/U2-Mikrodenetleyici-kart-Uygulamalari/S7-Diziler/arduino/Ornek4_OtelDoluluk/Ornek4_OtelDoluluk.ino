/* U2 S7 · Örnek 4 · Otel Doluluk Tablosu (iki boyutlu dizi)
   Devre gerekmez; Seri Port Ekranı (9600 baud).
   3 kat x 4 oda: 1 = dolu, 0 = boş. dolu[kat][oda] */
int dolu[3][4] = {
  {1, 0, 1, 1},                          // 0. kat
  {0, 0, 1, 0},                          // 1. kat
  {1, 1, 1, 0}                           // 2. kat
};

void setup() {
  Serial.begin(9600);
  int bos = 0;
  for (int kat = 0; kat < 3; kat++) {    // dis dongu: satirlar
    for (int oda = 0; oda < 4; oda++) {  // ic dongu: sutunlar
      Serial.print(dolu[kat][oda]);
      Serial.print(" ");
      if (dolu[kat][oda] == 0) {
        bos++;                           // bos oda say
      }
    }
    Serial.println();                    // kat bitti, alt satira gec
  }
  Serial.print("Bos oda: ");
  Serial.println(bos);
}

void loop() {
}
/* Seri ekranda: 1 0 1 1 / 0 0 1 0 / 1 1 1 0 / Bos oda: 5 */
