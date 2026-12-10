/* U2 S5 · Proje 3 · Teneffüs Zili (saat kulesi melodisi)
   Pasif buzzer: + bacak D8 → 220 Ω, − bacak GND
   Buton: bir yanı 5V, öbür yanı D2 ve 10 kΩ ile GND
   Butona basılınca 8 notalık zil melodisi bir kez çalar. */
int buzzer = 8;
int buton = 2;
int Do = 262;      // nota frekansları (Hz)
int Re = 294;
int Mi = 330;
int SolK = 196;    // kalın Sol: Sol (392) ÷ 2
int vurus = 500;   // bir notanın süresi (ms)
int es = 50;       // notalar arası sessizlik (ms)

void setup() {
  pinMode(buzzer, OUTPUT);
  pinMode(buton, INPUT);
}

void loop() {
  if (digitalRead(buton) == HIGH) {
    // 1. bölüm
    tone(buzzer, Mi);   delay(vurus);     noTone(buzzer); delay(es);
    tone(buzzer, Do);   delay(vurus);     noTone(buzzer); delay(es);
    tone(buzzer, Re);   delay(vurus);     noTone(buzzer); delay(es);
    tone(buzzer, SolK); delay(vurus * 2); noTone(buzzer); delay(es);
    // 2. bölüm
    tone(buzzer, SolK); delay(vurus);     noTone(buzzer); delay(es);
    tone(buzzer, Re);   delay(vurus);     noTone(buzzer); delay(es);
    tone(buzzer, Mi);   delay(vurus);     noTone(buzzer); delay(es);
    tone(buzzer, Do);   delay(vurus * 2); noTone(buzzer); delay(es);
  }
}
/* Her satır bir notadır: başlat · bekle · durdur · kısa sus.
   vurus küçülürse melodi hızlanır. */
