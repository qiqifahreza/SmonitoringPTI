# 🏗️ Struktur Proyek ESP32 System Monitoring

## 📂 Folder Structure

```
SystemMonitoring/
│
├── 📄 README.md                      # Dokumentasi utama & lengkap
├── 📄 QUICK_START.md                 # Panduan cepat setup (5 menit)
├── 📄 CONFIGURATION.md               # Template konfigurasi
├── 📄 PROJECT_STRUCTURE.md           # File ini
├── 📄 .gitignore                     # Git ignore rules
│
├── 📁 backend/                       # Backend Flask API
│   ├── 📄 app.py                     # Aplikasi Flask utama (300+ lines)
│   ├── 📄 requirements.txt            # Python dependencies
│   └── 📁 __pycache__/              # (Auto-generated)
│
├── 📁 frontend/                      # Frontend Web UI
│   ├── 📄 index.html                 # HTML structure
│   ├── 📄 style.css                  # Styling & responsive design
│   ├── 📄 script.js                  # JavaScript logic & API calls
│   └── 📁 assets/                   # (Optional) Gambar, icon, dll
│
├── 📁 esp32_code/                    # Firmware ESP32
│   ├── 📄 esp32_monitoring.ino       # Main Arduino code (200+ lines)
│   └── 📄 README_ESP32.md            # Dokumentasi ESP32 lengkap
│
└── 📁 .git/                          # (Jika menggunakan Git)
```

---

## 📋 File Descriptions

### Backend Files

#### `backend/app.py` (300 lines)
```
Fungsi:
- Flask REST API server
- Manage device connections
- Store device data (in-memory)
- Provide endpoints untuk CRUD operations

Key Functions:
- /api/connect          → POST, add device
- /api/devices          → GET, list all devices
- /api/device/<id>      → GET, get device detail
- /api/device/<id>/update → POST, update device data
- /api/disconnect/<id>  → POST, remove device
- /api/health           → GET, health check

Dependencies:
- Flask 2.3.3
- Flask-CORS 4.0.0
```

#### `backend/requirements.txt`
```
Python package dependencies
Install dengan: pip install -r requirements.txt
```

---

### Frontend Files

#### `frontend/index.html` (150 lines)
```
Struktur:
- Header dengan judul
- Connection panel (form input)
- Devices grid (menampilkan devices)
- Modal untuk detail device
- Footer

Sections:
- <header> - Title & subtitle
- <main> - Main content area
  - Connection panel
  - Devices section
- <footer> - Footer
- <div id="deviceModal"> - Modal untuk detail
```

#### `frontend/style.css` (400+ lines)
```
Styling:
- CSS Variables untuk tema (colors, spacing)
- Responsive grid layout
- Animations (slideUp, fadeIn, spin)
- Dark gradient background
- Card-based design
- Mobile-friendly breakpoints

Key Classes:
- .container - Main container
- .panel - Content panels
- .device-card - Device display card
- .btn - Button styles
- .modal - Modal dialog
- .progress-bar - Battery progress
```

#### `frontend/script.js` (300+ lines)
```
Fungsi:
- Fetch API calls ke backend
- DOM manipulation
- Real-time data refresh
- Event handling
- Modal management
- Form validation

Key Functions:
- connectDevice() - Add new device
- disconnectDevice() - Remove device
- refreshDevices() - Get device list
- renderDevices() - Update UI
- showDeviceDetail() - Show modal
- startAutoRefresh() - Auto-update setiap 5 detik
```

---

### ESP32 Files

#### `esp32_code/esp32_monitoring.ino` (200 lines)
```
Setup:
- WiFi connection
- ADC pin configuration
- Preferences/storage initialization

Loop:
- Read sensors (battery, power)
- Update server data
- Monitor WiFi connection
- Handle serial commands

Functions:
- connectToWiFi() - WiFi connection logic
- readSensors() - Read analog values
- connectToServer() - Initial device handshake
- updateServerData() - Send data to API
- disconnectFromServer() - Cleanup
- handleSerialCommands() - CLI interface

Sensors:
- GPIO 35: Battery voltage (ADC)
- GPIO 34: Power sensor (ADC)
```

#### `esp32_code/README_ESP32.md`
```
Panduan lengkap:
- Hardware requirements
- Arduino IDE setup
- Library installation
- Hardware connections
- Configuration
- Upload procedure
- Testing & debugging
- Troubleshooting
- Advanced configuration
```

---

## 🔄 Data Flow

### Sequence Diagram:

```
┌─────┐        ┌───────┐        ┌──────┐        ┌────────┐
│ESP32│        │Backend│        │Frontend│      │Browser│
└──┬──┘        └───┬───┘        └──┬────┘       └───┬────┘
   │                │              │                │
   │──POST /connect→│              │                │
   │  (device data) │              │                │
   │←─200 OK───────│              │                │
   │                │              │                │
   │                │←─GET /devices─│                │
   │                │  (all devices)│                │
   │                │──devices JSON→│                │
   │                │              │─render devices→│
   │                │              │   (show cards)  │
   │                │              │                │
   │──POST /update→│              │                │
   │(sensor data)  │              │                │
   │←─200 OK───────│              │                │
   │                │              │                │
   │              [auto refresh every 5 seconds]   │
   │                │←─GET /devices─│                │
   │                │──updated data→│─update DOM───→│
```

