# ESP32 Ultrasonic Web Logger 📡

Un sistem IoT complet pentru monitorizarea distanței, care achiziționează date folosind Arduino Mega și le stochează persistent pe un server web ESP32.

## 📋 Cerința Proiectului
Acest proiect a fost dezvoltat pentru a respecta următoarea cerință universitară:
> *"Pe platforma Arduino sa se dezvolte o aplicatie server care achizitioneaza date si le stocheaza in fisier in vederea vizualizarii acestora de pe Internet."*

## ⚙️ Arhitectura Sistemului

Sistemul este compus din două module interconectate prin protocolul Serial (UART):

1.  **Modulul de Achiziție (Arduino Mega):**
    * Citește datele de la senzorul ultrasonic HC-SR04.
    * Validează datele (filtrează erorile sau distanțele negative).
    * Trimite datele procesate către server prin Serial1.

2.  **Modulul Server & Stocare (ESP32):**
    * Primește datele de la Arduino Mega.
    * **STOCARE:** Salvează fiecare citire într-un fișier non-volatil (`/log.txt`) folosind sistemul de fișiere **LittleFS**. Datele se păstrează chiar dacă sistemul este scos din priză.
    * **VIZUALIZARE:** Găzduiește un Web Server care permite vizualizarea istoricului de măsurători de pe orice dispozitiv conectat la aceeași rețea Wi-Fi.

## 🔌 Schema de Conectare (Hardware)

### 1. Senzor HC-SR04 -> Arduino Mega
| Pin Senzor | Pin Arduino Mega |
| :--- | :--- |
| VCC | 5V |
| GND | GND |
| Trig | **Pin 11** |
| Echo | **Pin 10** |

### 2. Arduino Mega -> ESP32 (Comunicare UART)
Comunicarea se face la viteza de **9600 baud**.

| Arduino Mega (TX/RX) | ESP32 (RX/TX) | Funcție |
| :--- | :--- | :--- |
| **Pin 18 (TX1)** | **Pin 16 (RX2)** | Mega trimite date -> ESP primește |
| **Pin 19 (RX1)** | **Pin 17 (TX2)** | (Opțional) ESP trimite date -> Mega |
| **GND** | **GND** | **OBLIGATORIU: Masă comună** |

---

## 💻 Instalare și Utilizare

### Pasul 1: Configurare Software
Ai nevoie de Arduino IDE cu pachetul de plăci ESP32 instalat.

### Pasul 2: Încărcarea Codului
1.  **Arduino Mega:**
    * Deschide fișierul `radar.ino`.
    * Selectează placa: *Arduino Mega or Mega 2560*.
    * Dă Upload.
2.  **ESP32:**
    * Deschide fișierul `WIFI_Web_Serrver.ino`.
    * Editează variabilele `ssid` și `password` cu datele rețelei tale Wi-Fi.
    * Selectează placa: *DOIT ESP32 DEVKIT V1* (sau similar).
    * Dă Upload. (Dacă primești eroare, scoate temporar firele RX/TX).

### Pasul 3: Rulare
1.  Conectează firele conform schemei de mai sus.
2.  Alimentează Arduino Mega (ESP32 va fi alimentat prin pinii 5V/GND sau separat prin USB).
3.  Află IP-ul ESP32 (folosind Serial Monitor la pornire sau o aplicație de scanare rețea gen Fing).

### Pasul 4: Interfața Web
Deschide un browser și accesează IP-ul (exemplu: `http://192.168.1.10`).

* **Vizualizare:** Pagina principală afișează conținutul fișierului `log.txt` (Istoricul măsurătorilor).
* **Ștergere Istoric:** Accesează `http://192.168.1.10/clear` pentru a șterge fișierul de log și a începe o sesiune nouă.

---

## 📂 Structura Fișierelor
* `/radar.ino` - Codul sursă pentru Arduino Mega (Driver Senzor).
* `/WIFI_Web_Serrver.ino` - Codul sursă pentru ESP32 (Web Server + LittleFS).
* `README.md` 

## 🛠 Tehnologii Folosite
* C++ / Arduino
* ESP32 WebServer Library
* LittleFS (File System pentru memoria Flash)
* UART Communication (Serial)

## 👨‍💻 Autor
Proiect realizat pentru Facultate.