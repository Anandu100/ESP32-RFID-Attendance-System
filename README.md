# ESP32 RFID Attendance System

##  Project Overview

The **ESP32 RFID Attendance System** is an IoT-based attendance management solution developed using the **ESP32** and **MFRC522 RFID Reader**. The system authenticates employees through RFID cards and hosts a responsive web dashboard that displays attendance information in real time over a Wi-Fi network.

This project demonstrates the integration of embedded systems, RFID technology, and web development to create a simple and efficient attendance management system.

---

## Features

- RFID-based employee authentication
- Real-time attendance marking
- Embedded web server hosted on ESP32
- Responsive web interface
- Employee information display
- Automatic attendance confirmation
- Time-based greeting
- Fast RFID card detection
- Wi-Fi connectivity

---

## Hardware Requirements

- ESP32 Development Board
- MFRC522 RFID Reader
- RFID Cards/Tags
- Breadboard
- Jumper Wires
- USB Cable

---

##  Software Requirements

- Arduino IDE
- ESP32 Board Package
- MFRC522 Library
- SPI Library
- WebServer Library
- LittleFS (Optional)

---

##  Wiring Connections

| RC522 | ESP32 |
|-------|--------|
| SDA (SS) | GPIO 5 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| RST | GPIO 22 |
| 3.3V | 3.3V |
| GND | GND |

---

##  Project Structure

```
ESP32-RFID-Attendance-System/
│
├── ESP32_RFID_Attendance_System.ino
├── employee.h
├── webpage.h
├── styles.h
├── script.h
├── secrets.h
├── data/
│   ├── emp001.jpg
│   └── emp002.jpg
└── README.md
```

---

##  Getting Started

1. Clone the repository.

```bash
git clone https://github.com/Anandu100/ESP32-RFID-Attendance-System.git
```

2. Open the project using Arduino IDE.

3. Install the required libraries:
   - MFRC522
   - ESP32 Board Package

4. Configure your Wi-Fi credentials in `secrets.h`.

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

5. Connect the ESP32 and RC522 according to the wiring table.

6. Upload the code to the ESP32.

7. Open the Serial Monitor and note the assigned IP address.

8. Open the IP address in any web browser connected to the same Wi-Fi network.

9. Scan an RFID card to authenticate an employee and record attendance.

---

##  Future Enhancements

- Employee photo display using LittleFS
- Attendance history and logs
- CSV export functionality
- Google Sheets integration
- Firebase database support
- Admin login panel
- Attendance analytics dashboard
- Email notifications
- Cloud-based attendance management

---

##  Contributing

Contributions, suggestions, and improvements are welcome. Feel free to fork this repository and submit a pull request.

---

##  License

This project is licensed under the MIT License.

---

##  Author

**Anandu**

GitHub: https://github.com/Anandu100

---

⭐ **If you found this project useful, consider giving it a star on GitHub!**
