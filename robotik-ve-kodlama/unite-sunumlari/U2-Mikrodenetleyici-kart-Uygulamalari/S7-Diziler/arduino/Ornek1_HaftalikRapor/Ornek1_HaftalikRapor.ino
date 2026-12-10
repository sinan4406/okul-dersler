/* U2 S7 · Örnek 1 · Haftalık Sıcaklık Raporu
   Devre gerekmez; sonuç Seri Port Ekranında (9600 baud) görülür.
   7 günün sıcaklığı bir int dizisinde, gün adları bir String dizisinde durur.
   Program listeyi yazar, toplamı, ortalamayı ve en sıcak günü bulur. */
int sicaklik[7] = {12, 15, 14, 9, 11, 16, 13};
String gun[7] = {"Pzt", "Sal", "Car", "Per", "Cum", "Cmt", "Paz"};

void setup() {
  Serial.begin(9600);
  int toplam = 0;
  for (int i = 0; i < 7; i++) {          // i: 0, 1, 2 ... 6
    Serial.println(gun[i] + ": " + sicaklik[i]);
    toplam = toplam + sicaklik[i];       // her gunu toplama ekle
  }
  float ort = toplam / 7.0;              // 7.0: ondalikli bolme
  int enSicak = 0;                       // sampiyon: once 0. gun
  for (int i = 1; i < 7; i++) {
    if (sicaklik[i] > sicaklik[enSicak]) {
      enSicak = i;                       // daha sicak gun bulundu
    }
  }
  Serial.print("Toplam: ");
  Serial.println(toplam);
  Serial.print("Ortalama: ");
  Serial.println(ort);
  Serial.println("En sicak gun: " + gun[enSicak]);
}

void loop() {
}
/* Seri ekranda: Pzt: 12 ... Paz: 13, Toplam: 90, Ortalama: 12.86, En sicak gun: Cmt */
