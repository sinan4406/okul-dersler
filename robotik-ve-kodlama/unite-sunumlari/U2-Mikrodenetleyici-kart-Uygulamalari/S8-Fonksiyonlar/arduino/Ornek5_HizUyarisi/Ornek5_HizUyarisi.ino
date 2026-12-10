/*
  Proje 3 · Hız Sınırı Uyarısı
  U2 S8 Fonksiyonlar · Robotik ve Kodlama
  Potansiyometre aracın hızını (0-150 km/sa) temsil eder. Hız 90'ı
  geçince kırmızı LED yanar ve aktif buzzer öter.
  Bağlantı: pot uçları 5V ve GND, orta bacak A0
            D8 -> 220 ohm -> kırmızı LED -> GND
            D9 -> aktif buzzer (+), buzzer (-) -> GND
*/
const int LED = 8;       // uyarı ışığı
const int BUZZER = 9;    // aktif buzzer
const int SINIR = 90;    // hız sınırı

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int hiz = hizOku();
  Serial.println(hiz);
  if (sinirAsildi(hiz)) {
    uyar();
  } else {
    sessiz();
  }
  delay(200);
}

// potu 0-150 km/sa hıza çevirir
int hizOku() {
  int ham = analogRead(A0);
  return map(ham, 0, 1023, 0, 150);
}

// sınır aşıldıysa true döndürür
boolean sinirAsildi(int h) {
  return h > SINIR;
}

void uyar() {
  digitalWrite(LED, HIGH);
  digitalWrite(BUZZER, HIGH);
}

void sessiz() {
  digitalWrite(LED, LOW);
  digitalWrite(BUZZER, LOW);
}

/*
  loop bir cümle gibi okunur: hızı oku, sınır aşıldıysa uyar, değilse sustur.
  Ek görev: 70-90 arası sarı LED (D7) ile "yaklaşıyor" kademesi;
  sinirAsildi(int h, int s) yapıp sınırı parametreyle vermek.
*/
