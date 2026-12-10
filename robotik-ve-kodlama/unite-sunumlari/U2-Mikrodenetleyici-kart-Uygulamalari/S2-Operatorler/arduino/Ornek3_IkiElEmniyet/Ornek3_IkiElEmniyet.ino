/*
  U2 S2 · Proje 3 · İki El Emniyet Kumandası (pres makinesi modeli)
  D2 sol el butonu, D3 sağ el butonu (10 kΩ pull-down).
  D8 sarı LED: pres çalışıyor (motorun yerine) · D9 kırmızı LED: tek el uyarısı.
  Pres yalnız İKİ buton birlikte basılıyken çalışır.
*/
int solBtn = 2;    // sol el butonu
int sagBtn = 3;    // sağ el butonu
int pres = 8;      // sarı: pres çalışıyor
int uyari = 9;     // kırmızı: tek el uyarısı

void setup() {
  pinMode(solBtn, INPUT);
  pinMode(sagBtn, INPUT);
  pinMode(pres, OUTPUT);
  pinMode(uyari, OUTPUT);
}

void loop() {
  int sol = digitalRead(solBtn);       // 1: sol el basıyor
  int sag = digitalRead(sagBtn);       // 1: sağ el basıyor
  int ikisi = (sol == 1 && sag == 1);  // iki el birden mi?
  int biri = (sol == 1 || sag == 1);   // en az bir el mi?
  digitalWrite(pres, ikisi);           // yalnız iki elle çalış
  digitalWrite(uyari, biri && !ikisi); // tek el varsa uyar
}
/*
  Ek görev: D4'e ACİL DUR butonu ekle; basılıysa pres hiç çalışmasın:
  int ikisi = (sol == 1 && sag == 1 && acil == 0);
*/
