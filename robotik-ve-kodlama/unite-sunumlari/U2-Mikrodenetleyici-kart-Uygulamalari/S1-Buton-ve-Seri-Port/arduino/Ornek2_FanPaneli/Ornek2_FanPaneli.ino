/*
  Proje 2 · Havalandırma Fanı AÇ / KAPAT paneli (kitap Uygulama 12'nin karşılığı)
  AÇ butonuna bir kez basıp bırakınca fan (LED) çalışmaya devam eder.
  KAPAT butonuna basınca durur. Butonu basılı tutmak gerekmez.
  Bağlantı: AÇ butonu D3, KAPAT butonu D4 (ikisi de 10 kΩ pull-down ile).
            D2 → 220 Ω → LED → GND
*/
int ac = 3;     // AÇ butonu
int kapat = 4;  // KAPAT butonu
int fan = 2;    // fanı temsil eden LED

void setup() {
  pinMode(ac, INPUT);
  pinMode(kapat, INPUT);
  pinMode(fan, OUTPUT);
}

void loop() {
  if (digitalRead(ac) == HIGH) {
    digitalWrite(fan, HIGH);
  }
  if (digitalRead(kapat) == HIGH) {
    digitalWrite(fan, LOW);
  }
  // ikisine de basılmıyorsa hiçbir satır
  // LED'e dokunmaz: LED son hâlinde kalır
}
/*
  Dene: AÇ'a basıp bırak. Sonra ikisine birden bas. Hangi if son sözü söylüyor?
*/
