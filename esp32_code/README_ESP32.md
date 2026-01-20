# Dokumentasi ESP32 System Monitoring

## 📖 Panduan Lengkap Setup ESP32

### **1. Hardware Requirements**

**Komponen yang Diperlukan:**
- 1x ESP32 Development Board
- 1x USB Cable (Micro-USB atau USB-C sesuai board)
- Sensor ADC (optional):
  - Voltage Divider (R1=100kΩ, R2=100kΩ)
  - Baterai 3.7V-4.2V (Li-ion)
- Jumper wires
- Breadboard (optional)

**Pin ESP32 yang Digunakan:**
```
GPIO 35 (ADC1_CH7) ← Input Sensor Baterai
GPIO 34 (ADC1_CH6) ← Input Sensor Power
GND ← Ground
```

### **2. Arduino IDE Setup**

#### **Install Arduino IDE:**
1. Download dari: https://www.arduino.cc/en/software
2. Install di Windows

#### **Add ESP32 Board:**
1. Buka Arduino IDE
2. File → Preferences
3. Masukkan URL ini di "Additional Board Manager URLs":
   ```
   https://dl.espressif.com/dl/package_esp32_index.json
   ```
4. Klik OK
5. Tools → Board → Boards Manager
6. Cari "esp32" dan install oleh Espressif Systems
7. Pilih Tools → Board → ESP32 → ESP32 Dev Module

#### **Install Libraries:**
1. Sketch → Include Library → Manage Libraries
2. Search dan install:
   - **ArduinoJson** (v6.x) - untuk JSON handling
   - Lainnya built-in: WiFi, HTTPClient, Preferences

### **3. Hardware Connection**

#### **Basic Setup (tanpa external sensor):**
```
ESP32 → USB Cable → Computer
```

#### **With Voltage Sensors:**

**Baterai ADC (GPIO 35):**
```
Baterai+ ──[R1 100kΩ]──┬── GPIO 35
                       │
                    [R2 100kΩ]
                       │
                      GND
```

**Power Sensor ADC (GPIO 34):**
```
Power Source ──[Voltage Divider]── GPIO 34
```

### **4. Code Configuration**

Open `esp32_monitoring.ino` dan update konfigurasi:

```cpp
// ======================== SECTION: KONFIGURASI ========================

// Line 7-8: WiFi Configuration
const char* ssid = "YOUR_WIFI_SSID";        // Ganti dengan nama WiFi Anda
const char* password = "YOUR_WIFI_PASSWORD"; // Ganti dengan password WiFi

// Line 11: Server URL
const char* serverUrl = "http://192.168.1.100:5000/api"; // Ganti dengan IP PC Anda

// Line 12-13: Device Identifier
String deviceId = "esp32_001";      // ID unik untuk device ini
String deviceName = "Rumah Saya";   // Nama device yang akan ditampilkan

// Line 16-17: Sensor Pins (jika menggunakan sensor external)
const int ADC_BATTERY = 35;  // Pin untuk baterai
const int ADC_POWER = 34;    // Pin untuk power
```

### **5. Upload Code ke ESP32**

#### **Step by Step:**

1. **Hubungkan ESP32 dengan USB:**
   - Gunakan cable USB original atau berkualitas baik
   - Windows akan auto-install driver

2. **Setup Arduino IDE:**
   - Tools → Board → ESP32 Dev Module
   - Tools → Port → Cek COM port yang aktif
   - Tools → Upload Speed → 921600 (default)

3. **Upload Code:**
   - Buka `esp32_monitoring.ino` di Arduino IDE
   - Ctrl+U untuk upload
   - Tunggu sampai "Upload Complete"

4. **Monitor Output:**
   - Tools → Serial Monitor
   - Set Baud Rate ke 115200
   - Amati output untuk verifikasi

### **6. Testing ESP32**

#### **Serial Commands:**

Buka Serial Monitor (115200 baud) dan ketik:

| Command | Fungsi |
|---------|--------|
| `help` | Tampilkan bantuan |
| `status` | Tampilkan status device |
| `connect` | Hubungkan ke server |
| `disconnect` | Putus dari server |
| `info` | Tampilkan info chip |
| `setname:Nama Baru` | Ubah nama device |

#### **Contoh Output Serial:**
```
=== ESP32 System Monitoring ===
Initializing...
Connecting to WiFi: MyWiFi
....
✓ WiFi Connected!
IP address: 192.168.1.56

--- Sensor Data ---
Battery: 85.0%
Power: 2.50W
Voltage Battery: 3.20V

Connecting to server: http://192.168.1.100:5000/api/connect
✓ Successfully connected to server

Updating server with data:
URL: http://192.168.1.100:5000/api/device/esp32_001/update
✓ Data updated successfully
```

### **7. Troubleshooting ESP32**

#### **Problem 1: Port COM tidak terdeteksi**

