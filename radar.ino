// --- COD DIAGNOSTICARE ARDUINO MEGA ---
#define TRIG_PIN 11
#define ECHO_PIN 10

void setup() {
  // Pornim comunicarea cu PC-ul
  Serial.begin(115200); 
  
  // Pornim comunicarea cu ESP32
  Serial1.begin(9600);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  Serial.println("-----------------------------------");
  Serial.println("ARDUINO MEGA A PORNIT!");
  Serial.println("Verific conexiunea cu senzorul...");
  Serial.println("-----------------------------------");
}

void loop() {
  long duration;
  int distance;
  
  // 1. Declansam senzorul
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // 2. Citim ecoul (pulseIn asteapta maxim 1 secunda)
  duration = pulseIn(ECHO_PIN, HIGH);
  
  // 3. Calculam distanta
  distance = duration * 0.034 / 2;
  
  // 4. AFISAM TOT IN SERIAL MONITOR (Debug)
  Serial.print("Durata impuls: ");
  Serial.print(duration);
  Serial.print(" | Distanta calculata: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 5. Trimitem la ESP32 doar daca e valid
  if (distance > 0 && distance < 400) {
    Serial1.println(distance);
    Serial.println(" -> Trimis catre ESP32!");
  } else {
    Serial.println(" -> Eroare senzor (0 sau prea mare) - NU trimit la ESP.");
  }
  
  delay(1000);
}