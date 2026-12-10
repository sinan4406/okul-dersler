/* U2 S4 · Proje 1 · Okuma Lambası Dimmeri
   Potansiyometre: sol GND, orta A0, sağ 5V
   LED: D9 (~) → 220 Ω → LED uzun bacak, kısa bacak GND
   Pot çevrilince LED'in parlaklığı değişir (PWM). */
int lamba = 9;            // ~ işaretli pin

void setup() {
  pinMode(lamba, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int pot = analogRead(A0);       // 0–1023
  int parlak = map(pot, 0, 1023, 0, 255);
  analogWrite(lamba, parlak);     // 0–255
  Serial.print("Pot: ");
  Serial.print(pot);
  Serial.print("  Parlaklik: ");
  Serial.println(parlak);
  delay(100);
}
/* Not: map yazılmazsa analogWrite'a 1023'e kadar sayı gider;
   255'ten büyük sayılarda parlaklık bozulur (sık hata). */