**Solution:**
1. Install CH340 driver: https://github.com/MarlinFirmware/Marlin/wiki/Flashing-Firmware
2. Restart Arduino IDE
3. Check Device Manager untuk COM port

#### **Problem 2: Upload failed / No connection**

**Solution:**
- Tekan tombol "BOOT" saat upload
- Gunakan cable USB yang bagus
- Coba upload speed lebih rendah (115200)

#### **Problem 3: WiFi tidak connect**

**Check di Serial Monitor:**
```cpp
// Debug WiFi connection
// Line 82-90 di code
```

**Solusi:**
- Pastikan SSID dan password benar (case-sensitive)
- Check WiFi signal strength
- Pastikan access point tidak filter MAC address

#### **Problem 4: Server connection failed**

**Debug:**
```cpp
Serial.println(WiFi.localIP()); // Cek IP ESP32
// Ping dari PC ke IP ESP32 untuk test connection
```

**Solusi:**
- Pastikan IP server di code benar
- Cek firewall Windows
- Pastikan kedua device di WiFi yang sama
- Check backend server sedang berjalan

#### **Problem 5: Sensor ADC tidak akurat**

**Calibration:**
```cpp
// Di loop() function, tambahkan:
Serial.println("RAW ADC: " + String(analogRead(ADC_BATTERY)));

// Gunakan nilai raw untuk adjust formula
```

**Formula Adjustment:**
```cpp
// Original (line 146-149):
float voltageBattery = (rawBattery / 4095.0) * 3.3 * 2.0;

// Jika hasil tidak akurat, adjust multiplier atau offset
float voltageBattery = (rawBattery / 4095.0) * 3.3 * 2.0 + offset;
```

### **8. Production Checklist**

Sebelum production deployment:

- [ ] WiFi credentials diupdate
- [ ] Server URL diupdate ke IP yang benar
- [ ] Device ID dan Name di-customize
- [ ] Sensor sudah di-calibrate
- [ ] Power supply sudah stabil
- [ ] Code sudah tested
- [ ] Serial output tidak ada error
- [ ] Dapat connect ke server
- [ ] Data ter-update di website

### **9. Advanced Configuration**

#### **Change Update Interval:**
```cpp
// Line 24: Default 30 detik
const unsigned long UPDATE_INTERVAL = 30000; // ubah angka ini

// Contoh: 10 detik
const unsigned long UPDATE_INTERVAL = 10000;
```

#### **Add More Sensors:**
```cpp
// Di setup():
pinMode(NEW_SENSOR_PIN, INPUT);

// Di readSensors():
int newSensorValue = analogRead(NEW_SENSOR_PIN);
float newSensorVoltage = (newSensorValue / 4095.0) * 3.3;
```

#### **Custom Data Fields:**
```cpp
// Di updateServerData() function:
doc["custom_field"] = value; // Tambah field baru

// Update backend untuk handle field baru
```

### **10. Power Management (Optional)**

Untuk aplikasi low-power:

```cpp
// Add di code:
#include <esp_sleep.h>

// Di loop(), sebelum delay:
esp_sleep_enable_timer_wakeup(30000000); // 30 detik
esp_light_sleep_start();
```

---

## 📊 Data Flow Diagram

```
ESP32 (Hardware)
    ↓
[ADC Sensors] → [Analog Read]
    ↓
[JSON Serialize] → [HTTP POST]
    ↓
[Flask Server] ← [API Request]
    ↓
[Database/Memory] → [REST API]
    ↓
[Website Frontend] ← [Fetch API]
    ↓
[JavaScript DOM] → [Real-time Update]
    ↓
[User Browser] (Display)
```

---

## 🔌 Wiring Diagram

```
┌─────────────────────────┐
│     ESP32 Dev Board     │
│                         │
│  GND    ●───────────→ ●─┤ GND
│  3.3V   ●───────────→ ●─┤ 3.3V
│  GPIO35 ●────────→ ●────┤ ADC1_CH7 (Battery)
│  GPIO34 ●────────→ ●────┤ ADC1_CH6 (Power)
│  TX     ●───────────→ ●─┤ RX (USB)
│  RX     ●───────────→ ●─┤ TX (USB)
│                         │
└─────────────────────────┘
         │
         │ USB Cable
         │
    ┌────┴────┐
    │ Computer│
    └─────────┘
```

---

## ✅ Verification Checklist

Setiap kali upload code baru:

1. **Serial Monitor Output:**
   - ✓ "ESP32 System Monitoring" header
   - ✓ WiFi connection status
   - ✓ IP address ditampilkan
   - ✓ Sensor data dapat dibaca

2. **Network Connection:**
   - ✓ ESP32 dapat ping dari PC
   - ✓ Connect log muncul
   - ✓ Tidak ada error message

3. **Website:**
   - ✓ Device muncul di website
   - ✓ Status menunjukkan "🟢 Terhubung"
   - ✓ Data ter-update setiap 5 detik

---

**Last Updated:** January 17, 2026
