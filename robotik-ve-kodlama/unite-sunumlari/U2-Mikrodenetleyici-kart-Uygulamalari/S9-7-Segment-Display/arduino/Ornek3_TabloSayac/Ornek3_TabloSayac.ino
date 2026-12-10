/* Örnek 3 · Tablo (iki boyutlu dizi) ve goster(r) fonksiyonu ile 0-9 sayıcı. */
int pin[7] = {2, 3, 4, 5, 6, 7, 8};  // a-g
int say[10][7] = {   // [rakam][segment]
  {1,1,1,1,1,1,0},  // 0
  {0,1,1,0,0,0,0},  // 1
  {1,1,0,1,1,0,1},  // 2
  {1,1,1,1,0,0,1},  // 3
  {0,1,1,0,0,1,1},  // 4
  {1,0,1,1,0,1,1},  // 5
  {1,0,1,1,1,1,1},  // 6
  {1,1,1,0,0,0,0},  // 7
  {1,1,1,1,1,1,1},  // 8
  {1,1,1,1,0,1,1}   // 9
};

// r rakamını ekranda gösterir
void goster(int r) {
  for (int s = 0; s < 7; s++) {
    digitalWrite(pin[s], say[r][s]);
  }
}

void setup() {
  for (int s = 0; s < 7; s++) {
    pinMode(pin[s], OUTPUT);
  }
}

void loop() {
  for (int r = 0; r <= 9; r++) {
    goster(r);
    delay(1000);
  }
}

/* Bağlantı: a-g segmentleri 220 ohm dirençlerle D2-D8 pinlerine, ortak (COM) bacak GND'ye (ortak katot). */
