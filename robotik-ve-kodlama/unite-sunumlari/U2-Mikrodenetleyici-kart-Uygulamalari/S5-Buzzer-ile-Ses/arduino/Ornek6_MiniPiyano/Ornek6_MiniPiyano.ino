/* U2 S5 · Proje 4 · Dört Tuşlu Mini Piyano
   Pasif buzzer: + bacak D8 → 220 Ω, − bacak GND
   4 buton: D2, D3, D4, D5 (her biri 10 kΩ pull-down ile)
   Basılı tutulan tuşun notası çalar; hiçbir tuş basılı değilse susar. */
int buzzer = 8;
int Do = 262;
int Re = 294;
int Mi = 330;
int Fa = 349;

void setup() {
  pinMode(buzzer, OUTPUT);
  for (int i = 2; i <= 5; i++) pinMode(i, INPUT);
}

void loop() {
  if (digitalRead(2) == HIGH) tone(buzzer, Do);
  if (digitalRead(3) == HIGH) tone(buzzer, Re);
  if (digitalRead(4) == HIGH) tone(buzzer, Mi);
  if (digitalRead(5) == HIGH) tone(buzzer, Fa);
  // basılı tuş sayısı: her digitalRead 1 ya da 0 verir
  int basili = digitalRead(2) + digitalRead(3);
  basili = basili + digitalRead(4) + digitalRead(5);
  if (basili == 0) noTone(buzzer);   // hiçbiri basılı değil: sus
}
/* İki tuşa birden basılırsa en son if'teki nota duyulur.
   Ek görev: kitaptaki gibi 8 tuş (D3–D10) ve Do2 = 523. */
