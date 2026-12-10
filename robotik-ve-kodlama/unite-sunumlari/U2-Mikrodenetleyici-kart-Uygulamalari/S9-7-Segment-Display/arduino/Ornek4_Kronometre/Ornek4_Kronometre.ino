/* Proje 2 · Kronometre / zamanlayıcı birler hanesi: D9 anahtarı 1 iken ileri, 0 iken geri sayar. */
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

int i = 0;  // ekrandaki rakam

void setup() {
  for (int s = 0; s < 7; s++) {
    pinMode(pin[s], OUTPUT);
  }
  pinMode(9, INPUT);  // yön anahtarı
}

void loop() {
  goster(i);
  delay(1000);
  int yon = digitalRead(9); // 1 ileri 0 geri
  if (yon == 1) i++;
  else i--;
  if (i > 9) i = 0;  // 9'dan sonra 0
  if (i < 0) i = 9;  // 0'dan önce 9
}

/* Bağlantı: a-g segmentleri 220 ohm dirençlerle D2-D8 pinlerine, ortak (COM) bacak GND'ye (ortak katot). */
