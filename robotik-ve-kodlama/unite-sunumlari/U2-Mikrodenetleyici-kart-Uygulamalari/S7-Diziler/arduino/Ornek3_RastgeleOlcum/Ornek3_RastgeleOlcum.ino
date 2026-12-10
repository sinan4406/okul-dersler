/* U2 S7 · Örnek 3 · Rastgele Test Verisi
   Devre gerekmez; Seri Port Ekranı (9600 baud).
   Sensör takılı değilken programı denemek için dizi random ile doldurulur,
   sonra değerler yazdırılır, ortalaması ve en büyüğü bulunur. */
int olcum[10];                           // 10 kutu, degerler sonra gelecek

void setup() {
  Serial.begin(9600);
}

void loop() {
  int toplam = 0;
  for (int i = 0; i < 10; i++) {
    olcum[i] = random(0, 100);           // 0-99 arasi rastgele deger
    Serial.print(olcum[i]);
    Serial.print(" ");
    toplam = toplam + olcum[i];
  }
  Serial.println();                      // satir sonu
  Serial.print("Ortalama: ");
  Serial.println(toplam / 10.0);
  delay(2000);
}
/* Her 2 saniyede yeni 10 sayı ve ortalaması yazılır. */
