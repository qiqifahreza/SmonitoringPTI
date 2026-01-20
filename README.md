# ESP32 System Monitoring - Dokumentasi Lengkap

## 📋 Daftar Isi
1. [Ringkasan Proyek](#ringkasan-proyek)
2. [Struktur Folder](#struktur-folder)
3. [Instalasi dan Setup](#instalasi-dan-setup)
4. [Menggunakan Website](#menggunakan-website)
5. [Setup ESP32](#setup-esp32)
6. [API Documentation](#api-documentation)
7. [Troubleshooting](#troubleshooting)

---

## 🎯 Ringkasan Proyek

**ESP32 System Monitoring** adalah aplikasi web yang memungkinkan Anda untuk:
- ✅ Memantau status baterai ESP32
- ✅ Melihat rata-rata penghasilan listrik
- ✅ Mengetahui versi ESP32 yang digunakan
- ✅ Menghubungkan dan mengelola multiple ESP32 devices
- ✅ Real-time data monitoring dengan update otomatis

**Teknologi yang digunakan:**
- **Backend:** Python Flask dengan REST API
- **Frontend:** HTML5, CSS3, JavaScript Vanilla
- **Hardware:** ESP32 dengan sensor ADC
- **Komunikasi:** HTTP/REST API

---

## 📂 Struktur Folder

```
SystemMonitoring/
├── backend/
│   ├── app.py              # Flask server utama
│   └── requirements.txt     # Dependencies Python
│
├── frontend/
│   ├── index.html          # Halaman utama
│   ├── style.css           # Styling
│   ├── script.js           # JavaScript logic
│   └── assets/             # (opsional) Gambar, icon, dll
│
├── esp32_code/
│   ├── esp32_monitoring.ino # Code ESP32 utama
│   └── README_ESP32.md      # Dokumentasi ESP32
│
└── README.md               # File ini
```

---

## 🚀 Instalasi dan Setup

### **Prerequisite (Persyaratan)**
1. Python 3.8+ installed
2. Node.js (optional, hanya jika ingin live server)
3. WiFi access point
4. ESP32 board
5. USB cable untuk ESP32

### **Step 1: Setup Backend**

1. Buka terminal PowerShell di folder `backend`:
```powershell
cd C:\Users\LENOVO LOQ 15TRX9\Documents\Kuliah\Pemrograman1\MyProjectTest\SystemMonitoring\backend
```

2. Buat virtual environment:
```powershell
python -m venv venv
```

3. Aktifkan virtual environment:
```powershell
.\venv\Scripts\Activate
```

4. Install dependencies:
```powershell
pip install -r requirements.txt
```

5. Jalankan Flask server:
```powershell
python app.py
```

Server akan berjalan di `http://localhost:5000`

### **Step 2: Setup Frontend**

1. Buka folder `frontend` menggunakan Live Server atau Simple Server:

**Cara 1 - Menggunakan Python SimpleHTTPServer:**
```powershell
cd C:\Users\LENOVO LOQ 15TRX9\Documents\Kuliah\Pemrograman1\MyProjectTest\SystemMonitoring\frontend

python -m http.server 8000
```

Akses website di: `http://localhost:8000`

**Cara 2 - Menggunakan VS Code Live Server:**
- Install extension "Live Server" di VS Code
- Klik kanan pada `index.html` → "Open with Live Server"

### **Step 3: Konfigurasi API URL**

Buka file `frontend/script.js` dan pastikan API_URL sesuai:
```javascript
const API_URL = 'http://localhost:5000/api';
```

---

## 🌐 Menggunakan Website

### **Interface Utama:**

1. **Header (Judul)**
   - Menampilkan "ESP32 System Monitoring"
   - Tagline deskriptif

2. **Connection Panel**
   - **Device ID:** ID unik untuk ESP32 (misal: `esp32_001`)
   - **Nama Device:** Nama yang dapat Anda customisasi (misal: `Rumah Saya`)
   - **Alamat IP ESP32:** IP address ESP32 di jaringan Anda
   - Tombol "Hubungkan" untuk menambah device baru

3. **Device Card (Setiap Device Menampilkan):**
   - 🟢/🔴 Status koneksi
   - ⚡ **Status Baterai:** Persentase baterai dengan progress bar
   - 🔌 **Rata-rata Penghasilan Listrik:** Daya listrik dalam Watt
   - 📦 **Versi ESP32:** Informasi versi yang digunakan
   - 🌐 **Alamat IP:** IP address device
   - ⏱️ **Update Terakhir:** Timestamp update terakhir
   - Tombol "Detail" untuk melihat info lengkap
   - Tombol "Putus" untuk disconnect

4. **Modal Detail**
   - Menampilkan informasi lengkap device
   - Dapat dibuka dengan klik tombol "Detail"

### **Features:**
- ✅ Real-time monitoring setiap 5 detik
- ✅ Multiple device support
- ✅ Status indikator visual dengan warna
- ✅ Responsive design (mobile-friendly)
- ✅ Auto-refresh data

---

## 🔧 Setup ESP32

### **Library yang Diperlukan:**
Di Arduino IDE, install library berikut (Sketch → Include Library → Manage Libraries):
1. **ArduinoJson** (oleh Benoit Blanchon) - v6.x
2. **WiFi** (built-in)
3. **HTTPClient** (built-in)
4. **Preferences** (built-in)

### **Konfigurasi Hardwre:**

**Pin Configuration:**
```
ADC1_CH7 (GPIO 35) ← Sensor Baterai
ADC1_CH6 (GPIO 34) ← Sensor Power
GND ← Ground
3.3V ← Voltage divider
```

**Voltage Divider untuk Baterai (Optional):**
- Gunakan resistor 100k untuk R1 dan R2
- Hubungkan baterai ke R1, output ke GPIO 35

### **Konfigurasi WiFi dan Server:**

Buka `esp32_monitoring.ino` dan ubah:

```cpp
// Line 7-8: Ganti dengan WiFi Anda
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// Line 11: Ganti dengan IP PC Anda
const char* serverUrl = "http://192.168.1.X:5000/api";

// Line 12-13: Device identifier
String deviceId = "esp32_001";
String deviceName = "Rumah Saya";
```

### **Upload ke ESP32:**
1. Hubungkan ESP32 dengan USB
2. Pilih Board: Tools → Board → ESP32 → ESP32 Dev Module
3. Pilih COM Port yang sesuai
4. Klik Upload (Ctrl+U)
5. Monitor output di Serial Monitor (115200 baud)

### **Serial Commands (Bonus):**
Buka Serial Monitor dan ketik:
```
connect       - Hubungkan ke server
disconnect    - Putus dari server
status        - Tampilkan status device
setname:NAME  - Ubah nama device
info          - Tampilkan info chip ESP32
help          - Tampilkan bantuan
```

---

## 📡 API Documentation

### **Base URL:**
```
http://localhost:5000/api
```

### **Endpoints:**

#### **1. Connect Device**
```
POST /connect
Content-Type: application/json

Request Body:
{
  "device_id": "esp32_001",
  "device_name": "Rumah Saya",
  "ip_address": "192.168.1.100"
}

Response (200):
{
  "status": "success",
  "message": "Device esp32_001 berhasil terhubung",
  "device": {
    "device_id": "esp32_001",
    "device_name": "Rumah Saya",
    "battery_percentage": 85,
    "average_power": 2.5,
    "esp32_version": "IDF v4.4.3",
    "is_connected": true,
    "last_update": "2026-01-17T10:30:45.123456",
    "ip_address": "192.168.1.100"
  }
}
```

#### **2. Get All Devices**
```
GET /devices

Response (200):
{
  "status": "success",
  "count": 2,
  "devices": [...]
}
```

#### **3. Get Device**
```
GET /device/{device_id}

Response (200):
{
  "status": "success",
  "device": {...}
}
```

#### **4. Update Device Data**
```
POST /device/{device_id}/update
Content-Type: application/json

Request Body:
{
  "battery_percentage": 75,
  "average_power": 3.2,
  "esp32_version": "IDF v4.4.3"
}

Response (200):
{
  "status": "success",
  "device": {...}
}
```

#### **5. Disconnect Device**
```
POST /disconnect/{device_id}

Response (200):
{
  "status": "success",
  "message": "Device esp32_001 berhasil diputuskan"
}
```

#### **6. Health Check**
```
GET /health

Response (200):
{
  "status": "success",
  "message": "Server berjalan dengan baik",
  "timestamp": "2026-01-17T10:30:45.123456"
}
```

---

## 🔍 Troubleshooting

### **Backend Issues:**

**Q: Port 5000 sudah digunakan**
```powershell
# Cari aplikasi yang menggunakan port 5000
netstat -ano | findstr :5000

# Ubah port di app.py
# Ganti line: app.run(debug=True, host='0.0.0.0', port=5000)
# Menjadi: app.run(debug=True, host='0.0.0.0', port=5001)
```

**Q: CORS error**
- Pastikan Flask-CORS sudah installed: `pip install flask-cors`
- Check API_URL di script.js sesuai dengan backend URL

### **Frontend Issues:**

**Q: Cannot connect to ESP32**
- Pastikan IP address ESP32 benar
- Cek apakah ESP32 sudah terhubung ke WiFi yang sama
- Lihat Serial Monitor ESP32 untuk melihat error messages

**Q: Data tidak ter-update**
- Check browser console (F12) untuk melihat error
- Pastikan backend server sedang berjalan
- Cek network tab untuk melihat API responses

### **ESP32 Issues:**

**Q: ESP32 tidak bisa connect ke WiFi**
- Periksa SSID dan password di code
- Pastikan WiFi access point tersedia dan aktif
- Check serial output untuk debugging

**Q: Tidak bisa baca sensor ADC**
- Pastikan kabel sensor terhubung dengan benar
- Gunakan voltage divider untuk voltage > 3.3V
- Test dengan `Serial.println(analogRead(ADC_BATTERY))`

**Q: Server connection failed**
- Pastikan backend server berjalan
- Check IP address server di code ESP32
- Pastikan firewall tidak memblokir port 5000

---

## 📝 Catatan Penting

1. **Keamanan:**
   - Jangan share API key atau credentials
   - Gunakan HTTPS untuk production
   - Implementasikan authentication

2. **Performance:**
   - Update interval default: 30 detik (dapat diubah)
   - Frontend refresh: 5 detik
   - Adjust sesuai kebutuhan

3. **Expansion Ideas:**
   - Add dashboard dengan chart/graph
   - Implement database untuk historical data
   - Add alert/notification system
   - Multi-user support
   - Mobile app

---

## 📞 Support

Jika ada pertanyaan atau issue, silakan:
1. Check troubleshooting section
2. Review code comments
3. Check serial output untuk debugging

**Happy Monitoring! ⚡**
