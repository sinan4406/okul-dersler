/* U2 S4 · Proje 4 · Sahne Işığı Mikseri
   3 potansiyometre: orta bacaklar A0 (R), A1 (G), A2 (B)
   Ortak katot RGB LED: R → D11, G → D10, B → D9 (220 Ω)
   Her pot bir rengin parlaklığını ayarlar. */
int R = 11;
int G = 10;
int B = 9;

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int r = map(analogRead(A0), 0, 1023, 0, 255);
  int g = map(analogRead(A1), 0, 1023, 0, 255);
  int b = map(analogRead(A2), 0, 1023, 0, 255);
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
  Serial.print(r); Serial.print(" ");
  Serial.print(g); Serial.print(" ");
  Serial.println(b);   // ışık masası
  delay(100);
}
/* map(analogRead(A0), ...): önce okunur, okunan sayı
   hemen map'e verilir; ayrı değişken gerekmez. */
