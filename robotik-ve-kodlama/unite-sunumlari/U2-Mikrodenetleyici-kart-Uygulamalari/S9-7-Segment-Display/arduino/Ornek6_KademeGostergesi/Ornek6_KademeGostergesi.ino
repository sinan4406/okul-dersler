/* Proje 4 · Isıtıcı kademe göstergesi: potansiyometre (A0) -> kademe 0-9, kademe 7 ve üstünde nokta (dp, D9) yanar. */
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
  pinMode(9, OUTPUT);  // dp: yüksek güç uyarısı
}

void loop() {
  int ham = analogRead(A0);  // 0-1023
  // 1024 ve 10: her kademeye eşit pay düşer
  int kademe = map(ham, 0, 1024, 0, 10);
  goster(kademe);
  if (kademe >= 7) digitalWrite(9, HIGH);
  else digitalWrite(9, LOW);
  delay(50);
}

/* Bağlantı: a-g segmentleri 220 ohm dirençlerle D2-D8 pinlerine, ortak (COM) bacak GND'ye (ortak katot). */
