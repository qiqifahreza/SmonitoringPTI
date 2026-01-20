# Quick Start Guide - ESP32 System Monitoring

## ⚡ Setup dalam 5 Menit

### **Step 1: Start Backend (Terminal 1)**

```powershell
cd C:\Users\LENOVO LOQ 15TRX9\Documents\Kuliah\Pemrograman1\MyProjectTest\SystemMonitoring\backend

# Jika pertama kali:
python -m venv venv
.\venv\Scripts\Activate
pip install -r requirements.txt

# Run server:
python app.py
```

**Expected Output:**
```
 * Serving Flask app 'app'
 * Debug mode: on
 * Running on http://0.0.0.0:5000
```

### **Step 2: Start Frontend (Terminal 2)**

```powershell
cd C:\Users\LENOVO LOQ 15TRX9\Documents\Kuliah\Pemrograman1\MyProjectTest\SystemMonitoring\frontend

python -m http.server 8000
```

**Expected Output:**
```
Serving HTTP on 0.0.0.0 port 8000 (http://0.0.0.0:8000/) ...
```

### **Step 3: Buka Website**

Buka browser, masuk ke: http://localhost:8000

Anda akan melihat:
- ✅ Header "ESP32 System Monitoring"
- ✅ Form untuk connect device
- ✅ Empty state karena belum ada device

### **Step 4: Test dengan Mock Device (Optional)**

Buka Developer Console (F12) di browser dan ketik:

```javascript
// Simulasi connect device
fetch('http://localhost:5000/api/connect', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({
        device_id: 'esp32_test_001',
        device_name: 'Test Device',
        ip_address: '192.168.1.100'
    })
}).then(r => r.json()).then(d => console.log(d))
```

Sekarang device akan muncul di website!

---

## 📱 Interface Walkthrough

### **1. Connection Panel**
```
🔗 Hubungkan ESP32
┌─────────────────────────┐
│ Device ID:              │
│ [esp32_001           ] │
│                         │
│ Nama Device:            │
│ [Rumah Saya          ] │
│                         │
│ Alamat IP ESP32:        │
│ [192.168.1.100       ] │
│                         │
│  [Hubungkan]            │
└─────────────────────────┘
```

### **2. Device Card (After Connection)**
```
┌─────────────────────────┐
│ Rumah Saya      🟢 Terhubung
│ ID: esp32_001           │
├─────────────────────────┤
│ ⚡ Status Baterai  85%  │
│ ████████░░░░░░░░░░░░░ │
│                         │
│ 🔌 Penghasilan Listrik  │
│    2.5 W                │
│                         │
│ 📦 Versi ESP32          │
│    IDF v4.4.3           │
│                         │
│ 🌐 Alamat IP            │
│    192.168.1.100        │
│                         │
│ ⏱️ Update Terakhir      │
│    17/01/2026 10:30     │
├─────────────────────────┤
│ [Detail] [Putus]        │
└─────────────────────────┘
```

### **3. Detail Modal (Click Detail)**
```
┌──────── Detail Device ──────┐
│ Rumah Saya                  │
├─────────────────────────────┤
│ Device ID:  esp32_001       │
│ Nama:       Rumah Saya      │
│ Status:     🟢 Terhubung    │
│ IP:         192.168.1.100   │
│ Baterai:    85%             │
│ Power:      2.5 W           │
│ Versi:      IDF v4.4.3      │
│ Update:     17/01/2026...   │
└─────────────────────────────┘
```

---

## 🔌 ESP32 Setup (Manual)

### **Untuk Real ESP32:**

1. **Persiapan Hardware:**
   - Hubungkan ESP32 ke PC dengan USB cable
   - Cek COM port di Device Manager

2. **Update Code:**
   - Open `esp32_code/esp32_monitoring.ino`
   - Ubah line 7-8 (WiFi credentials):
     ```cpp
     const char* ssid = "YOUR_WIFI_SSID";
     const char* password = "YOUR_PASSWORD";
     ```
   - Ubah line 11 (Server URL):
     ```cpp
     const char* serverUrl = "http://YOUR_PC_IP:5000/api";
     ```
   - Cari IP PC Anda dengan: `ipconfig` di terminal

