/*
  Proje 5 · Hasta Çağrı Sistemi
  Odadaki butona basılınca o odanın LED'i yanar ve bilgisayara mesaj gider.
  LED, buton bırakılsa da yanık kalır. Hemşire klavyeden 's' gönderince söner.
  Bağlantı: Oda 1 butonu D2, Oda 2 butonu D3 (ikisi de 10 kΩ pull-down ile).
            D8 → 220 Ω → LED1 → GND,  D9 → 220 Ω → LED2 → GND
*/
int buton1 = 2;  // Oda 1 butonu
int buton2 = 3;  // Oda 2 butonu
int led1 = 8;    // Oda 1 lambası
int led2 = 9;    // Oda 2 lambası
int gelen = 0;   // klavyeden gelen

void setup() {
  pinMode(buton1, INPUT);
  pinMode(buton2, INPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (digitalRead(buton1) == HIGH) {
    digitalWrite(led1, HIGH);
    Serial.println("Oda 1 cagiriyor!");
    delay(500);
  }
  if (digitalRead(buton2) == HIGH) {
    digitalWrite(led2, HIGH);
    Serial.println("Oda 2 cagiriyor!");
    delay(500);
  }
  if (Serial.available()) {
    gelen = Serial.read();
    if (gelen == 's') {
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      Serial.println("Cagrilar sifirlandi");
    }
  }
}
/*
  delay(500): butona basılı tutulursa mesaj saniyede 2 kez tekrarlanır.
*/
