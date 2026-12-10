/* Proje 3 · Kargo şubesi sıra numaratörü: D9 SIRADAKİ (+1), D10 GERİ AL (-1). Butonlarda 10 kohm pull-down. */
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

int i = 0;  // ekrandaki sıra numarası

void setup() {
  for (int s = 0; s < 7; s++) {
    pinMode(pin[s], OUTPUT);
  }
  pinMode(9, INPUT);   // SIRADAKİ butonu
  pinMode(10, INPUT);  // GERİ AL butonu
}

void loop() {
  goster(i);
  if (digitalRead(9) == 1) {   // SIRADAKİ
    i++;
    if (i > 9) i = 0;
    delay(300);  // bir basış = bir adım
  }
  if (digitalRead(10) == 1) {  // GERİ AL
    i--;
    if (i < 0) i = 9;
    delay(300);
  }
}

/* Bağlantı: a-g segmentleri 220 ohm dirençlerle D2-D8 pinlerine, ortak (COM) bacak GND'ye (ortak katot). */