3. **Upload ke ESP32:**
   - Arduino IDE → Tools → Board → ESP32 Dev Module
   - Tools → Port → Pilih COM port
   - Ctrl+U untuk upload
   - Tunggu "Upload Complete"

4. **Verify:**
   - Tools → Serial Monitor (115200 baud)
   - Cek apakah ESP32 connect ke WiFi
   - Cek apakah device muncul di website

---

## 🧪 Testing Scenarios

### **Scenario 1: Test Backend Only**
```powershell
# Di terminal, gunakan curl:
curl http://localhost:5000/api/health

# Expected response:
# {"status":"success","message":"Server berjalan dengan baik",...}
```

### **Scenario 2: Test Frontend + Backend**
1. Buka browser di http://localhost:8000
2. Input form:
   - Device ID: `test_device_001`
   - Nama: `Test Device`
   - IP: `192.168.1.1`
3. Klik Hubungkan
4. Check apakah device muncul

### **Scenario 3: Test Multiple Devices**
1. Hubungkan device pertama
2. Hubungkan device kedua dengan ID berbeda
3. Lihat kedua device di grid
4. Disconnect device pertama
5. Device kedua tetap tersimpan

---

## 🛠️ Common Commands

### **PowerShell Terminal:**

**Check Python version:**
```powershell
python --version
```

**Check port availability:**
```powershell
netstat -ano | findstr :5000
netstat -ano | findstr :8000
```

**Kill process on port:**
```powershell
# Find PID, then:
taskkill /PID 1234 /F
```

**Check local IP:**
```powershell
ipconfig

# Cari IPv4 Address (biasanya 192.168.x.x)
```

### **Browser Console (F12):**

**Check API connection:**
```javascript
fetch('http://localhost:5000/api/health')
  .then(r => r.json())
  .then(d => console.log(d))
```

**Check devices:**
```javascript
fetch('http://localhost:5000/api/devices')
  .then(r => r.json())
  .then(d => console.log(d.devices))
```

---

## 📊 Expected Data Format

### **Device Object:**
```json
{
  "device_id": "esp32_001",
  "device_name": "Rumah Saya",
  "battery_percentage": 85,
  "average_power": 2.5,
  "esp32_version": "IDF v4.4.3",
  "is_connected": true,
  "ip_address": "192.168.1.100",
  "last_update": "2026-01-17T10:30:45.123456"
}
```

### **API Response:**
```json
{
  "status": "success",
  "message": "...",
  "device": { /* device object */ }
}
```

---

## 🚨 Common Issues & Quick Fixes

| Issue | Fix |
|-------|-----|
| "Cannot GET /" | Backend tidak berjalan, jalankan `python app.py` |
| "CORS error" | Pastikan Flask-CORS installed: `pip install flask-cors` |
| "Connection refused" | Pastikan IP dan port benar di `script.js` |
| "Device tidak muncul" | Check network tab (F12) untuk API errors |
| "Port 5000 sudah digunakan" | Kill process: `taskkill /PID xxx /F` atau ganti port |
| "ESP32 WiFi connect fail" | Cek SSID/password di code, restart ESP32 |

---

## 📈 Next Steps

Setelah setup berhasil:

1. **Customize:**
   - Ubah warna tema di `frontend/style.css`
   - Ubah device name sesuai kebutuhan
   - Add logo/icon di header

2. **Expand:**
   - Add database untuk historical data
   - Implement chart/graph
   - Add alert system
   - Support multiple users

3. **Deploy:**
   - Deploy backend ke server (Heroku, AWS, Azure)
   - Deploy frontend ke GitHub Pages atau static server
   - Add authentication & security

---

## 📞 Need Help?

1. **Check README.md** di root folder untuk docs lengkap
2. **Check README_ESP32.md** untuk ESP32-specific issues
3. **Open browser console (F12)** untuk debug JavaScript
4. **Check Serial Monitor** untuk ESP32 debug output
5. **Check network tab** untuk API requests

---

**Let's Monitor! ⚡📊**