---

## 📊 Data Models

### Device Object Structure:

```json
{
  "device_id": "esp32_001",
  "device_name": "Rumah Saya",
  "battery_percentage": 85.5,
  "average_power": 2.35,
  "esp32_version": "IDF v4.4.3",
  "is_connected": true,
  "ip_address": "192.168.1.100",
  "last_update": "2026-01-17T10:30:45.123456"
}
```

### API Response Format:

```json
{
  "status": "success|error",
  "message": "Deskriptif message",
  "device": { /* device object */ },
  "devices": [ /* array of devices */ ],
  "count": 2
}
```

---

## 🔌 Connection Flow

```
User Browser          Website            Backend Server        ESP32
    │                    │                    │                  │
    ├─HTTP GET──────────→│                    │                  │
    │ (load page)        │                    │                  │
    │←──index.html───────│                    │                  │
    │                    │                    │                  │
    │ [User fills form]  │                    │                  │
    │                    │                    │                  │
    ├──POST /connect───→ │                    │                  │
    │ (device info)      │                    │                  │
    │                    ├──store device──────→│                  │
    │←──success response─│                    │                  │
    │                    │                    │                  │
    │ [Page auto-refresh]│                    │                  │
    │                    │                    │                  │
    ├──GET /devices────→ │                    │                  │
    │                    ├──get all devices──→│                  │
    │←──device list──────│                    │                  │
    │                    │                    │                  │
    │ [Render UI]        │                    │                  │
    │ [Show device card] │                    │                  │
    │                    │                    │                  │
    │                    │                    │←─POST /update──◄──│
    │                    │←─update data──────│ (from ESP32)     │
    │ [Auto-refresh      │                    │                  │
    │  every 5 seconds]  │                    │                  │
    │                    │                    │                  │
    └ [Continue monitoring...]                 │                  │
```

---

## 🚀 Deployment Scenario

### Development Setup:
```
Local Machine (Windows)
├── Backend: localhost:5000 (Python)
├── Frontend: localhost:8000 (SimpleHTTPServer)
└── ESP32: 192.168.1.X (WiFi connected)
```

### Production Setup (Future):
```
Cloud Environment
├── Backend: app.herokuapp.com (Heroku/AWS/Azure)
├── Frontend: cdn.github.com (GitHub Pages)
└── ESP32: Internet-connected (with API key)
```

---

## 🔒 Security Considerations

### Current (Development):
- ✅ No authentication required
- ✅ CORS enabled (localhost)
- ⚠️ In-memory storage (no persistence)

### For Production:
- [ ] Add API authentication (JWT tokens)
- [ ] Enable HTTPS/SSL
- [ ] Implement database
- [ ] Add rate limiting
- [ ] Validate input data
- [ ] Add logging & monitoring
- [ ] Implement data encryption
- [ ] Add user management

---

## 📈 Scalability

### Current Limitations:
- In-memory storage (resets on server restart)
- Single server instance
- No database

### For Scaling:
1. Add database (PostgreSQL/MongoDB)
2. Implement message queue (Redis)
3. Add authentication
4. Deploy to cloud (AWS, Azure, GCP)
5. Use microservices architecture
6. Add caching layer

---

## 🧪 Testing

### Unit Tests (Coming):
```
tests/
├── test_backend.py      # Flask API tests
├── test_frontend.js     # JavaScript tests
└── test_esp32.ino       # Arduino mocking
```

### Manual Testing Checklist:
- [ ] Backend health check
- [ ] Device connection
- [ ] Data update
- [ ] Device disconnection
- [ ] Frontend rendering
- [ ] Real-time refresh
- [ ] ESP32 connectivity
- [ ] Sensor reading accuracy

---

## 📚 Documentation Overview

| File | Purpose | Audience |
|------|---------|----------|
| README.md | Complete documentation | Everyone |
| QUICK_START.md | 5-minute setup guide | Beginners |
| CONFIGURATION.md | Config reference | Developers |
| PROJECT_STRUCTURE.md | This file | Architects |
| README_ESP32.md | ESP32 specific guide | Hardware folks |

---

## 🔄 Development Workflow

```
1. Feature Planning
   ↓
2. Code Development
   ├── Backend changes
   ├── Frontend changes
   └── ESP32 firmware updates
   ↓
3. Local Testing
   ├── Run backend
   ├── Run frontend
   ├── Connect ESP32
   └── Verify functionality
   ↓
4. Commit & Push
   ├── git add .
   ├── git commit -m "message"
   └── git push origin main
   ↓
5. Deployment
   ├── Deploy backend
   ├── Deploy frontend
   └── Update ESP32 firmware
   ↓
6. Monitor & Maintain
```

---

## 📞 Support Resources

### Documentation:
- [README.md](README.md) - Full documentation
- [QUICK_START.md](QUICK_START.md) - Quick setup
- [CONFIGURATION.md](CONFIGURATION.md) - Config guide
- [esp32_code/README_ESP32.md](esp32_code/README_ESP32.md) - ESP32 guide

### External Resources:
- [Flask Documentation](https://flask.palletsprojects.com/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [ArduinoJson Library](https://arduinojson.org/)
- [MDN Web Docs](https://developer.mozilla.org/)

---

**Last Updated:** January 17, 2026
**Version:** 1.0.0
**Status:** ✅ Ready for Development
