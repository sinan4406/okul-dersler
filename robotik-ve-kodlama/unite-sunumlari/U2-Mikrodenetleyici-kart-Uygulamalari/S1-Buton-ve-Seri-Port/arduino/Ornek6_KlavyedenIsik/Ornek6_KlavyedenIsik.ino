/*
  Proje 4 · Klavyeden Işık
  Seri port ekranından 'a' gönderince LED yanar, 'k' gönderince söner.
  Bağlantı: D8 → 220 Ω → LED → GND
*/
int led = 8;
int gelen = 0;

void setup() {
  pinMode(led, OUTPUT);
  Serial.begin(9600);
  Serial.println("a: ac, k: kapat");
}

void loop() {
  if (Serial.available()) {
    gelen = Serial.read();
    if (gelen == 'a') {
      digitalWrite(led, HIGH);
      Serial.println("Isik acik");
    }
    if (gelen == 'k') {
      digitalWrite(led, LOW);
      Serial.println("Isik kapali");
    }
  }
}
/*
  'a' tek tırnakla yazılır: a harfinin kodu (97) demektir.
*/
