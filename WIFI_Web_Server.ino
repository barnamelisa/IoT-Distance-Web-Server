// --- COD PENTRU WIFI_Web_Serrver.ino (ESP32) ---
// Acest cod se pune pe placa ESP32

#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

// --- MODIFICA AICI CU RETEAUA TA ---
const char* ssid = "DIGI_ffff88";
const char* password = "55f97777";

WebServer server(80);

void setup() {
  Serial.begin(115200); // Debug pe USB
  
  // AICI E SECRETUL: Ascultam datele pe pinii 16 (RX) si 17 (TX)
  // Baud rate trebuie sa fie 115200, la fel ca pe Mega
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  // Pornim sistemul de fisiere
  if(!LittleFS.begin(true)){ 
    Serial.println("Eroare LittleFS"); 
    return; 
  }

  // Conectare la WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
  }
  
  // Afisare IP in consola (ca sa stii unde intri cu telefonul)
  Serial.println("");
  Serial.print("Conectat! IP-ul tau este: ");
  Serial.println(WiFi.localIP()); 

  // --- RUTA 1: Pagina Principala (Citire fisier) ---
  server.on("/", []() {
    File file = LittleFS.open("/log.txt", "r");
    if (file) { 
      server.streamFile(file, "text/plain"); 
      file.close(); 
    } else { 
      server.send(200, "text/plain", "Astept date de la Mega..."); 
    }
  });

  // --- RUTA 2: Stergere log (/clear) ---
  server.on("/clear", []() {
    LittleFS.remove("/log.txt");
    server.send(200, "text/plain", "Istoric sters!");
  });
  
  server.begin();
}

void loop() {
  server.handleClient();

  // Daca primim ceva de la Mega prin firul conectat la Pin 16
  if (Serial2.available()) {
    String data = Serial2.readStringUntil('\n');
    data.trim(); // Curatam spatiile
    
    if (data.length() > 0) {
      // Deschidem fisierul si adaugam noua linie
      File file = LittleFS.open("/log.txt", "a");
      file.print("Distanta: " + data + " cm\n");
      file.close();
    }
  }
}