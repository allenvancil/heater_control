#define SSR_PIN 8

String line;
volatile int duty = 0;                 // 0..100
const unsigned long windowMs = 5000;  // 10s control window

void setup() {
  pinMode(SSR_PIN, OUTPUT);
  digitalWrite(SSR_PIN, LOW);
  Serial.begin(115200);
}

void loop() {
  // --- Read "NN\n" from serial ---
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\r') continue;

    if (c == '\n') {
      int v = line.toInt();
      v = constrain(v, 0, 100);
      duty = v;
      line = "";
    } else {
      if (line.length() < 8) line += c;
    }
  }

  // --- Time-proportional control ---
  unsigned long t = millis() % windowMs;
  unsigned long onMs = (windowMs * (unsigned long)duty) / 100UL;

  digitalWrite(SSR_PIN, (t < onMs) ? HIGH : LOW);
}
