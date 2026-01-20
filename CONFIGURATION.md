# Konfigurasi Template

Gunakan file ini untuk reference konfigurasi yang diperlukan.

## 1. Backend Configuration (app.py)

Default configuration sudah ready to use:
- Host: 0.0.0.0
- Port: 5000
- Debug mode: ON

Jika perlu ubah port:
```python
# Line terakhir di app.py:
app.run(debug=True, host='0.0.0.0', port=5001)  # Ubah 5000 menjadi 5001
```

---

## 2. Frontend Configuration (script.js)

**Default API URL:**
```javascript
const API_URL = 'http://localhost:5000/api';
```

**Jika backend di server lain:**
```javascript
const API_URL = 'http://192.168.1.100:5000/api';  // Ganti dengan IP server Anda
```

**Auto-refresh interval (dalam ms):**
```javascript
// Di function startAutoRefresh()
refreshInterval = setInterval(() => {
    refreshDevices();
}, 5000);  // Ubah 5000 untuk interval berbeda (misal 10000 = 10 detik)
```

---

## 3. ESP32 Configuration (esp32_monitoring.ino)

### Required Configuration:

```cpp
// ========== SECTION 1: WiFi Credentials ==========
const char* ssid = "YOUR_SSID";              // ← UBAH INI
const char* password = "YOUR_PASSWORD";      // ← UBAH INI

// ========== SECTION 2: Server Configuration ==========
const char* serverUrl = "http://192.168.1.X:5000/api";  // ← UBAH IP INI

// ========== SECTION 3: Device Identity ==========
String deviceId = "esp32_001";      // ← CUSTOMIZE SESUAI KEBUTUHAN
String deviceName = "Rumah Saya";   // ← CUSTOMIZE SESUAI KEBUTUHAN

// ========== SECTION 4: Pin Configuration ==========
const int ADC_BATTERY = 35;  // Jangan ubah kecuali paham electronics
const int ADC_POWER = 34;    // Jangan ubah kecuali paham electronics
```

### Optional Configuration:

```cpp
// ========== SECTION 5: Update Interval ==========
const unsigned long UPDATE_INTERVAL = 30000;  // 30 detik
// Ubah jika ingin lebih cepat/lambat (dalam milliseconds)
// 10000 = 10 detik
// 60000 = 1 menit

// ========== SECTION 6: ADC Calibration ==========
// Jika sensor tidak akurat, adjust di function readSensors():
// Line 146-149: Voltage divider multiplier
// Line 155: Power calculation multiplier
```

---

## 4. Arduino IDE Setup

### Board Selection:
```
Tools → Board → ESP32 → ESP32 Dev Module
```

### Upload Settings:
```
Tools → Port → COM3 (atau port yang terdeteksi)
Tools → Upload Speed → 921600
Tools → CPU Frequency → 240 MHz (default)
Tools → Flash Size → 4MB
```

---

## 5. Network Configuration

### Find Your PC IP Address:

**Windows PowerShell:**
```powershell
ipconfig

# Cari "IPv4 Address" di bagian WiFi atau Ethernet
# Biasanya format: 192.168.x.x atau 10.0.x.x
```

**Contoh output:**
```
Ethernet adapter Ethernet:
   IPv4 Address. . . . . . . . . . . : 192.168.1.100
```

### Firewall Configuration:

**Windows Firewall:**
1. Windows Security → Firewall & network protection
2. Allow an app through firewall
3. Cari Python atau izinkan port 5000

**Atau via PowerShell (Admin):**
```powershell
New-NetFirewallRule -DisplayName "Flask 5000" -Direction Inbound -Action Allow -Protocol TCP -LocalPort 5000
```

---

## 6. WiFi Network Troubleshooting

### Check WiFi Connection (ESP32):

```cpp
// Di Serial Monitor, ketik: status
// Expected output:
// WiFi Status: Connected
// IP Address: 192.168.1.56
```

### Common WiFi Issues:

| Issue | Solution |
|-------|----------|
| "WiFi disconnected" | Check SSID/password di code |
| "Connection refused" | Access point tidak aktif |
| "Can't ping ESP32" | Devices tidak di WiFi yang sama |
| "Wrong password" | Recheck credentials (case-sensitive) |

---

## 7. Database Configuration (Future)

Untuk menambah database di masa depan:

```python
# Di backend/app.py, tambahkan:
from flask_sqlalchemy import SQLAlchemy

app.config['SQLALCHEMY_DATABASE_URI'] = 'sqlite:///monitoring.db'
db = SQLAlchemy(app)

# Buat model untuk device history
class DeviceData(db.Model):
    id = db.Column(db.Integer, primary_key=True)
    device_id = db.Column(db.String(50))
    battery_percentage = db.Column(db.Float)
    timestamp = db.Column(db.DateTime, default=datetime.now)
```

---

## 8. Environmental Variables (Optional)

Untuk production, gunakan environment variables:

**Backend (.env file):**
```
FLASK_ENV=production
FLASK_DEBUG=0
API_HOST=0.0.0.0
API_PORT=5000
```

**Load di app.py:**
```python
from dotenv import load_dotenv
import os

load_dotenv()
API_PORT = os.getenv('API_PORT', 5000)
```

---

## 9. SSL/HTTPS Configuration (Optional)

Untuk production dengan HTTPS:

```python
# Buat self-signed certificate:
# openssl req -x509 -newkey rsa:4096 -nodes -out cert.pem -keyout key.pem -days 365

# Di app.py:
app.run(ssl_context=('cert.pem', 'key.pem'), host='0.0.0.0', port=5000)
```

---

## 10. Logging Configuration (Optional)

Untuk debug production:

```python
# Di backend/app.py:
import logging

# Setup logging
logging.basicConfig(
    filename='monitoring.log',
    level=logging.DEBUG,
    format='%(asctime)s - %(name)s - %(levelname)s - %(message)s'
)

logger = logging.getLogger(__name__)

# Gunakan:
logger.info('Device connected')
logger.error('Connection failed')
```

---

## Quick Reference

### Command untuk start semua:

```powershell
# Terminal 1 (Backend):
cd backend
.\venv\Scripts\Activate
python app.py

# Terminal 2 (Frontend):
cd frontend
python -m http.server 8000

# Browser:
# Akses http://localhost:8000
```

### Default Credentials:
- No authentication required (development only)
- Untuk production, add authentication

### API Documentation:
- See README.md untuk full API docs
- Health check: GET http://localhost:5000/api/health

---

**Last Updated:** January 17, 2026
