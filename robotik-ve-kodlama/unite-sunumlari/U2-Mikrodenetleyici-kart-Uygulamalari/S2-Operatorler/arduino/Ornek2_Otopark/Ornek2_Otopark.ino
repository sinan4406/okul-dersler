/*
  U2 S2 · Proje 2 · Otopark Boş Yer Sayacı
  D2 giriş butonu (araç girdi), D3 çıkış butonu (araç çıktı), ikisi de 10 kΩ pull-down.
  D8 yeşil LED: yer var · D9 kırmızı LED: otopark dolu.
  Boş yer = kapasite - araç; değiştiğinde seri port ekranına yazılır (9600 baud).
*/
int girisBtn = 2;   // araç girdi butonu
int cikisBtn = 3;   // araç çıktı butonu
int yesil = 8;      // yer var lambası
int kirmizi = 9;    // dolu lambası
int kapasite = 5;   // otoparktaki yer sayısı
int arac = 0;       // içerideki araç sayısı
int bos = 5;        // boş yer sayısı
int onceki = -1;    // son yazılan boş yer

void setup() {
  pinMode(girisBtn, INPUT);
  pinMode(cikisBtn, INPUT);
  pinMode(yesil, OUTPUT);
  pinMode(kirmizi, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (digitalRead(girisBtn) == 1) {
    if (arac < kapasite) arac++;  // yer var
    delay(300);   // bir basış = bir araç
  }
  if (digitalRead(cikisBtn) == 1) {
    if (arac > 0) arac--;   // eksiye inme
    delay(300);
  }
  bos = kapasite - arac;  // boş yeri hesapla
  // karşılaştırmanın sonucu 1 ya da 0
  digitalWrite(kirmizi, arac >= kapasite);
  digitalWrite(yesil, arac < kapasite);
  if (bos != onceki) {    // sayı değiştiyse
    Serial.print("Bos yer: ");
    Serial.println(bos);
    onceki = bos;         // yazılanı hatırla
  }
}
/*
  Ek görev: otopark yarıdan fazla doluysa (arac * 2 > kapasite) D10'daki sarı LED yansın.
*/
