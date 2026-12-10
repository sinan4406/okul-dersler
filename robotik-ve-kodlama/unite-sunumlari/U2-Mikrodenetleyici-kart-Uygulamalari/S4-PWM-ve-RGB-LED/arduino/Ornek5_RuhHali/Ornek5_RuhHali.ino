/* U2 S4 · Proje 5 · Ruh Hali Lambası
   Ortak katot RGB LED: R → D11, G → D10, B → D9 (220 Ω)
   Her 2 saniyede bir rastgele renk seçer. */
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
  int r = random(0, 256);   // 0 … 255
  int g = random(0, 256);
  int b = random(0, 256);
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
  Serial.print("Renk: ");
  Serial.print(r); Serial.print(", ");
  Serial.print(g); Serial.print(", ");
  Serial.println(b);
  delay(2000);
}
/* random(alt, ust): alt dahil, ust HARİÇ sayı verir.
   255'e ulaşmak için ust = 256 yazılır. */
