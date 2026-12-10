/* U2 S7 · Proje 3 · Akvaryum Gün Döngüsü (iki boyutlu dizi)
   RGB LED (ortak katot): R → D11, G → D10, B → D9 (her biri 220 Ω), ortak bacak → GND
   Buton: 5V ve D2, D2 → 10 kΩ → GND (pull-down)
   Her basışta sıradaki moda geçer: Sabah → Öğle → Akşam → Gece → Sabah ...
   Renkler tabloda: her satır bir mod, her sütun bir renk (R, G, B). */
const int BUTON = 2;
int renkPin[3] = {11, 10, 9};            // R, G, B bacaklari
int renk[4][3] = {
  {255, 140, 40},                        // 0 Sabah: sicak turuncu
  {255, 255, 255},                       // 1 Ogle: beyaz
  {255, 40, 0},                          // 2 Aksam: kizil
  {0, 0, 60}                             // 3 Gece: los mavi
};
String mod[4] = {"Sabah", "Ogle", "Aksam", "Gece"};
int m = 0;                               // su anki mod = satir no

void setup() {
  pinMode(BUTON, INPUT);
  for (int k = 0; k < 3; k++) {
    pinMode(renkPin[k], OUTPUT);
  }
  Serial.begin(9600);
}

void loop() {
  for (int k = 0; k < 3; k++) {
    analogWrite(renkPin[k], renk[m][k]); // m. satir, k. sutun
  }
  if (digitalRead(BUTON) == HIGH) {
    m++;                                 // sonraki mod
    if (m > 3) {
      m = 0;                             // Gece'den sonra Sabah
    }
    Serial.println(mod[m]);
    delay(400);                          // bir basis = bir mod
  }
}
/* Ek görev: 5. mod "Ay isigi" ekle (renk[5][3], mod[5], m > 4). */
